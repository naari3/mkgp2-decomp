/* Written last function first and built with -inline deferred: the functions
 * come out in address order and the strings in the order the target has.
 * See docs/thread_tips.md. */
/*
 * AcError_LogIfError, 0x8004895C..0x80048BEC: prints the result of an
 * ac socket call and, for -1, the socket's last error. Owns its jump table
 * (.data 0x803F74A8..0x803F75D0).
 */


#include "game/Debug.h"
#include "triforce/acsocket.h"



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
char g_namCamInitialized;
int NamCam_GetImageHandle_bss_806D1074;
NamCam *g_namCam;
#include "game/OSAlloc_Game.h"

long THPDecGetInfo(unsigned char *data, struct THPDecDesc *desc);
unsigned long THPDecGetWorkSize(struct THPDecDesc *desc); /* thp/THPDec.h with the definition's declaration did not replace this here (tried 12-25) */
long THPVideoDecode(struct THPDecHandle *handle, unsigned char *statusOut, struct THPFileInfo *work, void *data, struct THPDecDesc *desc);
void THPDecDecode(THPDecHandle *handle, void *tileY, void *tileU, void *tileV); /* thp/THPDec.h with the definition's declaration did not replace this here (tried 12-25) */
void THPDecDecodeYUYV(THPDecHandle *handle, unsigned char *dst, unsigned long width, unsigned long height); /* thp/THPDec.h with the definition's declaration did not replace this here (tried 12-25) */
void THPDecDecodePlanar(THPDecHandle *handle, unsigned char *tileY, unsigned char *tileU, unsigned char *tileV); /* thp/THPDec.h with the definition's declaration did not replace this here (tried 12-25) */
void THPDecDecodeRGBA8(THPDecHandle *handle, unsigned char *dst, unsigned char alpha); /* thp/THPDec.h with the definition's declaration did not replace this here (tried 12-25) */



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
#include "game/types/mem_fns.h"




/* ---- NamCam.c ---- */
/* ---- NamCam_TickShutdownCountdown.c ---- */
/* Per-frame NAM camera shutdown: drain frames until the socket goes idle
 * (or the countdown runs out), then free the receiver. Returns 1 when it
 * is gone. */
#include "game/types/NamCamSocket.h"

#include "game/types/NamCam.h"

#include "game/MemoryManager_Alloc.h"


/* ---- NamCam_End.c ---- */
/* Shut the NAM camera down synchronously: keep drawing frames until the
 * socket has gone busy and then idle again (each wait times out after
 * 120 frames), then free the receiver. */
#include "game/types/NamCamSocket.h"

#include "game/types/NamCam.h"



/* ---- NamCam_Init.c ---- */
/* Allocate the NAM camera receiver: a 512 KiB frame buffer followed by
 * the socket state, set up for port 80 on PCB 0's address. */
#include "game/types/NamCam.h"
#include "game/BootDispatcher.h"

