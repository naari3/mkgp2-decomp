/* Classes with constructors: declared as C++. */

#pragma cplusplus on
#include "game/types/ResCtrl.h"
#include "game/types/size_t.h"
#include "game/types/DebrisVec.h"
#include "game/types/DebrisResponder.h"
#include "game/types/DebrisArray.h"
#pragma cplusplus reset
/* String literals belong to .rodata in this TU. */
#pragma readonly_strings on

#include "game/DrawEffectAccess.h"
#include "game/types/DrawEffect.h"
#include "game/types/text_word.h"
#include "game/types/Vec.h"
#include "game/types/ItemObject.h"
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
/* .rodata 0x80328EB8..0x80329908: shared effect tables (section anchor of the original effects TU) */
const unsigned int CelebPop17Update_rodata_80328EB8[255] = {
    0x3F800000, 0x3F333333, 0x3F666666, 0x00000000, 0x00000000, 0x43FA0000, 0x42855556, 0x447A0000,
    0x42855556, 0x44FA0000, 0x42855556, 0x453B8000, 0x42855556, 0x457A0000, 0x42855556, 0x459C4000,
    0x42855556, 0x00000000, 0x00000000, 0x43FA0000, 0x42855556, 0x447A0000, 0x42855556, 0x44FA0000,
    0x42855556, 0x453B8000, 0x42855556, 0x457A0000, 0x42855556, 0x459C4000, 0x42855556, 0x00000000,
    0x00000000, 0x43FA0000, 0x42855556, 0x447A0000, 0x42855556, 0x44FA0000, 0x42855556, 0x453B8000,
    0x42855556, 0x457A0000, 0x42855556, 0x459C4000, 0x42855556, 0x00000000, 0x00000000, 0x43FA0000,
    0x42855556, 0x447A0000, 0x42855556, 0x44FA0000, 0x42855556, 0x453B8000, 0x42855556, 0x457A0000,
    0x42855556, 0x459C4000, 0x42855556, 0x00000000, 0x00000000, 0x43FA0000, 0x42855556, 0x447A0000,
    0x42855556, 0x44FA0000, 0x42855556, 0x453B8000, 0x42855556, 0x457A0000, 0x42855556, 0x459C4000,
    0x42855556, 0x00000000, 0x00000000, 0x43FA0000, 0x42855556, 0x447A0000, 0x42855556, 0x44FA0000,
    0x42855556, 0x453B8000, 0x42855556, 0x457A0000, 0x42855556, 0x459C4000, 0x42855556, 0x00000000,
    0x00000000, 0x43FA0000, 0x42855556, 0x447A0000, 0x42855556, 0x44FA0000, 0x42855556, 0x453B8000,
    0x42855556, 0x457A0000, 0x42855556, 0x459C4000, 0x42855556, 0x00000000, 0x00000000, 0x43FA0000,
    0x42855556, 0x447A0000, 0x42855556, 0x44FA0000, 0x42855556, 0x453B8000, 0x42855556, 0x457A0000,
    0x42855556, 0x459C4000, 0x42855556, 0x00000000, 0x00000000, 0x43FA0000, 0x42855556, 0x447A0000,
    0x42855556, 0x44FA0000, 0x42855556, 0x453B8000, 0x42855556, 0x457A0000, 0x42855556, 0x459C4000,
    0x42855556, 0x00000000, 0x00000000, 0x43FA0000, 0x42855556, 0x447A0000, 0x42855556, 0x44FA0000,
    0x42855556, 0x453B8000, 0x42855556, 0x457A0000, 0x42855556, 0x459C4000, 0x42855556, 0x00000000,
    0x00000000, 0x43FA0000, 0x42855556, 0x447A0000, 0x42855556, 0x44FA0000, 0x42855556, 0x453B8000,
    0x42855556, 0x457A0000, 0x42855556, 0x459C4000, 0x42855556, 0x00000000, 0x00000000, 0x43FA0000,
    0x42855556, 0x447A0000, 0x42855556, 0x44FA0000, 0x42855556, 0x453B8000, 0x42855556, 0x457A0000,
    0x42855556, 0x459C4000, 0x42855556, 0x00000000, 0x00000000, 0x43FA0000, 0x42A6AAAB, 0x447A0000,
    0x42A6AAAB, 0x44FA0000, 0x42A6AAAB, 0x453B8000, 0x42A6AAAB, 0x457A0000, 0x42A6AAAB, 0x459C4000,
    0x42A6AAAB, 0x00000000, 0x00000000, 0x43FA0000, 0x42A6AAAB, 0x447A0000, 0x42A6AAAB, 0x44FA0000,
    0x42A6AAAB, 0x453B8000, 0x42A6AAAB, 0x457A0000, 0x42A6AAAB, 0x459C4000, 0x42A6AAAB, 0x00000000,
    0x00000000, 0x43FA0000, 0x42A6AAAB, 0x447A0000, 0x42A6AAAB, 0x44FA0000, 0x42A6AAAB, 0x453B8000,
    0x42A6AAAB, 0x457A0000, 0x42A6AAAB, 0x459C4000, 0x42A6AAAB, 0x00000000, 0x00000000, 0x43FA0000,
    0x42A6AAAB, 0x447A0000, 0x42A6AAAB, 0x44FA0000, 0x42A6AAAB, 0x453B8000, 0x42A6AAAB, 0x457A0000,
    0x42A6AAAB, 0x459C4000, 0x42A6AAAB, 0x00000000, 0x00000000, 0x43FA0000, 0x42A6AAAB, 0x447A0000,
    0x42A6AAAB, 0x44FA0000, 0x42A6AAAB, 0x453B8000, 0x42A6AAAB, 0x457A0000, 0x42A6AAAB, 0x459C4000,
    0x42A6AAAB, 0x00000000, 0x00000000, 0x43FA0000, 0x42A6AAAB, 0x447A0000, 0x42A6AAAB, 0x44FA0000,
    0x42A6AAAB, 0x453B8000, 0x42A6AAAB, 0x457A0000, 0x42A6AAAB, 0x459C4000, 0x42A6AAAB
};
const unsigned char ParticleBurst_Draw_rodata_803292B4[20] = { 0xFF, 0xFF, 0xFF, 0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0x00 };
/* ---- VfxSpritePopup.c ---- */

#pragma cplusplus on
struct Popup {
    char pad00[0xb4]; signed char state; char padB5[0x9b];
    float alpha; char pad154[0x1c]; void *sprite; char pad174[12]; unsigned int timer;
};
extern "C" void ResCtrl_Clear(ResCtrl *);
extern "C" void *SpriteHandle_CreateDefault(ResCtrl *,int);
extern "C" void SpriteHandle_Destroy(void *);
extern "C" void DrawEffect_Free(void *);
extern "C" void SpriteHandle_SetCornerAlpha(void *,unsigned char);
extern "C" void SpriteHandle_RecomputeCull(void *);
#pragma cplusplus reset

/* ---- VfxBannerSequence_Tick.c ---- */

#pragma cplusplus on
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

/* ---- CelebPop17Spawn.c ---- */
typedef struct CelebPopFx CelebPopFx;
struct CelebPopFx { char p0[16]; int index; char slot[20]; char visible; char p29[3]; float alpha; char p30[0x5c]; Vec pos; char p98[12]; Vec velocity; float scale; signed char state; char pb5[0xcb]; unsigned int timer; };
typedef struct CelebVec CelebVec;
struct CelebVec { float x,y,z; };
/* Ghidra currently exposes an untyped parent; fields verified against target. */
typedef struct CelebEffect CelebEffect;
struct CelebEffect { char pad00[0x10]; int index; char pad14[0x78]; CelebVec position; };
void CelebPop17_Update(CelebPopFx *e);
/* ---- CelebPop17Update.c ---- */
/* CelebPop17_Update. This TU owns the shared effect .rodata block
 * (0x80328EB8..0x80329908): the original effects file addressed it from one
 * section anchor, so the per-pop tables must live here to get the target's
 * addi+lwzx form. Layout follows target accesses; Ghidra exposes an untyped
 * self pointer.
 */
