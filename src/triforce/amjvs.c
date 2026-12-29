/* Triforce JVS I/O manager: brings up the JVS nodes, queues their output
 * requests and keeps the switch, coin and analog inputs of each frame. */
#include <triforce/amjvs_internal.h>
/* A file setting: the unit is built with an unroll budget of 16 instructions. */
#pragma opt_unroll_instr_count 16
#include "triforce/amjvs.h"
#include "triforce/jvs_result.h"

JvsMgr g_amJvs;
/* MWCC emits small data in reverse order of definition. */
u32 g_amJvsInitTimer;
u32 g_amJvsInitNode;
s16 g_amJvsCoinBuf[4];

/* The public calls below take the lock around their NoLock or inline
 * version. AmJvs_SetGpOut: see AmJvs_SetGpOutNoLock. */
s32 AmJvs_SetGpOut(s32 node, u8 n, u8* data) {
    OSSemaphore* sem = &Mgr.sem;
    s32 ret;

    OSWaitSemaphore(sem);
    ret = AmJvs_SetGpOutNoLock(node, n, data);
    OSSignalSemaphore(sem);
    return ret;
}

/* Queues n bytes of general-purpose output (lamps and the like) for node's
 * next request. 1 for a bad node or size, 4 if already queued this frame or
 * the node's buffer (256 bytes) is full. */
s32 AmJvs_SetGpOutNoLock(s32 node, u8 n, u8* data) {
    u8* count = Jvs_GetNodeCountPtr();
    JvsNode* nodes = Jvs_GetNodes();
    JvsMgrNode* m;
    u32 used;
    u8* p;

    if (node < 1 || node > *count || data == NULL) {
        return 1;
    }
    if (nodes[node].gpOut == 0 || n < 1 || n > (u32)(((nodes[node].gpOut + 7) & ~7) / 8)) {
        return 1;
    }
    m = &Mgr.node[node];
    if ((m->flags & AMJVS_BIT(JVS_CMD_OUTPUT1)) || m->used + n > 0x100) {
        return 4;
    }
    m->flags |= AMJVS_BIT(JVS_CMD_OUTPUT1);
    used = m->used;
    m->used = used + ((n + 1) & ~1);
    p = &m->buf[used];
    m->arg[AMJVS_SLOT(JVS_CMD_OUTPUT1)] = n;
    m->data[AMJVS_SLOT(JVS_CMD_OUTPUT1)] = p;
    memcpy(p, data, n);
    return 0;
}

/* Analog channel ch of node (16 bits, big-endian in the reply), or
 * 0x80000000 for a bad node or channel. */
s32 AmJvs_GetAnalog(s32 node, u32 ch) {
    OSSemaphore* sem = &Mgr.sem;
    u8* count;
    JvsNode* nodes;
    s32 ret;
    u8* p;

    OSWaitSemaphore(sem);
    count = Jvs_GetNodeCountPtr();
    nodes = Jvs_GetNodes();
    if (node < 1 || node > *count) {
        ret = 0x80000000;
    } else {
        p = nodes[node].analog;
        if ((u8)ch > (u32)(nodes[node].analogCh - 1)) {
            ret = 0x80000000;
        } else {
            ret = p[((ch << 1) & 0x1FE) + 1] | (p[((ch << 1) & 0x1FE)] << 8);
        }
    }
    OSSignalSemaphore(sem);
    return ret;
}

/* Node's analog channel count and bits per channel (1 for a bad node). */
s32 AmJvs_GetAnalogInfo(s32 node, u8* chans, u8* bits) {
    OSSemaphore* sem = &Mgr.sem;
    u8* count;
    JvsNode* nodes;
    s32 ret;

    OSWaitSemaphore(sem);
    count = Jvs_GetNodeCountPtr();
    nodes = Jvs_GetNodes();
    if (node < 1 || node > *count) {
        ret = 1;
    } else {
        if (chans != NULL) {
            *chans = nodes[node].analogCh;
        }
        if (bits != NULL) {
            *bits = nodes[node].analogBits;
        }
        ret = 0;
    }
    OSSignalSemaphore(sem);
    return ret;
}

