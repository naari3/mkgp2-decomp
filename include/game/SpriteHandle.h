#ifndef GAME_SPRITEHANDLE_H
#define GAME_SPRITEHANDLE_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct ResCtrl;

#ifdef __cplusplus
extern "C" {
#endif

unsigned char PreloadResource(int id);
int ReleaseResource(int id);
unsigned char Resource_LoadTexUV(int id, float *uv, float *uv2);
void SpriteHandlePool_GC(void);
void SpriteHandle_Destroy(int sprite);
void SpriteHandle_DrawAllLayersThunk2(void);
void SpriteHandle_DrawSingleLayer(int);
void SpriteHandle_InitSystem(void);
void SpriteHandle_RecomputeCull(int sprite);
void SpriteHandle_ResetAll(void);
void ResEntry_ReleaseAll(void);
void SpriteHandle_TeardownHook(void);
#if defined(SPRITEHANDLE_ACTIVE_UCHAR)
/* clRubStar and Sprite.cpp truncate the flag at the call, as the
 * definition's unsigned char asks; they define SPRITEHANDLE_ACTIVE_UCHAR. */
void SpriteHandle_SetActiveFlag(int sprite, unsigned char active);
#elif !defined(SPRITEHANDLE_OWNER)
/* The other callers pass an int (no truncation at the call); the definition
 * takes unsigned char. SpriteHandle.cpp defines SPRITEHANDLE_OWNER. */
void SpriteHandle_SetActiveFlag(int sprite, int active);
#endif
#ifdef SPRITEHANDLE_ALPHA_INT
/* The callers that pass the alpha as an int (no truncation at the call:
 * clRubStar, Sprite.cpp, clFlowRoulette, clCSPartsChallenge, ...) define
 * SPRITEHANDLE_ALPHA_INT; clCrsDisp, HudManager, clTimDisp and clRubDisp
 * truncate, as the definition's unsigned char asks. Both forms are in the binary. */
void SpriteHandle_SetCornerAlpha(int sprite, int alpha);
#else
void SpriteHandle_SetCornerAlpha(int sprite, unsigned char alpha);
#endif
void SpriteHandle_SetPos(int sprite, float x, float y);
#ifdef SPRITEHANDLE_RGB_INT
/* sprite/Sprite.cpp passes the colour as ints (no truncation at the call)
 * and defines SPRITEHANDLE_RGB_INT; the definition takes bytes. */
void SpriteHandle_SetRGB(int sprite, int r, int g, int b);
#else
void SpriteHandle_SetRGB(int sprite, unsigned char r, unsigned char g, unsigned char b);
#endif
void SpriteHandle_SetScale(int sprite, float sx, float sy);
void SpriteLayer_SetResource(int sprite, int id);

#ifdef __cplusplus
}
#endif

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

void SpriteHandle_DrawAllLayersThunk1(void);
void SpriteHandle_DrawLayerMask(unsigned int mask);
void SpriteHandle_SetRot(int h, float r);
void SpriteHandle_SetUV(int h, float *uv);

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
#include "game/types/ResCtrl.h"
extern "C" {
#endif
/* Methods of ResCtrl (C++ calls the members), by the C names their symbols
 * keep: the C units call these. */
void ResCtrl_Clear(struct ResCtrl *);
int SpriteHandle_CreateDefault(struct ResCtrl *ctrl, int layer);
unsigned char SpriteHandle_DrawOnce(struct ResCtrl *ctrl, int layer);
#ifdef __cplusplus
}
#endif

#endif /* GAME_SPRITEHANDLE_H */