/* The callee takes the struct by value here: block-scope prototype. */
#ifdef __MWERKS__
#define VfxSlot_SetPositionFromVec_ByValue__CelebPop17Update(arg0_, arg1_) { extern void VfxSlot_SetPositionFromVec(void*a0, Vec a1); VfxSlot_SetPositionFromVec(arg0_, arg1_); }
#else
static inline void VfxSlot_SetPositionFromVec_ByValue__CelebPop17Update(void*a0, Vec a1) { VfxSlot_SetPositionFromVec(a0, &a1); }
#endif
void VfxSlot_SetScaleUniform(float, void*);
void Vec3_Add_DestFirst(Vec*,const Vec*,const Vec*);
/* ---- CharaPop12_SpawnAll.c ---- */
typedef struct ItemPoolObject {
    unsigned char pad[0x10];
    int index;
} ItemPoolObject;
extern ItemPoolObject *ItemObject_AllocFromPool(void (*update)(ItemPoolObject *));
extern void CharaPop12_Update();
extern void DrawEffect_Free(void *);
extern const char *CharaPop12_Update_data_8041A17C[14];
extern void SpriteSlot_InitNonLoop(void *slot, int id);
extern void SpriteSlot_SetTransform(void *, Vec *, Vec *, float);
/* The callee takes the struct by value here: block-scope prototype. */
#ifdef __MWERKS__
#define SpriteSlot_SetTransform_ByValue__CharaPop12_Update(arg0_, arg1_, arg2_, arg3_) { extern void SpriteSlot_SetTransform(void *slot, Vec pos, Vec rot, float scale); SpriteSlot_SetTransform(arg0_, arg1_, arg2_, arg3_); }
#else
static inline void SpriteSlot_SetTransform_ByValue__CharaPop12_Update(void *slot, Vec pos, Vec rot, float scale) { SpriteSlot_SetTransform(slot, &pos, &rot, scale); }
#endif
extern void SpriteSlot_TickAnim(void *slot);
extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed(void *slot, int on);
extern void SpriteSlot_SetJointVisibilityByName(void *slot, const char *name, int flag, int hide);
extern void JointByName_GetWorldPosition(Vec *out, void *slot, const char *name);
extern void SpriteSlot_Container_Free(ItemObject *self);
extern void Mtx44_Translate(float dst[4][4], float src[4][4], Vec *);
/* The callee takes the struct by value here: block-scope prototype. */
#ifdef __MWERKS__
#define Mtx44_Translate_ByValue__CharaPop12_Update(arg0_, arg1_, arg2_) { extern void Mtx44_Translate(float dst[4][4], float src[4][4], Vec t); Mtx44_Translate(arg0_, arg1_, arg2_); }
#else
static inline void Mtx44_Translate_ByValue__CharaPop12_Update(float dst[4][4], float src[4][4], Vec t) { Mtx44_Translate(dst, src, &t); }
#endif
extern void Matrix4_PreMultiplyRotX(float a, float dst[4][4], float src[4][4]);
extern void Matrix4_PreMultiplyRotY(float a, float dst[4][4], float src[4][4]);
extern void SpriteSlot_InitNonLoop(void *slot, int animId);
extern int Item_OrbitAnchorKart(ItemObject *self, float *offset, unsigned int timer, float a, float b);
static inline void ItemObject_TickTimer(unsigned int *t)
{
    if (*t != 0) {
        (*t)--;
    }
}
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
extern void CObj_ApplyScissor(void *cobj, Vec3 *out);
extern void *CObj_GetProjMatrix_Cached(void *cobj);
extern void CObj_LoadProjMatrix(void *cobj, Vec3 *out);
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
extern void DrawEffect_Free(void *eff);
extern DrawEffect *DrawEffect_SpawnDirect(void *callback);
extern void VfxSlot_BindResource(void *slot, int id);
extern void DrawEffect_NoopUpdate(void);
extern void *g_courseScene3D;
extern void *g_drawManager;
extern CameraView lbl_805DF3D0;
extern unsigned char TwinSpriteOverlay_Update_data_8041A0E0[];
extern unsigned char TwinSpriteOverlay_Update_data_8041A14C[];
extern int Rand_RangeInt(int lo, int hi);
/* ---- KartBurstShard_SpawnSet.c ---- */
typedef struct ShardAngles { float a[6]; } ShardAngles;
extern void Mtx44_GetTranslation_ColMajor(Vec *out, float m[4][4]);
/* The callee takes the struct by value here: block-scope prototype. */
#ifdef __MWERKS__
#define Mtx44_TransformVec3_ByValue__KartBurstShard_SpawnSet(arg0_, arg1_, arg2_) { extern void Mtx44_TransformVec3(Vec *out, float m[4][4], Vec in); Mtx44_TransformVec3(arg0_, arg1_, arg2_); }
#else
static inline void Mtx44_TransformVec3_ByValue__KartBurstShard_SpawnSet(Vec *out, float m[4][4], Vec in) { Mtx44_TransformVec3((void *)out, (void *)m, (void *)&in); }
#endif
typedef struct CarrotItemEffect {
    unsigned char pad000[0x14];
    unsigned char sprite[0x14]; /* 0x014 */
    signed char visible;        /* 0x028 */
    unsigned char pad029[0x48 - 0x29];
    float mtx[3][4];            /* 0x048 */
    unsigned char pad078[0xA0 - 0x78];
    Vec pos;                    /* 0x0A0 */
    unsigned char pad0AC[0xC8 - 0xAC];
    signed char state;          /* 0x0C8 */
    unsigned char pad0C9[0xF0 - 0xC9];
    unsigned int timers[4];     /* 0x0F0 */
    unsigned char pad100[0x188 - 0x100];
    KartDriver *driver;         /* 0x188 */
} CarrotItemEffect;
extern Vec CarrotItemEffect_Update_data_8041A000[];
extern void SpriteSlot_SetAnimFrameAndApplyScale(void *slot, int a, float frame);
extern void SpriteSlot_SetJointVisibilityByName(void *slot, const char *name, int n, int visible);
extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed(void *slot, int enable);
extern void ItemEffectBus_ClearMask(ItemEffectBus *bus, unsigned long long mask);
extern void Matrix4_Identity(float m[4][4]);
extern void Mtx44_Scale_Uniform(float s, float dst[4][4], float src[4][4]);
extern int KartCharacterParam_GetIdentityIndex(KartDriver *driver);
/* The callee takes the struct by value here: block-scope prototype. */
#ifdef __MWERKS__
#define Mtx44_Translate_ByValue__CarrotItemEffect_Update(arg0_, arg1_, arg2_) { extern void Mtx44_Translate(float dst[4][4], float src[4][4], Vec t); Mtx44_Translate(arg0_, arg1_, arg2_); }
#else
static inline void Mtx44_Translate_ByValue__CarrotItemEffect_Update(float dst[4][4], float src[4][4], Vec t) { Mtx44_Translate(dst, src, &t); }
#endif
extern void Matrix4_Multiply(float dst[4][4], float a[4][4], float b[4][4]);
extern void DbgScene_CopyMatrix3x4Transpose(void *dst, float src[4][4]);
extern void Mtx44_GetTranslation_RowMajor(Vec *out, void *mtx);
/* ---- CarrotItemEffect_Render.c ---- */
typedef struct CarrotF3 { float v[3]; } CarrotF3;
typedef struct CarrotPts { Vec p[8]; } CarrotPts;
typedef struct CarrotUvIdx { int i[4][2]; } CarrotUvIdx;
typedef struct CarrotRodata {
    unsigned char pad000[0x530];
    CarrotF3 depth;     /* 0x530 */
    CarrotPts pts;      /* 0x53C */
    CarrotUvIdx uvIdx;  /* 0x59C */
} CarrotRodata;
typedef struct CarrotSub {
    unsigned char pad00[0x8];
    int ids[2];         /* 0x08 */
    unsigned char pad10[0x10];
    float pos[3][2];    /* 0x20 */
} CarrotSub;
typedef struct CarrotEffect {
    unsigned char pad000[0x18];
    void *model;        /* 0x18 */
    unsigned char pad01C[0xEC - 0x1C];
    CarrotSub sub;      /* 0xEC */
} CarrotEffect;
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
extern void GetSpawnPosition(Vec *out, float x, float y, float z);
extern void Matrix4_PreMultiplyRotX(float angle, float dst[4][4], float src[4][4]);
extern void Matrix4_PreMultiplyRotY(float angle, float dst[4][4], float src[4][4]);
/* The callee takes the struct by value here: block-scope prototype. */
#ifdef __MWERKS__
#define Mtx44_Translate_ByValue__CarrotItemEffect_Render(arg0_, arg1_, arg2_) { extern void Mtx44_Translate(float dst[4][4], float src[4][4], Vec v); Mtx44_Translate(arg0_, arg1_, arg2_); }
#else
static inline void Mtx44_Translate_ByValue__CarrotItemEffect_Render(float dst[4][4], float src[4][4], Vec v) { Mtx44_Translate(dst, src, &v); }
#endif
extern void Object_BindMatrixSource(void *obj, float m[3][4], int flag);
extern void Object_DriveAnimMatrix(void *obj);
extern void Object_RenderJObjTree(void *obj, int flags);
extern unsigned char FaceEffect_IsEmblemId__Fi(int id);
extern unsigned char Resource_LoadTexUV(int id, float uv[2][2], int flags);
/* The callee takes the struct by value here: block-scope prototype. */
#ifdef __MWERKS__
#define Mtx44_TransformVec3_ByValue__CarrotItemEffect_Render(arg0_, arg1_, arg2_) { extern void Mtx44_TransformVec3(Vec *out, float m[4][4], Vec v); Mtx44_TransformVec3(arg0_, arg1_, arg2_); }
#else
static inline void Mtx44_TransformVec3_ByValue__CarrotItemEffect_Render(Vec *out, float m[4][4], Vec v) { Mtx44_TransformVec3((void *)out, (void *)m, (void *)&v); }
#endif
#define GXWGFifo (*(volatile WGPipeWord *)0xCC008000)
static inline unsigned char Carrot_SetupGX(void)
{
    void *cobj = HSD_CObjGetCurrent();
    if (cobj == 0) {
        return 0;
    }
    GXLoadPosMtxImm(HSD_CObjGetViewingMtxPtr(cobj), 0);
    GXSetCurrentMtx(0);
    GXSetAlphaCompare(4, 0, 1, 4, 0);
    GXSetChanCtrl(4, 0, 1, 1, 0, 0, 2);
    HSD_StateSetCullMode(0);
    GXSetZMode(1, 3, 1);
    GXSetBlendMode(1, 4, 5, 15);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(0, 1, 4, 0x3C, 0, 0x7D);
    GXSetNumChans(1);
    GXSetNumTevStages(1);
    GXSetTevOrder(0, 0, 0, 4);
    GXSetTevOp(0, 0);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxDesc(11, 1);
    GXSetVtxAttrFmt(0, 11, 1, 5, 0);
    GXSetVtxDesc(13, 1);
    GXSetVtxAttrFmt(0, 13, 1, 4, 0);
    return 1;
}
static inline void Carrot_ToCamera(Vec *pos, Vec in)
{
    Vec v;
    v.x = 0.0021f * (in.x - 320.0f);
    v.y = (-0.0021f) * (in.y - 240.0f);
    v.z = in.z - 1.0f;
    PSMTXMultVec((void *)(float (*)[4])CObj_GetProjMatrix_Cached(g_courseScene3D), (void *)&v, (void *)&v);
    Vec3_Copy(pos, &v);
}
static inline void Carrot_Billboard(float m[4][4])
{
    Vec eye, at;
    float yaw;
    float pitch;
    CObj_LoadProjMatrix(g_courseScene3D, (void *)&eye);
    CObj_ApplyScissor(g_courseScene3D, (void *)&at);
    pitch = Vec3_PitchTo((void *)&at, (void *)&eye);
    yaw = Vec3_HorizontalYawTo((void *)&at, (void *)&eye);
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
typedef struct CarrotPad {
    unsigned char pad0[0x10];
    unsigned long long buttons;
} CarrotPad;
typedef struct CarrotOwner {
    unsigned char pad0[0x304];
    CarrotPad *pad;
} CarrotOwner;
typedef struct CarrotKart {
    unsigned char pad0[0x1F4];
    int character;
    int lineSet;
} CarrotKart;
typedef struct Carrots {
    CarrotKart *kart;      /* 0x00 */
    CarrotOwner *owner;    /* 0x04 */
    int voice;             /* 0x08 */
    int line;              /* 0x0C */
    int timer;             /* 0x10 */
    int skipDelay;         /* 0x14 */
    int holdDelay;         /* 0x18 */
    int counter;           /* 0x1C */
    Vec2 pos[3];           /* 0x20 */
    float yaw[3];          /* 0x38 */
    signed char gone[3];   /* 0x44 */
    int se;                /* 0x48 */
} Carrots;
extern int g_gameMode;
extern unsigned char g_namCamFlag;
extern PlayerData g_playerData;
extern void SpriteSlot_InitNonLoop(void *slot, int res);
extern unsigned char GetVBlankFlag(void);
extern unsigned char VBlankValue_Get(void);
extern int FaceEffect_GetNameRes(int character, int set, int alt);
extern int SoundMgr_CountActiveSEInstances(int se);
extern void SoundMgr_PlaySE_Positional(int se, Vec pos, int ch);
extern void SoundMgr_PlaySE_WithChannel(int, Vec *, int);
/* The callee takes the struct by value here: block-scope prototype. */
#ifdef __MWERKS__
#define SoundMgr_PlaySE_WithChannel_ByValue__KartPair3ArmUpdate(arg0_, arg1_, arg2_) { extern void SoundMgr_PlaySE_WithChannel(int se, Vec pos, int ch); SoundMgr_PlaySE_WithChannel(arg0_, arg1_, arg2_); }
#else
static inline void SoundMgr_PlaySE_WithChannel_ByValue__KartPair3ArmUpdate(int se, Vec pos, int ch) { SoundMgr_PlaySE_WithChannel(se, &pos, ch); }
#endif
extern void SoundMgr_StopSE_OrSpecial(int se, int ch);
extern float BuildOrientationFromYaw(float yaw);
extern float Rand_RangeFloatMax(float max);
extern double sin(double);
extern double cos(double);
/* ---- EffectActor_BindKartTargetPair.c ---- */
typedef struct EffectActor {
    unsigned char _pad[0xEC];
    void* kart;
    void* target;
} EffectActor;
/* ---- KartShellRibbonDraw.c ---- */
typedef struct RibbonPts { Vec p[8]; } RibbonPts;
typedef struct RibbonSigns { int s[8][2]; } RibbonSigns;
typedef struct RibbonF4 { float v[4]; } RibbonF4;
typedef struct RibbonUvIdx { int i[4][2]; } RibbonUvIdx;
typedef struct RibbonRodata {
    unsigned char pad000[0x438];
    RibbonPts pts;      /* 0x438 */
    RibbonSigns signs;  /* 0x498 */
    RibbonF4 dims;      /* 0x4D8 */
    RibbonF4 ctr;       /* 0x4E8 */
    RibbonUvIdx uvIdx;  /* 0x4F8 */
} RibbonRodata;
extern const float lbl_806D6DE4;
extern unsigned int __cvt_fp2unsigned(float f);
extern void Mtx_TransposeToMtx44(float dst[4][4], const void *src);
/* The callee takes the struct by value here: block-scope prototype. */
#ifdef __MWERKS__
#define Mtx44_TransformVec3_ByValue__KartShellRibbonDraw(arg0_, arg1_, arg2_) { extern void Mtx44_TransformVec3(Vec *out, float m[4][4], Vec v); Mtx44_TransformVec3(arg0_, arg1_, arg2_); }
#else
static inline void Mtx44_TransformVec3_ByValue__KartShellRibbonDraw(Vec *out, float m[4][4], Vec v) { Mtx44_TransformVec3((void *)out, (void *)m, (void *)&v); }
#endif
extern float FAbs_FloatAsDouble(float f);
extern void ResourceTable_GetSizeXY(int id, float *x, float *y);
static inline unsigned char Ribbon_SetupGX(void)
{
    void *cobj = HSD_CObjGetCurrent();
    if (cobj == 0) {
        return 0;
    }
    GXLoadPosMtxImm(HSD_CObjGetViewingMtxPtr(cobj), 0);
    GXSetCurrentMtx(0);
    GXSetAlphaCompare(4, 0, 1, 4, 0);
    GXSetChanCtrl(4, 0, 1, 1, 0, 0, 2);
    HSD_StateSetCullMode(0);
    GXSetZMode(1, 3, 1);
    GXSetBlendMode(1, 4, 5, 15);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(0, 1, 4, 0x3C, 0, 0x7D);
    GXSetNumChans(1);
    GXSetNumTevStages(1);
    GXSetTevOrder(0, 0, 0, 4);
    GXSetTevOp(0, 0);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxDesc(11, 1);
    GXSetVtxAttrFmt(0, 11, 1, 5, 0);
    GXSetVtxDesc(13, 1);
    GXSetVtxAttrFmt(0, 13, 1, 4, 0);
    return 1;
}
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
typedef struct RibbonVec3 {
    float x, y, z;
} RibbonVec3;
typedef struct KartShellRibbon {
    unsigned char pad000[0x8C];
    RibbonVec3 pos;              /* 0x08C */
} KartShellRibbon;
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
extern int FaceEffect_GetNameRes(int slot, int character, int alt);
/* callees */
extern void Matrix4_PreMultiplyRotZ(float angle, float *dst, float *src);
/* data */
extern void *g_drawManager;               /* draw manager instance */
/* sdata2 literal pool constants */
extern double sin(double x); /* sin */
extern void DrawEffect_Free(void *p);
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
typedef struct Particle {
    float x;      /* 0x00 */
    float y;      /* 0x04 */
    float z;      /* 0x08 */
    float rot;    /* 0x0C */
    float vx;     /* 0x10 */
    float vy;     /* 0x14 */
    float vrot;   /* 0x18 */
    signed char delay; /* 0x1C */
    signed char dead;  /* 0x1D */
} Particle;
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
#define PARTICLES(self) ((Particle *)(self)->target)  /* the effect keeps its particle array there */
extern void HSD_StateInitDirect(int a, int flags);
extern Particle *AllocArray(unsigned long size);
extern void MemoryManager_Free(void *p);
extern float Rand_RangeFloat(float lo, float hi);
void ParticleBurst_Draw(DrawEffect *self);
typedef struct PBVec3 {
    float x, y, z;
} PBVec3;
/* The callee takes the struct by value here: block-scope prototype. */
#ifdef __MWERKS__
#define Mtx44_TransformVec3_ByValue__ParticleBurst(dst, arg0_, arg1_) { extern PBVec3 Mtx44_TransformVec3(const float *m, PBVec3 v); (dst) = Mtx44_TransformVec3(arg0_, arg1_); }
#else
static inline PBVec3 Mtx44_TransformVec3_ByValue__ParticleBurst_Fn(const float *m, PBVec3 v) { PBVec3 port_ret; Mtx44_TransformVec3((void *)&port_ret, m, (void *)&v); return port_ret; }
#define Mtx44_TransformVec3_ByValue__ParticleBurst(dst, arg0_, arg1_) ((dst) = Mtx44_TransformVec3_ByValue__ParticleBurst_Fn(arg0_, arg1_))
#endif
static inline float sinf(float x)
{
    return (float)sin(x);
}
static inline float cosf(float x)
{
    return (float)cos(x);
}
extern unsigned int RisingTextSprite_Update_data_806CF2F8; /* boost frames */
extern float RisingTextSprite_Update_data_806CF2FC;        /* -25.0 start velocity */
extern float RisingTextSprite_Update_data_806CF300;        /* 2.0 boost accel */
extern float RisingTextSprite_Update_data_806CF304;        /* 0.4 accel */
extern float RisingTextSprite_Update_data_806CF308;        /* 1.5 boost growth */
extern float RisingTextSprite_Update_data_806CF30C;        /* 15.0 max scale */
extern float RisingTextSprite_Update_bss_806D14B0;        /* growth */
extern void SpriteSlot_InitLoop(void *slot, int id);
extern void SpriteSlot_SetAnimFrameAndApplyScale(void *slot, int frame, float scale);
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
    PSMTXMultVec(CObj_GetProjMatrix_Cached(g_courseScene3D), (void *)&v, (void *)&v);
    Vec3_Copy(out, &v);
}
extern void clItemBoxResponder_Rebind(void *responder);
/* ---- DebrisArrayDraw.c ---- */
/* Narrow layout from target access and existing DrawForward ABI. */
extern void *g_drawManager;
void DebrisArray_DrawForward(DebrisArray*);
unsigned char clItemBoxResponder_TickDebris(DebrisResponder*);
void clItemBoxResponder_DebrisArray_Dtor(DebrisResponder*,int);
static inline void *GetDrawManager() {
 void *p;
 if ((p = g_drawManager) == 0) p = 0;
 return p;
}
/* ---- DebrisArray.c ---- */

