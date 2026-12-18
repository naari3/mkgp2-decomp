/* Written last function first and built with -inline deferred: the functions
 * come out in address order and the strings in the order the target has.
 * See docs/thread_tips.md. */
#pragma exceptions on
/*
 * AcError_LogIfError, 0x8004895C..0x80048BEC: prints the result of an
 * ac socket call and, for -1, the socket's last error. Owns its jump table
 * (.data 0x803F74A8..0x803F75D0).
 */


void DebugPrintf(const char *fmt, ...);
int acGetLastError(int sock);



/* ---- NamCam.c ---- */
/* NamCam_LoadImage, 0x80048BEC: decode a NamCam still as RGBA8 (type 3,
 * alpha 0xFF) into the buffer `imageId` names. */
int Asset_LoadAndDecompressByType(unsigned char *data, void *desc, void *dst, void *tileU, void *tileV,
                                  signed char type, unsigned long width, unsigned long height,
                                  unsigned char alpha);


/* ---- Asset_LoadAndDecompressByType.c ---- */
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



/* ---- NamCam.c ---- */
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
extern unsigned int AcSock_WriteTxBuf(char *req, unsigned int offset, unsigned int len);
extern void AcSock_ReadRxBuf(int a, char *dst, int len);
extern void *memset(void *dst, int c, unsigned int n);

extern NamCam *g_namCam;
extern int NamCam_GetImageHandle_bss_806D1074;
extern char g_namCamInitialized;
extern const NamCamTimeout lbl_806DCF00;
extern const NamCamTimeout lbl_806DCF08;



/* ---- NamCam.c ---- */
/* ---- NamCam_TickShutdownCountdown.c ---- */
/* Per-frame NAM camera shutdown: drain frames until the socket goes idle
 * (or the countdown runs out), then free the receiver. Returns 1 when it
 * is gone. */
#include "game/types/NamCamSocket.h"

#include "game/types/NamCam.h"

extern NamCam *g_namCam;
extern void DebugPrintf(const char *fmt, ...);
extern void MemoryManager_TimedFree(void *p);


/* ---- NamCam_End.c ---- */
/* Shut the NAM camera down synchronously: keep drawing frames until the
 * socket has gone busy and then idle again (each wait times out after
 * 120 frames), then free the receiver. */
#include "game/types/NamCamSocket.h"

#include "game/types/NamCam.h"

extern NamCam *g_namCam;
extern void DebugPrintf(const char *fmt, ...);
extern void MemoryManager_TimedFree(void *p);
extern void Frame_PostDrawOverlay(void);
extern void Frame_UpdatePerFrameState(void);


/* ---- NamCam_Init.c ---- */
/* Allocate the NAM camera receiver: a 512 KiB frame buffer followed by
 * the socket state, set up for port 80 on PCB 0's address. */
#include "game/types/NamCam.h"

extern NamCam *g_namCam;
extern void *Alloc(unsigned long size);
extern char *PcbIdToIpString(int pcb);
extern unsigned int acInetAddr(const char *str);
extern void DebugPrintf(const char *fmt, ...);


int NamCam_GetImageHandle(char **outData, unsigned int *outSize);
int Asset_LoadAndDecompressByType(unsigned char *data, void *desc, void *dst, void *tileU, void *tileV,
                                  signed char type, unsigned long width, unsigned long height,
                                  unsigned char alpha);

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
    DebugPrintf("namcam init\n");
    return 1;
}

