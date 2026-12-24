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
void ResCtrl_Clear(struct ResCtrl *);
unsigned char Resource_LoadTexUV(int id, float *uv, float *uv2);
void SpriteHandlePool_GC(void);
int SpriteHandle_CreateDefault(struct ResCtrl *ctrl, int layer);
void SpriteHandle_Destroy(int sprite);
void SpriteHandle_DrawAllLayersThunk2(void);
unsigned char SpriteHandle_DrawOnce(struct ResCtrl *ctrl, int layer);
void SpriteHandle_DrawSingleLayer(int);
void SpriteHandle_RecomputeCull(int sprite);
void SpriteHandle_ResetAll(void);
#ifndef SPRITEHANDLE_OWNER
/* The callers pass an int (no truncation at the call); the definition
 * takes unsigned char. SpriteHandle.cpp defines SPRITEHANDLE_OWNER. */
void SpriteHandle_SetActiveFlag(int sprite, int active);
#endif
void SpriteHandle_SetCornerAlpha(int sprite, unsigned char alpha);
void SpriteHandle_SetPos(int sprite, float x, float y);
void SpriteHandle_SetRGB(int sprite, unsigned char r, unsigned char g, unsigned char b);
void SpriteHandle_SetScale(int sprite, float sx, float sy);
void SpriteLayer_SetResource(int sprite, int id);

#ifdef __cplusplus
}
#endif

#endif /* GAME_SPRITEHANDLE_H */