/* See AmJvs_DecCoinNoLock. */
s32 AmJvs_DecCoin(s32 node, u8 idx, s16 v) {
    OSSemaphore* sem = &Mgr.sem;
    s32 ret;

    OSWaitSemaphore(sem);
    ret = AmJvs_DecCoinNoLock(node, idx, v);
    OSSignalSemaphore(sem);
    return ret;
}

/* Queues "decrease coin counter idx by v" for node's next request; codes as
 * AmJvs_SetGpOutNoLock. */
s32 AmJvs_DecCoinNoLock(s32 node, u8 idx, s16 v) {
    u8* count = Jvs_GetNodeCountPtr();
    JvsNode* nodes = Jvs_GetNodes();
    JvsMgrNode* m;
    u32 used;
    s16* p;

    if (node < 1 || node > *count) {
        return 1;
    }
    if (nodes[node].coinSlots == 0 || (u8)idx < 1 || (u8)idx > (u32)(nodes[node].coinSlots + nodes[node].cardSlots)) {
        return 1;
    }
    m = &Mgr.node[node];
    if ((m->flags & AMJVS_BIT(JVS_CMD_COIN_DECREASE)) || m->used + 2 > 0x100) {
        return 4;
    }
    m->flags |= AMJVS_BIT(JVS_CMD_COIN_DECREASE);
    used = m->used;
    m->used = used + 2;
    p = (s16*)&m->buf[used];
    m->arg[AMJVS_SLOT(JVS_CMD_COIN_DECREASE)] = idx;
    m->data[AMJVS_SLOT(JVS_CMD_COIN_DECREASE)] = p;
    *p = v;
    return 0;
}

/* See ReadCoins. */
s32 AmJvs_GetCoins(s32 node, s16** out, u8* count) {
    OSSemaphore* sem = &Mgr.sem;
    s32 ret;

    OSWaitSemaphore(sem);
    ret = AmJvs_GetCoinsNoLock(node, out, count);
    OSSignalSemaphore(sem);
    return ret;
}

/* The coin counters of node (up to 4, as host-order values in CoinBuf).
 * 5 while the node has not answered yet. */
static inline s32 ReadCoins(s32 node, s16** out, u8* chans) {
    u8* count = Jvs_GetNodeCountPtr();
    JvsNode* nodes = Jvs_GetNodes();
    u8* p;
    u32 n;
    s16* dst;

    if (node < 1 || node > *count || out == NULL) {
        return 1;
    }
    if (chans != NULL) {
        *chans = nodes[node].coinSlots;
    }
    n = 4;
    if (nodes[node].coinSlots <= 4) {
        n = nodes[node].coinSlots;
    }
    p = nodes[node].coin;
    if (p == (u8*)nodes) {
        return 5;
    }
    dst = CoinBuf;
    {
        u32 i;
        for (i = 0; i < n; i++) {
            *dst++ = (p[0] << 8) | p[1];
            p += 2;
        }
    }
    *out = CoinBuf;
    return 0;
}

/* The up-counting loop gives the target's cmplwi/ble guard; the unit's
   unroll budget (16, set at the top) makes MWCC unroll it 4x
   (srwi. 2 / andi. 3) instead of 8x. */
s32 AmJvs_GetCoinsNoLock(s32 node, s16** out, u8* chans) {
    return ReadCoins(node, out, chans);
}

/* Coin counter ch of node (coin and card slots), or 0x80000000. */
s32 AmJvs_GetCoin(s32 node, u32 ch) {
    OSSemaphore* sem = &Mgr.sem;
    u8* count;
    JvsNode* nodes;
    s32 ret;
    u8* p;

    OSWaitSemaphore(sem);
    count = Jvs_GetNodeCountPtr();
    nodes = Jvs_GetNodes();
    if (node < 1 || node > *count) {
        ret = 0x80000000;
    } else {
        p = nodes[node].coin;
        if ((u8)ch > (u32)(nodes[node].coinSlots + nodes[node].cardSlots - 1)) {
            ret = 0x80000000;
        } else {
            ret = p[((ch << 1) & 0x1FE) + 1] | (p[((ch << 1) & 0x1FE)] << 8);
        }
    }
    OSSignalSemaphore(sem);
    return ret;
}

