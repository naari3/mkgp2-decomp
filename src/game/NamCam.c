/*
 * AcError_LogIfError, 0x8004895C..0x80048BEC: prints the result of an
 * ac socket call and, for -1, the socket's last error. Owns its jump table
 * (.data 0x803F74A8..0x803F75D0).
 */

typedef struct NamCamRequest {
    char text[0x1A];
} NamCamRequest;

/* Shared .rodata pool: the GET request template at +0, messages after it. */
typedef struct NamCamPool {
    NamCamRequest request;
} NamCamPool;
extern const NamCamPool lbl_802EB4E0;

void DebugPrintf(const char *fmt, ...);
int acGetLastError(int sock);

#pragma exceptions on

void AcError_LogIfError(int sock, int result)
{
    const char *strings = (const char *)&lbl_802EB4E0;

    switch (result) {
    case -1:
        DebugPrintf(strings + 0x38);
        break;
    case -2:
        DebugPrintf(strings + 0x48);
        break;
    case -3:
        DebugPrintf(strings + 0x7C);
        break;
    case -4:
        DebugPrintf(strings + 0x90);
        break;
    }
    if (result == -1) {
        switch (acGetLastError(sock)) {
        case -1:
            DebugPrintf(strings + 0x38);
            break;
        case -2:
            DebugPrintf(strings + 0x48);
            break;
        case -3:
            DebugPrintf(strings + 0x7C);
            break;
        case -4:
            DebugPrintf(strings + 0x90);
            break;
        case 24:
            DebugPrintf(strings + 0xA4);
            break;
        case 23:
            DebugPrintf(strings + 0xC0);
            break;
        case 55:
            DebugPrintf(strings + 0xD4);
            break;
        case 9:
            DebugPrintf(strings + 0xE0);
            break;
        case 50:
            DebugPrintf(strings + 0xF0);
            break;
        case 49:
            DebugPrintf(strings + 0x104);
            break;
        case 47:
            DebugPrintf(strings + 0x118);
            break;
        case 56:
            DebugPrintf(strings + 0x134);
            break;
        case 60:
            DebugPrintf(strings + 0x14C);
            break;
        case 61:
            DebugPrintf(strings + 0x158);
            break;
        case 51:
            DebugPrintf(strings + 0x178);
            break;
        case 48:
            DebugPrintf(strings + 0x198);
            break;
        case 14:
            DebugPrintf(strings + 0x1AC);
            break;
        case 68:
            DebugPrintf(strings + 0x1E0);
            break;
        case 69:
            DebugPrintf(strings + 0x210);
            break;
        case 13:
            DebugPrintf(strings + 0x264);
            break;
        case 36:
            DebugPrintf(strings + 0x2B0);
            break;
        case 11:
            DebugPrintf(strings + 0x2F4);
            break;
        case 65:
            DebugPrintf(strings + 0x320);
            break;
        case 67:
            DebugPrintf(strings + 0x33C);
            break;
        case 57:
            DebugPrintf(strings + 0x354);
            break;
        case 4:
            DebugPrintf(strings + 0x378);
            break;
        default:
            DebugPrintf(strings + 0x39C, acGetLastError(sock));
            break;
        }
    }
}

/* ---- NamCam.c ---- */
/* NamCam_LoadImage, 0x80048BEC: decode a NamCam still as RGBA8 (type 3,
 * alpha 0xFF) into the buffer `imageId` names. */
int Asset_LoadAndDecompressByType(unsigned char *data, void *desc, void *dst, void *tileU, void *tileV,
                                  signed char type, unsigned long width, unsigned long height,
                                  unsigned char alpha);

#pragma exceptions on
int NamCam_LoadImage(void *imageData, int imageId, void *pParams) {
    return Asset_LoadAndDecompressByType((unsigned char *)imageData, pParams, (void *)imageId, 0, 0, 3, 0, 0, 0xFF);
}

/* ---- Asset_LoadAndDecompressByType.c ---- */
#pragma push
#pragma use_lmw_stmw on
#pragma readonly_strings on
/*
 * Asset_LoadAndDecompressByType, 0x80048C34..0x80048E0C: decodes a THP
 * still image into one of four output layouts.
 */

