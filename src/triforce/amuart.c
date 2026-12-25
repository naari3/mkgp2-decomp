/* Triforce JVS-side serial channels: two receive rings filled by the JVS
 * I/O layer, drained into a scratch buffer and forwarded each frame. */
#include <dolphin.h>
#include "triforce/amuart.h"
#include <string.h>

#include <triforce/amuart_private.h>

/* jvsio.c's ring functions as this unit sees them: jvsio_access.h returns the rings as JvsRing *, this unit walks them as its JvsPort (checked 12-25). */
extern u8 JvsRing_GetByte(u8 ch);
extern u16 JvsRing_Count(u8 ch);
extern void JvsRing_Init(u8 ch, u8* buf, u16 size);
extern BOOL BaseReq_UartWrite(u8 ch, u8* data, u8 len);
extern BOOL BaseReq_UartStatus(u8 ch, u8 v);
extern BOOL BaseReq_UartConfig1(u8 a, u8 b, u8 c, u8 d, u8 e, u8 f);
extern BOOL BaseReq_UartConfig0(u8 a, u8 b, u8 c);
extern JvsPort* Jvs_GetRings(void);
extern u8* Jvs_GetTxResultPtr(void);

static inline s32 RingCount(s32 ch, s32* n) {
    UartChan* c;

    if (ch < 0 || ch > 1 || n == NULL) {
        return 1;
    }
    c = &g_amUart.chan[ch];
    if (c->head >= c->tail) {
        *n = c->head - c->tail;
    } else {
        *n = c->size + c->head - c->tail;
    }
    return 0;
}

static inline s32 RingRead(s32 ch, u8* dst, s32 len) {
    UartChan* c = &g_amUart.chan[ch];
    s32 n;

    if (ch < 0 || ch > 1) {
        return 1;
    }
    while (c->tail + len >= c->size) {
        memcpy(dst, c->buf + c->tail, c->size - c->tail);
        n = c->size - c->tail;
        c->tail = 0;
        len -= n;
        dst += n;
    }
    memcpy(dst, c->buf + c->tail, len);
    c->tail += len;
    return 0;
}

static inline s32 UartRead(s32 ch, u8* dst, s32* len) {
    s32 n;

    if (ch < 0 || ch > 1) {
        return 1;
    }
    if (RingCount(ch, &n)) {
        return 1;
    }
    if (n < *len) {
        *len = n;
    }
    if (RingRead(ch, dst, *len)) {
        return 1;
    }
    return 0;
}

u8 AmUart_GetByte(s32 ch) {
    u8 ret;
    OSSemaphore* sem = &g_amUart.sem;

    OSWaitSemaphore(sem);
    if (ch < 0 || ch > 1) {
        ret = 0;
    } else {
        ret = JvsRing_GetByte(ch);
    }
    OSSignalSemaphore(sem);
    return ret;
}

s32 AmUart_GetRxCount(s32 ch, s32* out) {
    s32 ret;
    OSSemaphore* sem = &g_amUart.sem;
    u16 n;

    OSWaitSemaphore(sem);
    if (ch < 0 || ch > 1 || out == NULL) {
        ret = 1;
    } else {
        n = JvsRing_Count(ch);
        if (n == 0xFFFF) {
            ret = 1;
            *out = 0;
        } else {
            *out = n;
            ret = 0;
        }
    }
    OSSignalSemaphore(sem);
    return ret;
}

s32 AmUart_PutByte(s32 ch, u8 b) {
    OSSemaphore* sem = &g_amUart.sem;
    s32 ret;
    s32 n;
    UartChan* c;

    OSWaitSemaphore(sem);
    if (RingCount(ch, &n)) {
        ret = 1;
    } else {
        c = &g_amUart.chan[ch];
        if (n >= c->size - 1) {
            ret = 2;
        } else {
            c->buf[c->head++] = b;
            if (c->head >= c->size) {
                c->head = 0;
            }
            ret = 0;
        }
    }
    OSSignalSemaphore(sem);
    return ret;
}

s32 AmUart_WriteBlock(s32 ch, u8* data, u32 len) {
    OSSemaphore* sem;
    s32 ret = 0;
    UartChan* c;
    s32 n;
    JvsPort* port;

    if (ch < 0 || ch > 1) {
        return 1;
    }
    c = &g_amUart.chan[ch];
    if (c->newFirm != 0) {
        port = Jvs_GetRings();
        port += ch;
        if (port->flags & 3) {
            ret = 1;
            sem = &g_amUart.sem;
            OSWaitSemaphore(sem);
            c->tail = c->head;
            n = JvsRing_Count(ch);
            if (n != 0xFFFF) {
                while (n-- > 0) {
                    JvsRing_GetByte(ch);
                }
            }
            OSSignalSemaphore(sem);
        }
        if (!BaseReq_UartStatus(ch, ret == 1)) {
            ret = 1;
        }
        if (ret != 0) {
            return ret;
        }
    }
    if (!BaseReq_UartWrite(ch, data, len)) {
        ret = 1;
    }
    return ret;
}

