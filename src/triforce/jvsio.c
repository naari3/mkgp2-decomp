/* Triforce JVS I/O over SI channel 0: packet building, the send and receive
 * rings, baseboard requests and the decoding of JVS replies. */
#include "game/types/shared_data.h"
#include "triforce/jvsio.h"
#ifndef __MWERKS__ /* the names other units use (tools/alias_census.py) */
/* In front of the headers on purpose: JvsReq has a member called `cmd`, and
 * the macro has to rename it in its declaration as well as in its uses. */
#define cmd g_jvsCmd
#define tx g_jvsTx
#endif
#include <triforce/jvsio_private.h>
#include "triforce/jvsio_access.h"
#include <triforce/jvsio_packet_private.h>

/* this unit's own buffers, 32-byte aligned for DMA */
SHARED_BSS JvsCmd cmd __attribute__((aligned(32)));
SHARED_BSS JvsTx tx;

#define R tx.ring
#define PUT(b) (tx.buf[tx.len++] = (b))
#define CPUT(b) (cmd.buf[cmd.len++] = (b))
#define REQ(c, r) (cmd.curReq->rlen[cmd.curReq->n] = (r), CPUT(c), cmd.curReq->cmd[cmd.curReq->n++] = (c))

static void JvsTx_OnTransferDone(s32 chan, u32 err, OSContext* ctx);
void JvsRx_DecodeReplies(void);

/* Clears the baseboard and node state and wakes the baseboard: two empty
 * SI transfers, each retried until it goes through or the u8 try counter
 * wraps to 0; the two loops share the counter, so the second only gets what
 * the first left of its 256. */
void JvsIo_Init(void) {
    int i;
    BOOL ok;
    u8 tries;

    tries = 0;
    tx.result = 0x80;
    tx.replyE0 = 0x80;
    tx.replyE1 = 0x80;
    tx.siStatus[2] = 0;
    tx.siStatus[1] = 0;
    tx.siStatus[0] = 0;
    tx.serial[15] = 0;
    tx.serial[14] = 0;
    tx.serial[13] = 0;
    tx.serial[12] = 0;
    tx.serial[11] = 0;
    tx.serial[10] = 0;
    tx.serial[9] = 0;
    tx.serial[8] = 0;
    tx.serial[7] = 0;
    tx.serial[6] = 0;
    tx.serial[5] = 0;
    tx.serial[4] = 0;
    tx.serial[3] = 0;
    tx.serial[2] = 0;
    tx.serial[1] = 0;
    tx.serial[0] = 0;
    tx.statusHi = 0xFF;
    tx.statusLo = 1;
    tx.firmVerLo = 0;
    tx.firmVerHi = 0;
    tx.fpgaVerLo = 0;
    tx.fpgaVerHi = 0;
    tx.boardInfoCode = 0;
    tx.boardInfo[15] = 0;
    tx.boardInfo[14] = 0;
    tx.boardInfo[13] = 0;
    tx.boardInfo[12] = 0;
    tx.boardInfo[11] = 0;
    tx.boardInfo[10] = 0;
    tx.boardInfo[9] = 0;
    tx.boardInfo[8] = 0;
    tx.boardInfo[7] = 0;
    tx.boardInfo[6] = 0;
    tx.boardInfo[5] = 0;
    tx.boardInfo[4] = 0;
    tx.boardInfo[3] = 0;
    tx.boardInfo[2] = 0;
    tx.boardInfo[1] = 0;
    tx.boardInfo[0] = 0;
    R[1].state = JVSRING_UNSET;
    R[0].state = JVSRING_UNSET;
    for (i = 0; i < 16; i++) {
        cmd.cur[i] = 0;
        cmd.next[i] = 1;
    }
    cmd.nodeCount = 0;
    tx.buf[0] = 0;
    do {
        tries++;
        ok = SITransfer(0, tx.buf, 1, tx.siStatus, 3, JvsTx_OnTransferDone, 0x13880);
        while (SIIsChanBusy(0)) {
        }
    } while ((!ok || tx.result != 0) && tries != 0);
    do {
        tries++;
        ok = SITransfer(0, tx.buf, 1, tx.siStatus, 3, JvsTx_OnTransferDone, 0x13880);
        while (SIIsChanBusy(0)) {
        }
    } while ((!ok || tx.result != 0) && tries != 0);
}

/* The next byte received on serial channel ch (AmUart), or 0. */
u8 JvsRing_GetByte(int ch) {
    u8 c;
    if (R[ch & 0xFF].rd != R[ch & 0xFF].wr) {
        c = R[ch & 0xFF].buf[R[ch & 0xFF].rd++];
        if (R[ch & 0xFF].rd >= R[ch & 0xFF].size) {
            R[ch & 0xFF].rd = 0;
        }
        return c;
    }
    return 0;
}

/* Bytes waiting on channel ch. 0xFFFF after an overrun (the ring is then
 * emptied and receiving starts again). */
