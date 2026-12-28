#ifndef GAME_DNSTARTCAMERA_PRIVATE_H
#define GAME_DNSTARTCAMERA_PRIVATE_H

#include "game/miyazakishare/DListUtil.h"
/*
 * 0x8022929C..0x80229998: clDNStartCamera (Dino Dino Jungle start-line
 * cameramen). Ten cameramen turn to face the player while the player is in
 * the start area, and six of them fire flashes (the clDNFlash FlashPart
 * helpers) at random intervals. The TU owns .rodata 0x803D08F0..0x803D0DB0,
 * addressed off one hoisted base.
 */

#include "game/types/MtxTypes.h"

#include "game/types/Vec.h"

#include "game/types/HSD_JObj.h"

#include "game/types/clNormal3D.h"

struct KartDriver;

#include "game/types/GXChannel.h"

#include "game/types/FlashPoint.h"

#include "game/types/clDNStartCamera.h"

extern "C" {
extern KartDriver *g_playerRenderObj;
void __assert(const char *file, int line, const char *cond);
HSD_DObj *HSD_JObjGetDObj(HSD_JObj *jobj);
void HSD_JObjSetFlags(HSD_JObj *jobj, int flags);
void HSD_JObjSetMtxDirtySub(HSD_JObj *jobj);
void HSD_JObjSetupMatrixSub(HSD_JObj *jobj);
#include "game/types/mtx_fns.h"
#include "game/KartItem.h"
double atan2(double y, double x);
int sprintf(char *buf, const char *fmt, ...);
int rand(void);
}

extern const float g_dnStartCameraArea[4];

#include "game/JObjInline.h"

#endif
