#ifndef GAME_NAMCAMFLOW_MISSING_PRIVATE_H
#define GAME_NAMCAMFLOW_MISSING_PRIVATE_H

#include "game/types/Vec2.h"
#include "game/PCBCheck.h"
#include "game/clGame.h"
#include "game/NamCam.h"
#include "game/clTPLLoad.h"
#include "game/types/clButtonLamp.h"
#include "game/types/BackupData.h"
#include "game/G2DLoad.h"

#include <dolphin/gx.h>
#include <dolphin/os/OSCache.h>
/* GXPosition2s16 and GXTexCoord1x8 written out: the SDK inlines from
 * dolphin/gx/GXVert.h change the code of clEzNamCam2's Draw. */
static inline void NamCamPosition(short x, short y) {
    *(volatile short *)0xCC008000 = x;
    *(volatile short *)0xCC008000 = y;
}
static inline void NamCamTexCoord(unsigned char index) {
    *(volatile unsigned char *)0xCC008000 = index;
}

extern "C" {
void DrawNamCamImage(void *dst, void *src, unsigned short width, unsigned short height, int format, unsigned short left, unsigned short top, unsigned short right, unsigned short bottom, unsigned short outWidth, unsigned short outHeight, int outFormat);
#ifdef __MWERKS__ /* elsewhere kNamCamBorderA/B are defined under these names (NamCamFlow_layout_private.h) */
extern const Vec2 kNamCamBorderA[4], kNamCamBorderB[4];
#endif
extern short g_namCamQuadPos[8], g_namCamTexCoords[16];
extern short g_namCamPhotoPosX, g_namCamPhotoPosY;
extern float g_namCamFrameScale;
}

#endif