#include "thp/THPDecHandle.h"

#include "game/types/NamCamSocket.h"
#include "game/types/NamCam.h"
extern NamCam *g_namCam;
extern volatile int __OSCurrHeap;

void DebugPrintf(const char *fmt, ...);
long THPDecGetInfo(unsigned char *data, void *desc);
unsigned long THPDecGetWorkSize(void *desc);
long THPVideoDecode(THPDecHandle *handle, unsigned char *statusOut, void *work, void *data, void *desc);
void THPDecDecode(THPDecHandle *handle, void *tileY, void *tileU, void *tileV);
void THPDecDecodeYUYV(THPDecHandle *handle, unsigned char *dst, unsigned long width, unsigned long height);
void THPDecDecodePlanar(THPDecHandle *handle, unsigned char *tileY, unsigned char *tileU, unsigned char *tileV);
void THPDecDecodeRGBA8(THPDecHandle *handle, unsigned char *dst, unsigned char alpha);
void *OSAllocFromHeap(int heap, unsigned long size);
void OSFreeToHeap(int heap, void *ptr);

#pragma exceptions on

int Asset_LoadAndDecompressByType(unsigned char *data, void *desc, void *dst, void *tileU, void *tileV,
                                  signed char type, unsigned long width, unsigned long height,
                                  unsigned char alpha)
{
    const char *strings = (const char *)&lbl_802EB4E0;
    THPDecHandle handle;
    unsigned char status;
    void *work;

    if ((signed char)g_namCam->sock.ready == 0) {
        return 0;
    }
    if ((int)data[0] == 0x3C) {
        DebugPrintf(strings + 0x3B8, data);
        return 0;
    }
    if (data[0] != 0xFF) {
        DebugPrintf("[%02X]\n", data[0]);
        return 0;
    }
    if (THPDecGetInfo(data, desc) == 0) {
        DebugPrintf(strings + 0x3C4);
        return 0;
    }
    work = OSAllocFromHeap(__OSCurrHeap, THPDecGetWorkSize(desc));
    if (work == 0) {
        DebugPrintf(strings + 0x3EC);
        return 0;
    }
    if (THPVideoDecode(&handle, &status, work, data, desc) == 0) {
        OSFreeToHeap(__OSCurrHeap, work);
        DebugPrintf(strings + 0x410, status);
        return 0;
    }
    switch (type) {
    case 0:
        THPDecDecode(&handle, dst, tileU, tileV);
        break;
    case 1:
        THPDecDecodeYUYV(&handle, dst, width, height);
        break;
    case 2:
        THPDecDecodePlanar(&handle, dst, tileU, tileV);
        break;
    case 3:
        THPDecDecodeRGBA8(&handle, dst, alpha);
        break;
    }
    OSFreeToHeap(__OSCurrHeap, work);
    return 1;
}
#pragma pop

/* ---- NamCam.c ---- */
#pragma push
#pragma readonly_strings on
/* ---- NamCam_GetImageHandle.c ---- */
/* NamCam image fetch: HTTP GET over the AC socket layer into the capture
 * buffer, polled once per frame. Returns 1 when a complete JPEG arrived. */

typedef struct NamCamTimeout {
    int sec;
    int usec;
} NamCamTimeout;

typedef struct NamCamFdSet {
    unsigned int bits[8];
} NamCamFdSet;

#include "game/types/NamCam.h"

#define NAMCAM_BUFFER_SIZE 0x80000

#define NAMCAM_CONN (&g_namCam->sock)

/* fd_set words are kept in network (big/little swapped) order. */
#define NAMCAM_SWAP32(x) (((x) << 24) | (((x) << 8) & 0xFF0000) | (((x) >> 8) & 0xFF00) | (((x) >> 24) & 0xFF))
#define NAMCAM_FD_BIT(fd) NAMCAM_SWAP32((unsigned int)1 << ((fd) & 31))

