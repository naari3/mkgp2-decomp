/*
 * HeartCompoundItem @ 0x800F2620..0x800F2D60.
 *
 * Held "heart" compound item. Update drives a three-state machine
 * (spawn / active / release); while active it alternates between the carry
 * phase (item orbits above the holder's kart) and the release phase (glow
 * effects on every other kart holding an item, then the item drifts away).
 * `sub` is the item's common work area.
 */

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

#include "game/types/MtxTypes.h"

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
struct SpriteSlot;

/* Where the held heart sits on the kart, and its turn (165 degrees). */
Vec g_heartCarryOffset = { 0.0f, 1.0f, 0.0f };
Vec g_heartCarryRot = { 0.0f, 2.8797927f, 0.0f };
/* The unit's initialised small data (.sdata 0x806CF3C8..0x806CF3E0). */
int g_heartCompoundModelIndex = 0x46; /* it_m_05_heart.dat */
float g_heartCarryScale = 0.5f;
float g_heartCarryPhaseStep = 0.043633223f;
float g_heartCarryRollAmp = 0.17453289f;
float g_heartCarryBobAmp = 1.0f;

/* Defined below. */
void HeartCompoundItem_TickReleasePhase(ItemObject *self, ItemWorkCommon *sub);
void HeartCompoundItem_TickCarryPhase(ItemObject *self, ItemWorkCommon *sub);

/* The heart's tick: carried, then released; keeps its heart effect at
 * the centre joint. When done, the holder may get items again. */
void HeartCompoundItem_Update(ItemObject *self) {
    Mtx jm;
    ItemWorkCommon *sub = &self->common;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->sprite.Init(g_heartCompoundModelIndex);
        self->sprite.flags = 4;
        sub->fx = DrawEffect_SpawnDirect(Effect_HeartCompound_Update);
        Item_SetState(self, ITEM_STATE_ACTIVE);
        self->subStep = 0;
    case ITEM_STATE_ACTIVE:
        switch (self->step) {
        case ITEM_STEP_SETUP:
            HeartCompoundItem_TickCarryPhase(self, sub);
            break;
        case ITEM_STEP_RUN:
            HeartCompoundItem_TickReleasePhase(self, sub);
            break;
        }
        break;
    case ITEM_STATE_REACT:
        break;
    case ITEM_STATE_DONE:
        if (sub->fx != 0) {
            sub->fx->finished = 2;
        }
        sub->fx = 0;
        sub->driver->noItems = 0;
        ItemObject_FreeToPool(self);
        return;
    }

    self->sprite.SetTransform(self->position, self->rotation, self->scale);
    self->sprite.TickAnim();
    if (sub->fx != 0) {
        JointByName_GetMatrix(jm, &self->sprite, "heart_k_center_joint");
        if (self->sprite.animated) {
            Effect_HeartCompound_PlaceChildren(sub->fx, jm, self->rotation.y, self->scale, self->sprite.alpha);
        } else {
            Effect_HeartCompound_PlaceChildren(sub->fx, jm, self->rotation.y, self->scale, 0.0f);
        }
    }
    if (sub->timers[0] != 0) {
        (sub->timers[0])--;
    }
    if (sub->timers[1] != 0) {
        (sub->timers[1])--;
    }
    if (sub->timers[2] != 0) {
        (sub->timers[2])--;
    }
    if (sub->timers[3] != 0) {
        (sub->timers[3])--;
    }
}

