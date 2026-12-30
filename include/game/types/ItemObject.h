#ifndef GAME_TYPES_ITEMOBJECT_H
#define GAME_TYPES_ITEMOBJECT_H

#include "game/types/PakkunFlowerWork.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/ItemLaunch.h"
#include "game/types/SpriteSlot.h"
#include "game/types/Vec.h"

struct PakkunFlowerReturnState {
    unsigned char state;
    unsigned char step;
};

/* An item object: one entry of g_itemObjectManager (0x100 entries of 0x1EC
 * bytes, handed out by ItemObject_AllocFromPool). The tick callback runs it
 * through the states in `state` / `step`; everything a kind needs beyond the
 * common header lives in `work`, whose layout each kind defines itself. */
typedef struct ItemObject ItemObject;
/* ItemObject::hitPriority: when two items meet, the lower one is pushed
 * away, or both when they are equal (ItemObjectManager's pair test). */
enum ItemHitPriority {
    ITEMPRI_NONE = 0,    /* left out of the pair test */
    ITEMPRI_FRAGILE = 1, /* explosions; two of them pass through each other */
    ITEMPRI_LIGHT = 2,
    ITEMPRI_MEDIUM = 3,
    ITEMPRI_HEAVY = 4,   /* not moved by an ITEMPRI_KART item, which it stops */
    ITEMPRI_KART = 5     /* the tornado: tested against the others as a kart is */
};

/* ItemObject::hitState. ItemObjectManager's pair test skips an item whose
 * state is OFF, and marks both items of a hit HIT for that frame; the item
 * code arms it (ACTIVE) once the item is out. */
enum ItemHitState {
    ITEMHIT_OFF = 0,
    ITEMHIT_ACTIVE = 1,
    ITEMHIT_HIT = 2
};

/* ItemObject::hitSource: what the ItemObjectManager pair tests found the
 * item hit. */
enum ItemHitSource {
    ITEMHIT_SRC_ITEM = 1, /* another item */
    ITEMHIT_SRC_KART = 2  /* a kart's collision cone (CheckKartCollision) */
};

struct KartDriver;
struct ItemObject {
    /* 0x000 */ signed char inUse;
    /* 0x001 */ unsigned char pad_001[0x3];
    /* 0x004 */ void (*tick)(ItemObject *self);
    /* 0x008 */ int kind;  /* ItemId */
    /* 0x00C */ int released;
    /* 0x010 */ int variant;  /* which look or which of a set (each item's own enum), or ItemOrigin */
    /* 0x014 */ SpriteSlot sprite;
    /* 0x078 */ void (*draw)(void *arg);  /* replaces SpriteSlot::RegisterDraw */
    /* 0x07C */ void *drawArg;  /* passed to draw instead of &sprite */
    /* 0x080 */ unsigned char pad_080[0xC];
    /* 0x08C */ signed char hitPriority;  /* ItemHitPriority */
    /* 0x08D */ signed char hitState;  /* ITEMHIT_* */
    /* 0x08E */ char hitSource;  /* ItemHitSource */
    /* 0x08F */ unsigned char pad_08F[0x1];
    /* 0x090 */ Vec hitImpulse;
    /* 0x09C */ ItemObject *hitBy;
    /* 0x0A0 */ Vec position;
    /* 0x0AC */ Vec rotation;
    /* 0x0B8 */ Vec velocity;
    /* 0x0C4 */ float scale;
    /* 0x0C8 */ signed char state;  /* ITEM_STATE_* */
    /* 0x0C9 */ signed char step;  /* ITEM_STEP_* within the state (some items count further) */
    /* 0x0CA */ signed char subStep;
    /* 0x0CB */ signed char mode;  /* ItemReaction in ITEM_STATE_REACT; a subStep's own ItemStepPhase elsewhere */
    /* 0x0CC */ Vec center;  /* collision / culling sphere */
    /* 0x0D8 */ float radius;
    /* 0x0DC */ signed char visible;  /* set by the manager each frame */
    /* 0x0DD */ unsigned char pad_0DD[0x3];
    /* 0x0E0 */ void (*postTick)(ItemObject *self);
    /* 0x0E4 */ ItemObject *parent;  /* item that spawned and drives this one */
    /* 0x0E8 */ unsigned char pad_0E8[0x4];
    /* 0x0EC */ union {
        unsigned char work[0x100];
        ItemWorkCommon common;
        PakkunFlowerWork pakkunFlower;
        struct PakkunFlowerReturnState flowerReturn;  /* hand part of the pakkun flower, ITEM_PAKKUN_FLOWER_HIT */
        struct {
            unsigned char pad_00[0x20];
            float radiusScale;  /* scales both ends of the kart collision cone */
        } kartCollision;
    };
    void CheckKartCollision(ItemObject *item);
    void CheckPairCollision(ItemObject *b);
    float HomingSteerAngle(const Vec *origin, float currentYaw, int scanEnabled);
    void LogHit(int ownerSlot);
    float GetGain();
    void SetVelocityAlongGround(const Vec *origin, float yaw);
    ItemObject *FindStuckOnTarget(KartDriver *target);
    void FadeIn(float rate);
    void ClampLaunchPosition(struct KartDriver *kart, Vec position, float matrix[4][4], float inverse[4][4]);
    float ProbeForward();
    float ProbeLateral();
    void EaseScale(float scalar);
    int CheckWallCollision(Vec *outNormal = 0, Vec *outHitPosition = 0);
    void HomingScanAndSteer(float *yaw, int scanEnabled);
    int AdvanceFallingDrop(float clearance, int *landed, float *outGroundY);
    void AccelClampVelocity(float maxSpeed, float increment);
    int OrbitAnchorKart(Vec *off, unsigned int keep, float spinX, float spinY);
    void PrepareHitRebound(Vec *offset, Vec *oldVelocity, unsigned int *slideTimer);
    void HoldInHand(Vec offset, Vec rotation, int mode, float baseScale);
    void HoldInHandEuler(Vec offset, Vec euler, int mode, float scale);
    void HoldOnItemSetHand(ItemObject *attachment, int mode, float height, float yaw, float scale);
    int AdvanceTrackedHomingState(Vec *velocity, float step);
    int AdvanceProjectileGravity(float *height, float targetHeight, float heightStep, float gravity);
    void PropagateHitToAllDrivers(KartDriver *excluded);
    void PropagateHitToDriversInRadius(KartDriver *excluded);
    void SpawnGroundExplosionAndFX();
    void KnockOffStuckOnTarget(KartDriver *target);
    void DecrementCategoryBudget();
    int CheckCollision();
    int IsContactActive();
    void DispatchHit(signed char kind, Vec *pos, KartDriver *kart);
    void GetCenter(Vec &itemPos);
    void MoveToKartFront(KartDriver *target, Vec &out);
    KartDriver *GetContactKart();
    int AddHitEntry();
    unsigned char RemoveHitEntry(int unused, int *outTotal = 0);
    void ApplyEffectToTarget(KartDriver *target, int collision);
    void FreeToPool();

