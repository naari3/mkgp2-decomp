#include <dolphin/gx/GXEnum.h>
#include "game/types/HSD_JObj.h"
#include "game/types/c_region.h"
#include "game/ItemObjectManager.h"
#include "game/clNormal3D.h"
C_REGION_BEGIN
/* Classes with constructors: declared as C++. */

C_REGION_END
#pragma cplusplus on
#include "game/types/ResCtrl.h"
#include "game/GameIds.h"
#include "game/types/size_t.h"
#include "game/types/DebrisVec.h"
#include "game/types/DebrisResponder.h"
#include "game/types/DebrisArray.h"
#pragma cplusplus reset
C_REGION_BEGIN

#include "game/DrawEffectAccess.h"
#include "game/types/DrawEffect.h"
#include "game/types/text_word.h"
#include "game/types/Vec.h"
#include "game/types/ItemObject.h"
#include "game/ItemTimer.h"
#include "game/types/ItemWorkCommon.h"
#include "game/ItemEffectBusPrivate.h"
#include "game/types/AnimState.h"
#include "game/types/KartDriver.h"
#include "game/types/Vec3.h"
#include "game/types/TwinYaws.h"
#include "game/types/CameraView.h"
#include "game/types/WGPipeWord.h"
#include "game/types/PlayerData.h"
#include "game/types/PcbLinkSlot.h"
#include "game/types/Vec2.h"
#include "game/types/Int4.h"
#include "game/TripleBladeRing.h"
#include "game/types/WGPipe.h"
/* .rodata 0x80328EB8..0x80329908 starts with the shared speed table; the
 * file's static tables are addressed from it. */
#include "game/speed_curves.h"

#include "game/types/AnimEntry.h"
#include "game/Item.h"
#include "game/BootDispatcher.h"
#include "game/ItemEffectBus.h"
#include "game/SpriteSlot.h"
#include "game/clGame.h"

/* .data: the carrot offsets per character, the two AnimState descriptions
 * of TwinSpriteOverlay and the chara pop joint names. */
Vec g_carrotEffectOffsets[13] = {
    { 0.0f, 3.0f, 0.0f },
    { 0.0f, 4.5f, 0.0f },
    { 0.0f, 2.0f, 0.0f },
    { 0.0f, 2.5f, 0.0f },
    { 0.0f, 1.0f, 0.0f },
    { 0.0f, 3.0f, 0.0f },
    { 0.0f, 1.5f, 0.0f },
    { 0.0f, 3.0f, 0.0f },
    { 0.0f, 4.0f, 0.0f },
    { 0.0f, 4.0f, 0.0f },
    { 0.0f, 2.0f, 0.0f },
    { 0.0f, 3.0f, 0.0f },
    { 0.0f, 1.7f, -1.0f }
};
/* element type read off the values (all small integers), not from code */
int g_twinOverlayAnimA_track0[5] = {
    0, 2, 150, 210, -1
};
float g_twinOverlayAnimA_track8[4] = {
    1.0f, 1.4f, 1.4f, 1.4f
};
float g_twinOverlayAnimA_track9[4] = {
    1.0f, 1.4f, 2.4f, 2.4f
};
float g_twinOverlayAnimA_track11[4] = {
    1.0f, 1.0f, 1.0f, 0.0f
};
AnimEntry g_twinOverlayAnimA[5] = {
    { 0, { 0, 0, 0 }, &g_twinOverlayAnimA_track0 },
    { 8, { 0, 0, 0 }, &g_twinOverlayAnimA_track8 },
    { 9, { 0, 0, 0 }, &g_twinOverlayAnimA_track9 },
    { 11, { 0, 0, 0 }, &g_twinOverlayAnimA_track11 },
    { 13, { 0, 0, 0 }, 0 }
};
/* element type read off the values (all small integers), not from code */
int g_twinOverlayAnimB_track0[4] = {
    0, 7, 210, -1
};
float g_twinOverlayAnimB_track8[3] = {
    0.1f, 1.0f, 1.0f
};
float g_twinOverlayAnimB_track9[3] = {
    0.1f, 1.0f, 2.0f
};
/* element type read off the values (all small integers), not from code */
int g_twinOverlayAnimB_track0b[4] = {
    0, 150, 210, -1
};
float g_twinOverlayAnimB_track11[3] = {
    1.0f, 1.0f, 0.0f
};
AnimEntry g_twinOverlayAnimB[6] = {
    { 0, { 0, 0, 0 }, &g_twinOverlayAnimB_track0 },
    { 8, { 0, 0, 0 }, &g_twinOverlayAnimB_track8 },
    { 9, { 0, 0, 0 }, &g_twinOverlayAnimB_track9 },
    { 0, { 0, 0, 0 }, &g_twinOverlayAnimB_track0b },
    { 11, { 0, 0, 0 }, &g_twinOverlayAnimB_track11 },
    { 13, { 0, 0, 0 }, 0 }
};


const unsigned char g_particleBurstColors[20] = { 0xFF, 0xFF, 0xFF, 0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0x00 };
/* ---- VfxSpritePopup.c ---- */

C_REGION_END
#pragma cplusplus on
extern "C" void ResCtrl_Clear(ResCtrl *);
extern "C" void *SpriteHandle_CreateDefault(ResCtrl *,int);
extern "C" void SpriteHandle_Destroy(void *);
extern "C" void SpriteHandle_SetCornerAlpha(void *,unsigned char);
extern "C" void SpriteHandle_RecomputeCull(void *);

/* ---- VfxBannerSequence_Tick.c ---- */

extern "C" void ResCtrl_Clear(ResCtrl *rc);
extern "C" void *SpriteHandle_CreateDefault(ResCtrl *rc, int layer);
extern "C" void SpriteHandle_SetActiveFlag(void *h, int on);
extern "C" void SpriteLayer_SetResource(void *h, void *res);
extern "C" void SpriteHandle_RecomputeCull(void *h);
extern "C" void SpriteHandle_SetCornerAlpha(void *h, unsigned char alpha);
extern "C" void SpriteHandle_Destroy(void *h);
extern "C" void PreloadResource(void *res);
extern "C" void ReleaseResource(void *res);
#pragma cplusplus reset
C_REGION_BEGIN

/* ---- CelebPop17Spawn.c ---- */
typedef struct CelebPopFx CelebPopFx;
struct CelebPopFx { char p0[16]; int index; char slot[20]; char visible; char p29[3]; float alpha; char p30[0x5c]; Vec pos; char p98[12]; Vec velocity; float scale; signed char state; char pb5[0xcb]; unsigned int timer; };
/* Ghidra currently exposes an untyped parent; fields verified against target. */
void CelebPop17_Update(CelebPopFx *e);
/* ---- CelebPop17Update.c ---- */
/* CelebPop17_Update. Its per-pop tables are file statics, read from the
 * first static object of .rodata (the speed table) with addi+lwzx. Ghidra
 * exposes an untyped self pointer.
 */
/* The callee takes the struct by value here: block-scope prototype. */
#ifdef __MWERKS__
#define VfxSlot_SetPositionFromVec_ByValue__CelebPop17Update(arg0_, arg1_) { extern void VfxSlot_SetPositionFromVec(void*a0, Vec a1); VfxSlot_SetPositionFromVec(arg0_, arg1_); }
#else
static inline void VfxSlot_SetPositionFromVec_ByValue__CelebPop17Update(void*a0, Vec a1) { VfxSlot_SetPositionFromVec(a0, &a1); }
#endif
/* ---- CharaPop12_SpawnAll.c ---- */
#ifdef __MWERKS__
extern void CharaPop12_Update();
#else
void CharaPop12_Update(ItemObject *self);
#endif
/* The callee takes the struct by value here: block-scope prototype. */
#ifdef __MWERKS__
#define SpriteSlot_SetTransform_ByValue__CharaPop12_Update(arg0_, arg1_, arg2_, arg3_) { extern void SpriteSlot_SetTransform(void *slot, Vec pos, Vec rot, float scale); SpriteSlot_SetTransform(arg0_, arg1_, arg2_, arg3_); }
#else
static inline void SpriteSlot_SetTransform_ByValue__CharaPop12_Update(void *slot, Vec pos, Vec rot, float scale) { SpriteSlot_SetTransform(slot, &pos, &rot, scale); }
#endif
extern void Mtx44_Translate(float dst[4][4], float src[4][4], Vec *);
/* The callee takes the struct by value here: block-scope prototype. */
#ifdef __MWERKS__
#define Mtx44_Translate_ByValue__CharaPop12_Update(arg0_, arg1_, arg2_) { extern void Mtx44_Translate(float dst[4][4], float src[4][4], Vec t); Mtx44_Translate(arg0_, arg1_, arg2_); }
#else
static inline void Mtx44_Translate_ByValue__CharaPop12_Update(float dst[4][4], float src[4][4], Vec t) { Mtx44_Translate(dst, src, &t); }
#endif
extern void Matrix4_PreMultiplyRotX(float a, float dst[4][4], float src[4][4]);
extern void Matrix4_PreMultiplyRotY(float a, float dst[4][4], float src[4][4]);
/* The callee takes the struct by value here: block-scope prototype. */
#ifdef __MWERKS__
#define SpriteSlot_SetTransform_ByValue__KartAttachedSpin_Update(arg0_, arg1_, arg2_, arg3_) { extern void SpriteSlot_SetTransform(void *slot, Vec pos, Vec rot, float scale); SpriteSlot_SetTransform(arg0_, arg1_, arg2_, arg3_); }
#else
static inline void SpriteSlot_SetTransform_ByValue__KartAttachedSpin_Update(void *slot, Vec pos, Vec rot, float scale) { SpriteSlot_SetTransform(slot, &pos, &rot, scale); }
#endif
/* ---- TwinSpriteOverlay.c ---- */
/*
 * TwinSpriteOverlay @ 0x800B1670..0x800B1C88.
 *
 * Two-sprite overlay effect: Update spawns two DrawEffect children and two
 * AnimState instances, registers AddDraw as the draw callback; AddDraw
 * queues Render in the sorted draw list; Render draws the child sprite
 * twice, billboarded towards the camera at two fixed screen offsets.
 */
typedef struct TwinOffsets {
    Vec3 v[3];
} TwinOffsets;
typedef float Mtx44[4][4];
typedef float Mtx34[3][4];
extern float AnimState_GetTotalScaleX(void *anim);
extern float AnimState_GetTotalScaleY(void *anim);
extern float AnimState_GetTotalWeight(void *anim);
extern void CObj_GetInterest(void *cobj, Vec3 *out);
extern void *CObj_GetProjMatrix_Cached(void *cobj);
extern void CObj_GetEyePosition(void *cobj, Vec3 *out);
extern void Mtx44_Scale_PerAxis(Mtx44 *dst, Mtx44 *src, float x, float y, float z);
extern float Vec3_HorizontalYawTo(Vec3 *from, Vec3 *to);
extern float Vec3_PitchTo(Vec3 *from, Vec3 *to);
extern void cLNormal3DWrap_Slot_Render(void *slot);
extern void cLNormal3DWrap_Slot_SetMatrixSource(void *slot, Mtx34 *m);
extern void cLNormal3DWrap_Slot_SetRotationQuat(void *slot, float x, float y, float z, float w);
extern void PSMTXMultVec(void *m, Vec3 *src, Vec3 *dst);
extern void Mtx44_TransformVec3(Vec3 *, const float *, Vec3 *);
/* The callee takes the struct by value here: block-scope prototype. */
#ifdef __MWERKS__
#define Mtx44_TransformVec3_ByValue__TwinSpriteOverlay(dst, arg0_, arg1_) { extern Vec3 Mtx44_TransformVec3(const float *m, Vec3 v); (dst) = Mtx44_TransformVec3(arg0_, arg1_); }
#else
static inline Vec3 Mtx44_TransformVec3_ByValue__TwinSpriteOverlay_Fn(const float *m, Vec3 v) { Vec3 port_ret; Mtx44_TransformVec3(&port_ret, m, &v); return port_ret; }
#define Mtx44_TransformVec3_ByValue__TwinSpriteOverlay(dst, arg0_, arg1_) ((dst) = Mtx44_TransformVec3_ByValue__TwinSpriteOverlay_Fn(arg0_, arg1_))
#endif
extern int clDrawMan_AddSorted_NoDepthBias(void *mgr, void (*fn)(void *), void *obj,
                                            float x, float y, float z, float bias);
