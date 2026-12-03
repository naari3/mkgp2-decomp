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