u16 JvsRing_Count(u8 ch) {
    if (R[ch].state == JVSRING_OK) {
        if (R[ch].rd <= R[ch].wr) {
            return R[ch].wr - R[ch].rd;
        }
        return R[ch].size + R[ch].wr - R[ch].rd;
    }
    if (R[ch].state == JVSRING_OVERRUN) {
        R[ch].wr = 0;
        R[ch].rd = 0;
        R[ch].state = JVSRING_OK;
    }
    return JVSRING_COUNT_OVERRUN;
}

/* Gives channel ch its receive ring. */
void JvsRing_Init(u8 ch, u8* buf, u16 size) {
    R[ch].wr = 0;
    R[ch].rd = 0;
    R[ch].size = size;
    R[ch].buf = buf;
    R[ch].uartStat0 = 0;
    R[ch].uartStat1 = 0;
    R[ch].uartStat2 = 0;
    R[ch].state = JVSRING_OK;
}

/* BaseReq_*: commands to the Triforce baseboard itself (packet 0x70), as
   opposed to JvsReq_*, which go through it to the JVS I/O nodes. The reply
   to each is decoded in JvsTx_OnTransferDone by the same command byte. */
/* Each BaseReq_ adds one command to this frame's packet to the baseboard and
 * returns FALSE when it does not fit. This one: send len bytes on serial
 * channel ch (command 0x31 or 0x32). */
BOOL BaseReq_UartWrite(u8 ch, u8* data, u8 len) {
    if (tx.len < 0x7E - len) {
        PUT(((ch & 1) + 1) | 0x30);
        PUT(len);
        while (len != 0) {
            len--;
            PUT(*data++);
        }
        return TRUE;
    }
    return FALSE;
}

/* Command 0x23/0x24: channel ch's status (the reply fills uartStat0-2). */
BOOL BaseReq_UartStatus(u8 ch, u8 v) {
    if (tx.len < 0x7E) {
        PUT((ch & 1) + 0x23);
        PUT(1);
        PUT(v);
        return TRUE;
    }
    return FALSE;
}

/* Command 0x22: channel 1's 6 line setting bytes. */
BOOL BaseReq_UartConfig1(u8 a, u8 b, u8 c, u8 d, u8 e, u8 f) {
    if (tx.len < 0x78) {
        PUT(0x22);
        PUT(6);
        PUT(a);
        PUT(b);
        PUT(c);
        PUT(d);
        PUT(e);
        PUT(f);
        return TRUE;
    }
    return FALSE;
}

/* Command 0x21: channel 0's line settings. Sends 3 bytes but gives the
 * length as 2 (li r8, 2 in the target). */
BOOL BaseReq_UartConfig0(u8 a, u8 b, u8 c) {
    if (tx.len < 0x7B) {
        PUT(0x21);
        PUT(2);
        PUT(a);
        PUT(b);
        PUT(c);
        return TRUE;
    }
    return FALSE;
}

/* Command 0x60: set output register a to b. */
BOOL BaseReq_SetOutputReg(u8 a, u8 b) {
    if (tx.len < 0x7C) {
        PUT(0x60);
        PUT(2);
        PUT(a);
        PUT(b);
        return TRUE;
    }
    return FALSE;
}

/* A baseboard command with no data: just the command and a zero length. */
static inline BOOL BaseReq_Query(u8 command) {
    if (tx.len < 0x7E) {
        PUT(command);
        PUT(0);
        return TRUE;
    }
    return FALSE;
}

/* Commands 0x16, 0x15, 0x14, 0x11, 0x10 ask for the FPGA version, the
 * firmware version, 4 words (read as analog values; nothing uses them), the
 * serial and the status. */
BOOL BaseReq_GetFpgaVersion(void) {
    return BaseReq_Query(0x16);
}

BOOL BaseReq_GetFirmVersion(void) {
    return BaseReq_Query(0x15);
}

BOOL BaseReq_GetAnalog(void) {
    return BaseReq_Query(0x14);
}

/* Command 0x12 with one byte (sent once with 1 at start-up). */
BOOL BaseReq_Cmd12(u8 v) {
    if (tx.len < 0x7D) {
        PUT(0x12);
        PUT(1);
        PUT(v);
        return TRUE;
    }
    return FALSE;
}

/* Command 0x1F: board info for code v (the reply fills boardInfo). Like
 * 0x21 it gives a wrong length: 0, for the 4 bytes of v that follow. */
BOOL BaseReq_GetBoardInfo(u32 v) {
    if (tx.len < 0x7A) {
        PUT(0x1F);
        PUT(0);
        PUT((v >> 24) & 0xFF);
        PUT((v >> 16) & 0xFF);
        PUT((v >> 8) & 0xFF);
        PUT(v & 0xFF);
        return TRUE;
    }
    return FALSE;
}

BOOL BaseReq_GetSerial(void) {
    return BaseReq_Query(0x11);
}

BOOL BaseReq_GetStatus(void) {
    return BaseReq_Query(0x10);
}

/* Sends the 128-byte frame on SI channel 0 and reads the reply into tx.rx. */
void JvsTx_Send(void) {
    while (SIIsChanBusy(0)) {
    }
    SITransfer(0, tx.buf, 0x80, tx.rx, 0x80, JvsTx_OnTransferDone, 0x1388);
}