extern void *AnimStatePool_Alloc(void *desc);
extern void AnimStatePool_Free(void *anim);
extern int AnimState_Step(AnimState *anim);
extern void DrawEffect_NoopUpdate(void);
extern void *g_courseScene3D;
extern struct clDrawManager *g_drawManager;
extern CameraView g_drawEffectCamera;
extern int Rand_RangeInt(int lo, int hi);
/* ---- KartBurstShard_SpawnSet.c ---- */
typedef struct ShardAngles { float a[6]; } ShardAngles;
extern void Mtx44_GetTranslation_ColMajor(Vec *out, float m[4][4]);
/* The callee takes the struct by value here: block-scope prototype. */
#ifdef __MWERKS__
#define Mtx44_TransformVec3_ByValue__KartBurstShard_SpawnSet(arg0_, arg1_, arg2_) { extern void Mtx44_TransformVec3(Vec *out, float m[4][4], Vec in); Mtx44_TransformVec3(arg0_, arg1_, arg2_); }
#else
static inline void Mtx44_TransformVec3_ByValue__KartBurstShard_SpawnSet(Vec *out, float m[4][4], Vec in) { Mtx44_TransformVec3((Vec3 *)out, (const float *)m, (Vec3 *)&in); }
#endif
extern void Mtx44_Scale_Uniform(float s, float dst[4][4], float src[4][4]);
/* The callee takes the struct by value here: block-scope prototype. */
#ifdef __MWERKS__
#define Mtx44_Translate_ByValue__CarrotItemEffect_Update(arg0_, arg1_, arg2_) { extern void Mtx44_Translate(float dst[4][4], float src[4][4], Vec t); Mtx44_Translate(arg0_, arg1_, arg2_); }
#else
static inline void Mtx44_Translate_ByValue__CarrotItemEffect_Update(float dst[4][4], float src[4][4], Vec t) { Mtx44_Translate(dst, src, &t); }
#endif
/* ---- CarrotItemEffect_Render.c ---- */
extern void *HSD_CObjGetCurrent(void);
extern void *HSD_CObjGetViewingMtxPtr(void *cobj);
extern void HSD_StateSetCullMode(int mode);
extern void HSD_StateInvalidate(int state);
extern void GXLoadPosMtxImm(void *mtx, int id);
extern void GXSetCurrentMtx(int id);
extern void GXSetAlphaCompare(int comp0, int ref0, int op, int comp1, int ref1);
extern void GXSetChanCtrl(int chan, int enable, int amb, int mat, int lights, int diff, int attn);
extern void GXSetZMode(int enable, int func, int update);
extern void GXSetBlendMode(int type, int src, int dst, int op);
extern void GXSetNumTexGens(int n);
extern void GXSetTexCoordGen2(int dst, int func, int src, int mtx, int normalize, int ptmtx);
extern void GXSetNumChans(int n);
extern void GXSetNumTevStages(int n);
extern void GXSetTevOrder(int stage, int coord, int map, int color);
extern void GXSetTevOp(int stage, int mode);
extern void GXClearVtxDesc(void);
extern void GXSetVtxDesc(int attr, int type);
extern void GXSetVtxAttrFmt(int fmt, int attr, int cnt, int type, int frac);
extern void GXBegin(int prim, int fmt, int n);
extern void Matrix4_PreMultiplyRotX(float angle, float dst[4][4], float src[4][4]);
extern void Matrix4_PreMultiplyRotY(float angle, float dst[4][4], float src[4][4]);
/* The callee takes the struct by value here: block-scope prototype. */
#ifdef __MWERKS__
#define Mtx44_Translate_ByValue__CarrotItemEffect_Render(arg0_, arg1_, arg2_) { extern void Mtx44_Translate(float dst[4][4], float src[4][4], Vec v); Mtx44_Translate(arg0_, arg1_, arg2_); }
#else
static inline void Mtx44_Translate_ByValue__CarrotItemEffect_Render(float dst[4][4], float src[4][4], Vec v) { Mtx44_Translate(dst, src, &v); }
#endif
#include "game/FaceEffect.h"
extern unsigned char Resource_LoadTexUV(int id, float uv[2][2], int flags);
/* The callee takes the struct by value here: block-scope prototype. */
#ifdef __MWERKS__
#define Mtx44_TransformVec3_ByValue__CarrotItemEffect_Render(arg0_, arg1_, arg2_) { extern void Mtx44_TransformVec3(Vec *out, float m[4][4], Vec v); Mtx44_TransformVec3(arg0_, arg1_, arg2_); }
#else
static inline void Mtx44_TransformVec3_ByValue__CarrotItemEffect_Render(Vec *out, float m[4][4], Vec v) { Mtx44_TransformVec3((Vec3 *)out, (const float *)m, (Vec3 *)&v); }
#endif
#define GXWGFifo (*(volatile WGPipeWord *)0xCC008000)
/* GX state for the carrot and ribbon trails: camera view matrix, alpha
 * blend, one texture; position (f32), color (rgba8) and texcoord (f32)
 * sent direct. 0 when there is no current camera. */
static inline unsigned char SpriteFx_SetupGX(void)
{
    void *cobj = HSD_CObjGetCurrent();
    if (cobj == 0) {
        return 0;
    }
    GXLoadPosMtxImm(HSD_CObjGetViewingMtxPtr(cobj), GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
    GXSetAlphaCompare(GX_GREATER, 0, GX_AOP_OR, GX_GREATER, 0);
    GXSetChanCtrl(GX_COLOR0A0, 0, GX_SRC_VTX, GX_SRC_VTX, 0, GX_DF_NONE, GX_AF_NONE);
    HSD_StateSetCullMode(0);
    GXSetZMode(1, GX_LEQUAL, 1);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_SET);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, 0, GX_PTIDENTITY);
    GXSetNumChans(1);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    return 1;
}
static inline void Carrot_ToCamera(Vec *pos, Vec in)
{
    Vec v;
    v.x = 0.0021f * (in.x - 320.0f);
    v.y = (-0.0021f) * (in.y - 240.0f);
    v.z = in.z - 1.0f;
    PSMTXMultVec((void *)(float (*)[4])CObj_GetProjMatrix_Cached(g_courseScene3D), (Vec3 *)&v, (Vec3 *)&v);
    Vec3_Copy(pos, &v);
}
static inline void Carrot_Billboard(float m[4][4])
{
    Vec eye, at;
    float yaw;
    float pitch;
    CObj_GetEyePosition(g_courseScene3D, (Vec3 *)&eye);
    CObj_GetInterest(g_courseScene3D, (Vec3 *)&at);
    pitch = Vec3_PitchTo((Vec3 *)&at, (Vec3 *)&eye);
    yaw = Vec3_HorizontalYawTo((Vec3 *)&at, (Vec3 *)&eye);
    Matrix4_Identity(m);
    Mtx44_Scale_Uniform(0.072000004f, m, m);
    Matrix4_PreMultiplyRotX(pitch, m, m);
    Matrix4_PreMultiplyRotY(yaw, m, m);
}
/* The callee takes the struct by value here: block-scope prototype. */
#ifdef __MWERKS__
#define Mtx44_TransformVec3_ByValue__CarrotItemEffect_AddDraw(dst, arg0_, arg1_) { extern Vec3 Mtx44_TransformVec3(const float *m, Vec3 v); (dst) = Mtx44_TransformVec3(arg0_, arg1_); }
#else
static inline Vec3 Mtx44_TransformVec3_ByValue__CarrotItemEffect_AddDraw_Fn(const float *m, Vec3 v) { Vec3 port_ret; Mtx44_TransformVec3(&port_ret, m, &v); return port_ret; }
#define Mtx44_TransformVec3_ByValue__CarrotItemEffect_AddDraw(dst, arg0_, arg1_) ((dst) = Mtx44_TransformVec3_ByValue__CarrotItemEffect_AddDraw_Fn(arg0_, arg1_))
#endif
/* ---- KartPair3ArmUpdate.c ---- */
typedef struct Carrots {
    KartDriver *kart;      /* 0x00 */
    KartDriver *owner;     /* 0x04 */
    int names[2];          /* 0x08 the two name sprites (NameSprites_Select) */
    int timer;             /* 0x10 */
    int skipDelay;         /* 0x14 */
    int holdDelay;         /* 0x18 */
    int counter;           /* 0x1C */
    Vec2 pos[3];           /* 0x20 */
    float yaw[3];          /* 0x38 */
    signed char gone[3];   /* 0x44 */
    int se;                /* 0x48 */
} Carrots;
extern PlayerData g_playerData;
#include "game/SoundMgr_SE.h"
/* The callee takes the struct by value here: block-scope prototype. */
#ifdef __MWERKS__
#define SoundMgr_PlaySE_WithChannel_ByValue__KartPair3ArmUpdate(arg0_, arg1_, arg2_) { extern void SoundMgr_PlaySE_WithChannel(int se, Vec pos, int ch); SoundMgr_PlaySE_WithChannel(arg0_, arg1_, arg2_); }
#else
static inline void SoundMgr_PlaySE_WithChannel_ByValue__KartPair3ArmUpdate(int se, Vec pos, int ch) { SoundMgr_PlaySE_WithChannel(se, &pos, ch); }
#endif
extern float Rand_RangeFloatMax(float max);
extern double sin(double);
extern double cos(double);
/* ---- EffectActor_BindKartTargetPair.c ---- */
/* ---- KartShellRibbonDraw.c ---- */
typedef struct RibbonPts { Vec p[8]; } RibbonPts;
typedef struct RibbonSigns { int s[8][2]; } RibbonSigns;
typedef struct RibbonF4 { float v[4]; } RibbonF4;
typedef struct RibbonUvIdx { int i[4][2]; } RibbonUvIdx;
#include "game/ResourceTable_GetFlagsByte.h"
extern unsigned int __cvt_fp2unsigned(float f);
/* The callee takes the struct by value here: block-scope prototype. */
#ifdef __MWERKS__
#define Mtx44_TransformVec3_ByValue__KartShellRibbonDraw(arg0_, arg1_, arg2_) { extern void Mtx44_TransformVec3(Vec *out, float m[4][4], Vec v); Mtx44_TransformVec3(arg0_, arg1_, arg2_); }
#else
static inline void Mtx44_TransformVec3_ByValue__KartShellRibbonDraw(Vec *out, float m[4][4], Vec v) { Mtx44_TransformVec3((Vec3 *)out, (const float *)m, (Vec3 *)&v); }
#endif
extern float FAbs_FloatAsDouble(float f);
static inline int Ribbon_GetKind(int id)
{
    switch (id) {
    case 0xC49: case 0xC4A: case 0xC4B: case 0xC4C:
    case 0xC51: case 0xC52: case 0xC53: case 0xC54:
    case 0xC59: case 0xC5A: case 0xC5B: case 0xC5C:
    case 0xC5E:
    case 0xC61: case 0xC62:
        return 0;
    case 0xC32: case 0xC33: case 0xC34: case 0xC35: case 0xC36: case 0xC37: case 0xC38:
    case 0xC39: case 0xC3A: case 0xC3B: case 0xC3C: case 0xC3D: case 0xC3E:
        return 1;
    default:
        return 2;
    }
}
/* ---- KartShellRibbon_DrawCb.c ---- */
extern void clDrawMan_AddSorted_DepthRange(void *man, void (*draw)(void *), void *obj,
                                           float x, float y, float z, float depth);
static inline void *DrawMan_Get(void)
{
    void *man = g_drawManager;
    if (man == 0) {
        man = 0;
    }
    return man;
}
typedef struct RibbonTexIds { int id[4]; } RibbonTexIds;
/* callees */
extern void Matrix4_PreMultiplyRotZ(float angle, float *dst, float *src);
/* data */
extern struct clDrawManager *g_drawManager;               /* draw manager instance */
/* sdata2 literal pool constants */
extern double sin(double x); /* sin */
extern void DrawEffect_NoopUpdate(void); /* draw-effect factory descriptor */
/* ---- ParticleBurst.c ---- */
/*
 * ParticleBurst @ 0x800B4164..0x800B4804.
 *
 * A burst of 36 coloured quads: Update allocates the particle array, gives
 * each particle a random launch velocity/spin (the second half launches
 * with a per-particle delay), then integrates them with gravity until all
 * have left the screen; DrawCb queues Draw in the sorted draw list; Draw
 * emits one screen-space quad per live particle through the GX FIFO.
 */
