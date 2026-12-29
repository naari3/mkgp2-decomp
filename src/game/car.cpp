/* car.cpp: clCarObject, one kart of a race. The functions stand in reverse:
 * the unit is built with -inline deferred, which generates them from the last
 * to the first, so the image has them the other way round
 * (docs/thread_tips.md, "car.cpp: the source runs backwards"). */
#include "game/DegToRad.h"
#include "game/Kmh.h"
#include "game/SoundIds.h"
#include "game/Clamp.h"
#include "game/car.h"
#include "game/types/Matrix44.h"
#include "game/types/math_fns.h"
#include "game/types/RaceContextSlot.h"
#include "game/types/clCamera.h"
#include <list>
#include <vector>
#include "game/WarpDashMgr.h"
#include "game/GameIds.h"
#include "game/types/Vec.h"

#include "game/KartMovement.h"
#include "game/types/ItemSelect.h"
#include "game/types/KartDriver.h"
#include "game/ItemEffectBusPrivate.h"
#include "game/types/WarpAutoRun.h"
#include "game/types/KartVisual.h"
#include "game/types/clCarObject.h"
#include "game/voice/RaceVoice.h"
#include "game/types/KartAudioChannel.h"
#include "game/types/Vec3c.h"
#include "game/types/clEffectSpeed.h"
#include "game/types/clEffectSteering.h"
#include "game/types/KartBoost.h"
#include "game/types/clPlayCamera.h"
#include "game/InputCmd.h"
extern "C++" {
#include <memory>
}
#include "game/types/CollisionObject.h"
#include "game/types/clItemBoxResponder.h"
#include "game/types/clHitReaction.h"
#include "game/types/ScopedTimer.h"
#include "game/MathInline.h"
#include "game/types/clShadow.h"
#include "game/types/ItemObject.h"
#include "game/types/teSingleton.h"
#include "game/WrapInRange.h"
#include "game/types/CarDamageActions.h"
#include "game/KartItem.h"
#include "game/ItemAlias.h"
#include "game/RankLog.h"
#include "game/types/size_t.h"
#include "game/types/operator_new.h"
#include "game/Scene3D.h"
#include "game/TransitionEffect.h"
#include "game/CoinSystem.h"
#include "game/Debug.h"
#include "game/clGame.h"
#include "game/KartParamSets.h"
#include "game/cmd.h"
#include "game/InputMgr.h"
#include "game/ItemTracker.h"
#include "game/Mtx4x4_TransposeTo4x3.h"
#include "game/StrPcbDevice.h"
#include "game/types/clShadowManager.h"
#include "game/Tachometer.h"
#include "libc/string.h"
#include "sysdolphin/baselib/tobj.h"
#include "sysdolphin/baselib/fobj.h"
#include "sysdolphin/baselib/random.h"
#include "game/clObjCollChecker.h"
#include "game/types/clObjCollChecker.h"
#include "game/clGameMain.h"
#include "game/clEzTop.h"
#include "game/speed_curves.h"
extern "C" {
/* .sbss in declaration order (C++; C would lay them out backwards) */
float g_boostBlendLevel;
float g_boostBlendScale;
int g_carObjectCount;
class clCollPlayer;
extern "C++" { template <> clCollPlayer *teSingleton<clCollPlayer>::ms_instance; }
int g_overtakeVoiceIndex;
signed char g_overtakeVoiceIndexInit;
clCarObject *g_playerCarObject; /* the kart constructed last (its debug overlay is the one shown) */
class clScreenEffect;
/* teSingleton<clRankLog>::ms_instance: the first unit that reads it in link
 * order holds it, behind its own globals (see thread_tips, singleton
 * pointers) */
class clRankLog;
/* The two lines for overtaking a kart, played in turn. */
int g_overtakeVoices[2] = { CHARAVOICE_OVERTAKE_1, CHARAVOICE_OVERTAKE_2 };

/* The kart's second item lane (clCarObject +0x50). */
struct ItemSecondaryLane {
    clCarObject *owner;          /* 0x0 */
    unsigned char active;        /* 0x4 */
    int itemId;                  /* 0x8: the item effect running on this lane, -1 for none */
    float blend;                 /* 0xc */
    int Handle(int itemId);
    void Confirm();
    inline void Clear();
    inline ItemSecondaryLane(clCarObject *o, unsigned char act);
    unsigned char IsReflectLane() const;
    void TickTimeout();
};
/* An entry of the item effect table (ItemEffectTable::Apply) to start: the
 * item id it is filed under, -1 for none, and how long it lasts. */
struct ItemEffectCall {
    int itemId;
    int duration;
};

/* What became of an item that struck the kart (ItemStateBlock::TryStart,
 * ItemEffectTable::Apply). */
enum ItemApplyResult {
    ITEMAPPLY_STARTED = 0,
    ITEMAPPLY_NOT_HERE = 1, /* not in these tables (TryStart: go on to the next), or handed on as another item */
    ITEMAPPLY_NO_HIT = 2    /* the kart is held, guarded or immune, or the item only boosted it */
};

/* The kart's item state: the running item category effect (ItemEffect_*). */
struct ItemStateBlock {
    clCarObject *owner;
    std::auto_ptr<CarDamageActions> damage;  /* 0x4 */
    int curItemId;              /* 0x8 */
    ItemEffectCall effect;        /* 0xc */
    int TryStart(int itemId, ItemObject *source);
    int TryStartByCategory(int itemId, ItemObject *source);
    void Explosion(int idx, const ItemObject *source);
    void Trap(int idx, ItemObject *source);
    void Projectile(int idx, ItemObject *source);
    inline void ClearActive();
    inline void CancelCurItem();
    inline int UpdateCurItem();
    inline ItemStateBlock(clCarObject *o);
};

struct InputManager;
#include "sysdolphin/baselib/mtx.h"

/* The items that still take effect while a tibikko gusuri or gunya gummi
 * effect runs (ItemSecondaryLane::Handle); 0-terminated, 13 checked. */
short g_itemsUsableUnderTibikkoGunya[14] = {
    ITEM_STAR, ITEM_SPECIAL_COIN_M, ITEM_SPECIAL_COIN_L, ITEM_CAKE, ITEM_NIKU,
    ITEM_NINNIKU, ITEM_MELON, ITEM_GENKI_KINOKO, ITEM_OISII_BANANA, ITEM_FAIRY,
    ITEM_MONSTER_ESA, ITEM_EIYO_DRINK, ITEM_MAME_DRINK, 0
};

/* The item tables CarObject's item state block looks an item up in (by id,
 * ItemTable_Find); effect goes to ItemStateBlock::effect. */
struct ExplosionItem {
    int id;                            /* 0x0 */
    ItemEffectCall effect;        /* 0x4 */
};

struct TornadoItem {
    int id;
    ItemEffectCall effect;
};

struct BossGrabItem {
    int id;                            /* 0x0 */
    int duration;                      /* 0x4: CarDamageActions::BossGrab's */
    ItemEffectCall effect;        /* 0x8 */
};

/* What ItemEffectLane::Tick found. */
enum ItemLaneState {
    LANE_EMPTY,
    LANE_RUNNING,
    LANE_ENDED /* its timer ran out in this frame */
};

struct ItemEffectLane {
    int itemId;                        /* +0x00 (table+0x28) */
    int timer;                         /* +0x04: frames left */
    const struct ItemEffectDesc *desc; /* +0x08 */
    ItemObject *itemObj;                     /* +0x0c: the item object that caused it, or 0 */
    int mode;                          /* +0x10 */
    float blend;                       /* +0x14 */
    unsigned char HasItem() const { return itemId >= 0; }
    inline void Reset();
    inline void Clear(clCarObject *owner, clEffectSteering *steering, clEffectSpeed *speed);
    inline void Start(clCarObject *owner, unsigned char kind, clEffectSteering *steering,
                      clEffectSpeed *speedEffect, const ItemEffectDesc *desc, int itemId,
                      ItemObject *itemObj, int duration, float intensity);
    inline int Tick(); /* returns an ItemLaneState */
    inline void ApplyEffects(clCarObject *owner, clEffectSteering *steering,
                             clEffectSpeed *speed, unsigned char kind, int isPrimary);
    inline void Resume(clCarObject *owner, clEffectSteering *steering,
                       clEffectSpeed *speed, unsigned char kind);
};

/* The kart's item effects (clCarObject +0x4c): two effect lanes, the
 * steering and speed effects they drive. */
struct ItemEffectTable {
    clCarObject *owner;                /* 0x0 */
    clEffectSteering *steering;   /* 0x4 */
    clEffectSpeed *speed;      /* 0x8 */
    unsigned char laneKindC;           /* 0xc: the kart is a human player's */
    float intensity10;                 /* 0x10 */
    int hitGuardFrames;                /* 0x14: counts down; no item hits the kart while it is above 0 */
    int effectItemId;                  /* 0x18: the item whose effect runs, -1 once both lanes end */
    int wheelWobbleFrames;             /* 0x1c: ITEMFX_DEKATIBI_TIYA: every 21 frames the wheels grow or shrink at random */
    float squashPhase;                 /* 0x20: flag 1<<44: 0..1 over 120 frames, squashes the kart model */
    float landingSeTimer;              /* 0x24: flag 1<<49: seconds since the last landing boost SE */
    ItemEffectLane lanes[2];           /* 0x28 */
    int Apply(int itemId, ItemObject *itemObj, int duration);
    int SelectAndDispatch(int itemId, ItemObject *itemObj, int duration);
    int OnHit(const ItemEffectDesc *desc, int itemId, ItemObject *itemObj, int duration);
    void TickLanes();
    void TickStatus();
    int ApplyTableEffect(int itemId, ItemObject *itemObj, int duration);
    inline void Clear();
    inline ItemEffectTable(clCarObject *o);
    int GetEffectItemId() const { return effectItemId; }
    /* 1 while no item hits the kart. */
    unsigned char IsHitGuarded() const { return hitGuardFrames > 0; }
    /* The first lane's running effect, 0 when it runs none. */
    int GetEventMode() const {
        if (lanes[0].HasItem() == 1) {
            return lanes[0].mode;
        }
        return 0;
    }
};

/* item effect bus with the u64 flag word exposed (flags @ +0x10) */

/* 7-entry x 0x18 item remap descriptor table (.rodata sItemRemapTable) */
struct ItemRemapEntry {
    int type;                          /* 0x0 */
    int itemId;                        /* 0x4 */
    int count;                         /* 0x8 */
    int values[3];                     /* 0xc */
};

/* vtable slot 13 (offset 0x34) dispatch fn used by
 * ItemEffectTable::SelectAndDispatch */
typedef int (*EffectDispatchFn)(void *obj, void *args, int mode);

/* 58-entry x 0x64 item effect descriptor table (.rodata sItemEffectDescs) */
struct ItemEffectDesc;

/* per-desc apply hook at +0x50, invoked by ItemEffectLane::Start
 * (isPrimary=1) and TickLanes__15ItemEffectTableFv (isPrimary=0) */
typedef void (*ItemEffectApplyFn)(const ItemEffectDesc *desc, clCarObject *owner,
                                  void *steering, void *speedEffect, ItemObject *itemObj,
                                  unsigned char kind, int isPrimary);

/* ItemEffectDesc::steerKind: the clEffectSteering::InitFor* call a lane
 * makes. */
enum ItemSteerKind {
    ITEMSTEER_NONE = 0,
    ITEMSTEER_LOCK = 1,
    ITEMSTEER_VIBRATE = 2,
    ITEMSTEER_VIBRATE_UNTIMED = 3,
    ITEMSTEER_VISCOSITY_UNIFORM = 4,
    ITEMSTEER_VISCOSITY = 5,
    ITEMSTEER_SPLIT = 6,
    ITEMSTEER_SHAKE = 7,
    ITEMSTEER_SCALE = 8,
    ITEMSTEER_DELAY = 9
};
/* ItemEffectDesc::speedKind: the EffectSpeed call. */
enum ItemSpeedKind { ITEMSPEED_NONE = 0, ITEMSPEED_SPEED = 1, ITEMSPEED_GRIP = 2 };
/* ItemEffectDesc::camKind: the screen effect started on the player's kart. */
enum ItemCamKind { ITEMCAM_NONE = 0, ITEMCAM_FADE = 1, ITEMCAM_FLASH = 2, ITEMCAM_SPIN = 3 };
/* ItemEffectDesc::impactKind. */
enum ItemImpactKind { ITEMIMPACT_NONE = 0, ITEMIMPACT_STOP = 1 /* the kart stops dead and takes the impact */ };

struct ItemEffectDesc {
    int laneIdx;                       /* 0x0 */
    int itemId;                        /* 0x4 */
    unsigned char slowsKart;           /* 0x8: 1: shake the wheel, speed x0.35 and a hop */
    char pad_0x9[0x3];
    int hitGuardFrames;                /* 0xc: frames the kart takes no further hits after this one */
    int defaultDuration;                    /* 0x10 */
    unsigned char bySide;              /* 0x14: 1: the lane mode (1/2) and sign follow the side the item is on */
    char pad_0x15[0x3];
    int steerKind;                     /* 0x18: ItemSteerKind, the wheel effect */
    float steerDuration;               /* 0x1c: seconds */
    float steerScale;                  /* 0x20: the effect's value, times the lane's blend
                                        * (SCALE takes it as is, SPLIT and DELAY as their count) */
    float steerArg1;                   /* 0x24: the Init function's further arguments, in order */
    float steerArg2;                   /* 0x28 */
    float steerArg3;                   /* 0x2c */
    float steerArg4;                   /* 0x30 */
    int speedKind;                     /* 0x34: ItemSpeedKind */
    float speedSeconds;                /* 0x38 */
    float speedValue;                  /* 0x3c */
    int camKind;                       /* 0x40: ItemCamKind */
    float camDuration;                 /* 0x44: the screen effect's length */
    int impactKind;                    /* 0x48: ItemImpactKind */
    char pad_0x4c[0x4];
    ItemEffectApplyFn onApply;         /* 0x50 */
    char pad_0x54[0x10];
};

/* trap effect table entry (stride 0x18, sTrapItems) */
struct TrapFxEntry {
    int id;               /* 0x0 */
    float velocityScale;  /* 0x4: the kart's velocity, scaled for CarDamageActions::TryArmSlip */
    float slipScale;      /* 0x8: the slip yaw rate's factor */
    int timer;            /* 0xc: CarDamageActions::TryArmSlip's */
    ItemEffectCall effect;        /* 0x10 */
};

/* projectile effect table entry (stride 0x14, sProjectileItems) */
struct ProjFxEntry {
    int id;               /* 0x0 */
    float velocityScale;  /* 0x4: the push, scaled for CarDamageActions::TryArmImpact */
    int timer;            /* 0x8: CarDamageActions::TryArmImpact's */
    ItemEffectCall effect;        /* 0xc */
};

struct KartDriver;

struct clCarObject;
/* defined further down in this unit */
int ItemEffectDesc_OnApply_KlaxonJump(const ItemEffectDesc *desc, clCarObject *owner, void *steering, void *speedEffect, ItemObject *itemObj, unsigned char kind, unsigned char isPrimary);
int ItemEffectDesc_OnApply_Dossun(const ItemEffectDesc *desc, clCarObject *owner, void *steering, void *speedEffect, ItemObject *itemObj, unsigned char kind, unsigned char isPrimary);
int ItemEffectDesc_OnApply_MushroomBoost(const ItemEffectDesc *desc, clCarObject *owner, void *steering, void *speedEffect, ItemObject *itemObj, unsigned char kind, unsigned char isPrimary);

/* .rodata 0x802EBA18..0x802EDB20 is owned by this TU: the tables are
 * file-local, so functions that touch two or more of them address them off
 * one section anchor (lis/addi rBase, then addi rX, rBase, off), as
 * ItemStateBlock::TryStartByCategory does. */
static const float sBoostVisualBlend[8] = {
    0.625f, 5.0f / 9.0f, 0.1f, 0.0325f, 1.25f, 5.0f / 9.0f, 0.2f, 0.065f
};
/* Initial values of the half-extent / centre vectors in
 * RunCollisionSweep__12clCollPlayerFv (kart A, then kart B). They are four
 * separate objects: the function addresses them from the pooled .rodata
 * base. */
static const Vec sSweepHalfExtentA = { 0.0f, 0.0f, 0.0f };
static const Vec sSweepCentreA = { 0.0f, 0.0f, 0.0f };
static const Vec sSweepHalfExtentB = { 0.0f, 0.0f, 0.0f };
static const Vec sSweepCentreB = { 0.0f, 0.0f, 0.0f };
static const ItemRemapEntry sItemRemapTable[7] = {
    {1, ITEM_NAZO_NO_TAMAGO, 3, {ITEM_DASH_KINOKO, ITEM_TERESA, ITEM_BLACK_KOURA}},
    {0, ITEM_DOKU_KINOKO, 2, {279, ITEM_DASH_KINOKO, -1}},
    {0, ITEM_KINOKO_HAMMER, 3, {285, 281, 282}},
    {0, ITEM_MONSTER_HAMMER, 3, {285, 281, 282}},
    {0, ITEM_KINOKO_NO_KONA_HIT, 3, {285, 281, ITEM_DASH_KINOKO}},
    {0, ITEM_KINOKO_HAMMER, 3, {285, 281, ITEM_DASH_KINOKO}},
    {0, ITEM_KINOKO_NO_KONA, 3, {285, 281, ITEM_DASH_KINOKO}},
};
static const ItemEffectDesc sItemEffectDescs[58] = {
    {0, ITEM_TERESA, 1, {0, 0, 0}, 30, 480, 0, {0, 0, 0}, 4, 8.0f, 0.8f, 0.8f, 0.0f, 0.0f, 0.0f, 0, 0.0f, 0.0f, 0, 0.0f, 0, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, ITEM_HANDLE_KIN, 1, {0, 0, 0}, 30, 60, 0, {0, 0, 0}, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0.0f, 0.0f, 0, 0.0f, 0, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, ITEM_MEMAI_KIN, 1, {0, 0, 0}, 30, 60, 0, {0, 0, 0}, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0.0f, 0.0f, 0, 0.0f, 0, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, ITEM_GABYOU, 1, {0, 0, 0}, 30, 180, 1, {0, 0, 0}, 1, 3.0f, 1.0f / 3.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0.0f, 0.0f, 0, 0.0f, 0, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, ITEM_HARISENBON, 1, {0, 0, 0}, 30, 180, 1, {0, 0, 0}, 1, 3.0f, 1.0f / 3.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0.0f, 0.0f, 0, 0.0f, 0, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, ITEM_TARAI, 1, {0, 0, 0}, 10, 12, 0, {0, 0, 0}, 2, 1.0f, 1.0f, 0.05f, 0.0f, 0.0f, 0.0f, 0, 0.0f, 0.0f, 3, 0.0f, 0, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, ITEM_GOLD_TARAI, 1, {0, 0, 0}, 10, 12, 0, {0, 0, 0}, 2, 1.0f, 1.0f, 0.05f, 0.0f, 0.0f, 0.0f, 0, 0.0f, 0.0f, 3, 0.0f, 0, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, ITEM_GENKAKU_KINOKO, 1, {0, 0, 0}, 30, 300, 0, {0, 0, 0}, 7, 5.0f, 1.0f, 0.05f, 0.0f, 0.0f, 0.0f, 0, 0.0f, 0.0f, 1, 5.0f, 0, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, ITEM_ONBORO_HANDLE, 1, {0, 0, 0}, 30, 480, 0, {0, 0, 0}, 6, 8.0f, 3.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0.0f, 0.0f, 0, 0.0f, 0, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, ITEM_DEKATIBI_TIYA, 1, {0, 0, 0}, 30, 480, 0, {0, 0, 0}, 5, 8.0f, 1.0f, 0.0f, 1.0f, 0.01f, 0.0f, 0, 0.0f, 0.0f, 0, 0.0f, 0, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, ITEM_KAKUKAKU_TIYA, 1, {0, 0, 0}, 30, 480, 0, {0, 0, 0}, 2, 8.0f, 0.8f, 0.05f, 0.0f, 0.0f, 0.0f, 0, 0.0f, 0.0f, 0, 0.0f, 0, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, ITEM_PIE, 1, {0, 0, 0}, 30, 21, 0, {0, 0, 0}, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0.0f, 0.0f, 0, 0.0f, 0, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, ITEM_JUMP_FUUIN_MISILE, 1, {0, 0, 0}, 30, 300, 0, {0, 0, 0}, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0.0f, 0.0f, 0, 0.0f, 0, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, ITEM_BIKUURI_BALL_HIT, 1, {0, 0, 0}, 30, 180, 0, {0, 0, 0}, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0.0f, 0.0f, 2, 3.0f, 0, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, ITEM_ITEM_FUUIN_MISILE, 1, {0, 0, 0}, 30, 300, 0, {0, 0, 0}, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0.0f, 0.0f, 0, 0.0f, 0, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, ITEM_ENRAKU_HIT, 1, {0, 0, 0}, 30, 21, 0, {0, 0, 0}, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0.0f, 0.0f, 0, 0.0f, 0, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, ITEM_ENRAKU, 1, {0, 0, 0}, 30, 21, 0, {0, 0, 0}, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0.0f, 0.0f, 0, 0.0f, 0, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, ITEM_KANNSYAKU_DAMA, 1, {0, 0, 0}, 30, 60, 1, {0, 0, 0}, 2, 1.0f, 1.0f, 0.05f, 0.0f, 0.0f, 0.0f, 0, 0.0f, 0.0f, 0, 0.0f, 0, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, ITEM_NEBANEBA_OIL, 1, {0, 0, 0}, 30, 480, 0, {0, 0, 0}, 4, 8.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0.0f, 0.0f, 0, 0.0f, 0, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, ITEM_NEBANEBA_OIL_HIT, 1, {0, 0, 0}, 30, 480, 0, {0, 0, 0}, 4, 8.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0.0f, 0.0f, 0, 0.0f, 0, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, ITEM_AKIKAN, 1, {0, 0, 0}, 30, 600, 0, {0, 0, 0}, 2, 10.0f, 1.0f, 0.05f, 0.0f, 0.0f, 0.0f, 1, 10.0f, 0.5f, 0, 0.0f, 0, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, ITEM_YUKI_GUMO, 1, {0, 0, 0}, 30, 300, 0, {0, 0, 0}, 9, 5.0f, 16.0f, 0.0f, 0.0f, 0.0f, 0.0f, 2, 5.0f, 0.5f, 0, 0.0f, 0, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, ITEM_AMA_GUMO, 1, {0, 0, 0}, 30, 300, 0, {0, 0, 0}, 8, 5.0f, 0.75f, 0.0f, 0.0f, 0.0f, 0.0f, 2, 5.0f, 0.5f, 0, 0.0f, 0, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, ITEM_RAKUGAKI_PEN, 1, {0, 0, 0}, 30, 1800, 0, {0, 0, 0}, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0.0f, 0.0f, 0, 0.0f, 0, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, ITEM_ONARA, 1, {0, 0, 0}, 30, 600, 0, {0, 0, 0}, 2, 10.0f, 1.0f, 0.05f, 0.0f, 0.0f, 0.0f, 0, 0.0f, 0.0f, 0, 0.0f, 0, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, ITEM_ONARA_HIT, 1, {0, 0, 0}, 30, 600, 0, {0, 0, 0}, 2, 10.0f, 1.0f, 0.05f, 0.0f, 0.0f, 0.0f, 0, 0.0f, 0.0f, 0, 0.0f, 0, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, ITEM_RAI_UN, 1, {0, 0, 0}, 30, 480, 0, {0, 0, 0}, 2, 0.0f, 1.0f, 0.05f, 0.0f, 0.0f, 0.0f, 0, 0.0f, 0.0f, 0, 0.0f, 0, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, ITEM_ONCHI_SPEAKER, 1, {0, 0, 0}, 30, 480, 0, {0, 0, 0}, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0.0f, 0.0f, 0, 0.0f, 0, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, ITEM_HANAKUSO_BAKUDAN, 1, {0, 0, 0}, 30, 600, 0, {0, 0, 0}, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0.0f, 0.0f, 0, 0.0f, 0, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, ITEM_PAKKUN_FLOWER, 1, {0, 0, 0}, 30, 300, 0, {0, 0, 0}, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1, 5.0f, 0.8f, 0, 0.0f, 1, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, ITEM_PAKKUN_FLOWER_HIT, 1, {0, 0, 0}, 30, 300, 0, {0, 0, 0}, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1, 5.0f, 0.8f, 0, 0.0f, 1, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, ITEM_PUMP_HIT, 1, {0, 0, 0}, 30, 300, 0, {0, 0, 0}, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1, 5.0f, 0.8f, 0, 0.0f, 1, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, ITEM_BAGUBAGUTI, 1, {0, 0, 0}, 30, 300, 0, {0, 0, 0}, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1, 5.0f, 0.8f, 0, 0.0f, 0, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, ITEM_TIBIKKO_GUSURI, 1, {0, 0, 0}, 30, 480, 0, {0, 0, 0}, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1, 8.0f, 0.5f, 0, 0.0f, 0, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, ITEM_GUNYA_GUMMI, 1, {0, 0, 0}, 30, 480, 0, {0, 0, 0}, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1, 5.0f, 0.8f, 0, 0.0f, 0, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, ITEM_MAME_BLOCK, 1, {0, 0, 0}, 10, 12, 0, {0, 0, 0}, 2, 1.0f, 1.0f, 0.05f, 0.0f, 0.0f, 0.0f, 0, 0.0f, 0.0f, 3, 0.0f, 0, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, ITEM_BIKURI_HAKO, 1, {0, 0, 0}, 30, 600, 0, {0, 0, 0}, 2, 10.0f, 1.0f, 0.05f, 0.0f, 0.0f, 0.0f, 0, 0.0f, 0.0f, 0, 0.0f, 0, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, ITEM_UNIBO_HIT, 1, {0, 0, 0}, 30, 180, 1, {0, 0, 0}, 1, 3.0f, 1.0f / 3.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0.0f, 0.0f, 0, 0.0f, 0, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, ITEM_HIGE_MISSILE, 1, {0, 0, 0}, 30, 1800, 0, {0, 0, 0}, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0.0f, 0.0f, 0, 0.0f, 0, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, ITEM_DODEKA_ENPITU, 1, {0, 0, 0}, 30, 1800, 0, {0, 0, 0}, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0.0f, 0.0f, 0, 0.0f, 0, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, ITEM_KAMEN, 1, {0, 0, 0}, 30, 1800, 0, {0, 0, 0}, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0.0f, 0.0f, 0, 0.0f, 0, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, ITEM_OJAMA_FRAME, 1, {0, 0, 0}, 30, 1800, 0, {0, 0, 0}, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0.0f, 0.0f, 0, 0.0f, 0, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, ITEM_USA_MIMI, 1, {0, 0, 0}, 30, 600, 0, {0, 0, 0}, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0.0f, 0.0f, 0, 0.0f, 0, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, ITEM_KINOKO_HOU_2_HIT, 0, {0, 0, 0}, 30, 0, 0, {0, 0, 0}, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0.0f, 0.0f, 0, 0.0f, 0, {0, 0, 0, 0}, (ItemEffectApplyFn)ItemEffectDesc_OnApply_MushroomBoost, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, ITEM_DOSSUN, 0, {0, 0, 0}, 30, 0, 0, {0, 0, 0}, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0.0f, 0.0f, 0, 0.0f, 0, {0, 0, 0, 0}, (ItemEffectApplyFn)ItemEffectDesc_OnApply_Dossun, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {1, ITEM_KLAXON, 1, {0, 0, 0}, 30, 60, 0, {0, 0, 0}, 2, 1.0f, 1.0f, 0.05f, 0.0f, 0.0f, 0.0f, 0, 0.0f, 0.0f, 0, 0.0f, 0, {0, 0, 0, 0}, (ItemEffectApplyFn)ItemEffectDesc_OnApply_KlaxonJump, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {1, ITEM_CONGA, 1, {0, 0, 0}, 30, 60, 1, {0, 0, 0}, 3, 0.2f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0.0f, 0.0f, 0, 0.0f, 0, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {1, ITEM_HIGH_BEAM_HIT, 0, {0, 0, 0}, 1, 120, 0, {0, 0, 0}, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0.0f, 0.0f, 2, 2.0f, 0, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {1, 280, 0, {0, 0, 0}, 24, 6, 1, {0, 0, 0}, 3, 0.1f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0.0f, 0.0f, 0, 0.0f, 0, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, 278, 0, {0, 0, 0}, 30, 480, 0, {0, 0, 0}, 2, 8.0f, 1.0f, 0.01f, 0.0f, 0.0f, 0.0f, 0, 0.0f, 0.0f, 0, 0.0f, 0, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, 281, 0, {0, 0, 0}, 30, 480, 0, {0, 0, 0}, 4, 8.0f, 1.0f, 0.5f, 0.0f, 0.0f, 0.0f, 0, 0.0f, 0.0f, 0, 0.0f, 0, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, 279, 0, {0, 0, 0}, 30, 480, 0, {0, 0, 0}, 2, 8.0f, 1.0f, 0.02f, 0.0f, 0.0f, 0.0f, 0, 0.0f, 0.0f, 0, 0.0f, 0, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, 289, 0, {0, 0, 0}, 30, 840, 0, {0, 0, 0}, 2, 14.0f, 1.0f, 0.02f, 0.0f, 0.0f, 0.0f, 0, 0.0f, 0.0f, 0, 0.0f, 0, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, 285, 1, {0, 0, 0}, 30, 600, 0, {0, 0, 0}, 2, 10.0f, 1.0f, 0.05f, 0.0f, 0.0f, 0.0f, 0, 0.0f, 0.0f, 0, 0.0f, 0, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, 286, 1, {0, 0, 0}, 30, 780, 0, {0, 0, 0}, 2, 13.0f, 1.0f, 0.05f, 0.0f, 0.0f, 0.0f, 0, 0.0f, 0.0f, 0, 0.0f, 0, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, 287, 0, {0, 0, 0}, 30, 660, 0, {0, 0, 0}, 4, 11.0f, 1.0f, 0.5f, 0.0f, 0.0f, 0.0f, 0, 0.0f, 0.0f, 0, 0.0f, 0, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, 282, 0, {0, 0, 0}, 30, 300, 0, {0, 0, 0}, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0.0f, 0.0f, 1, 5.0f, 0, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, 288, 0, {0, 0, 0}, 30, 600, 0, {0, 0, 0}, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0.0f, 0.0f, 1, 10.0f, 0, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
};
static const ProjFxEntry sProjectileItems[26] = {
    {ITEM_FIRE_BALL_M, 0.3f, 1, -1, -1},
    {ITEM_FIRE_BALL_L, 0.3f, 1, -1, -1},
    {ITEM_HONOO_NO_MOTO_HIT, 0.5f, 1, -1, -1},
    {270, 0.5f, 2, -1, -1},
    {ITEM_TARU, 0.3f, 1, -1, -1},
    {ITEM_MIDORI_KOURA, 0.5f, 1, -1, -1},
    {ITEM_POOKA, 0.3f, 1, -1, -1},
    {ITEM_GOROGOR_TAMAGO, 0.3f, 1, -1, -1},
    {ITEM_PETIT_MONSTER, 0.3f, 1, -1, -1},
    {ITEM_KUPPA_NO_KOURA, 0.3f, 2, -1, -1},
    {ITEM_BLOCK_M, 0.7f, 2, -1, -1},
    {ITEM_BLOCK_L, 0.7f, 2, -1, -1},
    {ITEM_PRINCESS_BIRD, 0.3f, 2, -1, -1},
    {ITEM_HAMMER_M, 0.7f, 3, -1, -1},
    {ITEM_SPANNER, 0.7f, 3, -1, -1},
    {ITEM_HAMMER_L, 0.7f, 3, -1, -1},
    {ITEM_HARISEN, 0.7f, 3, -1, -1},
    {ITEM_BIYOYON_PUNCH, 0.7f, 3, -1, -1},
    {ITEM_10T_HAMMER, 0.7f, 3, -1, -1},
    {ITEM_PIKOPIKO_HAMMER, 0.7f, 3, -1, -1},
    {ITEM_PIKOPIKO_HAMMER_W, 0.7f, 3, -1, -1},
    {ITEM_FRYING_PAN, 0.7f, 3, -1, -1},
    {ITEM_BIKUURI_BALL, 0.7f, 3, -1, -1},
    {ITEM_GOLD_KOURA, 0.7f, 2, ITEM_ONBORO_HANDLE, -1},
    {290, 0.9f, 2, -1, -1},
    {291, 0.9f, 1, -1, -1},
};
static const TrapFxEntry sTrapItems[11] = {
    {ITEM_BANANA, 0.5f, 24.0f, 30, -1, -1},
    {ITEM_BANANA_TRAIN_CAR, 0.5f, 24.0f, 30, -1, -1},
    {ITEM_RARRY_X_HIT, 0.5f, 24.0f, 45, -1, -1},
    {ITEM_BANANA_HOU_2_HIT, 0.5f, 24.0f, 30, -1, -1},
    {ITEM_BANANA_HOU_2, 0.5f, 24.0f, 30, ITEM_NEBANEBA_OIL, 300},
    {ITEM_JUMBO_BANANA, 0.5f, 24.0f, 60, -1, -1},
    {ITEM_DOKU_BANANA_HOU_2_HIT, 0.5f, 24.0f, 30, ITEM_KAKUKAKU_TIYA, 480},
    {ITEM_DENGEKI_STICK, 0.5f, 24.0f, 60, 278, 360},
    {ITEM_GOLD_BANANA, 0.5f, 24.0f, 30, ITEM_NEBANEBA_OIL, -1},
    {284, 0.5f, 24.0f, 60, -1, -1},
    {ITEM_RARRY_X, 0.5f, 24.0f, 30, -1, -1},
};
static const ExplosionItem sExplosionItems[9] = {
    {ITEM_KILLER_2_HIT, -1, -1},
    {ITEM_BOM_HEI, -1, -1},
    {ITEM_BOMB_EXPLOSION, -1, -1},
    {ITEM_JIGEN_BAKUDAN_SMALL, -1, -1},
    {ITEM_NEZUMI_BAKUDAN, -1, -1},
    {ITEM_NISE_MARIO_COIN, -1, -1},
    {ITEM_JIGEN_BAKUDAN_BIG, -1, -1},
    {ITEM_BLACK_KOURA, -1, -1},
    {ITEM_WANWAN, -1, -1},
};
static const TornadoItem sTornadoItems[1] = {
    {ITEM_TATUMAKI_HIT, -1, -1},
};
static const BossGrabItem sBossGrabItems[1] = {
    {ITEM_BOSS_GARAGA, 60, -1, -1},
};
/* The items ItemSecondaryLane::Handle (car_ItemEffectTable.inc) takes on (321
 * and 322 have no names yet). */
static const int sHandledEffectItems[38] = {
    ITEM_DASH_KINOKO, ITEM_STAR, ITEM_PRINCESS_DRINK, ITEM_SHELL_BODY, ITEM_WARIO_CAR, ITEM_TAMAGO_BODY, ITEM_MIRACLE_KINOKO, ITEM_STAR_BANANA,
    ITEM_POWER_ESA, ITEM_MONSTER_SHIELD, ITEM_SPECIAL_COIN_M, ITEM_SPECIAL_COIN_L, ITEM_CAKE, ITEM_NIKU, ITEM_NINNIKU, ITEM_MELON,
    ITEM_GENKI_KINOKO, ITEM_OISII_BANANA, ITEM_REIKONKA, ITEM_FAIRY, ITEM_MONSTER_ESA, ITEM_KYODAIKA_KINOKO, 321, ITEM_NURUNURU_KINOKO,
    ITEM_KYUUSYUU_KINOKO, 322, ITEM_TOUMEI_KINOKO, ITEM_HEAVY_KINOKO, ITEM_HANSYA_SHIELD, ITEM_SHIELD, ITEM_HIGH_BEAM, ITEM_BANANA_TRAIN,
    ITEM_EIYO_DRINK, ITEM_MAME_DRINK, ITEM_SUPER_STAR, ITEM_UNIBO, ITEM_PUMP, ITEM_MAGNET
};
static const unsigned int sNoReflectItems[4] = {
    ITEM_BANANA_TRAIN, ITEM_UNIBO, ITEM_PUMP, ITEM_MAGNET,
};

}

/* Defined in car_BoostVisualBlend.inc, which is included further down. */
extern "C" void KartMovement_UpdateBoostVisualBlend(KartDriver *drv, KartMovement *mv, float *outA, float *outB, int *counter);

/* ---- clCarObject and its parts ---- */
class clCarObject;
class clHitReaction;
/* The camera argument of the boost ctor is read through a local, which
 * loads it before the plain get() arguments, as in the target
 * (regalloc_patterns 91). */
inline clPlayCamera *CameraArg(const std::auto_ptr<clPlayCamera> &h) {
    clPlayCamera *r = h.get();
    return r;
}

inline ItemStateBlock::ItemStateBlock(clCarObject *o) :
    owner(o), damage(new CarDamageActions(o)), curItemId(-1) {
    ClearActive();
}

inline ItemSecondaryLane::ItemSecondaryLane(clCarObject *o, unsigned char act) :
    owner(o), active(act), itemId(-1), blend(0.0f) {}
/* The two interfaces of a kart (keyed in clHitReaction.cpp; slot names as in
 * clEnemyThink.cpp). */
/* The karts of a race, for the kart-kart collision sweep. */
class clCollPlayer : public teSingleton<clCollPlayer> {
public:
    clCollPlayer() : frame(0) {}
    virtual ~clCollPlayer();
    void RunCollisionSweep();
    std::list<clCarObject *> list; /* 0x4: the karts */
    int frame;              /* 0x10: the sweep runs every g_carObjectCount frames */
};
inline unsigned char clCarObject::autoRunMode(int pathId) const {
    return pathId == -1 && kartSlot == RACESLOT_TA_GHOST && g_gameMode == GAMEMODE_TA;
}

/* An empty lane. */
inline void ItemEffectLane::Reset() {
    itemId = -1;
    timer = -1;
    desc = 0;
    itemObj = 0;
    mode = 0;
    blend = 1.0f;
}

/* The three values are read into locals first. The registers follow the order
 * of the declarations, last one first (st r5, sp r6, act r7), the loads that of
 * the assignments (regalloc_patterns 91): act and sp are declared ahead. The
 * casts keep the locals apart from get()'s own temporaries. */
inline ItemEffectTable::ItemEffectTable(clCarObject *o) {
    unsigned char act;
    clEffectSpeed *sp;
    clEffectSteering *st = (clEffectSteering *)o->steering.get();
    sp = (clEffectSpeed *)o->speed.get();
    act = o->isPlayer;
    owner = o;
    steering = st;
    speed = sp;
    laneKindC = act;
    intensity10 = 1.0f;
    hitGuardFrames = 0;
    wheelWobbleFrames = 0;
    squashPhase = 0.0f;
    landingSeTimer = 0.0f;
    lanes[0].Reset();
    lanes[1].Reset();
}

/* Taking a running item effect off the kart. */
inline void ItemEffectLane::Clear(clCarObject *owner, clEffectSteering *steering,
                                  clEffectSpeed *speed) {
    const int id = itemId;
    if (id >= 0) {
        owner->visual->ClearItemVisual(id);
        owner->audio->StopSEByItemId(id);
        owner->driver->itemBus->ApplyItemEventClear(id);
        steering->ReleaseAndClear();
        speed->Stop();
        owner->camera->SetHeightOffset(0.0f);
        Reset();
    }
}

inline void ItemEffectTable::Clear() {
    for (unsigned int i = 0; i < 2; i++) {
        lanes[i].Clear(owner, steering, speed);
    }
    hitGuardFrames = 0;
    wheelWobbleFrames = 0;
    squashPhase = 0.0f;
    landingSeTimer = 0.0f;
}

inline void ItemStateBlock::ClearActive() {
    effect.itemId = -1;
    effect.duration = 0;
}

inline void ItemSecondaryLane::Clear() {
    if (itemId >= 0) {
        owner->visual->ClearItemVisual(itemId);
        owner->audio->StopSEByItemId(itemId);
        owner->driver->itemBus->ApplyItemEventClear(itemId);
        itemId = -1;
        blend = 0.0f;
    }
}

/* Take coins from a kart without the coin system's effects. */
static void KartDriver_TakeCoins(KartDriver *driver, int count) {
    int left = driver->coins - count;

    if (left < 0) {
        left = 0;
    }
    driver->coins = left;
}

/* Scales the speed and the progress along the speed curve (kept within the
 * table's maximum). */
static void Car_ScaleSpeed(KartMovement *mv, float s) {
    mv->velocity.Scale(s);
    mv->speedCurve.SetProgress(s * mv->speedCurve.progress);
}

/* The functions of the parts, in files of their own: the unit is built with
 * -sym on, so each file has its own .text behind car.cpp's. The item effects
 * and the state block are inline functions too large to be expanded, so each
 * is generated behind its first user (docs/thread_tips.md, "car.cpp: tables
 * in the original order"). */
#include "src/game/car_BoostVisualBlend.inc"
#include "src/game/car_ItemEffectTable.inc"
#include "src/game/car_ItemStateBlock.inc"
#include "src/game/car_WallPoint.inc"
/* Respond (the item box hit) reflects unless the lane runs one of four
 * items. */
inline unsigned char ItemSecondaryLane::IsReflectLane() const {
    for (int i = 0; i < 4; i++) {
        if (itemId == (int)sNoReflectItems[i]) {
            return 0;
        }
    }
    return 1;
}

/* Adds an impact to the movement offset, kept within its scale. */
inline void KartMovement::AddImpactClamped(const Vec3c &v) {
    movementOffset.Add(v);
    float len = movementOffset.Length();
    if (len > movementOffset.scale) {
        movementOffset.Scale(movementOffset.scale / len);
    }
}

/* The engine sound level: engineVolume scaled by how far the kart is along
 * its speed curve (by speed over top speed while the curve is capped, 1.1x
 * after more than 1/15 s in the air), clamped to 0..engineVolume. */
inline float clCarObject::GetEngineVolume() {
    float vol;

    unsigned char gate = raceStarted;
    float drift = engineVolume;
    KartMovement *mv = movement.get();
    if (gate == 1) {
        if (mv->airborne == 1 && airTime > (1.0f / 15.0f)) {
            drift *= 1.1f;
            vol = Saturate<float>(drift * (mv->speedCurve.ProgressRatio()),
                                  0.0f, drift);
        } else if (mv->speedCurve.capped == 1) {
            float best = movement->speedCurve.TopSpeed();
            if (mv->speedCurve.clamp == 1) {
                if (best >= KMH(200.0f)) {
                    best = KMH(200.0f);
                }
            }
            vol = Saturate<float>(drift * (movement->CalcSpeedWithCoinBonus(0) / (3.6f * best)), 0.0f,
                                  drift);
        } else {
            float rr2 =
                mv->speedCurve.ProgressRatio() -
                0.1f;
            vol = Saturate<float>(rr2 * drift, 0.0f, drift);
        }
    } else {
        float rr = mv->speedCurve.ProgressRatio();
        vol = Saturate<float>(rr * drift, 0.0f, drift);
    }
    return vol;
}

static void Car_VecCross(Vec3c *o, const Vec3c *a, const Vec3c *b) {
    float x = a->y * b->z - a->z * b->y;
    float y = a->z * b->x - a->x * b->z;
    float z = a->x * b->y - a->y * b->x;
    o->Set(x, y, z);
}

inline void KartMovement::SetWarpVelocity(const Vec3c &v) {
    velocity = v;
}

/* clCarObject::MainUpdate: the quaternion has a constructor and an empty
 * destructor, which is why its four zero stores and its stack slot
 * survive. What each helper below pins down is in
 * docs/regalloc_patterns.md sections 118, 124 and 129. */
/* Counts the lane's item down (blend, 1/60 a frame) and clears it
 * when the time is up or the banana train has ended. */
inline void ItemSecondaryLane::TickTimeout() {
    if (itemId >= 0) {
        unsigned char expired = 0;
        blend -= 1.0f / 60.0f;
        int id = itemId;
        switch (id) {
        case ITEM_BANANA_TRAIN: {
            unsigned char hit = owner->driver->itemBus->HasFlag(ITEMFX_BANANA_TRAIN_DONE);
            if (hit == 1) {
                expired = 1;
            }
            break;
        }
        }
        if (blend < 0.0f || expired == 1) {
            Clear();
        }
    }
}

/* RunCollisionSweep is inline: it is generated right behind MainUpdate, its
 * first user, as in the target's exception tables. */
#include "src/game/car_clCollPlayer.inc"
/* The steps of MainUpdate's item part. Each one stays under the inliner's size
 * limit (512); their split decides the order in which the compiler creates its
 * temporaries, and with it the saved registers (docs/thread_tips.md, "The step
 * an inline value is created in"). */
inline void ItemStateBlock::CancelCurItem() {
    if (curItemId >= 0) {
        int id = curItemId;
        clCarObject *kart = owner;
        kart->visual->ClearItemVisual(id);
        kart->audio->StopSEByItemId(id);
        kart->driver->itemBus->ApplyItemEventClear(id);
        curItemId = -1;
    }
}

/* Result of the state block's step (clBodyDamageEffector in the error message
 * of MainUpdate). */
enum CarEffectState {
    CAR_EFFECT_NONE = 0,
    CAR_EFFECT_RUNNING = 1,
    CAR_EFFECT_ENDED = 2
};

inline int ItemStateBlock::UpdateCurItem() {
    if (curItemId < 0) {
        return CAR_EFFECT_NONE;
    }
    if (damage->PruneIfDeadAndReport() == 0) {
        owner->camera->SetHoldMode(CAMHOLD_FOLLOW);
        CancelCurItem();
        return CAR_EFFECT_ENDED;
    }
    return CAR_EFFECT_RUNNING;
}

/* The item waiting in the state block hits the kart. */
inline void clCarObject::StartItemHit(ItemEffectBus *bus) {
    hopping = 0;
    ItemEffectTable *table = effectTable.get();
    int itemId = table->effectItemId;
    unsigned char hasItem = table->lanes[0].itemId >= 0;
    bus->ApplyItemEventSet(itemId, (hasItem == 1) ? table->lanes[0].mode : 0);
    visual->SetSecondaryItemVisual(itemId, 1);
    audio->PlayHitConfirmSE(itemId);
}

inline void clCarObject::ApplyWaitingItem(ItemEffectBus *bus, int result) {
    switch (result) {
    case ITEMAPPLY_STARTED:
        StartItemHit(bus);
        secondary->Clear();
        break;
    case ITEMAPPLY_NOT_HERE:
        break;
    case ITEMAPPLY_NO_HIT:
        break;
    }
}

inline float clCarObject::CalcMaxSpeedWithBonus() {
    KartMovement *mv = movement.get();
    float max = 3.6f * mv->speedCurve.ClampedTopSpeed();
    max *= (1.0f + mv->coinBonus);
    return max;
}

void clCarObject::OnFallOff() { /* 0x8004F6B0 size:0x1A8 */
    fellOff = 1;
    stateBlock->ClearActive();
    effectTable->Clear();
    secondary->Clear();
    driver->itemBus->ClearMask(0xFFFFFFFFFFFFFFFFULL);
    driver->itemBus->OrMask(ITEMFX_REIKONKA);
    ResetWheel();
}

/* Forwards its own argument to KartMovement::SetRotation (r4 is left alone). */
void clCarObject::SetRotation(float *m) const { /* 0x8004F68C size:0x24 */
    movement->SetRotation(m);
}

void clCarObject::SetMatrix(float *mtx) const { /* 0x8004F668 size:0x24 */
    movement->SetMatrix(mtx);
}

void clCarObject::SetPosition(Vec *pos) { /* 0x8004F640 size:0x28 */
    movement->SetPosition(pos, 0);
}

void clCarObject::SetYaw(float v) { /* 0x8004F634 size:0xC */
    movement->yaw = v;
}

void clCarObject::SetMaxFallSpeed(float v) { /* 0x8004F628 size:0xC */
    movement->maxFallSpeed = v;
}

/* A hop with SE_JUMP, counted in the title stats; with `spin` the driver
 * plays the jump animation and the drift can start on landing. */
unsigned char clCarObject::TryHop(unsigned char spin) { /* 0x8004F584 size:0xA4 */
    if (!movement->TryJump(1.0f)) {
        return 0;
    }
    clRankLog *tracker = teSingleton<clRankLog>::GetInstance();
    if (tracker) {
        tracker->IncJumpCount(kartSlot);
    }
    audio->PlaySE(SE_JUMP);
    if (spin == 1) {
        driver->SetAnimJump();
        visual->SuppressTireEffect();
        hopping = 1;
    }
    return 1;
}

void clCarObject::SetSquashY(float y) { /* 0x8004F560 size:0x24 */
    visual->SetSquashY(y);
}

void clCarObject::SetVelocity(Vec *v) { /* 0x8004F540 size:0x20 */
    KartMovement *mv = movement.get();
    mv->velocity.x = v->x;
    mv->velocity.y = v->y;
    mv->velocity.z = v->z;
}

void clCarObject::GetVelocity(Vec *out) { /* 0x8004F50C size:0x34 */
    KartMovement *mv = movement.get();
    Vec3c v(mv->velocity.x, mv->velocity.y, mv->velocity.z);
    *out = v;
}

void clCarObject::SetSpeedScale(float v) { /* 0x8004F500 size:0xC */
    movement->speedScale = v;
}

void clCarObject::SetGripScale(float v) { /* 0x8004F4F4 size:0xC */
    movement->gripScale = v;
}

unsigned char clCarObject::ApplyBoost(int level,
                                      float seconds) { /* 0x8004F450 size:0xA4 */
    if (stateBlock->damage->IsActive() == 1) {
        return 0;
    }
    audio->PlayVoice(CHARAVOICE_BOOST);
    audio->PlaySE(SE_BOOST);
    boost->Apply(level, seconds);
    boosting = 1;
    engineVolume = 0.858f;
    return 1;
}

int clCarObject::CancelEffects() { /* 0x8004F340 size:0x110 */
    stateBlock->ClearActive();
    effectTable->Clear();
    driver->itemBus->ClearMask(0xFFFFFFFFFFFFFFFFULL);
    audio->PlaySE(SE_RECOVER);
    return 1;
}

void clCarObject::SetWheelForce(float value) { /* 0x8004F2E8 size:0x58 */
    if (isPlayer) {
        StrPcb_GetInstance()->SetForceLevel((unsigned char)(127.0f * value));
    }
}

void clCarObject::SetWheelDamper(float value) { /* 0x8004F290 size:0x58 */
    if (isPlayer) {
        StrPcb_GetInstance()->SetDamperLevel((unsigned char)(127.0f * value));
    }
}

void clCarObject::SetWheelVibration(float value) { /* 0x8004F238 size:0x58 */
    if (isPlayer) {
        StrPcb_GetInstance()->SetVibrationLevel((signed char)(127.0f * value));
    }
}

/* Moves the wheel's centre position: offset -1 .. 1, 0 = straight (StrPcb). */
void clCarObject::SetWheelPosition(float offset) { /* 0x8004F1CC size:0x6C */
    if (isPlayer) {
        float s = Saturate<float>(offset, -1.0f, 1.0f);
        StrPcb_GetInstance()->SetPositionOffset((int)(1023.0f * s / 2.0f));
    }
}

/* The steering wheel feedback (StrPcb) follows only a human kart. */
void clCarObject::ResetWheel() { /* 0x8004F174 size:0x58 */
    if (isPlayer) {
        StrPcb_GetInstance()->SetForceLevel(0x28);
        StrPcb_GetInstance()->SetDamperLevel(0x1e);
        StrPcb_GetInstance()->SetPositionOffset(0);
        StrPcb_GetInstance()->SetVibrationLevel(0);
    }
}

unsigned char clCarObject::IsJumping() { /* 0x8004F168 size:0xC */
    return movement->jumping;
}

unsigned char clCarObject::IsAirborne() { /* 0x8004F15C size:0xC */
    return movement->airborne;
}

unsigned char CarObject_GetDrift(clCarObject *__restrict self,
                                 float *__restrict outTime) { /* 0x8004F14C size:0x10 */
    *outTime = self->driftTime;
    return self->drifting;
}

unsigned char clCarObject::IsInWarpZone() { /* 0x8004F144 size:0x8 */
    return inWarpZone;
}

KartDriver *clCarObject::GetDriver() { /* 0x8004F13C size:0x8 */
    return driver.get();
}

KartVisual *clCarObject::GetVisual() { /* 0x8004F134 size:0x8 */
    return visual.get();
}

KartMovement *clCarObject::GetMovement() { /* 0x8004F12C size:0x8 */
    return movement.get();
}

float *clCarObject::GetTransformMatrix() { /* 0x8004F120 size:0xC */
    return movement->orientation.m[0];
}

/* The kart's accessors. */
float clCarObject::GetCurrentSpeed() const { /* 0x8004F0F8 size:0x28 */
    return movement->CalcSpeedWithCoinBonus(0);
}

/* The top speed in km/h with the coin bonus. */
float clCarObject::GetMaxSpeedWithBonus() { /* 0x8004F040 size:0xB8 */
    return CalcMaxSpeedWithBonus();
}

float clCarObject::GetSpeedRatio() { /* 0x8004EFFC size:0x44 */
    KartMovement *mv = movement.get();
    if (mv->speedCurve.progress <= 0.0f) {
        return 0.0f;
    }
    float ratio = mv->speedCurve.ProgressRatio();
    if (ratio > 1.0f) {
        ratio = 1.0f;
    }
    return ratio;
}

/* Built with GC/2.6 (configure.py): with a const member function its scheduler
 * hoists the field load above the LR save, as in the target. 1.3.2 never
 * does, and the rest of this TU compiles identically under both. */
int clCarObject::GetBoostLevel() const { /* 0x8004EFD8 size:0x24 */
    return boost->GetLevel();
}

/* The chase camera: simple during body damage; otherwise its saturation
 * target grows with the coins (full at 15), capped by the speed against
 * the top speed, and 1.5 more on the banana train; then the race camera's
 * viewport follows the kart. */
void clCarObject::UpdateCamera(clCamera *lineCam, clCamera *worldObj) { /* 0x8004EDD4 size:0x204 */
    float keySpeed;
    float ratio;
    float trainBonus;

    if (stateBlock->damage->IsActive() == 1) {
        camera->StepSimple(lineCam, worldObj);
    } else {
        KartMovement *mv = movement.get();
        keySpeed = mv->speedCurve.ClampedTopSpeed();
        ratio = Saturate<float>(mv->CalcSpeedWithCoinBonus(0) / (3.6f * keySpeed), 0.0f, 1.0f);
        ItemEffectBus *bus = driver->itemBus;
        trainBonus = 0.0f;
        if (bus->HasFlag(ITEMFX_BANANA_TRAIN) == 1) {
            trainBonus = 1.5f;
        }
        clPlayCamera *cam = camera.get();
        cam->SetTargetSaturation(Saturate<float>(trainBonus + (float)coinCount / 15.0f, 0.0f, ratio + trainBonus));
        camera->Tick(lineCam, worldObj);
        g_raceCamera->SetViewport(movement->orientation.m[3][0], movement->orientation.m[3][1],
                                  movement->orientation.m[3][2], movement->orientation.m[2][0],
                                  movement->orientation.m[2][1], movement->orientation.m[2][2]);
    }
}

/* The constructor (exceptions on). Members are owned-pointer holders built
 * from tagged new-expressions; the compiler's extab destroys the built
 * members and bases when a later constructor throws. */
clCarObject::clCarObject(int slot, int chara, float x, float y, float z, int cc, int type,
                         unsigned char player, int pathId, unsigned char camArg, unsigned char flag) :
    clItemBoxResponder(&position.x), clHitReaction(), kartSlot(slot), character(chara), ccClass(cc),
    kartType(type), isPlayer(player), keepWheelState(flag),
    audio(new(__FILE__, 0x180)
              KartAudioChannel(character, player, player, GetKartStartSlot(kartSlot), worldMatrix)),
    movement(new(__FILE__, 0x181) KartMovement(
        kartSlot, GetKartParamBlock(character, ccClass, kartType, pathId), audio.get(), x, y, z)),
    driver(new(__FILE__, 0x182)
               KartDriver(kartSlot, character, worldMatrix, GetKartStartSlot(kartSlot), 0, type)),
    input(new(__FILE__, 0x183) InputCmd(0x3c)),
    visual(new(__FILE__, 0x184) KartVisual(1, driver.get(), x, 0.0f, character, isPlayer, y)),
    camera(new(__FILE__, 0x185) clPlayCamera(character, type, GetKartStartSlot(kartSlot), movement.get(),
                                              player, camArg, 0, z)),
    boost(new(__FILE__, 0x186) KartBoost(movement.get(), visual.get(), CameraArg(camera), player)),
    stateBlock(new(__FILE__, 0x187) ItemStateBlock(this)),
    steering(new(__FILE__, 0x188) clEffectSteering(this, isPlayer)),
    speed(new(__FILE__, 0x189) clEffectSpeed(this)),
    effectTable(new(__FILE__, 0x18a) ItemEffectTable(this)),
    secondary(new(__FILE__, 0x18c) ItemSecondaryLane(this, isPlayer)),
    autoRun(new(__FILE__, 0x18b) clWarpAutoRun(autoRunMode(pathId))),
    probe58(new(__FILE__, 0x18d) CollisionObject(-1, 0)),
    probe5c(new(__FILE__, 0x18e) CollisionObject(-1, 0)), steerInput(0.0f), accelInput(0.0f),
    brakeInput(0.0f), raceStarted(0), progressSnap(0.0f), hopping(0), drifting(0), driftTime(0.0f),
    airTime(0.0f), airTimeLimit(1.0f), wallHitCooldown(0x3c), kartHitCooldown(0), coinCount(0),
    coinBonusSmoothed(0.0f), itemHitCooldown(0), physicsOn(1), rocketStart(0), startFrames(0), boosting(0),
    boostBlend(0), rumbleSign(1.0f), shownSteering(0.0f), unkEC(0), prevRank(-1), inWarpZone(0),
    rumbleCooldown(0), fellOff(0), losesCoins(1), coinBonusEnabled(1), firstPersonView(0), unk100(0),
    autoDrive(autoRunMode(pathId)), goalVoicePlayed(0), engineVolume(0.78f), postFxU(0.0f), postFxV(0.0f) {
    if (isPlayer == 1 && keepWheelState == 0) {
        if (g_ezTopUseMenuSystem == 0) {
            StrPcb_GetInstance()->ForceRunNeutral();
            StrPcb_GetInstance()->ResetCommandsNeutral(1);
        }
        ResetWheel();
    }
    driver->hitReaction = this;
    if (clCollPlayer::GetInstance() == 0) {
        new clCollPlayer();
    }
    g_carObjectCount++;
    if (g_gameMode != GAMEMODE_TA) {
        clCarObject *me = this;
        clCollPlayer *l = clCollPlayer::GetInstance();
        l->list.push_back(me);
    }
    {
        ScopedTimer timer(METRIC_PLAYER);
        MainUpdate(0);
        clRankLog *tracker =
            teSingleton<clRankLog>::GetInstance();
        if (tracker) {
            TitleTracker_Empty_PreFinalizeHook((unsigned int)tracker, kartSlot);
        }
        if (isPlayer == 1) {
            KartMovement *mv = movement.get();
            float max = mv->CalcMaxSpeed(1);
            Tachometer_UpdateDisplaySpeed(mv->CalcCurrentSpeed(1), max);
            Tachometer_SetCoinCount(coinCount);
        }
    }
    if (g_gameMode != GAMEMODE_TA) {
        clCollPlayer::GetInstance()->frame = 0;
    }
    g_playerCarObject = this;
}

/* The player's kart gives the steering wheel back its idle force, damper and
 * no vibration (unless keepWheelState); the last kart deletes clCollPlayer. */
/* ~clCarObject: the members' std::auto_ptr owners and the two bases are
 * destroyed by the compiler after the body; `delete` of the CollisionObject
 * probes calls their destructor directly, since MWCC destructors test `this`
 * themselves. The owned classes' deleting destructors are renamed in
 * tools/extab_user_renames.json (__dt__13clWarpAutoRunFv, ...). */
clCarObject::~clCarObject() {
    g_playerCarObject = 0;
    if (isPlayer == 1 && keepWheelState == 0) {
        ResetWheel();
    }
    {
        clCarObject *const me = this;
        clCollPlayer::GetInstance()->list.remove(me);
    }
    {
        if (clCollPlayer::GetInstance() != 0) {
            if (--g_carObjectCount <= 0) {
                clCollPlayer::DeleteInstance();
            }
        }
    }
    delete probe58;
    delete probe5c;
}

/* Takes the frame's steering and pedals. Before the start it watches for
 * the rocket start: counting from Lakitu's drop, the accelerator must be
 * rising within a 15-frame window between frames 240 and 330; at the start
 * that gives SPEEDCLASS_ROCKET_START with its voice and sound. */
void clCarObject::ApplyInput(
    float steer, float accel, float brake,
    unsigned char active) { /* 0x8004E154 size:0x15C */
    shownSteering = steer;
    steerInput = steer;
    accelInput = accel;
    brakeInput = brake;
    if (raceStarted != 1) {
        if (g_lakituDropStarted == 1) {
            startFrames++;
        }
        if (startFrames % 15 == 0) {
            progressSnap = movement->speedCurve.progress;
            rocketStart = 0;
        }
        if (startFrames > 0xf0 && startFrames < 0x14a) {
            if (movement->speedCurve.progress - progressSnap > 0.0f) {
                rocketStart = 1;
            }
        }
        if (raceStarted == 0 && active == 1) {
            if (rocketStart == 1) {
                movement->SetTravelProgress(10000.0f);
                boost->Apply(SPEEDCLASS_ROCKET_START, 1.0f);
                audio->PlayVoice(CHARAVOICE_ROCKET_START);
                audio->PlaySE(SE_ROCKET_START);
            } else {
                movement->SetTravelProgress(0.0f);
            }
            visual->ResetTireStrength(0.0f, 0.0f);
        }
        raceStarted = active;
    }
}

void clCarObject::ApplyInputAI(unsigned char active, float steer, float shownSteer, float accel,
                               float brake) { /* 0x8004DFE0 size:0x174 */
    ApplyInput(steer, accel, brake, active);
    shownSteering = shownSteer;
}

/* MainUpdate timed as METRIC_PLAYER, then the tachometer for the player. */
void clCarObject::FrameUpdate(
    unsigned int buttons) { /* 0x8004DECC size:0x114 */
    ScopedTimer timer(METRIC_PLAYER);

    MainUpdate(buttons);
    clRankLog *t = teSingleton<clRankLog>::GetInstance();
    if (t != 0) {
        TitleTracker_Empty_PreFinalizeHook((unsigned int)t, kartSlot);
    }
    if (isPlayer == 1) {
        KartMovement *mov = movement.get();
        float maxSpd = mov->CalcMaxSpeed(1);
        Tachometer_UpdateDisplaySpeed(mov->CalcCurrentSpeed(1), maxSpd);
        Tachometer_SetCoinCount(coinCount);
    }
}

/* A kart's frame: warps, the dash pulse when coins came in, steering, the
 * speed effect's timer and the hit cooldowns (ITEMFX_UNHITTABLE while hit or
 * damaged, ITEMFX_KART_HIT_COOLDOWN after a kart hit). While a body-damage
 * effect runs the inputs are held at zero; when it ends, the waiting item
 * effect starts; with none, a kart tilted past 45 degrees is turned back
 * upright 5 degrees a frame. Then the item lanes, the coin bonus, the hop
 * (only SE_JUMP_SEALED under ITEMFX_JUMP_FUUIN), PerFrameStep, Tick and the
 * collision sweep. */
void clCarObject::MainUpdate(unsigned int buttons) { /* 0x8004D404 size:0xAC8 */

    ItemEffectBus *bus = driver->GetItemBus();
    bus->SnapshotAndFullReset();
    ProcessWarp();
    if (coinCount < driver->coins) {
        visual->PulseDashFx();
    }
    coinCount = driver->coins;
    steerInput = steering->TickAndGet();
    steerInput = Saturate<float>(steerInput, -1.0f, 1.0f);
    speed->TickTimer();
    if (itemHitCooldown > 0 || stateBlock->damage->IsActive() == 1) {
        if (itemHitCooldown > 0) {
            itemHitCooldown--;
        }
        bus->OrMask(ITEMFX_UNHITTABLE);
    } else {
        bus->ClearMask(ITEMFX_UNHITTABLE);
    }
    if (kartHitCooldown > 0) {
        kartHitCooldown--;
        bus->OrMask(ITEMFX_KART_HIT_COOLDOWN);
    } else {
        bus->ClearMask(ITEMFX_KART_HIT_COOLDOWN);
    }
    if (wallHitCooldown > 0) {
        wallHitCooldown--;
    }
    switch (stateBlock->UpdateCurItem()) {
    case CAR_EFFECT_RUNNING:
        steerInput = 0.0f;
        accelInput = 0.0f;
        brakeInput = 0.0f;
        audio->SetLoopVolume(0.0f);
        audio->SetSurfaceSE(0, 0.0f, 0);
        visual->SetTerrainTypes(0, 0);
        visual->ResetTireStrength(0.0f, 0.0f);
        itemHitCooldown = 0x2d;
        break;
    case CAR_EFFECT_ENDED:
        ApplyWaitingItem(bus, effectTable->Apply(stateBlock->effect.itemId, 0, stateBlock->effect.duration));
        break;
    case CAR_EFFECT_NONE: {
        /* Tilted by more than 45 degrees: turn the kart back upright, five
         * degrees a frame. */
        Matrix44 orientation;
        orientation.Set(movement->previous);
        if (orientation.v[5] < cosf(MTXDegToRad(45.0f))) {
            Vec3c up;
            Vec3c kartUp;
            Vec3c axis;
            axis.Set(0.0f, 1.0f, 0.0f);
            up = axis;
            kartUp.Set(orientation.v[4], orientation.v[5], orientation.v[6]);
            Car_VecCross(&axis, &kartUp, &up);
            axis.Normalize();
            Quatc rotation;
            rotation.SetAxisAngle(axis, MTXDegToRad(5.0f));
            Matrix44 step;
            step.Identity();
            step.SetRotation(rotation);
            orientation *= step;
            movement->SetRotation(orientation.v);
        }
        break;
    }
    default:
        DebugPrintf("clCarObject::clBodyDamageEffector result is error\n");
        break;
    }
    effectTable->TickLanes();
    secondary->TickTimeout();
    UpdateCoinBonus();
    input->PushSample(0, steerInput, accelInput, brakeInput);
    input->TickAndDetectAndClear();
    if (raceStarted == 1) {
        /* The hop button: TryHop(1) written out, with the voice first. */
        if (input->GetDetectedFlag() == 1) {
            if (!driver->itemBus->HasFlag(ITEMFX_JUMP_FUUIN)) {
                audio->PlayVoice(CHARAVOICE_HOP);
                if (movement->TryJump(1.0f) != 0) {
                    clRankLog *t = teSingleton<clRankLog>::GetInstance(); /* title stats singleton */
                    if (t != 0) {
                        t->IncJumpCount(kartSlot);
                    }
                    audio->PlaySE(SE_JUMP);
                    driver->SetAnimJump();
                    visual->SuppressTireEffect();
                    hopping = 1;
                }
            } else if (isPlayer != 0) {
                audio->PlaySE(SE_JUMP_SEALED);
            }
        }
    }
    PerFrameStep(buttons);
    Tick();
    GetInputManager()->GetPlayer(0);
    { clCollPlayer::GetInstance()->RunCollisionSweep(); }
    bus->TickStruckFrames();
}

/* Warps. Entering an auto-run zone starts the roulette screen effect and,
 * for the player, the warp voice and sounds; while the auto run drives, the
 * kart takes its velocity and heading at full throttle with the dash
 * effect on. A warp zone (WarpDashMgr) puts the kart at its exit, turns the
 * kart and the camera, and flips the lap segment. */
void clCarObject::ProcessWarp() { /* 0x8004D1A8 size:0x25C */
    KartMovement *mv = movement.get();

    if (autoRun->CheckEntry(mv->orientation.m[3][0], mv->orientation.m[3][1],
                                        mv->orientation.m[3][2]) == 1) {
        autoRun->OnEnter(mv->orientation.m[3][0], mv->orientation.m[3][1],
                                     mv->orientation.m[3][2], movement->yaw, movement->velocity.x,
                                     movement->velocity.y, movement->velocity.z);
        if (isPlayer == 1) {
            teSingleton<clScreenEffect>::GetInstance()->Start(1.2f, SCREENFX_ROULETTE);
        }
        if (inWarpZone == 0 && isPlayer == 1) {
            audio->PlayVoice(CHARAVOICE_WARP);
            audio->PlaySE(SE_BOOST);
            audio->PlaySE(SE_WARP);
        }
        audio->SetEngineVolume(1.0f);
        inWarpZone = 1;
    } else {
        inWarpZone = 0;
    }
    int dash = autoRun->ProcessAutoRun(mv->orientation.m[3][0], mv->orientation.m[3][1],
                                                   mv->orientation.m[3][2], movement->yaw);
    if (dash == WARPRUN_DRIVING) {
        float vx, vy, vz, yaw;
        movement->ClearVelocity();
        autoRun->getParam(&vx, &vy, &vz, &yaw);
        Vec3c vel(vx, vy, vz);
        movement->SetWarpVelocity(vel);
        movement->yaw = yaw;
        steerInput = 0.0f;
        accelInput = 1.0f;
        brakeInput = 0.0f;
        visual->SetDashFx(1);
    } else if (dash == WARPRUN_ENDED) {
        visual->SetDashFx(0);
    }
    WarpDashMgr *mgr = WarpDashMgr_GetInstance(autoDrive);
    int zone = mgr->FindWarpZone(mv->orientation.m[3][0], mv->orientation.m[3][1],
                                       mv->orientation.m[3][2]);
    if (zone != -1) {
        Vec3c pos;
        float yaw;
        mgr->CalcExitPosition(zone, &pos.x, &pos.y, &pos.z, &yaw, mv->orientation.m[3][0],
                                  mv->orientation.m[3][1], mv->orientation.m[3][2]);
        movement->SetPosition(&pos, 1);
        movement->RotateByYaw(yaw);
        camera->RotateByYaw(yaw);
        driver->ToggleLapSegment(-1);
    }
}

/* Falling off sets ITEMFX_REIKONKA. The coin bonus to the top speed grows
 * 0.4 / 15 a coin up to 0.4 at 15 coins (plus the boost blend in VS) and
 * eases 0.1 a frame towards that. Losing a place sets ITEMFX_RANK_LOST for
 * the frame; ITEMFX_JUMP_FUUIN keeps the hop input off; the boost's item
 * event 0x40 is cleared when the boost ends. */
void clCarObject::UpdateCoinBonus() { /* 0x8004CF64 size:0x244 */
    float outA;
    float outB;

    ItemEffectBus *bus = driver->itemBus;
    if (fellOff == 1) {
        bus->OrMask(ITEMFX_REIKONKA);
        ResetWheel();
    }
    movement->wallDamping = 0.7f;
    float bonus = Saturate<float>(0.4f / 15.0f * (float)coinCount, 0.0f, 0.4f);
    if (g_gameMode == GAMEMODE_VS) {
        KartMovement_UpdateBoostVisualBlend(driver.get(), movement.get(), &outA, &outB,
                                            &boostBlend);
        bonus += outA;
    }
    if (coinBonusSmoothed > bonus) {
        coinBonusSmoothed -= 0.1f;
        if (coinBonusSmoothed < bonus) {
            coinBonusSmoothed = bonus;
        }
    } else {
        coinBonusSmoothed += 0.1f;
        if (coinBonusSmoothed > bonus) {
            coinBonusSmoothed = bonus;
        }
    }
    if (coinBonusEnabled == 1) {
        movement->coinBonus = coinBonusSmoothed;
    }
    if (prevRank != driver->rank) {
        if (prevRank < driver->rank) {
            bus->OrMask(ITEMFX_RANK_LOST);
        } else {
            bus->ClearMask(ITEMFX_RANK_LOST);
        }
        prevRank = driver->rank;
    } else {
        bus->ClearMask(ITEMFX_RANK_LOST);
    }
    if (bus->HasFlag(ITEMFX_JUMP_FUUIN) == 1) {
        input->SetCooldown(2);
    }
    if (boost->IsActive() == 0) {
        if (boosting == 1) {
            bus->ClearByTable8(0x40);
            boosting = 0;
        }
    }
}

/* The physics step and what follows from it: the steering board shakes
 * while the kart turns hard or drives on terrain 4; the landing sound, and a
 * landed hop starts a drift; a wall bump costs a coin and ends the drift,
 * with the voice and SE_WALL_HIT, unless ITEMFX_HEAVY_KINOKO or
 * ITEMFX_INVINCIBLE is set (30 frames before the next one counts). A drift
 * ends once the kart points along its travel again (within 10 degrees, or
 * a quick response), with a shake after a long one; until then it holds
 * ITEMFX_SHIELD. Then the position, render matrix and wheels go to the
 * driver model and its item state machine runs. */
void clCarObject::PerFrameStep(unsigned int buttons) { /* 0x8004C320 size:0xC44 */
    Matrix44 previous;
    Matrix44 mtxC;
    Vec v_scaled = { 0.0f, 0.0f, 0.0f };
    clRankLog *t;

    v_scaled.x = (1.0f / 60.0f) * movement->velocity.x;
    v_scaled.y = (1.0f / 60.0f) * movement->velocity.y;
    v_scaled.z = (1.0f / 60.0f) * movement->velocity.z;
    driver->SetVelocity(&v_scaled);

    previous.Set(movement->orientation);
    if (physicsOn == 1) {
        movement->PhysicsStep(steerInput, accelInput, brakeInput, raceStarted);
    } else {
        movement->SyncPrevMatrices();
    }
    float fwdSpeed = previous.m[1][0] * movement->orientation.m[1][0] +
                     previous.m[1][1] * movement->orientation.m[1][1] +
                     previous.m[1][2] * movement->orientation.m[1][2];
    if (rumbleCooldown > 0) {
        rumbleCooldown--;
    }
    /* Bound as unsigned to int members, so each is a temporary with its own
     * stack slot, kept across the call. */
    const unsigned int &terrainL = movement->terrainL;
    const unsigned int &terrainR = movement->terrainR;
    if (movement->CalcSpeedWithCoinBonus(0) > 0.0f) {
        if (fwdSpeed < 0.999f || terrainL == 4 || terrainR == 4) {
            if (rumbleCooldown <= 0) {
                rumbleSign *= -1.0f;
                fwdSpeed = 0.7f * rumbleSign;
                if (isPlayer != 0) {
                    StrPcb_GetInstance()->StartShake(3, 3, fwdSpeed);
                }
                rumbleCooldown = 3;
            }
        }
    }
    if (movement->landed == 1) {
        if (hopping == 1) {
            audio->PlaySE(SE_LAND);
            StartDrift();
        } else if (IsRaceStarted() == 1) {
            audio->PlaySE(SE_LAND);
        }
        hopping = 0;
    }
    if (movement->hit == 1) {
        if (wallHitCooldown <= 0) {
            if (!driver->itemBus->HasFlag(ITEMFX_HEAVY_KINOKO | ITEMFX_INVINCIBLE)) {
                Vec3c v_pos = CarObject_GetWallPoint(movement.get());
                audio->PlayVoice(CHARAVOICE_BUMP);
                audio->PlaySE(SE_WALL_HIT);
                EndDrift();
                LoseHitCoin();
                RaceVoice_MarkAnnounced(driver.get());
                t = teSingleton<clRankLog>::GetInstance();
                if (t != 0) {
                    t->OnWallHit(kartSlot);
                }
                driver->itemBus->RegisterBonkPosition(v_pos.x, v_pos.y, v_pos.z);
            }
            if (driver->itemBus->HasFlag(ITEMFX_HEAVY_KINOKO) == 1) {
                audio->PlaySE(SE_HEAVY_KINOKO);
            }
        }
        wallHitCooldown = 0x1e;
    }
    if (drifting == 1) {
        Vec3c forward; /* sp+0x3c */
        unsigned char flag = 0;
        driftTime += 1.0f / 60.0f;
        {
            KartMovement *mv2 = movement.get();
            forward.Set(mv2->orientation.m[2][0], mv2->orientation.m[2][1], mv2->orientation.m[2][2]);
            if (mv2->response >= 0.2f) {
                flag = 1;
            } else {
                Vec3c velDir; /* sp+0x30 */
                Vec3c forwardDir; /* sp+0x24 */
                velDir.Set(mv2->velocity.x, mv2->velocity.y, mv2->velocity.z);
                velDir.y = 0.0f;
                velDir.Normalize();
                SetVec(&forwardDir, forward.x, forward.y, forward.z);
                forwardDir.y = 0.0f;
                forwardDir.Normalize();
                if (fabsf(velDir.Cross(forwardDir)) < MTXDegToRad(10.0f)) {
                    flag = 1;
                }
            }
        }
        if (flag == 1) {
            if (boost->CheckDriftShake(driftTime) == 1) {
                int shakeFrames = (int)(12.0f * driftTime + 8.0f);
                if (isPlayer != 0) {
                    StrPcb_GetInstance()->StartShake(shakeFrames, 3, -1.0f);
                }
            }
            EndDrift();
        } else {
            if ((driver->itemBus->mask & ITEMFX_SHIELD) == 0) {
                driver->itemBus->OrMask(ITEMFX_SHIELD);
                audio->PlayVoice(CHARAVOICE_DRIFT_SHIELD);
            }
        }
    }
    position.Set(movement->orientation.m[3][0], movement->orientation.m[3][1], movement->orientation.m[3][2]);
    visual->SetSpinAngle(movement->driveWheelSpin);
    visual->ComposeRenderMatrix(&movement->previous, &mtxC);
    Mtx4x4_TransposeTo4x3(&mtxC, worldMatrix);
    KartDriver *drv = driver.get();
    drv->SetWheel0TranslateY(-movement->GetWheelDrop(0));
    drv = driver.get();
    drv->SetWheel1TranslateY(-movement->GetWheelDrop(1));
    drv = driver.get();
    drv->SetWheel2TranslateY(-movement->GetWheelDrop(2));
    drv = driver.get();
    drv->SetWheel3TranslateY(-movement->GetWheelDrop(3));
    drv = driver.get();
    drv->SetFrontTireSpinAndPropeller(visual->GetSpinAngle());
    drv = driver.get();
    drv->SetRearTireSpin(visual->GetSpinAngle());
    if (isPlayer == 1) {
        HSD_FObjForceLinearInterp(0);
    }
    driver->ItemStateMachine_Timed(buttons, -shownSteering, 0.0f);
    HSD_FObjForceLinearInterp(1);
    boost->Tick();
}

/* The kart's look and sound for the frame: the post-effect texture scroll
 * from the speed seen in view space, the shadow areas, the model matrix and
 * steering, the surface sounds and tyre marks on the ground (none in the
 * air), the drift squeal while the yaw rate is high, the fall speed limit
 * (35, or 80 once the air time passes its limit), the engine volume easing
 * back to 0.78 after a boost, and the tyre sound for growing, shrinking or
 * broken tyres. */
void clCarObject::Tick() { /* 0x8004BAAC size:0x874 */
    unsigned char cond;

    const Matrix44 &matrix = movement->previous;
    if (GetCourseScene3D() != 0 && GetCourseScene3D()->GetViewMatrix_Cached() != 0) {
        Matrix44 m;

        float (*view)[4] = GetCourseScene3D()->GetViewMatrix_Cached();
        KartMovement *mv2 = movement.get();
        Vec3c vel(mv2->velocity.x, mv2->velocity.y, mv2->velocity.z);
        m.SetTransposed(view);
        float ratio = vel.Normalize() / 220.0f;
        m.Rotate(&vel, vel);
        vel.Scale(ratio);
        postFxU += vel.x;
        postFxV -= vel.y;
        while (postFxU > 1.0f) {
            postFxU -= 1.0f;
        }
        while (postFxU < 0.0f) {
            postFxU = 1.0f + postFxU;
        }
        while (postFxV > 1.0f) {
            postFxV -= 1.0f;
        }
        while (postFxV < 0.0f) {
            postFxV = 1.0f + postFxV;
        }
    }
    if (teSingleton<clShadowManager>::ms_instance->QueryPoint(matrix.m[3][0], matrix.m[3][1], matrix.m[3][2]) == 1) {
        visual->TriggerShadowArea();
    }
    {
        Vec3c row(0.0f, 10.0f, 0.0f);
        matrix.TransformPoint(&row, row);
        visual->SetMatrixRow(row.x, row.y, row.z);
    }
    visual->SetModelMatrix(matrix.v);
    visual->SetSteer(steerInput);
    {
        KartMovement *mv3 = movement.get();
        const unsigned int &terrainL = mv3->terrainL;
        const unsigned int &terrainR = mv3->terrainR;
        if (mv3->jumping == 0 && mv3->airborne == 0) {
            if (stateBlock->damage->IsActive() == 0) {
                visual->SetTerrainTypes(terrainL, terrainR);
            }
            {
                KartAudioChannel *snd = audio.get();
                snd->SetSurfaceSE(terrainL, terrainR, movement->CalcSpeedWithCoinBonus(0));
            }
            if (movement->landed == 1) {
                visual->ResumeTireEffect(2.3f * airTime);
                ShakeWheel();
            }
            KartMovement *mv4 = movement.get();
            cond = (mv4->airborne == 1) ? 0 : mv4->yawThresholdExceeded;
            if (cond == 1) {
                audio->SetLoopVolume(1.0f);
                visual->SetTireStrengthAndRate(1.0f, 0.0f);
            } else {
                audio->SetLoopVolume(0.0f);
                visual->SetTireStrengthAndRate(0.0f, 1.0f);
            }
        } else {
            if (stateBlock->damage->IsActive() == 1) {
                visual->SetTerrainTypes(0, 0);
            }
            audio->SetLoopVolume(0.0f);
            audio->SetSurfaceSE(0, 0, 0.0f);
            visual->ResetTireStrength(0.0f, 0.0f);
            visual->SuppressTireEffect();
        }
    }
    if (movement->airborne == 1) {
        airTime += 1.0f / 60.0f;
        if (airTimeLimit > 0.0f && airTime > airTimeLimit) {
            movement->maxFallSpeed = 80.0f;
        }
    } else {
        airTime = 0.0f;
        movement->maxFallSpeed = 35.0f;
    }
    if (boost->IsActive() == 0) {
        if (engineVolume > 0.78f) {
            engineVolume -= 0.002f;
            if (engineVolume < 0.78f) {
                engineVolume = 0.78f;
            }
        }
    }
    float volume = GetEngineVolume();
    audio->SetEngineVolume(volume);
    int st = visual->wheelScaleChange;
    int mode = TIRESE_NONE;
    if (st != 0) {
        if (st == 1) {
            mode = TIRESE_GROW;
        } else {
            mode = TIRESE_SHRINK;
        }
    }
    if (driver->itemBus->HasFlag(ITEMFX_KAKUKAKU_TIYA | ITEMFX_PUNCTURE) == 1) {
        mode = TIRESE_BROKEN;
    }
    if (mode == TIRESE_NONE) {
        audio->StopTireSE(1);
    } else {
        audio->PlayTireSE(mode);
    }
    visual->Tick(kartSlot);
    audio->Update();
}

/* Draws driver, kart (with the reflection scroll on the better karts) and
 * tyres, unless the player's first-person view is not ready; the TA ghost
 * is made invisible first. */
void clCarObject::Render(int) { /* 0x8004B9BC size:0xF0 */
    if (firstPersonView == 0 || isPlayer == 0 || camera->IsRenderReady() == 1) {
        if (kartSlot == RACESLOT_TA_GHOST) {
            visual->SetSecondaryVisualState(KARTVIS_INVISIBLE, 0);
        }
        visual->DispatchEffectRenderByState();
        driver->RenderTimed(KART_RENDER_DRIVER, 1);
        if (kartType > 1) {
            HSD_TObjSetReflectionOffset(postFxU, postFxV);
        }
        driver->RenderTimed(KART_RENDER_KART, 1);
        visual->EndRenderOverride();
        if (kartType > 1) {
            HSD_TObjClearReflectionOffset();
        }
        visual->FlushRenderIfReady();
        driver->RenderTimed(KART_RENDER_TIRES, 1);
        visual->FlushPendingRender();
    }
    visual->SubmitRender();
}

/* Shows the held item on the kart, plays its sound and starts its effect. */
inline void ItemSecondaryLane::Confirm() {
    owner->visual->SetPrimaryItemVisual(itemId, 1);
    owner->audio->PlayItemConfirmSE(itemId);
    owner->driver->itemBus->ApplyItemConfirm(itemId);
}


/* A drift ends: the title statistics count it, then the tires, the engine sound
 * and the second lane's item go back to normal. */
void clCarObject::EndDrift() {
    clRankLog *t;

    if (drifting != 0) {
        if (driftTime >= 5.0f) {
            t = teSingleton<clRankLog>::GetInstance();
            if (t != 0) {
                t->OnDriftEnd(kartSlot, driftTime);
            }
        }
    }
    drifting = 0;
    driftTime = 0.0f;
    movement->unk2D0 = 0;
    movement->jumpBoost = 0;
    visual->SetFullTireStrength(0);
    visual->SetTargetLean(0.0f);
    driver->itemBus->ClearMask(ITEMFX_SHIELD);
    audio->SetMode(KARTAUDIO_GRIP);
    ItemSecondaryLane *sl = secondary.get();
    if (sl->itemId >= 0) {
        switch (sl->itemId) {
        case ITEM_SHIELD:
            sl->Confirm();
            break;
        case ITEM_CAKE:
        case ITEM_NINNIKU:
        case ITEM_POWER_ESA:
        case ITEM_MONSTER_ESA:
        case ITEM_STAR_BANANA:
        case ITEM_MELON:
        case ITEM_OISII_BANANA:
        case ITEM_NIKU:
        case ITEM_PRINCESS_DRINK:
        case ITEM_MIRACLE_KINOKO:
        case ITEM_GENKI_KINOKO:
        case ITEM_WARIO_CAR:
        case ITEM_SHELL_BODY:
        case ITEM_TAMAGO_BODY:
        case ITEM_STAR:
        case ITEM_SPECIAL_COIN_L:
        case ITEM_SPECIAL_COIN_M:
        case ITEM_FAIRY:
        case ITEM_MONSTER_SHIELD:
        /* Ids past ITEM_NO_EQUIP: their g_itemClassTable rows are empty and
         * no name is known for them. */
        case 0xd5:
        case 0xd6:
        case 0xdc:
        case 0xe2:
        case 0xe8:
        case 0xee:
        case 0xf4:
        case 0xfa:
        case 0x101:
        case 0x107:
            sl->Confirm();
            sl->owner->driver->itemBus->SnapshotAndClearSpawnFlags();
            break;
        }
    }
}

/* A drift starts when a hop lands. */
void clCarObject::StartDrift() {
    drifting = 1;
    driftTime = 0.0f;
    movement->jumpBoost = 1;
    audio->SetMode(KARTAUDIO_DRIFT);
    visual->SetFullTireStrength(1);
    visual->SetTargetLean((steerInput < 0.0f) ? 7.0f : -7.0f);
}

/* Pushes the kart away from the point (x, y, z) and pulses the wheel.
 * With heavyResists set (every caller passes 1) a kart under
 * ITEMFX_HEAVY_KINOKO skips the first push. */
void clCarObject::ApplyImpact(int heavyResists, float x, float y, float z) { /* 0x8004B49C size:0x520 */
    Matrix44 mtx;
    mtx.Set(movement->orientation);
    Vec3c d(x - mtx.m[3][0], y - mtx.m[3][1], z - mtx.m[3][2]);
    float len = d.Length();
    if (!steering->HasContent()) {
        float dot = d.x * mtx.m[0][0] + d.y * mtx.m[0][1] + d.z * mtx.m[0][2];
        if (isPlayer == 1) {
            float strength;
            if (dot > 0.0f) {
                strength = -0.6f;
            } else {
                strength = 0.6f;
            }
            StrPcb_GetInstance()->StartPulse(strength, 0xc);
        }
    }
    d.Scale(-(1.0f / len));
    if (!driver->GetItemBus()->HasFlag(ITEMFX_HEAVY_KINOKO) || !(unsigned char)heavyResists) {
        d.Scale(0.2f * len);
        movement->AddImpactClamped(d);
        len = 16.0f - len;
        if (len < 0.0f) {
            len = 1.0f;
        }
        len *= 0.2f;
    } else if (driver->GetItemBus()->HasFlag(ITEMFX_HEAVY_KINOKO) == 1) {
        len = 16.0f - len;
        if (len < 0.0f) {
            len = 1.0f;
        }
        len *= 0.2f;
    }
    Vec3c offset(d.x * len, d.y * len, d.z * len);
    movement->positionOffset = offset;
    Vec3c forward(mtx.m[2][0], mtx.m[2][1], mtx.m[2][2]);
    forward.Scale(2.0f * -forward.Dot(d));
    d.Add(forward);
    movement->AddImpactClamped(d);
}

int clCarObject::CancelItem() { /* 0x8004B430 size:0x6C */
    int ret = driver->CancelHeldItem();
    if (ret != -1 && itemSelect) {
        if (!itemSelect->CancelItem(driver.get())) {
            return -1;
        }
    }
    return ret;
}

/* A hit costs one coin while losesCoins is set (from the start until the
 * result voice plays; never in clCGameYI). */
void clCarObject::LoseHitCoin() {
    if (losesCoins != 0) {
        if (kartSlot != RACESLOT_TA_GHOST) {
            CoinSystem_RemoveCoins(driver.get(), 1);
        } else {
            KartDriver_TakeCoins(driver.get(), 1);
        }
        coinCount = driver->coins;
    }
}

/* Gives the kart an item roll of `count` (or queues it), with the item
 * voice; refused while it holds an item, unless forced. */
unsigned char clCarObject::GrantItem(int count, unsigned char force) { /* 0x8004B394 size:0x9C */
    if (count <= 0) {
        return 0;
    }
    if (!force) {
        if (driver->GetCurrentItemId() >= 0) {
            return 0;
        }
    }
    if (itemSelect) {
        if (!itemSelect->GiveItemOrQueueDrop(driver.get(), count, 1)) {
            return 0;
        }
    }
    audio->PlayVoice(CHARAVOICE_ITEM);
    return 1;
}

/* An item box broken by this kart (clItemBoxResponder): nothing after the
 * goal or while the secondary lane holds the banana train, unibo, pump or
 * magnet (IsReflectLane). The player hears SE_REFLECT_LANE, the debris
 * flies along the kart's travel (10 frames of its velocity, or its heading
 * when standing), the box is counted, and a kart without an item starts
 * the roulette. */
int clCarObject::Respond(float *ox, float *oy, float *oz) { /* 0x8004B140 size:0x254 */
    if (driver->goalReached == 1) {
        return 0;
    }
    if ((unsigned char)secondary->IsReflectLane() == 0) {
        return 0;
    }
    if (isPlayer != 0) {
        audio->PlaySE(SE_REFLECT_LANE);
    }
    KartMovement *mv = movement.get();
    if (mv->velocity.Length() > 0.0f) {
        *ox = 10.0f * ((1.0f / 60.0f) * mv->velocity.x);
        *oy = 10.0f * ((1.0f / 60.0f) * mv->velocity.y);
        *oz = 10.0f * ((1.0f / 60.0f) * mv->velocity.z);
    } else {
        KartMovement *rest = movement.get();
        *ox = rest->previous.m[2][0];
        *oy = rest->previous.m[2][1];
        *oz = rest->previous.m[2][2];
    }
    clRankLog *stats = teSingleton<clRankLog>::GetInstance();
    if (stats != 0) {
        stats->OnItemBoxHit(kartSlot);
    }
    if (driver->GetCurrentItemId() >= 0) {
        return 1;
    }
    if (itemSelect != 0 && itemSelect->StartRouletteSpin(driver.get(), 1, 0) >= 0) {
        stats = teSingleton<clRankLog>::GetInstance();
        if (stats != 0) {
            stats->OnBoxItem(kartSlot, 0);
        }
    }
    RaceVoice_SilenceEntry(GetKartStartSlot(kartSlot));
    return 1;
}

/* The character's CHARAVOICE_ITEM line, when the roulette decides its item
 * (ItemSelect). */
void clCarObject::PlayItemDecidedVoice() { /* 0x8004B118 size:0x28 */
    audio->PlayVoice(CHARAVOICE_ITEM);
}

/* A course object reaching the kart: only a banana or the electric stick
 * (passed on as id 0x11C) counts, and not during an auto run, body damage
 * or a guarded hit. When it lands it starts the body-damage effect: the
 * hop and item lanes cleared, the hit's item event, visual and sound, and a
 * coin lost. Returns 0 when the hit is not taken. */
int clCarObject::HandleObstacleHit(
    ItemObject *evt) { /* 0x8004AE28 size:0x2F0 */
    int eventMode;
    int id;

    if (autoRun->HasZone() == 1) {
        return 0;
    }
    if (stateBlock->damage->IsActive() == 1) {
        return 0;
    }
    if (effectTable->IsHitGuarded() == 1) {
        return 0;
    }
    ItemObject copy = *evt;
    if (evt->kind == ITEM_BANANA) {
        id = ITEM_BANANA;
    } else if (evt->kind == ITEM_DENGEKI_STICK) {
        id = 0x11c;
    } else {
        return 0;
    }
    ItemEffectBus *bus = driver->GetItemBus();
    if (!(unsigned char)bus->MarkItemStruck(id)) {
        return 0;
    }
    switch (stateBlock->TryStart(id, &copy)) {
    case ITEMAPPLY_NO_HIT:
        return 0;
    case ITEMAPPLY_STARTED:
        effectTable->Clear();
        hopping = 0;
        eventMode = effectTable->GetEventMode();
        bus->ApplyItemEventSet(id, eventMode);
        visual->SetSecondaryItemVisual(id, 1);
        audio->PlayHitConfirmSE(id);
        secondary->Clear();
        LoseHitCoin();
        return 1;
    default:
        return 1;
    }
}

/* An item reaching the kart (itemIdArg, or the item's own kind when that is
 * negative). Nothing happens during an auto run, body damage, a guarded hit
 * or the 45 frames after the last item hit; a blocked Boss Galaga still
 * clears its bits. A shield stops it in MarkItemStruck (counted as a shield
 * block while drifting). Otherwise it starts the body-damage effect (the
 * kart stopped, a coin lost, 45 frames of cooldown) or, when that does not
 * start, the item's effect from the effect table. Returns whether it took
 * effect. */
unsigned char clCarObject::ApplyIncomingItem(ItemObject *itemObj, int itemIdArg) { /* 0x8004A918 size:0x510 */
    int id2;
    clRankLog *stats;
    KartMovement *mv;
    int eventMode;

    unsigned char blocked = 0;
    if (autoRun->HasZone() == 1) {
        blocked = 1;
    } else if (stateBlock->damage->IsActive() == 1) {
        blocked = 1;
    } else if (effectTable->IsHitGuarded() == 1) {
        blocked = 1;
    } else if (itemHitCooldown > 0) {
        blocked = 1;
    }
    int id = itemIdArg < 0 ? itemObj->kind : itemIdArg;
    if (blocked == 1) {
        if (id == ITEM_BOSS_GARAGA) {
            /* The item id itself is passed as the mask (bits 0, 1, 3, 5 and
             * 6), not ITEMFX_BOSS_GARAGA. */
            driver->itemBus->ClearMask(ITEM_BOSS_GARAGA);
        }
        return 0;
    }
    ItemEffectBus *bus = driver->GetItemBus();
    if (!(unsigned char)bus->MarkItemStruck(id)) {
        if (drifting == 1) {
            if (bus->HasFlag(ITEMFX_SHIELD) == 1) {
                stats = teSingleton<clRankLog>::GetInstance();
                if (stats != 0 && id < ITEM_COUNT) {
                    stats->OnShieldBlock(kartSlot, (signed char)ItemClass_GetCategory(id));
                }
            }
        }
        return 0;
    }
    stats = teSingleton<clRankLog>::GetInstance();
    if (stats) {
        stats->OnHit(kartSlot);
    }
    switch (stateBlock->TryStart(id, itemObj)) {
    case ITEMAPPLY_NO_HIT:
        return 0;
    case ITEMAPPLY_STARTED:
        effectTable->Clear();
        hopping = 0;
        secondary->Clear();
        bus->ApplyItemEventSet(id, 0);
        visual->SetSecondaryItemVisual(id, 1);
        audio->PlayHitConfirmSE(id);
        LoseHitCoin();
        itemHitCooldown = 0x2d;
        mv = movement.get();
        Car_ScaleSpeed(mv, 0.0f);
        return 1;
    default:
        break;
    }
    switch (effectTable->Apply(id, itemObj, -1)) {
    case ITEMAPPLY_NO_HIT:
        return 0;
    case ITEMAPPLY_STARTED:
        hopping = 0;
        id2 = effectTable->GetEffectItemId();
        secondary->Clear();
        eventMode = effectTable->GetEventMode();
        bus->ApplyItemEventSet(id2, eventMode);
        visual->SetSecondaryItemVisual(id2, 1);
        audio->PlayHitConfirmSE(id2);
        LoseHitCoin();
        return 1;
    default:
        return 0;
    }
}

void clCarObject::PlayHitSE(KartDriver *victim, int channel) { /* 0x8004A8B8 size:0x60 */
    if (audio->IsVoicedItem(channel) && victim != driver.get()) {
        audio->PlayVoice(CHARAVOICE_HIT_RIVAL);
    }
}

/* This kart touching `victim` once the race has started (not while either
 * has fallen off, until the goal voice has played): the driver flinches
 * away from the other kart, the bump sound and voice and a lost coin come
 * at most once in 60 frames (none under ITEMFX_HEAVY_KINOKO or
 * ITEMFX_INVINCIBLE), and the karts push apart. Before the goal an
 * invincible or heavy kart hits a plain one as an item: a hammer hit (ids
 * 0x122 and 0x123) on a kart, a green shell on anything else. Returns
 * whether the race has started. */
unsigned char clCarObject::Collide(KartDriver *victim) { /* 0x8004A238 size:0x680 */
    KartDriver *drv2;

    ItemEffectBus *bus = driver->itemBus;
    unsigned char ok = IsRaceStarted();
    if (ok != 0) {
        if (goalVoicePlayed == 0) {
            if (bus->HasFlag(ITEMFX_REIKONKA) == 1) {
                return 0;
            }
            if (victim->itemBus->HasFlag(ITEMFX_REIKONKA) == 1) {
                return 0;
            }
        }
        float (*rm)[4] = victim->GetKartRootMtx();
        if (!driver->itemBus->HasFlag(ITEMFX_HEAVY_KINOKO | ITEMFX_INVINCIBLE)) {
            Matrix44 mtx;
            mtx.Set(movement->orientation);
            {
                Vec3c d; /* sp+0x8 */
                float x = rm[0][3], y = rm[1][3], z = rm[2][3];
                d.x = x - mtx.m[3][0];
                d.y = y - mtx.m[3][1];
                d.z = z - mtx.m[3][2];
                if (d.x * mtx.v[0] + d.y * mtx.v[1] + d.z * mtx.v[2] > 0.0f) {
                    driver->ReactHitL();
                } else {
                    driver->ReactHitR();
                }
            }
        }
        unsigned char fresh = 0;
        if (bus->nextTarget == 0) {
            if (!driver->itemBus->HasFlag(ITEMFX_HEAVY_KINOKO | ITEMFX_INVINCIBLE)) {
                audio->PlaySE(SE_KART_BUMP);
                audio->PlayVoice(CHARAVOICE_BUMP);
                RaceVoice_SetRivalPair(driver.get(), victim);
                if (kartHitCooldown <= 0) {
                    fresh = 1;
                    clRankLog *rank = teSingleton<clRankLog>::GetInstance();
                    if (rank != 0) {
                        rank->OnKartBump(kartSlot, driver.get(), victim);
                    }
                }
            }
            if (driver->itemBus->HasFlag(ITEMFX_HEAVY_KINOKO) == 1) {
                audio->PlaySE(SE_HEAVY_KINOKO);
            }
            kartHitCooldown = 0x3c;
        }
        bus->nextTarget = victim;
        if (fresh == 1) {
            LoseHitCoin();
        }
        ApplyImpact(1, rm[0][3], rm[1][3], rm[2][3]);
        if (goalVoicePlayed == 1) {
            return 1;
        }
        drv2 = driver.get();
        unsigned char invincible = drv2->itemBus->HasFlag(ITEMFX_INVINCIBLE);
        unsigned char victimInvincible = victim->itemBus->HasFlag(ITEMFX_INVINCIBLE);
        unsigned char heavy = driver->itemBus->HasFlag(ITEMFX_HEAVY_KINOKO);
        unsigned char victimHeavy = victim->itemBus->HasFlag(ITEMFX_HEAVY_KINOKO);
        ItemObject ev; /* the hit, as an item */
        memset(&ev, 0, sizeof(ev));
        Matrix44 mtx2;
        mtx2.Set(movement->orientation);
        float mx = 0.5f * (rm[0][3] + mtx2.m[3][0]);
        float my = 0.5f * (rm[1][3] + mtx2.m[3][1]);
        float mz = 0.5f * (rm[2][3] + mtx2.m[3][2]);
        SetVec(&ev.position, mx, my, mz);
        if (invincible == 1 && victimInvincible == 0) {
            if (victim->slot >= RACESLOT_KART_FIRST && victim->slot <= RACESLOT_KART_LAST) {
                ev.kind = ITEM_HAMMER_M;
                victim->hitReaction->ApplyIncomingItem(&ev, 0x122);
            } else {
                ev.kind = ITEM_MIDORI_KOURA;
                victim->hitReaction->ApplyIncomingItem(&ev, -1);
            }
        } else if (invincible == 0 && victimInvincible == 1) {
            ev.kind = ITEM_HAMMER_M;
            ApplyIncomingItem(&ev, -1);
        } else if (heavy == 1 && victimHeavy == 0) {
            if (victim->slot >= RACESLOT_KART_FIRST && victim->slot <= RACESLOT_KART_LAST) {
                ev.kind = ITEM_HAMMER_M;
                victim->hitReaction->ApplyIncomingItem(&ev, 0x123);
            } else {
                ev.kind = ITEM_MIDORI_KOURA;
                victim->hitReaction->ApplyIncomingItem(&ev, -1);
            }
        } else if (heavy == 0 && victimHeavy == 1) {
            ev.kind = ITEM_HAMMER_M;
            ApplyIncomingItem(&ev, 0x123);
        }
        return 1;
    }
    return ok;
}

/* Uses the item in hand (a triple mushroom as a dash mushroom), but not in
 * an auto run, under ITEMFX_ITEM_FUUIN or during body damage. The secondary
 * handler can swallow the use (1) or make it the strong one (2); a distance
 * under 0.1 makes it the close one. The use is counted in the title stats.
 * Returns whether the item was used. */
unsigned char clCarObject::UseItem(int item, float distance) { /* UseItem__11clCarObjectFif */

    if (autoRun->HasZone() == 1) {
        return 0;
    }
    if (driver->itemBus->HasFlag(ITEMFX_ITEM_FUUIN) == 1) {
        return 0;
    }
    if (stateBlock->damage->IsActive() == 1) {
        return 0;
    }
    if (item == ITEM_TRIPLE_KINOKO) {
        item = ITEM_DASH_KINOKO;
    }
    if (!driver->CanReceiveItem(1)) {
        return 0;
    }
    int effect = (secondary.get())->Handle(item);
    if (effect == 1) {
        return 0;
    }
    unsigned char strong = 0;
    unsigned char close = 0;
    if (effect == 2) {
        strong = 1;
    }
    if (distance < 0.1f) {
        close = 1;
    }
    if (!driver->UseItem(strong, close)) {
        return 0;
    }
    clRankLog *log = teSingleton<clRankLog>::GetInstance();
    if (log != 0 && item < ITEM_COUNT) {
        log->OnItemUsed(kartSlot, (signed char)ItemClass_GetCategory(item));
    }
    return 1;
}

extern "C" void DebugOverlay_KartPhysicsForLocalPlayer() {
    if (g_playerCarObject != 0) {
        g_playerCarObject->movement->DrawDebugOverlay();
    }
}

void clCarObject::PlayBestLapVoice() { /* PlayBestLapVoice__11clCarObjectFv */
    audio->PlayVoice(CHARAVOICE_WIN);
}

void clCarObject::PlayOvertakeVoice() { /* PlayOvertakeVoice__11clCarObjectFv */
    if (g_overtakeVoiceIndexInit == 0) {
        g_overtakeVoiceIndex = 0;
        g_overtakeVoiceIndexInit = 1;
    }
    g_overtakeVoiceIndex = WrapInRange(g_overtakeVoiceIndex + 1, 0, 1);
    audio->PlayVoice(g_overtakeVoices[g_overtakeVoiceIndex]);
}

/* The goal voice: the win line for first place, else Mametch's own goal
 * line or everyone else's CHARAVOICE_BLOWN_UP. Coins stop being lost. */
void clCarObject::PlayGoalVoice(int rank) { /* PlayGoalVoice__11clCarObjectFi */
    int line;
    if (driver->chara == CHARA_MAMETCH) {
        if (rank == 0) {
            line = CHARAVOICE_WIN;
        } else {
            line = CHARAVOICE_GOAL_MAMETCH;
        }
    } else {
        if (rank == 0) {
            line = CHARAVOICE_WIN;
        } else {
            line = CHARAVOICE_BLOWN_UP;
        }
    }
    audio->PlayVoice(line);
    goalVoicePlayed = 1;
    losesCoins = 0;
}

void clCarObject::SetReverse(int v) { /* SetReverse__11clCarObjectFi */
    movement->SetReverse(v);
}

/* The wheel shakes when the kart is hit. */
void clCarObject::ShakeWheel() {
    if (isPlayer != 0) {
        StrPcb_GetInstance()->StartShake(0xc, 2, -1.0f);
    }
}

/* Cleared when the kart finishes or the demo ends: the wheel's force
 * feedback and the other player-only effects stop for this kart. */
void clCarObject::SetIsPlayer(unsigned char on) {
    isPlayer = on;
}

/* The first-person (driver seat) view, unlocked at 4000 coin mileage: the
 * player's button switches it on and off; the race modes switch it off at
 * the goal. While it is on, the player's kart, its shadow, its effects and
 * the items it carries are not drawn. */
void clCarObject::ToggleFirstPersonView() {
    if (isPlayer != 0) {
        if (firstPersonView == 1) {
            firstPersonView = 0;
        } else {
            firstPersonView = 1;
        }
        camera->SetFirstPersonView(firstPersonView);
    }
}