/* Node's coin slot count. */
s32 AmJvs_GetCoinSlotCount(s32 node, u8* chans) {
    OSSemaphore* sem = &Mgr.sem;
    u8* count;
    JvsNode* nodes;
    s32 ret;

    OSWaitSemaphore(sem);
    count = Jvs_GetNodeCountPtr();
    nodes = Jvs_GetNodes();
    if (node < 1 || node > *count) {
        ret = 1;
    } else {
        if (chans != NULL) {
            *chans = nodes[node].coinSlots;
        }
        ret = 0;
    }
    OSSignalSemaphore(sem);
    return ret;
}

/* The switch reply of node: sw[0] the system byte, then each player's
 * bytes. 5 while the node has not answered yet. */
s32 AmJvs_GetSwitches(s32 node, u8** sw, u8* players, u8* bits) {
    OSSemaphore* sem = &Mgr.sem;
    u8* count;
    JvsNode* nodes;
    s32 ret;

    OSWaitSemaphore(sem);
    count = Jvs_GetNodeCountPtr();
    nodes = Jvs_GetNodes();
    if (node < 1 || node > *count || sw == NULL) {
        ret = 1;
    } else {
        *sw = nodes[node].sw;
        if (*sw == (u8*)nodes) {
            ret = 5;
        } else {
            if (players != NULL) {
                *players = nodes[node].players;
            }
            if (bits != NULL) {
                *bits = nodes[node].swBits;
            }
            ret = 0;
        }
    }
    OSSignalSemaphore(sem);
    return ret;
}

/* Switch byte byte of player (0xFF: the system byte), or 0x80000000. */
static inline s32 ReadSwitch(s32 node, u8 player, u8 byte) {
    s32 ret;
    u8* count;
    JvsNode* nodes;
    u8* p;
    u8 bytes;
    count = Jvs_GetNodeCountPtr();
    nodes = Jvs_GetNodes();
    if (node < 1 || node > *count) {
        ret = 0x80000000;
    } else {
        p = nodes[node].sw;
        bytes = (nodes[node].swBits + 7) / 8;
        if (player == 0xFF) {
            ret = p[0];
        } else if (player > (u32)(nodes[node].players - 1) || byte > (u32)(bytes - 1)) {
            ret = 0x80000000;
        } else {
            ret = p[1 + byte + player * bytes];
        }
    }
    return ret;
}

/* See ReadSwitch. */
s32 AmJvs_GetSwitchByte(s32 node, u8 player, u8 byte) {
    OSSemaphore* sem = &Mgr.sem;
    s32 ret;
    OSWaitSemaphore(sem);
    ret = ReadSwitch(node, player, byte);
    OSSignalSemaphore(sem);
    return ret;
}

/* Node's player count and switch bits per player. */
s32 AmJvs_GetSwitchInfo(s32 node, u8* players, u8* bits) {
    OSSemaphore* sem = &Mgr.sem;
    u8* count;
    JvsNode* nodes;
    s32 ret;

    OSWaitSemaphore(sem);
    count = Jvs_GetNodeCountPtr();
    nodes = Jvs_GetNodes();
    if (node < 1 || node > *count) {
        ret = 1;
    } else {
        if (players != NULL) {
            *players = nodes[node].players;
        }
        if (bits != NULL) {
            *bits = nodes[node].swBits;
        }
        ret = 0;
    }
    OSSignalSemaphore(sem);
    return ret;
}

/* Sets the baseboard outputs sent with the next AmJvs_Update. */
s32 AmJvs_SetBaseOutput(JvsOutCfg* out) {
    s32 ret;
    OSSemaphore* sem = &Mgr.sem;

    OSWaitSemaphore(sem);
    if (out == NULL) {
        ret = 1;
    } else {
        ret = 0;
        Mgr.outPending = TRUE;
        Mgr.out = *out;
    }
    OSSignalSemaphore(sem);
    return ret;
}

/* The baseboard's status byte (reply 0x10). */
u8 AmJvs_GetBaseStatus(void) {
    return *Jvs_GetBaseStatusPtr();
}