int NamCam_End(void)
{
    char *handle1;
    char *handle2;
    unsigned char ok;

    DebugPrintf("namcam end\n");
    if (g_namCam == 0) {
        DebugPrintf("waring no init end\n");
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

int NamCam_TickShutdownCountdown(void)
{
    char *handle;

    if (g_namCam == 0) {
        DebugPrintf("waring no init end\n");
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

int NamCam_GetImageHandle(char **outData, unsigned int *outSize)
{
    char request[] = "GET /img.jpg HTTP/1.0\r\n\r\n";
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
            DebugPrintf("ERROR Socket : %d \n", NAMCAM_CONN->socket);
            AcError_LogIfError(0, NAMCAM_CONN->socket);
            NAMCAM_CONN->state = 0;
            return 0;
        }
        acSetTimeOuts(NAMCAM_CONN->socket, 2000, 2000, 2000);
        NAMCAM_CONN->state = 2;
        if (acConnect(NAMCAM_CONN->socket, NAMCAM_CONN, 0x10) < 0) {
            DebugPrintf("error connect\n");
            for (;;) {
            }
        }
        break;
    case 2:
        if (acPollResponse(NAMCAM_CONN->socket) == 1) {
            n = acReadResponse(NAMCAM_CONN->socket);
            if (n < 0) {
                DebugPrintf("ERROR Connect: %d\n", n);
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
                DebugPrintf("namcam no write socket %d\n", n);
                return 0;
            }
            if (!(fds.bits[(unsigned int)NAMCAM_CONN->socket / 32] & NAMCAM_FD_BIT(NAMCAM_CONN->socket))) {
                return 0;
            }
            len = AcSock_WriteTxBuf(request, NAMCAM_CONN->sent, 0x1A - NAMCAM_CONN->sent);
            if (len != 0x1A - NAMCAM_CONN->sent) {
                DebugPrintf("%d %d \n", NAMCAM_CONN->sent, len);
                for (;;) {
                }
            }
            if (acSend(NAMCAM_CONN->socket, NAMCAM_CONN->sent, 0x1A - NAMCAM_CONN->sent, 0) < 0) {
                DebugPrintf("acSendRequest error\n");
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
                DebugPrintf("ERROR Send   : %d\n", n);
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
                DebugPrintf("namcam no read socket %d\n", n);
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
                DebugPrintf("ERROR ReceiveErr: %d\n", n);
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
                            DebugPrintf("error empty\n");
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

/* ASSUMED, not in the target: a fetch that does the four steps in one go.
 * What shows that such a function stood here (behind NamCam_GetImageHandle,
 * so generated in front of it):
 * - .rodata holds the request text twice (0x802EB4E0 and +0x1C), and
 *   GetImageHandle copies only the first one: a second local array with the
 *   same initialiser existed;
 * - the four "ERROR ..." lines are numbered Socket, Connect, Send, Receive
 *   in front of GetImageHandle's other messages, although GetImageHandle
 *   prints them in between. Something generated just before it printed
 *   exactly these four, in the order of a plain blocking request.
 * Nobody calls it and the linker drops it. Its body is a reconstruction; only
 * the array and the order of the four messages are evidence. */
int NamCam_GetImageBlocking(char *buffer, int size)
{
    char request[] = "GET /img.jpg HTTP/1.0\r\n\r\n";
    int sock;
    int n;

    sock = acSocket(2, 1, 0);
    if (sock < 0) {
        DebugPrintf("ERROR Socket : %d \n", sock);
        return 0;
    }
    n = acConnect(sock, NAMCAM_CONN, 0x10);
    if (n < 0) {
        DebugPrintf("ERROR Connect: %d\n", n);
        return 0;
    }
    n = acSend(sock, AcSock_WriteTxBuf(request, 0, 0x1A), 0x1A, 0);
    if (n < 0) {
        DebugPrintf("ERROR Send   : %d\n", n);
        return 0;
    }
    n = acRecv(sock, buffer, size, 0);
    if (n < 0) {
        DebugPrintf("ERROR ReceiveErr: %d\n", n);
        return 0;
    }
    acClosesocket(sock);
    return n;
}

#pragma push
#pragma use_lmw_stmw on
int Asset_LoadAndDecompressByType(unsigned char *data, void *desc, void *dst, void *tileU, void *tileV,
                                  signed char type, unsigned long width, unsigned long height,
                                  unsigned char alpha)
{
    THPDecHandle handle;
    unsigned char status;
    void *work;

    if ((signed char)g_namCam->sock.ready == 0) {
        return 0;
    }
    if ((int)data[0] == 0x3C) {
        DebugPrintf("Err:\n%s\n", data);
        return 0;
    }
    if (data[0] != 0xFF) {
        DebugPrintf("[%02X]\n", data[0]);
        return 0;
    }
    if (THPDecGetInfo(data, desc) == 0) {
        DebugPrintf("\203t\203@\203C\203\213\217\356\225\361\202\314\216\346\223\276\202\311\216\270\224s\202\265\202\334\202\265\202\275\201B \n");
        return 0;
    }
    work = OSAllocFromHeap(__OSCurrHeap, THPDecGetWorkSize(desc));
    if (work == 0) {
        DebugPrintf("\215\354\213\306\203\201\203\202\203\212\202\314\216\346\223\276\202\311\216\270\224s\202\265\202\334\202\265\202\275\201B \n");
        return 0;
    }
    if (THPVideoDecode(&handle, &status, work, data, desc) == 0) {
        OSFreeToHeap(__OSCurrHeap, work);
        DebugPrintf("Can't open decompressor: errorcode = '%d'...\n", status);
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

int NamCam_LoadImage(void *imageData, int imageId, void *pParams) {
    return Asset_LoadAndDecompressByType((unsigned char *)imageData, pParams, (void *)imageId, 0, 0, 3, 0, 0, 0xFF);
}

void AcError_LogIfError(int sock, int result)
{
    switch (result) {
    case -1:
        DebugPrintf("\216\270\224s(\264\327\260\217I\227\271) \n");
        break;
    case -2:
        DebugPrintf("\216\270\224s(\221\227\220M\202\305\202\253\202\310\202\251\202\301\202\275or\210\370\220\224\210\331\217\355or\222\312\220M\217\360\214\217\210\341\224\275) \n");
        break;
    case -3:
        DebugPrintf("\220\254\214\367(\226\242\221\316\211\236\272\317\335\304\336) \n");
        break;
    case -4:
        DebugPrintf("\216\270\224s(\210\370\220\224\210\331\217\355) \n");
        break;
    }
    if (result == -1) {
        switch (acGetLastError(sock)) {
        case -1:
            DebugPrintf("\216\270\224s(\264\327\260\217I\227\271) \n");
            break;
        case -2:
            DebugPrintf("\216\270\224s(\221\227\220M\202\305\202\253\202\310\202\251\202\301\202\275or\210\370\220\224\210\331\217\355or\222\312\220M\217\360\214\217\210\341\224\275) \n");
            break;
        case -3:
            DebugPrintf("\220\254\214\367(\226\242\221\316\211\236\272\317\335\304\336) \n");
            break;
        case -4:
            DebugPrintf("\216\270\224s(\210\370\220\224\210\331\217\355) \n");
            break;
        case 24:
            DebugPrintf("\314\337\333\276\275\303\336\250\275\270\330\314\337\300\303\260\314\336\331\202\252\314\331 \n");
            break;
        case 23:
            DebugPrintf("\274\275\303\321\314\247\262\331\303\260\314\336\331\202\252\314\331 \n");
            break;
        case 55:
            DebugPrintf("\312\336\257\314\247\225s\221\253 \n");
            break;
        case 9:
            DebugPrintf("\226\263\214\370\202\310\213L\217q\216q \n");
            break;
        case 50:
            DebugPrintf("\277\271\257\304\202\305\202\310\202\242\213L\217q\216q \n");
            break;
        case 49:
            DebugPrintf("\216g\227p\213\326\216~\202\314\261\304\336\332\275 \n");
            break;
        case 47:
            DebugPrintf("\202\261\202\314\277\271\257\304\202\305\216g\227p\213\326\216~\202\314\261\304\336\332\275 \n");
            break;
        case 56:
            DebugPrintf("\212\371\202\311\220\332\221\261\202\263\202\352\202\275\277\271\257\304 \n");
            break;
        case 60:
            DebugPrintf("\300\262\321\261\263\304 \n");
            break;
        case 61:
            DebugPrintf("\220\332\221\261\227v\213\201\202\252\213\255\220\247\223I\202\311\213\221\224\333\202\263\202\352\202\275 \n");
            break;
        case 51:
            DebugPrintf("\216w\222\350\202\314\310\257\304\334\260\270\202\326\261\270\276\275\202\305\202\253\202\310\202\242 \n");
            break;
        case 48:
            DebugPrintf("\212\371\202\311\216g\227p\222\206\202\314\261\304\336\332\275 \n");
            break;
        case 14:
            DebugPrintf("\210\370\220\224name\202\252\314\337\333\276\275\202\252\216g\227p\202\267\202\351\261\304\336\332\275\210\310\212O\202\314\217\352\217\212\202\360\216w\222\350 \n");
            break;
        case 68:
            DebugPrintf("\277\271\257\304\202\252\224\361\314\336\333\257\267\335\270\336\323\260\304\336\202\305\201A\220\332\221\261\202\252\212\256\227\271\202\265\202\304\202\242\202\310\202\242 \n");
            break;
        case 69:
            DebugPrintf("\277\271\257\304\202\252\224\361\314\336\333\257\267\335\270\336\323\260\304\336\202\305\223\256\215\354\202\265\202\304\202\250\202\350\201A\221O\202\311\224\255\215s\202\265\202\275Connect\226\275\227\337\202\314\223\256\215\354\202\252\212\256\227\271\202\265\202\304\202\242\202\310\202\242 \n");
            break;
        case 13:
            DebugPrintf("\277\271\257\304\202\252\314\336\333\260\304\336\267\254\275\304\261\304\336\332\275\202\311\221\316\211\236\202\265\202\304\202\242\202\310\202\242\202\314\202\311\201A\221\212\216\350\220\346\261\304\336\332\275\202\252\314\336\333\260\304\336\267\254\275\304\261\304\336\332\275 \n");
            break;
        case 36:
            DebugPrintf("\277\271\257\304\202\252\322\257\276\260\274\336\202\360\225\252\212\204\202\271\202\270\202\311\221\227\202\353\202\244\202\306\202\265\202\275\202\252\201A\322\257\276\260\274\336\273\262\275\336\202\252\221\345\202\253\202\267\202\254\202\351 \n");
            break;
        case 11:
            DebugPrintf("\224\361\314\336\333\257\267\335\270\336\323\260\304\336\202\314\277\271\257\304\202\305\221\227\220M\223\256\215\354\202\252\314\336\333\257\270\202\265\202\275 \n");
            break;
        case 65:
            DebugPrintf("\330\323\260\304\316\275\304\202\334\202\305\223\236\222B\202\305\202\253\202\310\202\242 \n");
            break;
        case 67:
            DebugPrintf("\330\323\260\304\316\275\304\202\252\300\336\263\335\202\265\202\304\202\242\202\275 \n");
            break;
        case 57:
            DebugPrintf("\272\310\270\274\256\335\214^\277\271\257\304\202\311\202\250\202\242\202\304\220\332\221\261\202\252\202\310\202\242 \n");
            break;
        case 4:
            DebugPrintf("\303\336\260\300\216\363\220M\212\256\227\271\221O\202\311\212\204\202\350\215\236\202\335\202\252\223\374\202\301\202\275 \n");
            break;
        default:
            DebugPrintf("\272\322\335\304\226\242\221\316\211\236\202\314\264\327\260 ( %d ) \n", acGetLastError(sock));
            break;
        }
    }
}
