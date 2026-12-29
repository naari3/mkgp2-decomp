#ifndef GAME_NAMCAM_H
#define GAME_NAMCAM_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

extern "C" {

int NamCam_End();
int NamCam_PollImage(char **outData, unsigned int *outSize);
int NamCam_Init();
int NamCam_LoadImage(void *imageData, void *dst, void *info);

}

#include "game/types/NamCamSocket.h"

/* The NAM camera receiver NamCam_Init allocates (g_namCam): the JPEG
 * capture buffer and the socket state behind it. */
typedef struct NamCam NamCam;
struct NamCam {
    /* 0x000 */ char frame[0x80000];
    /* 0x80000 */ NamCamSocket sock;
};

#endif /* GAME_NAMCAM_H */
