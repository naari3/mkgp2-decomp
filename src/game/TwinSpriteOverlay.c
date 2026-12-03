/*
 * TwinSpriteOverlay @ 0x800B1670..0x800B1C88.
 *
 * Two-sprite overlay effect: Update spawns two DrawEffect children and two
 * AnimState instances, registers AddDraw as the draw callback; AddDraw
 * queues Render in the sorted draw list; Render draws the child sprite
 * twice, billboarded towards the camera at two fixed screen offsets.
 */

#include "game/ItemEffectBusPrivate.h"
#include "game/types/AnimState.h"
#include "game/types/DrawEffect.h"
#include "game/types/KartDriver.h"
#include "game/types/Vec3.h"

typedef struct TwinOffsets {
    Vec3 v[3];
} TwinOffsets;

#include "game/types/TwinYaws.h"

typedef float Mtx44[4][4];
typedef float Mtx34[3][4];

extern float AnimState_GetTotalScaleX(void *anim);
extern float AnimState_GetTotalScaleY(void *anim);
extern float AnimState_GetTotalWeight(void *anim);
extern void CObj_ApplyScissor(void *cobj, Vec3 *out);
extern void *CObj_GetProjMatrix_Cached(void *cobj);
extern void CObj_LoadProjMatrix(void *cobj, Vec3 *out);
extern void DbgScene_CopyMatrix3x4Transpose(Mtx34 *dst, Mtx44 *src);
extern void Matrix4_Identity(Mtx44 *m);
extern void Matrix4_PreMultiplyRotX(float a, Mtx44 *dst, Mtx44 *src);
extern void Matrix4_PreMultiplyRotY(float a, Mtx44 *dst, Mtx44 *src);
extern void Mtx44_Scale_PerAxis(Mtx44 *dst, Mtx44 *src, float x, float y, float z);
extern void Mtx44_Translate(Mtx44 *dst, Mtx44 *src, Vec3 *t);
extern void Vec3_Copy(Vec3 *dst, Vec3 *src);
extern float Vec3_HorizontalYawTo(Vec3 *from, Vec3 *to);
extern float Vec3_PitchTo(Vec3 *from, Vec3 *to);
extern void cLNormal3DWrap_Slot_Render(void *slot);
extern void cLNormal3DWrap_Slot_SetMatrixSource(void *slot, Mtx34 *m);
extern void cLNormal3DWrap_Slot_SetRotationQuat(void *slot, float x, float y, float z, float w);
extern void PSMTXMultVec(void *m, Vec3 *src, Vec3 *dst);
#ifdef __MWERKS__
extern Vec3 Mtx44_TransformVec3(const float *m, Vec3 v);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Mtx44_TransformVec3(Vec3 *, const float *, Vec3 *);
static inline Vec3 Mtx44_TransformVec3_ByValue(const float *m, Vec3 v) { Vec3 port_ret; Mtx44_TransformVec3(&port_ret, m, &v); return port_ret; }
#define Mtx44_TransformVec3 Mtx44_TransformVec3_ByValue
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
extern TwinYaws lbl_806D5018; /* 8-byte local initializer {yaw0, yaw1} */
extern const float lbl_806D5020;
extern const float lbl_806D5024;
extern const float lbl_806D5028;
extern const float lbl_806D5034;
extern const float lbl_806D5044;
extern const float lbl_806D5098;
extern const float lbl_806D509C;
extern const float lbl_806D50A0;
extern Vec3 TwinSpriteOverlay_AddDraw_rodata_8032948C;
extern TwinOffsets TwinSpriteOverlay_Render_rodata_80329498;
#include "game/types/CameraView.h"
extern CameraView lbl_805DF3D0;
extern unsigned char TwinSpriteOverlay_Update_data_8041A0E0[];
extern unsigned char TwinSpriteOverlay_Update_data_8041A14C[];

#pragma exceptions on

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
        offsets = TwinSpriteOverlay_Render_rodata_80329498;
        yaws = lbl_806D5018;
        wrap = self->children[1]->slot.slot;
        sx = AnimState_GetTotalScaleX(self->animations[1]);
        sy = AnimState_GetTotalScaleY(self->animations[1]);
        w = AnimState_GetTotalWeight(self->animations[1]);
        w *= self->param[0];
        scaleX = sx * lbl_806D5098;
        scaleY = sy * lbl_806D5098;
        cLNormal3DWrap_Slot_SetRotationQuat(wrap, lbl_806D5028, lbl_806D5028, lbl_806D5028, w);
        for (i = 0; i < 2; i++) {
            o = offsets.v[i];
            p.x = lbl_806D509C * (o.x - lbl_806D5020);
            p.y = lbl_806D50A0 * (o.y - lbl_806D5024);
            p.z = o.z - lbl_806D5028;
            PSMTXMultVec(CObj_GetProjMatrix_Cached(g_courseScene3D), &p, &p);
            Vec3_Copy(&pos, &p);
            CObj_LoadProjMatrix(g_courseScene3D, &eye);
            CObj_ApplyScissor(g_courseScene3D, &at);
            pitch = Vec3_PitchTo(&at, &eye);
            yaw = Vec3_HorizontalYawTo(&at, &eye);
            Matrix4_Identity(&m);
            Matrix4_PreMultiplyRotY(yaws.y[i], &m, &m);
            Mtx44_Scale_PerAxis(&m, &m, scaleX, scaleY, lbl_806D5028);
            Matrix4_PreMultiplyRotX(pitch, &m, &m);
            Matrix4_PreMultiplyRotY(yaw, &m, &m);
            t = pos;
            Mtx44_Translate(&m, &m, &t);
            DbgScene_CopyMatrix3x4Transpose(&m34, &m);
            cLNormal3DWrap_Slot_SetMatrixSource(wrap, &m34);
            cLNormal3DWrap_Slot_Render(wrap);
        }
    }
}

void TwinSpriteOverlay_AddDraw(VfxSlot *self) {
    Vec3 p = TwinSpriteOverlay_AddDraw_rodata_8032948C;
    p = Mtx44_TransformVec3(&lbl_805DF3D0.world[0][0], p);
    clDrawMan_AddSorted_NoDepthBias(g_drawManager == 0 ? 0 : g_drawManager,
                                    TwinSpriteOverlay_Render, self, p.x, p.y, p.z,
                                    lbl_806D5034);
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
        self->param[0] = lbl_806D5028;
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
        self->param[0] -= lbl_806D5044;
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

    if (self->finished || self->param[0] < lbl_806D5034) {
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