#pragma cplusplus on
void *operator new(size_t);
void operator delete(void *);
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void VfxSpritePopup_TickType0(Popup *p);
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void VfxSpritePopup_TickType1(Popup *p);
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void VfxBannerSequence_Tick(DrawEffect *self);
#pragma cplusplus reset

void CelebPop17_SpawnAll(CelebEffect *parent);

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

void CarrotItemEffect_Update(CarrotItemEffect *self);

void CarrotItemEffect_Render(CarrotEffect *self);

void CarrotItemEffect_AddDraw(char *self);

void KartPair3ArmUpdate(ItemObject *self);

void EffectActor_BindKartTargetPair(EffectActor* self, void* kart, void* target);

void KartShellRibbonDraw(unsigned char *self);

void KartShellRibbon_DrawCb(KartShellRibbon *self);

void KartShellRibbon_Update(DrawEffect *self);

void TripleBladeRing_Draw(TripleBladeRing *self);

void TripleBladeRing_DrawCb(TripleBladeRing *self);

void TripleBladeRing_SetWorldYaw(TripleBladeRing *self, void *worldMtx, float yaw);

void TripleBladeRing_Update(TripleBladeRing *self);

void ParticleBurst_Draw(DrawEffect *self);

void ParticleBurst_DrawCb(DrawEffect *self);