typedef struct BurstParticle {
    float x;      /* 0x00 */
    float y;      /* 0x04 */
    float z;      /* 0x08 */
    float rot;    /* 0x0C */
    float vx;     /* 0x10 */
    float vy;     /* 0x14 */
    float vrot;   /* 0x18 */
    signed char delay; /* 0x1C */
    signed char dead;  /* 0x1D */
} BurstParticle;
#define GXFIFO (*(volatile WGPipe *)0xCC008000)
static inline void GXPosition3f32(float x, float y, float z) {
    GXFIFO.f32 = x;
    GXFIFO.f32 = y;
    GXFIFO.f32 = z;
}
static inline void GXColor4u8(unsigned char r, unsigned char g, unsigned char b, unsigned char a) {
    GXFIFO.u8 = r;
    GXFIFO.u8 = g;
    GXFIFO.u8 = b;
    GXFIFO.u8 = a;
}
#define PARTICLES(self) ((BurstParticle *)(self)->target)  /* the effect keeps its particle array there */
extern void HSD_StateInitDirect(int a, int flags);
#include "game/MemoryManager_Alloc.h"
void ParticleBurst_Draw(DrawEffect *self);
typedef struct PBVec3 {
    float x, y, z;
} PBVec3;
/* The callee takes the struct by value here: block-scope prototype. */
#ifdef __MWERKS__
#define Mtx44_TransformVec3_ByValue__ParticleBurst(dst, arg0_, arg1_) { extern PBVec3 Mtx44_TransformVec3(const float *m, PBVec3 v); (dst) = Mtx44_TransformVec3(arg0_, arg1_); }
#else
static inline PBVec3 Mtx44_TransformVec3_ByValue__ParticleBurst_Fn(const float *m, PBVec3 v) { PBVec3 port_ret; Mtx44_TransformVec3((Vec3 *)&port_ret, m, (Vec3 *)&v); return port_ret; }
#define Mtx44_TransformVec3_ByValue__ParticleBurst(dst, arg0_, arg1_) ((dst) = Mtx44_TransformVec3_ByValue__ParticleBurst_Fn(arg0_, arg1_))
#endif
#if defined(__MWERKS__) || !defined(_DOLPHIN_CMATH_H_) /* the host's libm has them */
static inline float sinf(float x)
{
    return (float)sin(x);
}
static inline float cosf(float x)
{
    return (float)cos(x);
}
#endif
extern unsigned int g_risingTextDuration; /* boost frames */
extern float g_risingTextVelocityY;        /* -25.0 start velocity */
extern float g_risingTextBoostAccel;        /* 2.0 boost accel */
extern float g_risingTextAccel;        /* 0.4 accel */
extern float g_risingTextBoostGrowth;        /* 1.5 boost growth */
extern float g_risingTextMaxScale;        /* 15.0 max scale */
float g_risingTextGrowth;        /* growth after the boost (zero: .sbss, never set) */
/* The callee takes the struct by value here: block-scope prototype. */
#ifdef __MWERKS__
#define SpriteSlot_SetTransform_ByValue__RisingTextSprite_Update(arg0_, arg1_, arg2_, arg3_) { extern void SpriteSlot_SetTransform(void *slot, Vec pos, Vec rot, float scale); SpriteSlot_SetTransform(arg0_, arg1_, arg2_, arg3_); }
#else
static inline void SpriteSlot_SetTransform_ByValue__RisingTextSprite_Update(void *slot, Vec pos, Vec rot, float scale) { SpriteSlot_SetTransform(slot, &pos, &rot, scale); }
#endif
extern void *CObj_GetProjMatrix_Cached(void *scene);
static inline void ScreenToWorld(Vec *out, Vec screen)
{
    Vec v;
    v.x = 0.0021f * (screen.x - 320.0f);
    v.y = (-0.0021f) * (screen.y - 240.0f);
    v.z = screen.z - 1.0f;
    PSMTXMultVec(CObj_GetProjMatrix_Cached(g_courseScene3D), (Vec3 *)&v, (Vec3 *)&v);
    Vec3_Copy(out, &v);
}
extern void clItemBoxResponder_Rebind(void *responder);
/* ---- DebrisArrayDraw.c ---- */
/* Narrow layout from target access and existing DrawForward ABI. */
extern struct clDrawManager *g_drawManager;
void DebrisArray_DrawForward(DebrisArray*);
unsigned char clItemBoxResponder_TickDebris(DebrisResponder*);
void clItemBoxResponder_DebrisArray_Dtor(DebrisResponder*,int);
static inline void *GetDrawManager() {
 void *p;
 if ((p = g_drawManager) == 0) p = 0;
 return p;
}
/* ---- DebrisArray.c ---- */

C_REGION_END
#pragma cplusplus on
void *operator new(size_t);
void operator delete(void *);

extern "C" void VfxSpritePopup_TickType0(DrawEffect *p);
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void VfxSpritePopup_TickType1(DrawEffect *p);

extern "C" void VfxBannerSequence_Tick(DrawEffect *self);
#pragma cplusplus reset
C_REGION_BEGIN

void CelebPop17_SpawnAll(DrawEffect *parent);

void CelebPop17_Update(CelebPopFx *e);

void CharaPop12_SpawnAll(void *effect);

void CharaPop12_Update(ItemObject *self);

void CourseInteractMover_Update(ItemObject *self);

void KartAttachedSpin_Update(ItemObject *self);

void TwinSpriteOverlay_Render(void *arg);

void TwinSpriteOverlay_AddDraw(VfxSlot *self);

void TwinSpriteOverlay_Update(DrawEffect *self);

void KartFadeInEffect_Update(DrawEffect *self);

void KartBurstShard_Update(DrawEffect *self);

void KartBurstShard_SpawnSet(DrawEffect *self);

void CarrotItemEffect_Update(ItemObject *self);

void CarrotItemEffect_Render(ItemObject *self);

void CarrotItemEffect_AddDraw(char *self);

void KartPair3ArmUpdate(ItemObject *self);

void EffectActor_BindKartTargetPair(ItemObject *self, KartDriver *kart, KartDriver *target);

void KartShellRibbonDraw(DrawEffect *self);

void KartShellRibbon_DrawCb(DrawEffect *self);

void KartShellRibbon_Update(DrawEffect *self);





void ParticleBurst_Draw(DrawEffect *self);

void ParticleBurst_DrawCb(DrawEffect *self);

void ParticleBurst_Update(DrawEffect *self);

void RisingTextSprite_Update(ItemObject *self);

void SpawnRisingTextAndBurst(DrawEffect *effect);

void DebrisArray_DrawForward(DebrisArray *self);

void DebrisArray_DrawCb(DebrisArray *self);

C_REGION_END
#pragma cplusplus on
extern "C" void DebrisArray_Update(DebrisArray *self);
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void DebrisArray_Update(DebrisArray *self)
{
    switch (self->state) {
    case 0:
        self->responder = new DebrisResponder(self->position, self->velocity);
        self->slot.draw = reinterpret_cast<void (*)(VfxSlot *)>(DebrisArray_DrawCb);
        self->slot.drawArg = self;
        ++self->state;
        /* fall through */
    case 1:
        if (clItemBoxResponder_TickDebris(self->responder) == 1) {
            delete self->responder;
            DrawEffect_Free(self);
            return;
        }
    }
    if (self->cleanup) {
        delete self->responder;
        DrawEffect_Free(self);
    }
}
#pragma cplusplus reset
C_REGION_BEGIN

void DebrisArray_DrawCb(DebrisArray *self) {
 clDrawMan_AddSorted_DepthRange(GetDrawManager(),(void (*)(void *))DebrisArray_DrawForward,self,self->position.x,self->position.y,self->position.z,0.0f);
}

/* ---- DebrisArray_DrawForward.c ---- */
void DebrisArray_DrawForward(DebrisArray *self) {
    clItemBoxResponder_Rebind(self->responder);
}

/* ---- SpawnRisingTextAndBurst.c ---- */
void SpawnRisingTextAndBurst(DrawEffect *effect)
{
    Vec3_Copy(&((ItemObject *)ItemObject_AllocFromPool((void (*)(ItemObject *))RisingTextSprite_Update))->position, &effect->pos);
    DrawEffect_SpawnDirect((void *)ParticleBurst_Update);
    DrawEffect_Free(effect);
}

/* ---- RisingTextSprite_Update.c ---- */
/* RisingTextSprite_Update (0x800B4804): screen-space text sprite (id 0x91)
 * that rises from the screen centre while growing, then is freed once it
 * leaves the top of the 640x480 view. Speed and growth come from the
 * tunable globals in .sdata. Screen coords are unprojected through the
 * course scene's cached projection matrix. */
void RisingTextSprite_Update(ItemObject *self)
{
    ItemWorkCommon *w = (ItemWorkCommon *)self->work;
    switch (self->state) {
    case 0:
        SpriteSlot_InitLoop(&self->sprite, 0x91);
        self->sprite.flags = 1;
        SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 3, 0.0f);
        GetSpawnPosition(&self->position, 320.0f, 240.0f, 0.0f);
        self->velocity.y = g_risingTextVelocityY;
        self->scale = 0.0f;
        (w->timers[0]) = g_risingTextDuration;
        self->state = 1;
    case 1:
        if ((w->timers[0]) != 0) {
            self->velocity.y += g_risingTextBoostAccel;
        } else {
            self->velocity.y += g_risingTextAccel;
        }
        self->position.y += self->velocity.y;
        if ((w->timers[0]) != 0) {
            self->scale += g_risingTextBoostGrowth;
        } else {
            self->scale += g_risingTextGrowth;
        }
        if (g_risingTextMaxScale < self->scale) {
            self->scale = g_risingTextMaxScale;
        }
        if (720.0f < self->position.y) {
            SpriteSlot_Container_Free(self);
            return;
        }
        break;
    }

    {
        Vec pos;
        float sc;
        ScreenToWorld(&pos, self->position);
        sc = 0.02f * self->scale;
        SpriteSlot_SetTransform_ByValue__RisingTextSprite_Update(&self->sprite, pos, self->rotation, sc);
    }
    if ((w->timers[0]) != 0) (w->timers[0])--;
    if ((w->timers[1]) != 0) (w->timers[1])--;
    if ((w->timers[2]) != 0) (w->timers[2])--;
    if ((w->timers[3]) != 0) (w->timers[3])--;
}

#pragma push
#pragma use_lmw_stmw on
void ParticleBurst_Update(DrawEffect *self)
{
    float edge;
    float angle;
    int i;
    int allDead;
    float speed;
    int late;

    allDead = 1;
    switch (self->state) {
    case 0:
        self->slot.active = 1;
        self->target = (unsigned char *)AllocArray(36 * sizeof(BurstParticle));
        for (i = 0; i < 36; i++) {
            late = i >= 36 / 2;
            PARTICLES(self)[i].x = 320.0f;
            PARTICLES(self)[i].y = 240.0f;
            if (!late) {
                PARTICLES(self)[i].z = 0.1f;
            } else {
                PARTICLES(self)[i].z = -0.1f;
            }
            if (late) {
                speed = Rand_RangeFloat(8.0f, 12.0f);
            } else {
                speed = Rand_RangeFloat(8.0f, 15.0f);
            }
            angle = 0.017453289f * (180.0f + Rand_RangeFloat(-90.0f, 90.0f));
            PARTICLES(self)[i].vx = speed * sinf(angle);
            PARTICLES(self)[i].vy = speed * cosf(angle);
            PARTICLES(self)[i].rot = BuildOrientationFromYaw(0.017453289f * Rand_RangeFloatMax(360.0f));
            PARTICLES(self)[i].vrot = Rand_RangeFloat(0.087266445f, 0.17453289f);
            if (0.0f < PARTICLES(self)[i].vx) {
                PARTICLES(self)[i].vrot *= -1.0f;
            }
            if (!late) {
                PARTICLES(self)[i].delay = 0;
            } else {
                PARTICLES(self)[i].delay = i % 10;
            }
            PARTICLES(self)[i].dead = 0;
        }
        self->slot.draw = (void (*)(VfxSlot *))ParticleBurst_DrawCb;
        self->slot.drawArg = self;
        self->state++;
    case 1:
        edge = 50.0f;
        for (i = 0; i < 36; i++) {
            if (PARTICLES(self)[i].dead == 0) {
                if (PARTICLES(self)[i].delay != 0) {
                    PARTICLES(self)[i].delay--;
                } else {
                    PARTICLES(self)[i].vy += 0.1f;
                    PARTICLES(self)[i].x += PARTICLES(self)[i].vx;
                    PARTICLES(self)[i].y += PARTICLES(self)[i].vy;
                    PARTICLES(self)[i].rot = BuildOrientationFromYaw(PARTICLES(self)[i].rot + PARTICLES(self)[i].vrot);
                    if (PARTICLES(self)[i].x < -edge) {
                        PARTICLES(self)[i].dead = 1;
                    }
                    if (690.0f < PARTICLES(self)[i].x) {
                        PARTICLES(self)[i].dead = 1;
                    }
                    if (PARTICLES(self)[i].y < -edge) {
                        PARTICLES(self)[i].dead = 1;
                    }
                    if (530.0f < PARTICLES(self)[i].y) {
                        PARTICLES(self)[i].dead = 1;
                    }
                }
            }
            if (PARTICLES(self)[i].dead == 0) {
                allDead = 0;
            }
        }
        if (allDead) {
            MemoryManager_Free(PARTICLES(self));
            DrawEffect_Free(self);
        }
        break;
    }
}
#pragma pop