extern void AcError_LogIfError(int sock, int err);
extern void DebugPrintf(const char *fmt, ...);
extern int acClosesocket(int sock);
extern int acConnect(int sock, void *addr, int len);
extern int acPollResponse(int sock);
extern int acReadResponse(int sock);
extern int acRecv(int sock, void *buf, int len, int flags);
extern int acSelect(int n, NamCamFdSet *rd, NamCamFdSet *wr, NamCamFdSet *ex, NamCamTimeout *tv);
extern int acSend(int sock, unsigned int a, unsigned int b, int flags);
extern int acSetTimeOuts(int sock, int a, int b, int c);
extern int acSocket(int domain, int type, int proto);
extern unsigned int AcSock_WriteTxBuf(NamCamRequest *req, unsigned int offset, unsigned int len);
extern void AcSock_ReadRxBuf(int a, char *dst, int len);
extern void *memset(void *dst, int c, unsigned int n);

extern NamCam *g_namCam;
extern int NamCam_GetImageHandle_bss_806D1074;
extern char g_namCamInitialized;
extern const NamCamTimeout lbl_806DCF00;
extern const NamCamTimeout lbl_806DCF08;


#pragma exceptions on
int NamCam_GetImageHandle(char **outData, unsigned int *outSize)
{
    const char *strings = (const char *)&lbl_802EB4E0;
    NamCamRequest request = lbl_802EB4E0.request;
    int n;

    if (!g_namCamInitialized) {
        NamCam_GetImageHandle_bss_806D1074 = 0;
        g_namCamInitialized = 1;
    }
    switch (NAMCAM_CONN->state) {
    case 0:
        NAMCAM_CONN->timeout = 60;
        NAMCAM_CONN->ready = 0;
        if (NAMCAM_CONN->socket >= 0) {
            acClosesocket(NAMCAM_CONN->socket);
        }
        NAMCAM_CONN->socket = -1;
        if (--NAMCAM_CONN->retry > 0) {
            return 0;
        }
        memset(g_namCam->frame, 0, NAMCAM_BUFFER_SIZE);
        NAMCAM_CONN->state = 1;
        break;
    case 1:
        NAMCAM_CONN->socket = acSocket(2, 1, 0);
        if (NAMCAM_CONN->socket < 0) {
            NAMCAM_CONN->retry = 60;
            DebugPrintf(strings + 0x440, NAMCAM_CONN->socket);
            AcError_LogIfError(0, NAMCAM_CONN->socket);
            NAMCAM_CONN->state = 0;
            return 0;
        }
        acSetTimeOuts(NAMCAM_CONN->socket, 2000, 2000, 2000);
        NAMCAM_CONN->state = 2;
        if (acConnect(NAMCAM_CONN->socket, NAMCAM_CONN, 0x10) < 0) {
            DebugPrintf(strings + 0x494);
            for (;;) {
            }
        }
        break;
    case 2:
        if (acPollResponse(NAMCAM_CONN->socket) == 1) {
            n = acReadResponse(NAMCAM_CONN->socket);
            if (n < 0) {
                DebugPrintf(strings + 0x454, n);
                AcError_LogIfError(NAMCAM_CONN->socket, n);
                NAMCAM_CONN->state = 0;
                return 0;
            }
            NAMCAM_CONN->state = 3;
            NAMCAM_CONN->step = 0;
        }
        break;
    case 3:
        switch (NAMCAM_CONN->step) {
        case 0:
            NAMCAM_CONN->sent = 0;
            NAMCAM_CONN->step++;
        case 1: {
            NamCamTimeout tv = lbl_806DCF00;
            NamCamFdSet fds;
            unsigned int len;

            memset(&fds, 0, sizeof(fds));
            fds.bits[(unsigned int)NAMCAM_CONN->socket / 32] |= NAMCAM_FD_BIT(NAMCAM_CONN->socket);
            n = acSelect(0x100, 0, &fds, 0, &tv);
            if (n <= 0) {
                DebugPrintf(strings + 0x4a4, n);
                return 0;
            }
            if (!(fds.bits[(unsigned int)NAMCAM_CONN->socket / 32] & NAMCAM_FD_BIT(NAMCAM_CONN->socket))) {
                return 0;
            }
            len = AcSock_WriteTxBuf(&request, NAMCAM_CONN->sent, 0x1A - NAMCAM_CONN->sent);
            if (len != 0x1A - NAMCAM_CONN->sent) {
                DebugPrintf("%d %d \n", NAMCAM_CONN->sent, len);
                for (;;) {
                }
            }
            if (acSend(NAMCAM_CONN->socket, NAMCAM_CONN->sent, 0x1A - NAMCAM_CONN->sent, 0) < 0) {
                DebugPrintf(strings + 0x4c0);
                for (;;) {
                }
            }
            NAMCAM_CONN->step++;
        }
        case 2:
            if (acPollResponse(NAMCAM_CONN->socket) != 1) {
                return 0;
            }
            n = acReadResponse(NAMCAM_CONN->socket);
            if (n < 0) {
                DebugPrintf(strings + 0x468, n);
                AcError_LogIfError(NAMCAM_CONN->socket, n);
                NAMCAM_CONN->state = 0;
                return 0;
            }
            NAMCAM_CONN->sent += n;
            if (NAMCAM_CONN->sent < 0x1A) {
                NAMCAM_CONN->step = 1;
                return 0;
            }
            NAMCAM_CONN->state = 4;
            NAMCAM_CONN->step = 0;
            break;
        }
        break;
    case 4:
        switch (NAMCAM_CONN->step) {
        case 0:
            NAMCAM_CONN->received = 0;
            NAMCAM_CONN->step++;
        case 1: {
            NamCamTimeout tv = lbl_806DCF08;
            NamCamFdSet fds;

            memset(&fds, 0, sizeof(fds));
            fds.bits[(unsigned int)NAMCAM_CONN->socket / 32] |= NAMCAM_FD_BIT(NAMCAM_CONN->socket);
            n = acSelect(0x100, &fds, 0, 0, &tv);
            if (n <= 0) {
                DebugPrintf(strings + 0x4d8, n);
                NAMCAM_CONN->timeout--;
                if (NAMCAM_CONN->timeout < 0) {
                    NAMCAM_CONN->socket = -1;
                    NAMCAM_CONN->state = 0;
                }
                return 0;
            }
            if (!(fds.bits[(unsigned int)NAMCAM_CONN->socket / 32] & NAMCAM_FD_BIT(NAMCAM_CONN->socket))) {
                return 0;
            }
            acRecv(NAMCAM_CONN->socket, 0, 0x10000, 0);
            while (acPollResponse(NAMCAM_CONN->socket) != 1) {
            }
            n = acReadResponse(NAMCAM_CONN->socket);
            if (n > 0) {
                AcSock_ReadRxBuf(0, g_namCam->frame + NAMCAM_CONN->received, n);
            }
            if (n < 0) {
                DebugPrintf(strings + 0x47c, n);
                AcError_LogIfError(NAMCAM_CONN->socket, n);
                NAMCAM_CONN->state = 0;
                return 0;
            }
            if (n > 0) {
                NAMCAM_CONN->received += n;
            }
            if (n != 0) {
                return 0;
            }
            {
                NamCam *work = g_namCam;
                char *end = work->frame + work->sock.received;
                if (end[-2] == -1 && end[-1] == -0x27) {
                    for (*outData = work->frame + 3;
                         (*outData)[0] != '\n' || (*outData)[-1] != '\r' || (*outData)[-2] != '\n' ||
                         (*outData)[-3] != '\r';
                         (*outData)++) {
                    }
                    (*outData)++;
                    NAMCAM_CONN->ready = 1;
                    NAMCAM_CONN->state = 0;
                    if (outSize != 0) {
                        *outSize = NAMCAM_CONN->received;
                        if (*outSize > NAMCAM_BUFFER_SIZE) {
                            DebugPrintf(strings + 0x4f4);
                            for (;;) {
                            }
                        }
                    }
                    return 1;
                }
                work->sock.state = 0;
                return 0;
            }
        }
        }
        break;
    }
    return 0;
}

