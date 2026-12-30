/* Triforce AM baseboard access over EXI. */
#include <dolphin.h>
#include "triforce/amexi.h"
#include <dolphin/exi.h>

static OSSemaphore Sem;
static s32 DmaChan;

static void WriteDmaCallback(s32 chan, OSContext* context);
static void ReadDmaCallback(s32 chan, OSContext* context);

/* Command bytes, sent in the top byte of a 4-byte word whose low byte is
 * AddCheck's check value. The baseboard answers 1 (register commands) or
 * 4 (interrupt and control commands) in the status byte when it accepts. */
#define AMEXI_SET_ADDR   0x01000000 /* register address in bits 8-23 */
#define AMEXI_WRITE_DATA 0x02000000 /* byte in bits 16-23 */
#define AMEXI_READ_DATA  0x03000000
#define AMEXI_WRITE_DMA  0x05000000
#define AMEXI_IRQ_STATUS 0x82000000
#define AMEXI_IRQ_ACK    0x83000000
#define AMEXI_IRQ_MASK_R 0x86000000
#define AMEXI_IRQ_MASK_W 0x87000000
#define AMEXI_CONTROL    0xFF000000
#define AMEXI_BASEBOARD_ID 0x06041000 /* EXIGetID of the GC-AM base PCB */

/* The status byte of an accepted command (see above). */
#define AMEXI_ACK_REG 1 /* register commands, in bits 24-27 of the reply word */
#define AMEXI_ACK_IRQ 4 /* interrupt and control commands */

/* Puts the 8-bit check value of the command's top 24 bits in its low byte
 * (polynomial 0x11B, MSB first). */
static u32 AddCheck(u32 cmd) {
    u32 v = cmd;
    u32 bit;
    u32 poly;

    for (poly = 0x8D800000, bit = 0x80000000; bit >= 0x100; bit >>= 1, poly >>= 1) {
        if (v & bit) {
            v ^= poly;
        }
    }
    return (cmd & 0xFFFFFF00) | (v & 0xFF);
}

/* Detaches the baseboard's EXI channel (AmSys_ExiRelease's last release). */
BOOL exi_disconnect(s32 chan) {
    if (EXIDetach(chan) != TRUE) {
        OSReport("exi_disconnect > EXIDetach function is error!\n");
        return FALSE;
    }
    OSReport("exi_disconnect > completed.\n");
    return TRUE;
}

/* Checks that the device on chan is the AM baseboard and sets up the lock
 * the register calls share. FALSE if the id is wrong. */
BOOL exi_connect2(s32 chan, u32 dev) {
    u32 id;

    if (!EXIGetID(chan, dev, &id)) {
        OSReport("exi_connect2 > EXIGetID function is error!\n");
        return FALSE;
    }
    if (id != AMEXI_BASEBOARD_ID) {
        OSReport("exi_connect2 > ID is different from GC-AM BASE PCB ID!\n");
        return FALSE;
    }
    OSInitSemaphore(&Sem, 1);
    return TRUE;
}

/* Writes one baseboard register: the address, then the byte. FALSE if the
 * board did not accept either. */
BOOL AmExi_WriteReg(s32 chan, u32 dev, u16 addr, u8 data) {
    BOOL err = FALSE;
    u32 status;
    u32 cmd1;
    u32 cmd2;

    OSWaitSemaphore(&Sem);
    if (EXILock(chan, dev, NULL)) {
        if (EXISelect(chan, dev, EXI_FREQ_16M)) {
            cmd1 = AddCheck(AMEXI_SET_ADDR | (addr << 8));
            err |= !EXIImm(chan, &cmd1, 4, EXI_WRITE, NULL);
            err |= !EXISync(chan);
            err |= !EXIImm(chan, &status, 1, EXI_READ, NULL);
            err |= !EXISync(chan);
            err |= !EXIDeselect(chan);
        }
        EXIUnlock(chan);
    }
    if (((status >> 24) & 0xF) != AMEXI_ACK_REG) {
        err = TRUE;
    }
    if (!err && EXILock(chan, dev, NULL)) {
        if (EXISelect(chan, dev, EXI_FREQ_16M)) {
            cmd2 = AddCheck(AMEXI_WRITE_DATA | (data << 16));
            err |= !EXIImm(chan, &cmd2, 4, EXI_WRITE, NULL);
            err |= !EXISync(chan);
            err |= !EXIImm(chan, &status, 1, EXI_READ, NULL);
            err |= !EXISync(chan);
            err |= !EXIDeselect(chan);
        }
        EXIUnlock(chan);
    }
    if (((status >> 24) & 0xF) != AMEXI_ACK_REG) {
        err = TRUE;
    }
    OSSignalSemaphore(&Sem);
    return !err;
}

