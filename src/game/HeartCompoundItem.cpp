/* 0x800F2620..0x800F2D60: the heart (ITEM_HEART, it_m_05_heart.dat). It
 * bobs above the holder's hand until used; used, it sends six hearts around
 * every other kart that holds an item, takes those items 20 frames later
 * and rises away. */
#include "game/DegToRad.h"
#include "game/AngleTurnInline.h"
#include "game/types/DrawEffect.h"
#include "game/JointByName.h"
#include "game/Item.h"
#include "game/MathLib.h"
#include "game/types/ItemObject.h"
#include "game/types/RaceContextSlot.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/Vec.h"
#include "game/KartItem.h"
#include "game/ItemObjectManager.h"

#include <dolphin/mtx.h>

#include "game/DrawEffectSpawn.h"
#include "game/DrawEffectSmokeFx.h"
#include "game/types/math_fns.h"
#include "game/clGame.h"
#include "game/RaceContext.h"
#include "game/ItemFinish.h"
#include "game/ItemStateInline.h"
#include "game/ItemSpriteInline.h"
#include "game/types/SpriteSlot.h"
#include "game/ItemTicks.h"
#include "game/GameIds.h"

/* Where the held heart sits on the kart, and its turn (165 degrees). */
Vec g_heartCarryOffset = { 0.0f, 1.0f, 0.0f };
Vec g_heartCarryRot = { 0.0f, DEG_TO_RAD(165.0f), 0.0f };
/* The unit's initialised small data (.sdata 0x806CF3C8..0x806CF3E0). */
int g_heartCompoundModelIndex = ITEMMODEL_IT_M_05_HEART;
float g_heartCarryScale = 0.5f;
float g_heartCarryPhaseStep = DEG_TO_RAD(2.5f);
float g_heartCarryRollAmp = DEG_TO_RAD(10.0f);
float g_heartCarryBobAmp = 1.0f;

/* Defined below. */
void Item_HeartCompound_ReleasePhase(ItemObject *self, ItemWorkCommon *work);
void Item_HeartCompound_CarryPhase(ItemObject *self, ItemWorkCommon *work);

/* The heart's tick: carried, then released; keeps its heart effect at
 * the centre joint. When done, the holder may get items again. */
void Item_Tick_HeartCompound(ItemObject *self) {
    ItemWorkCommon *work = &self->common;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->sprite.Init(g_heartCompoundModelIndex);
        self->sprite.flags = SPRITE_OWN_ANIM;
        work->fx = DrawEffect_SpawnDirect(Effect_HeartCompound_Update);
        self->SetState(ITEM_STATE_ACTIVE);
        self->subStep = 0;
    case ITEM_STATE_ACTIVE:
        switch (self->step) {
        case ITEM_STEP_SETUP:
            Item_HeartCompound_CarryPhase(self, work);
            break;
        case ITEM_STEP_RUN:
            Item_HeartCompound_ReleasePhase(self, work);
            break;
        }
        break;
    case ITEM_STATE_REACT:
        break;
    case ITEM_STATE_DONE:
        if (work->fx != 0) {
            work->fx->finished = HEARTS_END_FREE;
        }
        work->fx = 0;
        work->driver->noItems = 0;
        self->FreeToPool();
        return;
    }

    self->sprite.SetTransform(self->position, self->rotation, self->scale);
    self->sprite.TickAnim();
    if (work->fx != 0) {
        Mtx joint;
        JointByName_GetMatrix(joint, &self->sprite, "heart_k_center_joint");
        if (self->sprite.animated) {
            work->fx->HeartCompound_PlaceChildren(joint, self->rotation.y, self->scale, self->sprite.alpha);
        } else {
            work->fx->HeartCompound_PlaceChildren(joint, self->rotation.y, self->scale, 0.0f);
        }
    }
    if (work->timers[0] != 0) {
        (work->timers[0])--;
    }
    if (work->timers[1] != 0) {
        (work->timers[1])--;
    }
    if (work->timers[2] != 0) {
        (work->timers[2])--;
    }
    if (work->timers[3] != 0) {
        (work->timers[3])--;
    }
}