/* Pads the frame to 128 bytes, puts in its length and the checksum (the
 * inverted byte sum) in the last byte. */
BOOL JvsTx_Finish(void) {
    int i;
    if (tx.len < 0x80) {
        for (i = 0x7F; i >= tx.len; i--) {
            tx.buf[i] = 0;
        }
        tx.buf[1] = tx.len - 2;
        for (; i >= 0; i--) {
            tx.buf[0x7F] += tx.buf[i];
        }
        tx.buf[0x7F] = ~(tx.buf[0x7F] | tx.buf[0x7F]);
        return TRUE;
    }
    return FALSE;
}

/* Starts a frame to the baseboard (0x70). */
void JvsTx_Begin(void) {
    tx.buf[0] = 0x70;
    tx.len = 2;
}

/* A frame failed: every node's waiting commands are reported with the error. */
static inline void jvsFailReplies(u8 res, int *nodeIndex, int *commandIndex) {
    for ((*nodeIndex) = 0; (*nodeIndex) <= cmd.nodeCount && (*nodeIndex) < 16; (*nodeIndex)++) {
        if (cmd.req[cmd.cur[(*nodeIndex)]][(*nodeIndex)].n != 0) {
            for ((*commandIndex) = 0; (*commandIndex) < cmd.req[cmd.cur[(*nodeIndex)]][(*nodeIndex)].n; (*commandIndex)++) {
                u8 c = cmd.req[cmd.cur[(*nodeIndex)]][(*nodeIndex)].cmd[(*commandIndex)];
                if (cmd.qwr + 1 != cmd.qrd) {
                    cmd.queue[cmd.qwr].node = (*nodeIndex);
                    cmd.queue[cmd.qwr].cmd = c;
                    cmd.queue[cmd.qwr].err = res;
                    cmd.queue[cmd.qwr++].detail = 0;
                }
            }
            cmd.req[cmd.cur[(*nodeIndex)]][(*nodeIndex)].n = 0;
        }
        if (cmd.req[cmd.next[(*nodeIndex)]][(*nodeIndex)].n != 0) {
            cmd.cur[(*nodeIndex)] = cmd.next[(*nodeIndex)];
        }
    }
}


/* SI callback: checks the reply frame and decodes it. tx.result: 0 ok,
 * 1 the transfer failed, 2 bad header, 4 bad checksum, 0x40 empty. */
static void JvsTx_OnTransferDone(s32 chan, u32 err, OSContext* ctx) {
    int checksumIndex;
    int nodeIndex;
    int commandIndex;
    u8 sum;
    u8 res;

    tx.err[chan] = err;
    if (err != 0) {
        tx.result = 1;
    } else if (chan == 0) {
        if (tx.buf[0] == 0x70) {
            if (tx.rx[0] != 1) {
                tx.result = 2;
            } else {
                sum = 0;
                for (checksumIndex = 0; checksumIndex < 0x80; checksumIndex++) {
                    sum += tx.rx[checksumIndex];
                }
                if (sum != 0xFF) {
                    tx.result = 4;
                } else if (tx.rx[1] != 0) {
                    tx.result = 0;
                    JvsRx_DecodeReplies();
                } else {
                    tx.result = 0x40;
                }
            }
        } else {
            tx.result = 0;
        }
    }
    res = tx.result;
    if (res != 0) {
        jvsFailReplies(res, &nodeIndex, &commandIndex);
    }
}


/* Adds an error event (dropped when the queue is full). */
static inline void jvsQueueReplyError(u8 node, u8 commandCode, u8 error, u8 detail) {
    if (cmd.qwr + 1 != cmd.qrd) {
        cmd.queue[cmd.qwr].node = node;
        cmd.queue[cmd.qwr].cmd = commandCode;
        cmd.queue[cmd.qwr].err = error;
        cmd.queue[cmd.qwr++].detail = detail;
    }
}

