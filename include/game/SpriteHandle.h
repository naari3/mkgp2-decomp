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

/* One sprite pool entry (g_SpriteHandlePool; SpriteHandle.cpp draws and
 * sets them up). */
typedef struct SpriteHandle SpriteHandle;
struct SpriteHandle {
    /* 0x000 */ signed char active;
    /* 0x001 */ unsigned char pad_001[0x3];
    /* 0x004 */ int type;
    /* 0x008 */ int next;
    /* 0x00C */ unsigned char keep;
    /* 0x00D */ unsigned char released;
    /* 0x00E */ unsigned char pad_00E[0x2];
    /* 0x010 */ int resId;
    /* 0x014 */ void *texObj;
    /* 0x018 */ void *tlut;
    /* 0x01C */ unsigned char texFmt;
    /* 0x01D */ unsigned char pad_01D[0x3];
    /* 0x020 */ int baseResId;
    /* 0x024 */ signed char tevMode;
    /* 0x025 */ unsigned char posMode;
    /* 0x026 */ unsigned char posMode_026;
    /* 0x027 */ unsigned char pad_027[0x1];
    /* 0x028 */ float x;      /* position (ResCtrl 0x14) */
    /* 0x02C */ float y;
    /* 0x030 */ float z;
    /* 0x034 */ float rot;
    /* 0x038 */ float texW;
    /* 0x03C */ float texH;
    /* 0x040 */ float scaleX;  /* ResCtrl 0x2C */
    /* 0x044 */ float scaleY;
    /* 0x048 */ signed char uvFlip;
    /* 0x049 */ unsigned char hasUV;
    /* 0x04A */ unsigned char pad_04A[0x2];
    /* 0x04C */ float uv[6];
    /* 0x064 */ unsigned int color[4];
    /* 0x074 */ unsigned char flip;
    /* 0x075 */ unsigned char pad_075[0x3];
    /* 0x078 */ int blendType;
    /* 0x07C */ int blendSrc;
    /* 0x080 */ int blendDst;
    /* 0x084 */ int blendOp;
    /* 0x088 */ float corner[4][2];
    /* 0x0A8 */ float texUV[2][2];
    /* 0x0B8 */ unsigned char hasTex2;
    /* 0x0B9 */ unsigned char pad_0B9[0x3];
    /* 0x0BC */ int resId2;
    /* 0x0C0 */ void *texObj2;
    /* 0x0C4 */ void *tlut2;
    /* 0x0C8 */ float uv2[2][2];
    /* 0x0D8 */ unsigned char hasCallback;
    /* 0x0D9 */ unsigned char callbackOn;
    /* 0x0DA */ signed char dirty;
    /* 0x0DB */ unsigned char pad_0DB[0x1];
    /* 0x0DC */ void (*callback)(void *arg);
    /* 0x0E0 */ void *callbackArg;
    void Draw();
    void UpdateCorners();
    void UpdateCull();

    void DrawDefault();
};

#endif /* GAME_SPRITEHANDLE_H */
