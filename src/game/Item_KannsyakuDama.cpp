/* 0x80108484..0x801092B0: the firecracker item (ITEM_KANNSYAKU_DAMA,
 * it_c_11_kansyakudama.dat). */
#include "game/DrawEffectCallbacks.h"
#include "game/DegToRad.h"
#include "game/SoundIds.h"
#include "game/voice/RaceVoice.h"
#include "game/ItemMotionInline.h"
#include "game/ItemReactInline.h"
#include "game/ItemOrbitInline.h"
#include "game/types/HSD_JObj.h"
#include "game/types/DrawEffect.h"
#include "game/Item.h"
#include "game/GameIds.h"
#include "game/types/ItemObject.h"
#include "game/ItemTimer.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/Vec.h"
#include "game/types/ItemBendParam.h"
#include "game/types/SpriteSlot.h"
#include "game/JointByName.h"
#include "game/KartItem.h"
#include "game/ItemTracker.h"
#include "game/MathLib.h"

#include "game/ItemObjectManager.h"
#include "game/ItemAlias.h"
#include "game/ItemFinish.h"
#include "game/ItemStateInline.h"
#include "game/ItemHitInline.h"
#include "game/DrawEffectSpawn.h"
#include "game/SoundMgr_SE.h"
#include "game/ItemSpriteInline.h"
#include "game/DrawEffectItemFx.h"
#include "game/ItemTicks.h"
#include "game/ItemHitVoice.h"

/* The kannsyaku dama (ITEM_KANNSYAKU_DAMA, it_c_11_kansyakudama.dat):
 * firecracker balls. The held item (Item_Tick_KannsyakuDama) shows over the
 * kart's item-set effect; used (ITEM_LAUNCH_RELEASE), it splits into five
 * pieces (Item_KannsyakuDama_PieceTick, variant 0..4), each thrown from the
 * kart's hand joint (KARTJOINT_HAND) with its own bend
 * (g_kannsyakuDamaPieceBends), falling and steering by
 * ItemObject::HomingScanAndSteer. A piece that hits a kart or an item bursts
 * (Effect_Kansyakudama_Update); pushed, it circles the pusher; a fall or the
 * hit registry dropping it make it fall and fade. */
ItemBendParam g_kannsyakuDamaPieceBends[7] = {
    { DEG_TO_RAD(-7.0f), DEG_TO_RAD(12.0f), 0.0f },
    { DEG_TO_RAD(-8.5f), DEG_TO_RAD(8.0f), 0.0f },
    { DEG_TO_RAD(-10.0f), DEG_TO_RAD(4.0f), 0.0f },
    { DEG_TO_RAD(-4.0f), 0.0f, 0.0f },
    { -DEG_TO_RAD(1.0f), DEG_TO_RAD(-4.0f), 0.0f },
    { DEG_TO_RAD(-5.5f), DEG_TO_RAD(-8.0f), 0.0f },
    { DEG_TO_RAD(-2.5f), DEG_TO_RAD(-12.0f), 0.0f }
};

/* The unit's initialised small data (.sdata 0x806CF3E0..0x806CF3E8). */
unsigned char g_kannsyakuDamaModelIndex[] = { /* by variant */
    ITEMMODEL_IT_C_11_KANSYAKU_AKA,      /* red */
    ITEMMODEL_IT_C_11_KANSYAKU_KI,       /* yellow */
    ITEMMODEL_IT_C_11_KANSYAKU_AO,       /* blue */
    ITEMMODEL_IT_C_11_KANSYAKU_ORENGE,
    ITEMMODEL_IT_C_11_KANSYAKU_MIDORI,   /* green */
    ITEMMODEL_IT_C_11_KANSYAKU_MURASAKI, /* purple */
    0
};

/* Defined below. */
static void Item_KannsyakuDama_OrbitBack(ItemObject *self, ItemWorkCommon *work);
static void Item_KannsyakuDama_TetherToKart(ItemObject *self, ItemWorkCommon *work);
static void Item_KannsyakuDama_Fall(ItemObject *self, ItemWorkCommon *work);
void Item_KannsyakuDama_PieceFlight(ItemObject *self, ItemWorkCommon *work);
static void Item_KannsyakuDama_Burst(ItemObject *self, ItemWorkCommon *work);
void Item_KannsyakuDama_PieceTick(ItemObject *self);

/* Thrown: breaks up into five pieces. */
static inline void SpawnPieces(ItemWorkCommon *work) {
    for (int i = 0; i < 5; i++) {
        ItemObject *piece = ItemObject_AllocFromPool(Item_KannsyakuDama_PieceTick);
        if (piece) {
            piece->variant = (signed char)i;
            piece->common.SetAliasFrom(*work);
            piece->common.SetUserFrom(*work);
            Vec3_Copy(&piece->common.dir, &work->dir);
        }
    }
}