/* Decode the SI response and dispatch each JVS reply. */
void JvsRx_DecodeReplies(void) {
    JvsPacket* packet;
    u8* lengthPtr;
    u8* statusPtr;
    int j;
    int replyIndex;
    int count;
    u8 packetLength;
    int command;
    u8 status[16];
    int i, k;
    int nameLen, rx1, rx0, idByte;
    int bank;
    u8 node, commandIndex;
    u8 sum;
    u8* p;
    u8* out;
    for (i = 0; i < 16 && i <= cmd.nodeCount; i++) status[i] = 0;
    tx.packetCount = 0;
    for (i = 2; i < tx.rx[1]; i += tx.rx[i + 1] + 2) {
        tx.packet[tx.packetCount++] = &tx.rx[i];
    }
    for (i = 0; i < tx.packetCount; i++) {
        packet = (JvsPacket*)tx.packet[i];
        switch (command = packet->command) {
        case 0x10:
            tx.statusHi = tx.packet[i][2]; tx.statusLo = tx.packet[i][3]; break;
        case 0x11:
            for (idByte = 0; idByte < 16; idByte++) tx.serial[idByte] = tx.packet[i][idByte + 2];
            break;
        case 0x14:
            tx.analog[0] = (tx.packet[i][2] << 8) | tx.packet[i][3];
            tx.analog[1] = (tx.packet[i][4] << 8) | tx.packet[i][5];
            tx.analog[2] = (tx.packet[i][6] << 8) | tx.packet[i][7];
            tx.analog[3] = (tx.packet[i][8] << 8) | tx.packet[i][9]; break;
        case 0x15:
            tx.firmVerHi = tx.packet[i][2]; tx.firmVerLo = tx.packet[i][3]; break;
        case 0x16:
            tx.fpgaVerHi = tx.packet[i][2]; tx.fpgaVerLo = tx.packet[i][3]; break;
        case 0x1F:
            tx.boardInfoCode = (tx.packet[i][2] << 24) | (tx.packet[i][3] << 16) |
                        (tx.packet[i][4] << 8) | tx.packet[i][5];
            for (j = 0; j < 16; j++) tx.boardInfo[j] = tx.packet[i][j + 6];
            break;
        case 0x23:
            R[0].uartStat0 = tx.packet[i][2]; R[0].uartStat1 = tx.packet[i][3]; R[0].uartStat2 = tx.packet[i][4]; break;
        case 0x24:
            R[1].uartStat0 = tx.packet[i][2]; R[1].uartStat1 = tx.packet[i][3]; R[1].uartStat2 = tx.packet[i][4]; break;
        case 0x31:
            for (rx0 = 0; rx0 < tx.packet[i][1]; rx0++) {
                if (R[0].wr + 1 == R[0].rd + (R[0].rd == 0) * R[0].size) R[0].state = JVSRING_OVERRUN;
                else if (R[0].state == JVSRING_OK) {
                    R[0].buf[R[0].wr++] = tx.packet[i][rx0 + 2];
                    if (R[0].wr >= R[0].size) R[0].wr = 0;
                }
            }
            break;
        case 0x32:
            for (rx1 = 0; rx1 < tx.packet[i][1]; rx1++) {
                if (R[1].wr + 1 == R[1].rd + (R[1].rd == 0) * R[1].size) R[1].state = JVSRING_OVERRUN;
                else if (R[1].state == JVSRING_OK) {
                    R[1].buf[R[1].wr++] = tx.packet[i][rx1 + 2];
                    if (R[1].wr >= R[1].size) R[1].wr = 0;
                }
            }
            break;
        case 0xE0: tx.replyE0 = tx.packet[i][2]; break;
        case 0xE1: tx.replyE1 = tx.packet[i][2]; break;
        default:
            if ((command & 0xE0) != 0x40) break;
            packetLength = packet->length;
            lengthPtr = &packet->length;
            /* An empty reply marks status[node] with node left from the previous
             * packet (or never set), not this packet's node (original_bugs.md). */
            if (packetLength != 0) { node = command & 0x1F; bank = cmd.cur[node]; }
            else status[node] = 1;
            if (packetLength == 0) break;
            if (*(statusPtr = &packet->payload[1]) != 0) break;
            count = 0;
            for (replyIndex = 2; replyIndex < *lengthPtr; replyIndex++) {
                u8* payload = &tx.packet[i][2];
                u8 value = payload[replyIndex];
                if (value == JVS_MARK) {
                    cmd.req[bank][node].response[count++] = payload[++replyIndex] + 1;
                } else {
                    cmd.req[bank][node].response[count++] = value;
                }
            }
            sum = *statusPtr;
            for (replyIndex = 0; replyIndex < count - 1; replyIndex++) sum += cmd.req[bank][node].response[replyIndex];
            if (sum != cmd.req[bank][node].response[replyIndex]) status[node] = 4;
            else status[node] = 5;
            if (status[node] != 5) break;
            count = 2;
            if (cmd.req[bank][node].response[1] == 1 || cmd.req[bank][node].response[1] == 2) {
                for (replyIndex = 0; replyIndex < cmd.req[bank][node].n; replyIndex++) {
                    cmd.req[bank][node].reply[replyIndex] = &cmd.req[bank][node].response[count];
                    if (cmd.req[bank][node].rlen[replyIndex] & 0x80) {
                        while (count <= cmd.req[bank][node].response[0] && cmd.req[bank][node].response[count] != 0) count -= (s8)cmd.req[bank][node].rlen[replyIndex];
                        count++;
                    /* A reply with report 2 (parameter error) is only its report
                     * byte, but the test reads rlen[count], indexed by the byte
                     * offset, not rlen[replyIndex] (original_bugs.md). */
                    } else if (cmd.req[bank][node].rlen[count] != 0 && cmd.req[bank][node].response[count] == 2) count++;
                    else count += cmd.req[bank][node].rlen[replyIndex];
                }
                if (node == 0) {
                    if (cmd.req[bank][node].cmd[0] == JVS_CMD_SET_ADDRESS && cmd.req[bank][node].reply[0][0] == 1) cmd.nodeCount = cmd.pendingAddress;
                    break;
                }
                for (commandIndex = 0; commandIndex < cmd.req[bank][node].n; commandIndex++) {
                    u32 replyStatus;
                    p = cmd.req[bank][node].reply[commandIndex];
                    replyStatus = p[0];
                    if (replyStatus == 1) {
                        switch (cmd.req[bank][node].cmd[commandIndex]) {
                        case JVS_CMD_SWITCH_INPUT: cmd.node[node].sw = p + 1; break;
                        case JVS_CMD_COIN_INPUT: cmd.node[node].coin = p + 1; break;
                        case JVS_CMD_ANALOG_INPUT: cmd.node[node].analog = p + 1; break;
                        case JVS_CMD_ROTARY_INPUT: cmd.node[node].rotary = p + 1; break;
                        case JVS_CMD_SCREEN_POS_INPUT: cmd.node[node].screenPosData = p + 1; break;
                        case JVS_CMD_KEYCODE_INPUT: cmd.node[node].keycode = p[1]; break;
                        case JVS_CMD_MISC_SWITCH_INPUT: cmd.node[node].miscSwData = p + 1; break;
                        case JVS_CMD_IO_IDENT: {
                            int charIndex;
                            u8* dest;
                            dest = &cmd.node[node].ident;
                            for (charIndex = 1; charIndex < 0x65 && p[charIndex] != 0; charIndex++) {
                                *dest++ = p[charIndex];
                            }
                            *dest = 0;
                            break;
                        }
                        case JVS_CMD_CMD_REVISION: cmd.node[node].cmdRev = p[1]; break;
                        case JVS_CMD_JVS_REVISION: cmd.node[node].jvsRev = p[1]; break;
                        case JVS_CMD_COMM_VERSION: cmd.node[node].commVer = p[1]; break;
                        case JVS_CMD_FEATURE_CHECK:
                            out = cmd.node[node].features;
                            for (nameLen = 1; nameLen <= 0x40 && p[nameLen] != 0;) {
                                *out++ = p[nameLen++]; *out++ = p[nameLen++]; *out++ = p[nameLen++]; *out++ = p[nameLen++];
                            }
                            *out = 0;
                            for (k = 0; k < nameLen - 1; k += 4) {
                                out = cmd.node[node].features;
                                switch (out[k]) {
                                case JVS_FEATURE_SWITCH: cmd.node[node].players = out[k+1]; cmd.node[node].swBits = out[k+2]; break;
                                case JVS_FEATURE_COIN: cmd.node[node].coinSlots = out[k+1]; break;
                                case JVS_FEATURE_ANALOG_INPUT: cmd.node[node].analogCh = out[k+1]; cmd.node[node].analogBits = out[k+2]; break;
                                case JVS_FEATURE_ROTARY: cmd.node[node].rotaryCh = out[k+1]; break;
                                case JVS_FEATURE_KEYCODE: cmd.node[node].keycodeIn = out[k+1]; break;
                                case JVS_FEATURE_SCREEN_POS: cmd.node[node].screenPosXBits = out[k+1]; cmd.node[node].screenPosYBits = out[k+2]; cmd.node[node].screenPos = out[k+3]; break;
                                case JVS_FEATURE_MISC_SWITCH: cmd.node[node].miscSw = (out[k+1] << 8) | out[k+2]; break;
                                case JVS_FEATURE_CARD: cmd.node[node].cardSlots = out[k+1]; break;
                                case JVS_FEATURE_HOPPER: cmd.node[node].hopperCh = out[k+1]; break;
                                case JVS_FEATURE_GP_OUTPUT: cmd.node[node].gpOut = out[k+1]; break;
                                case JVS_FEATURE_ANALOG_OUTPUT: cmd.node[node].analogOut = out[k+1]; break;
                                case JVS_FEATURE_CHAR_OUTPUT: cmd.node[node].charOutWidth = out[k+1]; cmd.node[node].charOutHeight = out[k+2]; cmd.node[node].charOutType = out[k+3]; break;
                                case JVS_FEATURE_BACKUP: cmd.node[node].hasBackup = 1; break;
                                }
                            }
                            break;
                        default:
                            if (cmd.vendorCmdHandler != 0 && ((u8 (*)(u8, u8))cmd.vendorCmdHandler)(node, commandIndex)) status[node] = 7;
                            break;
                        }
                    } else {
                        if (cmd.req[bank][node].response[1] == 1) {
                            jvsQueueReplyError(node, cmd.req[bank][node].cmd[commandIndex], 0x20, replyStatus);
                        } else {
                            jvsQueueReplyError(node, cmd.req[bank][node].cmd[commandIndex], 0x40, 0);
                        }
                    }
                }
            } else {
                status[node] = 3;
            }
            break;
        }
    }
    for (i = 0; i <= cmd.nodeCount && i < 16; i++) {
        if (cmd.req[cmd.cur[i]][i].n != 0) {
            if (status[i] == 0 || status[i] == 1) {
                status[i] = 6;
                for (j = 0; j < cmd.req[cmd.cur[i]][i].n; j++) {
                    u8 c = cmd.req[cmd.cur[i]][i].cmd[j];
                    if (cmd.qwr + 1 != cmd.qrd) {
                        cmd.queue[cmd.qwr].node = i; cmd.queue[cmd.qwr].cmd = c;
                        cmd.queue[cmd.qwr].err = 8; cmd.queue[cmd.qwr++].detail = 0;
                    }
                }
            } else if (status[i] == 4) {
                for (j = 0; j < cmd.req[cmd.cur[i]][i].n; j++) {
                    u8 c = cmd.req[cmd.cur[i]][i].cmd[j];
                    if (cmd.qwr + 1 != cmd.qrd) {
                        cmd.queue[cmd.qwr].node = i; cmd.queue[cmd.qwr].cmd = c;
                        cmd.queue[cmd.qwr].err = 0x10; cmd.queue[cmd.qwr++].detail = 0;
                    }
                }
            }
            cmd.req[cmd.cur[i]][i].n = 0;
        }
        if (cmd.req[cmd.next[i]][i].n != 0) cmd.cur[i] = cmd.next[i];
    }
}