    /* The steps the item ticks share, inline in the headers named. */
    /* game/ItemDispose.h */
    void Dispose();
    /* game/ItemFinish.h */
    void Finish();
    bool FadeStep(float step);
    void FadeOut(float step);
    void Discard(signed char *launch);
    /* game/ItemLeaveInline.h */
    template <class Work> void LeaveItem(int id, const Work &work);
    template <class Work> void LeaveHit(int id, const Work &work);
    template <class Work> void LeaveMovingHit(int id, const Work &work);
    /* game/ItemHitInline.h */
    void HitOn();
    void HitOff();
    void HitOnWithShadow();
    template <class Work> void BeginSlide(Work *&work);
    void HitOffAndStop();
    void HitOffAndReact(int mode);
    void StopAndReact(int reaction);
    void TimeOutChase(unsigned int &timer);
    void TimeOut(unsigned int &timer);
    void ChaseKart(float cap50, float cap); /* game/ItemChaseInline.h */
    void TurnWithLean();
    void SayHit(struct KartDriver *&driver, bool lying = false);
    void SayBlocked(struct KartDriver *&driver);
    template <class Work> void SayIfBlocked(Work *&work, int hit);
    void SayDeflected(struct KartDriver *&driver);
    void SayHeld(struct KartDriver *&driver);
    void HitOrBlocked(struct KartDriver *&driver, int hit, Vec *at);
    void HitOrBlockedHere(struct KartDriver *&driver, int hit);
    template <class Work> void HitKart(Work *&work);
    template <class Work> void EndKartHit(Work *&work, int hit);
    template <class Work> void HitIfDirect(Work *&work);
    template <class Work> void SayBlockedHitOff(Work *&work);
    template <class Work> void TetherToKart(Work *&work);
    template <class Work> void StopRolling(Work *&work, int reaction);
    void ReactToHit();
    void ReactToHitStopping();
    void HitOffKeepTarget(struct KartDriver **target);
    void ReportHitKeepTarget(struct KartDriver **driver, struct KartDriver **target);
    void EndHit(struct KartDriver **target, unsigned char *directHit, int hit);
    void StrikeAndEnd(int hit, struct KartDriver **target, signed char kind = 0, Vec *pos = 0);
    /* game/ItemKartHoldInline.h */
    void HoldToKart(ItemWorkCommon *work, Vec *root);
    void MoveWithKart(ItemWorkCommon *work, Vec *root);
    /* game/ItemLaunchInline.h */
    void DetachAndLaunch(float distance, float bend, const Vec *origin);
    void LetGo(signed char *launch);
    void Throw(signed char *launch, float distance, float bend, const Vec *origin);
    void ThrowOrDiscard(signed char *launch, float distance, float bend);
    void Launch(float distance, float bend, Vec &origin);
    /* game/ItemMotionInline.h */
    void Stop();
    void Move();
    void ApplyHitImpulse();
    void Bounce(float up, float keep);
    void SlowAndThrowUp(float keep, float up);
    void PopUp(float keep);
    void FaceVelocity();
    void FaceVelocityOffTrack();
    void FlyFreeFor(unsigned int *timer, unsigned int frames);
    void BackOnTrackAfter(unsigned int timer);
    void KnockUp(float keep);
    void AccelForClass(float cap50, float cap);
    void RollOn();
    void RunOn();
    void FallAndSteer();
    void BeginTracking();
    void FollowGround(float &ground, float &last);
    void RideGround(float &ground, float &last);
    void GetMatrix44(float (*out)[4]);
    void PositionFromMatrix();
    /* game/ItemPlaceInline.h */
    void Place(float (*work)[4]);
    void PlaceScaled(float (*mtx)[4], float (*work)[4]);
    void Stretch(float (*mtx)[4], float (*work)[4], const float *stretch);
    void PlaceTurned(float (*work)[4], float pitch, float yaw);
    /* game/ItemOrbitInline.h */
    void StopNoShadow();
    void BeginOrbitHitter(Vec *anchor);
    void BeginOrbitHitterFor(Vec *anchor, unsigned int *timer, unsigned int frames);
    void BeginReturnToOwner(float *tether, float *tetherScale);
    /* game/ItemReactInline.h */
    void OrbitThenFinish(Vec *anchor, unsigned int keep, float spinX, float spinY);
    void PullBackThenFinish(float *tether, float tetherScale, float spinX, float spinY);
    void OrbitHitter(Vec *anchor, unsigned int *timer, float scale, float spinX, float spinY);
    void ReturnToOwner(float *tether, float *tetherScale, float spinX, float spinY);
    void ReturnToOwnerAnim(float *tether, float *tetherScale, int anim, float spinX, float spinY);
    void ReturnToOwnerAnimFirst(float *tether, float *tetherScale, int anim, float spinX, float spinY);
    void ReturnToOwnerStopAnim(float *tether, float *tetherScale, int anim, float spinX, float spinY);
    void DropAndFade(float *height, float scale, float targetHeight);
    /* game/ItemSpriteAnim.h */
    void StartSpriteAnim(int anim);
    void ShowOnHand(int anim);
    void StartAnimAfter(int anim);
    /* game/ItemSpriteInline.h */
    void BeginFadeIn();
    void ShowFadingIn();
    void ShowTransparent();
    void HideInFirstPerson(struct KartDriver *kart);
    void HoldOnHandJoint(struct KartDriver *&kart, float height, float yaw, float scale);
    /* game/ItemStateInline.h */
    void SetState(int state);
    void React(int mode);
    void ReactToKart(int hit);
    void SetFadeDelay(unsigned int *timer);
    void BeginFallFade(unsigned int *timer);
    void FallUnlessTimeout(float gravity);
    void NextStep();
    void SetSubStep(int subStep);
    void NextSubStep();
    void SetStep(int step);
    void StartActive();
    void StartActiveWithPriority(int priority);
};

