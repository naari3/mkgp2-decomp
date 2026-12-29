/* 0x801046C4..0x80105CC4: the laughing bag item (ITEM_WARAI_BUKURO,
 * it_j_01_waraibukuro.dat). */
#include "game/DrawEffectCallbacks.h"
#include "game/DegToRad.h"
#include "game/SoundIds.h"
#include "game/voice/RaceVoice.h"
#include "game/ItemLaunchInline.h"
#include "game/ItemOrbitInline.h"
#include "game/ItemSpriteAnim.h"
#include "game/ItemReactInline.h"
#include "game/ItemMotionInline.h"
#include "game/DrawEffectFreeInline.h"
#include "game/JointByName.h"
#include "game/Item.h"
#include "game/MathLib.h"
#include "game/GameIds.h"
#include "game/types/ItemObject.h"
#include "game/ItemTimer.h"
#include "game/types/StickyItemWork.h"
#include "game/ItemEffectBusPrivate.h"
#include "game/types/Vec.h"
#include "game/speed_curves.h"
#include "game/DrawEffectAccess.h"
#include "game/ItemTracker.h"
#include "game/ItemObjectManager.h"
#include "game/clGame.h"

#include "game/VfxLaugh.h"
#include "game/types/SpriteSlot.h"
#include "game/SoundMgr_SE.h"
#include "game/ItemFinish.h"
#include "game/ItemStateInline.h"
#include "game/types/math_fns.h"
#include "game/ItemAlias.h"
#include "game/ItemHitInline.h"
#include "game/ItemDispose.h"
#include "game/ItemSpriteInline.h"
#include "game/ItemTicks.h"
#include "game/ItemHitVoice.h"
#include "game/AngleTurnInline.h"
#include "game/KartJointPosition.h"
#include "game/KartPosition.h"
#include "game/Lerp.h"

/* The animations of the laughing bag's model. */
enum WaraiAnim {
    WARAIANIM_IDLE = 0,
    WARAIANIM_THROWN = 1,
    WARAIANIM_LAUGH = 2,
    WARAIANIM_LAUGH_LOUD = 3,
    WARAIANIM_CLING = 4
};


/* The laughing bag (ITEM_WARAI_BUKURO, it_j_01_waraibukuro.dat). Held until
 * used, then thrown and flying for 300 frames (Item_WaraiBukuro_HeldThrown).
 * A kart it hits gets it stuck above it, swinging and laughing
 * (Effect_WaraiLine_Update), for 480 frames (660 with longLife;
 * Item_WaraiBukuro_ClingToKart); an item striking that kart knocks it off. A
 * blocking kart, an item, a wall, a fall or the end of its time make it
 * settle on the ground and fade; pushed, it circles the pusher. */

/* Scale keyframes of the two laugh-bag animations (.data, ahead of the
 * jump tables of the functions below). */
struct WaraiBukuroScaleKeys {
    float t[9];
    float v[9];
};
WaraiBukuroScaleKeys g_waraiBukuroScaleKeys[2] = {
    { { 680.0f, 692.0f, 701.0f, 712.0f, 724.0f, 737.0f, 744.0f, 760.0f, 770.0f }, { 0.85f, 1.2f, 0.87f, 1.2f, 0.88f, 1.2f, 0.87f, 1.2f, 0.85f } },
    { { 680.0f, 693.0f, 702.0f, 713.0f, 726.0f, 734.0f, 750.0f, 761.0f, 770.0f }, { 1.2f, 0.8f, 1.2f, 0.84f, 1.2f, 0.83f, 1.2f, 0.84f, 1.2f } }
};

/* Defined below. */
static void Item_WaraiBukuro_OrbitBack(ItemObject *self, StickyItemWork *w);
static void Item_WaraiBukuro_TetherToKart(ItemObject *self, StickyItemWork *w);
void Item_WaraiBukuro_ClingToKart(ItemObject *self, StickyItemWork *w);
void Item_WaraiBukuro_SettleOnGround(ItemObject *self, StickyItemWork *w);
void Item_WaraiBukuro_HeldThrown(ItemObject *self, StickyItemWork *w);

/* The laughing bag's tick: held and thrown, then its reaction (clings to a
 * kart it hits, circles back when pushed, else settles on the ground);
 * moves it, scales its chain joint from the key table while animation 1
 * plays, and keeps its laughing effect at the effect joint. */