/* ---- NamCam.c ---- */
#pragma push
#pragma readonly_strings off
/* ---- NamCam_TickShutdownCountdown.c ---- */
/* Per-frame NAM camera shutdown: drain frames until the socket goes idle
 * (or the countdown runs out), then free the receiver. Returns 1 when it
 * is gone. */
#include "game/types/NamCamSocket.h"

#include "game/types/NamCam.h"

extern NamCam *g_namCam;
extern char lbl_802EB9E4[];
extern void DebugPrintf(const char *fmt, ...);
extern void MemoryManager_TimedFree(void *p);

int NamCam_TickShutdownCountdown(void)
{
    char *handle;

    if (g_namCam == 0) {
        DebugPrintf(lbl_802EB9E4);
        return 1;
    }
    NamCam_GetImageHandle(&handle, 0);
    g_namCam->sock.countdown--;
    if (g_namCam->sock.countdown <= 0) {
        MemoryManager_TimedFree(g_namCam);
        g_namCam = 0;
        return 1;
    }
    switch (g_namCam->sock.shutdownState) {
    case 0:
        if (g_namCam->sock.state == 0) {
            g_namCam->sock.shutdownState = 1;
            g_namCam->sock.countdown = 0x78;
        }
        break;
    case 1:
        if (g_namCam->sock.state == 1) {
            MemoryManager_TimedFree(g_namCam);
            g_namCam = 0;
            return 1;
        }
        break;
    }
    return 0;
}