void ParticleBurst_DrawCb(DrawEffect *self) {
    PBVec3 p = {0.0f, 0.0f, 1.0f};
    Mtx44_TransformVec3_ByValue__ParticleBurst(p, &g_drawEffectCamera.world[0][0], p);
    clDrawMan_AddSorted_NoDepthBias(g_drawManager == 0 ? 0 : g_drawManager, (void (*)(void *))ParticleBurst_Draw, self, p.x, p.y, p.z, 0.0f);
}

#pragma push
#pragma use_lmw_stmw on
void ParticleBurst_Draw(DrawEffect *self) {
    Mtx44 m;
    Mtx34 m34;
    BurstParticle *p;
    const unsigned char *c;
    float x;
    float y;
    float z;
    float n;
    float h;
    float zero;
    int r;
    int g;
    int b;
    int i;

    HSD_StateSetCullMode(0);
    HSD_StateInitDirect(0, 0x40000002);
    GXSetZMode(1, GX_LEQUAL, 1);
    n = 0.02f;
    n = -n;
    for (i = 0; i < 36; i++) {
        p = &PARTICLES(self)[i];
        if (p->dead == 0 && p->delay == 0) {
            x = 0.0021f * (p->x - 320.0f);
            y = (-0.0021f) * (p->y - 240.0f);
            z = p->z - 1.0f;
            c = ((const unsigned char (*)[3])g_particleBurstColors)[i % 6];
            r = c[0];
            g = c[1];
            b = c[2];
            Matrix4_Identity((float (*)[4])&m);
            Matrix4_PreMultiplyRotZ(PARTICLES(self)[i].rot, (float *)&m, (float *)&m);
            Matrix4_PreMultiplyTranslation(x, y, z, (float (*)[4])&m, (float (*)[4])&m);
            DbgScene_CopyMatrix3x4Transpose(&m34, (float (*)[4])&m);
            GXLoadPosMtxImm(&m34, GX_PNMTX0);
            GXSetCurrentMtx(GX_PNMTX0);
            GXBegin(GX_QUADS, GX_VTXFMT0, 4);
            zero = 0.0f;
            h = 0.02f;
            GXPosition3f32(n, n, zero);
            GXColor4u8(r, g, b, 0xFF);
            GXPosition3f32(h, n, zero);
            GXColor4u8(r, g, b, 0xFF);
            GXPosition3f32(h, h, zero);
            GXColor4u8(r, g, b, 0xFF);
            GXPosition3f32(n, h, zero);
            GXColor4u8(r, g, b, 0xFF);
        }
    }
}
#pragma pop

/* ---- TripleBladeRing_Update.c ---- */
/*
 * TripleBladeRing_Update (0x800B4094 size:0xD0) - matched 100%
 *
 * Per-frame update. First-frame init: spawns the two child draw-effect
 * actors from factory DrawEffect_NoopUpdate, binds sub-effect resources 0x90/0x91,
 * clears their +0x28 flags, seeds masterPhase and installs
 * TripleBladeRing_DrawCb as the draw callback. On termination flag:
 * frees both children then self.
 *
 * Notes:
 * - initFlag/termFlag are signed char (lbz + extsb. tests).
 * - 0.0f must stay `extern const float`: the scheduler hoists
 *   the lfs above the two u8 stores only when the load is const
 *   (type-based aliasing blocks the motion otherwise).
 */
void TripleBladeRing_Update(TripleBladeRing *self)
{
    if (self->initFlag == 0) {
        self->slotA = (DrawEffectActor *)DrawEffect_SpawnDirect((void *)DrawEffect_NoopUpdate);
        self->slotB = (DrawEffectActor *)DrawEffect_SpawnDirect((void *)DrawEffect_NoopUpdate);
        VfxSlot_BindResource(self->slotA->bindSlot, 0x90);
        VfxSlot_BindResource(self->slotB->bindSlot, 0x91);
        self->slotA->flag28 = 0;
        self->slotB->flag28 = 0;
        self->masterPhase = 0.0f;
        self->drawFn = TripleBladeRing_DrawCb;
        self->drawArg = self;
        self->initFlag = self->initFlag + 1;
    }
    if (self->termFlag != 0) {
        DrawEffect_Free(self->slotA);
        DrawEffect_Free(self->slotB);
        DrawEffect_Free(self);
    }
}

/* ---- TripleBladeRing_SetWorldYaw.c ---- */
/*
 * TripleBladeRing_SetWorldYaw (0x800B3ED4 size:0x1C0)
 *
 * Per-frame pose setter: copies the kart world matrix into self->mtx,
 * stores the yaw, derives the world position, and advances the master
 * phase + sin phase + 3 staggered per-arm blade phases (wrap-normalize
 * against sdata2 limits, staggers from rodata (*(TBRVec3 *)g_tripleBladeRingStagger)).
 *
 * The master phase is advanced with `++`: written `+= 1.0f` the 1.0 and
 * the 90.0 of the wrap test swap their registers (f0 / f1), which used to
 * be worked around with `#pragma opt_common_subs off`.
 */
void TripleBladeRing_SetWorldYaw(TripleBladeRing *self, void *worldMtx, float yaw)
{
    int i;

    if (self != 0) {
        Mtx_TransposeToMtx44((float (*)[4])self->mtx, worldMtx);
        self->angle = yaw;
        Mtx44_GetTranslation_ColMajor((Vec *)&self->pos, (float (*)[4])self->mtx);

        self->masterPhase++;
        if (90.0f < self->masterPhase) {
            self->masterPhase -= 90.0f;
        }

        self->phaseSin = self->masterPhase;
        while (30.0f < self->phaseSin) {
            self->phaseSin -= 30.0f;
        }
        self->phaseSin = self->phaseSin / 30.0f;
        self->phaseSin = (float)sin(6.283184f * self->phaseSin);

        {
            float stag[3] = {0.0f, 15.0f, 30.0f};

            for (i = 0; i < 3; ++i) {
                self->phases[i] = self->masterPhase + stag[i];
                while (45.0f < self->phases[i]) {
                    self->phases[i] -= 45.0f;
                }
                self->phases[i] = self->phases[i] / 45.0f;
                self->phases[i] = 1.5f * (1.0f - self->phases[i]);
            }
        }
    }
}

void TripleBladeRing_DrawCb(TripleBladeRing *self)
{
    TBRVec3 pos;
    TBRVec3 tmp;
    void *mgr;
    float mag;

    Vec3_Subtract_DestFirst((Vec *)&tmp, (const Vec *)(TBRVec3 *)(&g_drawEffectCamera.eye), (const Vec *)&self->pos);
    mag = Vec3_Magnitude_Wrapper((const Vec *)&tmp);
    Vec3_Scale(1.0f / mag, (Vec *)&tmp, (const Vec *)&tmp);
    Vec3_Add_DestFirst((Vec *)&pos, (const Vec *)&self->pos, (const Vec *)&tmp);
    if ((mgr = g_drawManager) == 0) {
        mgr = 0;
    }
    clDrawMan_AddSorted_DepthRange(mgr, (void (*)(void *))TripleBladeRing_Draw, self, pos.x, pos.y, pos.z, 0.0f);
}

/* ---- TripleBladeRing.c ---- */
/*
 * TripleBladeRing_Draw (0x800B3C8C size:0x1AC) +
 * TripleBladeRing_DrawCb (0x800B3E38 size:0x9C)
 *
 * Draw path of the rotating 6-blade ring item effect. DrawCb computes a
 * camera-biased depth-sort position and registers Draw with the draw
 * manager; Draw renders 3 arms x 2 mirrored blades via cLNormal3DWrap.
 *
 * Both matched 100% (SHA-1 OK). Notes:
 * - g_drawEffectCamera.eye (camera position): the two-step addi (lis/addi +
 *   addi 0x80) comes out of the plain member address.
 * - 0.0f is declared `extern const float` (repo convention for
 *   sdata2 literal-pool floats), but Draw must RELOAD it at each call
 *   site inside the loop (target has no loop-invariant hoist). The
 *   `*(volatile float *)&0.0f` read into a local defeats the
 *   const hoist while keeping the lfs+fmr arg pattern.
 * - Draw GPR callee-saved webs follow decl order (fx, i, slot ->
 *   r30, r29, r28); m must be declared before xf for the stack layout
 *   (later decl = lower address).
 */
void TripleBladeRing_Draw(TripleBladeRing *self)
{
    float m[16];
    float xf[12];
    TripleBladeRingFx *fx;
    int i;
    void *slot;
    float scale;
    DrawEffectActor *actor;

    actor = self->slotB;
    fx = (TripleBladeRingFx *)&self->slotA;
    if (actor != 0) {
        slot = actor->wrapSlot;
        cLNormal3DWrap_Slot_SetRotationQuat(slot, 1.0f, 1.0f, 1.0f, self->angle);
        for (i = 0; i < 3; i++) {
            scale = 0.4f * fx->phases[i];
            Matrix4_Identity((float (*)[4])m);
            Matrix4_PreMultiplyTranslation((-3.0f), 0.0f, 0.0f, (float (*)[4])m, (float (*)[4])m);
            Mtx44_Scale_Uniform(scale, (float (*)[4])m, (float (*)[4])m);
            Matrix4_PreMultiplyTranslation(1.2f, 5.5f, (-0.5f), (float (*)[4])m, (float (*)[4])m);
            Matrix4_Multiply((float (*)[4])m, (float (*)[4])m, (float (*)[4])fx->mtx);
            DbgScene_CopyMatrix3x4Transpose(xf, (float (*)[4])m);
            cLNormal3DWrap_Slot_SetMatrixSource(slot, (Mtx34 *)xf);
            cLNormal3DWrap_Slot_Render(slot);

            Matrix4_Identity((float (*)[4])m);
            Matrix4_PreMultiplyTranslation((-3.0f), 0.0f, 0.0f, (float (*)[4])m, (float (*)[4])m);
            Matrix4_PreMultiplyRotZ(3.141592f, m, m);
            Mtx44_Scale_Uniform(scale, (float (*)[4])m, (float (*)[4])m);
            Matrix4_PreMultiplyTranslation((-1.2f), 5.5f, (-0.5f), (float (*)[4])m, (float (*)[4])m);
            Matrix4_Multiply((float (*)[4])m, (float (*)[4])m, (float (*)[4])fx->mtx);
            DbgScene_CopyMatrix3x4Transpose(xf, (float (*)[4])m);
            cLNormal3DWrap_Slot_SetMatrixSource(slot, (Mtx34 *)xf);
            cLNormal3DWrap_Slot_Render(slot);
        }
    }
}

/* Picks the name sprite and the voice-line sprite of a kart's driver and
 * preloads them: ids[0] the name, ids[1] the line. Shared by the carrot and
 * the shell ribbon effects, so its table is emitted once. */
static inline void NameSprites_Select(int *ids, KartDriver *driver)
{
    ids[0] = -1;
    ids[1] = -1;
    {
        int lines[4] = {0x2B00, 0x2B01, 0x2B02, 0x2B03};
        int slot = driver->slot;
        if (g_gameMode == GAMEMODE_GP) {
            if (GetVBlankFlag() && VBlankValue_Get() != 1 && g_playerData.camera && g_namCamFlag &&
                slot != 6) {
                ids[0] = FaceEffect_GetNameRes(slot, driver->chara, 0);
                ids[1] = lines[slot];
            }
        } else if (g_gameMode == GAMEMODE_VS && slot != 6 && PcbSlot_GetByIndex(slot)->hdr.bytes.status.confirmed) {
            ids[0] = FaceEffect_GetNameRes(slot, driver->chara, 1);
            ids[1] = lines[slot];
        }
        if (ids[0] == -1 && ids[1] == -1) {
            ids[0] = FaceEffect_GetNameRes(6, driver->chara, 0);
            ids[1] = -1;
        }
        if (ids[0] != -1) {
            PreloadResource((void *)ids[0]);
        }
        if (ids[1] != -1) {
            PreloadResource((void *)ids[1]);
        }
    }
}

/* ---- KartShellRibbon_Update.c ---- */
/* KartShellRibbon_Update (0x800B3AA8): on its first tick it picks the
 * ribbon texture pair for the owner's player slot, from the cab/camera
 * state in arcade mode or from the PCB slot flags in mode 2. It falls back
 * to slot 6, preloads both textures and installs the draw callback. On
 * finish it releases them. */