/* How many I/O nodes got an address. */
u8 AmJvs_GetNodeCount(void) {
    return *Jvs_GetNodeCountPtr();
}

/* Node's error counts (see UpdateErrorStats). */
s32 AmJvs_GetErrorStats(s32 node, JvsStats* out) {
    OSSemaphore* sem;

    if (node < 0 || node > 16 || out == NULL) {
        return 1;
    }
    sem = &Mgr.sem;
    OSWaitSemaphore(sem);
    *out = Mgr.node[node].err;
    OSSignalSemaphore(sem);
    return 0;
}

/* Counts this frame's JVS errors per node from the event queue: total,
 * frames with errors (runs) and the current streak. With filter the errors
 * expected while the bus starts (reset and address with no reply, the main
 * board id) are left out. */
static inline void UpdateErrorStats(BOOL filter) {
    s32 n;
    OSSemaphore* sem = &Mgr.sem;
    JvsStats* st;
    JvsEvent ev;
    u32 i;
    JvsMgr* m;

    OSWaitSemaphore(sem);
    m = &Mgr;
    for (i = 0; i < 16; i++) {
        m->node[i].err.count = 0;
    }
    if (Jvs_GetEventCount() != 0) {
        for (n = Jvs_GetEventCount(); n > 0; n--) {
            ev = Jvs_PopEvent();
            if (!filter || !((ev.node == 0 && ev.cmd == JVS_CMD_RESET && (ev.err & 8)) ||
                             (ev.node == 0 && ev.cmd == JVS_CMD_SET_ADDRESS && (ev.err & 8)) || (ev.cmd == JVS_CMD_MAIN_BOARD_ID && (ev.err & 0x40))))
            {
                st = &Mgr.node[ev.node].err;
                st->total++;
                st->count++;
            }
        }
    }
    for (i = 0; i < 16; m = (JvsMgr*)((u8*)m + sizeof(JvsMgrNode)), i++) {
        st = &m->node[0].err;
        if (st->count > 0) {
            st->runs++;
            st->streak++;
        } else {
            st->streak = 0;
        }
    }
    OSSignalSemaphore(sem);
}

void AmJvs_UpdateErrorStats(BOOL filter) {
    UpdateErrorStats(filter);
}

/* Hands the reply to a vendor command (0x60-0x7F) to its handler. No
 * handler is registered in this game. */
s32 AmJvs_DispatchVendorReply(u8 node, u8 idx) {
    JvsCmd* c = Jvs_GetCmdState();
    s32 cur = c->cur[node];
    u32 resp;
    JvsHandler fn;

    resp = (u32)c->req[cur][node].reply[idx];
    idx = c->req[cur][node].cmd[idx];
    if ((s32)idx < 0x60 || (s32)idx > 0x7F) {
        return 0;
    }
    fn = Mgr.handler[(u8)idx - 0x60].fn;
    if (fn == NULL) {
        return 0;
    }
    return fn(node, idx, resp);
}

/* The reply length registered for raw command cmd (0x20-0x3F), 0 if none. */
static inline u8 HandlerRlen(s32 cmd) {
    if (cmd < 0x20 || cmd > 0x3F || Mgr.handler[cmd - 0x20].fn == NULL) {
        return 0;
    }
    return Mgr.handler[cmd - 0x20].rlen;
}

/* Builds node's request for this frame: the inputs it has (switches, coins,
 * analog, ...) and whatever outputs and counter changes were queued, then
 * clears the queue. 5 before the bus is up, 1 if the request did not fit. */