void Item_Tick_WaraiBukuro(ItemObject *self) {
    StickyItemWork *w = (StickyItemWork *)self->work;
    float x;
    float t1;
    unsigned char vis;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->sprite.Init(ITEMMODEL_IT_J_01_WARAIBUKURO);
        self->sprite.flags = SPRITE_OWN_ANIM;
        self->StartActiveWithPriority(2);
    case ITEM_STATE_ACTIVE:
        Item_WaraiBukuro_HeldThrown(self, w);
        break;
    case ITEM_STATE_REACT:
        switch (self->mode) {
        case ITEM_REACT_HIT_KART:
            Item_WaraiBukuro_ClingToKart(self, w);
            break;
        case ITEM_REACT_BLOCKED:
            Item_WaraiBukuro_SettleOnGround(self, w);
            break;
        case ITEM_REACT_TETHER:
            Item_WaraiBukuro_TetherToKart(self, w);
            break;
        case ITEM_REACT_ITEM_HIT:
            Item_WaraiBukuro_SettleOnGround(self, w);
            break;
        case ITEM_REACT_PUSHED:
            Item_WaraiBukuro_OrbitBack(self, w);
            break;
        case ITEM_REACT_WALL:
            Item_WaraiBukuro_SettleOnGround(self, w);
            break;
        case ITEM_REACT_FELL:
            Item_WaraiBukuro_SettleOnGround(self, w);
            break;
        case ITEM_REACT_TIMEOUT:
            Item_WaraiBukuro_SettleOnGround(self, w);
            break;
        }
        break;
    case ITEM_STATE_DONE:
        self->Dispose();
        return;
    }
    self->Move();
    self->sprite.SetTransform(self->position, self->rotation, self->scale);
    float scale[3] = { 1.0f, 1.0f, 1.0f };
    if (self->sprite.anim == WARAIANIM_THROWN) {
        x = 680.0f + self->sprite.frame;
        for (int i = 0; i < 2; i++) {
            WaraiBukuroScaleKeys *key = &g_waraiBukuroScaleKeys[i];
            float *out = &scale[i];
            for (int j = 0; j < 8; j++) {
                float t0 = key->t[j];
                float v0 = key->v[j];
                t1 = key->t[j + 1];
                float v1 = key->v[j + 1];
                if (t0 <= x && x <= t1) {
                    *out = (x - t0) * ((v1 - v0) / (t1 - t0)) + v0;
                }
            }
        }
    }
    self->sprite.SetJointScaleByName("item_chn6_joint", scale[0], scale[1], scale[2]);
    self->sprite.TickAnim();
    if (w->fx != 0) {
        Vec jp;
        JointByName_GetWorldPosition(&jp, &self->sprite, "item_warai_effect_joint");
        if (self->sprite.anim == WARAIANIM_LAUGH || self->sprite.anim == WARAIANIM_LAUGH_LOUD) {
            vis = self->sprite.animated;
        } else {
            vis = 0;
        }
        w->fx->WaraiLine_FollowItem(jp, vis, self->scale, self->sprite.alpha);
    }
    ItemObject_TickTimers(w->timers);
}

/* In the hand until thrown or discarded; then it homes along the ground
 * (speed 17 at 50cc, else 22) for up to 300 frames and reacts to a kart,
 * a block, an item, a push, a wall or a fall. */
