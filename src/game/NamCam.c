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
extern void NamCam_GetImageHandle(int *out, int flag);

int NamCam_TickShutdownCountdown(void)
{
    int handle;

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
extern void NamCam_GetImageHandle(int *out, int flag);
extern char lbl_802EB9F8[];
extern void Frame_PostDrawOverlay(void);
extern void Frame_UpdatePerFrameState(void);

int NamCam_End(void)
{
    int handle1;
    int handle2;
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