s32 AmJvs_QueueNodeRequests(s32 node) {
    JvsNode* nodes = Jvs_GetNodes();
    JvsMgrNode* m;
    OSSemaphore* sem;
    BOOL ok = TRUE;
    s32 i;
    BOOL r;

    if (!Mgr.ready) {
        return 5;
    }
    sem = &Mgr.sem;
    OSWaitSemaphore(sem);
    JvsReq_Begin(node);
    m = &Mgr.node[node];
    if (m->flags & AMJVS_BIT(JVS_CMD_SWITCH_INPUT)) {
        ok = ok && JvsReq_SwitchInput(nodes[node].players, (nodes[node].swBits + 7) >> 3);
    }
    if (m->flags & AMJVS_BIT(JVS_CMD_COIN_INPUT)) {
        ok = ok && JvsReq_CoinInput(nodes[node].coinSlots + nodes[node].cardSlots);
    }
    if (m->flags & AMJVS_BIT(JVS_CMD_ANALOG_INPUT)) {
        ok = ok && JvsReq_AnalogInput(nodes[node].analogCh);
    }
    if (m->flags & AMJVS_BIT(JVS_CMD_ROTARY_INPUT)) {
        ok = ok && JvsReq_RotaryInput(nodes[node].rotaryCh);
    }
    if (m->flags & AMJVS_BIT(JVS_CMD_KEYCODE_INPUT)) {
        ok = ok && JvsReq_KeycodeInput();
    }
    if (m->flags & AMJVS_BIT(JVS_CMD_SCREEN_POS_INPUT)) {
        ok = ok && JvsReq_ScreenPosInput(nodes[node].screenPos);
    }
    if (m->flags & AMJVS_BIT(JVS_CMD_MISC_SWITCH_INPUT)) {
        ok = ok && JvsReq_MiscSwitchInput(((nodes[node].miscSw + 7) & ~7) / 8);
    }
    if (m->flags & AMJVS_BIT(JVS_CMD_REMAINING_PAYOUT)) {
        ok = ok && JvsReq_RemainingPayout(nodes[node].hopperCh);
    }
    if (m->flags & AMJVS_BIT(JVS_CMD_COIN_DECREASE)) {
        r = FALSE;
        if (ok && JvsReq_CoinDecrease(m->arg[AMJVS_SLOT(JVS_CMD_COIN_DECREASE)], *(u16*)m->data[AMJVS_SLOT(JVS_CMD_COIN_DECREASE)])) {
            r = TRUE;
        }
        ok = r;
    }
    if (m->flags & AMJVS_BIT(JVS_CMD_PAYOUT_INCREASE)) {
        r = FALSE;
        if (ok && JvsReq_PayoutIncrease(m->arg[AMJVS_SLOT(JVS_CMD_PAYOUT_INCREASE)], *(u16*)m->data[AMJVS_SLOT(JVS_CMD_PAYOUT_INCREASE)])) {
            r = TRUE;
        }
        ok = r;
    }
    if (m->flags & AMJVS_BIT(JVS_CMD_OUTPUT1)) {
        r = FALSE;
        if (ok && JvsReq_Output1(m->arg[AMJVS_SLOT(JVS_CMD_OUTPUT1)], m->data[AMJVS_SLOT(JVS_CMD_OUTPUT1)])) {
            r = TRUE;
        }
        ok = r;
    }
    if (m->flags & AMJVS_BIT(JVS_CMD_ANALOG_OUTPUT)) {
        r = FALSE;
        if (ok && JvsReq_AnalogOutput(m->arg[AMJVS_SLOT(JVS_CMD_ANALOG_OUTPUT)], m->data[AMJVS_SLOT(JVS_CMD_ANALOG_OUTPUT)])) {
            r = TRUE;
        }
        ok = r;
    }
    if (m->flags & AMJVS_BIT(JVS_CMD_CHAR_OUTPUT)) {
        r = FALSE;
        if (ok && JvsReq_CharOutput(m->arg[AMJVS_SLOT(JVS_CMD_CHAR_OUTPUT)], m->data[AMJVS_SLOT(JVS_CMD_CHAR_OUTPUT)])) {
            r = TRUE;
        }
        ok = r;
    }
    if (m->flags & AMJVS_BIT(JVS_CMD_COIN_INCREASE)) {
        r = FALSE;
        if (ok && JvsReq_CoinIncrease(m->arg[AMJVS_SLOT(JVS_CMD_COIN_INCREASE)], *(u16*)m->data[AMJVS_SLOT(JVS_CMD_COIN_INCREASE)])) {
            r = TRUE;
        }
        ok = r;
    }
    if (m->flags & AMJVS_BIT(JVS_CMD_PAYOUT_DECREASE)) {
        r = FALSE;
        if (ok && JvsReq_PayoutDecrease(m->arg[AMJVS_SLOT(JVS_CMD_PAYOUT_DECREASE)], *(u16*)m->data[AMJVS_SLOT(JVS_CMD_PAYOUT_DECREASE)])) {
            r = TRUE;
        }
        ok = r;
    }
    if (m->flags & AMJVS_BIT(JVS_CMD_OUTPUT2)) {
        r = FALSE;
        if (ok && JvsReq_Output2(m->arg[AMJVS_SLOT(JVS_CMD_OUTPUT2)], *(u8*)m->data[AMJVS_SLOT(JVS_CMD_OUTPUT2)])) {
            r = TRUE;
        }
        ok = r;
    }
    if (m->flags & AMJVS_BIT(JVS_CMD_OUTPUT3)) {
        r = FALSE;
        if (ok && JvsReq_Output3(m->arg[AMJVS_SLOT(JVS_CMD_OUTPUT3)], *(u8*)m->data[AMJVS_SLOT(JVS_CMD_OUTPUT3)])) {
            r = TRUE;
        }
        ok = r;
    }
    for (i = 0x20; i <= 0x3F; i++) {
        if (m->rawMask & (1 << (i - 0x20))) {
            ok = (ok != 0) && (JvsReq_Raw(m->arg[i], m->data[i], HandlerRlen(i)) != 0);
        }
    }
    JvsReq_End();
    m->flags &= AMJVS_POLLED_BITS;
    m->rawMask = 0;
    memset(m->arg, 0, sizeof(m->arg));
    memset(m->data, 0, sizeof(m->data));
    m->used = 0;
    memset(m->buf, 0, sizeof(m->buf));
    OSSignalSemaphore(sem);
    return !ok;
}