/* Error events not yet taken. */
u8 Jvs_GetEventCount(void) {
    return cmd.qwr - cmd.qrd;
}

/* Takes the oldest error event (the last one again when there is none). */
JvsEvent Jvs_PopEvent(void) {
    if (cmd.qwr == cmd.qrd) {
        return cmd.queue[cmd.qrd];
    }
    return cmd.queue[cmd.qrd++];
}

/* BaseReq_SetOutputReg, inlined. */
static inline BOOL jvsPut60(u8 a, u8 b) {
    if (tx.len < 0x7C) {
        PUT(0x60);
        PUT(2);
        PUT(a);
        PUT(b);
        return TRUE;
    }
    return FALSE;
}

/* Output registers 0-10 to their start values (0, 1 and 7-9 as in amsys's
 * DefaultOutputCfg). */
BOOL BaseReq_SetDefaultOutputs(void) {
    BOOL ok = TRUE;
    ok &= jvsPut60(0, 0x1a);
    ok &= jvsPut60(1, 0xe);
    ok &= jvsPut60(2, 0x0);
    ok &= jvsPut60(3, 0x0);
    ok &= jvsPut60(4, 0x0);
    ok &= jvsPut60(5, 0x0);
    ok &= jvsPut60(6, 0x0);
    ok &= jvsPut60(7, 0xff);
    ok &= jvsPut60(8, 0xff);
    ok &= jvsPut60(9, 0xff);
    ok &= jvsPut60(10, 0xc0);
    return ok;
}