void Item_WaraiBukuro_HeldThrown(ItemObject *self, StickyItemWork *w) {
    Vec n;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        self->NextStep();
    case ITEM_STEP_HELD:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            self->sprite.SetMatrixSourceEnabled(1);
            self->StartSpriteAnim(WARAIANIM_IDLE);
            self->BeginFadeIn();
            self->subStep++;
        case ITEM_STEP_RUN:
            Item_BuildLocalTransformFromHandJoint(0.0f, DEG_TO_RAD(165.0f), 0.56f, self, ITEMHOLD_FADE_IN);
            self->HideInFirstPerson(w->driver);
            switch (w->launch) {
            case ITEM_LAUNCH_RELEASE:
                self->Throw(&w->launch, 5.0f, 0.0f, &w->offset);
                break;
            case ITEM_LAUNCH_DISCARD:
                self->Discard(&w->launch);
                break;
            default:
                KartDriver_GetJointPosition(&w->offset, w->driver, KARTJOINT_HAND);
                break;
            }
            break;
        }
        break;
    case ITEM_STEP_THROWN:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            self->HitOnWithShadow();
            ItemObject_GetGroundTypeAt(self->position, &w->groundY);
            w->groundY = self->position.y - w->groundY;
            w->timers[0] = 300;
            w->timers[1] = 0;
            self->StartSpriteAnim(WARAIANIM_THROWN);
            self->subStep++;
        case ITEM_STEP_RUN:
            break;
        }
        self->AccelForClass(17.0f, 22.0f);
        RaceVoice_OnItemMove(&self->position);
        self->HomingScanAndSteer(&self->rotation.y, 0);
        self->EaseScale(1.0f);
        switch (self->CheckCollision()) {
        case ITEMCOLL_HIT:
            Item_SayHit(self, w->driver);
            self->DispatchHit(0, &self->position, 0);
            self->HitOffKeepTarget(&w->target);
            self->React(ITEM_REACT_HIT_KART);
            return;
        case ITEMCOLL_BLOCKED:
            Item_SayBlocked(self, w->driver);
            self->HitOffKeepTarget(&w->target);
            self->PopUp(0.2f);
            self->React(ITEM_REACT_BLOCKED);
            return;
        case ITEMCOLL_DEFLECTED:
            Item_SayDeflected(self, w->driver);
            w->homing = 0;
            Item_ComputeYawRelativeApproach(&self->velocity, ItemTracker_GetTargetKart(self), self->position,
                                            self->velocity);
            self->FlyFreeFor(&w->timers[1], 5);
            break;
        case ITEMCOLL_HELD:
            self->ReportHitKeepTarget(&w->driver, &w->target);
            self->React(ITEM_REACT_TETHER);
            return;
        case ITEMCOLL_NO_HIT:
            ItemTracker_SetTrackPhase(self, 1);
            break;
        }
        self->BackOnTrackAfter(w->timers[1]);
        if (self->hitState == ITEMHIT_HIT) {
            self->HitOff();
            if (self->hitSource == ITEMHIT_SRC_ITEM) {
                self->KnockUp(0.2f);
                SoundMgr_PlaySE_Positional(SE_ITEM_HIT, self->position);
                self->StartSpriteAnim(WARAIANIM_IDLE);
                self->React(ITEM_REACT_ITEM_HIT);
                return;
            }
            self->React(ITEM_REACT_PUSHED);
            return;
        }
        if (self->CheckWallCollision(&n)) {
            self->HitOff();
            Item_BounceOffWall(0.2f, 2.0f, self, n, SE_ITEM_HIT, HITFX_MEDIUM);
            self->React(ITEM_REACT_WALL);
            return;
        }
        if (!Item_AdvanceProjectileSimple(7.0f, 1.0f, self, &w->groundY)) {
            self->HitOffAndReact(ITEM_REACT_FELL);
            return;
        }
        self->TimeOut(w->timers[0]);
        break;
    }
}

/* Bounce-off/settle motion of a dropped item. Bound to a kart it keeps its
 * offset and falls; free it settles on the ground. It fades out after 10
 * frames (at once after ITEM_REACT_TIMEOUT) and spins by kind. */
void Item_WaraiBukuro_SettleOnGround(ItemObject *self, StickyItemWork *w) {
    switch (self->step) {
    case ITEM_STEP_SETUP:
        ItemObject_GetGroundTypeAt(self->position, &w->groundY);
        self->BeginFallFade(&w->timers[0]);
        if (w->target != 0) {
            Vec kartPos;
            Mtx44_GetTranslation_RowMajor(&kartPos, w->target->GetKartRootMtx());
            Vec3_Subtract_DestFirst(&w->offset, &self->position, &kartPos);
            Vec3_Copy(&w->vel, &self->velocity);
            self->Stop();
        }
        self->StartSpriteAnim(WARAIANIM_IDLE);
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }

    if (w->timers[0] == 0) {
        if (self->FadeStep(0.05f)) {
            self->Finish();
            return;
        }
    }
    if (w->target == 0) {
        float groundY;
        self->FallUnlessTimeout(-0.1f);
        if (ItemObject_GetGroundTypeAt(self->position, &groundY)) {
            self->position.y += groundY - w->groundY;
            w->groundY = groundY;
        }
    } else {
        Vec kartPos;
        w->vel.y += -0.1f;
        Vec3_Add_DestFirst(&w->offset, &w->offset, &w->vel);
        Mtx44_GetTranslation_RowMajor(&kartPos, w->target->GetKartRootMtx());
        Vec3_Add_DestFirst(&self->position, &kartPos, &w->offset);
    }
    switch (self->mode) {
    case ITEM_REACT_BLOCKED:
        Angle_TurnBackBy(self->rotation.x, 10.0f);
        break;
    case ITEM_REACT_ITEM_HIT:
        Angle_TurnBackBy(self->rotation.x, 10.0f);
        break;
    case ITEM_REACT_WALL:
        Angle_TurnBackBy(self->rotation.x, 10.0f);
        break;
    case ITEM_REACT_FELL:
        Angle_TurnBy(self->rotation.x, 10.0f);
        break;
    }
}