void KartShellRibbon_Update(DrawEffect *self)
{
    if (!self->state) {
        NameSprites_Select(&self->handle[0].id, self->driver);
        self->slot.draw = (void (*)(VfxSlot *))KartShellRibbon_DrawCb;
        self->slot.drawArg = self;
        self->state++;
    }

    if (self->finished) {
        if (self->handle[0].id != -1) {
            ReleaseResource((void *)self->handle[0].id);
        }
        if (self->handle[1].id != -1) {
            ReleaseResource((void *)self->handle[1].id);
        }
        DrawEffect_Free(self);
    }
}

void KartShellRibbon_DrawCb(DrawEffect *self)
{
    Vec at;
    Vec dir;

    Vec3_Subtract_DestFirst((Vec *)&dir, (const Vec *)&g_drawEffectCamera.eye, (const Vec *)&self->pos);
    Vec3_Scale(1.0f / Vec3_Magnitude_Wrapper((const Vec *)&dir), (Vec *)&dir, (const Vec *)&dir);
    Vec3_Add_DestFirst((Vec *)&at, (const Vec *)&self->pos, (const Vec *)&dir);
    clDrawMan_AddSorted_DepthRange(DrawMan_Get(), (void (*)(void *))KartShellRibbonDraw, self, at.x, at.y, at.z, 0.0f);
}

/* KartShellRibbonDraw's tables (copied into locals): panel corners (back
 * then front), the corner signs, two zeroed scratch rows and the uv corners. */
static const RibbonPts sRibbonPts = {{
    {-1.61452f, 1.54501f, 0.28736f},
    {1.58029f, 1.54501f, 0.28736f},
    {1.58029f, 5.03625f, 0.28736f},
    {-1.61452f, 5.03625f, 0.28736f},
    {-1.61452f, 1.54501f, 0.087359995f},
    {1.58029f, 1.54501f, 0.087359995f},
    {1.58029f, 5.03625f, 0.087359995f},
    {-1.61452f, 5.03625f, 0.087359995f}
}};
static const RibbonSigns sRibbonSigns = {{{-1, -1}, {1, -1}, {1, 1}, {-1, 1}, {-1, -1}, {1, -1}, {1, 1}, {-1, 1}}};
static const RibbonF4 sRibbonDims = {{0.0f, 0.0f, 0.0f, 0.0f}};
static const RibbonF4 sRibbonCtr = {{0.0f, 0.0f, 0.0f, 0.0f}};
static const RibbonUvIdx sRibbonUvIdx = {{{0, 1}, {1, 1}, {1, 0}, {0, 0}}};

#pragma push
#pragma use_lmw_stmw on
/* KartShellRibbonDraw (0x800B3250): draws the shell-ribbon board behind a
 * kart. It sets up a one-texture, vertex-colour GX pass, then draws the
 * back panel (texture 0x174) and the front ribbon (texture 0x170) as quads
 * through the effect's transposed world matrix. Front ribbons in the
 * "stretched" id ranges are rebuilt from the texture's own size, centred on
 * the panel. Its tables are file statics, which the compiler reads from
 * the first static object of .rodata (the speed table) plus an offset.
 *
 * The stretched-ribbon loop shares its half-scale value with the width
 * calculation. */
void KartShellRibbonDraw(DrawEffect *self)
{
    if (SpriteFx_SetupGX()) {
        int color;
        Vec pts[8];
        float m[4][4];
        int signs[8][2];
        Vec out[4];
        int uvIdx[4][2];
        float dims[4];
        float ctr[4];
        float uv0[2][2];
        Vec v;
        Vec p;
        float uv1[2][2];
        int i;

        /* 64-bit mask: GC/1.3.2 then loads -0x100 and ORs it (li, or) instead of oris/ori. */
        color = (int)(__cvt_fp2unsigned(255.0f * self->slot.alpha) | 0xFFFFFFFFFFFFFF00LL);
        Mtx_TransposeToMtx44(m, self->slot.mtx);
        *(RibbonPts *)pts = sRibbonPts;
        *(RibbonSigns *)signs = sRibbonSigns;
        *(RibbonF4 *)dims = sRibbonDims;
        dims[0] = FAbs_FloatAsDouble(pts[0].x - pts[1].x);
        dims[1] = FAbs_FloatAsDouble(pts[1].y - pts[2].y);
        dims[2] = FAbs_FloatAsDouble(pts[4].x - pts[5].x);
        dims[3] = FAbs_FloatAsDouble(pts[5].y - pts[6].y);
        *(RibbonF4 *)ctr = sRibbonCtr;
        ctr[0] = (pts[0].x + pts[1].x) / 2.0f;
        ctr[1] = (pts[1].y + pts[2].y) / 2.0f;
        ctr[2] = (pts[4].x + pts[5].x) / 2.0f;
        ctr[3] = (pts[5].y + pts[6].y) / 2.0f;
        *(RibbonUvIdx *)uvIdx = sRibbonUvIdx;

        if (self->handle[1].id != -1) {
            if (!Resource_LoadTexUV(self->handle[1].id, uv0, 0)) {
                return;
            }
            GXBegin(GX_QUADS, GX_VTXFMT0, 4);
            for (i = 0; i < 4; i++) {
                Mtx44_TransformVec3_ByValue__KartShellRibbonDraw(&v, m, pts[i + 4]);
                GXWGFifo.f = v.x;
                GXWGFifo.f = v.y;
                GXWGFifo.f = v.z;
                GXWGFifo.u = color;
                GXWGFifo.f = uv0[uvIdx[i][0]][0];
                GXWGFifo.f = uv0[uvIdx[i][1]][1];
            }
        }

        if (self->handle[0].id != -1) {
            int id = self->handle[0].id;
            int kind = Ribbon_GetKind(id);

            if (kind == 0) {
                for (i = 0; i < 4; i++) {
                    Mtx44_TransformVec3_ByValue__KartShellRibbonDraw(&out[i], m, pts[i]);
                }
            } else {
                float sx;
                float sy;
                float h;
                float cy;
                float scale = 1.0f / (1.4f * g_faceIconScaleX);
                float off = 0.0f;

                if (kind == 1) {
                    off = 10.0f;
                }
                ResourceTable_GetSizeXY(id, &sx, &sy);
                h = dims[1];
                cy = ctr[1];
                for (i = 0; i < 4; i++) {
                    p.x = pts[i].x;
                    p.y = pts[i].y;
                    p.z = pts[i].z;
                    p.x = scale * (dims[0] / 2.0f / 64.0f * (sx / 2.0f));
                    if (signs[i][0] == 1) {
                        p.x = ctr[0] + p.x;
                    } else {
                        p.x = ctr[0] - p.x;
                    }
                    if (signs[i][1] == 1) {
                        p.y = scale * (h / 2.0f / 64.0f * (sy / 2.0f + off));
                    } else {
                        p.y = scale * (h / 2.0f / 64.0f * (sy / 2.0f - off));
                    }
                    if (signs[i][1] == 1) {
                        p.y = cy + p.y;
                    } else {
                        p.y = cy - p.y;
                    }
                    Mtx44_TransformVec3_ByValue__KartShellRibbonDraw(&out[i], m, p);
                }
            }

            if (!Resource_LoadTexUV(self->handle[0].id, uv1, 0)) {
                return;
            }
            GXBegin(GX_QUADS, GX_VTXFMT0, 4);
            {
                Vec *o = out;
                int (*ui)[2] = uvIdx;
                for (i = 0; i < 4; i++, o++, ui++) {
                    GXWGFifo.f = o->x;
                    GXWGFifo.f = o->y;
                    GXWGFifo.f = o->z;
                    GXWGFifo.u = color;
                    GXWGFifo.f = uv1[(*ui)[0]][0];
                    GXWGFifo.f = uv1[(*ui)[1]][1];
                }
            }
        }
        HSD_StateInvalidate(-1);
    }
}
#pragma pop

/* The carrot effect's karts: the thrower and the kart it hit. */
void EffectActor_BindKartTargetPair(ItemObject *self, KartDriver *kart, KartDriver *target)
{
    Carrots *c = (Carrots *)self->work;
    c->kart = kart;
    c->owner = target;
}

#pragma push
#pragma use_lmw_stmw on
/* KartPair3ArmUpdate (0x800B2AF8): carrot item effect (sprite 0x8D). Three
 * carrots wander around the screen, bouncing off its edges, while the
 * horn SE loops; once the timer runs out they leave the screen and the
 * effect frees itself. Picks the character voice lines on its first frame. */
void KartPair3ArmUpdate(ItemObject *self)
{
    Carrots *c = (Carrots *)self->work;
    int i;

    switch (self->state) {
    case 0: {
        SpriteSlot_InitNonLoop(&self->sprite, 0x8D);
        self->sprite.flags = 1;
        self->draw = (void (*)(void *))CarrotItemEffect_AddDraw;
        self->drawArg = self;
        NameSprites_Select(c->names, c->kart);
        c->timer = 600;
        c->skipDelay = 3;
        c->holdDelay = 3;
        for (i = 0; i < 3; i++) {
            Vec yaw = {0.0f, 2.0943947f, 4.1887894f};
            c->pos[i].x = 320.0f;
            c->pos[i].y = 240.0f;
            c->yaw[i] = (&yaw.x)[i];
            c->gone[i] = 0;
        }
        c->se = -1;
        self->state++;
    }
    case 1:
        break;
    }

    if (c->se < 0) {
        c->se = SoundMgr_CountActiveSEInstances(0xCD);
        if (c->se >= 0) {
            SoundMgr_PlaySE_Positional(0xCD, g_drawEffectCamera.eye, c->se);
        }
    } else {
        SoundMgr_PlaySE_WithChannel_ByValue__KartPair3ArmUpdate(0xCD, g_drawEffectCamera.eye, c->se);
    }

    for (i = 0; i < 3; i++) {
        if (c->gone[i]) {
            continue;
        }
        c->pos[i].x += 10.0f * (float)sin(c->yaw[i]);
        c->pos[i].y += 10.0f * (float)cos(c->yaw[i]);
        if (c->timer != 0) {
            int hit = 0;
            if (c->pos[i].x < 50.0f || 590.0f < c->pos[i].x) {
                if (c->pos[i].x < 50.0f) {
                    c->pos[i].x = 50.0f;
                } else {
                    c->pos[i].x = 590.0f;
                }
                c->yaw[i] = BuildOrientationFromYaw(c->yaw[i]);
                c->yaw[i] *= -1.0f;
                c->yaw[i] = BuildOrientationFromYaw(c->yaw[i]);
                hit = 1;
            }
            if (c->pos[i].y < 140.0f || 520.0f < c->pos[i].y) {
                if (c->pos[i].y < 140.0f) {
                    c->pos[i].y = 140.0f;
                } else {
                    c->pos[i].y = 520.0f;
                }
                c->yaw[i] = BuildOrientationFromYaw(1.570796f + c->yaw[i]);
                c->yaw[i] *= -1.0f;
                c->yaw[i] = BuildOrientationFromYaw(c->yaw[i] - 1.570796f);
                hit = 1;
            }
            if (hit) {
                float a = c->yaw[i];
                if (a < -1.570796f) {
                    if (a < -2.356194f) {
                        c->yaw[i] = BuildOrientationFromYaw(0.017453289f * Rand_RangeFloatMax(30.0f) + c->yaw[i]);
                    } else {
                        c->yaw[i] = BuildOrientationFromYaw(c->yaw[i] - 0.017453289f * Rand_RangeFloatMax(30.0f));
                    }
                } else if (a < 0.0f) {
                    if (a < -0.785398f) {
                        c->yaw[i] = BuildOrientationFromYaw(0.017453289f * Rand_RangeFloatMax(30.0f) + c->yaw[i]);
                    } else {
                        c->yaw[i] = BuildOrientationFromYaw(c->yaw[i] - 0.017453289f * Rand_RangeFloatMax(30.0f));
                    }
                } else if (a < 1.570796f) {
                    if (a < 0.785398f) {
                        c->yaw[i] = BuildOrientationFromYaw(0.017453289f * Rand_RangeFloatMax(30.0f) + c->yaw[i]);
                    } else {
                        c->yaw[i] = BuildOrientationFromYaw(c->yaw[i] - 0.017453289f * Rand_RangeFloatMax(30.0f));
                    }
                } else if (a < 2.356194f) {
                    c->yaw[i] = BuildOrientationFromYaw(0.017453289f * Rand_RangeFloatMax(30.0f) + c->yaw[i]);
                } else {
                    c->yaw[i] = BuildOrientationFromYaw(c->yaw[i] - 0.017453289f * Rand_RangeFloatMax(30.0f));
                }
            }
        } else {
            if (c->pos[i].x < -640.0f) {
                c->gone[i] = 1;
            }
            if (c->pos[i].y < -480.0f) {
                c->gone[i] = 1;
            }
            if (1280.0f < c->pos[i].x) {
                c->gone[i] = 1;
            }
            if (960.0f < c->pos[i].y) {
                c->gone[i] = 1;
            }
        }
    }

    if (c->skipDelay == 0 && (c->owner->itemBus->mask & 0x10000ULL)) {
        c->timer = 0;
    }
    if (c->holdDelay == 0 && !(c->owner->itemBus->mask & 0x0020000000000000ULL)) {
        c->timer = 0;
    }

    if (c->gone[0] && c->gone[1] && c->gone[2]) {
        if (c->se >= 0) {
            SoundMgr_StopSE_OrSpecial(0xCD, c->se);
            c->se = -1;
        }
        if (c->names[0] != -1) {
            ReleaseResource((void *)c->names[0]);
        }
        if (c->names[1] != -1) {
            ReleaseResource((void *)c->names[1]);
        }
        SpriteSlot_Container_Free(self);
        return;
    }

    if (c->timer != 0) {
        c->timer--;
    }
    if (c->skipDelay != 0) {
        c->skipDelay--;
    }
    if (c->holdDelay != 0) {
        c->holdDelay--;
    }
    if (c->counter != 0) {
        c->counter--;
    }
}
#pragma pop