void ParticleBurst_Update(DrawEffect *self);

void RisingTextSprite_Update(ItemObject *self);

void SpawnRisingTextAndBurst(void *effect);

void DebrisArray_DrawForward(DebrisArray *self);

void DebrisArray_DrawCb(DebrisArray *self);

#pragma cplusplus on
extern "C" void DebrisArray_Update(DebrisArray *self);
#pragma cplusplus reset

#pragma cplusplus on
#pragma push
#pragma use_lmw_stmw on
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
#pragma pop
#pragma cplusplus reset

#pragma push
#pragma use_lmw_stmw on
void DebrisArray_DrawCb(DebrisArray *self) {
 clDrawMan_AddSorted_DepthRange(GetDrawManager(),(void *)DebrisArray_DrawForward,self,self->position.x,self->position.y,self->position.z,0.0f);
}
#pragma pop

#pragma push
#pragma use_lmw_stmw on
/* ---- DebrisArray_DrawForward.c ---- */
void DebrisArray_DrawForward(DebrisArray *self) {
    clItemBoxResponder_Rebind(self->responder);
}
#pragma pop

#pragma push
#pragma use_lmw_stmw on
/* ---- SpawnRisingTextAndBurst.c ---- */
void SpawnRisingTextAndBurst(void *effect)
{
    Vec3_Copy((void *)((char *)ItemObject_AllocFromPool((void *)RisingTextSprite_Update) + 0xA0), (void *)((char *)effect + 0x8C));
    DrawEffect_SpawnDirect(ParticleBurst_Update);
    DrawEffect_Free(effect);
}
#pragma pop