/* Once a frame: queues every node's request and the baseboard outputs
 * (when the output settings' first byte is 0x20), runs the UART and sends
 * the frame. The analog read (0x14) is never asked for: nothing sets
 * analogPending. */
s32 AmJvs_Update(void) {
    u8* count = Jvs_GetNodeCountPtr();
    OSSemaphore* sem;
    JvsMgr* mgr;
    s32 i;
    s32 ret;

    JvsTx_Begin();
    BaseReq_GetStatus();
    for (i = 1; i <= *count; i++) {
        AmJvs_QueueNodeRequests(i);
    }
    sem = &Mgr.sem;
    OSWaitSemaphore(sem);
    mgr = &Mgr;
    if (mgr->outPending) {
        mgr->outPending = FALSE;
        if (mgr->out.data[0] == 0x20) {
            BaseReq_SetOutputReg(1, mgr->out.data[1] & 0x3F);
            BaseReq_SetOutputReg(0, mgr->out.data[2]);
            BaseReq_SetOutputReg(7, mgr->out.data[3]);
            BaseReq_SetOutputReg(8, mgr->out.data[4]);
            BaseReq_SetOutputReg(9, mgr->out.data[5]);
        }
    }
    if (Mgr.analogPending) {
        Mgr.analogPending = FALSE;
        BaseReq_GetAnalog();
    }
    OSSignalSemaphore(sem);
    ret = AmUart_Update();
    JvsTx_Finish();
    Jvs_GetTxState();
    JvsTx_Send();
    AmJvs_UpdateErrorStats(FALSE);
    return ret == 0 ? 0 : ret;
}

/* AmJvs_InitStep's states: reset the bus, give each node an address while
 * the baseboard reports the sense line (bit 0 of reply 0x10's second byte), then ask
 * every node for its identity, versions and features. */
enum AmJvsInitState {
    AMJVS_INIT_START,
    AMJVS_INIT_RESET,
    AMJVS_INIT_WAIT_RESET,
    AMJVS_INIT_WAIT_SENSE,
    AMJVS_INIT_SET_ADDRESS,
    AMJVS_INIT_WAIT_ADDRESS,
    AMJVS_INIT_IDENT,
    AMJVS_INIT_QUERY,
    AMJVS_INIT_BOARD_ID,
    AMJVS_INIT_FEATURES,
    AMJVS_INIT_FINISH,
    AMJVS_INIT_DONE
};