/* ---- CarrotItemEffect_AddDraw.c ---- */
/* CarrotItemEffect_AddDraw: queue CarrotItemEffect_Render in the sorted draw
 * list at the camera-transformed anchor (same shape as
 * TwinSpriteOverlay_AddDraw). */
void CarrotItemEffect_AddDraw(char *self) {
    Vec3 p = {0.0f, 0.0f, 1.0f};
    Mtx44_TransformVec3_ByValue__CarrotItemEffect_AddDraw(p, &g_drawEffectCamera.world[0][0], p);
    clDrawMan_AddSorted_NoDepthBias(g_drawManager == 0 ? 0 : g_drawManager, (void (*)(void *))CarrotItemEffect_Render, self, p.x, p.y, p.z, 0.0f);
}


#pragma push
#pragma use_lmw_stmw on
/* CarrotItemEffect_Render (0x800B23CC): draws the carrot item effect. Three
 * carrot models are placed at spawn points projected through the course
 * camera and rendered, then the two trailing ribbons are drawn as quads
 * through each carrot's matrix. Its tables are initialized locals, whose
 * templates the compiler reads from the first static object of .rodata. */
void CarrotItemEffect_Render(ItemObject *self)
{
    int i;
    int k;
    int j;
    Carrots *sub = (Carrots *)self->work;
    Vec out[2][3][4];
    float m34[3][3][4];
    float m[3][4][4];

    for (i = 0; i < 3; i++) {
        float depth[3] = {0.0f, 0.01f, 0.02f};
        Vec pos;
        GetSpawnPosition(&pos, sub->pos[i].x, sub->pos[i].y, depth[i]);
        Carrot_ToCamera(&pos, pos);
        Carrot_Billboard(m[i]);
        Mtx44_Translate_ByValue__CarrotItemEffect_Render(m[i], m[i], pos);
        DbgScene_CopyMatrix3x4Transpose(m34[i], m[i]);
    }
    for (i = 0; i < 3; i++) {
        Object_BindMatrixSource(self->sprite.object, m34[i], 0);
        Object_DriveAnimMatrix(self->sprite.object);
        Object_RenderJObjTree(self->sprite.object, 7);
    }

    if (SpriteFx_SetupGX()) {
        Vec pts[8] = {
        {-1.61452f, 1.54501f, 0.18735999f},
        {1.58029f, 1.54501f, 0.18735999f},
        {1.58029f, 5.03625f, 0.18735999f},
        {-1.61452f, 5.03625f, 0.18735999f},
        {-1.61452f, 1.54501f, 0.087359995f},
        {1.58029f, 1.54501f, 0.087359995f},
        {1.58029f, 5.03625f, 0.087359995f},
        {-1.61452f, 5.03625f, 0.087359995f}
        };
        int uvIdx[4][2] = {{0, 1}, {1, 1}, {1, 0}, {0, 0}};
        float uv[2][2];
        if (sub->names[1] != -1) {
            if (!FaceEffect_IsEmblemId__Fi(sub->names[0])) {
                pts[0].y += 0.47f;
                pts[1].y += 0.47f;
                pts[2].y += 0.47f;
                pts[3].y += 0.47f;
            } else {
                float s = 1.4f;
                for (k = 0; k < 4; k++) {
                    Vec *p = &pts[k];
                    p->x *= s;
                    p->y *= s;
                    p->y -= 1.32f;
                }
            }
        }
        for (j = 0; j < 3; j++) {
            for (k = 0; k < 4; k++) {
                Mtx44_TransformVec3_ByValue__CarrotItemEffect_Render(&out[0][j][k], m[j], pts[k]);
                Mtx44_TransformVec3_ByValue__CarrotItemEffect_Render(&out[1][j][k], m[j], pts[k + 4]);
            }
        }
        for (i = 1; i >= 0; i--) {
            if (sub->names[i] != -1) {
                if (!Resource_LoadTexUV(sub->names[i], uv, 0)) {
                    return;
                }
                for (j = 0; j < 3; j++) {
                    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
                    for (k = 0; k < 4; k++) {
                        GXWGFifo.f = out[i][j][k].x;
                        GXWGFifo.f = out[i][j][k].y;
                        GXWGFifo.f = out[i][j][k].z;
                        GXWGFifo.u = -1;
                        GXWGFifo.f = uv[uvIdx[k][0]][0];
                        GXWGFifo.f = uv[uvIdx[k][1]][1];
                    }
                }
            }
        }
        HSD_StateInvalidate(-1);
    }
}
#pragma pop

/* ---- CarrotItemEffect_Update.c ---- */
/* CarrotItemEffect_Update (0x800B2164): the carrot worn on the driver's head.
 * The first tick sets up the sprite and the 600-frame life; the effect ends
 * early once its bus bit is gone (or, after 3 frames, when bit 16 is set it
 * clears bit 49).  While visible the sprite follows joint 15 of the kart,
 * scaled by 2 and offset per character. */
void CarrotItemEffect_Update(ItemObject *self)
{
    ItemEffectBus *bus;
    float joint[4][4];
    float m[4][4];

    switch (self->state) {
    case 0:
        SpriteSlot_InitNonLoop(&self->sprite, 0x8E);
        SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 1, 0.0f);
        SpriteSlot_SetJointVisibilityByName(&self->sprite, "item_carrot_1_joint", JOBJ_HIDDEN, 1);
        SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 1);
        self->common.timers[0] = 600;
        self->common.timers[1] = 3;
        self->common.timers[2] = 60;
        self->state++;
    case 1:
        break;
    }

    if (self->common.timers[1] == 0) {
        bus = self->common.target->itemBus;
        if ((bus->mask & 0x10000ULL) != 0) {
            self->common.timers[0] = 0;
            ItemEffectBus_ClearMask(bus, 0x2000000000000ULL);
        }
    }
    if (self->common.timers[2] == 0 && (self->common.target->itemBus->mask & 0x2000000000000ULL) == 0) {
        self->common.timers[0] = 0;
    }

    if (FinalLapCoinJump_CheckActiveForObject(self->common.target)) {
        self->sprite.animated = 0;
    } else {
        self->sprite.animated = 1;
    }

    if (self->common.timers[0] == 0) {
        SpriteSlot_Container_Free((ItemObject *)self);
        return;
    }

    if (self->sprite.animated) {
        Mtx_TransposeToMtx44(joint, KartDriver_GetJointByIdx(self->common.target, 15));
        Matrix4_Identity(m);
        Mtx44_Scale_Uniform(2.0f, m, m);
        Mtx44_Translate_ByValue__CarrotItemEffect_Update(m, m, g_carrotEffectOffsets[KartCharacterParam_GetIdentityIndex(self->common.target)]);
        Matrix4_Multiply(m, m, joint);
        DbgScene_CopyMatrix3x4Transpose(self->sprite.matrix, m);
        Mtx44_GetTranslation_RowMajor(&self->position, self->sprite.matrix);
    }

    if (self->common.timers[0] != 0) {
        self->common.timers[0]--;
    }
    if (self->common.timers[1] != 0) {
        self->common.timers[1]--;
    }
    if (self->common.timers[2] != 0) {
        self->common.timers[2]--;
    }
    if (self->common.timers[3] != 0) {
        self->common.timers[3]--;
    }
}

const ShardAngles g_burstShardAngles = {
    { -90.0f, -54.0f, -18.0f, 18.0f, 54.0f, 90.0f }
};

#pragma push
#pragma use_lmw_stmw on
/* KartBurstShard_SpawnSet (0x800B1FBC): one-shot DrawEffect callback that
 * spawns a KartFadeInEffect at the parent's translation plus 6 burst shards
 * fanned around Z by the angle table, then frees itself. */
void KartBurstShard_SpawnSet(DrawEffect *self)
{
    float m[4][4];
    ShardAngles angles;
    Vec pos;
    Vec dir;
    DrawEffect *child;
    float *angle;
    int i;

    angles = g_burstShardAngles;
    Mtx_TransposeToMtx44(m, self->slot.mtx);
    Mtx44_GetTranslation_ColMajor(&pos, m);
    Matrix4_PreMultiplyTranslation(-pos.x, -pos.y, -pos.z, m, m);

    child = (DrawEffect *)DrawEffect_SpawnDirect((void *)KartFadeInEffect_Update);
    Vec3_Copy(&child->pos, &pos);
    child->driver = self->driver;

    angle = angles.a;
    for (i = 0; i < 6; i++) {
        child = (DrawEffect *)DrawEffect_SpawnDirect((void *)KartBurstShard_Update);
        Vec3_Copy(&child->pos, &pos);
        GetSpawnPosition(&child->vel, 0.0f, Rand_RangeFloat(0.4f, 0.6f), 0.0f);
        Vec2_RotateX(&child->vel, &child->vel, 0.785398f);
        Vec2_RotateZ(&child->vel, &child->vel,
                     0.017453289f * (*angle + Rand_RangeFloat(-18.0f, 18.0f)));
        Vec2_RotateY(&child->vel, &child->vel, -1.570796f);
        dir = child->vel;
        Mtx44_TransformVec3_ByValue__KartBurstShard_SpawnSet(&child->vel, m, dir);
        child->driver = self->driver;
        angle++;
    }
    DrawEffect_Free(self);
}
#pragma pop

/* ---- KartBurstShard_Update.c ---- */
/* KartBurstShard_Update (0x800B1DB0): one shard of the kart burst (resource
 * 0x81). It spins, drifts by its velocity, starts falling after a random
 * delay and follows the kart's movement for 20 frames. */
void KartBurstShard_Update(DrawEffect *self)
{
    switch (self->state) {
    case 0:
        VfxSlot_BindResourceEx(&self->slot, 0x81, 0);
        self->scale = 0.5f * Rand_RangeFloat(0.7f, 1.3f);
        self->rot.z = 0.017453289f * Rand_RangeFloat((-180.0f), 180.0f);
        self->param[0] = 0.017453289f * Rand_RangeFloat((-10.0f), 10.0f);
        self->timers[0] = 0x14;
        self->timers[1] = Rand_RangeInt(5, 0xF);
        if (self->driver != 0) {
            Mtx44_GetTranslation_RowMajor(&self->offset, KartDriver_GetKartRootMtx(self->driver));
        }
        self->state++;
    case 1:
        break;
    }

    if (self->timers[0] == 0) {
        DrawEffect_Free(self);
        return;
    }
    if (self->timers[1] == 0) {
        self->vel.y += (-0.1f);
    }
    self->rot.z = BuildOrientationFromYaw(self->rot.z + self->param[0]);
    Vec3_Add_DestFirst(&self->pos, &self->pos, &self->vel);
    if (self->driver != 0) {
        Vec now;
        Vec delta;
        Mtx44_GetTranslation_RowMajor(&now, KartDriver_GetKartRootMtx(self->driver));
        Vec3_Subtract_DestFirst(&delta, &now, &self->offset);
        Vec3_Add_DestFirst(&self->pos, &self->pos, &delta);
        Vec3_Copy(&self->offset, &now);
    }
    {
        Vec pos = self->pos;
        VfxSlot_SetPositionFromVec(&self->slot, &pos);
    }
    VfxSlot_SetRotationZ(self->rot.z, &self->slot);
    VfxSlot_SetScaleUniform(self->scale, &self->slot);
    DrawEffect_TickTimer(&self->timers[0]);
    DrawEffect_TickTimer(&self->timers[1]);
    DrawEffect_TickTimer(&self->timers[2]);
    DrawEffect_TickTimer(&self->timers[3]);
}