/* Each JvsReq_ adds one JVS command to the current node's request (between
 * JvsReq_Begin and JvsReq_End) with the length of its reply, and returns
 * FALSE when it does not fit. This one: any command, data[0] the command
 * byte. */
BOOL JvsReq_Raw(u8 len, u8* data, u8 rlen) {
    if (cmd.curReq->n < 0x1F && cmd.len < 0x7B - len) {
        cmd.curReq->rlen[cmd.curReq->n] = rlen;
        cmd.curReq->cmd[cmd.curReq->n++] = *data;
        while (len != 0) {
            len--;
            CPUT(*data++);
        }
        return TRUE;
    }
    return FALSE;
}

/* Two shapes several JvsReq_ commands below share; cmd.len < room checks
 * that the command, its data and the closing sum still fit. The commands
 * with one, two or three data bytes keep their own bodies: through an
 * inline their argument registers come out differently (tried 12-28). */
/* The command alone; the reply is rlen bytes. */
static inline BOOL JvsReq_Query(u8 c, u8 rlen) {
    if (cmd.curReq->n < 0x1F && cmd.len < 0x7A) {
        REQ(c, rlen);
        return TRUE;
    }
    return FALSE;
}

/* The command, a length and len bytes. */
static inline BOOL JvsReq_Bytes(u8 c, u8 len, u8* data) {
    if (cmd.curReq->n < 0x1F && cmd.len < 0x79 - len) {
        REQ(c, 1);
        CPUT(len);
        while (len != 0) {
            len--;
            CPUT(*data++);
        }
        return TRUE;
    }
    return FALSE;
}

BOOL JvsReq_PayoutDecrease(u8 a, u16 v) {
    if (cmd.curReq->n < 0x1F && cmd.len < 0x77) {
        REQ(JVS_CMD_PAYOUT_DECREASE, 1);
        CPUT(a);
        CPUT(v >> 8);
        CPUT(v);
        return TRUE;
    }
    return FALSE;
}

BOOL JvsReq_CoinIncrease(u8 a, u16 v) {
    if (cmd.curReq->n < 0x1F && cmd.len < 0x77) {
        REQ(JVS_CMD_COIN_INCREASE, 1);
        CPUT(a);
        CPUT(v >> 8);
        CPUT(v);
        return TRUE;
    }
    return FALSE;
}

BOOL JvsReq_CharOutput(u8 len, u8* data) {
    return JvsReq_Bytes(JVS_CMD_CHAR_OUTPUT, len, data);
}