#define NEXT_STATE()  \
    Mgr.state++;      \
    InitTimer = 0;    \
    InitNode = 0


/* One step of bringing up the JVS bus (call until it returns 0; 5 means not
 * yet): reset, address the nodes one by one along the sense line, then ask
 * each for its identity, versions and features, and poll the inputs each
 * one has. */
s32 AmJvs_InitStep(void) {
    u8* res = Jvs_GetTxResultPtr();
    u8* count = Jvs_GetNodeCountPtr();
    JvsNode* nodes = Jvs_GetNodes();
    OSSemaphore* sem;
    JvsFeatures* n;
    u32 bits;

    if (Mgr.ready) {
        return 0;
    }
    sem = &Mgr.sem;
    OSWaitSemaphore(sem);
    switch (Mgr.state) {
    case AMJVS_INIT_START:
        JvsCmd_Init(AmJvs_DispatchVendorReply);
        NEXT_STATE();
        break;
    case AMJVS_INIT_RESET:
        InitTimer++;
        JvsTx_Begin();
        BaseReq_GetStatus();
        JvsReq_Begin(0);
        JvsReq_Reset();
        JvsReq_End();
        JvsTx_Finish();
        JvsTx_Send();
        if (InitTimer >= 2) {
            NEXT_STATE();
        }
        break;
    case AMJVS_INIT_WAIT_RESET:
        InitTimer++;
        JvsTx_Begin();
        BaseReq_GetStatus();
        JvsTx_Finish();
        JvsTx_Send();
        if (InitTimer >= 60) {
            NEXT_STATE();
        }
        break;
    case AMJVS_INIT_WAIT_SENSE:
        InitTimer++;
        if (!(res[JVSRES_STATUS_LO] & 1)) {
            JvsTx_Begin();
            BaseReq_GetStatus();
            JvsTx_Finish();
            JvsTx_Send();
            break;
        }
        Mgr.state++;
        InitTimer = 0;
        InitNode = 0;
    case AMJVS_INIT_SET_ADDRESS:
        if (InitTimer++ == 0 && InitNode == 0) {
            InitNode = 1;
        }
        if (InitNode < 16 && (res[JVSRES_STATUS_LO] & 1) && *count == InitNode - 1) {
            JvsTx_Begin();
            JvsReq_Begin(0);
            JvsReq_SetAddress(InitNode);
            JvsReq_End();
            JvsTx_Finish();
            JvsTx_Send();
            InitTimer = 0;
            Mgr.state++;
            break;
        }
        Mgr.state = AMJVS_INIT_IDENT;
        InitTimer = 0;
        InitNode = 0;
        break;
    case AMJVS_INIT_WAIT_ADDRESS:
        InitTimer++;
        JvsTx_Begin();
        BaseReq_GetStatus();
        JvsTx_Finish();
        JvsTx_Send();
        if (InitTimer >= 3) {
            Mgr.state = AMJVS_INIT_SET_ADDRESS;
            InitTimer = 0;
            InitNode++;
        }
        break;
    case AMJVS_INIT_IDENT:
        if (InitTimer++ == 0 && InitNode == 0) {
            InitNode = 1;
        }
        if (InitNode <= *count && InitNode < 16) {
            JvsTx_Begin();
            JvsReq_Begin(InitNode);
            JvsReq_IoIdent();
            JvsReq_End();
            JvsTx_Finish();
            JvsTx_Send();
            InitTimer = 0;
            Mgr.state++;
            break;
        }
        Mgr.state = AMJVS_INIT_FINISH;
        InitTimer = 0;
        InitNode = 0;
        break;
    case AMJVS_INIT_QUERY:
        JvsTx_Begin();
        JvsReq_Begin(InitNode);
        JvsReq_CmdRevision();
        JvsReq_JvsRevision();
        JvsReq_CommVersion();
        JvsReq_FeatureCheck();
        JvsReq_End();
        JvsTx_Finish();
        JvsTx_Send();
        InitTimer = 0;
        Mgr.state++;
        break;
    case AMJVS_INIT_BOARD_ID:
        JvsTx_Begin();
        JvsReq_Begin(InitNode);
        JvsReq_MainBoardId("namco ltd.;GC-AM BASE PCB;Ver1.00;JPN,TRIFORCE");
        JvsReq_End();
        JvsTx_Finish();
        JvsTx_Send();
        InitTimer = 0;
        Mgr.state++;
        break;
    case AMJVS_INIT_FEATURES:
        bits = 0;
        n = (JvsFeatures*)&nodes[InitNode].players;
        if (n->players != 0) {
            bits |= AMJVS_BIT(JVS_CMD_SWITCH_INPUT);
        }
        if (n->coinSlots != 0) {
            bits |= AMJVS_BIT(JVS_CMD_COIN_INPUT);
        }
        if (n->analogCh != 0) {
            bits |= AMJVS_BIT(JVS_CMD_ANALOG_INPUT);
        }
        if (n->rotary != 0) {
            bits |= AMJVS_BIT(JVS_CMD_ROTARY_INPUT);
        }
        if (n->keycode != 0) {
            bits |= AMJVS_BIT(JVS_CMD_KEYCODE_INPUT);
        }
        if (n->screenPos != 0) {
            bits |= AMJVS_BIT(JVS_CMD_SCREEN_POS_INPUT);
        }
        if (n->miscSw != 0) {
            bits |= AMJVS_BIT(JVS_CMD_MISC_SWITCH_INPUT);
        }
        if (n->hopperCh != 0) {
            bits |= AMJVS_BIT(JVS_CMD_REMAINING_PAYOUT);
        }
        Mgr.node[InitNode].flags = bits;
        InitTimer = 0;
        Mgr.state = AMJVS_INIT_IDENT;
        InitNode++;
        break;
    case AMJVS_INIT_FINISH:
        InitTimer++;
        JvsTx_Begin();
        BaseReq_GetStatus();
        JvsTx_Finish();
        JvsTx_Send();
        if (InitTimer >= 2) {
            NEXT_STATE();
            OSSignalSemaphore(sem);
            AmJvs_UpdateErrorStats(TRUE);
            OSWaitSemaphore(sem);
            Mgr.ready = TRUE;
        }
        break;
    }
    OSSignalSemaphore(sem);
    return Mgr.ready ? 0 : 5;
}

