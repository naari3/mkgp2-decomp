#ifndef GAME_TYPES_NAMCAM_H
#define GAME_TYPES_NAMCAM_H

#include "game/types/NamCamSocket.h"

/* The NAM camera receiver NamCam_Init allocates (g_namCam): the JPEG
 * capture buffer and the socket state behind it. */
typedef struct NamCam NamCam;
struct NamCam {
    /* 0x000 */ char frame[0x80000];
    /* 0x80000 */ NamCamSocket sock;
};

#endif /* GAME_TYPES_NAMCAM_H */
