#include <triforce/amnet_priv.h>

/* ---- amnet_io.c ---- */

s32 NetChan_Reply(u8 ch) {
    s32 ret = 0;
    if (g_amNet.sendHook != NULL) {
        g_amNet.sendHook(ch);
    } else {
        ret = LockedSend(ch);
    }
    return ret;
}

s32 NetChan_Send(u8 id) {
    NetChan* c;
    s32 i;
    s32 n;

    if (id == 0) {
        return 1;
    }
    c = g_amNetChans;
    i = 0;
    for (n = 64; n != 0; n--) {
        if (!(c->tx.flags & 0x80) && c->tx.id == id) {
            return SendChan(i);
        }
        c++;
        i++;
    }
    return 1;
}

void Net_DevWrite(void* buf, u32 addr, u32 len) {
    DevWrite(buf, addr, len);
}

void Net_DevRead(u32 addr, void* buf, u32 len) {
    DevRead(addr, buf, len);
}

u32 Net_GetTimeout(void) {
    return g_amNet.unkC8;
}

u32* Net_GetResetState(void) {
    return &g_amNet.param;
}

s32 Net_SetCallback(u32 idx, void* cb) {
    if (idx > 3) {
        return 1;
    }
    g_amNet.cb[idx] = cb;
    return 0;
}

NetSendHook Net_SetSendHook(NetSendHook hook) {
    NetSendHook old = g_amNet.sendHook;
    g_amNet.sendHook = hook;
    return old;
}

void* Net_SetIrqHook(void* hook) {
    void* old = g_amNet.hookB0;
    g_amNet.hookB0 = hook;
    return old;
}

s32 Net_SetBase(s32 idx, u32 base) {
    if (idx < 0 || idx > 1) {
        return 1;
    }
    g_amNet.base[idx] = base;
    return 0;
}

/* ---- amnet_nm1.c ---- */

/* Wanted flag bits: bit 0 always, the sign bit selects reverse search. */
#define NET_WANT(m) (((m) | 1) & 0x7FFFFFFF)

s32 Net_FindDeviceOfKind(s32 mask, u8 kind, u8* out) {
    s32 rev = mask & 0x80000000;
    NetDev* dev;
    u32 i;

    for (i = 0; i < g_amNet.numDev; i++) {
        if (rev) {
            dev = &g_amNet.dev[g_amNet.numDev - 1 - i];
        } else {
            dev = &g_amNet.dev[i];
        }
        if (dev->kind == kind && NET_WANT(mask) == (NET_WANT(mask) & dev->flags)) {
            if (out != NULL) {
                *out = dev->id;
            }
            return 1;
        }
    }
    return 0;
}

/* ---- amnet_probe.c ---- */

s32 Net_FindDevice(s32 mask, u8* out) {
    u32 want = (mask | 1) & 0x7FFFFFFF;
    s32 rev = mask & 0x80000000;
    NetDev* dev;
    u32 i;

    for (i = 0; i < g_amNet.numDev; i++) {
        if (rev) {
            dev = &g_amNet.dev[g_amNet.numDev - 1 - i];
        } else {
            dev = &g_amNet.dev[i];
        }
        if (want == (want & dev->flags)) {
            if (out != NULL) {
                *out = dev->id;
            }
            return 1;
        }
    }
    return 0;
}

/* ---- amnet_nm2.c ---- */

u32 Net_GetCoinSlotCount(void) {
    u32 ret = 8;
    if (g_amNet.numDev != 0 && FindDev(0x29) != NULL) {
        ret = (u8)(g_amNet.hwFlags & 7);
    }
    return ret;
}

