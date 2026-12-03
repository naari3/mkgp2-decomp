#include "game/types/Vec3f.h"
#include "game/types/SlotDesc.h"
#include "game/types/EffectObj.h"
#include "game/types/EffectSlot.h"
#include "game/types/SharedEffect.h"
#include "game/types/RefSub.h"
#include "game/types/SharedRef.h"
#include "game/types/Vec2f.h"
#include "game/types/EffectHandle.h"

/* The homing marker .rodata 0x8036E8B0..0x8036E978 (texture names, slot
   table, colors, wobble offsets; the zero initializer of the screen position
   follows from HomingTarget_Update). */
extern const char lbl_8036E8B0[0x14] = "homing_target.tpl";
extern const char lbl_8036E8C4[0x10] = "target_line.tpl";
extern const SlotDesc Scene_80172844_rodata_8036E8D4[4] = {
    {{1.0f, 1.0f, 78.0f, 78.0f}, 0},
    {{80.0f, 1.0f, 113.0f, 113.0f}, 0},
    {{194.0f, 1.0f, 52.0f, 52.0f}, 0},
    {{0.0f, 0.0f, 128.0f, 128.0f}, 1},
};
extern const float HomingMarkerUpdate_rodata_8036E924[4] = {0.0f, 1.0f, 1.0f, 1.0f};
extern const float HomingMarkerUpdate_rodata_8036E934[4] = {1.0f, 1.0f, 1.0f, 1.0f};
extern const float HomingMarkerUpdate_rodata_8036E944[4] = {1.0f, 0.0f, 0.0f, 1.0f};
extern const Vec2f Scene_801734B0_rodata_8036E954[3] = {
    {5.0f, 3.0f},
    {3.0f, 5.0f},
    {4.0f, 4.0f},
};

/* ---- HomingTargetRef_Draw.cpp ---- */
/*
 * 0x801721B0..0x80172844: homing target marker draw: each active layer of
 * the marker is pushed to its shared sprite slot (position, scale, rotation,
 * color) and drawn.
 */








extern "C" {
extern SharedEffect *g_homingSharedEffect;
void GX_EndDraw(int);
void GX_BeginDraw(void);
float ClampFloat(float, float, float);
void ScrollState_SetXY(EffectSlot *, float, float, float);
void SpriteParams_SetScale(EffectSlot *, float, float);
void Spinner_SetAngle(EffectSlot *, float);
void SpriteParams_SetRGBA(EffectSlot *, int, int, int, int);
void SpriteParams_SetPos(EffectSlot *, int, int);
void G2DSprite_DrawAtZ(EffectObj *, EffectSlot *, float);
}

static inline void DrawLayerAt(SharedEffect *fx, RefSub *sub, int k, EffectSlot *slot, float x, float y, int mode,
                             int blend) {
    if (sub->on) {
        float rot = sub->rot;
        int o = Scene_80172844_rodata_8036E8D4[k].obj;

        if (fx->objs[o]) {
            ScrollState_SetXY(slot, x, y, 1.0f);
            SpriteParams_SetScale(slot, sub->sx / Scene_80172844_rodata_8036E8D4[k].params[2], sub->sy / Scene_80172844_rodata_8036E8D4[k].params[3]);
            Spinner_SetAngle(slot, rot);
            SpriteParams_SetRGBA(slot, (int)ClampFloat(255.0f * sub->color[0], 0.0f, 255.0f),
                        (int)ClampFloat(255.0f * sub->color[1], 0.0f, 255.0f),
                        (int)ClampFloat(255.0f * sub->color[2], 0.0f, 255.0f),
                        (int)ClampFloat(255.0f * sub->color[3], 0.0f, 255.0f));
            slot->mode = mode;
            SpriteParams_SetPos(slot, 4, blend);
            G2DSprite_DrawAtZ(fx->objs[o], slot, -1.0f);
        }
    }
}

static inline void DrawLayer(SharedEffect *fx, RefSub *sub, int k, int si, float x, float y, int mode,
                             int blend) {
    if (sub->on) {
        float rot = sub->rot;
        int o = Scene_80172844_rodata_8036E8D4[k].obj;

        if (fx->objs[o]) {
            EffectSlot *slot = &fx->slots[si];

            ScrollState_SetXY(slot, x, y, 1.0f);
            SpriteParams_SetScale(slot, sub->sx / Scene_80172844_rodata_8036E8D4[k].params[2], sub->sy / Scene_80172844_rodata_8036E8D4[k].params[3]);
            Spinner_SetAngle(slot, rot);
            SpriteParams_SetRGBA(slot, (int)ClampFloat(255.0f * sub->color[0], 0.0f, 255.0f),
                        (int)ClampFloat(255.0f * sub->color[1], 0.0f, 255.0f),
                        (int)ClampFloat(255.0f * sub->color[2], 0.0f, 255.0f),
                        (int)ClampFloat(255.0f * sub->color[3], 0.0f, 255.0f));
            fx->slots[si].mode = mode;
            SpriteParams_SetPos(slot, 4, blend);
            G2DSprite_DrawAtZ(fx->objs[o], slot, -1.0f);
        }
    }
}

extern "C" {

void HomingTargetRef_Draw(SharedRef *self) {
    SharedEffect *fx;
    float x;
    float y;

    if (self->id == -1) {
        return;
    }
    if (self->pos.z > 0.0f) {
        return;
    }
    fx = g_homingSharedEffect;
    if (fx == 0) {
        return;
    }
    GX_EndDraw(0);
    y = self->pos.y;
    x = self->pos.x;
    DrawLayerAt(fx, &self->subs[0], 0, &fx->slots[0], x, y, 2, 5);
    DrawLayer(fx, &self->subs[1], 1, 1, x, y, 2, 5);
    DrawLayer(fx, &self->subs[2], 1, 1, x, y, 0, 1);
    DrawLayer(fx, &self->subs[3], 2, 2, x, y, 2, 1);
    DrawLayer(fx, &self->subs[4], 3, 3, x, y, 0, 1);
    GX_BeginDraw();
}

}

/* ---- HomingTarget_Update.cpp ---- */
/*
 * 0x80172844..0x80172948: homing target handle update: projects the world
 * anchor to the screen and eases the marker toward it. The TU owns the homing
 * marker .rodata 0x8036E8B0..0x8036E978 (texture names, slot table, colors,
 * wobble offsets and the zero initializer of the screen position).
 */






inline void SharedRef::SetPos(float x, float y, float z) {
    pos.x = x;
    pos.y = y;
    pos.z = z;
}


extern "C" {
void *GetCourseScene3D(void);
void CObj_ProjectPoint(void *, float *, float *, float *, float *, float, float, float);
void HomingTargetRef_Update(SharedRef *);

void HomingTarget_Update(EffectHandle *self) {
    void *scene;
    Vec3f screen = {0.0f, 0.0f, 0.0f};
    float depth;

    scene = GetCourseScene3D();
    if (scene) {
        CObj_ProjectPoint(scene, &screen.x, &screen.y, &screen.z, &depth, self->anchor.x, self->anchor.y,
                          self->anchor.z);
    }
    self->blend += 0.033333335f;
    if (self->blend > 1.0f) {
        self->blend = 1.0f;
    }
    self->cur.x += self->blend * (screen.x - self->cur.x);
    self->cur.y += self->blend * (screen.y - self->cur.y);
    self->cur.z += self->blend * (screen.z - self->cur.z);
    self->ref->SetPos(self->cur.x, self->cur.y, self->cur.z);
    HomingTargetRef_Update(self->ref);
}

}