/* Reads one baseboard register into data. */
BOOL AmExi_ReadReg(s32 chan, u32 dev, u16 addr, u8* data) {
    BOOL err = FALSE;
    u32 status;
    u32 cmd1;
    u32 cmd2;

    OSWaitSemaphore(&Sem);
    if (EXILock(chan, dev, NULL)) {
        if (EXISelect(chan, dev, EXI_FREQ_16M)) {
            cmd1 = AddCheck(AMEXI_SET_ADDR | (addr << 8));
            err |= !EXIImm(chan, &cmd1, 4, EXI_WRITE, NULL);
            err |= !EXISync(chan);
            err |= !EXIImm(chan, &status, 1, EXI_READ, NULL);
            err |= !EXISync(chan);
            err |= !EXIDeselect(chan);
        }
        EXIUnlock(chan);
    }
    if (((status >> 24) & 0xF) != AMEXI_ACK_REG) {
        err = TRUE;
    }
    if (!err && EXILock(chan, dev, NULL)) {
        if (EXISelect(chan, dev, EXI_FREQ_16M)) {
            cmd2 = AddCheck(AMEXI_READ_DATA);
            err |= !EXIImm(chan, &cmd2, 4, EXI_WRITE, NULL);
            err |= !EXISync(chan);
            err |= !EXIImm(chan, &status, 2, EXI_READ, NULL);
            err |= !EXISync(chan);
            err |= !EXIDeselect(chan);
        }
        EXIUnlock(chan);
    }
    *data = status >> 16;
    if (((status >> 24) & 0xF) != AMEXI_ACK_REG) {
        err = TRUE;
    }
    OSSignalSemaphore(&Sem);
    return !err;
}

/* Writes len bytes from buf to the board at addr by DMA. Without sync it
 * returns once the DMA has started, and WriteDmaCallback releases the bus. */
BOOL AmExi_WriteBlock(s32 chan, u32 dev, u16 addr, void* buf, u32 len, BOOL sync) {
    BOOL err = FALSE;
    u32 status;
    u32 cmd1;
    u32 cmd2;

    OSWaitSemaphore(&Sem);
    if (EXILock(chan, dev, NULL)) {
        if (EXISelect(chan, dev, EXI_FREQ_16M)) {
            cmd1 = AddCheck(AMEXI_SET_ADDR | (addr << 8));
            err |= !EXIImm(chan, &cmd1, 4, EXI_WRITE, NULL);
            err |= !EXISync(chan);
            err |= !EXIImm(chan, &status, 1, EXI_READ, NULL);
            err |= !EXISync(chan);
            err |= !EXIDeselect(chan);
        }
        EXIUnlock(chan);
    }
    if (((status >> 24) & 0xF) != AMEXI_ACK_REG) {
        err = TRUE;
    }
    if (!err && EXILock(chan, dev, NULL)) {
        if (EXISelect(chan, dev, EXI_FREQ_16M)) {
            cmd2 = AddCheck(AMEXI_WRITE_DMA);
            err |= !EXIImm(chan, &cmd2, 4, EXI_WRITE, NULL);
            err |= !EXISync(chan);
            err |= !EXIImm(chan, &status, 1, EXI_READ, NULL);
            err |= !EXISync(chan);
            if (((status >> 24) & 0xF) != AMEXI_ACK_REG) {
                err = TRUE;
            } else {
                DCStoreRange(buf, len);
                if (sync) {
                    err |= !EXIDma(chan, buf, len, EXI_WRITE, NULL);
                    err |= !EXISync(chan);
                    err |= !EXIImm(chan, &status, 1, EXI_READ, NULL);
                    err |= !EXISync(chan);
                } else {
                    DmaChan = chan;
                    err |= !EXIDma(chan, buf, len, EXI_WRITE, WriteDmaCallback);
                    return !err;
                }
            }
            err |= !EXIDeselect(chan);
        } else {
            err = TRUE;
        }
        EXIUnlock(chan);
    } else {
        err = TRUE;
    }
    OSSignalSemaphore(&Sem);
    return !err;
}