s32 AmUart_Update(void) {
    UartChan* c;
    OSSemaphore* sem = &g_amUart.sem;
    s32 err = 0;
    s32 ch = 0;
    s32 active;
    s32 len;

    do {
        c = &g_amUart.chan[ch];
        OSWaitSemaphore(sem);
        if (c->cfgPending != 0) {
            c->cfgPending = 0;
            if (ch == 0) {
                if (!BaseReq_UartConfig0(((u8*)&c->cfg)[0], ((u8*)&c->cfg)[1], ((u8*)&c->cfg)[2])) {
                    err |= 1;
                }
            } else if (!BaseReq_UartConfig1(((u8*)&c->cfg)[0], ((u8*)&c->cfg)[1], ((u8*)&c->cfg)[2],
                                    ((u8*)&c->cfg)[3], ((u8*)&c->cfg)[4], ((u8*)&c->cfg)[5])) {
                err |= 2;
            }
        }
        active = c->active;
        OSSignalSemaphore(sem);
        if (active != 0) {
            OSWaitSemaphore(sem);
            len = c->maxRead;
            if (UartRead(ch, g_amUartRxBuffer, &len)) {
                len = 0;
                err |= 4 << ch;
            }
            OSSignalSemaphore(sem);
            if (AmUart_WriteBlock(ch, g_amUartRxBuffer, len)) {
                err |= 4 << ch;
            }
        }
        ch++;
    } while (ch < 2);
    return err;
}

s32 AmUart_SetMaxRead(s32 ch, u16 max) {
    UartChan* c;

    if (ch < 0 || ch > 1 || max > 0x7F) {
        return 1;
    }
    c = &g_amUart.chan[ch];
    c->maxRead = max;
    return 0;
}

s32 AmUart_Close1(void) {
    UartChan* c = &g_amUart.chan[1];
    OSSemaphore* sem = &g_amUart.sem;

    OSWaitSemaphore(sem);
    c->active = 0;
    c->cfgPending = 0;
    OSSignalSemaphore(sem);
    return 0;
}

s32 AmUart_Open1(u8* txBuf, u16 txSize, u8* rxBuf, u16 rxSize, UartCfg* cfg) {
    OSSemaphore* sem;
    UartChan* c = &g_amUart.chan[1];
    u8* info;
    u16 ver;

    if (rxBuf == NULL || rxSize == 0 || txBuf == NULL || txSize == 0 || cfg == NULL) {
        return 1;
    }
    sem = &g_amUart.sem;
    OSWaitSemaphore(sem);
    c->active = 1;
    c->cfgPending = 1;
    c->maxRead = 0x20;
    c->buf = rxBuf;
    c->size = rxSize;
    c->head = 0;
    c->tail = 0;
    memcpy(&c->cfg, cfg, sizeof(UartCfg));
    info = Jvs_GetTxResultPtr();
    ver = (info[0x20] << 8) | info[0x21];
    c->newFirm = FALSE;
    c->newFirm = (ver >= 0x37 && ver <= 0x999);
    c->cfg.enable = 1;
    c->cfg.mode = 1;
    c->cfg.parity = 0;
    c->cfg.baud = 15;
    c->cfg.stop = 0;
    JvsRing_Init(1, txBuf, txSize);
    OSSignalSemaphore(sem);
    return 0;
}

s32 AmUart_Close0(void) {
    OSSemaphore* sem = &g_amUart.sem;

    OSWaitSemaphore(sem);
    g_amUart.chan[0].active = 0;
    g_amUart.chan[0].cfgPending = 0;
    OSSignalSemaphore(sem);
    return 0;
}

s32 AmUart_Open0(u8* txBuf, u16 txSize, u8* rxBuf, u16 rxSize, u8* cfg) {
    OSSemaphore* sem;
    UartChan* c = &g_amUart.chan[0];
    u8* info;
    u16 ver;

    if (rxBuf == NULL || rxSize == 0 || txBuf == NULL || txSize == 0 || cfg == NULL) {
        return 1;
    }
    sem = &g_amUart.sem;
    OSWaitSemaphore(sem);
    c->active = 1;
    c->cfgPending = 1;
    c->maxRead = 0x20;
    c->buf = rxBuf;
    c->size = rxSize;
    c->head = 0;
    c->tail = 0;
    memcpy(&c->cfg, cfg, 3);
    info = Jvs_GetTxResultPtr();
    ver = (info[0x20] << 8) | info[0x21];
    c->newFirm = FALSE;
    c->newFirm = (ver >= 0x37 && ver <= 0x999);
    JvsRing_Init(0, txBuf, txSize);
    OSSignalSemaphore(sem);
    return 0;
}

s32 AmUart_CloseAll(void) {
    OSSemaphore* sem = &g_amUart.sem;
    UartChan* c;

    OSWaitSemaphore(sem);
    g_amUart.chan[0].active = 0;
    g_amUart.chan[0].cfgPending = 0;
    OSSignalSemaphore(sem);
    c = &g_amUart.chan[1];
    OSWaitSemaphore(sem);
    c->active = 0;
    c->cfgPending = 0;
    OSSignalSemaphore(sem);
    return 0;
}

s32 AmUart_Init(void) {
    memset(&g_amUart, 0, sizeof(UartState));
    OSInitSemaphore(&g_amUart.sem, 1);
    return 0;
}

/* Defined after their last use: CW emits such definitions in reverse order. */
UartState g_amUart;
u8 g_amUartRxBuffer[0x80];