/* Bobs and rolls above the holder's hand until used (or discarded). */
void HeartCompoundItem_TickCarryPhase(ItemObject *self, ItemWorkCommon *sub) {
    Mtx44 m;
    Vec rot;
    Vec ofs;
    double s;

    switch (self->subStep) {
    case ITEM_STEP_SETUP:
        self->sprite.SetMatrixSourceEnabled(1);
        Item_BeginFadeIn(self);
        sub->u14.angle = 0.0f;
        self->subStep++;
    case ITEM_STEP_RUN:
        sub->u14.angle = Angle_Wrap(sub->u14.angle + g_heartCarryPhaseStep);
        rot.x = g_heartCarryRot.x;
        rot.y = g_heartCarryRot.y;
        rot.z = g_heartCarryRollAmp * sinf(sub->u14.angle) + g_heartCarryRot.z;
        ofs.x = g_heartCarryOffset.x;
        s = sinf(2.0f * sub->u14.angle);
        ofs.y = g_heartCarryOffset.y + (g_heartCarryBobAmp * (float)s + g_heartCarryBobAmp);
        ofs.z = g_heartCarryOffset.z;
        Item_RenderHandheldByCharacter(self, ofs, rot, 1, g_heartCarryScale);
        self->rotation.y = Mtx44_GetYawOfPosZ_Padded(self->sprite.matrix);
        Item_HideInFirstPerson(self, sub->driver);

        switch (sub->launch) {
        case ITEM_LAUNCH_RELEASE:
            sub->launch = 0;
            self->sprite.SetMatrixSourceEnabled(0);
            self->sprite.alpha = 1.0f;
            if (sub->driver != 0) {
                Mtx_TransposeToMtx44(m, sub->driver->GetKartRootMtx());
                Mtx44_Inverse_GaussJordan(m, m);
                Mtx44_TransformVec3(&sub->anchor, m, self->position);
            }
            Item_NextStep(self);
            break;
        case ITEM_LAUNCH_DISCARD:
            sub->launch = 0;
            Item_Finish(self);
            break;
        }
        break;
    }
}

/* The sub steps of the used heart compound (0 is ITEM_STEP_SETUP). */
enum HeartCompoundSubStep {
    HEART_CIRCLE = 1, /* the hearts circle the other karts for 20 frames */
    HEART_TAKEN = 2   /* their items are gone */
};

/* Used: six hearts circle every other kart that holds an item, and 20
 * frames later those karts lose their items; the heart then rises away. */
void HeartCompoundItem_TickReleasePhase(ItemObject *self, ItemWorkCommon *sub) {
    Mtx44 m;
    int i;
    RaceContextSlot *slot;
    KartDriver *kart;
    DrawEffect *eff;

    switch (self->subStep) {
    case ITEM_STEP_SETUP:
        self->velocity.y = 0.0f;
        sub->u14.height = 0.0f;
        sub->u18.angle = 0.0f;
        sub->timers[0] = 10;
        sub->timers[1] = 20;
        if (sub->fx != 0) {
            sub->fx->work.flags[0] = 1;
        }
        for (i = 0; i < 0x80; i++) {
            slot = GetRaceContextPtr()->GetIfAlive(i);
            if (slot != 0 && ((unsigned int)slot->type <= RACESLOT_KART_LAST || slot->type == RACESLOT_CPU_KART)) {
                kart = slot->ownerKart;
                if (sub->driver != kart && kart->GetCurrentItemId() != -1) {
                    int j;

                    for (j = 0; j < 6; j++) {
                        eff = DrawEffect_SpawnDirect(Effect_Heart_Update);
                        eff->work.turn.yaw = 1.0471973f * j;
                        eff->work.timers[0] = 0x28;
                        eff->work.driver = kart;
                    }
                }
            }
        }
        self->subStep++;
    case HEART_CIRCLE:
        if (sub->timers[1] == 0) {
            for (i = 0; i < 0x80; i++) {
                slot = GetRaceContextPtr()->GetIfAlive(i);
                if (slot != 0 && ((unsigned int)slot->type <= RACESLOT_KART_LAST || slot->type == RACESLOT_CPU_KART)) {
                    KartDriver *other = slot->ownerKart;

                    if (sub->driver != other && other->GetCurrentItemId() != -1) {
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

    Item_HideInFirstPerson(self, sub->driver);
    if (sub->timers[0] == 0) {
        self->velocity.y += 0.08f;
    }
    sub->u14.height += self->velocity.y;
    sub->u18.angle += 0.69813156f;
    if (sub->timers[1] == 0) {
        if (Item_FadeStep(self, 0.1f)) {
            Item_Finish(self);
            return;
        }
    }
    Item_EaseScale(self, 0.8f);
    if (sub->driver != 0) {
        Mtx_TransposeToMtx44(m, sub->driver->GetKartRootMtx());
        Mtx44_TransformVec3(&self->position, m, sub->anchor);
        self->position.y += sub->u14.height;
        self->rotation.y = Angle_Wrap(sub->u18.angle + Mtx44_GetYawOfPosZ(m));
    }
}
