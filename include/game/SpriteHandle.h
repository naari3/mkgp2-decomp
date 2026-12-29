#ifndef GAME_SPRITEHANDLE_H
#define GAME_SPRITEHANDLE_H

#include "game/types/ResCtrl.h"

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct ResCtrl;

extern "C" {

unsigned char PreloadResource(int id);
int ReleaseResource(int id);
unsigned char Resource_LoadTexUV(int id, float *uv, float *uv2 = 0);
void SpriteHandlePool_GC(void);
void SpriteHandle_Destroy(int h);
void SpriteHandle_DrawAllLayersThunk2(void);
void SpriteHandle_DrawSingleLayer(int);
void SpriteHandle_InitSystem(void);
void SpriteHandle_RecomputeCull(int h);
void SpriteHandle_ResetAll(void);
void ResEntry_ReleaseAll(void);
void SpriteHandle_TeardownHook(void);
void SpriteHandle_SetActiveFlag(int h, unsigned char on);
void SpriteHandle_SetCornerAlpha(int h, unsigned char a);
void SpriteHandle_SetPos(int h, float x, float y);
void SpriteHandle_SetRGB(int h, unsigned char r, unsigned char g, unsigned char b);
void SpriteHandle_SetScale(int h, float x, float y);
void SpriteLayer_SetResource(int h, int id);

}

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

extern "C" {

void SpriteHandle_DrawAllLayersThunk1(void);
void SpriteHandle_DrawLayerMask(unsigned int mask);
void SpriteHandle_SetRot(int h, float r);
void SpriteHandle_SetUV(int h, float *uv);

}

#endif /* GAME_SPRITEHANDLE_H */
