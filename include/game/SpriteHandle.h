#ifndef GAME_SPRITEHANDLE_H
#define GAME_SPRITEHANDLE_H

#include "game/types/ResCtrl.h"

struct ResCtrl;
struct _GXTexObj;
struct _GXTlutObj;

void ResEntry_ReleaseAll(void);
void SpriteHandle_TeardownHook(void);
void SpriteHandle_SetRGB(int handle, unsigned char r, unsigned char g, unsigned char b);
void SpriteHandle_SetScale(int handle, float x, float y);
void SpriteLayer_SetResource(int handle, int id);
void SpriteHandle_DrawAllLayersThunk1(void);
void SpriteHandle_DrawLayerMask(unsigned int mask);
void SpriteHandle_SetRot(int handle, float angle);
void SpriteHandle_SetUV(int handle, float *uv);
void SpriteHandlePool_GC(void);
void SpriteHandle_InitSystem(void);
unsigned char PreloadResource(int id);
int ReleaseResource(int id);
void SpriteHandle_Destroy(int handle);
void SpriteHandle_DrawAllLayersThunk2(void);
void SpriteHandle_DrawSingleLayer(int);
void SpriteHandle_RecomputeCull(int handle);
void SpriteHandle_ResetAll(void);
void SpriteHandle_SetVisible(int handle, unsigned char on);
void SpriteHandle_SetCornerAlpha(int handle, unsigned char alpha);
void SpriteHandle_SetPos(int handle, float x, float y);

unsigned char Resource_LoadTexUV(int id, float *uv, float *uv2 = 0);

/* One sprite pool entry (g_SpriteHandlePool; SpriteHandle.cpp draws and
 * sets them up). */
typedef struct SpriteHandle SpriteHandle;
enum {
    SPRITE_LAYERS = 8 /* SpriteHandle::type; drawn in this order */
};
enum SpriteFlip {
    SPRITE_FLIP_X = 1,
    SPRITE_FLIP_Y = 2
};

struct SpriteHandle {
    /* 0x000 */ signed char active;
    /* 0x004 */ int type;  /* its layer, 0..SPRITE_LAYERS - 1 */
    /* 0x008 */ int next;
    /* 0x00C */ unsigned char keep;
    /* 0x00D */ unsigned char drawn;  /* already drawn this frame */
    /* 0x010 */ int resId;
    /* 0x014 */ struct _GXTexObj *texObj;
    /* 0x018 */ struct _GXTlutObj *tlut;  /* 0: not a CI texture */
    /* 0x01C */ unsigned char tlutName;  /* set from the slot, never read */
    /* 0x020 */ int baseResId;
    /* 0x024 */ signed char tevMode;
    /* 0x025 */ unsigned char depthTest; /* ResCtrl::depthTest */
    /* 0x026 */ unsigned char centered;  /* ResCtrl::centered */
    /* 0x028 */ float x;      /* position (ResCtrl::x) */
    /* 0x02C */ float y;
    /* 0x030 */ float z;
    /* 0x034 */ float rot;
    /* 0x038 */ float texW;
    /* 0x03C */ float texH;
    /* 0x040 */ float scaleX;  /* ResCtrl::scaleX */
    /* 0x044 */ float scaleY;
    /* 0x048 */ signed char uvFlip;  /* enum SpriteFlip, from the signs of the scale */
    /* 0x049 */ unsigned char hasUV;
    /* 0x04C */ float uv[6];
    /* 0x064 */ unsigned int color[4];
    /* 0x074 */ unsigned char flip;  /* enum SpriteFlip, ResCtrl::flipX / flipY */
    /* 0x078 */ int blendType;  /* GXBlendMode */
    /* 0x07C */ int blendSrc;
    /* 0x080 */ int blendDst;
    /* 0x084 */ int blendOp;
    /* 0x088 */ float corner[4][2];
    /* 0x0A8 */ float texUV[2][2];
    /* 0x0B8 */ unsigned char hasTex2;
    /* 0x0BC */ int resId2;
    /* 0x0C0 */ struct _GXTexObj *texObj2;
    /* 0x0C4 */ struct _GXTlutObj *tlut2;
    /* 0x0C8 */ float uv2[2][2];
    /* 0x0D8 */ unsigned char visible;  /* SpriteHandle_SetVisible */
    /* 0x0D9 */ unsigned char onScreen;  /* UpdateCull: some of it is on the screen */
    /* 0x0DA */ signed char dirty;
    /* 0x0DB */ unsigned char pad_0DB[0x1];
    /* 0x0DC */ void (*callback)(void *arg);
    /* 0x0E0 */ void *callbackArg;
    void Draw();
    void UpdateCorners();
    void UpdateCull();

    void DrawDefault();
    void SetupTexGens(int tevChanged, int useTex2, int useTex);
    void SetupChannels(int tevChanged, int useColor);
    void SetupVertexFormat(int tevChanged, int modeChanged, int useColor, int is3D);
    void LoadFirstTexture();
    void LoadSecondTexture();
};

#endif /* GAME_SPRITEHANDLE_H */