/* Bobs and rolls above the holder's hand until used (or discarded). */
void Item_HeartCompound_CarryPhase(ItemObject *self, ItemWorkCommon *work) {
    Mtx44 m;
    Vec rot;
    Vec offset;
    double s;

    switch (self->subStep) {
    case ITEM_STEP_SETUP:
        self->sprite.SetMatrixSourceEnabled(1);
        self->BeginFadeIn();
        work->angle = 0.0f;
        self->subStep++;
    case ITEM_STEP_RUN:
        Angle_Turn(work->angle, g_heartCarryPhaseStep);
        rot.x = g_heartCarryRot.x;
        rot.y = g_heartCarryRot.y;
        rot.z = g_heartCarryRollAmp * sinf(work->angle) + g_heartCarryRot.z;
        offset.x = g_heartCarryOffset.x;
        s = sinf(2.0f * work->angle);
        offset.y = g_heartCarryBobAmp * (float)s + g_heartCarryBobAmp + g_heartCarryOffset.y;
        offset.z = g_heartCarryOffset.z;
        self->HoldInHand(offset, rot, ITEMHOLD_FADE_IN, g_heartCarryScale);
        self->rotation.y = Mtx_GetYawOfPosZ(self->sprite.matrix);
        self->HideInFirstPerson(work->driver);

        switch (work->launch) {
        case ITEM_LAUNCH_RELEASE:
            work->launch = 0;
            self->sprite.SetMatrixSourceEnabled(0);
            self->sprite.alpha = 1.0f;
            if (work->driver != 0) {
                work->driver->GetRootMatrix44(m);
                Mtx44_Inverse_GaussJordan(m, m);
                Mtx44_TransformVec3(&work->anchor, m, self->position);
            }
            self->NextStep();
            break;
        case ITEM_LAUNCH_DISCARD:
            work->launch = 0;
            self->Finish();
            break;
        }
        break;
    }
}

/* The sub steps of the used heart (0 is ITEM_STEP_SETUP). */
enum HeartCompoundSubStep {
    HEART_CIRCLE = 1, /* the hearts circle the other karts for 20 frames */
    HEART_TAKEN = 2   /* their items are gone */
};

/* Keeps the hearts at their place around the kart. */
static inline void StayAtKart(ItemObject *self, ItemWorkCommon *work) {
    if (work->driver != 0) {
        Mtx44 m;
        work->driver->GetRootMatrix44(m);
        Mtx44_TransformVec3(&self->position, m, work->anchor);
        self->position.y += work->height;
        self->rotation.y = Angle_Wrap(work->phase + Mtx44_GetYawOfPosZ(m));
    }
}

/* Used: six hearts circle every other kart that holds an item, and 20
 * frames later those karts lose their items; the heart then rises away. */
void Item_HeartCompound_ReleasePhase(ItemObject *self, ItemWorkCommon *work) {
    int i;
    RaceContextSlot *slot;

    switch (self->subStep) {
    case ITEM_STEP_SETUP:
        self->velocity.y = 0.0f;
        work->height = 0.0f;
        work->phase = 0.0f;
        work->timers[0] = 10;
        work->timers[1] = 20;
        if (work->fx != 0) {
            work->fx->work.heartRing.used = 1;
        }
        for (i = 0; i < RACE_CONTEXT_SLOTS; i++) {
            slot = GetRaceContextPtr()->GetIfAlive(i);
            if (slot != 0 && (slot->IsRaceKart() || slot->type == RACESLOT_CPU_KART)) {
                KartDriver *kart = slot->ownerKart;
                if (work->driver != kart && kart->GetCurrentItemId() != -1) {
                    for (int j = 0; j < 6; j++) {
                        DrawEffect *effect = DrawEffect_SpawnDirect(Effect_Heart_Update);
                        effect->work.turn.yaw = DEG_TO_RAD(60.0f) * j;
                        effect->work.timers[0] = 40;
                        effect->work.driver = kart;
                    }
                }
            }
        }
        self->subStep++;
    case HEART_CIRCLE:
        if (work->timers[1] == 0) {
            for (i = 0; i < RACE_CONTEXT_SLOTS; i++) {
                slot = GetRaceContextPtr()->GetIfAlive(i);
                if (slot != 0 && (slot->IsRaceKart() || slot->type == RACESLOT_CPU_KART)) {
                    KartDriver *other = slot->ownerKart;

                    if (work->driver != other && other->GetCurrentItemId() != -1) {
                        other->CancelItem();
                    }
                }
            }
            self->subStep++;
        }
        break;
    case HEART_TAKEN:
        break;
    }

    self->HideInFirstPerson(work->driver);
    if (work->timers[0] == 0) {
        self->velocity.y += 0.08f;
    }
    work->height += self->velocity.y;
    work->phase += DEG_TO_RAD(40.0f);
    if (work->timers[1] == 0) {
        if (self->FadeStep(0.1f)) {
            self->Finish();
            return;
        }
    }
    self->EaseScale(0.8f);
    StayAtKart(self, work);
}