static float LerpF(float a, float b, float t) {
    b = t * b;
    t = 1.0f - t;
    t = a * t + b;
    return t;
}

/* The sub steps of the laughing bag on the kart it hit (0 is
 * ITEM_STEP_SETUP). */
enum WaraiClingSubStep {
    WARAI_SLIDE_HOME = 1, /* round to (0, 12, 15) in kart space */
    WARAI_SWAY = 2
};

/* What the bag laughs at this frame. */
enum WaraiLaugh { LAUGH_NONE, LAUGH_RANK_LOST, LAUGH_BONK };

/* On the kart it hit: slides round to (0, 12, 15) in kart space, then sways
 * there laughing (SE_WARAI_BUKURO_LAUGH or _2, faster swings while the kart
 * loses a place or bonks) for 480 frames (660 for the long one), and fades
 * out. An item that strikes the kart knocks it off; it then falls away and
 * fades after 10 frames. */
void Item_WaraiBukuro_ClingToKart(ItemObject *self, StickyItemWork *w) {
    Vec home = { 0.0f, 12.0f, 15.0f };
    float m[4][4];
    float inv[4][4];
    Vec root;
    Vec rot;
    Vec fw;
    unsigned long long flags;
    float y0;
    float t;
    float startMag;
    float mag;

    KartDriver_ReadMatrix(m, w->target);
    Mtx44_GetTranslation_ColMajor(&root, m);
    int boost = 0;
    ItemEffectBus *bus = w->target->itemBus;
    if (bus->HasFlag(ITEMFX_ITEM_STRUCK)) {
        boost = 1;
    }
    flags = bus->mask;
    int laugh = LAUGH_NONE;
    if (flags & ITEMFX_RANK_LOST) {
        laugh = LAUGH_RANK_LOST;
    }
    if (flags & ITEMFX_BONK) {
        laugh = LAUGH_BONK;
    }
    switch (self->step) {
    case ITEM_STEP_SETUP:
        self->StopNoShadow();
        w->fx = DrawEffect_SpawnDirect(Effect_WaraiLine_Update);
        w->timers[1] = 10;
        self->NextStep();
    case ITEM_STEP_RUN:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            self->StartSpriteAnim(WARAIANIM_CLING);
            Vec3_Set(&self->rotation, 0.0f, 0.0f, 0.0f);
            Mtx44_Inverse_GaussJordan(inv, m);
            Mtx44_TransformVec3(&w->offset, inv, self->position);
            w->angle = 0.0f;
            w->amplitude = DEG_TO_RAD(45.0f);
            w->t = 0.0f;
            y0 = Vec3_ToYaw(&w->offset);
            w->rate = (1.0f / Math_FAbs(Vec3_ToYaw(&home) - y0)) / DEG_TO_RAD(10.0f);
            if (0.03f < w->rate) {
                w->rate = 0.03f;
            }
            if (w->longLife) {
                w->timers[0] = 660;
            } else {
                w->timers[0] = 480;
            }
            self->subStep++;
        case WARAI_SLIDE_HOME:
            t = w->t;
            w->offset.y = Blend(w->offset.y, home.y, t);
            startMag = Vec3_HorizontalMagnitude(&w->offset);
            t = w->t;
            mag = startMag * (1.0f - t) + t * Vec3_HorizontalMagnitude(&home);
            if (startMag) {
                Vec3_ScaleXZ(&w->offset, &w->offset, (1.0f / startMag) * mag);
            } else {
                Vec3_Set(&w->offset, 0.0f, w->offset.y, mag);
            }
            y0 = Vec3_ToYaw(&w->offset);
            t = w->t;
            Vec2_RotateY(&w->offset, &w->offset, -y0 + LerpF(y0, Vec3_ToYaw(&home), t));
            w->t += w->rate;
            if (1.0f < w->t) {
                Vec3_Copy(&w->offset, &home);
                self->subStep++;
            }
            break;
        case WARAI_SWAY:
            switch (laugh) {
            case LAUGH_RANK_LOST:
                if (self->sprite.anim != WARAIANIM_LAUGH_LOUD) {
                    self->sprite.SetAnim(WARAIANIM_LAUGH);
                    SoundMgr_PlaySE_Positional(SE_WARAI_BUKURO_LAUGH, self->position);
                }
                break;
            case LAUGH_BONK:
                self->sprite.SetAnim(WARAIANIM_LAUGH_LOUD);
                SoundMgr_PlaySE_Positional(SE_WARAI_BUKURO_LAUGH_2, self->position);
                break;
            }
            break;
        }
        if (w->timers[0] == 0) {
            if (self->FadeStep(0.05f)) {
                self->sprite.animated = 0;
                DrawEffect_FreeAndClear(&w->fx);
                self->SetState(ITEM_STATE_DONE);
                return;
            }
        }
        switch (self->sprite.anim) {
        case WARAIANIM_CLING:
            if (DEG_TO_RAD(45.0f) < w->amplitude) {
                Angle_TurnBackBy(w->amplitude, 1.0f);
            }
            break;
        case WARAIANIM_LAUGH:
            if (DEG_TO_RAD(45.0f) < w->amplitude) {
                Angle_TurnBackBy(w->amplitude, 1.0f);
            }
            if (self->sprite.state == SPRITE_ANIM_WRAP) {
                self->sprite.SetAnim(WARAIANIM_CLING);
            }
            break;
        case WARAIANIM_LAUGH_LOUD:
            if (w->amplitude < DEG_TO_RAD(75.0f)) {
                Angle_TurnBy(w->amplitude, 2.0f);
            }
            if (self->sprite.state == SPRITE_ANIM_WRAP) {
                self->sprite.SetAnim(WARAIANIM_CLING);
            }
            break;
        }
        switch (self->sprite.anim) {
        case WARAIANIM_IDLE:
            Angle_TurnBy(w->angle, 2.0f);
            break;
        case WARAIANIM_LAUGH:
            Angle_TurnBy(w->angle, 2.0f);
            break;
        case WARAIANIM_LAUGH_LOUD:
            Angle_TurnBy(w->angle, 4.5f);
            break;
        }
        Vec2_RotateY(&rot, &w->offset, w->amplitude * sinf(w->angle));
        rot.y += 4.0f * Math_FAbs(cosf(w->angle)) + -4.0f;
        Mtx44_TransformVec3(&self->position, m, rot);
        Vec3_Set(&fw, 0.0f, 0.0f, -10.0f);
        Mtx44_TransformVec3(&fw, m, fw);
        self->rotation.y = Vec3_HorizontalYawTo(&self->position, &fw);
        if (boost && w->timers[1] == 0) {
            Vec3_Subtract_DestFirst(&w->offset, &self->position, &root);
            self->NextStep();
            return;
        }
        break;
    case ITEM_CLING_KNOCKED_OFF:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            w->timers[0] = 10;
            Vec3_Set(&w->vel, 0.0f, 2.0f, -1.0f);
            Vec2_RotateY(&w->vel, &w->vel, self->rotation.y);
            self->sprite.SetAnim(WARAIANIM_IDLE);
            self->sprite.SetSpeed(0.0f);
            self->subStep++;
        case ITEM_STEP_RUN:
            break;
        }
        if (w->timers[0] == 0) {
            if (self->FadeStep(0.05f)) {
                self->sprite.animated = 0;
                DrawEffect_FreeAndClear(&w->fx);
                self->SetState(ITEM_STATE_DONE);
                return;
            }
        }
        w->vel.y += -0.1f;
        Vec3_Add_DestFirst(&w->offset, &w->offset, &w->vel);
        Vec3_Add_DestFirst(&self->position, &root, &w->offset);
        Angle_TurnBackBy(self->rotation.x, 10.0f);
        break;
    }
    self->EaseScale(0.8f * w->target->GetItemSizeFactor());
    self->HideInFirstPerson(w->target);
}

/* ITEMCOLL_HELD (ItemObject::CheckCollision never returns it): shrinks into
 * the target's teresa joint (KARTJOINT_TERESA); the target gets the item. */
static void Item_WaraiBukuro_TetherToKart(ItemObject *self, StickyItemWork *w) {
    self->ReturnToOwnerAnim(&w->tether, &w->tetherScale, 0, DEG_TO_RAD(5.0f), DEG_TO_RAD(5.0f));
}

/* Pushed by a kart (ITEM_REACT_PUSHED): circles it for 30 frames. */
static void Item_WaraiBukuro_OrbitBack(ItemObject *self, StickyItemWork *w) {
    switch (self->step) {
    case ITEM_STEP_SETUP:
        self->BeginOrbitHitter(&w->offset);
        w->timers[0] = 30;
        self->StartSpriteAnim(WARAIANIM_IDLE);
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    self->EaseScale(1.0f);
    self->OrbitThenFinish(&w->offset, w->timers[0], DEG_TO_RAD(15.0f), DEG_TO_RAD(15.0f));
}
