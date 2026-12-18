/* ItemObject_Tick_Kind2c_Horn (0x800E4F18): horn held in the character's
 * hand. It fades in and out with the hold state, hits drivers in range and
 * spawns a blast trail when triggered, and scales its two bell joints along
 * keyframe curves while the second animation plays. */
#include "game/types/ItemObject.h"
#include "game/types/HornWork.h"
#include "game/types/Vec.h"
#include "game/types/FloatTriple.h"
typedef struct { float v[6]; } FloatSix;

#include "game/speed_curves.h"

/* Hand offset and rotation of the held horn, and the rest scale of both bells. */
static const FloatTriple sHornOffset = { 0.0f, 0.0f, 0.0f };
static const FloatTriple sHornRotation = { 3.141592f, 3.141592f, 0.0f };
static const FloatSix sBellRestScale = { { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f } };

#include "game/types/ScaleKey.h"

/* Scale curves of the two bell joints (frame times, -1 = unused; scales),
 * three per horn kind (.data). */
ScaleKey ItemObject_Tick_Kind2c_Horn_data_80421030[2][3] = {
    {
        { { 0.0f, 9.0f, 15.0f, -1.0f, -1.0f }, { 1.0f, 1.3f, 1.0f, 0.0f, 0.0f } },
        { { 0.0f, 4.0f, 10.0f, 15.0f, -1.0f }, { 1.0f, 2.0f, 1.0f, 1.0f, 0.0f } },
        { { 0.0f, 6.0f, 10.0f, 13.0f, 15.0f }, { 1.0f, 2.0f, 1.2f, 1.0f, 1.0f } },
    },
    {
        { { 0.0f, 4.0f, 9.0f, 15.0f, -1.0f }, { 1.0f, 1.1f, 1.55f, 1.0f, 0.0f } },
        { { 0.0f, 5.0f, 10.0f, 12.0f, 15.0f }, { 1.0f, 0.25f, 1.625f, 0.84f, 1.0f } },
        { { 0.0f, 5.0f, 10.0f, 12.0f, 15.0f }, { 1.0f, 0.36f, 1.33f, 1.0f, 1.0f } },
    },
};
extern void SpriteSlot_InitNonLoop(void *slot, int animId);
extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed(void *slot, int en);
extern void SpriteSlot_SetAnimFrameAndApplyScale(void *slot, int frame, float f);
extern void SpriteSlot_SetScale(void *slot, float s);
extern void SpriteSlot_SetJointScaleByName(void *slot, const unsigned char *name, float x, float y, float z);
extern void SpriteSlot_Container_Free(void *self);
extern void ItemObject_DecrementCategoryBudget(ItemObject *self);
#ifndef __MWERKS__ /* this unit passes the two vectors as addresses of its own copies (ItemCharacterRender.c) */
#define Item_RenderCharacterScaledFromJoint12 Item_RenderCharacterScaledFromJoint12_ByAddress
#endif
extern void Item_RenderCharacterScaledFromJoint12(ItemObject *self, FloatTriple *a, FloatTriple *b, int c, float d);
extern void *memset(void *dst, int c, unsigned long n);
extern void Vec3_Copy(Vec *dst, const Vec *src);
extern void Item_PropagateHitToDriversInRadius(void *item, void *driver);
extern unsigned char *DrawEffect_SpawnDirect(void (*callback)(unsigned char *));
extern void Effect_KartTrailRes3A_Update(unsigned char *self);
#ifndef __MWERKS__ /* this unit passes the position as the address of its own copy (SoundMgr_PlaySE_Positional.c) */
#define SoundMgr_PlaySE_Positional SoundMgr_PlaySE_Positional_ByAddress
#endif
extern void SoundMgr_PlaySE_Positional(int se, Vec *pos, int ch);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *driver);

