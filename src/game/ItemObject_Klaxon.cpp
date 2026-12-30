/* Item_Tick_Klaxon (0x800E4F18): horn held in the character's hand. It fades
 * in and out with the hold state, hits drivers in range and spawns a blast
 * trail when triggered, and scales its two bell joints along keyframe curves
 * while the second animation plays. */
#include "game/DegToRad.h"
#include "game/SoundIds.h"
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

/* The animations of the horn's model. */
enum KlaxonAnim {
    KLAXONANIM_IDLE = 0,
    KLAXONANIM_HONK = 1
};

/* Scale curves of the two bell joints (frame times, -1 = unused; scales),
 * one per axis x, y, z of each bell (.data). */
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

inline void ScaleKey::Eval(float x, float *out) {
    for (int j = 0; j < 4; j++) {
        if (t[j] <= x && x < t[j + 1]) {
            *out = (x - t[j]) * ((v[j + 1] - v[j]) / (t[j + 1] - t[j])) + v[j];
        }
    }
}

/* The horn's tick: fades in in the hand, fades out when let go
 * (ITEM_LAUNCH_RELEASE) or goes at once (DISCARD). Each blast hits every kart
 * within 200 (a stand-in item at the horn), sends out a sound wave with
 * SE_KLAXON, and plays the horn's blow animation, its two bell joints scaled
 * from the key table. */
void Item_Tick_Klaxon(ItemObject *self) {
    HornWork *work = (HornWork *)self->work;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->sprite.Init(ITEMMODEL_IT_C_05_KLAXON);
        self->sprite.SetMatrixSourceEnabled(1);
        self->StartSpriteAnim(KLAXONANIM_IDLE);
        self->sprite.alpha = 0.0f;
        self->SetState(ITEM_STATE_ACTIVE);
    case ITEM_STATE_ACTIVE:
        break;
    }

    switch (work->launch) {
    case ITEM_LAUNCH_NONE:
        self->FadeIn(0.1f);
        break;
    case ITEM_LAUNCH_RELEASE:
        if (self->FadeStep(0.02f)) {
            self->Dispose();
            return;
        }
        break;
    case ITEM_LAUNCH_DISCARD:
        self->Dispose();
        return;
    }

    Vec offset = { 0.0f, 0.0f, 0.0f };
    Vec rotation = { DEG_TO_RAD(180.0f), DEG_TO_RAD(180.0f), 0.0f };
    self->HoldInHandEuler(offset, rotation, ITEMHOLD_AS_IS, 1.3f);
    if (work->blast != 0) {
        ItemObject hit;
        Vec pos;
        Vec3_Copy(&pos, &self->position);
        self->StartSpriteAnim(KLAXONANIM_HONK);
        memset(&hit, 0, sizeof(ItemObject));
        hit.kind = ITEM_KLAXON;
        hit.sprite.modelIndex = ITEMMODEL_NONE_9B;
        ((HornWork *)hit.work)->driver = work->driver;
        Vec3_Copy(&hit.position, &pos);
        hit.scale = 200.0f;
        hit.PropagateHitToDriversInRadius(work->driver);
        DrawEffect *wave = DrawEffect_SpawnDirect(Effect_KlaxonWave_Update);
        if (wave != 0) {
            Vec3_Copy(&wave->pos, &pos);
            wave->work.driver = work->driver;
            Effect_KlaxonWave_Update(wave);
        }
        SoundMgr_PlaySE_Positional(SE_KLAXON, self->position);
        work->blast = 0;
    }
    if (self->sprite.anim == KLAXONANIM_HONK && self->sprite.state == SPRITE_ANIM_DONE) {
        self->StartSpriteAnim(KLAXONANIM_IDLE);
    }
    if (self->sprite.anim == KLAXONANIM_HONK) {
        float scale[2][3] = { { 1.0f, 1.0f, 1.0f }, { 1.0f, 1.0f, 1.0f } };
        float x = self->sprite.frame;
        for (int n = 0; n < 2; n++) {
            ScaleKey *k = g_hornScaleKeys[n];
            for (int i = 0; i < 3; i++) {
                k[i].Eval(x, &scale[n][i]);
            }
        }
        self->sprite.SetJointScaleByName("horn_chn5_joint", scale[0][0], scale[0][1], scale[0][2]);
        self->sprite.SetJointScaleByName("horn_chn6_joint", scale[1][0], scale[1][1], scale[1][2]);
    }
    self->HideInFirstPerson(work->driver);
}