/* ItemObject::state, as every item's tick dispatches it: 0 binds the sprite
 * and moves to 1; 1 runs the item's own behaviour (held, thrown, placed);
 * 2 runs the reaction that `mode` selects, set by the hit handlers; 3 is
 * set with sprite.animated = 0 when the item is finished, and is not ticked. */
enum ItemState {
    ITEM_STATE_SPAWN = 0,
    ITEM_STATE_ACTIVE = 1,
    ITEM_STATE_REACT = 2,
    ITEM_STATE_DONE = 3
};

/* ItemObject::CheckCollision's result (Item.cpp): how the item met a kart this
 * frame. 4 is handled by many items (they tether to the kart) but
 * ItemObject::CheckCollision never returns it. */
enum ItemCollisionResult {
    ITEMCOLL_NONE = 0,
    ITEMCOLL_HIT = 1,       /* hit the kart; the hit is reported */
    ITEMCOLL_BLOCKED = 2,   /* the kart is protected (or has finished) */
    ITEMCOLL_DEFLECTED = 3, /* ITEMFX_HANSYA_SHIELD: the item glances off */
    ITEMCOLL_HELD = 4,
    ITEMCOLL_NO_HIT = 5     /* contact without a kart, or ITEMFX_REIKONKA */
};

/* ItemObject::mode in ITEM_STATE_REACT: what the item reacts to, set with
 * ItemObject::React by the item's own active tick. The same value means the same
 * cause in every item; what each item does then is its own. */