/* Reads len bytes at addr into buf by DMA; sync as AmExi_WriteBlock. */
BOOL AmExi_ReadBlock(s32 chan, u32 dev, u16 addr, void* buf, u32 len, BOOL sync) {
    BOOL err = FALSE;
    u32 status;
    u32 cmd1;
    u32 cmd2;

    OSWaitSemaphore(&Sem);
    if (EXILock(chan, dev, NULL)) {
        if (EXISelect(chan, dev, EXI_FREQ_16M)) {
            cmd1 = AddCheck(AMEXI_SET_ADDR | (addr << 8));
            err |= !EXIImm(chan, &cmd1, 4, EXI_WRITE, NULL);
            err |= !EXISync(chan);
            err |= !EXIImm(chan, &status, 1, EXI_READ, NULL);
            err |= !EXISync(chan);
            err |= !EXIDeselect(chan);
        }
        EXIUnlock(chan);
    }
    if (((status >> 24) & 0xF) != AMEXI_ACK_REG) {
        err = TRUE;
    }
    if (!err && EXILock(chan, dev, NULL)) {
        if (EXISelect(chan, dev, EXI_FREQ_16M)) {
            cmd2 = AddCheck(AMEXI_READ_DATA);
            err |= !EXIImm(chan, &cmd2, 4, EXI_WRITE, NULL);
            err |= !EXISync(chan);
            err |= !EXIImm(chan, &status, 1, EXI_READ, NULL);
            err |= !EXISync(chan);
            if (((status >> 24) & 0xF) != AMEXI_ACK_REG) {
                err = TRUE;
            } else {
                DCInvalidateRange(buf, len);
                if (sync) {
                    err |= !EXIDma(chan, buf, len, EXI_READ, NULL);
                    err |= !EXISync(chan);
                } else {
                    DmaChan = chan;
                    err |= !EXIDma(chan, buf, len, EXI_READ, ReadDmaCallback);
                    return !err;
                }
            }
            err |= !EXIDeselect(chan);
        } else {
            err = TRUE;
        }
        EXIUnlock(chan);
    } else {
        err = TRUE;
    }
    OSSignalSemaphore(&Sem);
    return !err;
}

/* Ends an AmExi_WriteBlock or AmExi_ReadBlock that did not wait: reads the
 * board's status after a write, then releases the bus and the lock. */
static void WriteDmaCallback(s32 chan, OSContext* context) {
    u32 status;

    EXIImm(DmaChan, &status, 1, EXI_READ, NULL);
    EXISync(DmaChan);
    EXIDeselect(DmaChan);
    EXIUnlock(DmaChan);
    OSSignalSemaphore(&Sem);
}

static void ReadDmaCallback(s32 chan, OSContext* context) {
    EXIDeselect(DmaChan);
    EXIUnlock(DmaChan);
    OSSignalSemaphore(&Sem);
}

/* Spins until the channel has nothing in flight (any state but attached). */
void AmExi_WaitIdle(s32 chan) {
    while (EXIGetState(chan) & ~8) {
    }
}

/* The baseboard's pending interrupt bits. */
BOOL AmExi_ReadIrqStatus(s32 chan, u32 dev, u16* data) {
    BOOL err = FALSE;
    u32 cmd = AddCheck(AMEXI_IRQ_STATUS);
    u8 status;

    OSWaitSemaphore(&Sem);
    if (EXILock(chan, dev, NULL)) {
        if (EXISelect(chan, dev, EXI_FREQ_16M)) {
            err |= !EXIImm(chan, &cmd, 4, EXI_WRITE, NULL);
            err |= !EXISync(chan);
            err |= !EXIImm(chan, &status, 1, EXI_READ, NULL);
            err |= !EXISync(chan);
            if (status != AMEXI_ACK_IRQ) {
                err = TRUE;
            } else {
                err |= !EXIImmEx(chan, data, 2, EXI_READ);
                err |= !EXISync(chan);
            }
            err |= !EXIDeselect(chan);
        } else {
            err = TRUE;
        }
        err |= !EXIUnlock(chan);
    } else {
        err = TRUE;
    }
    OSSignalSemaphore(&Sem);
    return !err;
}