#include "game/Backup.h"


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
    g_namCam->sock.state = NAMCAM_SOCK_CLOSE;
    g_namCam->sock.step = 0;
    g_namCam->sock.unused12[0] = 0;
    g_namCam->sock.unused12[1] = 0;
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
    while (g_namCam->sock.state != NAMCAM_SOCK_CLOSE) {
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
        while (g_namCam->sock.state == NAMCAM_SOCK_CLOSE) {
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
        if (g_namCam->sock.state == NAMCAM_SOCK_CLOSE) {
            g_namCam->sock.shutdownState = 1;
            g_namCam->sock.countdown = 0x78;
        }
        break;
    case 1:
        if (g_namCam->sock.state == NAMCAM_SOCK_OPEN) {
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
    case NAMCAM_SOCK_CLOSE:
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
        NAMCAM_CONN->state = NAMCAM_SOCK_OPEN;
        break;
    case NAMCAM_SOCK_OPEN:
        NAMCAM_CONN->socket = acSocket(2, 1, 0);
        if (NAMCAM_CONN->socket < 0) {
            NAMCAM_CONN->retry = 60;
            DebugPrintf("ERROR Socket : %d \n", NAMCAM_CONN->socket);
            AcError_LogIfError(0, NAMCAM_CONN->socket);
            NAMCAM_CONN->state = NAMCAM_SOCK_CLOSE;
            return 0;
        }
        acSetTimeOuts(NAMCAM_CONN->socket, 2000, 2000, 2000);
        NAMCAM_CONN->state = NAMCAM_SOCK_CONNECT;
        if (acConnect(NAMCAM_CONN->socket, NAMCAM_CONN, 0x10) < 0) {
            DebugPrintf("error connect\n");
            for (;;) {
            }
        }
        break;
    case NAMCAM_SOCK_CONNECT:
        if (acPollResponse(NAMCAM_CONN->socket) == 1) {
            n = acReadResponse(NAMCAM_CONN->socket);
            if (n < 0) {
                DebugPrintf("ERROR Connect: %d\n", n);
                AcError_LogIfError(NAMCAM_CONN->socket, n);
                NAMCAM_CONN->state = NAMCAM_SOCK_CLOSE;
                return 0;
            }
            NAMCAM_CONN->state = NAMCAM_SOCK_SEND;
            NAMCAM_CONN->step = 0;
        }
        break;
    case NAMCAM_SOCK_SEND:
        switch (NAMCAM_CONN->step) {
        case 0:
            NAMCAM_CONN->sent = 0;
            NAMCAM_CONN->step++;
        case 1: {
            NamCamTimeout tv = {0, 0};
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
            len = AcSock_WriteTxBuf((unsigned char *)request, NAMCAM_CONN->sent, 0x1A - NAMCAM_CONN->sent);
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
                NAMCAM_CONN->state = NAMCAM_SOCK_CLOSE;
                return 0;
            }
            NAMCAM_CONN->sent += n;
            if (NAMCAM_CONN->sent < 0x1A) {
                NAMCAM_CONN->step = 1;
                return 0;
            }
            NAMCAM_CONN->state = NAMCAM_SOCK_RECV;
            NAMCAM_CONN->step = 0;
            break;
        }
        break;
    case NAMCAM_SOCK_RECV:
        switch (NAMCAM_CONN->step) {
        case 0:
            NAMCAM_CONN->received = 0;
            NAMCAM_CONN->step++;
        case 1: {
            NamCamTimeout tv = {0, 0};
            NamCamFdSet fds;

            memset(&fds, 0, sizeof(fds));
            fds.bits[(unsigned int)NAMCAM_CONN->socket / 32] |= NAMCAM_FD_BIT(NAMCAM_CONN->socket);
            n = acSelect(0x100, &fds, 0, 0, &tv);
            if (n <= 0) {
                DebugPrintf("namcam no read socket %d\n", n);
                NAMCAM_CONN->timeout--;
                if (NAMCAM_CONN->timeout < 0) {
                    NAMCAM_CONN->socket = -1;
                    NAMCAM_CONN->state = NAMCAM_SOCK_CLOSE;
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
                AcSock_ReadRxBuf(0, (unsigned char *)g_namCam->frame + NAMCAM_CONN->received, n);
            }
            if (n < 0) {
                DebugPrintf("ERROR ReceiveErr: %d\n", n);
                AcError_LogIfError(NAMCAM_CONN->socket, n);
                NAMCAM_CONN->state = NAMCAM_SOCK_CLOSE;
                return 0;
            }
            if (n > 0) {
                NAMCAM_CONN->received += n;
            }
            if (n != 0) {
                return 0;
            }
            {
                NamCam *cam = g_namCam;
                char *end = cam->frame + cam->sock.received;
                if (end[-2] == -1 && end[-1] == -0x27) {
                    for (*outData = cam->frame + 3;
                         (*outData)[0] != '\n' || (*outData)[-1] != '\r' || (*outData)[-2] != '\n' ||
                         (*outData)[-3] != '\r';
                         (*outData)++) {
                    }
                    (*outData)++;
                    NAMCAM_CONN->ready = 1;
                    NAMCAM_CONN->state = NAMCAM_SOCK_CLOSE;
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
                cam->sock.state = NAMCAM_SOCK_CLOSE;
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
    n = acSend(sock, AcSock_WriteTxBuf((unsigned char *)request, 0, 0x1A), 0x1A, 0);
    if (n < 0) {
        DebugPrintf("ERROR Send   : %d\n", n);
        return 0;
    }
    n = acRecv(sock, (unsigned int)buffer, size, 0);
    if (n < 0) {
        DebugPrintf("ERROR ReceiveErr: %d\n", n);
        return 0;
    }
    acClosesocket(sock);
    return n;
}

int Asset_LoadAndDecompressByType(unsigned char *data, void *desc, void *dst, void *tileU, void *tileV,
                                  signed char type, unsigned long width, unsigned long height,
                                  unsigned char alpha)
{
    THPDecHandle handle;
    unsigned char status;
    void *decodeWork; /* THPDecGetWorkSize bytes */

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
        DebugPrintf("ファイル情報の取得に失敗しました。 \n");
        return 0;
    }
    decodeWork = OSAllocFromHeap(__OSCurrHeap, THPDecGetWorkSize(desc));
    if (decodeWork == 0) {
        DebugPrintf("作業メモリの取得に失敗しました。 \n");
        return 0;
    }
    if (THPVideoDecode(&handle, &status, decodeWork, data, desc) == 0) {
        OSFreeToHeap(__OSCurrHeap, decodeWork);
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
    default:
        /* The default case is the 31st statement: with 30 the unit's automatic
         * inlining expands this function into NamCam_LoadImage. */
        break;
    }
    OSFreeToHeap(__OSCurrHeap, decodeWork);
    return 1;
}

int NamCam_LoadImage(void *imageData, int imageId, void *pParams) {
    return Asset_LoadAndDecompressByType((unsigned char *)imageData, pParams, (void *)imageId, 0, 0, 3, 0, 0, 0xFF);
}

void AcError_LogIfError(int sock, int result)
{
    switch (result) {
    case AC_MEDIACMD_ERR:
        DebugPrintf("失敗(ｴﾗｰ終了) \n");
        break;
    case AC_MEDIACMD_ERR_CANNOT_OPEN:
        DebugPrintf("失敗(送信できなかったor引数異常or通信条件違反) \n");
        break;
    case AC_MEDIACMD_ERR_NOT_SUPPORTED:
        DebugPrintf("成功(未対応ｺﾏﾝﾄﾞ) \n");
        break;
    case AC_MEDIACMD_ERR_ARG:
        DebugPrintf("失敗(引数異常) \n");
        break;
    }
    if (result == AC_MEDIACMD_ERR) {
        switch (acGetLastError(sock)) {
        case AC_MEDIACMD_ERR:
            DebugPrintf("失敗(ｴﾗｰ終了) \n");
            break;
        case AC_MEDIACMD_ERR_CANNOT_OPEN:
            DebugPrintf("失敗(送信できなかったor引数異常or通信条件違反) \n");
            break;
        case AC_MEDIACMD_ERR_NOT_SUPPORTED:
            DebugPrintf("成功(未対応ｺﾏﾝﾄﾞ) \n");
            break;
        case AC_MEDIACMD_ERR_ARG:
            DebugPrintf("失敗(引数異常) \n");
            break;
        case AC_EMFILE:
            DebugPrintf("ﾌﾟﾛｾｽﾃﾞｨｽｸﾘﾌﾟﾀﾃｰﾌﾞﾙがﾌﾙ \n");
            break;
        case AC_ENFILE:
            DebugPrintf("ｼｽﾃﾑﾌｧｲﾙﾃｰﾌﾞﾙがﾌﾙ \n");
            break;
        case AC_ENOBUFS:
            DebugPrintf("ﾊﾞｯﾌｧ不足 \n");
            break;
        case AC_EBADF:
            DebugPrintf("無効な記述子 \n");
            break;
        case AC_ENOTSOCK:
            DebugPrintf("ｿｹｯﾄでない記述子 \n");
            break;
        case AC_EADDRNOTAVAIL:
            DebugPrintf("使用禁止のｱﾄﾞﾚｽ \n");
            break;
        case AC_EAFNOSUPPORT:
            DebugPrintf("このｿｹｯﾄで使用禁止のｱﾄﾞﾚｽ \n");
            break;
        case AC_EISCONN:
            DebugPrintf("既に接続されたｿｹｯﾄ \n");
            break;
        case AC_ETIMEDOUT:
            DebugPrintf("ﾀｲﾑｱｳﾄ \n");
            break;
        case AC_ECONNREFUSED:
            DebugPrintf("接続要求が強制的に拒否された \n");
            break;
        case AC_ENETUNREACH:
            DebugPrintf("指定のﾈｯﾄﾜｰｸへｱｸｾｽできない \n");
            break;
        case AC_EADDRINUSE:
            DebugPrintf("既に使用中のｱﾄﾞﾚｽ \n");
            break;
        case AC_EFAULT:
            DebugPrintf("引数nameがﾌﾟﾛｾｽが使用するｱﾄﾞﾚｽ以外の場所を指定 \n");
            break;
        case AC_EINPROGRESS:
            DebugPrintf("ｿｹｯﾄが非ﾌﾞﾛｯｷﾝｸﾞﾓｰﾄﾞで、接続が完了していない \n");
            break;
        case AC_EALREADY:
            DebugPrintf("ｿｹｯﾄが非ﾌﾞﾛｯｷﾝｸﾞﾓｰﾄﾞで動作しており、前に発行したConnect命令の動作が完了していない \n");
            break;
        case AC_EACCES:
            DebugPrintf("ｿｹｯﾄがﾌﾞﾛｰﾄﾞｷｬｽﾄｱﾄﾞﾚｽに対応していないのに、相手先ｱﾄﾞﾚｽがﾌﾞﾛｰﾄﾞｷｬｽﾄｱﾄﾞﾚｽ \n");
            break;
        case AC_EMSGSIZE:
            DebugPrintf("ｿｹｯﾄがﾒｯｾｰｼﾞを分割せずに送ろうとしたが、ﾒｯｾｰｼﾞｻｲｽﾞが大きすぎる \n");
            break;
        case AC_EWOULDBLOCK:
            DebugPrintf("非ﾌﾞﾛｯｷﾝｸﾞﾓｰﾄﾞのｿｹｯﾄで送信動作がﾌﾞﾛｯｸした \n");
            break;
        case AC_EHOSTUNREACH:
            DebugPrintf("ﾘﾓｰﾄﾎｽﾄまで到達できない \n");
            break;
        case AC_EHOSTDOWN:
            DebugPrintf("ﾘﾓｰﾄﾎｽﾄがﾀﾞｳﾝしていた \n");
            break;
        case AC_ENOTCONN:
            DebugPrintf("ｺﾈｸｼｮﾝ型ｿｹｯﾄにおいて接続がない \n");
            break;
        case AC_EINTR:
            DebugPrintf("ﾃﾞｰﾀ受信完了前に割り込みが入った \n");
            break;
        default:
            DebugPrintf("ｺﾒﾝﾄ未対応のｴﾗｰ ( %d ) \n", acGetLastError(sock));
            break;
        }
    }
}