static inline void ScaleKey_Eval(ScaleKey *k, float x, float *out)
{
    int j;

    for (j = 0; j < 4; j++) {
        if (k->t[j] <= x && x < k->t[j + 1]) {
            *out = (x - k->t[j]) * ((k->v[j + 1] - k->v[j]) / (k->t[j + 1] - k->t[j])) + k->v[j];
        }
    }
}


void ItemObject_Tick_Kind2c_Horn(ItemObject *self)
{
    HornWork *w = (HornWork *)self->work;
    ItemObject hit;
    FloatSix scale;
    Vec pos;
    FloatTriple a;
    FloatTriple b;
    Vec sePos;
    unsigned char *e;
    float *out;
    ScaleKey *k;
    float x;
    int i;
    int n;

    switch (self->state) {
    case 0:
        SpriteSlot_InitNonLoop(&self->sprite, 0x2C);
        SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 1);
        SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 0, 0.0f);
        SpriteSlot_SetScale(&self->sprite, 1.0f);
        self->sprite.alpha = 0.0f;
        self->state = 1;
        self->step = 0;
    case 1:
        break;
    }

    switch (w->launch) {
    case 0:
        self->sprite.alpha += 0.1f;
        if (1.0f < self->sprite.alpha) {
            self->sprite.alpha = 1.0f;
        }
        break;
    case 1:
        self->sprite.alpha -= 0.02f;
        if (self->sprite.alpha < 0.0f) {
            ItemObject_DecrementCategoryBudget(self);
            SpriteSlot_Container_Free(self);
            return;
        }
        break;
    case 2:
        ItemObject_DecrementCategoryBudget(self);
        SpriteSlot_Container_Free(self);
        return;
    }

    b = sHornRotation;
    a = sHornOffset;
    Item_RenderCharacterScaledFromJoint12(self, &a, &b, 0, 1.3f);
    if (w->blast != 0) {
        Vec3_Copy(&pos, &self->position);
        SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 1, 0.0f);
        SpriteSlot_SetScale(&self->sprite, 1.0f);
        memset(&hit, 0, sizeof(ItemObject));
        hit.kind = 0x2C;
        hit.sprite.cls = 0x9B;
        ((HornWork *)hit.work)->driver = w->driver;
        Vec3_Copy(&hit.position, &pos);
        hit.scale = 200.0f;
        Item_PropagateHitToDriversInRadius(&hit, w->driver);
        e = DrawEffect_SpawnDirect(Effect_KartTrailRes3A_Update);
        if (e != 0) {
            Vec3_Copy((Vec *)(e + 0x8C), &pos);
            *(void **)(e + 0x11C) = w->driver;
            Effect_KartTrailRes3A_Update(e);
        }
        sePos = self->position;
        SoundMgr_PlaySE_Positional(0x8D, &sePos, 0);
        w->blast = 0;
    }
    if (self->sprite.anim == 1 && self->sprite.state == 1) {
        SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 0, 0.0f);
        SpriteSlot_SetScale(&self->sprite, 1.0f);
    }
    if (self->sprite.anim == 1) {
        scale = sBellRestScale;
        x = self->sprite.frame;
        for (n = 0; n < 2; n++) {
            k = ItemObject_Tick_Kind2c_Horn_data_80421030[n];
            out = &scale.v[n * 3];
            for (i = 0; i < 3; i++) {
                ScaleKey_Eval(&k[i], x, &out[i]);

            }
        }
        SpriteSlot_SetJointScaleByName(&self->sprite, (const unsigned char *)"horn_chn5_joint", scale.v[0], scale.v[1], scale.v[2]);
        SpriteSlot_SetJointScaleByName(&self->sprite, (const unsigned char *)"horn_chn6_joint", scale.v[3], scale.v[4], scale.v[5]);
    }
    if (FinalLapCoinJump_CheckActiveForObject(w->driver)) {
        self->sprite.animated = 0;
    } else {
        self->sprite.animated = 1;
    }
}