#pragma push
#pragma use_lmw_stmw on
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
        self->velocity.y = RisingTextSprite_Update_data_806CF2FC;
        self->scale = 0.0f;
        (w->timers[0]) = RisingTextSprite_Update_data_806CF2F8;
        self->state = 1;
    case 1:
        if ((w->timers[0]) != 0) {
            self->velocity.y += RisingTextSprite_Update_data_806CF300;
        } else {
            self->velocity.y += RisingTextSprite_Update_data_806CF304;
        }
        self->position.y += self->velocity.y;
        if ((w->timers[0]) != 0) {
            self->scale += RisingTextSprite_Update_data_806CF308;
        } else {
            self->scale += RisingTextSprite_Update_bss_806D14B0;
        }
        if (RisingTextSprite_Update_data_806CF30C < self->scale) {
            self->scale = RisingTextSprite_Update_data_806CF30C;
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
#pragma pop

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
        self->target = (unsigned char *)AllocArray(36 * sizeof(Particle));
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

#pragma push
#pragma use_lmw_stmw on
void ParticleBurst_DrawCb(DrawEffect *self) {
    PBVec3 p = {0.0f, 0.0f, 1.0f};
    Mtx44_TransformVec3_ByValue__ParticleBurst(p, &lbl_805DF3D0.world[0][0], p);
    clDrawMan_AddSorted_NoDepthBias(g_drawManager == 0 ? 0 : g_drawManager, (void *)ParticleBurst_Draw, self, p.x, p.y, p.z, 0.0f);
}
#pragma pop

#pragma push
#pragma use_lmw_stmw on
void ParticleBurst_Draw(DrawEffect *self) {
    Mtx44 m;
    Mtx34 m34;
    Particle *p;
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
    GXSetZMode(1, 3, 1);
    n = 0.02f;
    n = -n;
    for (i = 0; i < 36; i++) {
        p = &PARTICLES(self)[i];
        if (p->dead == 0 && p->delay == 0) {
            x = 0.0021f * (p->x - 320.0f);
            y = (-0.0021f) * (p->y - 240.0f);
            z = p->z - 1.0f;
            c = ((const unsigned char (*)[3])ParticleBurst_Draw_rodata_803292B4)[i % 6];
            r = c[0];
            g = c[1];
            b = c[2];
            Matrix4_Identity((void *)&m);
            Matrix4_PreMultiplyRotZ(PARTICLES(self)[i].rot, (void *)&m, (void *)&m);
            Matrix4_PreMultiplyTranslation(x, y, z, (void *)&m, (void *)&m);
            DbgScene_CopyMatrix3x4Transpose(&m34, (void *)&m);
            GXLoadPosMtxImm(&m34, 0);
            GXSetCurrentMtx(0);
            GXBegin(0x80, 0, 4);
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
 * clears their +0x28 flags, seeds phase0 and installs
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
        self->slotA = (void *)DrawEffect_SpawnDirect((void *)DrawEffect_NoopUpdate);
        self->slotB = (void *)DrawEffect_SpawnDirect((void *)DrawEffect_NoopUpdate);
        VfxSlot_BindResource(self->slotA->bindSlot, 0x90);
        VfxSlot_BindResource(self->slotB->bindSlot, 0x91);
        self->slotA->flag28 = 0;
        self->slotB->flag28 = 0;
        self->phase0 = 0.0f;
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

#pragma opt_common_subs off
/* ---- TripleBladeRing_SetWorldYaw.c ---- */
/*
 * TripleBladeRing_SetWorldYaw (0x800B3ED4 size:0x1C0)
 *
 * Per-frame pose setter: copies the kart world matrix into self->mtx,
 * stores the yaw, derives the world position, and advances the master
 * phase + sin phase + 3 staggered per-arm blade phases (wrap-normalize
 * against sdata2 limits, staggers from rodata (*(TBRVec3 *)TripleBladeRing_SetWorldYaw_rodata_803292D4)).
 *
 * The constants are read directly (no named locals) and the function is
 * built with opt_common_subs off: the target's FPR homes come from the
 * backend's constant temps, not from frontend CSE temps
 * (regalloc_patterns §29).
 */
void TripleBladeRing_SetWorldYaw(TripleBladeRing *self, void *worldMtx, float yaw)
{
    int i;

    if (self != 0) {
        Mtx_TransposeToMtx44((void *)self->mtx, worldMtx);
        self->angle = yaw;
        Mtx44_GetTranslation_ColMajor((void *)&self->pos, (void *)self->mtx);

        self->phase0 += 1.0f;
        if (90.0f < self->phase0) {
            self->phase0 = self->phase0 - 90.0f;
        }

        self->phaseSin = self->phase0;
        while (30.0f < self->phaseSin) {
            self->phaseSin -= 30.0f;
        }
        self->phaseSin = self->phaseSin / 30.0f;
        self->phaseSin = (float)sin(6.283184f * self->phaseSin);

        {
            float stag[3] = {0.0f, 15.0f, 30.0f};

            for (i = 0; i < 3; ++i) {
                self->phases[i] = self->phase0 + stag[i];
                while (45.0f < self->phases[i]) {
                    self->phases[i] -= 45.0f;
                }
                self->phases[i] = self->phases[i] / 45.0f;
                self->phases[i] = 1.5f * (1.0f - self->phases[i]);
            }
        }
    }
}
#pragma opt_common_subs reset

void TripleBladeRing_DrawCb(TripleBladeRing *self)
{
    TBRVec3 pos;
    TBRVec3 tmp;
    void *mgr;
    float mag;

    Vec3_Subtract_DestFirst((void *)&tmp, (void *)(TBRVec3 *)(&lbl_805DF3D0.eye), (void *)&self->pos);
    mag = Vec3_Magnitude_Wrapper((void *)&tmp);
    Vec3_Scale(1.0f / mag, (void *)&tmp, (void *)&tmp);
    Vec3_Add_DestFirst((void *)&pos, (void *)&self->pos, (void *)&tmp);
    if ((mgr = g_drawManager) == 0) {
        mgr = 0;
    }
    clDrawMan_AddSorted_DepthRange(mgr, (void *)TripleBladeRing_Draw, self, pos.x, pos.y, pos.z, 0.0f);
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
 * - lbl_805DF3D0.eye (camera position): the two-step addi (lis/addi +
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
            Matrix4_Identity((void *)m);
            Matrix4_PreMultiplyTranslation((-3.0f), 0.0f, 0.0f, (void *)m, (void *)m);
            Mtx44_Scale_Uniform(scale, (void *)m, (void *)m);
            Matrix4_PreMultiplyTranslation(1.2f, 5.5f, (-0.5f), (void *)m, (void *)m);
            Matrix4_Multiply((void *)m, (void *)m, (void *)fx->mtx);
            DbgScene_CopyMatrix3x4Transpose(xf, (void *)m);
            cLNormal3DWrap_Slot_SetMatrixSource(slot, (void *)xf);
            cLNormal3DWrap_Slot_Render(slot);

            Matrix4_Identity((void *)m);
            Matrix4_PreMultiplyTranslation((-3.0f), 0.0f, 0.0f, (void *)m, (void *)m);
            Matrix4_PreMultiplyRotZ(3.141592f, m, m);
            Mtx44_Scale_Uniform(scale, (void *)m, (void *)m);
            Matrix4_PreMultiplyTranslation((-1.2f), 5.5f, (-0.5f), (void *)m, (void *)m);
            Matrix4_Multiply((void *)m, (void *)m, (void *)fx->mtx);
            DbgScene_CopyMatrix3x4Transpose(xf, (void *)m);
            cLNormal3DWrap_Slot_SetMatrixSource(slot, (void *)xf);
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
        if (g_gameMode == 0) {
            if (GetVBlankFlag() && VBlankValue_Get() != 1 && g_playerData.camera && g_namCamFlag &&
                slot != 6) {
                ids[0] = FaceEffect_GetNameRes(slot, driver->chara, 0);
                ids[1] = lines[slot];
            }
        } else if (g_gameMode == 2 && slot != 6 && PcbSlot_GetByIndex(slot)->hdr.bytes.status.confirmed) {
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

void KartShellRibbon_DrawCb(KartShellRibbon *self)
{
    RibbonVec3 at;
    RibbonVec3 dir;

    Vec3_Subtract_DestFirst((void *)&dir, (void *)(RibbonVec3 *)(&lbl_805DF3D0.eye), (void *)&self->pos);
    Vec3_Scale(1.0f / Vec3_Magnitude_Wrapper((void *)&dir), (void *)&dir, (void *)&dir);
    Vec3_Add_DestFirst((void *)&at, (void *)&self->pos, (void *)&dir);
    clDrawMan_AddSorted_DepthRange(DrawMan_Get(), (void *)KartShellRibbonDraw, self, at.x, at.y, at.z, 0.0f);
}

/* KartShellRibbonDraw local tables (pts, signs, dims, ctr, uvIdx), read through the section anchor. */
const unsigned int KartShellRibbonDraw_rodata_803292F0[56] = {
    0xBFCEA897, 0x3FC5C2E3, 0x3E9320DA, 0x3FCA46F1, 0x3FC5C2E3, 0x3E9320DA, 0x3FCA46F1, 0x40A128F6, 0x3E9320DA, 0xBFCEA897, 0x40A128F6, 0x3E9320DA, 0xBFCEA897, 0x3FC5C2E3, 0x3DB2E9CC, 0x3FCA46F1, 0x3FC5C2E3, 0x3DB2E9CC, 0x3FCA46F1, 0x40A128F6, 0x3DB2E9CC, 0xBFCEA897, 0x40A128F6, 0x3DB2E9CC, 0xFFFFFFFF, 0xFFFFFFFF, 0x00000001, 0xFFFFFFFF, 0x00000001, 0x00000001, 0xFFFFFFFF, 0x00000001, 0xFFFFFFFF, 0xFFFFFFFF, 0x00000001, 0xFFFFFFFF, 0x00000001, 0x00000001, 0xFFFFFFFF, 0x00000001, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000001, 0x00000001, 0x00000001, 0x00000001, 0x00000000, 0x00000000, 0x00000000
};

#pragma push
#pragma use_lmw_stmw on
/* KartShellRibbonDraw (0x800B3250): draws the shell-ribbon board behind a
 * kart. It sets up a one-texture, vertex-colour GX pass, then draws the
 * back panel (texture 0x174) and the front ribbon (texture 0x170) as quads
 * through the effect's transposed world matrix. Front ribbons in the
 * "stretched" id ranges are rebuilt from the texture's own size, centred on
 * the panel. The local tables are copied from the shared .rodata block
 * that starts at (*(RibbonRodata *)CelebPop17Update_rodata_80328EB8).
 *
 * The stretched-ribbon loop shares its half-scale value with the width
 * calculation. */
void KartShellRibbonDraw(unsigned char *self)
{
    RibbonRodata *rd = &(*(RibbonRodata *)CelebPop17Update_rodata_80328EB8);

    if (Ribbon_SetupGX()) {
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
        color = (int)(__cvt_fp2unsigned(255.0f * *(float *)(self + 0x2C)) | 0xFFFFFFFFFFFFFF00LL);
        Mtx_TransposeToMtx44(m, self + 0x48);
        *(RibbonPts *)pts = rd->pts;
        *(RibbonSigns *)signs = rd->signs;
        *(RibbonF4 *)dims = rd->dims;
        dims[0] = FAbs_FloatAsDouble(pts[0].x - pts[1].x);
        dims[1] = FAbs_FloatAsDouble(pts[1].y - pts[2].y);
        dims[2] = FAbs_FloatAsDouble(pts[4].x - pts[5].x);
        dims[3] = FAbs_FloatAsDouble(pts[5].y - pts[6].y);
        *(RibbonF4 *)ctr = rd->ctr;
        ctr[0] = (pts[0].x + pts[1].x) / 2.0f;
        ctr[1] = (pts[1].y + pts[2].y) / 2.0f;
        ctr[2] = (pts[4].x + pts[5].x) / 2.0f;
        ctr[3] = (pts[5].y + pts[6].y) / 2.0f;
        *(RibbonUvIdx *)uvIdx = rd->uvIdx;

        if (*(int *)(self + 0x174) != -1) {
            if (!Resource_LoadTexUV(*(int *)(self + 0x174), uv0, 0)) {
                return;
            }
            GXBegin(0x80, 0, 4);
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

        if (*(int *)(self + 0x170) != -1) {
            int id = *(int *)(self + 0x170);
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
                float scale = 1.0f / (1.4f * lbl_806D6DE4);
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

            if (!Resource_LoadTexUV(*(int *)(self + 0x170), uv1, 0)) {
                return;
            }
            GXBegin(0x80, 0, 4);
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

void EffectActor_BindKartTargetPair(EffectActor* self, void* kart, void* target)
{
    self->kart = kart;
    self->target = target;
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
        self->draw = (void *)CarrotItemEffect_AddDraw;
        self->drawArg = self;
        NameSprites_Select(&c->voice, (KartDriver *)c->kart);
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
            SoundMgr_PlaySE_Positional(0xCD, lbl_805DF3D0.eye, c->se);
        }
    } else {
        SoundMgr_PlaySE_WithChannel_ByValue__KartPair3ArmUpdate(0xCD, lbl_805DF3D0.eye, c->se);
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

    if (c->skipDelay == 0 && (c->owner->pad->buttons & 0x10000ULL)) {
        c->timer = 0;
    }
    if (c->holdDelay == 0 && !(c->owner->pad->buttons & 0x0020000000000000ULL)) {
        c->timer = 0;
    }

    if (c->gone[0] && c->gone[1] && c->gone[2]) {
        if (c->se >= 0) {
            SoundMgr_StopSE_OrSpecial(0xCD, c->se);
            c->se = -1;
        }
        if (c->voice != -1) {
            ReleaseResource((void *)c->voice);
        }
        if (c->line != -1) {
            ReleaseResource((void *)c->line);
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
    Mtx44_TransformVec3_ByValue__CarrotItemEffect_AddDraw(p, &lbl_805DF3D0.world[0][0], p);
    clDrawMan_AddSorted_NoDepthBias(g_drawManager == 0 ? 0 : g_drawManager, (void *)CarrotItemEffect_Render, self, p.x, p.y, p.z, 0.0f);
}

/* CarrotItemEffect_Render local tables (depth, pts, uvIdx), read through the section anchor. */
const unsigned int CarrotItemEffect_Render_rodata_803293E8[35] = {
    0x00000000, 0x3C23D70A, 0x3CA3D70A, 0xBFCEA897, 0x3FC5C2E3, 0x3E3FDB4C, 0x3FCA46F1, 0x3FC5C2E3, 0x3E3FDB4C, 0x3FCA46F1, 0x40A128F6, 0x3E3FDB4C, 0xBFCEA897, 0x40A128F6, 0x3E3FDB4C, 0xBFCEA897, 0x3FC5C2E3, 0x3DB2E9CC, 0x3FCA46F1, 0x3FC5C2E3, 0x3DB2E9CC, 0x3FCA46F1, 0x40A128F6, 0x3DB2E9CC, 0xBFCEA897, 0x40A128F6, 0x3DB2E9CC, 0x00000000, 0x00000001, 0x00000001, 0x00000001, 0x00000001, 0x00000000, 0x00000000, 0x00000000
};

#pragma push
#pragma use_lmw_stmw on
/* CarrotItemEffect_Render (0x800B23CC): draws the carrot item effect. Three
 * carrot models are placed at spawn points projected through the course
 * camera and rendered, then the two trailing ribbons are drawn as quads
 * through each carrot's matrix. The local tables are copied from the
 * shared .rodata block that starts at CelebPop17Update_rodata_80328EB8 (see KartShellRibbonDraw). */
void CarrotItemEffect_Render(CarrotEffect *self)
{
    int i;
    int k;
    int j;
    CarrotRodata *rd = &(*(CarrotRodata *)CelebPop17Update_rodata_80328EB8);
    CarrotSub *sub = &self->sub;
    Vec out[2][3][4];
    float m34[3][3][4];
    float m[3][4][4];
    Vec pts[8];
    int uvIdx[4][2];
    CarrotF3 depth;
    Vec pos;
    float uv[2][2];

    for (i = 0; i < 3; i++) {
        depth = rd->depth;
        GetSpawnPosition(&pos, sub->pos[i][0], sub->pos[i][1], depth.v[i]);
        Carrot_ToCamera(&pos, pos);
        Carrot_Billboard(m[i]);
        Mtx44_Translate_ByValue__CarrotItemEffect_Render(m[i], m[i], pos);
        DbgScene_CopyMatrix3x4Transpose(m34[i], m[i]);
    }
    for (i = 0; i < 3; i++) {
        Object_BindMatrixSource(self->model, m34[i], 0);
        Object_DriveAnimMatrix(self->model);
        Object_RenderJObjTree(self->model, 7);
    }

    if (Carrot_SetupGX()) {
        *(CarrotPts *)pts = rd->pts;
        *(CarrotUvIdx *)uvIdx = rd->uvIdx;
        if (sub->ids[1] != -1) {
            if (!FaceEffect_IsEmblemId__Fi(sub->ids[0])) {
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
            if (sub->ids[i] != -1) {
                if (!Resource_LoadTexUV(sub->ids[i], uv, 0)) {
                    return;
                }
                for (j = 0; j < 3; j++) {
                    GXBegin(0x80, 0, 4);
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
void CarrotItemEffect_Update(CarrotItemEffect *self)
{
    ItemEffectBus *bus;
    float joint[4][4];
    float m[4][4];

    switch (self->state) {
    case 0:
        SpriteSlot_InitNonLoop(self->sprite, 0x8E);
        SpriteSlot_SetAnimFrameAndApplyScale(self->sprite, 1, 0.0f);
        SpriteSlot_SetJointVisibilityByName(self->sprite, "item_carrot_1_joint", 0x10, 1);
        SpriteSlot_SetMatrixSourceEnabled_WithReseed(self->sprite, 1);
        self->timers[0] = 600;
        self->timers[1] = 3;
        self->timers[2] = 60;
        self->state++;
    case 1:
        break;
    }

    if (self->timers[1] == 0) {
        bus = self->driver->itemBus;
        if ((bus->mask & 0x10000ULL) != 0) {
            self->timers[0] = 0;
            ItemEffectBus_ClearMask(bus, 0x2000000000000ULL);
        }
    }
    if (self->timers[2] == 0 && (self->driver->itemBus->mask & 0x2000000000000ULL) == 0) {
        self->timers[0] = 0;
    }

    if (FinalLapCoinJump_CheckActiveForObject(self->driver)) {
        self->visible = 0;
    } else {
        self->visible = 1;
    }

    if (self->timers[0] == 0) {
        SpriteSlot_Container_Free((void *)self);
        return;
    }

    if (self->visible) {
        Mtx_TransposeToMtx44(joint, KartDriver_GetJointByIdx(self->driver, 15));
        Matrix4_Identity(m);
        Mtx44_Scale_Uniform(2.0f, m, m);
        Mtx44_Translate_ByValue__CarrotItemEffect_Update(m, m, CarrotItemEffect_Update_data_8041A000[KartCharacterParam_GetIdentityIndex(self->driver)]);
        Matrix4_Multiply(m, m, joint);
        DbgScene_CopyMatrix3x4Transpose(self->mtx, m);
        Mtx44_GetTranslation_RowMajor(&self->pos, self->mtx);
    }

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

const unsigned int KartBurstShard_SpawnSet_rodata_80329474[6] = {
    0xC2B40000, 0xC2580000, 0xC1900000, 0x41900000, 0x42580000, 0x42B40000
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

    angles = (*(const ShardAngles *)KartBurstShard_SpawnSet_rodata_80329474);
    Mtx_TransposeToMtx44(m, self->slot.mtx);
    Mtx44_GetTranslation_ColMajor(&pos, m);
    Matrix4_PreMultiplyTranslation(-pos.x, -pos.y, -pos.z, m, m);

    child = (DrawEffect *)DrawEffect_SpawnDirect(KartFadeInEffect_Update);
    Vec3_Copy(&child->pos, &pos);
    child->driver = self->driver;

    angle = angles.a;
    for (i = 0; i < 6; i++) {
        child = (DrawEffect *)DrawEffect_SpawnDirect(KartBurstShard_Update);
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
        self->children[0] = DrawEffect_SpawnDirect(DrawEffect_NoopUpdate);
        self->children[1] = DrawEffect_SpawnDirect(DrawEffect_NoopUpdate);
        VfxSlot_BindResource(&self->children[1]->slot, 0x94);
        self->children[0]->slot.visible = 0;
        self->children[1]->slot.visible = 0;
        self->animations[0] = AnimStatePool_Alloc(TwinSpriteOverlay_Update_data_8041A0E0);
        self->animations[1] = AnimStatePool_Alloc(TwinSpriteOverlay_Update_data_8041A14C);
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
    Mtx44_TransformVec3_ByValue__TwinSpriteOverlay(p, &lbl_805DF3D0.world[0][0], p);
    clDrawMan_AddSorted_NoDepthBias(g_drawManager == 0 ? 0 : g_drawManager,
                                    TwinSpriteOverlay_Render, self, p.x, p.y, p.z,
                                    0.0f);
}

const unsigned int TwinSpriteOverlay_Render_rodata_80329498[21] = {
    0x43960000, 0xC2200000, 0x00000000, 0x43AA0000, 0xC2C80000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x42B40000, 0xC1B00000, 0x00000000, 0x43960000, 0xC2A00000, 0x00000000, 0x44208000,
    0xC2200000, 0x00000000, 0x3FDF66F0, 0x00000000, 0x405F66F0
};

static const TwinYaws twinYaws = {{0.0f, 3.141592f}};
void TwinSpriteOverlay_Render(void *arg) {
    DrawEffect *self = arg;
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
        offsets = (*(TwinOffsets *)TwinSpriteOverlay_Render_rodata_80329498);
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
            Vec3_Copy((void *)&pos, (void *)&p);
            CObj_LoadProjMatrix(g_courseScene3D, &eye);
            CObj_ApplyScissor(g_courseScene3D, &at);
            pitch = Vec3_PitchTo(&at, &eye);
            yaw = Vec3_HorizontalYawTo(&at, &eye);
            Matrix4_Identity((void *)&m);
            Matrix4_PreMultiplyRotY(yaws.y[i], (void *)&m, (void *)&m);
            Mtx44_Scale_PerAxis(&m, &m, scaleX, scaleY, 1.0f);
            Matrix4_PreMultiplyRotX(pitch, (void *)&m, (void *)&m);
            Matrix4_PreMultiplyRotY(yaw, (void *)&m, (void *)&m);
            t = pos;
            Mtx44_Translate((void *)&m, (void *)&m, (void *)&t);
            DbgScene_CopyMatrix3x4Transpose(&m34, (void *)&m);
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
        Vec3_Subtract_DestFirst((void *)&w->anchor.x, (void *)&self->position.x, (void *)(float *)(&self->hitBy->position));
        self->state++;
        break;
    case 1:
        break;
    }
    if (Item_OrbitAnchorKart(self, &w->anchor.x, w->timers[0], 0.26179934f, 0.26179934f)) {
        SpriteSlot_Container_Free(self);
        return;
    }
    Vec3_Add_DestFirst((void *)&self->position.x, (void *)&self->position.x, (void *)&self->velocity.x);
    rot = self->rotation;
    pos = self->position;
    SpriteSlot_SetTransform(&self->sprite, (void *)(float *)&pos, (void *)&rot, self->scale);
    ItemObject_TickTimer((unsigned int *)(&w->timers[0]));
    ItemObject_TickTimer((unsigned int *)(&w->timers[1]));
    ItemObject_TickTimer((unsigned int *)(&w->timers[2]));
    ItemObject_TickTimer((unsigned int *)(&w->timers[3]));
}

const char lbl_803294EC[0x13] = "chara_pop_01_joint";
const char lbl_80329500[0x13] = "chara_pop_02_joint";
const char lbl_80329514[0x13] = "chara_pop_03_joint";
const char lbl_80329528[0x13] = "chara_pop_04_joint";
const char lbl_8032953C[0x13] = "chara_pop_05_joint";
const char lbl_80329550[0x13] = "chara_pop_06_joint";
const char lbl_80329564[0x13] = "chara_pop_07_joint";
const char lbl_80329578[0x13] = "chara_pop_08_joint";
const char lbl_8032958C[0x13] = "chara_pop_09_joint";
const char lbl_803295A0[0x13] = "chara_pop_10_joint";
const char lbl_803295B4[0x13] = "chara_pop_11_joint";
const char lbl_803295C8[0x13] = "chara_pop_12_joint";
const char lbl_803295DC[0x12] = "chara_null1_joint";
const unsigned int data_80419FB8_rodata_803295F0[5] = {TEXT_WORD('c', 'h', 'a', 'r'), TEXT_WORD('a', '_', 'p', 'o'), TEXT_WORD('p', '_', '0', '0'), TEXT_WORD('_', 'j', 'o', 'i'), TEXT_WORD('n', 't', 0, 0)};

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
                SpriteSlot_SetJointVisibilityByName(&self->sprite, CharaPop12_Update_data_8041A17C[i], 0x10, 1);
            }
        }
        JointByName_GetWorldPosition(&self->position, &self->sprite, CharaPop12_Update_data_8041A17C[self->variant]);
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
        ItemPoolObject *obj = ItemObject_AllocFromPool((void *)CharaPop12_Update);
        if (obj != 0) {
            obj->index = i;
            CharaPop12_Update((void *)obj);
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

void CelebPop17_SpawnAll(CelebEffect *parent) {
    int i;
    for (i = 0; i < 17; ++i) {
        CelebEffect *child = (CelebEffect *)DrawEffect_SpawnDirect((void *)CelebPop17_Update);
        if (child) { child->index = i; Vec3_Copy((void *)&child->position, (void *)&parent->position); }
    }
    DrawEffect_Free(parent);
}

const unsigned int VfxBannerSequence_Tick_rodata_803297E0[68] = {
    0x00000AD6, 0x00000AD7, 0x00000AD8, 0x00000AD9, 0x00000ADA, 0x00000ADB, 0x00000ADC, 0x00000ADD,
    0x00000ADE, 0x00000ADF, 0x00000AE0, 0x00000AE1, 0x00000AE2, 0x00000AE3, 0x00000AE4, 0x00000AE5,
    0x00000AE6, 0x00000AE7, 0x00000AE8, 0x00000AE9, 0x00000AEA, 0x00000AEB, 0x00000AEC, 0x00000AED,
    0x00000AEE, 0x00000AEF, 0x00000AF0, 0x00000AF1, 0x00000AF2, 0x00000AF3, 0x00000AF4, 0x00000AF5,
    0x00000AF6, 0x00000AF7, 0x00000AF8, 0x00000AF9, 0x00000AFA, 0x00000AFB, 0x00000AFC, 0x00000AFD,
    0x00000AFE, 0x00000AFF, 0x00000B00, 0x00000B01, 0x00000B02, 0x00000B03, 0x00000B04, 0x00000B05,
    0x00000B06, 0x00000B07, 0x00000B08, 0x00000B09, 0x00000B0A, 0x00000B0B, 0x00000B0C, 0x00000B0D,
    0x00000B0E, 0x00000B0F, 0x00000B10, 0x00000B11, 0x00000B12, 0x00000B13, 0x00000B14, 0x00000B15,
    0x00000B16, 0x00000B17, 0x00000B18, 0x00000B19
};

#pragma cplusplus on
/* VfxBannerSequence_Tick (0x800B08FC): plays the 68-frame banner flipbook
 * (((void * *)VfxBannerSequence_Tick_rodata_803297E0)) from frame 82 on, preloading two frames ahead and
 * releasing the previous one, then fades in a full-screen overlay after
 * frame 110 and tears both sprites down after frame 190. */
extern "C" void VfxBannerSequence_Tick(DrawEffect *self)
{
    switch (self->state) {
    case 0: {
        {
        ResCtrl banner;

        ResCtrl_Clear(&banner);
        banner.resId = (int)((void * *)VfxBannerSequence_Tick_rodata_803297E0)[0];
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
        overlay.colors[0] = 0;
        overlay.colors[1] = 0;
        overlay.colors[2] = 0;
        overlay.colors[3] = 0;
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
            SpriteLayer_SetResource(self->handle[0].ptr, ((void * *)VfxBannerSequence_Tick_rodata_803297E0)[frame]);
            SpriteHandle_SetActiveFlag(self->handle[0].ptr, 1);
            SpriteHandle_RecomputeCull(self->handle[0].ptr);
        } else {
            SpriteHandle_SetActiveFlag(self->handle[0].ptr, 0);
        }
        if (ahead >= 0 && ahead < 68) {
            PreloadResource(((void * *)VfxBannerSequence_Tick_rodata_803297E0)[ahead]);
        }
        if (behind >= 0 && behind < 68) {
            ReleaseResource(((void * *)VfxBannerSequence_Tick_rodata_803297E0)[behind]);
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
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void VfxSpritePopup_TickType1(Popup *p) {
 switch(p->state) {
 case 0: {
    ResCtrl r;
    ResCtrl_Clear(&r);
    r.mode=2; r.flag=1;
    r.x=320.0f; r.y=240.0f; r.z=1.0f;
    r.width=640.0f; r.height=480.0f;
    r.colors[0]=0; r.colors[1]=0; r.colors[2]=0; r.colors[3]=0;
    p->sprite=SpriteHandle_CreateDefault(&r,0);
    p->alpha=0.0f; p->timer=22; ++p->state;
    break;
 }
 case 1: break;
 }
 if(p->timer) --p->timer;
 if(p->timer==0) { SpriteHandle_Destroy(p->sprite); DrawEffect_Free(p); }
 else {
    float step, limit, alpha;
    alpha=p->alpha; step=0.05f; limit=1.0f;
    p->alpha=alpha+step;
    if(limit<p->alpha) p->alpha=limit;
    SpriteHandle_SetCornerAlpha(p->sprite,(unsigned char)(int)(255.0f*p->alpha));
    SpriteHandle_RecomputeCull(p->sprite);
 }
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void VfxSpritePopup_TickType0(Popup *p) {
 switch(p->state) {
 case 0: {
    ResCtrl r;
    ResCtrl_Clear(&r);
    r.mode=2; r.flag=1;
    r.x=320.0f; r.y=240.0f; r.z=1.0f;
    r.width=640.0f; r.height=480.0f;
    r.colors[0]=0; r.colors[1]=0; r.colors[2]=0; r.colors[3]=0;
    p->sprite=SpriteHandle_CreateDefault(&r,0);
    p->alpha=0.0f; p->timer=22; ++p->state;
    break;
 }
 case 1: break;
 }
 if(p->timer) --p->timer;
 if(p->timer==0) { SpriteHandle_Destroy(p->sprite); DrawEffect_Free(p); }
 else {
    float step, limit, alpha;
    alpha=p->alpha; step=0.05f; limit=1.0f;
    p->alpha=alpha+step;
    if(limit<p->alpha) p->alpha=limit;
    SpriteHandle_SetCornerAlpha(p->sprite,(unsigned char)(int)(255.0f*p->alpha));
    SpriteHandle_RecomputeCull(p->sprite);
 }
}
#pragma cplusplus reset