/* Clears the given interrupt bits. */
BOOL AmExi_AckIrq(s32 chan, u32 dev, u16 data) {
    BOOL err = FALSE;
    u32 cmd = AddCheck(AMEXI_IRQ_ACK | (data << 8));
    u8 status;

    OSWaitSemaphore(&Sem);
    if (EXILock(chan, dev, NULL)) {
        if (EXISelect(chan, dev, EXI_FREQ_16M)) {
            err |= !EXIImm(chan, &cmd, 4, EXI_WRITE, NULL);
            err |= !EXISync(chan);
            err |= !EXIImm(chan, &status, 1, EXI_READ, NULL);
            err |= !EXISync(chan);
            if (status != AMEXI_ACK_IRQ) {
                err = TRUE;
            }
            err |= !EXIDeselect(chan);
        } else {
            err = TRUE;
        }
        err |= !EXIUnlock(chan);
    } else {
        err = TRUE;
    }
    OSSignalSemaphore(&Sem);
    return !err;
}

/* Sets or reads which baseboard interrupts are enabled. */
BOOL AmExi_WriteIrqMask(s32 chan, u32 dev, u16 data) {
    BOOL err = FALSE;
    u32 cmd = AddCheck(AMEXI_IRQ_MASK_W | (data << 8));
    u8 status;

    OSWaitSemaphore(&Sem);
    if (EXILock(chan, dev, NULL)) {
        if (EXISelect(chan, dev, EXI_FREQ_16M)) {
            err |= !EXIImm(chan, &cmd, 4, EXI_WRITE, NULL);
            err |= !EXISync(chan);
            err |= !EXIImm(chan, &status, 1, EXI_READ, NULL);
            err |= !EXISync(chan);
            if (status != AMEXI_ACK_IRQ) {
                err = TRUE;
            }
            err |= !EXIDeselect(chan);
        } else {
            err = TRUE;
        }
        err |= !EXIUnlock(chan);
    } else {
        err = TRUE;
    }
    OSSignalSemaphore(&Sem);
    return !err;
}

/* Reads the baseboard's interrupt mask (16 bits). */
BOOL AmExi_ReadIrqMask(s32 chan, u32 dev, u16* data) {
    BOOL err = FALSE;
    u32 cmd = AddCheck(AMEXI_IRQ_MASK_R);
    u8 status;

    OSWaitSemaphore(&Sem);
    if (EXILock(chan, dev, NULL)) {
        if (EXISelect(chan, dev, EXI_FREQ_16M)) {
            err |= !EXIImm(chan, &cmd, 4, EXI_WRITE, NULL);
            err |= !EXISync(chan);
            err |= !EXIImm(chan, &status, 1, EXI_READ, NULL);
            err |= !EXISync(chan);
            if (status != AMEXI_ACK_IRQ) {
                err = TRUE;
            } else {
                err |= !EXIImmEx(chan, data, 2, EXI_READ);
                err |= !EXISync(chan);
            }
            err |= !EXIDeselect(chan);
        } else {
            err = TRUE;
        }
        err |= !EXIUnlock(chan);
    } else {
        err = TRUE;
    }
    OSSignalSemaphore(&Sem);
    return !err;
}

/* Writes the baseboard's control word. */
BOOL AmExi_WriteControl(s32 chan, u32 dev, u16 data) {
    BOOL err = FALSE;
    u32 cmd = AddCheck(AMEXI_CONTROL | (data << 8));
    u8 status;

    OSWaitSemaphore(&Sem);
    if (EXILock(chan, dev, NULL)) {
        if (EXISelect(chan, dev, EXI_FREQ_16M)) {
            err |= !EXIImm(chan, &cmd, 4, EXI_WRITE, NULL);
            err |= !EXISync(chan);
            err |= !EXIImm(chan, &status, 1, EXI_READ, NULL);
            err |= !EXISync(chan);
            if (status != AMEXI_ACK_IRQ) {
                err = TRUE;
            }
            err |= !EXIDeselect(chan);
        } else {
            err = TRUE;
        }
        err |= !EXIUnlock(chan);
    } else {
        err = TRUE;
    }
    OSSignalSemaphore(&Sem);
    return !err;
}

/* Sets the handler for the baseboard's EXI interrupt. */
void AmExi_SetExiCallback(s32 chan, EXICallback callback) {
    EXISetExiCallback(chan, callback);
}