/* The firecracker bag in the hand: when used it throws five firecrackers
 * (Item_KannsyakuDama_PieceTick, variants 0..4) and is gone. */
void Item_Tick_KannsyakuDama(ItemObject *self) {
    ItemWorkCommon *work = &self->common;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->sprite.Init(ITEMMODEL_IT_C_11_KANSYAKUDAMA);
        self->sprite.SetMatrixSourceEnabled(1);
        self->sprite.HideJoint("kansaku_motion_80f_purple_joint");
        self->BeginFadeIn();
        self->sprite.SetAnim(1);
        self->sprite.SetSpeed(0.0f);
        work->child = ItemObject_AllocItemSetEffect();
        if (work->child) {
            work->child->variant = 1;
        }
        self->SetState(ITEM_STATE_ACTIVE);
    case ITEM_STATE_ACTIVE:
        self->HoldOnItemSetHand(work->child, ITEMHOLD_FADE_IN, -0.5f, 0.0f, 0.8f);
        if (work->child) {
            self->sprite.SetAnim(1, work->child->sprite.frame);
        }
        self->HideInFirstPerson(work->driver);
        if (work->launch) {
            self->sprite.animated = 1;
            if (work->launch == ITEM_LAUNCH_RELEASE) {
                SpawnPieces(work);
            }
            Item_FreeAndClear(&work->child);
            work->launch = 0;
            self->sprite.animated = 0;
            self->FreeToPool();
            return;
        }
        break;
    }
    self->sprite.SetTransform(self->position, self->rotation, self->scale);
    Timers_Tick(work->timers);
}

/* Frees the item; the first of the set also gives its budget back. */
static inline void Vanish(ItemObject *self) {
    if (self->variant == 0) {
        self->DecrementCategoryBudget();
    }
    self->FreeToPool();
}

/* One firecracker: flies and homes; a kart or item hit or a push make it
 * pop, a fall or a time-out make it fall and fade. */
void Item_KannsyakuDama_PieceTick(ItemObject *self) {
    ItemWorkCommon *work = &self->common;
    int cb;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->kind = ITEM_KANNSYAKU_DAMA;
        self->sprite.Init(g_kannsyakuDamaModelIndex[self->variant]);
        work->active = 1;
        self->StartActiveWithPriority(ITEMPRI_LIGHT);
    case ITEM_STATE_ACTIVE:
        Item_KannsyakuDama_PieceFlight(self, work);
        break;
    case ITEM_STATE_REACT:
        switch (cb = self->mode) {
        case ITEM_REACT_HIT_KART:
            Item_KannsyakuDama_Burst(self, work);
            break;
        case ITEM_REACT_TETHER:
            Item_KannsyakuDama_TetherToKart(self, work);
            break;
        case ITEM_REACT_ITEM_HIT:
            Item_KannsyakuDama_Burst(self, work);
            break;
        case ITEM_REACT_PUSHED:
            Item_KannsyakuDama_OrbitBack(self, work);
            break;
        case ITEM_REACT_FELL:
            Item_KannsyakuDama_Fall(self, work);
            break;
        case ITEM_REACT_TIMEOUT:
            Item_KannsyakuDama_Fall(self, work);
            break;
        }
        break;
    case ITEM_STATE_DONE:
        Vanish(self);
        return;
    }
    self->Move();
    self->sprite.SetTransform(self->position, self->rotation, self->scale);
    Timers_Tick(work->timers);
}

/* Pops (Effect_Kansyakudama_Update, variant 1 on a kart) with
 * SE_KANSYAKUDAMA_POP and is gone. */
static void Item_KannsyakuDama_Burst(ItemObject *self, ItemWorkCommon *work) {
    SoundMgr_PlaySE_Positional(SE_KANSYAKUDAMA_POP, self->position);
    DrawEffect *burst = DrawEffect_SpawnDirect(Effect_Kansyakudama_Update);
    if (burst) {
        Vec3_Copy(&burst->pos, &self->position);
        burst->work.driver = work->target;
        if (self->mode == ITEM_REACT_HIT_KART) {
            burst->variant = 1;
        }
    }
    self->Finish();
}

/* Flies at its target near the ground, bouncing off walls, and turns into
 * the reaction its collision gives. */