/* ---- NamCam_End.c ---- */
/* Shut the NAM camera down synchronously: keep drawing frames until the
 * socket has gone busy and then idle again (each wait times out after
 * 120 frames), then free the receiver. */
#include "game/types/NamCamSocket.h"

#include "game/types/NamCam.h"

extern NamCam *g_namCam;
extern char lbl_802EB9E4[];
extern void DebugPrintf(const char *fmt, ...);
extern void MemoryManager_TimedFree(void *p);
extern char lbl_802EB9F8[];
extern void Frame_PostDrawOverlay(void);
extern void Frame_UpdatePerFrameState(void);

int NamCam_End(void)
{
    char *handle1;
    char *handle2;
    unsigned char ok;

    DebugPrintf(lbl_802EB9F8);
    if (g_namCam == 0) {
        DebugPrintf(lbl_802EB9E4);
        return 1;
    }
    g_namCam->sock.countdown = 0x78;
    ok = 1;
    while (g_namCam->sock.state != 0) {
        Frame_PostDrawOverlay();
        NamCam_GetImageHandle(&handle1, 0);
        Frame_UpdatePerFrameState();
        g_namCam->sock.countdown--;
        if (g_namCam->sock.countdown <= 0) {
            ok = 0;
            break;
        }
    }
    if (ok == 1) {
        g_namCam->sock.countdown = 0x78;
        while (g_namCam->sock.state == 0) {
            Frame_PostDrawOverlay();
            NamCam_GetImageHandle(&handle2, 0);
            Frame_UpdatePerFrameState();
            g_namCam->sock.countdown--;
            if (g_namCam->sock.countdown <= 0) {
                break;
            }
        }
    }
    MemoryManager_TimedFree(g_namCam);
    g_namCam = 0;
    return 1;
}

/* ---- NamCam_Init.c ---- */
/* Allocate the NAM camera receiver: a 512 KiB frame buffer followed by
 * the socket state, set up for port 80 on PCB 0's address. */
#include "game/types/NamCam.h"

extern NamCam *g_namCam;
extern char lbl_802EBA04[];
extern void *Alloc(unsigned long size);
extern char *PcbIdToIpString(int pcb);
extern unsigned int acInetAddr(const char *str);
extern void DebugPrintf(const char *fmt, ...);

int NamCam_Init(void)
{
    g_namCam = Alloc(sizeof(NamCam));
    g_namCam->sock.family = 2;
    g_namCam->sock.port = 0x50;
    g_namCam->sock.addr = acInetAddr(PcbIdToIpString(0));
    g_namCam->sock.state = 0;
    g_namCam->sock.step = 0;
    g_namCam->sock.pad12[0] = 0;
    g_namCam->sock.pad12[1] = 0;
    g_namCam->sock.socket = -1;
    g_namCam->sock.ready = 0;
    g_namCam->sock.retry = 0;
    g_namCam->sock.shutdownState = 0;
    DebugPrintf(lbl_802EBA04);
    return 1;
}
#pragma pop
#pragma pop