/* ---- KartFadeInEffect_Update.c ---- */
void KartFadeInEffect_Update(DrawEffect *self)
{
    Vec root;
    Vec pos;

    switch (self->state) {
    case 0:
        VfxSlot_BindResourceEx(&self->slot, 0x92, 0);
        self->param[0] = 0.0f;
        Mtx44_GetTranslation_RowMajor(&self->offset, KartDriver_GetKartRootMtx(self->driver));
        Vec3_Subtract_DestFirst(&self->offset, &self->pos, &self->offset);
        self->state++;
        break;
    case 1:
        break;
    }
    self->param[0] += 0.14285715f;
    if (1.0f < self->param[0]) {
        DrawEffect_Free(self);
        return;
    }
    self->scale = 3.0f * self->param[0];
    self->slot.alpha = 1.0f - self->param[0];
    Mtx44_GetTranslation_RowMajor(&root, KartDriver_GetKartRootMtx(self->driver));
    Vec3_Add_DestFirst(&self->pos, &root, &self->offset);
    pos = self->pos;
    VfxSlot_SetPositionFromVec(&self->slot, &pos);
    VfxSlot_SetScaleUniform(self->scale, &self->slot);
}

void TwinSpriteOverlay_Update(DrawEffect *self) {
    AnimState *anim;
    int doneA;
    int doneB;

    switch (self->state) {
    case 0:
        self->slot.active = 1;
        self->children[0] = DrawEffect_SpawnDirect((void *)DrawEffect_NoopUpdate);
        self->children[1] = DrawEffect_SpawnDirect((void *)DrawEffect_NoopUpdate);
        VfxSlot_BindResource(&self->children[1]->slot, 0x94);
        self->children[0]->slot.visible = 0;
        self->children[1]->slot.visible = 0;
        self->animations[0] = (struct AnimState *)AnimStatePool_Alloc(g_twinOverlayAnimA);
        self->animations[1] = (struct AnimState *)AnimStatePool_Alloc(g_twinOverlayAnimB);
        self->slot.draw = TwinSpriteOverlay_AddDraw;
        self->slot.drawArg = self;
        self->flags[0] = 0;
        self->param[0] = 1.0f;
        self->timers[0] = 3;
        self->timers[1] = 60;
        self->state++;
    case 1:
        break;
    }

    if (self->timers[0] == 0 && (self->driver->itemBus->mask & 0x10000ULL) != 0) {
        self->flags[0] = 1;
    }
    if (self->timers[1] == 0 && (self->driver->itemBus->mask & 0x80000000000ULL) == 0) {
        self->flags[0] = 1;
    }
    if (self->flags[0]) {
        self->param[0] -= 0.1f;
    }

    anim = self->animations[0];
    if (anim != 0 && self->animations[1] != 0) {
        doneA = AnimState_Step(anim);
        doneB = AnimState_Step(self->animations[1]);
        if ((unsigned char)doneA || (unsigned char)doneB) {
            self->finished = 1;
        }
    } else {
        self->finished = 1;
    }

    if (self->finished || self->param[0] < 0.0f) {
        if (self->animations[0] != 0) {
            AnimStatePool_Free(self->animations[0]);
        }
        if (self->animations[1] != 0) {
            AnimStatePool_Free(self->animations[1]);
        }
        DrawEffect_Free(self->children[0]);
        DrawEffect_Free(self->children[1]);
        DrawEffect_Free(self);
    } else {
        if (self->timers[0] != 0) {
            self->timers[0]--;
        }
        if (self->timers[1] != 0) {
            self->timers[1]--;
        }
        if (self->timers[2] != 0) {
            self->timers[2]--;
        }
        if (self->timers[3] != 0) {
            self->timers[3]--;
        }
    }
}

void TwinSpriteOverlay_AddDraw(VfxSlot *self) {
    Vec3 p = {0.0f, 0.0f, 1.0f};
    Mtx44_TransformVec3_ByValue__TwinSpriteOverlay(p, &g_drawEffectCamera.world[0][0], p);
    clDrawMan_AddSorted_NoDepthBias(g_drawManager == 0 ? 0 : g_drawManager,
                                    TwinSpriteOverlay_Render, self, p.x, p.y, p.z,
                                    0.0f);
}

/* Screen offsets of the twin overlay sprites; Render copies the first three. */
const Vec3 g_twinSpriteOffsets[7] = {
    {300.0f, -40.0f, 0.0f},
    {340.0f, -100.0f, 0.0f},
    {0.0f, 0.0f, 0.0f},
    {90.0f, -22.0f, 0.0f},
    {300.0f, -80.0f, 0.0f},
    {642.0f, -40.0f, 0.0f},
    {1.7453289f, 0.0f, 3.4906578f},
};

static const TwinYaws twinYaws = {{0.0f, 3.141592f}};
void TwinSpriteOverlay_Render(void *arg) {
    DrawEffect *self = (DrawEffect *)arg;
    TwinYaws yaws;
    TwinOffsets offsets;
    Mtx44 m;
    Mtx34 m34;
    Vec3 pos;
    Vec3 o;
    Vec3 t;
    Vec3 p;
    Vec3 at;
    Vec3 eye;
    void *wrap;
    float scaleX;
    float scaleY;
    float sx;
    float sy;
    float w;
    float pitch;
    float yaw;
    int i;

    if (self->children[1] != 0 && self->animations[1] != 0) {
        offsets = (*(TwinOffsets *)g_twinSpriteOffsets);
        yaws = twinYaws;
        wrap = self->children[1]->slot.slot;
        sx = AnimState_GetTotalScaleX(self->animations[1]);
        sy = AnimState_GetTotalScaleY(self->animations[1]);
        w = AnimState_GetTotalWeight(self->animations[1]);
        {
            float k = 0.04f;
            scaleX = sx * k;
            scaleY = sy * k;
        }
        w *= self->param[0];
        cLNormal3DWrap_Slot_SetRotationQuat(wrap, 1.0f, 1.0f, 1.0f, w);
        for (i = 0; i < 2; i++) {
            o = offsets.v[i];
            p.x = 0.0021f * (o.x - 320.0f);
            p.y = (-0.0021f) * (o.y - 240.0f);
            p.z = o.z - 1.0f;
            PSMTXMultVec(CObj_GetProjMatrix_Cached(g_courseScene3D), &p, &p);
            Vec3_Copy((Vec *)&pos, (const Vec *)&p);
            CObj_GetEyePosition(g_courseScene3D, &eye);
            CObj_GetInterest(g_courseScene3D, &at);
            pitch = Vec3_PitchTo(&at, &eye);
            yaw = Vec3_HorizontalYawTo(&at, &eye);
            Matrix4_Identity((float (*)[4])&m);
            Matrix4_PreMultiplyRotY(yaws.y[i], (float (*)[4])&m, (float (*)[4])&m);
            Mtx44_Scale_PerAxis(&m, &m, scaleX, scaleY, 1.0f);
            Matrix4_PreMultiplyRotX(pitch, (float (*)[4])&m, (float (*)[4])&m);
            Matrix4_PreMultiplyRotY(yaw, (float (*)[4])&m, (float (*)[4])&m);
            t = pos;
            Mtx44_Translate((float (*)[4])&m, (float (*)[4])&m, (Vec *)&t);
            DbgScene_CopyMatrix3x4Transpose(&m34, (float (*)[4])&m);
            cLNormal3DWrap_Slot_SetMatrixSource(wrap, &m34);
            cLNormal3DWrap_Slot_Render(wrap);
        }
    }
}

/* ---- KartAttachedSpin_Update.c ---- */
/* KartAttachedSpin_Update (0x800B1444): spinning sprite (id 0x96) launched
 * in a random direction from the kart. It follows the kart's movement,
 * spins, sinks slowly and fades out after 10 frames. */
void KartAttachedSpin_Update(ItemObject *self)
{
    ItemWorkCommon *w = (ItemWorkCommon *)self->work;
    switch (self->state) {
    case 0:
        SpriteSlot_InitNonLoop(&self->sprite, 0x96);
        GetSpawnPosition(&self->velocity, 0.0f, 0.0f, Rand_RangeFloat(1.5f, 2.0f));
        Vec2_RotateX(&self->velocity, &self->velocity, 0.017453289f * Rand_RangeFloat((-90.0f), (-45.0f)));
        Vec2_RotateY(&self->velocity, &self->velocity, 0.017453289f * Rand_RangeFloat((-180.0f), 180.0f));
        if ((*(unsigned char * *)(&w->target)) != 0) {
            Mtx44_GetTranslation_RowMajor((&w->anchor), KartDriver_GetKartRootMtx((*(unsigned char * *)(&w->target))));
        }
        (w->timers[0]) = 10;
        self->state++;
    case 1:
        break;
    }

    if ((w->timers[0]) == 0) {
        self->sprite.alpha -= 0.1f;
        if (self->sprite.alpha < 0.0f) {
            SpriteSlot_Container_Free(self);
            return;
        }
    }
    self->rotation.x = BuildOrientationFromYaw((-0.17453289f) + self->rotation.x);
    self->velocity.y += (-0.1f);
    if ((*(unsigned char * *)(&w->target)) != 0) {
        Vec kartPos;
        Vec delta;
        Mtx44_GetTranslation_RowMajor(&kartPos, KartDriver_GetKartRootMtx((*(unsigned char * *)(&w->target))));
        Vec3_Subtract_DestFirst(&delta, &kartPos, (&w->anchor));
        Vec3_Add_DestFirst(&self->position, &self->position, &delta);
        Vec3_Copy((&w->anchor), &kartPos);
    }
    Vec3_Add_DestFirst(&self->position, &self->position, &self->velocity);
    SpriteSlot_SetTransform_ByValue__KartAttachedSpin_Update(&self->sprite, self->position, self->rotation, self->scale);
    if ((w->timers[0]) != 0) (w->timers[0])--;
    if ((w->timers[1]) != 0) (w->timers[1])--;
    if ((w->timers[2]) != 0) (w->timers[2])--;
    if ((w->timers[3]) != 0) (w->timers[3])--;
}

/* ---- CourseInteractMover_Update.c ---- */
void CourseInteractMover_Update(ItemObject *self)
{
    ItemWorkCommon *w = (ItemWorkCommon *)self->work;
    Vec pos;
    Vec rot;

    switch (self->state) {
    case 0:
        SpriteSlot_InitNonLoop(&self->sprite, 0x96);
        Vec3_Subtract_DestFirst((Vec *)&w->anchor.x, (const Vec *)&self->position.x, (const Vec *)(float *)(&self->hitBy->position));
        self->state++;
        break;
    case 1:
        break;
    }
    if (Item_OrbitAnchorKart(self, &w->anchor, w->timers[0], 0.26179934f, 0.26179934f)) {
        SpriteSlot_Container_Free(self);
        return;
    }
    Vec3_Add_DestFirst((Vec *)&self->position.x, (const Vec *)&self->position.x, (const Vec *)&self->velocity.x);
    rot = self->rotation;
    pos = self->position;
    SpriteSlot_SetTransform(&self->sprite, &pos, &rot, self->scale);
    ItemObject_TickTimer((unsigned int *)(&w->timers[0]));
    ItemObject_TickTimer((unsigned int *)(&w->timers[1]));
    ItemObject_TickTimer((unsigned int *)(&w->timers[2]));
    ItemObject_TickTimer((unsigned int *)(&w->timers[3]));
}

const char *g_charaPopJointNames[15] = {
    "chara_pop_01_joint",
    "chara_pop_02_joint",
    "chara_pop_03_joint",
    "chara_pop_04_joint",
    "chara_pop_05_joint",
    "chara_pop_06_joint",
    "chara_pop_07_joint",
    "chara_pop_08_joint",
    "chara_pop_09_joint",
    "chara_pop_10_joint",
    "chara_pop_11_joint",
    "chara_pop_12_joint",
    "chara_null1_joint",
    "chara_pop_00_joint",
    0
};

/* ---- CharaPop12_Update.c ---- */
/* CharaPop12_Update (0x800B1014): one part (joint +0x10 of 14) of the
 * character "pop" model (sprite 0x9A) flying off: the other joints are
 * hidden, the part keeps its offset from the model origin and is flung
 * outward with a spin for 55 frames. */