s32 AmJvs_Shutdown(void) {
    AmUart_CloseAll();
    return 0;
}

static inline void Delay(void) {
    volatile s32 n = 1666600; /* a busy wait between frames */

    while (n-- != 0) {
    }
}

/* Starts the JVS I/O and waits for the baseboard: its status, versions,
 * serial and board info, default outputs, then the ready bit (bit 4 of
 * reply 0x10's second byte). 2 if the I/O did not start, 3 for an unknown board. */
s32 AmJvs_Init(void) {
    u8* res;

    memset(&Mgr, 0, 0x26EC); /* up to the end of handler[] */
    OSInitSemaphore(&Mgr.sem, 1);
    JvsIo_Init();
    res = Jvs_GetTxResultPtr();
    if (res[JVSRES_RESULT] != 0) {
        return 2;
    }
    if (res[JVSRES_SI_TYPE] != 0x10) {
        return 3;
    }
    switch (res[JVSRES_SI_TYPE + 1] >> 4) {
    case 2:
        return 3;
    default:
        return 3;
    case 1:
        do {
            JvsTx_Begin();
            BaseReq_GetStatus();
            BaseReq_GetFirmVersion();
            BaseReq_GetFpgaVersion();
            BaseReq_GetSerial();
            BaseReq_GetBoardInfo(0x3000);
            JvsTx_Finish();
            JvsTx_Send();
            Delay();
        } while (res[JVSRES_RESULT] != 0);
        JvsTx_Begin();
        BaseReq_SetDefaultOutputs();
        BaseReq_Cmd12(1);
        JvsTx_Finish();
        JvsTx_Send();
        Delay();
        do {
            JvsTx_Begin();
            BaseReq_GetStatus();
            JvsTx_Finish();
            JvsTx_Send();
            Delay();
        } while (!(res[JVSRES_STATUS_LO] & 0x10));
        AmUart_Init();
        return 0;
    }
}

