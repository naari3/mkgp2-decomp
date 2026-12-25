#include "game/voice/RaceVoice.h"
#include "game/ItemPlaceSprite.h"
#include "game/ItemMotionInline.h"
#include "game/ItemLaunchInline.h"
#include "game/ItemOrbitInline.h"
#include "game/types/HSD_JObj.h"
#include "game/types/DrawEffect.h"
#include "game/Item.h"
#include "game/types/ItemObject.h"
#include "game/ItemTimer.h"
#include "game/types/BobItemWork.h"
#include "game/types/Vec.h"
#include "game/MathLib.h"
#include "game/SpriteSlot.h"
#include "game/KartItem.h"
#include "game/ItemObjectManager.h"
#include "game/ItemTracker.h"

#include "game/ItemHitRegistry.h"
#include "game/ItemAlias.h"
#include "game/ItemFinish.h"
#include "game/ItemStateInline.h"
#include "game/ItemHitInline.h"
#include "game/ItemDispose.h"
extern double sin(double);


static void Item_BikuriHako_Fade(ItemObject *self, BobItemWork *sub)
{
    Item_DecayVelocityScalar(self, 1.0f);
    self->sprite.alpha = self->sprite.alpha - 0.1f;
    if (self->sprite.alpha < 0.0f) {
        Item_Finish(self);
    }
}