void Item_KannsyakuDama_PieceFlight(ItemObject *self, ItemWorkCommon *work) {
    Vec normal;
    float groundY;
    int hit;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        self->NextStep();
    case ITEM_STEP_RUN:

        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            self->sprite.animated = 1;
            self->sprite.alpha = 1.0f;
            self->scale = 0.8f * work->driver->GetItemSizeFactor();
            work->driver->GetJointTranslation(KARTJOINT_HAND, &self->position);
            KartDriver_TransformWorldToLocalY0(&self->position, self->position, work->driver);
            Item_BendVelocityByGroundProbe(&self->velocity, self->position, Vec3_ToYaw(&work->dir), 5.0f,
                                           g_kannsyakuDamaPieceBends[self->variant].pitch);
            Vec2_RotateY(&self->velocity, &self->velocity, g_kannsyakuDamaPieceBends[self->variant].yaw);
            self->FaceVelocity();
            self->HitOnWithShadow();
            work->timers[0] = 900;
            self->AddHitEntry();
            work->timers[1] = 0;
            self->subStep++;
        case ITEM_TOSS_FLY:
            self->FallAndSteer();
            break;
        case ITEM_TOSS_LANDED:
            break;
        }

        self->EaseScale(2.0f);
        hit = self->CheckCollision();
        switch (hit) {
        case ITEMCOLL_HIT:
            self->SayHit(work->driver);
        case ITEMCOLL_BLOCKED:
            self->SayIfBlocked(work, hit);
        case ITEMCOLL_DEFLECTED:
            if (hit == ITEMCOLL_DEFLECTED) {
                self->SayDeflected(work->driver);
            }
            if (self->subStep == ITEM_TOSS_FLY && hit == ITEMCOLL_DEFLECTED) {
                work->homing = 0;
                Item_ComputeYawRelativeApproach(&self->velocity, ItemTracker_GetTargetKart(self),
                                                self->position, self->velocity);
                ItemTracker_SetTrackPhase(self, 0);
                work->timers[1] = 5;
                break;
            }
            self->StrikeAndEnd(hit, &work->target);
            Item_ComputeBiasedTargetPos(&self->position, self->position, work->target);
            self->Stop();
            self->React(ITEM_REACT_HIT_KART);
            return;
        case ITEMCOLL_HELD:
            self->TetherToKart(work);
            return;
        case ITEMCOLL_NO_HIT:
            ItemTracker_SetTrackPhase(self, 1);
            break;
        }

        self->BackOnTrackAfter(work->timers[1]);
        if (self->hitState == ITEMHIT_HIT) {
            self->HitOff();
            self->ReactToHitStopping();
            return;
        }
        if (self->subStep == ITEM_TOSS_FLY) {
            if (self->CheckWallCollision(&normal)) {
                Item_BounceOffWall(0.2f, 0.0f, self, normal, 0, HITFX_NONE);
                self->FaceVelocity();
            }
            if (ItemObject_GetGroundTypeAt(self->position, &groundY, &normal)) {
                if (self->position.y < 1.5f * self->scale + groundY) {
                    self->position.y = 1.5f * self->scale + groundY;
                    float pitch = Item_ProbeForwardGroundPitch(self->position, self->rotation.y, 1.0f,
                                                               1.5f * self->scale);
                    Vec3_Set(&normal, 0.0f, 1.0f, 0.0f);
                    Vec2_RotateX(&normal, &normal, pitch);
                    Vec2_RotateY(&normal, &normal, self->rotation.y);
                    Vec3_ReflectKeepLength(&self->velocity, self->velocity, normal);
                    Vec3_Scale(0.5f, &self->velocity, &self->velocity);
                    if (Vec3_Magnitude(&self->velocity) < 1.0f) {
                        self->Stop();
                        self->subStep = ITEM_TOSS_LANDED;
                    }
                }
            } else {
                self->HitOffAndReact(ITEM_REACT_FELL);
                return;
            }
        }
        if (self->RemoveHitEntry(work->timers[0])) {
            self->HitOff();
            Vanish(self);
        }
    }
}

/* Off the course or out of time: falls (not on a time-out) and fades. */
static void Item_KannsyakuDama_Fall(ItemObject *self, ItemWorkCommon *work) {
    switch (self->step) {
    case ITEM_STEP_SETUP:
        self->SetFadeDelay(&work->timers[0]);
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    if (work->timers[0] == 0) {
        if (self->FadeStep(0.05f)) {
            self->Finish();
            return;
        }
    }
    self->FallUnlessTimeout(-0.1f);
    self->EaseScale(2.0f);
}

static void Item_KannsyakuDama_TetherToKart(ItemObject *self, ItemWorkCommon *work) {
    self->ReturnToOwner(&work->tether, &work->tetherScale, 0.0f, 0.0f);
}

/* Pushed by a kart (ITEM_REACT_PUSHED): circles it for 30 frames. */
static void Item_KannsyakuDama_OrbitBack(ItemObject *self, ItemWorkCommon *work) {
    self->OrbitHitter(&work->anchor, &work->timers[0], 2.0f, 0.0f, 0.0f);
}
