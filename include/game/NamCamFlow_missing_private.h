#ifndef GAME_NAMCAMFLOW_MISSING_PRIVATE_H
#define GAME_NAMCAMFLOW_MISSING_PRIVATE_H
#include "game/types/clButtonLamp.h"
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
#include "game/types/BackupData.h"
bool IsSyncReached(void);
void G2D_End();
#include "game/G2DLoad.h"
void *GetDisplayContext(int);
void DrawNamCamImage(void *dst, void *src, unsigned short width, unsigned short height, int format, unsigned short left, unsigned short top, unsigned short right, unsigned short bottom, unsigned short outWidth, unsigned short outHeight, int outFormat);
int PCBComm_ResendDisplayContext(void);
int NamCam_PollImage(char **outData, unsigned int *outSize);
int NamCam_LoadImage(void *imageData, void *dst, void *info);
extern const float lbl_806DA580; /* 640.0f */
extern const float lbl_806DA584; /* 480.0f */
extern const float lbl_806DA58C; /* 240.0f */
extern const float lbl_806DA5B4; /* 100.75f */
extern const float lbl_806DA5B8; /* 38.0f */
extern const float lbl_806DA5BC; /* 243.25f */
extern const float lbl_806DA5C0; /* 202.0f */
extern const float lbl_806DA5E0; /* 16.0f */
extern const float lbl_806DA5E4; /* 12.0f */
extern const float lbl_806DA5E8; /* 305.0f */
extern const float lbl_806DA5EC; /* 140.0f */
extern const float lbl_806DA5F0; /* 0.8f */
extern const float lbl_806DA5F4; /* 1.06667f */
extern const float lbl_806DA5F8[2]; /* {120, 0} */
#ifdef __MWERKS__ /* elsewhere kNamCamBorderA/B are defined under these names (NamCamFlow_layout_private.h) */
extern const float kNamCamBorderA[4][2], kNamCamBorderB[4][2];
#endif
extern short g_namCamQuadPos[8], g_namCamTexCoords[16];
extern short g_namCamPhotoPosX, g_namCamPhotoPosY;
extern float g_namCamFrameScale;
void OverlayView_Setup(unsigned int mode);
}

#endif