static void Item_BikuriHako_OrbitBack(ItemObject *self, BobItemWork *sub)
{
    switch (self->step) {
    case ITEM_STEP_SETUP:
        Item_BeginOrbitHitterFor(self, &sub->anchor, &sub->timers[0], 30);
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    Item_DecayVelocityScalar(self, 1.0f);
    if (Item_OrbitAnchorKart(self, &sub->anchor, sub->timers[0], 0.26179934f, 0.26179934f)) {
        Item_Finish(self);
    }
}

void Item_BikuriHako_Fly(ItemObject *self, BobItemWork *sub)
{
    float groundY;
    Vec wallN;
    Vec wallPos;
    int collision;
    int alias;
    int lastHit;
    float s;

    switch (self->subStep) {
    case 0:
        Item_HitOnWithShadow(self);
        sub->timers[0] = 900;
        sub->timers[1] = 0;
        sub->timers[2] = 10;
        sub->phase = 0.0f;
        self->subStep++;
        ItemHitRegistry_AddEntry(self);
    case 1:
        if (sub->timers[2] == 0) {
            self->velocity.x = 0.0f;
            self->velocity.z = 0.0f;
            self->subStep++;
        }
        break;
    case 2:
        break;
    }
    self->velocity.y = -1.0f;
    Item_DecayVelocityScalar(self, 1.0f);
    collision = ItemCollision_Check(self);
    switch (collision) {
    case ITEMCOLL_HIT:
        lastHit = self->subStep == 2;
        alias = ItemAlias_HitRemapLookup(self->kind);
        RaceVoice_OnItemHitKart(sub->driver, ItemTracker_GetTargetKart(self), alias, !!lastHit);
        Item_HitOffKeepTarget(self, &sub->target);
        Item_Stop(self);
        Item_React(self, ITEM_REACT_HIT_KART);
        return;
    case ITEMCOLL_BLOCKED:
        RaceVoice_OnItemBlocked(sub->driver, ItemTracker_GetTargetKart(self));
        Item_HitOffAndStop(self);
        Item_React(self, ITEM_REACT_BLOCKED);
        return;
    case ITEMCOLL_DEFLECTED:
        RaceVoice_OnItemDeflected(sub->driver, ItemTracker_GetTargetKart(self));
        ItemTracker_SetTrackPhase(self, 0);
        sub->timers[1] = 5;
        break;
    case ITEMCOLL_NO_HIT:
        ItemTracker_SetTrackPhase(self, 1);
        break;
    }
    if (sub->timers[1] == 0) {
        ItemTracker_SetTrackPhase(self, 1);
    }
    if ((int)self->hitState == ITEMHIT_HIT) {
        Item_HitOffAndStop(self);
        if ((int)self->hitSource == ITEMHIT_SRC_ITEM) {
            Item_React(self, ITEM_REACT_ITEM_HIT);
            return;
        }
        Item_React(self, ITEM_REACT_PUSHED);
        return;
    }
    if (Item_CheckWallCollision(self, &wallN, &wallPos) != 0) {
        self->position.x = wallPos.x;
        self->position.z = wallPos.z;
    }
    Item_AdvanceFallingDrop(self, 0.0f, 0, &groundY);
    s = sin(0.017453289f * (3.6e+02f * sub->phase));
    self->position.y = self->position.y - (1.8000000715255737 * s + 1.8000000715255737);
    if (self->position.y + self->velocity.y < 8.0f + groundY) {
        self->position.y = 8.0f + groundY;
        self->velocity.y = 0.0f;
    }
    sub->phase += 0.01f;
    if (1.0f <= sub->phase) {
        sub->phase = 0.0f;
    }
    s = sin(0.017453289f * (3.6e+02f * sub->phase));
    self->position.y = self->position.y + (1.8000000715255737 * s + 1.8000000715255737);
    if (ItemHitRegistry_RemoveEntry(self, sub->timers[0], 0)) {
        Item_HitOffAndStop(self);
        Item_Dispose(self);
    }
}

typedef float Mtx44[4][4];

extern void Item_BikuriHako_Fly(ItemObject *self, BobItemWork *sub);
#include "game/Mtx_TransposeToMtx44.h"
#include "game/DrawEffectSpawn.h"
#include "game/ItemSpriteInline.h"
extern void SpawnRisingTextAndBurst(struct DrawEffect *);
extern void DebrisArray_Update(struct DrawEffect *);
#ifndef __MWERKS__ /* this unit passes the position as the address of its own copy (SoundMgr_PlaySE_Positional.c) */
#define SoundMgr_PlaySE_Positional SoundMgr_PlaySE_Positional_ByAddress
#endif
extern void SoundMgr_PlaySE_Positional(int se, Vec *pos, int flag);


void Item_Tick_BikuriHako(ItemObject *self)
{
    BobItemWork *sub = (BobItemWork *)self->work;
    Mtx44 inv;
    Mtx44 m;
    Vec pos;
    Vec rot;
    Vec se0;
    Vec p;
    Vec se1;
    Vec se4;
    DrawEffect *e;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        SpriteSlot_InitNonLoop(&self->sprite, 0x90);
        SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 3, 0.0f);
        SpriteSlot_SetScale(&self->sprite, -1.0f);
        SpriteSlot_SetJointVisibilityByName(&self->sprite, "item_hahen_null_joint", JOBJ_HIDDEN, 1);
        Item_StartActiveWithPriority(self, 2);
        self->subStep = 0;
    case ITEM_STATE_ACTIVE:
        switch (self->step) {
        case ITEM_STEP_SETUP:
            switch (self->subStep) {
            case 0:
                Item_ShowFadingIn(self);
                self->subStep++;
            case 1:
                GabyouItem_BuildLocalTransformFromHandJoint(8.0f, 0.0f, 0.5f, self, 1);
                Item_HideDuringCoinJump(self, sub->driver);
                switch (sub->launch) {
                case 1:
                    Item_Throw(self, &sub->launch, 1.0f, 0.0f, 0);
                    break;
                case 2:
                    Item_Discard(self, &sub->launch);
                    break;
                }
                break;
            }
            break;
        case ITEM_STEP_RUN:
            Item_BikuriHako_Fly(self, sub);
            break;
        }
        break;
    case ITEM_STATE_REACT:
        switch (self->mode) {
        case ITEM_REACT_HIT_KART:
            Mtx_TransposeToMtx44(m, KartDriver_GetKartRootMtx(sub->target));
            switch (self->step) {
            case ITEM_STEP_SETUP:
                Mtx44_Inverse_GaussJordan(inv, m);
                p = self->position;
                Mtx44_TransformVec3(&sub->anchor, inv, &p);
                sub->phase = 0.0f;
                self->step++;
            case ITEM_STEP_RUN:
                ItemHit_Dispatch(self, 0, &self->position, sub->target);
                if (sub->target->effectsEnabled != 0) {
                    e = DrawEffect_SpawnDirect(SpawnRisingTextAndBurst);
                    Vec3_Copy(&e->pos, &self->position);
                } else {
                    e = DrawEffect_SpawnDirect(DebrisArray_Update);
                    Vec3_Copy(&e->pos, &self->position);
                    Vec3_Copy(&e->vel, &self->velocity);
                }
                se0 = self->position;
                SoundMgr_PlaySE_Positional(0xCE, &se0, 0);
                Item_Finish(self);
                break;
            }
            break;
        case ITEM_REACT_BLOCKED:
            e = DrawEffect_SpawnDirect(DebrisArray_Update);
            Vec3_Copy(&e->pos, &self->position);
            Vec3_Copy(&e->vel, &self->velocity);
            se1 = self->position;
            SoundMgr_PlaySE_Positional(0xBB, &se1, 0);
            Item_Finish(self);
            break;
        case ITEM_REACT_ITEM_HIT:
            e = DrawEffect_SpawnDirect(DebrisArray_Update);
            Vec3_Copy(&e->pos, &self->position);
            Vec3_Copy(&e->vel, &self->velocity);
            se4 = self->position;
            SoundMgr_PlaySE_Positional(0xBB, &se4, 0);
            Item_Finish(self);
            break;
        case ITEM_REACT_PUSHED:
            Item_BikuriHako_OrbitBack(self, sub);
            break;
        case ITEM_REACT_TIMEOUT:
            Item_BikuriHako_Fade(self, sub);
            break;
        }
        break;
    case ITEM_STATE_DONE:
        Item_Dispose(self);
        return;
    }
    Item_Move(self);
    Item_PlaceSpriteVia(self, &pos, &rot);
    ItemObject_TickTimers(sub->timers);
}
