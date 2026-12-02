#include <triforce/amjvs_internal.h>

static inline u8 HandlerRlen(s32 cmd) {
    if (cmd < 0x20 || cmd > 0x3F || Mgr.handler[cmd - 0x20].fn == NULL) {
        return 0;
    }
    return Mgr.handler[cmd - 0x20].rlen;
}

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
    if (m->flags & 1) {
        ok = ok && JvsReq_SwitchInput(nodes[node].players, (nodes[node].swBits + 7) >> 3);
    }
    if (m->flags & 2) {
        ok = ok && JvsReq_CoinInput(nodes[node].coinSlots + nodes[node].cardSlots);
    }
    if (m->flags & 4) {
        ok = ok && JvsReq_AnalogInput(nodes[node].analogCh);
    }
    if (m->flags & 8) {
        ok = ok && JvsReq_RotaryInput(nodes[node].rotary);
    }
    if (m->flags & 0x10) {
        ok = ok && JvsReq_KeycodeInput();
    }
    if (m->flags & 0x20) {
        ok = ok && JvsReq_ScreenPosInput(nodes[node].screenPos);
    }
    if (m->flags & 0x40) {
        ok = ok && JvsReq_MiscSwitchInput(((nodes[node].miscSw + 7) & ~7) / 8);
    }
    if (m->flags & 0x4000) {
        ok = ok && JvsReq_RemainingPayout(nodes[node].hopperCh);
    }
    if (m->flags & 0x10000) {
        r = FALSE;
        if (ok && JvsReq_CoinDecrease(m->arg[16], *(u16*)m->data[16])) {
            r = TRUE;
        }
        ok = r;
    }
    if (m->flags & 0x20000) {
        r = FALSE;
        if (ok && JvsReq_PayoutIncrease(m->arg[17], *(u16*)m->data[17])) {
            r = TRUE;
        }
        ok = r;
    }
    if (m->flags & 0x40000) {
        r = FALSE;
        if (ok && JvsReq_Output1(m->arg[18], m->data[18])) {
            r = TRUE;
        }
        ok = r;
    }
    if (m->flags & 0x80000) {
        r = FALSE;
        if (ok && JvsReq_AnalogOutput(m->arg[19], m->data[19])) {
            r = TRUE;
        }
        ok = r;
    }
    if (m->flags & 0x100000) {
        r = FALSE;
        if (ok && JvsReq_CharOutput(m->arg[20], m->data[20])) {
            r = TRUE;
        }
        ok = r;
    }
    if (m->flags & 0x200000) {
        r = FALSE;
        if (ok && JvsReq_CoinIncrease(m->arg[21], *(u16*)m->data[21])) {
            r = TRUE;
        }
        ok = r;
    }
    if (m->flags & 0x400000) {
        r = FALSE;
        if (ok && JvsReq_PayoutDecrease(m->arg[22], *(u16*)m->data[22])) {
            r = TRUE;
        }
        ok = r;
    }
    if (m->flags & 0x800000) {
        r = FALSE;
        if (ok && JvsReq_Output2(m->arg[23], *(u8*)m->data[23])) {
            r = TRUE;
        }
        ok = r;
    }
    if (m->flags & 0x1000000) {
        r = FALSE;
        if (ok && JvsReq_Output3(m->arg[24], *(u8*)m->data[24])) {
            r = TRUE;
        }
        ok = r;
    }
    for (i = 0x20; i <= 0x3F; i++) {
        if (m->rawMask & (1 << (i - 0x20))) {
            ok = (ok != 0) && (JvsReq_Raw(m->arg[i], m->data[i], HandlerRlen(i)) != 0);
        }
    }
    fn_802854B0();
    m->flags &= 0xFFFF;
    m->rawMask = 0;
    memset(m->arg, 0, sizeof(m->arg));
    memset(m->data, 0, sizeof(m->data));
    m->used = 0;
    memset(m->buf, 0, sizeof(m->buf));
    OSSignalSemaphore(sem);
    return !ok;
}