enum ItemReaction {
    ITEM_REACT_HIT_KART = 0, /* ITEMCOLL_HIT, often ITEMCOLL_BLOCKED too */
    ITEM_REACT_BLOCKED = 1,  /* ITEMCOLL_BLOCKED */
    ITEM_REACT_UNUSED = 2,   /* nothing sets it */
    ITEM_REACT_TETHER = 3,   /* ITEMCOLL_HELD, so never: the item would shrink into the kart, which gets it (*_TetherToKart) */
    ITEM_REACT_ITEM_HIT = 4, /* hit by another item (ITEMHIT_SRC_ITEM) */
    ITEM_REACT_TIMEOUT = 5,  /* the item's life timer ran out */
    ITEM_REACT_PUSHED = 6,   /* pushed by a kart (ITEMHIT_SRC_KART); orbits back (*_OrbitBack) */
    ITEM_REACT_WALL = 7,     /* hit a wall with no bounces left */
    ITEM_REACT_LANDED = 8,   /* a dropped item came to rest on the ground */
    ITEM_REACT_FELL = 9      /* left the ground (no floor below) */
};

/* ItemObject::variant of the items that can also start without a hand: the
 * shells, the pie, the washtub and the Boo. */
enum ItemOrigin {
    ITEMORIGIN_HAND,
    ITEMORIGIN_LOOSE /* put straight on the road, already full size */
};

/* How the functions that put an item in its driver's hand bring it in. */
enum ItemHoldMode {
    ITEMHOLD_AS_IS = 0,
    ITEMHOLD_FADE_IN = 1,
    ITEMHOLD_GROW = 2 /* HoldInHand only: to full size over ten frames */
};

/* The first two values of an item's step and subStep: most item ticks open
 * with `switch (step)` where the first case sets the item up and advances
 * (falling through), and the second only waits for the code after it. */
enum ItemStepPhase {
    ITEM_STEP_SETUP = 0,
    ITEM_STEP_RUN = 1
};

/* The first steps of a held item's active state: in the kart's hand
 * (until work->launch says thrown or dropped), then let go. Steps after
 * these are the item's own. */
enum ItemHeldStep {
    ITEM_STEP_HELD = 1,
    ITEM_STEP_THROWN = 2
};

/* The same two for the items whose tick holds them from step 0 on (the
 * bag, the surprise box, the mask, the mouse bomb, the rabbit ears, the
 * shrinking potion and the obstruction frame). */
enum ItemHandStep {
    ITEM_STEP_IN_HAND = 0,
    ITEM_STEP_LET_GO = 1
};

/* The steps of an item bouncing off the kart it hit (ItemObject::PrepareHitRebound
 * at step 0): it slides off along the hit, then fades out. */
enum ItemReboundStep {
    ITEM_REBOUND_SLIDE = 1,
    ITEM_REBOUND_FADE = 2
};

/* The sub steps of an item left on the course: it slides on for 10 frames
 * (timers[2]), then does its own thing there. */
enum ItemDroppedSubStep {
    ITEM_DROPPED_SLIDE = 1,
    ITEM_DROPPED_SETTLED = 2
};

/* The sub steps of a thrown item that plays its start animation before it
 * runs at its target (falling off or the time-out end it only then). */
enum ItemChaseSubStep {
    ITEM_CHASE_WIND_UP = 1,
    ITEM_CHASE_RUN = 2
};

/* The sub steps of a thrown item that lies where it lands until its hit
 * registry entry (900 frames) runs out. */
enum ItemTossSubStep {
    ITEM_TOSS_FLY = 1,
    ITEM_TOSS_LANDED = 2
};

/* The step after ITEM_STEP_RUN of an item riding the kart it hit: an item
 * striking that kart (ITEMFX_ITEM_STRUCK) knocks it off, and it falls away
 * and fades. */
enum ItemClingStep {
    ITEM_CLING_KNOCKED_OFF = 2
};

#endif /* GAME_TYPES_ITEMOBJECT_H */