BOOL JvsReq_AnalogOutput(u8 len, u16* data) {
    if (cmd.curReq->n < 0x1F && cmd.len < 0x79 - len * 2) {
        REQ(JVS_CMD_ANALOG_OUTPUT, 1);
        CPUT(len);
        while (len != 0) {
            len--;
            CPUT((*data >> 8) & 0xFF);
            CPUT(*data++);
        }
        return TRUE;
    }
    return FALSE;
}

BOOL JvsReq_Output3(u8 a, u8 b) {
    if (cmd.curReq->n < 0x1F && cmd.len < 0x78) {
        REQ(JVS_CMD_OUTPUT3, 1);
        CPUT(a);
        CPUT(b);
        return TRUE;
    }
    return FALSE;
}

BOOL JvsReq_Output2(u8 a, u8 b) {
    if (cmd.curReq->n < 0x1F && cmd.len < 0x78) {
        REQ(JVS_CMD_OUTPUT2, 1);
        CPUT(a);
        CPUT(b);
        return TRUE;
    }
    return FALSE;
}

BOOL JvsReq_Output1(u8 len, u8* data) {
    return JvsReq_Bytes(JVS_CMD_OUTPUT1, len, data);
}

BOOL JvsReq_PayoutIncrease(u8 a, u16 v) {
    if (cmd.curReq->n < 0x1F && cmd.len < 0x77) {
        REQ(JVS_CMD_PAYOUT_INCREASE, 1);
        CPUT(a);
        CPUT(v >> 8);
        CPUT(v);
        return TRUE;
    }
    return FALSE;
}

BOOL JvsReq_CoinDecrease(u8 a, u16 v) {
    if (cmd.curReq->n < 0x1F && cmd.len < 0x77) {
        REQ(JVS_CMD_COIN_DECREASE, 1);
        CPUT(a);
        CPUT(v >> 8);
        CPUT(v);
        return TRUE;
    }
    return FALSE;
}

BOOL JvsReq_RemainingPayout(u8 a) {
    if (cmd.curReq->n < 0x1F && cmd.len < 0x79) {
        REQ(JVS_CMD_REMAINING_PAYOUT, 5);
        CPUT(a);
        return TRUE;
    }
    return FALSE;
}

BOOL JvsReq_MiscSwitchInput(u8 a) {
    if (cmd.curReq->n < 0x1F && cmd.len < 0x79) {
        REQ(JVS_CMD_MISC_SWITCH_INPUT, a + 1);
        CPUT(a);
        return TRUE;
    }
    return FALSE;
}

BOOL JvsReq_ScreenPosInput(u8 a) {
    if (cmd.curReq->n < 0x1F && cmd.len < 0x79) {
        REQ(JVS_CMD_SCREEN_POS_INPUT, 5);
        CPUT(a);
        return TRUE;
    }
    return FALSE;
}

BOOL JvsReq_KeycodeInput(void) {
    return JvsReq_Query(JVS_CMD_KEYCODE_INPUT, 2);
}

BOOL JvsReq_RotaryInput(u8 a) {
    if (cmd.curReq->n < 0x1F && cmd.len < 0x79) {
        REQ(JVS_CMD_ROTARY_INPUT, a * 2 + 1);
        CPUT(a);
        return TRUE;
    }
    return FALSE;
}

BOOL JvsReq_AnalogInput(u8 a) {
    if (cmd.curReq->n < 0x1F && cmd.len < 0x79) {
        REQ(JVS_CMD_ANALOG_INPUT, a * 2 + 1);
        CPUT(a);
        return TRUE;
    }
    return FALSE;
}

BOOL JvsReq_CoinInput(u8 a) {
    if (cmd.curReq->n < 0x1F && cmd.len < 0x79) {
        REQ(JVS_CMD_COIN_INPUT, a * 2 + 1);
        CPUT(a);
        return TRUE;
    }
    return FALSE;
}

BOOL JvsReq_SwitchInput(u8 a, u8 b) {
    if (cmd.curReq->n < 0x1F && cmd.len < 0x78) {
        REQ(JVS_CMD_SWITCH_INPUT, a * b + 2);
        CPUT(a);
        CPUT(b);
        return TRUE;
    }
    return FALSE;
}

/* Tells the node the main board's name string. */
BOOL JvsReq_MainBoardId(u8* str) {
    u16 saved;
    if (cmd.curReq->n < 0x1F) {
        saved = cmd.len;
        if (saved < 0x7A) {
            REQ(JVS_CMD_MAIN_BOARD_ID, 1);
            do {
                CPUT(*str);
            } while (*str++ != 0);
            if (cmd.len >= 0x7B) {
                cmd.curReq->n--;
                cmd.len = saved;
                return FALSE;
            }
            return TRUE;
        }
    }
    return FALSE;
}

BOOL JvsReq_FeatureCheck(void) {
    return JvsReq_Query(JVS_CMD_FEATURE_CHECK, 0xFC);
}

BOOL JvsReq_CommVersion(void) {
    return JvsReq_Query(JVS_CMD_COMM_VERSION, 2);
}

BOOL JvsReq_JvsRevision(void) {
    return JvsReq_Query(JVS_CMD_JVS_REVISION, 2);
}

