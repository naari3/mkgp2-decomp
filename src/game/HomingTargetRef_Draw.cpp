/*
 * 0x801721B0..0x80172844: homing target marker draw: each active layer of
 * the marker is pushed to its shared sprite slot (position, scale, rotation,
 * color) and drawn.
 */

#include "game/types/Vec3f.h"

#include "game/types/SlotDesc.h"

#include "game/types/EffectObj.h"

#include "game/types/EffectSlot.h"

#include "game/types/SharedEffect.h"

#include "game/types/RefSub.h"

#include "game/types/SharedRef.h"

extern "C" {
extern const SlotDesc Scene_80172844_rodata_8036E8D4[4];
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