void CharaPop12_Update(ItemObject *self)
{
    ItemWorkCommon *w = (ItemWorkCommon *)self->work;
    switch (self->state) {
    case 0: {
        int i;

        SpriteSlot_InitNonLoop(&self->sprite, 0x9A);
        self->scale = 1.0f;
        SpriteSlot_SetTransform_ByValue__CharaPop12_Update(&self->sprite, self->position, self->rotation, self->scale);
        SpriteSlot_TickAnim(&self->sprite);
        SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 1);
        for (i = 0; i < 14; i++) {
            if (self->variant != i) {
                SpriteSlot_SetJointVisibilityByName(&self->sprite, g_charaPopJointNames[i], JOBJ_HIDDEN, 1);
            }
        }
        JointByName_GetWorldPosition(&self->position, &self->sprite, g_charaPopJointNames[self->variant]);
        self->velocity.x = 0.1f * self->position.x;
        self->velocity.y = 0.05f * self->position.y;
        self->velocity.z = 0.1f;
        if (self->velocity.y < 0.0f) {
            self->velocity.y = 0.0f;
        }
        (w->vel.x) = (-0.01f) * self->position.y;
        (w->vel.y) = 0.02f * self->position.x;
        (w->vel.z) = 0.0f;
        Vec3_Scale((-1.0f), (&w->anchor), &self->position);
        (w->timers[0]) = 55;
        self->state++;
    }
    case 1:
        break;
    }

    if ((w->timers[0]) == 0) {
        SpriteSlot_Container_Free(self);
        return;
    }
    self->velocity.y += (-0.1f);
    Vec3_Add_DestFirst(&self->position, &self->position, &self->velocity);
    self->rotation.x = BuildOrientationFromYaw(self->rotation.x + (w->vel.x));
    self->rotation.y = BuildOrientationFromYaw(self->rotation.y + (w->vel.y));
    self->rotation.z = BuildOrientationFromYaw(self->rotation.z + (w->vel.z));
    {
        float m[4][4];
        Matrix4_Identity(m);
        Mtx44_Translate_ByValue__CharaPop12_Update(m, m, *(&w->anchor));
        Matrix4_PreMultiplyRotX(self->rotation.x, m, m);
        Matrix4_PreMultiplyRotY(self->rotation.y, m, m);
        Mtx44_Translate_ByValue__CharaPop12_Update(m, m, self->position);
        DbgScene_CopyMatrix3x4Transpose(self->sprite.matrix, m);
    }
    if ((w->timers[0]) != 0) (w->timers[0])--;
    if ((w->timers[1]) != 0) (w->timers[1])--;
    if ((w->timers[2]) != 0) (w->timers[2])--;
    if ((w->timers[3]) != 0) (w->timers[3])--;
}

void CharaPop12_SpawnAll(void *effect)
{
    int i;

    for (i = 0; i < 12; i++) {
        ItemObject *obj = ItemObject_AllocFromPool((void (*)(ItemObject *))CharaPop12_Update);
        if (obj != 0) {
            obj->variant = i;
            CharaPop12_Update((ItemObject *)obj);
        }
    }
    DrawEffect_Free(effect);
}

static const int celebDelay[17] = {1, 2, 3, 5, 7, 9, 13, 16, 18, 10, 10, 10, 10, 18, 27, 36, 47};
static const int celebAnim[17] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1};
static const int celebDuration[17] = {15, 15, 15, 15, 15, 15, 22, 24, 24, 15, 30, 30, 30, 30, 30, 30, 30};
static const int celebX0[17] = {160, 187, 116, 134, 188, 169, 215, 102, 157, 147, 160, 171, 160, 189, 197, 148, 160};
static const int celebX1[17] = {160, 187, 116, 134, 188, 169, 241, 91, 157, 147, 352, -50, 19, -4, 338, 380, 19};
static const int celebY0[17] = {120, 150, 123, 149, 114, 154, 129, 142, 103, 128, 120, 150, 120, 129, 149, 158, 120};
static const int celebY1[17] = {120, 150, 123, 149, 114, 154, 116, 150, 103, 128, -2, 243, 206, 38, 33, 168, 206};

void CelebPop17_Update(CelebPopFx *e) {
    switch(e->state) {
    case 0:
        if(celebAnim[e->index]==0) VfxSlot_BindResourceEx(e->slot,0x95,0);
        else VfxSlot_BindResourceEx(e->slot,0x96,0);
        e->timer=celebDelay[e->index]-1;
        e->alpha=1.0f;
        e->scale=0.2f;
        e->visible=0;
        e->pos.x+=0.1f*((float)celebX0[e->index]-160.0f);
        e->pos.y+=0.1f*((float)celebY0[e->index]-120.0f);
        e->pos.y+=10.0f;
        e->velocity.x=0.1f*((float)(celebX1[e->index]-celebX0[e->index])/(float)celebDuration[e->index]);
        e->velocity.y=0.1f*((float)(celebY1[e->index]-celebY0[e->index])/(float)celebDuration[e->index]);
        e->velocity.z=0.0f;
        ++e->state;
    case 1:
        if(e->timer) --e->timer;
        if(!e->timer) { e->timer=celebDuration[e->index]; ++e->state; }
        break;
    case 2:
        e->visible=1;
        if((int)(celebDuration[e->index]-e->timer)<5) {
            e->scale+=0.2f;
            if(1.0f<e->scale) e->scale=1.0f;
        } else {
            e->scale+=0.20000005f/(float)(celebDuration[e->index]-5);
            e->alpha-=1.0f/(float)(celebDuration[e->index]-5);
            if(e->alpha<0.0f) e->alpha=0.0f;
        }
        Vec3_Add_DestFirst(&e->pos,&e->pos,&e->velocity);
        VfxSlot_SetPositionFromVec_ByValue__CelebPop17Update(e->slot,e->pos);
        VfxSlot_SetScaleUniform(0.3f*e->scale, e->slot);
        if(e->timer) --e->timer;
        if(!e->timer) DrawEffect_Free(e);
        break;
    }
}

void CelebPop17_SpawnAll(DrawEffect *parent) {
    int i;
    for (i = 0; i < 17; ++i) {
        DrawEffect *child = (DrawEffect *)DrawEffect_SpawnDirect((void *)CelebPop17_Update);
        if (child) { child->variant = i; Vec3_Copy((Vec *)&child->pos, (const Vec *)&parent->pos); }
    }
    DrawEffect_Free(parent);
}

/* Sprite resource ids of the banner flipbook, one per frame. */
const int g_vfxBannerFrames[68] = {
    2774, 2775, 2776, 2777, 2778, 2779, 2780, 2781,
    2782, 2783, 2784, 2785, 2786, 2787, 2788, 2789,
    2790, 2791, 2792, 2793, 2794, 2795, 2796, 2797,
    2798, 2799, 2800, 2801, 2802, 2803, 2804, 2805,
    2806, 2807, 2808, 2809, 2810, 2811, 2812, 2813,
    2814, 2815, 2816, 2817, 2818, 2819, 2820, 2821,
    2822, 2823, 2824, 2825, 2826, 2827, 2828, 2829,
    2830, 2831, 2832, 2833, 2834, 2835, 2836, 2837,
    2838, 2839, 2840, 2841,
};

C_REGION_END
#pragma cplusplus on
/* VfxBannerSequence_Tick (0x800B08FC): plays the 68-frame banner flipbook
 * (g_vfxBannerFrames) from frame 82 on, preloading two frames ahead and
 * releasing the previous one, then fades in a full-screen overlay after
 * frame 110 and tears both sprites down after frame 190. */
extern "C" void VfxBannerSequence_Tick(DrawEffect *self)
{
    switch (self->state) {
    case 0: {
        {
        ResCtrl banner;

        ResCtrl_Clear(&banner);
        banner.resId = g_vfxBannerFrames[0];
        banner.flag = 1;
        banner.x = 320.0f;
        banner.y = 240.0f;
        banner.z = 1.0f;
        banner.scaleX = 2.0f;
        banner.scaleY = 2.0f;
        banner.blendMode = 1;
        banner.blendSrc = 4;
        banner.blendDst = 1;
        self->handle[0].ptr = SpriteHandle_CreateDefault(&banner, 6);
        SpriteHandle_SetActiveFlag(self->handle[0].ptr, 0);
        }
        {
        ResCtrl overlay;
        ResCtrl_Clear(&overlay);
        overlay.mode = 2;
        overlay.flag = 1;
        overlay.x = 320.0f;
        overlay.y = 240.0f;
        overlay.z = 1.0f;
        overlay.width = 640.0f;
        overlay.height = 480.0f;
        overlay.SetColor(0);
        self->handle[1].ptr = SpriteHandle_CreateDefault(&overlay, 0);
        SpriteHandle_SetActiveFlag(self->handle[1].ptr, 0);
        }

        self->param[0] = 0.0f;
        self->timers[0] = 0;
        self->state++;
    }
    case 1: {
        int frame;
        int ahead;
        int behind;

        self->timers[0]++;
        frame = self->timers[0] - 82;
        ahead = frame + 2;
        behind = frame - 1;
        if (frame >= 0 && frame < 68) {
            SpriteLayer_SetResource(self->handle[0].ptr, (void *)g_vfxBannerFrames[frame]);
            SpriteHandle_SetActiveFlag(self->handle[0].ptr, 1);
            SpriteHandle_RecomputeCull(self->handle[0].ptr);
        } else {
            SpriteHandle_SetActiveFlag(self->handle[0].ptr, 0);
        }
        if (ahead >= 0 && ahead < 68) {
            PreloadResource((void *)g_vfxBannerFrames[ahead]);
        }
        if (behind >= 0 && behind < 68) {
            ReleaseResource((void *)g_vfxBannerFrames[behind]);
        }
        if (self->timers[0] > 110) {
            self->param[0] += 0.1f;
            if (1.0f < self->param[0]) {
                self->param[0] = 1.0f;
            }
            SpriteHandle_SetCornerAlpha(self->handle[1].ptr, (unsigned char)(int)(255.0f * self->param[0]));
            SpriteHandle_SetActiveFlag(self->handle[1].ptr, 1);
            SpriteHandle_RecomputeCull(self->handle[1].ptr);
        }
        if (self->timers[0] > 190) {
            SpriteHandle_Destroy(self->handle[0].ptr);
            SpriteHandle_Destroy(self->handle[1].ptr);
            DrawEffect_Free(self);
        }
        break;
    }
    }
}

extern "C" void VfxSpritePopup_TickType1(DrawEffect *p) {
 switch(p->state) {
 case 0: {
    ResCtrl r;
    ResCtrl_Clear(&r);
    r.mode=2; r.flag=1;
    r.x=320.0f; r.y=240.0f; r.z=1.0f;
    r.width=640.0f; r.height=480.0f;
    r.colors[0]=0; r.colors[1]=0; r.colors[2]=0; r.colors[3]=0;
    p->handle[0].ptr=SpriteHandle_CreateDefault(&r,0);
    p->param[0]=0.0f; p->timers[0]=22; ++p->state;
    break;
 }
 case 1: break;
 }
 if(p->timers[0]) --p->timers[0];
 if(p->timers[0]==0) { SpriteHandle_Destroy(p->handle[0].ptr); DrawEffect_Free(p); }
 else {
    float step, limit, alpha;
    alpha=p->param[0]; step=0.05f; limit=1.0f;
    p->param[0]=alpha+step;
    if(limit<p->param[0]) p->param[0]=limit;
    SpriteHandle_SetCornerAlpha(p->handle[0].ptr,(unsigned char)(int)(255.0f*p->param[0]));
    SpriteHandle_RecomputeCull(p->handle[0].ptr);
 }
}

extern "C" void VfxSpritePopup_TickType0(DrawEffect *p) {
 switch(p->state) {
 case 0: {
    ResCtrl r;
    ResCtrl_Clear(&r);
    r.mode=2; r.flag=1;
    r.x=320.0f; r.y=240.0f; r.z=1.0f;
    r.width=640.0f; r.height=480.0f;
    r.colors[0]=0; r.colors[1]=0; r.colors[2]=0; r.colors[3]=0;
    p->handle[0].ptr=SpriteHandle_CreateDefault(&r,0);
    p->param[0]=0.0f; p->timers[0]=22; ++p->state;
    break;
 }
 case 1: break;
 }
 if(p->timers[0]) --p->timers[0];
 if(p->timers[0]==0) { SpriteHandle_Destroy(p->handle[0].ptr); DrawEffect_Free(p); }
 else {
    float step, limit, alpha;
    alpha=p->param[0]; step=0.05f; limit=1.0f;
    p->param[0]=alpha+step;
    if(limit<p->param[0]) p->param[0]=limit;
    SpriteHandle_SetCornerAlpha(p->handle[0].ptr,(unsigned char)(int)(255.0f*p->param[0]));
    SpriteHandle_RecomputeCull(p->handle[0].ptr);
 }
}