BOOL JvsReq_CmdRevision(void) {
    return JvsReq_Query(JVS_CMD_CMD_REVISION, 2);
}

BOOL JvsReq_IoIdent(void) {
    return JvsReq_Query(JVS_CMD_IO_IDENT, 0xFF);
}

/* Broadcast: the node at the end of the chain takes address a. */
BOOL JvsReq_SetAddress(u8 a) {
    if (cmd.curReq->n < 0x1F && cmd.len < 0x79) {
        REQ(JVS_CMD_SET_ADDRESS, 1);
        cmd.pendingAddress = a;
        CPUT(a);
        return TRUE;
    }
    return FALSE;
}

/* Broadcast: every node resets and drops its address. */
BOOL JvsReq_Reset(void) {
    if (cmd.curReq->n < 0x1F && cmd.len < 0x79) {
        REQ(JVS_CMD_RESET, 0);
        CPUT(0xD9);
        cmd.nodeCount = 0;
        return TRUE;
    }
    return FALSE;
}

static inline BOOL jvsTxHasSpace(u16 written) {
    return written < 0x7F - cmd.len;
}

/* Closes the request: sum byte, escaping of the sync and mark bytes, then
 * copies it into the baseboard frame. FALSE if the frame is full. */
BOOL JvsReq_End(void) {
    int i;
    int len;
    int start;
    u8 c;
    if (jvsTxHasSpace(tx.len)) {
        cmd.buf[1] = cmd.len - 1;
        PUT((cmd.buf[0] & 0x1F) | 0x40);
        if (cmd.buf[0] == 0) {
            cmd.buf[0] = JVS_BROADCAST;
        }
        cmd.buf[cmd.len] = 0;
        for (i = 0; i < (len = cmd.len); i++) {
            cmd.buf[cmd.len] += cmd.buf[i];
        }
        start = tx.len++;
        PUT(JVS_SYNC);
        for (i = 0; i <= len; i++) {
            c = cmd.buf[i];
            if (c == JVS_MARK || c == JVS_SYNC) {
                PUT(JVS_MARK);
                PUT(c - 1);
            } else {
                PUT(c);
            }
        }
        tx.buf[start] = tx.len - start - 1;
        if (tx.len > 0x80) {
            tx.len = 0x80;
            return FALSE;
        }
        return TRUE;
    }
    return FALSE;
}

/* Starts a request to node in its next buffer (3 per node, used in turn). */
void JvsReq_Begin(u8 node) {
    if (cmd.next[node] == 2) {
        cmd.next[node] = 0;
    } else {
        cmd.next[node]++;
    }
    cmd.buf[0] = node;
    cmd.len = 2;
    cmd.curReq = &cmd.req[cmd.next[node]][node];
    cmd.curReq->n = 0;
}

/* Clears the event queue and every node's info. v is called for replies to
 * commands this unit does not decode. */
void JvsCmd_Init(u32 v) {
    int i;
    int j;
    cmd.qwr = 0;
    cmd.qrd = 0;
    cmd.vendorCmdHandler = v;
    for (i = 0; i < 16; i++) {
        cmd.node[i].ident = 0;
        cmd.node[i].cmdRev = 0;
        cmd.node[i].jvsRev = 0;
        cmd.node[i].commVer = 0;
        cmd.node[i].features[0] = 0;
        cmd.node[i].sw = cmd.node;
        cmd.node[i].coin = cmd.node;
        cmd.node[i].analog = cmd.node;
        for (j = 0; j < 0x41; j++) {
            cmd.node[i].features[j] = 0;
        }
        cmd.node[i].players = 0;
        cmd.node[i].swBits = 0;
        cmd.node[i].coinSlots = 0;
        cmd.node[i].analogCh = 0;
        cmd.node[i].analogBits = 0;
        cmd.node[i].rotaryCh = 0;
        cmd.node[i].keycodeIn = 0;
        cmd.node[i].screenPosXBits = 0;
        cmd.node[i].screenPosYBits = 0;
        cmd.node[i].screenPos = 0;
        cmd.node[i].miscSw = 0;
        cmd.node[i].cardSlots = 0;
        cmd.node[i].hopperCh = 0;
        cmd.node[i].gpOut = 0;
        cmd.node[i].analogOut = 0;
        cmd.node[i].charOutWidth = 0;
        cmd.node[i].charOutHeight = 0;
        cmd.node[i].charOutType = 0;
        cmd.node[i].hasBackup = 0;
    }
}

/* Pointers into this unit's state for amjvs and amuart. */
u8* Jvs_GetNodeCountPtr(void) {
    return &cmd.nodeCount;
}

u8* Jvs_GetBaseStatusPtr(void) {
    return &tx.statusHi;
}

JvsRing* Jvs_GetRings(void) {
    return tx.ring;
}

u8* Jvs_GetTxResultPtr(void) {
    return &tx.result;
}

JvsNode* Jvs_GetNodes(void) {
    return cmd.node;
}

void* Jvs_GetCmdState(void) {
    return &cmd;
}

void* Jvs_GetTxState(void) {
    return &tx;
}
