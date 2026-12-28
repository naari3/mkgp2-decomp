/* ItemObject_Tick_Klaxon (0x800E4F18): horn held in the character's
 * hand. It fades in and out with the hold state, hits drivers in range and
 * spawns a blast trail when triggered, and scales its two bell joints along
 * keyframe curves while the second animation plays. */
#include "game/ItemFinish.h"
#include "game/types/ItemObject.h"
#include "game/ItemSpriteAnim.h"
#include "game/ItemSpriteInline.h"
#include "game/types/DrawEffect.h"
#include "game/GameIds.h"
#include "game/types/HornWork.h"
#include "game/types/Vec.h"

#include "game/speed_curves.h"
#include "game/types/ScaleKey.h"
#include "game/Item.h"
#include "game/ItemObjectManager.h"
#include "game/MathLib.h"
#include "game/DrawEffectPool.h"
#include "game/types/SpriteSlot.h"
#include "game/JointByName.h"
#include "game/DrawEffectSpawn.h"
#include "game/SoundMgr_SE.h"
#include "game/ItemStateInline.h"
#include "game/ItemDispose.h"
#include "game/DrawEffectFollowFx.h"
#include "game/ItemTicks.h"

/* Hand offset and rotation of the held horn, and the rest scale of both bells. */
static const Vec sHornOffset = { 0.0f, 0.0f, 0.0f };
static const Vec sHornRotation = { 3.141592f, 3.141592f, 0.0f };

/* Scale curves of the two bell joints (frame times, -1 = unused; scales),
 * three per horn kind (.data). */
ScaleKey g_hornScaleKeys[2][3] = {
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
struct SpriteSlot;

inline void ScaleKey::Eval(float x, float *out) {
    int j;

    for (j = 0; j < 4; j++) {
        if (t[j] <= x && x < t[j + 1]) {
            *out = (x - t[j]) * ((v[j + 1] - v[j]) / (t[j + 1] - t[j])) + v[j];
        }
    }
}

/* The horn's tick: fades in in the hand, fades out when let go (launch 1)
 * or goes at once (2). Each blast hits every kart within 200 (a stand-in
 * item at the horn), sends out a sound wave with sound 0x8D, and plays the
 * horn's blow animation, its two bell joints scaled from the key table. */
void ItemObject_Tick_Klaxon(ItemObject *self) {
    HornWork *w = (HornWork *)self->work;
    ItemObject hit;
    Vec pos;
    DrawEffect *e;
    float *out;
    ScaleKey *k;
    float x;
    int i;
    int n;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->sprite.Init(ITEMMODEL_IT_C_05_KLAXON);
        self->sprite.SetMatrixSourceEnabled(1);
        Item_StartSpriteAnim(self, 0);
        self->sprite.alpha = 0.0f;
        Item_SetState(self, ITEM_STATE_ACTIVE);
    case ITEM_STATE_ACTIVE:
        break;
    }

    switch (w->launch) {
    case 0:
        self->sprite.alpha += 0.1f;
        if (1.0f < self->sprite.alpha) {
            self->sprite.alpha = 1.0f;
        }
        break;
    case ITEM_LAUNCH_RELEASE:
        if (Item_FadeStep(self, 0.02f)) {
            Item_Dispose(self);
            return;
        }
        break;
    case ITEM_LAUNCH_DISCARD:
        Item_Dispose(self);
        return;
    }

    Item_RenderCharacterScaledFromJoint12(self, sHornOffset, sHornRotation, 0, 1.3f);
    if (w->blast != 0) {
        Vec3_Copy(&pos, &self->position);
        Item_StartSpriteAnim(self, 1);
        memset(&hit, 0, sizeof(ItemObject));
        hit.kind = ITEM_KLAXON;
        hit.sprite.modelIndex = 0x9B; /* no_model */
        ((HornWork *)hit.work)->driver = w->driver;
        Vec3_Copy(&hit.position, &pos);
        hit.scale = 200.0f;
        Item_PropagateHitToDriversInRadius(&hit, w->driver);
        e = DrawEffect_SpawnDirect(Effect_KlaxonWave_Update);
        if (e != 0) {
            Vec3_Copy(&e->pos, &pos);
            e->work.driver = w->driver;
            Effect_KlaxonWave_Update(e);
        }
        SoundMgr_PlaySE_Positional(0x8D, self->position, 0);
        w->blast = 0;
    }
    if (self->sprite.anim == 1 && self->sprite.state == SPRITE_ANIM_DONE) {
        Item_StartSpriteAnim(self, 0);
    }
    if (self->sprite.anim == 1) {
        float scale[6] = { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f };
        x = self->sprite.frame;
        for (n = 0; n < 2; n++) {
            k = g_hornScaleKeys[n];
            out = &scale[n * 3];
            for (i = 0; i < 3; i++) {
                k[i].Eval(x, &out[i]);
            }
        }
        self->sprite.SetJointScaleByName("horn_chn5_joint", scale[0], scale[1], scale[2]);
        self->sprite.SetJointScaleByName("horn_chn6_joint", scale[3], scale[4], scale[5]);
    }
    Item_HideInFirstPerson(self, w->driver);
}
