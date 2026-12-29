/* The kart driver's items and set-up, .text 0x8003DCD4..0x80045E20: the item
 * handlers and effect state, then KartDriver::InitFull's parts (item use,
 * reactions, joints, the per-frame item state machine, the constructor),
 * the destructor and the display block constructor. One unit: the parts
 * share one float literal pool (tools/float_pool_bounds.py).
 * The state machine calls KartDriver::TickKlaxon out of line: five compiled-out
 * assertions there (ASSUMED) make it too heavy to auto-inline (four were
 * enough while the HomingMarker calls were free functions). */
/* The kart driver's C++ member objects (KartDriver::InitFull constructs
 * them) are declared first, so the C parts below find the tags defined. */
#include "game/KartItem.h"
#include "game/types/RaceContextArray.h"
#include "game/HomingMarker.h"
#include "game/types/clCamera.h"
#include "game/types/ItemClassRow.h"
#include "game/MtxTranslationInline.h"
#include "game/Scene3D.h"
#include "game/GameIds.h"
#include "game/ItemObjectManager.h"
#include "game/types/clCarObject.h"
#include "game/types/ISESlot.h"
#include "game/RaceSound.h"
#include "game/miyazakishare/DListUtil.h"
#include "game/voice/RaceVoice.h"
struct KartDriver;
#include "game/types/RearTargetPicker.h"
#include "game/types/clFAllDisp.h"
#include "game/types/clMslDisp.h"
#include "game/types/clRubDisp.h"
#include "game/types/clRubStar.h"
#include "game/types/clNormal3D.h"
#include "game/ItemEffectBusPrivate.h"
#include "game/types/KartTireFX.h"
#include "game/types/ItemUseStats.h"
#include "game/clGame.h"
#include "game/types/KartAnimId.h"
#include "game/types/KartDriver.h"
#include "game/PathCursor.h"
#include "game/clNormal3D.h"
#include "game/types/MtxTypes.h"
#include "game/types/HSD_JObj.h"
#include "game/types/Vec.h"
#include "sysdolphin/baselib/debug.h"
#include "sysdolphin/baselib/jobj.h"
#include "game/ItemEffectState.h"
#include "game/types/mtx_fns.h"
#include "game/ItemObjectAccess.h"
#include "game/ItemTracker.h"
#include "game/types/RearTarget.h"
#include "game/car.h"
#include "game/speed_curves.h"
#include "game/types/CharacterData.h"
#include "game/ItemClassTable.h"
#include "game/KartJointData.h"
#include "game/types/Quat.h"
#include "game/Cull_SphereInFrustum.h"
#include "game/types/ScopedTimer.h"
#include "game/types/KartModelFiles.h"
#include "game/BootDispatcher.h"
#include "game/shadow.h"
#include "game/types/clShadow.h"
#include "game/types/size_t.h"
#include "game/types/operator_new.h"

extern "C" {
/* ASSUMED: compiled-out assertions in KartDriver::TickKlaxon (the
 * conditions cannot be recovered); with five the state machine no longer
 * auto-inlines it. The state machine is big, so its inline limit is halved
 * to 256 (tools/inltrace.py): with the assertions TickKlaxon's estimate is 257,
 * ClearCurrentItem (162) included. Four were enough while the HomingMarker
 * calls in ClearCurrentItem were free functions (a member call weighs one
 * node less). The original probably had a few real statements or calls
 * here instead. */
#define KARTITEM_ASSERT(cond) ((void)0)

/* The unit's .rodata (0x802E9F80..0x802EAF00), still as objects cut by value
 * (tools/data2c.py). The functions reach them through the unit's .rodata
 * anchor. */
/* The model file tables. Their strings are literals: the compiler places an
 * initializer's literals in .rodata while it parses it, which is where the
 * target has them (0x802EA37C..0x802EAC60). */
/* 118 item kinds (ITEM_*) in an order of their own, green shell, banana,
 * tornado, ..., then two zeros. Nothing reads it. */
static unsigned char s_unreadItemOrder[120] = { 0x3D, 0x32, 0x4E, 0x3E, 0x6D, 0x3F, 0x33, 0x6C, 0x52, 0x50, 0x39, 0x40, 0x3A, 0x2B, 0x5D, 0x5C, 0x5B, 0x2D, 0x2C, 0x46, 0x4A, 0x08, 0x71, 0x72, 0x69, 0x5A, 0x2E, 0x2F, 0x30, 0x31, 0x74, 0x54, 0x6E, 0x73, 0x29, 0x59, 0x17, 0x1A, 0x1C, 0x1B, 0x19, 0x1D, 0x22, 0x23, 0x55, 0x5E, 0x3C, 0x24, 0x5F, 0x60, 0x02, 0x01, 0x44, 0x43, 0x26, 0x25, 0x4D, 0x15, 0x78, 0x0A, 0x56, 0x0C, 0x42, 0x1F, 0x41, 0x12, 0x6F, 0x14, 0x3B, 0x1E, 0x75, 0x0B, 0x51, 0x0D, 0x4C, 0x20, 0x38, 0x09, 0x77, 0x11, 0x7A, 0x16, 0x47, 0x03, 0x58, 0x18, 0x48, 0x10, 0x37, 0x06, 0x34, 0x13, 0x2A, 0x0E, 0x76, 0x04, 0x05, 0x61, 0x27, 0x6B, 0x28, 0x6A, 0x07, 0x79, 0x0F, 0x21, 0x4F, 0x53, 0x65, 0x4B, 0x57, 0x45, 0x70, 0x67, 0x66, 0x62, 0x68, 0x63, 0x00, 0x00 };
/* Each character's shadow model, and the one of its original kart. */
static const char *sShadowFiles[CHARA_COUNT] = {
    "mario_shadow.dat",
    "luigi_shadow.dat",
    "wario_shadow.dat",
    "peach_shadow.dat",
    "koopa_shadow.dat",
    "kinopio_shadow.dat",
    "donkey_shadow.dat",
    "yoshi_shadow.dat",
    "pacman_shadow.dat",
    "mspacman_shadow.dat",
    "monster_shadow.dat",
    "waluigi_shadow.dat",
    "mametch_shadow.dat"
};
static const char *sSpShadowFiles[CHARA_COUNT] = {
    "mario_sp_shadow.dat",
    "luigi_sp_shadow.dat",
    "wario_sp_shadow.dat",
    "peach_sp_shadow.dat",
    "koopa_sp_shadow.dat",
    "kinopio_sp_shadow.dat",
    "donkey_sp_shadow.dat",
    "yoshi_sp_shadow.dat",
    "pacman_sp_shadow.dat",
    "mspacman_sp_shadow.dat",
    "monster_sp_shadow.dat",
    "waluigi_sp_shadow.dat",
    "mametch_sp_shadow.dat"
};
/* Each character's handlebar and its three tambourine parts, which take
 * the place of parts 0, 5, 10 and 15 in the WC challenge (KartDriver::InitFull). */
static const char *sHandleFiles[CHARA_COUNT][4] = {
    "mario_b_handle.dat",
    "mario_b_tamb_cen.dat",
    "mario_b_tamb_l.dat",
    "mario_b_tamb_r.dat",
    "luigi_b_handle.dat",
    "luigi_b_tamb_cen.dat",
    "luigi_b_tamb_l.dat",
    "luigi_b_tamb_r.dat",
    "wario_b_handle.dat",
    "wario_b_tamb_cen.dat",
    "wario_b_tamb_l.dat",
    "wario_b_tamb_r.dat",
    "peach_b_handle.dat",
    "peach_b_tamb_cen.dat",
    "peach_b_tamb_l.dat",
    "peach_b_tamb_r.dat",
    "koopa_b_handle.dat",
    "koopa_b_tamb_cen.dat",
    "koopa_b_tamb_l.dat",
    "koopa_b_tamb_r.dat",
    "kinopio_b_handle.dat",
    "kinopio_b_tamb_cen.dat",
    "kinopio_b_tamb_l.dat",
    "kinopio_b_tamb_r.dat",
    "donkey_b_handle.dat",
    "donkey_b_tamb_cen.dat",
    "donkey_b_tamb_l.dat",
    "donkey_b_tamb_r.dat",
    "yoshi_b_handle.dat",
    "yoshi_b_tamb_cen.dat",
    "yoshi_b_tamb_l.dat",
    "yoshi_b_tamb_r.dat",
    "pacman_b_handle.dat",
    "pacman_b_tamb_cen.dat",
    "pacman_b_tamb_l.dat",
    "pacman_b_tamb_r.dat",
    "mspacman_b_handle.dat",
    "mspacman_b_tamb_cen.dat",
    "mspacman_b_tamb_l.dat",
    "mspacman_b_tamb_r.dat",
    "monster_b_handle.dat",
    "monster_b_tamb_cen.dat",
    "monster_b_tamb_l.dat",
    "monster_b_tamb_r.dat",
    "waluigi_b_handle.dat",
    "waluigi_b_tamb_cen.dat",
    "waluigi_b_tamb_l.dat",
    "waluigi_b_tamb_r.dat",
    "mametch_b_handle.dat",
    "mametch_b_tamb_cen.dat",
    "mametch_b_tamb_l.dat",
    "mametch_b_tamb_r.dat"
};
/* The robot driver's motion models (s_specialCharacterEntries). */
static const char *sRoboMarioMotionFiles[49] = {
    "robo_mario_handle.dat",
    "robo_mario_item_handle.dat",
    "robo_mario_item_handle.dat",
    0,
    0,
    "robo_mario_tamb_cen.dat",
    "robo_mario_item_pa_tamb.dat",
    "robo_mario_item_goo_tamb.dat",
    0,
    0,
    "robo_mario_tamb_l.dat",
    "robo_mario_item_pa_tamb_l.dat",
    "robo_mario_item_goo_tamb_l.dat",
    0,
    0,
    "robo_mario_tamb_r.dat",
    "robo_mario_item_pa_tamb_r.dat",
    "robo_mario_item_goo_tamb_r.dat",
    0,
    0,
    0,
    0,
    0,
    "robo_mario_item_attack.dat",
    "robo_mario_jump.dat",
    "robo_mario_item_jump.dat",
    0,
    0,
    "robo_mario_item_b_attack.dat",
    "robo_mario_turbo_lv1.dat",
    "robo_mario_item_turbo_lv1.dat",
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0
};
static CharacterData s_specialCharacterEntries[2] = {
    { 0, "robo_mario_hyouji_b.dat", "robo_mario_bone_a.dat", "robo_mario_bone_b.dat", 0, 0, sRoboMarioMotionFiles, 0.0f, 0, { 0 }, 0.0f, 0, { 0 } },
    { 0, "robo_mario_hyouji_w.dat", "robo_mario_bone_a.dat", "robo_mario_bone_b.dat", 0, 0, sRoboMarioMotionFiles, 0.0f, 0, { 0 }, 0.0f, 0, { 0 } },
};
/* The robot driver's joint names KartDriver::InitFull looks up. */
const char *g_jointNameInfo = "chara_robo_mario_info_null_joint";
const char *g_jointNameHandNull = "chara_robo_mario_r_hand_null_joint";
const char *g_jointNameHandGoo = "chara_robo_mario_hand_goo_joint";
const char *g_jointNameHandPa = "chara_robo_mario_hand_pa_joint";
const char *g_jointNameHead = "chara_robo_mario_head_null_joint";
/* The bazooka of KartDriver::InitFull. */
static const char sBazookaModelFile[] = "item_bazooka.dat";
static const char sBazookaItemJoint[] = "item_bazooka_item_position_joint";
static const char sBazookaBananaJoint[] = "item_bazooka_banana_joint";
static const char sBazookaPoisonBananaJoint[] = "item_bazooka_doku_banana_joint";
static const char sBazookaDashMushroomJoint[] = "item_bazooka_dash_kinoko_joint";
static const char sBazookaKillerJoint[] = "item_bazooka_killer_joint";

struct ItemEffectBus;

struct HSD_JObj;
float (*KartDriver_GetJointByIdx(KartDriver *driver, int idx))[4];

typedef struct HSD_AObj HSD_AObj;
typedef struct HSD_DObj HSD_DObj;
typedef struct HSD_RObj HSD_RObj;

extern const char *g_jointNameInfo,*g_jointNameHandNull,*g_jointNameHandGoo,*g_jointNameHandPa,*g_jointNameHead;
}

/* Defined below. */
extern "C" void SetAnimState(void *obj, int state, int param, unsigned char loop, float speed, float blendIn, float blendOut, float weight);

/* The item-use counters (was ItemUseStats.c after this file: its .data, the
 * two switch tables of the inline category steps, starts four-byte aligned
 * right behind this file's .data). */
void ItemUseStats::RegisterUse()
{
    used = 1;
    IncrementCategory(ItemClass_LookupBounded(itemId)->category);
}

void ItemUseStats::DecrementForItem(int itemId)
{
    DecrementCategory(ItemClass_LookupBounded(itemId)->category);
}

int ItemUseStats::GetCountThrown()
{
    return thrown;
}

int ItemUseStats::GetCountSelfUse()
{
    return selfUse;
}

int ItemUseStats::GetCountDropped()
{
    return dropped;
}

int ItemUseStats::GetCountHammer()
{
    return hammer;
}

int ItemUseStats::GetUsedItemId()
{
    if (used == 1) {
        return itemId;
    }
    return -1;
}

int ItemUseStats::GetEquippedItemId()
{
    if (equipped == 1) {
        return itemId;
    }
    return -1;
}

void ItemUseStats::Increment(int category)
{
    IncrementCategory(category);
}

void ItemUseStats::Decrement(int category)
{
    DecrementCategory(category);
}

extern "C" ItemClassRow *GetItemDataEntry_Bounded(int id)
{
    return ItemClass_LookupBounded(id);
}

/* The two constructors (empty and full). The full one then builds the models
 * and parts in KartDriver::InitFull. */
KartDriver::KartDriver()
{
    Init();
}

KartDriver::KartDriver(int disp, int chara, void *start, int slot, int a22C, int kartType)
{
    Init();
    InitFull(disp, chara, (float (*)[4])start, slot, a22C, kartType);
}

/* 0x80045B50: clears the members; both constructors above run it first. */
void KartDriver::Init()
{
    int i;

    model = 0;
    lodMid = 0;
    lodFar = 0;
    driver = 0;
    animation = 0;
    other = 0;
    homingMarker = 0;
    for (int i = 0; i < 4; i++) wheel[i] = 0;
    for (int i = 0; i < 4; i++) ground[i] = 0;
    engine = 0;
    mufflerL = 0;
    mufflerR = 0;
    handNull = 0;
    teresa = 0;
    info = 0;
    head = 0;
    fireJoint = 0;
    headHappyJoint = 0;
    headNormalJoint = 0;
    headSadJoint = 0;
    positionJoint = 0;
    suspensionJoint = 0;
    baseRotZ = 0.0f;
    propellerJoint = 0;
    wingJoint = 0;
    wallHitTimer = 0;
    ponytail = 0;
    ponytailJoint = 0;
    steering = 0.0f;
    smoothSteering = 0.0f;
    turnBlend = 0.0f;
    dt = 0.0f;
    animStep = 1.0f;
    blendStep = 0.0f;
    stateBlend = 0.0f;
    speed = 0.0f;
    returnBlend = 0.0f;
    animFrame = 0.0f;
    frameEnd = 60.0f;
    currentState = KARTANIM_HANDLE;
    animLoop = 1;
    holdPose = HOLDPOSE_EMPTY;
    face = 0;
    lastFace = -1;
    previousState = currentState;
    contextSlot = -1;
    unk230 = 1;
    refusesItems = 0;
    iseActive = 0;
    noItems = 0;
    noItemsClearPending = 0;
    effectPhase = 0;
    SetGoalReached(0);
    currentISESlot = -1;
    currentItemId = -1;
    throwBack = 0;
    itemKind = ITEMTARGET_NONE;
    finished = 0;
    SetParticipantIndex(-1);
    lap = 0x3E7;
    rankFixed = 0;
    rank = 0;
    raceSlot = 0;
    effectsEnabled = 0;
    coins = 0;
    localPlayer = 0;
    turnTransition = 1.0f;
    turnBank = KARTANIM_TAMB_CEN;
    velocity[0] = 0.0f;
    velocity[1] = 0.0f;
    velocity[2] = 0.0f;
    chargeIconPending = 0;
    itemBus = 0;
    hitReaction = 0;
    shadow = 0;
    accessory = 0;
    targetPicker = 0;
    itemStats = 0;
    playerName[0] = 0;
    SetRankIcon(-1);
    fAllDisp = 0;
    mslDisp = 0;
    itemSelect = 0;
    visible = -1;
    freezeAnim = 0;
    spinAngle = 0.0f;
    spinFrame = -1;
    for (int j = 0; j < 10; j++) {
        seSlots[j] = new ISESlot();
    }
    for (i = 0; i < 49; i++) {
        parts[i] = 0;
    }
}

inline void KartDriver::DetachModel()
{
    clShadow *camera = g_raceCamera;
    if (camera != 0 && shadow != 0) {
        camera->DeleteObject(shadow->GetRootJObj());
    }
}

/* 0x80045950: releases the kart's scene objects, effect slots and helpers
 * (deleted through their virtual destructors) and unbinds the race slot. */
KartDriver::~KartDriver()
{
    DetachModel();
    delete lodFar;
    delete lodMid;
    delete model;
    delete driver;
    delete animation;
    delete other;
    delete homingMarker;
    delete itemBus;
    delete shadow;
    delete tireFX;
    delete targetPicker;
    delete ponytail;
    delete itemStats;
    delete fAllDisp;
    delete mslDisp;
    delete rubDisp;
    delete rubStar;
    for (int i = 0; i < 10; i++) {
        delete seSlots[i];
    }
    for (int i = 0; i < 49; i++) {
        delete parts[i];
    }
    delete accessory;
    accessory = 0;
    RaceSlot_SetDriverPtr((int)raceSlot, 0);
}

/* The joints and extras only some characters have (suspension, propeller,
 * wing, bar, ponytail), and the resting heights of engine and body. */
inline void KartDriver::FindSpecialJoints(int characterId, int kartType) {
    if (kartType == KART_ORIGINAL || kartType == KART_ORIGINAL_ENHANCED)
        positionJoint = model->ResolveJointByName(mario_cart_position_joint[characterId]);
    else
        positionJoint = 0;
    if (chara == CHARA_WALUIGI) {
        if (kartType == KART_ORIGINAL || kartType == KART_ORIGINAL_ENHANCED)
            suspensionJoint = model->ResolveJointByName("waluigi_cart_Suspension_joint");
        else
            suspensionJoint = 0;
    } else
        suspensionJoint = 0;
    if (chara == CHARA_BLINKY) {
        if (kartType == KART_ORIGINAL || kartType == KART_ORIGINAL_ENHANCED) {
            propellerJoint = model->ResolveJointByName("monster_cart_propeller_joint");
            wingJoint = model->ResolveJointByName("monster_cart_wing_joint");
        } else {
            wingJoint = 0;
            propellerJoint = 0;
        }
    } else {
        wingJoint = 0;
        propellerJoint = 0;
    }
    baseRotZ = 0.0f;
    if (chara == CHARA_MAMETCH) {
        if (kartType == KART_ORIGINAL || kartType == KART_ORIGINAL_ENHANCED)
            barJoint = model->ResolveJointByName("mametch_cart_bar_joint");
        else
            barJoint = 0;
    } else
        barJoint = 0;
    bouncePhase = 0.0f;
    if (chara == CHARA_PEACH) {
        ponytailJoint = driver->ResolveJointByName("chara_peach_pony_null_joint");
        ponytail = new clNormal3D("peach_pony.dat", 0);
        ponytail->SetAnimLoop(0.0f, 0, 1.0f, 0.0f, 30.0f);
    } else {
        ponytailJoint = 0;
        ponytail = 0;
    }
    if (headHappyJoint) driver->HideJObj(headHappyJoint, JOBJ_HIDDEN);
    if (headNormalJoint) driver->ShowJObj(headNormalJoint, JOBJ_HIDDEN);
    if (headSadJoint) driver->HideJObj(headSadJoint, JOBJ_HIDDEN);
    engineRestY = KartDriver_GetJointByIdx(this, KARTJOINT_ENGINE)[1][3];
    bodyRestY = KartDriver_GetJointByIdx(this, KARTJOINT_BODY)[1][3];
    sway = 1.0f;
    swayPhase = 0.0f;
}

inline void KartDriver::FindHandJoints(int characterId) {
    if (chara == CHARA_MAMETCH) {
        handGoo = 0;
        handPa = 0;
        headHappyJoint = driver->ResolveJointByName("hchara_mametch_haed_happy_joint");
        headNormalJoint = driver->ResolveJointByName("chara_mametch_haed_normal_joint");
        headSadJoint = driver->ResolveJointByName("chara_mametch_haed_sad_joint");
    } else {
        handGoo = driver->ResolveJointByName(chara_mario_hand_goo_joint[characterId]);
        handPa = driver->ResolveJointByName(chara_mario_hand_pa_joint[characterId]);
        headHappyJoint = 0;
        headNormalJoint = 0;
        headSadJoint = 0;
    }
}

inline void KartDriver::FindBaseJoints(int characterId) {
    info = driver->ResolveJointByName(mario_cart_info_null_joint[characterId]);
    head = driver->ResolveJointByName(chara_mario_head_null_joint[characterId]);
    handNull = driver->ResolveJointByName(chara_mario_r_hand_null_joint[characterId]);
}



/* Loads everything a racing kart needs: kart (with its middle and far
 * models unless an original kart), driver, bones, all 49 animations, the
 * joints, item effects, shadow, the bazooka, tyre effects, the rear-target
 * picker, and for a local player the HUD parts. The rival CPU kart of the
 * RB challenge is a gold-kart Mario with its own character entry (the
 * second one from round 4). */
int KartDriver::InitFull(int id, int characterId, float (*matrix)[4], int slot, int a22C, int kartType) {
    VoiceSystem_BindKartDriver(slot, id, characterId, this);
    int special = -1;
    if (g_cupId == CUP_RB_CHALLENGE && id == RACESLOT_CPU_KART) {
        characterId = CHARA_MARIO;
        special = (g_roundIndex >= 4) ? 1 : 0;
    }
    int heap = HeapStats_DumpForTag("driver", 0);
    KartModelFiles *model;
    CharacterData *character;
    if (special >= 0) {
        model = GetKartModelNameEntry(characterId, KART_GOLD);
        character = &s_specialCharacterEntries[special];
    } else {
        model = GetKartModelNameEntry(characterId, kartType);
        character = GetCharacterDataEntry(characterId);
    }
    this->slot = id;
    chara = characterId;
    this->model = new clNormal3D(model->full, 0);
    driver = new clNormal3D(character->driver_model, 0);
    animation = new clNormal3D(character->bone_model, 0);
    other = new clNormal3D(character->bone_b_model, 0);
    homingMarker = new HomingMarker(this);
    this->a22C = a22C;
    rank = slot;
    raceSlot = slot;
    lapSegment = 0;
    if (!this->model || !driver || !animation || !other)
        return 0;
    if (kartType == KART_ORIGINAL || kartType == KART_ORIGINAL_ENHANCED) {
        lodMid = 0;
        lodFar = 0;
    } else {
        lodMid = new clNormal3D(model->mid, 0);
        lodFar = new clNormal3D(model->low, 0);
    }
    RaceSlot_SetDriverPtr(raceSlot, this);
    if ((int)raceSlot == g_kartStartSlot)
        localPlayer = 1;
    else
        localPlayer = 0;
    matrixSource = matrix;
    contextSlot = GetRaceContextPtr()->AllocDriver(id, characterId, (float(*)[3][4])matrix, this, slot);
    this->model->BindMatrixSource(matrix, 0);
    driver->BindMatrixSource(matrix, 0);
    driver->DriveAnimAndSkin(0.0f, 1.0f, 0);
    for (int i = 0; i < 49; ++i) {
        if (g_cupId != CUP_WC_CHALLENGE) {
            if (character->anims[i])
                parts[i] = new clNormal3D(character->anims[i], 0);
            else
                parts[i] = 0;
        } else {
            if (i == 0)
                parts[i] = new clNormal3D(sHandleFiles[characterId][0], 0);
            else if (i == 5)
                parts[i] = new clNormal3D(sHandleFiles[characterId][1], 0);
            else if (i == 10)
                parts[i] = new clNormal3D(sHandleFiles[characterId][2], 0);
            else if (i == 15)
                parts[i] = new clNormal3D(sHandleFiles[characterId][3], 0);
            else if (character->anims[i])
                parts[i] = new clNormal3D(character->anims[i], 0);
            else
                parts[i] = 0;
        }
    }
    animation->DriveAnimAndSkin(30.0f, 0.0f, parts[0]);
    BlendRoots(driver->GetRootJObj());
    HeapStats_DumpForTag("model", heap);
    FindModelJoints(characterId);
    if (special >= 0) {
        info = driver->ResolveJointByName(g_jointNameInfo);
        head = driver->ResolveJointByName(g_jointNameHead);
        handNull = driver->ResolveJointByName(g_jointNameHandNull);
        handFinJoint = 0;
        handGoo = driver->ResolveJointByName(g_jointNameHandGoo);
        handPa = driver->ResolveJointByName(g_jointNameHandPa);
        fireJoint = 0;
        headHappyJoint = 0;
        headNormalJoint = 0;
        headSadJoint = 0;
    } else {
        FindBaseJoints(characterId);
        handFinJoint = driver->ResolveJointByName(chara_mario_hand_fin_joint[characterId]);
        if (chara == CHARA_BOWSER)
            fireJoint = driver->ResolveJointByName("chara_koopa_fire_null_joint");
        else
            fireJoint = 0;
        FindHandJoints(characterId);
    }
    itemBus = new ItemEffectBus(this);
    FindSpecialJoints(characterId, kartType);
    if (g_raceCamera) {
        if (kartType == KART_ORIGINAL || kartType == KART_ORIGINAL_ENHANCED)
            shadow = new clNormal3D(sSpShadowFiles[characterId], 0);
        else
            shadow = new clNormal3D(sShadowFiles[characterId], 0);
        clShadow *camera = g_raceCamera;
        camera->AddObject(shadow->GetRootJObj());
    } else
        shadow = 0;
    accessory = new clNormal3D(sBazookaModelFile, 0);
    if (accessory) {
        showAccessory = 0;
        equipTimer = 0;
        bazookaItemJoint = accessory->ResolveJointByName(sBazookaItemJoint);
        bazookaBananaJoint = accessory->ResolveJointByName(sBazookaBananaJoint);
        bazookaPoisonBananaJoint = accessory->ResolveJointByName(sBazookaPoisonBananaJoint);
        bazookaDashMushroomJoint = accessory->ResolveJointByName(sBazookaDashMushroomJoint);
        bazookaKillerJoint = accessory->ResolveJointByName(sBazookaKillerJoint);
    }
    if (localPlayer == 1) {
        fAllDisp = new clFAllDisp();
        mslDisp = new clMslDisp();
        clFAllDisp *all = fAllDisp;
        if (all) {
            all->x = 390.0f;
            all->y = 350.0f;
        }
        clMslDisp *msl = mslDisp;
        if (msl) {
            msl->x = 310.0f;
            msl->y = 180.0f;
        }
    } else {
        fAllDisp = 0;
        mslDisp = 0;
    }
    tireFX =
        new KartTireFX(characterId, kartType, wheel[0], wheel[1], wheel[2], wheel[3]);
    if (tireFX)
        tireFX->SetStage(0);
    targetPicker = new RearTargetPicker(this);
    itemStats = new ItemUseStats(this);
    if (localPlayer != 0) {
        rubDisp = new clRubDisp();
        rubStar = new clRubStar();
    } else {
        rubDisp = 0;
        rubStar = 0;
    }
    rubDispId = -1;
    return 1;
}

/* Copies the animation pose to the drawn model. */
inline void KartDriver::ApplyPose() {
    driver->BlendOrCopyTimed(animation->GetRootJObj(), driver->GetRootJObj(), 0.0f, 0);
}

/* Copies the animation pose to the root `to`. */
void KartDriver::BlendRoots(HSD_JObj *to) {
    driver->BlendOrCopyTimed(animation->GetRootJObj(), to, 0.0f, 0);
}

/* The lighter set for a kart that only shows (menus, demos): one
 * animation, no far models, bazooka, rear-target picker or HUD parts. */
int KartDriver::InitModels(int id, int characterId, float (*matrix)[4], int slot, int unused, int kartType) {
    int heap = HeapStats_DumpForTag("driver", 0);
    KartModelFiles *model = GetKartModelNameEntry(characterId, kartType);
    CharacterData *character = GetCharacterDataEntry(characterId);
    this->slot = id;
    chara = characterId;
    this->model = new clNormal3D(model->full, 0);
    driver = new clNormal3D(character->driver_model, 0);
    animation = new clNormal3D(character->bone_model, 0);
    other = new clNormal3D(character->bone_b_model, 0);
    rank = slot;
    raceSlot = slot;
    if (!this->model || !driver || !animation || !other) return 0;
    RaceSlot_SetDriverPtr(raceSlot, this);
    if ((int)raceSlot == g_kartStartSlot)
        localPlayer = 1;
    else
        localPlayer = 0;
    matrixSource = matrix;
    contextSlot = GetRaceContextPtr()->AllocDriver(id, characterId, (float (*)[3][4])matrix, this, slot);
    this->model->BindMatrixSource(matrix, 0);
    driver->BindMatrixSource(matrix, 0);
    driver->DriveAnimAndSkin(0.0f, 1.0f, 0);
    for (int i = 0; i < 49; ++i) {
        if (i == 0)
            parts[i] = new clNormal3D(character->anims[i], 0);
        else
            parts[i] = 0;
    }
    freezeAnim = 1;
    animation->DriveAnimAndSkin(30.0f, 0.0f, parts[0]);
    ApplyPose();
    HeapStats_DumpForTag("model", heap);
    FindModelJoints(characterId);
    FindBaseJoints(characterId);
    handFinJoint = 0;
    fireJoint = 0;
    positionJoint = 0;
    suspensionJoint = 0;
    propellerJoint = 0;
    baseRotZ = 0.0f;
    wingJoint = 0;
    barJoint = 0;
    bouncePhase = 0.0f;
    FindHandJoints(characterId);
    itemBus = new ItemEffectBus(this);
    FindSpecialJoints(characterId, kartType);
    if (g_raceCamera) {
        shadow = new clNormal3D(sShadowFiles[characterId], 0);
        clShadow *camera = g_raceCamera;
        camera->AddObject(shadow->GetRootJObj());
    } else
        shadow = 0;
    accessory = 0;
    fAllDisp = 0;
    mslDisp = 0;
    tireFX = new KartTireFX(characterId, kartType, wheel[0], wheel[1], wheel[2], wheel[3]);
    if (tireFX) tireFX->SetStage(0);
    targetPicker = 0;
    itemStats = new ItemUseStats(this);
    rubDisp = 0;
    rubStar = 0;
    rubDispId = -1;
    return 1;
}

/* The kart model's wheel, ground, engine, body, muffler and teresa joints. */
void KartDriver::FindModelJoints(int characterId) {
    wheel[0] = model->ResolveJointByName(mario_cart_tire_fl_joint[characterId]);
    wheel[1] = model->ResolveJointByName(mario_cart_tire_fr_joint[characterId]);
    wheel[2] = model->ResolveJointByName(mario_cart_tire_rl_joint[characterId]);
    wheel[3] = model->ResolveJointByName(mario_cart_tire_rr_joint[characterId]);
    ground[0] = model->ResolveJointByName(mario_cart_ground_fl_joint[characterId]);
    ground[1] = model->ResolveJointByName(mario_cart_ground_fr_joint[characterId]);
    ground[2] = model->ResolveJointByName(mario_cart_ground_rl_joint[characterId]);
    ground[3] = model->ResolveJointByName(mario_cart_ground_rr_joint[characterId]);
    engine = model->ResolveJointByName(mario_cart_engine_joint[characterId]);
    body = model->ResolveJointByName(mario_cart_body_joint[characterId]);
    mufflerL = model->ResolveJointByName(mario_cart_muffler_l_joint[characterId]);
    mufflerR = model->ResolveJointByName(mario_cart_muffler_r_joint[characterId]);
    teresa = model->ResolveJointByName(mario_cart_teresa_null_joint[characterId]);
}

/* ScopedTimer: the class of the KartDriver::RenderTimed section (one weak destructor per unit) */
int KartDriver::ItemStateMachine_Timed(int input, float steering, float spin) {
    ScopedTimer timer(METRIC_KART_EXEC);
    return ItemStateMachine(input, steering, spin);
}

#include "game/JObjInline.h"

/* Each frame: the driver's animation (win and lose poses, item motions,
 * steering banks blended in and out), the hand and engine sway, the tyre
 * spin, the homing marker of a ranged item, the held item's own step, the
 * sound slots and the shadow. The steering argument is used again as a
 * scratch value for the engine and body heights. */
int KartDriver::ItemStateMachine(int input, float steering, float spin) {
    if (!model || !driver) return 0;
    if (visible == 0) return 0;
    if (visible > 0) --visible;
    if (noItemsClearPending == 1) {
        noItemsClearPending = 0;
        noItems = 0;
    }
    ItemUseStats *stats = itemStats;
    stats->used = 0;
    stats->equipped = 0;
    C_MTXTrans(this->matrix, 0.0f, 0.0f, 0.0f);
    C_MTXConcat(matrixSource, this->matrix, this->matrix);
    model->DriveAnimMatrix();
    if (this->steering > steering) {
        if ((this->steering -= g_kartSteerStep) < steering) this->steering = steering;
    } else {
        if ((this->steering += g_kartSteerStep) > steering) this->steering = steering;
    }
    this->steering = steering;
    if (smoothSteering > steering) {
        if ((smoothSteering -= g_kartSteerStep) < steering) smoothSteering = steering;
    } else {
        if ((smoothSteering += g_kartSteerStep) > steering) smoothSteering = steering;
    }
    if (-0.26f < smoothSteering && smoothSteering < 0.26f) {
        if (turnBlend < 0.0f) {
            if ((turnBlend += 0.045f) > 0.0f) turnBlend = 0.0f;
        } else if (turnBlend > 0.0f) {
            if ((turnBlend -= 0.045f) < 0.0f) turnBlend = 0.0f;
        }
    } else if (smoothSteering < 0.0f) {
        if ((turnBlend -= 0.045f) < -1.0f) turnBlend = -1.0f;
    } else {
        if ((turnBlend += 0.045f) > 1.0f) turnBlend = 1.0f;
    }
    float neutralFrame = 30.0f * (2.0f - (1.0f + turnBlend));
    if (!freezeAnim) {
        if (currentState == KARTANIM_WIN || currentState == KARTANIM_LOSES) {
            clNormal3D *anim = parts[currentState];
            ScopedTimer timer(METRIC_KART_MOTION);
            animation->DriveAnimAndSkin(animFrame, 0.0f, anim);
            BlendRoots(driver->GetRootJObj());
            float end;
            if (currentState == KARTANIM_WIN)
                end = GetCharacterDataEntry(chara)->winAnimEnd;
            else
                end = GetCharacterDataEntry(chara)->placedAnimEnd;
            if ((animFrame += dt) >= end) animFrame = 0.0f;
        } else if (currentState == KARTANIM_ITEM_HANDLE) {
            ScopedTimer timer(METRIC_KART_MOTION);
            animation->DriveAnimAndSkin(neutralFrame, 0.0f, parts[holdPose]);
            if (localPlayer) {
                other->DriveAnimAndSkin(-1.0f, 0.0f, parts[0]);
                driver->BlendOrCopyTimed(other->GetRootJObj(), animation->GetRootJObj(), returnBlend, driver->GetRootJObj());
            } else {
                BlendRoots(driver->GetRootJObj());
            }
            if ((returnBlend += this->speed) >= 1.0f) {
                currentState = KARTANIM_HANDLE;
                animLoop = 1;
            }
        } else if (currentState != KARTANIM_HANDLE) {
            if (currentState != KARTANIM_NONE && animFrame < frameEnd) {
                ScopedTimer timer(METRIC_KART_MOTION);
                animation->DriveAnimAndSkin(animFrame, 0.0f, parts[currentState]);
                animFrame += dt;
                if (stateBlend < 1.0f) {
                    ScopedTimer blendTimer(METRIC_KART_MOTION);
                    if (localPlayer) {
                        other->DriveAnimAndSkin(-1.0f, 0.0f, parts[previousState]);
                        driver->BlendOrCopyTimed(other->GetRootJObj(), animation->GetRootJObj(), stateBlend, driver->GetRootJObj());
                    } else {
                        BlendRoots(driver->GetRootJObj());
                    }
                    stateBlend += blendStep;
                } else {
                    ScopedTimer copyTimer(METRIC_KART_MOTION);
                    parts[currentState]->Exec();
                    other->DriveAnimAndSkin(animFrame, 0.0f, parts[currentState]);
                    driver->BlendOrCopyTimed(other->GetRootJObj(), driver->GetRootJObj(), 0.0f, 0);
                }
            } else {
                ScopedTimer timer(METRIC_KART_MOTION);
                animation->DriveAnimAndSkin(neutralFrame, 0.0f, parts[turnBank + holdPose]);
                if (localPlayer) {
                    other->DriveAnimAndSkin(-1.0f, 0.0f, parts[currentState]);
                    driver->BlendOrCopyTimed(other->GetRootJObj(), animation->GetRootJObj(), returnBlend, driver->GetRootJObj());
                } else {
                    BlendRoots(driver->GetRootJObj());
                }
                returnBlend += this->speed;
                if (returnBlend >= 1.0f) {
                    currentState = KARTANIM_HANDLE;
                    animLoop = 1;
                }
            }
        } else {
            if (-0.26f < turnBlend && turnBlend < 0.26f && -0.26f < steering && steering < 0.26f) {
                turnBank = KARTANIM_TAMB_CEN;
                StepLoop();
                ScopedTimer timer(METRIC_KART_MOTION);
                animation->DriveAnimAndSkin(animFrame, 0.0f, parts[KARTANIM_TAMB_CEN + holdPose]);
                if (turnTransition < 1.0f) {
                    ScopedTimer blendTimer(METRIC_KART_MOTION);
                    if (localPlayer) {
                        other->DriveAnimAndSkin(-1.0f, 0.0f, parts[holdPose]);
                        driver->BlendOrCopyTimed(other->GetRootJObj(), animation->GetRootJObj(), turnTransition, driver->GetRootJObj());
                    } else {
                        BlendRoots(driver->GetRootJObj());
                    }
                    StepTransition();
                } else {
                    ScopedTimer copyTimer(METRIC_KART_MOTION);
                    BlendRoots(driver->GetRootJObj());
                }
            } else if (0.9f < turnBlend) {
                turnBank = KARTANIM_TAMB_L;
                StepLoop();
                ScopedTimer timer(METRIC_KART_MOTION);
                animation->DriveAnimAndSkin(animFrame, 0.0f, parts[KARTANIM_TAMB_L + holdPose]);
                if (turnTransition < 1.0f) {
                    ScopedTimer blendTimer(METRIC_KART_MOTION);
                    if (localPlayer) {
                        other->DriveAnimAndSkin(-1.0f, 0.0f, parts[holdPose]);
                        driver->BlendOrCopyTimed(other->GetRootJObj(), animation->GetRootJObj(), turnTransition, driver->GetRootJObj());
                    } else {
                        BlendRoots(driver->GetRootJObj());
                    }
                    StepTransition();
                } else {
                    ScopedTimer copyTimer(METRIC_KART_MOTION);
                    BlendRoots(driver->GetRootJObj());
                }
            } else if (turnBlend < (-0.9f)) {
                turnBank = KARTANIM_TAMB_R;
                StepLoop();
                ScopedTimer timer(METRIC_KART_MOTION);
                animation->DriveAnimAndSkin(animFrame, 0.0f, parts[KARTANIM_TAMB_R + holdPose]);
                if (turnTransition < 1.0f) {
                    ScopedTimer blendTimer(METRIC_KART_MOTION);
                    if (localPlayer) {
                        other->DriveAnimAndSkin(-1.0f, 0.0f, parts[holdPose]);
                        driver->BlendOrCopyTimed(other->GetRootJObj(), animation->GetRootJObj(), turnTransition, driver->GetRootJObj());
                    } else {
                        BlendRoots(driver->GetRootJObj());
                    }
                    StepTransition();
                } else {
                    ScopedTimer copyTimer(METRIC_KART_MOTION);
                    BlendRoots(driver->GetRootJObj());
                }
            } else {
                ScopedTimer timer(METRIC_KART_MOTION);
                animation->DriveAnimAndSkin(neutralFrame, 0.0f, parts[holdPose]);
                if (turnTransition > 0.0f) {
                    ScopedTimer blendTimer(METRIC_KART_MOTION);
                    if (localPlayer) {
                        other->DriveAnimAndSkin(-1.0f, 0.0f, parts[turnBank + holdPose]);
                        driver->BlendOrCopyTimed(other->GetRootJObj(), animation->GetRootJObj(), 1.0f - turnTransition, driver->GetRootJObj());
                    } else {
                        ApplyPose();
                    }
                    if ((turnTransition -= 0.1f) <= 0.0f) {
                        turnTransition = 0.0f;
                        turnBank = KARTANIM_HANDLE;
                    }
                } else {
                    ScopedTimer copyTimer(METRIC_KART_MOTION);
                    ApplyPose();
                }
            }
        }
    }
    if (positionJoint) {
        const float(*matrix)[4];
        if (!positionJoint)
            matrix = 0;
        else
            matrix = HSD_JObjGetMtxPtr(positionJoint);
        driver->SetAnimBinding((float(*)[4])matrix, 0);
    }
    driver->DriveAnimMatrix();
    if (lastFace != face) {
        if (face == 2) {
            if (handGoo) driver->HideJObj(handGoo, JOBJ_HIDDEN);
            if (handPa) driver->HideJObj(handPa, JOBJ_HIDDEN);
            if (handFinJoint) driver->ShowJObj(handFinJoint, JOBJ_HIDDEN);
        } else if (face == 1) {
            if (handGoo) driver->HideJObj(handGoo, JOBJ_HIDDEN);
            if (handPa) driver->ShowJObj(handPa, JOBJ_HIDDEN);
            if (handFinJoint) driver->HideJObj(handFinJoint, JOBJ_HIDDEN);
        } else {
            if (handGoo) driver->ShowJObj(handGoo, JOBJ_HIDDEN);
            if (handPa) driver->HideJObj(handPa, JOBJ_HIDDEN);
            if (handFinJoint) driver->HideJObj(handFinJoint, JOBJ_HIDDEN);
        }
        lastFace = face;
    }
    if (currentState != KARTANIM_WIN && currentState != KARTANIM_LOSES && holdPose == HOLDPOSE_EMPTY) face = 0;
    swayPhase += 98.67f;
    float swayY = sway * LUT_Sin12Bit(swayPhase);
    swayY = 0.2f * swayY;
    steering = swayY + engineRestY;
    HSD_JObjSetTranslateY(engine, steering);
    swayY = sway * LUT_Sin12Bit(swayPhase);
    swayY = 0.08f * swayY;
    steering = swayY + bodyRestY;
    HSD_JObjSetTranslateY(body, steering);
    if (model && driver && tireFX) tireFX->AddSpin(spin);
    SetSteerYaw(0.6f * this->steering);
    signed char itemType = ItemClass_LookupBounded(currentItemId)->targetPick;
    if (currentItemId == ITEM_BANANA_HOU_2)
        itemType = ITEMTARGET_RANGED;
    else if (currentItemId == ITEM_DOKU_BANANA_HOU_2)
        itemType = ITEMTARGET_RANGED;
    else if (currentItemId == ITEM_KINOKO_HOU_2)
        itemType = ITEMTARGET_RANGED;
    if (targetPicker) targetPicker->PickNearest();
    if (currentItemId >= 0 && itemType == ITEMTARGET_RANGED && targetPicker) {
        if (!targetPicker->GetTarget()) {
            homingMarker->SetTarget(0);
            homingMarker->Start();
        } else if (targetPicker->GetTarget()->repeat <= 1) {
            KartDriver *target = targetPicker->GetTarget()->kart;
            if (target == (KartDriver *)-1) {
                homingMarker->SetTarget(0);
                homingMarker->Stop();
            } else {
                homingMarker->SetTarget(target);
                homingMarker->Start();
            }
        }
    }
    if (throwBack == 1)
        ReleaseHeldItem(6);
    else if (currentItemId == ITEM_KLAXON)
        TickKlaxon(input);
    else if (currentState == KARTANIM_BIYOYONPUNCH && currentItemId == ITEM_BIYOYON_PUNCH)
        TickBiyoyonPunch();
    else if (currentState == KARTANIM_ITEM_EAT && currentItemId == ITEM_NINNIKU)
        ReleaseHeldItem(5);
    else if (currentState == KARTANIM_FART_ATTACK && currentItemId == ITEM_ONARA)
        ReleaseHeldItem(5);
    else if (currentState == KARTANIM_BIYOYONPUNCH && currentItemId == ITEM_PRINCESS_DRINK)
        ReleaseHeldItem(5);
    else if (currentState == KARTANIM_BIYOYONPUNCH && currentItemId == ITEM_NIKU)
        ReleaseHeldItem(5);
    else if (currentState == KARTANIM_FART_ATTACK && currentItemId == ITEM_HONOO_NO_MOTO)
        TickHonooNoMoto();
    else if (currentState == KARTANIM_BIYOYONPUNCH && currentItemId == ITEM_TARU)
        ReleaseHeldItem(5);
    else if (currentState == KARTANIM_FART_ATTACK && currentItemId == ITEM_OISII_BANANA)
        ReleaseHeldItem(5);
    else if (currentState == KARTANIM_CONGA && currentItemId == ITEM_CONGA)
        TickConga();
    else if (currentState == KARTANIM_BIYOYONPUNCH && currentItemId == ITEM_MONSTER_ESA)
        ReleaseHeldItem(5);
    else if (currentState == KARTANIM_BIYOYONPUNCH && currentItemId == ITEM_BERO)
        TickBeroAttack();
    else if (currentState == KARTANIM_ITEM_ATTACK)
        ReleaseHeldItem(5);
    else if (currentState == KARTANIM_ITEM_B_ATTACK)
        ReleaseHeldItem(6);
    else if (currentState == KARTANIM_ABSORPTION)
        ReleaseHeldItem(3);
    else if (currentState == KARTANIM_TURBO_LV1)
        ReleaseHeldItem(5);
    else if (currentState == KARTANIM_HAMMER)
        TickHammerAttack();
    for (int i = 0; i < 10; ++i) {
        if (seSlots[i]->IsActive() == 1) seSlots[i]->FrameUpdate();
    }
    if (shadow) {
        if (!(itemBus->mask & ITEMFX_INVISIBLE) &&
            (!localPlayer || !g_firstPersonView)) {
            shadow->BindMatrixSource(matrixSource, 0);
        } else {
            Mtx matrix;
            PSMTXCopy(matrixSource, matrix);
            matrix[1][3] += 100000.0f;
            shadow->SetAnimBinding(matrix, 0);
        }
        shadow->DriveAnimMatrix();
    }
    if (barJoint) {
        bouncePhase += 10.0f;
        double bounce = __fabs(4.5f * LUT_Sin12Bit(bouncePhase));
        steering = (float)bounce;
        HSD_JObjSetRotationX(barJoint, (float)(0.017453292519943295 * steering));
    }
    if (propellerJoint) baseRotZ += 0.1f;
    if (ponytailJoint && ponytail) {
        if ((int)ponytail->GetAnimFrame() % 30 == 0) {
            int frame = 0;
            float speed = PSVECMag((Vec *)&velocity);
            if (speed > 0.6f)
                frame = 90;
            else if (speed > 0.4f)
                frame = 60;
            else if (speed > 0.2f)
                frame = 30;
            ponytail->StartAnim((float)frame, 1.0f, (float)(frame + 30));
        }
        ponytail->SetAnimBinding(HSD_JObjGetMtxPtr(ponytailJoint), 0);
        ponytail->Exec();
        ponytail->DriveAnimMatrix();
    }
    UpdateEquipped();
    if (wallHitTimer != 0) --wallHitTimer;
    if (fAllDisp) fAllDisp->Draw();
    if (mslDisp) {
        if (mslDisp->flag == 1) {
            float(*matrix)[4] = GetKartRootMtx();
            Vec forward;
            forward.x = matrix[0][0];
            forward.y = 0.0f;
            forward.z = matrix[2][0];
            float(*view)[4] = GetCourseScene3D()->GetViewMatrix_Cached();
            PSVECNormalize(&forward, &forward);
            Vec camera;
            camera.x = view[0][2];
            camera.y = 0.0f;
            camera.z = -view[2][2];
            PSVECNormalize(&camera, &camera);
            float dot = PSVECDotProduct(&camera, &forward);
            if (dot > 0.25f) dot = 0.25f;
            if (dot < (-0.25f)) dot = -0.25f;
            clMslDisp *overlay = mslDisp;
            overlay->x = (float)((int)(560.0f * dot) + 310);
            overlay->y = (float)((int)(120.0f * (float)__fabs(dot)) + 180);
        }
        mslDisp->Update();
    }
    if (rubDispId != -1) rubDisp->Update();
    if (rubStar) rubStar->Update();
    return 1;
}

void KartDriver::StepTransition() {
    if ((turnTransition += 0.1f) >= 1.0f) turnTransition = 1.0f;
}

void KartDriver::StepLoop() {
    if ((animFrame += animStep) > 60.0f) animFrame = 0.0f;
}

void KartDriver::RenderTimed(int mode, int context) {
    ScopedTimer timer(METRIC_KART_DRAW);
    Render(mode, context);
}

inline unsigned char KartDriver::IsHidden() {
    return !itemBus->HasFlag(ITEMFX_INVISIBLE) ? 0 : 1;
}

/* Draws the parts of the kart `mode` names (KART_RENDER_*): nothing beyond
 * 1600 units or outside the view, the middle and far models from 200 and
 * 280 units on once the race runs, then the driver with the held accessory,
 * the ponytail and the local player's HUD aids. The other players' karts
 * are not drawn while invisible. context is not used. */
int KartDriver::Render(int mode, int context) {
    Vec pos;
    Vec camPos;
    if (localPlayer == 0 && IsHidden() == 1) {
        return 1;
    }
    if (visible == 0) {
        return 0;
    }
    if (model == 0 || driver == 0) {
        return 0;
    }
    GetCourseScene3D()->GetEyePosition(&camPos);
    model->GetJObjPositionVec(&pos);
    float dist = PSVECSquareDistance(&pos, &camPos);
    if (dist >= 2560000.0f) {
        return 1;
    }
    if (!Cull_SphereInFrustum(&pos, 11.0f)) {
        return 1;
    }
    if (!IsRaceStarted()) {
        if (mode == KART_RENDER_ALL || mode == KART_RENDER_KART_AND_DRIVER || mode == KART_RENDER_KART) {
            model->RenderJObjTree(7);
            if (tireFX != 0) {
                tireFX->ApplyAndRender();
            }
        }
    } else if (lodFar != 0 && dist >= 78400.0f) {
        if (mode == KART_RENDER_ALL || mode == KART_RENDER_KART_AND_DRIVER || mode == KART_RENDER_KART) {
            lodFar->BindMatrixSource(matrixSource, 0);
            lodFar->DriveAnimMatrix();
            lodFar->RenderJObjTree(7);
        }
    } else if (lodMid != 0 && dist >= 40000.0f) {
        if (mode == KART_RENDER_ALL || mode == KART_RENDER_KART_AND_DRIVER || mode == KART_RENDER_KART) {
            lodMid->BindMatrixSource(matrixSource, 0);
            lodMid->DriveAnimMatrix();
            lodMid->RenderJObjTree(7);
        }
    } else {
        if (mode == KART_RENDER_ALL || mode == KART_RENDER_KART_AND_DRIVER || mode == KART_RENDER_KART) {
            model->RenderJObjTree(7);
        }
        if (mode == KART_RENDER_ALL || mode == KART_RENDER_TIRES) {
            if (tireFX != 0) {
                tireFX->ApplyAndRender();
            }
        }
    }
    if (mode == KART_RENDER_ALL || mode == KART_RENDER_KART_AND_DRIVER || mode == KART_RENDER_DRIVER) {
        driver->RenderJObjTree(7);
        if (accessory != 0 && showAccessory != 0) {
            accessory->RenderJObjTree(7);
        }
        if (ponytailJoint != 0 && ponytail != 0) {
            ponytail->RenderJObjTree(7);
        }
        if (fAllDisp != 0) {
            fAllDisp->Update();
        }
        if (mslDisp != 0) {
            mslDisp->Draw();
        }
    }
    return 1;
}

clNormal3D *KartDriver::GetJObjRootIfReady() {
    clNormal3D *root = model;
    if (root == 0 || driver == 0) {
        return 0;
    }
    return root;
}

int KartDriver::SetTireStage(int value) {
    if (model == 0 || driver == 0) {
        return 0;
    }
    if (tireFX != 0) {
        tireFX->SetStage(value);
    }
    return 1;
}

int KartDriver::SetLeftTireStage(int value) {
    if (model == 0 || driver == 0) {
        return 0;
    }
    if (tireFX != 0) {
        tireFX->SetLeftStage(value);
    }
    return 1;
}

int KartDriver::SetRightTireStage(int value) {
    if (model == 0 || driver == 0) {
        return 0;
    }
    if (tireFX != 0) {
        tireFX->SetRightStage(value);
    }
    return 1;
}

/* The tire spin setters below pass on to KartTireFX; this one also turns the
 * propeller joint (when the kart has one) to its rest angle plus `pitch`. Each
 * returns 0 while the kart or driver model is not loaded. */
int KartDriver::SetFrontTireSpinAndPropeller(float pitch) {
    if (model == 0 || driver == 0) {
        return 0;
    }
    if (tireFX != 0) {
        tireFX->SetFrontSpin(pitch);
    }
    HSD_JObj *jobj = propellerJoint;
    if (jobj != 0) {
        HSD_JObjSetRotationZ(jobj, baseRotZ + pitch);
    }
    return 1;
}

int KartDriver::SetRearTireSpin(float value) {
    if (model == 0 || driver == 0) {
        return 0;
    }
    if (tireFX != 0) {
        tireFX->SetRearSpin(value);
    }
    return 1;
}

int KartDriver::AddTireSpin(float value) {
    if (model == 0 || driver == 0) {
        return 0;
    }
    if (tireFX != 0) {
        tireFX->AddSpin(value);
    }
    return 1;
}

int KartDriver::AddFrontTireSpin(float value) {
    if (model == 0 || driver == 0) {
        return 0;
    }
    if (tireFX != 0) {
        tireFX->AddFrontSpin(value);
    }
    return 1;
}

int KartDriver::AddRearTireSpin(float value) {
    if (model == 0 || driver == 0) {
        return 0;
    }
    if (tireFX != 0) {
        tireFX->AddRearSpin(value);
    }
    return 1;
}

static void HSD_JObjSetScaleUniform(HSD_JObj *jobj, float s) {
    Vec scale;
    scale.x = s;
    scale.y = s;
    scale.z = s;
    HSD_JObjSetScale(jobj, &scale);
}

/* Scales the four wheel joints to s (0 before the models are loaded). */
int KartDriver::SetUniformScale_4Wheels(float s) {
    if (model == 0 || driver == 0) {
        return 0;
    }
    if (wheel[0] != 0) {
        HSD_JObjSetScaleUniform(wheel[0], s);
    }
    if (wheel[1] != 0) {
        HSD_JObjSetScaleUniform(wheel[1], s);
    }
    if (wheel[2] != 0) {
        HSD_JObjSetScaleUniform(wheel[2], s);
    }
    if (wheel[3] != 0) {
        HSD_JObjSetScaleUniform(wheel[3], s);
    }
    return 1;
}

/* Turns wheels 0 and 1 (the steered pair) and the Waluigi suspension to the
 * steering yaw;
 * the Monster kart's wing turns the other way. */
int KartDriver::SetSteerYaw(float y) {
    if (model == 0 || driver == 0) {
        return 0;
    }
    if (wheel[0] != 0) {
        HSD_JObjSetRotationY(wheel[0], y);
    }
    if (wheel[1] != 0) {
        HSD_JObjSetRotationY(wheel[1], y);
    }
    if (suspensionJoint != 0) {
        HSD_JObjSetRotationY(suspensionJoint, y);
    }
    if (wingJoint != 0) {
        HSD_JObjSetRotationY(wingJoint, -y);
    }
    return 1;
}

int KartDriver::SetWheel0TranslateY(float y) {
    if (model == 0 || driver == 0) {
        return 0;
    }
    HSD_JObj *jobj = wheel[0];
    if (jobj != 0) {
        HSD_JObjSetTranslateY(jobj, y);
    }
    return 1;
}

int KartDriver::SetWheel1TranslateY(float y) {
    if (model == 0 || driver == 0) {
        return 0;
    }
    HSD_JObj *jobj = wheel[1];
    if (jobj != 0) {
        HSD_JObjSetTranslateY(jobj, y);
    }
    return 1;
}

int KartDriver::SetWheel2TranslateY(float y) {
    if (model == 0 || driver == 0) {
        return 0;
    }
    HSD_JObj *jobj = wheel[2];
    if (jobj != 0) {
        HSD_JObjSetTranslateY(jobj, y);
    }
    return 1;
}

int KartDriver::SetWheel3TranslateY(float y) {
    if (model == 0 || driver == 0) {
        return 0;
    }
    HSD_JObj *jobj = wheel[3];
    if (jobj != 0) {
        HSD_JObjSetTranslateY(jobj, y);
    }
    return 1;
}

float (*KartDriver::GetKartRootMtx())[4] {
    if (model == 0 || driver == 0) {
        return 0;
    }
    return model->GetJObjLocalMatrix();
}

static float (*JointMatrix(HSD_JObj *jobj))[4] {
    return jobj == 0 ? 0 : HSD_JObjGetMtxPtr(jobj);
}

float (*KartDriver_GetJointByIdx(KartDriver *driver, int idx))[4] {
    if (idx == KARTJOINT_TIRE_FL) {
        return JointMatrix(driver->wheel[0]);
    }
    if (idx == KARTJOINT_TIRE_FR) {
        return JointMatrix(driver->wheel[1]);
    }
    if (idx == KARTJOINT_TIRE_RL) {
        return JointMatrix(driver->wheel[2]);
    }
    if (idx == KARTJOINT_TIRE_RR) {
        return JointMatrix(driver->wheel[3]);
    }
    if (idx == KARTJOINT_GROUND_FL) {
        return JointMatrix(driver->ground[0]);
    }
    if (idx == KARTJOINT_GROUND_FR) {
        return JointMatrix(driver->ground[1]);
    }
    if (idx == KARTJOINT_GROUND_RL) {
        return JointMatrix(driver->ground[2]);
    }
    if (idx == KARTJOINT_GROUND_RR) {
        return JointMatrix(driver->ground[3]);
    }
    if (idx == KARTJOINT_ENGINE) {
        return JointMatrix(driver->engine);
    }
    if (idx == KARTJOINT_BODY) {
        return JointMatrix(driver->body);
    }
    if (idx == KARTJOINT_HAND) {
        return JointMatrix(driver->handNull);
    }
    if (idx == KARTJOINT_TERESA) {
        return JointMatrix(driver->teresa);
    }
    if (idx == KARTJOINT_INFO) {
        return JointMatrix(driver->info);
    }
    if (idx == KARTJOINT_HEAD) {
        return JointMatrix(driver->head);
    }
    if (idx == KARTJOINT_FIRE && driver->fireJoint != 0) {
        return JointMatrix(driver->fireJoint);
    }
    if (idx == KARTJOINT_MUFFLER_L) {
        return JointMatrix(driver->mufflerL);
    }
    if (idx == KARTJOINT_MUFFLER_R) {
        return JointMatrix(driver->mufflerR);
    }
    return 0;
}

/* The rotation of joint `idx` (KartDriver_GetJointByIdx) transposed, with the
 * translation column moved to the bottom row of a 4x4 matrix. */
void KartDriver::GetJointMatrixTransposed(int idx, float out[4][4]) {
    float(*m)[4] = KartDriver_GetJointByIdx(this, idx);
    PSMTX44Identity(out);
    out[0][0] = m[0][0];
    out[0][1] = m[1][0];
    out[0][2] = m[2][0];
    out[1][0] = m[0][1];
    out[1][1] = m[1][1];
    out[1][2] = m[2][1];
    out[2][0] = m[0][2];
    out[2][1] = m[1][2];
    out[2][2] = m[2][2];
    out[3][0] = m[0][3];
    out[3][1] = m[1][3];
    out[3][2] = m[2][3];
}

void KartDriver::GetJointPosition(int idx, Vec *out) {
    float(*mtx)[4];
    if (idx == -1) {
        mtx = GetKartRootMtx();
    } else {
        mtx = KartDriver_GetJointByIdx(this, idx);
    }
    Mtx_GetTranslation(out, mtx);
}

/* Hit reactions: DAMAGE (from behind), HIT_L and HIT_R (from either side;
 * car.cpp picks by which side of the kart the other one is). None plays
 * while Wario holds his fart or the animation does not loop; HIT_L and HIT_R
 * only from the plain driving pose. */
int KartDriver::ReactRear() {
    if (animLoop == 0) {
        return 0;
    }
    if (currentItemId == ITEM_ONARA) {
        return 0;
    }
    SetAnimState(this, KARTANIM_DAMAGE, 0, 1, g_kartAnimDamageSpeed, g_kartAnimDamageBlendIn, g_kartAnimDamageBlendOut, g_kartAnimDamageWeight);
    return 1;
}

/* The side hit KARTANIM_HIT_L. */
int KartDriver::ReactHitL() {
    if (animLoop == 0) {
        return 0;
    }
    if (currentState != KARTANIM_HANDLE) {
        return 0;
    }
    if (currentItemId == ITEM_ONARA) {
        return 0;
    }
    SetAnimState(this, KARTANIM_HIT_L, 0, 1, g_kartAnimHitLSpeed, g_kartAnimHitLBlendIn, g_kartAnimHitLBlendOut, g_kartAnimHitLWeight);
    return 1;
}

/* The side hit KARTANIM_HIT_R. */
int KartDriver::ReactHitR() {
    if (animLoop == 0) {
        return 0;
    }
    if (currentState != KARTANIM_HANDLE) {
        return 0;
    }
    if (currentItemId == ITEM_ONARA) {
        return 0;
    }
    SetAnimState(this, KARTANIM_HIT_R, 0, 1, g_kartAnimHitRSpeed, g_kartAnimHitRBlendIn, g_kartAnimHitRBlendOut, g_kartAnimHitRWeight);
    return 1;
}

/* The hop (car.cpp, clEnemyRunInterface, clCGameDemoPC): the jump pose of the
 * current hold pose, from the driving pose only. */
int KartDriver::SetAnimJump() {
    if (currentState != KARTANIM_HANDLE) {
        return 0;
    }
    if (holdPose == HOLDPOSE_EMPTY) {
        SetAnimState(this, KARTANIM_JUMP, 0, 1, g_kartAnimJumpSpeed, g_kartAnimJumpBlendIn, g_kartAnimJumpBlendOut, g_kartAnimJumpWeight);
    } else if (holdPose == HOLDPOSE_FART) {
        SetAnimState(this, KARTANIM_FART_JUMP, 0, 1, g_kartAnimJumpSpeed, g_kartAnimJumpBlendIn, g_kartAnimJumpBlendOut, g_kartAnimJumpWeight);
    } else if (holdPose == HOLDPOSE_PICK) {
        SetAnimState(this, KARTANIM_PICK_JUMP, 0, 1, g_kartAnimJumpSpeed, g_kartAnimJumpBlendIn, g_kartAnimJumpBlendOut, g_kartAnimJumpWeight);
    } else {
        SetAnimState(this, KARTANIM_ITEM_JUMP, 0, 1, g_kartAnimJumpSpeed, g_kartAnimJumpBlendIn, g_kartAnimJumpBlendOut, g_kartAnimJumpWeight);
    }
    return 1;
}

/* SURPRISE (for the item held) from frame 0 (B) or from frame 30 (A), then
 * no new one for 60 frames; only from the driving pose, not while Wario holds
 * his fart. RearTargetPicker picks A or B by the side the kart behind is
 * on; clCGameDemoWC plays them in its demo. */
int KartDriver::SurpriseB() {
    if (currentState != KARTANIM_HANDLE) {
        return 0;
    }
    if (wallHitTimer != 0) {
        return 0;
    }
    if (currentItemId == ITEM_ONARA) {
        return 0;
    }
    if (holdPose == HOLDPOSE_EMPTY) {
        SetAnimState(this, KARTANIM_SURPRISE, 0, 1, g_kartAnimSurpriseSpeed, g_kartAnimSurpriseBlendIn, g_kartAnimSurpriseBlendOut, g_kartAnimSurpriseWeight);
    } else if (holdPose == HOLDPOSE_FART) {
        SetAnimState(this, KARTANIM_FART_SURPRISE, 0, 1, g_kartAnimSurpriseSpeed, g_kartAnimSurpriseBlendIn, g_kartAnimSurpriseBlendOut, g_kartAnimSurpriseWeight);
    } else if (holdPose == HOLDPOSE_PICK) {
        SetAnimState(this, KARTANIM_PICK_SURPRISE, 0, 1, g_kartAnimSurpriseSpeed, g_kartAnimSurpriseBlendIn, g_kartAnimSurpriseBlendOut, g_kartAnimSurpriseWeight);
    } else {
        SetAnimState(this, KARTANIM_ITEM_SURPRISE, 0, 1, g_kartAnimSurpriseSpeed, g_kartAnimSurpriseBlendIn, g_kartAnimSurpriseBlendOut, g_kartAnimSurpriseWeight);
    }
    animFrame = 0.0f;
    wallHitTimer = 0x3C;
    return 1;
}

/* SurpriseB's pose from frame 30 (see there). */
int KartDriver::SurpriseA() {
    if (currentState != KARTANIM_HANDLE) {
        return 0;
    }
    if (wallHitTimer != 0) {
        return 0;
    }
    if (currentItemId == ITEM_ONARA) {
        return 0;
    }
    if (holdPose == HOLDPOSE_EMPTY) {
        SetAnimState(this, KARTANIM_SURPRISE, 0, 1, g_kartAnimSurpriseSpeed, g_kartAnimSurpriseBlendIn, g_kartAnimSurpriseBlendOut, 30.0f + g_kartAnimSurpriseWeight);
    } else if (holdPose == HOLDPOSE_FART) {
        SetAnimState(this, KARTANIM_FART_SURPRISE, 0, 1, g_kartAnimSurpriseSpeed, g_kartAnimSurpriseBlendIn, g_kartAnimSurpriseBlendOut, g_kartAnimSurpriseWeight);
    } else if (holdPose == HOLDPOSE_PICK) {
        SetAnimState(this, KARTANIM_PICK_SURPRISE, 0, 1, g_kartAnimSurpriseSpeed, g_kartAnimSurpriseBlendIn, g_kartAnimSurpriseBlendOut, g_kartAnimSurpriseWeight);
    } else {
        SetAnimState(this, KARTANIM_ITEM_SURPRISE, 0, 1, g_kartAnimSurpriseSpeed, g_kartAnimSurpriseBlendIn, g_kartAnimSurpriseBlendOut, 30.0f + g_kartAnimSurpriseWeight);
    }
    animFrame = 30.0f;
    wallHitTimer = 0x3C;
    return 1;
}

/* The JOY pose, from the driving pose with empty hands (Item.cpp: this
 * driver's item hit another kart). */
int KartDriver::Cheer(int) {
    if (currentState != KARTANIM_HANDLE) {
        return 0;
    }
    if (holdPose != HOLDPOSE_EMPTY) {
        return 0;
    }
    SetAnimState(this, KARTANIM_JOY, 0, 1, g_kartAnimJoySpeed, g_kartAnimJoyBlendIn, g_kartAnimJoyBlendOut, g_kartAnimJoyWeight);
    return 1;
}

/* Lets go of the kart's current item: its item slot stops, no item or
 * target, and the accessory, homing marker and item displays are hidden. */
void KartDriver::ClearCurrentItem()
{
    if (iseActive == 1) {
        seSlots[currentISESlot]->Deactivate();
    }
    refusesItems = 0;
    iseActive = 0;
    effectPhase = 0;
    currentISESlot = -1;
    currentItemId = -1;
    throwBack = 0;
    if (targetPicker != 0) {
        targetPicker->Init(-1);
    }
    showAccessory = 0;
    homingMarker->SetTarget(0);
    homingMarker->Stop();
    if (fAllDisp != 0) {
        fAllDisp->visible = 0;
    }
    if (mslDisp != 0) {
        mslDisp->flag = 0;
    }
    homingMarker->Stop();
}

/* Drop the held item and end the race pose: WIN with the happy head at the
 * goal, LOSES with the sad head when time runs out. */
void KartDriver::ResetOnGoal() {
    ClearCurrentItem();
    currentState = KARTANIM_WIN;
    animLoop = 0;
    animFrame = 0.0f;
    dt = 1.0f;
    finished = 1;
    face = GetCharacterDataEntry(chara)->goalPose;
    if (headHappyJoint != 0) {
        driver->ShowJObj(headHappyJoint, JOBJ_HIDDEN);
    }
    if (headNormalJoint != 0) {
        driver->HideJObj(headNormalJoint, JOBJ_HIDDEN);
    }
    if (headSadJoint != 0) {
        driver->HideJObj(headSadJoint, JOBJ_HIDDEN);
    }
}

/* Time ran out: drops the held item and shows the LOSES pose with the sad
 * head. */
void KartDriver::ResetOnTimeout() {
    ClearCurrentItem();
    currentState = KARTANIM_LOSES;
    animFrame = 0.0f;
    dt = 1.0f;
    finished = 1;
    face = GetCharacterDataEntry(chara)->pose;
    if (headHappyJoint != 0) {
        driver->HideJObj(headHappyJoint, JOBJ_HIDDEN);
    }
    if (headNormalJoint != 0) {
        driver->HideJObj(headNormalJoint, JOBJ_HIDDEN);
    }
    if (headSadJoint != 0) {
        driver->ShowJObj(headSadJoint, JOBJ_HIDDEN);
    }
}

int KartDriver::GetCurrentItemId() {
    return currentItemId;
}

/*
 * Cancel the held item and queue the default animation, 0x8003F668..0x8003F77C.
 */
void KartDriver::CancelCurrentItem() {
    if (currentISESlot != -1) {
        ClearCurrentItem();
    }
    SetAnimState(this, KARTANIM_NONE, 0, 1, 1.0f, 1.0f, 0.1f, -1.0f);
    holdPose = HOLDPOSE_EMPTY;
}

/* Returns the held item's id (-1: none, or still being equipped) and, when
 * the hands hold it, cancels it and its pose. */
int KartDriver::CancelHeldItem() {
    if (currentISESlot == -1) {
        return -1;
    }
    if (equipTimer > 0) {
        return -1;
    }
    int item = currentItemId;
    if (holdPose != HOLDPOSE_EMPTY) {
        CancelCurrentItem();
    }
    return item;
}

static int GetItemCategory(int id) {
    return ItemClass_LookupBounded(id)->category;
}

/* Takes `item` into the hands (only while driving normally, not after the
 * goal, not the item already held): finds a free item slot (ISESlot) and
 * sets it up, picks the target picker's kind, the hold pose and Mametchi's
 * face, and shows the cannon ammo and the HUD aids the item needs. Returns 0
 * if it could not. */
unsigned char KartDriver::EquipItem(int item) {
    if (currentState != KARTANIM_HANDLE) {
        return 0;
    }
    if (currentItemId == item) {
        return 0;
    }
    if (finished == 1) {
        return 0;
    }
    ItemUseStats *state = itemStats;
    state->equipped = 1;
    state->itemId = item;
    int slot = currentISESlot;
    if (slot != -1) {
        ClearCurrentItem();
    }
    for (slot = 0; slot < 10; slot++) {
        if (!seSlots[slot]->IsActive()) {
            break;
        }
    }
    if (slot >= 10) {
        SetAnimState(this, KARTANIM_NONE, 0, 1, 1.0f, 1.0f, 0.1f, -1.0f);
        holdPose = HOLDPOSE_EMPTY;
        return 0;
    }
    unsigned char effect = ItemClass_LookupBounded(item)->targetPick;
    if (item == ITEM_BANANA_HOU_2) {
        effect = ITEMTARGET_RANGED;
    } else if (item == ITEM_DOKU_BANANA_HOU_2) {
        effect = ITEMTARGET_RANGED;
    } else if (item == ITEM_KINOKO_HOU_2) {
        effect = ITEMTARGET_RANGED;
    }
    starLocked = 1;
    refusesItems = 0;
    iseActive = 1;
    noItems = 0;
    effectPhase = 0;
    currentISESlot = slot;
    currentItemId = item;
    if (targetPicker != 0) {
        targetPicker->Init((signed char)effect);
    }
    a2BC = -1.0f;
    chargeIconPending = 0;
    seSlots[slot]->Init(this, this->slot, contextSlot, item);
    SetAnimState(this, KARTANIM_ITEM_HANDLE, 0, 1, g_kartAnimHoldShellSpeed, g_kartAnimHoldShellBlendIn, g_kartAnimHoldShellBlendOut, g_kartAnimHoldShellWeight);
    if (chara == CHARA_WARIO && currentItemId == ITEM_ONARA) {
        holdPose = HOLDPOSE_FART;
        face = 0;
    } else if (chara == CHARA_WARIO && currentItemId == ITEM_HANAKUSO_BAKUDAN) {
        holdPose = HOLDPOSE_PICK;
        face = 2;
    } else if (chara == CHARA_DK && currentItemId == ITEM_JUMBO_BANANA) {
        holdPose = HOLDPOSE_FART;
        face = 1;
    } else if (chara == CHARA_YOSHI && currentItemId == ITEM_BERO) {
        holdPose = HOLDPOSE_FART;
        face = 0;
    } else if (ItemClass_LookupBounded(currentItemId)->throwType == 0) {
        holdPose = HOLDPOSE_PA;
        face = 1;
    } else {
        holdPose = HOLDPOSE_GOO;
        face = 0;
    }
    if (GetItemCategory(currentItemId) == ITEMCAT_CANNON) {
        if (currentItemId == ITEM_BANANA_HOU_2) {
            ShowCannonAmmo(0);
        } else if (currentItemId == ITEM_DOKU_BANANA_HOU_2) {
            ShowCannonAmmo(1);
        } else if (currentItemId == ITEM_KINOKO_HOU_2) {
            ShowCannonAmmo(2);
        } else if (currentItemId == ITEM_KILLER_2) {
            ShowCannonAmmo(3);
        }
        showAccessory = 1;
    }
    spinFrame = -1;
    if (fAllDisp != 0) {
        if (GetItemCategory(currentItemId) == ITEMCAT_PIE) {
            fAllDisp->visible = 1;
        }
        if (GetItemCategory(currentItemId) == ITEMCAT_DROP) {
            fAllDisp->visible = 1;
        }
        if (currentItemId == ITEM_KILLER_2) {
            fAllDisp->visible = 1;
        }
    }
    if (mslDisp != 0) {
        if ((GetItemCategory(currentItemId) == ITEMCAT_THROW || GetItemCategory(currentItemId) == ITEMCAT_CANNON) &&
            currentItemId != ITEM_KILLER_2 && (signed char)effect == -1) {
            mslDisp->flag = 1;
        }
    }
    chargeIconPending = 0;
    return 1;
}

/* Uses the held item (unless force, not in a jump and only with something
 * in the hands): counts the use by category (ItemUseStats), plays the use
 * animation the item or its category calls for (throwBack: the backward
 * throw, if the item allows it), and sets the item's use count (20 for the
 * hammers and punches, ...), the cannon's timer and the voice. */
unsigned char KartDriver::UseItem(unsigned char force, unsigned char throwBack) {
    if (!force) {
        if (currentState == KARTANIM_JUMP) {
            return 0;
        }
        if (currentState == KARTANIM_ITEM_JUMP) {
            return 0;
        }
        if (currentState == KARTANIM_FART_JUMP) {
            return 0;
        }
        if (currentState == KARTANIM_PICK_JUMP) {
            return 0;
        }
        if (holdPose == HOLDPOSE_EMPTY) {
            return 0;
        }
        if (currentISESlot == -1) {
            return 0;
        }
    }
    ItemClassRow *itemClass = ItemClass_LookupBounded(currentItemId);
    ItemUseStats *stats = itemStats;
    stats->used = 1;
    switch (ItemClass_LookupBounded(stats->itemId)->category) {
    case ITEMCAT_HAMMER:
        stats->hammer++;
        break;
    case ITEMCAT_POWERUP:
    case ITEMCAT_FOOD:
    case ITEMCAT_KART_GEAR:
    case ITEMCAT_BURST:
    case ITEMCAT_DASH:
        stats->selfUse++;
        break;
    case ITEMCAT_THROW:
    case ITEMCAT_PIE:
    case 8:
        stats->thrown++;
        break;
    case ITEMCAT_DROP:
    case ITEMCAT_CANNON:
        stats->dropped++;
        break;
    }
    if (throwBack == 1 && itemClass->canThrowBackward == 0) {
        throwBack = 0;
    }
    if (throwBack == 1) {
        itemKind = ITEMTARGET_NONE;
    } else if (currentItemId == ITEM_BANANA_HOU_2) {
        itemKind = ITEMTARGET_RANGED;
    } else if (currentItemId == ITEM_DOKU_BANANA_HOU_2) {
        itemKind = ITEMTARGET_RANGED;
    } else if (currentItemId == ITEM_KINOKO_HOU_2) {
        itemKind = ITEMTARGET_RANGED;
    } else {
        itemKind = itemClass->targetPick;
    }
    if (currentItemId == ITEM_BIYOYON_PUNCH) {
        SetAnimState(this, KARTANIM_BIYOYONPUNCH, (int)itemClass, 0, 1.0f, 0.1f, 0.1f, 95.0f);
    } else if (currentItemId == ITEM_NINNIKU) {
        SetAnimState(this, KARTANIM_ITEM_EAT, (int)itemClass, 0, 1.0f, 0.1f, 0.1f, 25.0f);
    } else if (currentItemId == ITEM_ONARA) {
        SetAnimState(this, KARTANIM_FART_ATTACK, (int)itemClass, 0, 1.0f, 0.1f, 0.1f, 25.0f);
    } else if (currentItemId == ITEM_PRINCESS_DRINK) {
        SetAnimState(this, KARTANIM_BIYOYONPUNCH, (int)itemClass, 0, 1.0f, 0.1f, 0.1f, 25.0f);
    } else if (currentItemId == ITEM_NIKU) {
        SetAnimState(this, KARTANIM_BIYOYONPUNCH, (int)itemClass, 0, 1.0f, 0.1f, 0.1f, 25.0f);
    } else if (currentItemId == ITEM_KILLER_2) {
        SetAnimState(this, KARTANIM_ITEM_EAT, (int)itemClass, 0, 1.0f, 0.1f, 0.1f, 50.0f);
    } else if (currentItemId == ITEM_HONOO_NO_MOTO) {
        SetAnimState(this, KARTANIM_FART_ATTACK, (int)itemClass, 0, 1.0f, 0.1f, 0.1f, 85.0f);
    } else if (currentItemId == ITEM_OISII_BANANA) {
        SetAnimState(this, KARTANIM_FART_ATTACK, (int)itemClass, 0, 1.0f, 0.1f, 0.1f, 25.0f);
    } else if (currentItemId == ITEM_CONGA) {
        SetAnimState(this, KARTANIM_CONGA, (int)itemClass, 0, 1.0f, 0.1f, 0.1f, 215.0f);
    } else if (currentItemId == ITEM_MONSTER_ESA) {
        SetAnimState(this, KARTANIM_BIYOYONPUNCH, (int)itemClass, 0, 1.0f, 0.1f, 0.1f, 25.0f);
    } else if (currentItemId == ITEM_BERO) {
        SetAnimState(this, KARTANIM_BIYOYONPUNCH, (int)itemClass, 0, 1.0f, 0.1f, 0.1f, 95.0f);
    } else if (throwBack == 1) {
        SetAnimState(this, KARTANIM_ITEM_B_ATTACK, (int)itemClass, 0, g_kartAnimUseItemSpeed, g_kartAnimUseItemBlendIn, g_kartAnimUseItemBlendOut, g_kartAnimUseItemWeight);
    } else if (currentItemId == ITEM_TARU) {
        SetAnimState(this, KARTANIM_BIYOYONPUNCH, (int)itemClass, 0, 1.0f, 0.1f, 0.1f, 25.0f);
    } else if (itemClass->category == ITEMCAT_THROW) {
        SetAnimState(this, KARTANIM_ITEM_ATTACK, (int)itemClass, 0, g_kartAnimUseItemSpeed, g_kartAnimUseItemBlendIn, g_kartAnimUseItemBlendOut, g_kartAnimUseItemWeight);
    } else if (itemClass->category == ITEMCAT_PIE) {
        SetAnimState(this, KARTANIM_ITEM_B_ATTACK, (int)itemClass, 0, g_kartAnimUseItemSpeed, g_kartAnimUseItemBlendIn, g_kartAnimUseItemBlendOut, g_kartAnimUseItemWeight);
    } else if (itemClass->category == ITEMCAT_DROP) {
        SetAnimState(this, KARTANIM_ITEM_B_ATTACK, (int)itemClass, 0, g_kartAnimUseItemSpeed, g_kartAnimUseItemBlendIn, g_kartAnimUseItemBlendOut, g_kartAnimUseItemWeight);
    } else if (itemClass->category == ITEMCAT_DASH) {
        SetAnimState(this, KARTANIM_TURBO_LV1, (int)itemClass, 0, g_kartAnimTurboSpeed, g_kartAnimTurboBlendIn, g_kartAnimTurboBlendOut, g_kartAnimTurboWeight);
    } else if (itemClass->category == ITEMCAT_HAMMER) {
        SetAnimState(this, KARTANIM_HAMMER, (int)itemClass, 0, g_kartAnimHammerSpeed, g_kartAnimHammerBlendIn, g_kartAnimHammerBlendOut, g_kartAnimHammerWeight);
    } else if (itemClass->category == ITEMCAT_FOOD) {
        SetAnimState(this, KARTANIM_ABSORPTION, (int)itemClass, 0, g_kartAnimUseItemSpeed, g_kartAnimUseItemBlendIn, g_kartAnimUseItemBlendOut, g_kartAnimUseItemWeight);
    } else if (itemClass->category == ITEMCAT_CANNON) {
        SetAnimState(this, KARTANIM_BAZOOKA, (int)itemClass, 0, g_kartAnimBazookaSpeed, g_kartAnimBazookaBlendIn, g_kartAnimBazookaBlendOut, g_kartAnimBazookaWeight);
    } else {
        SetAnimState(this, KARTANIM_ITEM_ATTACK, (int)itemClass, 0, g_kartAnimUseItemSpeed, g_kartAnimUseItemBlendIn, g_kartAnimUseItemBlendOut, g_kartAnimUseItemWeight);
    }
    if (currentItemId == ITEM_KLAXON) {
        if (starLocked == 1) {
            starLocked = 0;
            klaxonTime = 60.0f;
        }
        itemResult = 0x2716;
    } else {
        holdPose = HOLDPOSE_EMPTY;
    }
    if (currentItemId == ITEM_HAMMER_L) {
        itemResult = 20;
    } else if (currentItemId == ITEM_HAMMER_M) {
        itemResult = 20;
    } else if (currentItemId == ITEM_KINOKO_HAMMER) {
        itemResult = 20;
    } else if (currentItemId == ITEM_PIKOPIKO_HAMMER) {
        itemResult = 20;
    } else if (currentItemId == ITEM_PIKOPIKO_HAMMER_W) {
        itemResult = 20;
    } else if (currentItemId == ITEM_10T_HAMMER) {
        itemResult = 20;
    } else if (currentItemId == ITEM_MONSTER_HAMMER) {
        itemResult = 20;
    } else if (currentItemId == ITEM_HARISEN) {
        itemResult = 20;
    } else if (currentItemId == ITEM_BIYOYON_PUNCH) {
        itemResult = 20;
    } else if (currentItemId == ITEM_BERO) {
        itemResult = 20;
    } else if (currentItemId == ITEM_DENGEKI_STICK) {
        itemResult = 20;
    } else if (currentItemId == ITEM_FRYING_PAN) {
        itemResult = 20;
    } else if (currentItemId == ITEM_CONGA) {
        itemResult = 2;
    } else if (currentItemId == ITEM_HONOO_NO_MOTO) {
        itemResult = 3;
    } else if (currentItemId == ITEM_DODEKA_ENPITU) {
        itemResult = 10;
    } else if (currentItemId == ITEM_SPANNER) {
        itemResult = 10;
    }
    spinAngle = 0.0f;
    if (currentItemId == ITEM_KILLER_2) {
        spinFrame = 0;
    } else {
        spinFrame = -1;
    }
    if (currentItemId == ITEM_DENGEKI_STICK) {
        seSlots[currentISESlot]->StopEffect(1, 1);
    }
    if (itemClass->category == ITEMCAT_CANNON) {
        equipTimer = 0x2C;
    }
    if (itemClass->category == ITEMCAT_THROW) {
        chargeIconPending = 1;
    }
    if (throwBack == 1) {
        this->throwBack = 1;
    } else {
        this->throwBack = 0;
    }
    if (currentItemId == ITEM_MAGIC_HAND) {
        noItems = 1;
    } else if (currentItemId == ITEM_HEART) {
        noItems = 1;
    } else if (currentItemId == ITEM_KYUUSYUU_KINOKO) {
        noItems = 1;
    } else if (currentItemId == ITEM_HANSYA_SHIELD) {
        noItems = 1;
    } else {
        noItems = 0;
    }
    refusesItems = 1;
    RaceVoice_OnItemUse(raceSlot, currentItemId);
    return 1;
}

/* Drops the held item and its pose (back to KARTANIM_NONE) when the hands
 * hold one; 0 when they are empty. */
int KartDriver::ResetHoldPose() {
    if (holdPose == HOLDPOSE_EMPTY) {
        return 0;
    }
    CancelCurrentItem();
    return 1;
}

int KartDriver::GetAnimState() {
    return currentState;
}

/* 0 while the kart cannot take an item: no animation state, in an item
 * attack, refusing items, or (with checkNoItems) under noItems. The first
 * test is made twice in the original. */
unsigned char KartDriver::CanReceiveItem(unsigned char checkNoItems) {
    int state = currentState;
    if (state == KARTANIM_NONE) return 0;
    if (state == KARTANIM_NONE) return 0;
    if (state == KARTANIM_ITEM_ATTACK) return 0;
    if (state == KARTANIM_ITEM_B_ATTACK) return 0;
    if (refusesItems == 1) return 0;
    if ((checkNoItems != 0) && (noItems == 1)) return 0;
    return 1;
}

void KartDriver::UpdateHomingMarker() {
    homingMarker->Update();
}

/* Only the kart in g_kartStartSlot (the cabinet's own) draws its marker. */
int KartDriver::DrawHomingMarker() {
    if (raceSlot != g_kartStartSlot) {
        return 0;
    }
    homingMarker->Draw();
    return 1;
}

int KartDriver::SetVelocity(Vec *vec) {
    if (vec == 0) {
        return 0;
    }
    velocity[0] = vec->x;
    velocity[1] = vec->y;
    velocity[2] = vec->z;
    return 1;
}

Vec *KartDriver::GetVelocityPtr() {
    return (Vec *)velocity;
}

float KartDriver::GetVelocityMagnitude() {
    return PSVECMag((Vec *)velocity);
}

/* The laps still to go (never below 0). */
void KartDriver::SetRemainingLaps(int laps) {
    lap = (laps < 0) ? 0 : laps;
}

int KartDriver::RecordFinishRank(unsigned char finished) {
    if (rankFixed == 1) {
        return rank;
    }
    rank = RankSlot_AppendOrUpdate(localPlayer, slot, chara, (RankSlotName *)playerName, 0, 0,
                                             rankIcon, finished, 0.0f, 0.0f, -1);
    rankFixed = 1;
    return rank;
}

/*
 * Kart rank-slot registration, 0x8003F418..0x8003F518.
 */
int KartDriver::RecordRank() {
    if (rankFixed == 1) {
        return rank;
    }
    rank = RankSlot_AppendOrUpdate(localPlayer, slot, chara, (RankSlotName *)playerName, 0, 0,
                                             rankIcon, 1, 0.0f, 0.0f, rank);
    rankFixed = 1;
    return rank;
}

void KartDriver::SetParticipantIndex(int value) {
    participantIndex = value;
}

ISESlot *KartDriver::GetCurrentISESlot() {
    if (currentISESlot < 0) {
        return 0;
    }
    return seSlots[currentISESlot];
}

void KartDriver::SetGoalReached(unsigned char value) {
    goalReached = value;
}

void KartDriver::SetPlayerName(unsigned short *src) {
    if (src == 0) {
        playerName[0] = 0;
        return;
    }
    for (int i = 0; i < 5; i++) playerName[i] = src[i];
    playerName[5] = 0;
}

void KartDriver::SetRankIcon(int value) {
    rankIcon = value;
}

/*
 * Small field accessors, 0x8003F364..0x8003F418.
 */
void KartDriver::ToggleLapSegment(int segment) {
    if (segment == -1) {
        lapSegment = (lapSegment + 1) % 2;
    } else {
        lapSegment = segment;
    }
}

/* 0x8003F2D8: tells the player's super star panel (clRubStar::OnItem) and
 * this kart's rubDisp which item sticks to the kart (ITEMFX_KIN_STUCK), or
 * -1 for none; KartVisual calls it every frame. */
void KartDriver::ReportStuckItem(int itemId) {
    clCarObject *car = GetPlayerCarObject();

    if (car != 0) {
        clRubStar *target = car->GetDriver()->rubStar;
        if (target != 0) {
            target->OnItem(itemId, this);
        }
    }
    if (localPlayer && rubDisp != 0) {
        if (rubDispId == -1) {
            rubDisp->Show(itemId);
        }
        rubDispId = itemId;
    }
}

/* KartDriver::ReleaseHeldItem @ 0x8003F13C: once the use animation reaches
 * frame 9, has the item's ISE slot release it (ISESlot::RequestRelease:
 * 5 thrown forward, 6 backwards, 3 eaten) and clears the held item. */
int KartDriver::ReleaseHeldItem(int releaseMode) {
    if (currentISESlot == -1) {
        return 0;
    }
    if (animFrame >= 9.0f) {
        if (iseActive == 1) {
            if (itemKind == ITEMTARGET_RANGED && homingMarker->IsLockedOn() && targetPicker != 0 &&
                targetPicker->GetTarget() != 0) {
                seSlots[currentISESlot]->SetHomingTarget(targetPicker->GetTarget()->kart, this);
                RaceVoice_SetHomingTarget(raceSlot, targetPicker->GetTarget()->kart->raceSlot);
            }
            seSlots[currentISESlot]->RequestRelease(releaseMode);
        }
        iseActive = 0;
        ClearCurrentItem();
    }
    return 1;
}

/* KartDriver::TickHonooNoMoto @ 0x8003EF20: the fire breath (ITEM_HONOO_NO_MOTO):
 * steps the held item effect and keeps
 * its trailing sound effect following the kart until the item is cleared. */
int KartDriver::TickHonooNoMoto() {
    int slot = currentISESlot;

    if (slot == -1) {
        return 0;
    }
    if (effectPhase == 0 && animFrame >= 5.0f) {
        seSlots[slot]->RequestRelease(5);
        effectPhase = 1;
    }
    int se = ((raceSlot & 0xF) << 27) | 0xB3;
    if (effectPhase == 1) {
        Vec pos;

        if (!SoundMgr_IsActive(se)) {
            SoundMgr_PlaySE(se);
        }
        GetJointPosition(-1, &pos);
        SoundMgr_SetPos(se, &pos);
    }
    if (itemResult != 0 && animFrame >= 85.0f) {
        animFrame = 15.0f;
        itemResult--;
    }
    if (effectPhase == 1 && animFrame >= 85.0f) {
        seSlots[currentISESlot]->SetItemLaunch(ITEM_LAUNCH_RELEASE);
        effectPhase = 2;
        ClearCurrentItem();
        SoundMgr_Stop(se);
    }
    return 1;
}

/* KartDriver::TickConga @ 0x8003ED8C: the conga drum (ITEM_CONGA): steps the beat
 * of the held item effect and clears the item once the stun has run its course. */
int KartDriver::TickConga() {
    int slot = currentISESlot;

    if (slot == -1) {
        return 0;
    }
    if (effectPhase == 0 && animFrame >= 14.0f) {
        seSlots[slot]->StopEffect(0, 1);
        effectPhase = 1;
    }
    if (itemResult != 0 && animFrame >= 190.0f) {
        animFrame = 10.0f;
        itemResult--;
    }
    if (effectPhase == 1 && animFrame >= 200.0f) {
        seSlots[currentISESlot]->SetItemLaunch(ITEM_LAUNCH_RELEASE);
        effectPhase = 2;
        ClearCurrentItem();
    }
    return 1;
}

/* KartDriver::TickHammerAttack @ 0x8003EB20: the hammer swing (KARTANIM_HAMMER):
 * runs the repeating stage timer, playing the hit sound for item kinds 4/5
 * and clearing the item when its uses run out. */
int KartDriver::TickHammerAttack() {
    if (stageTimer <= 0.0f) {
        float scale = 0.0f;

        if (stageLength < 0.0f) {
            if (targetPicker != 0 && targetPicker->GetTarget() != 0) {
                scale = targetPicker->GetTarget()->side;
            }
        } else {
            scale = stageLength;
        }
        animFrame = 20.0f * scale + dt;
        seSlots[currentISESlot]->StopEffect(0, 1);
    }
    stageTimer += dt;
    if (stageTimer >= 13.0f && stageArmed == 1) {
        stageArmed = 0;
        if (currentItemId == ITEM_PIKOPIKO_HAMMER || currentItemId == ITEM_PIKOPIKO_HAMMER_W) {
            Vec pos;

            SoundMgr_PlaySE(0xC0);
            GetJointPosition(-1, &pos);
            SoundMgr_SetPos(0xC0, &pos);
        }
        if (itemResult > 0 && --itemResult == 0) {
            ClearCurrentItem();
            frameEnd = 2.0f + animFrame;
        }
    }
    if (stageTimer >= 19.0f && itemResult != 0) {
        stageArmed = 1;
        stageTimer = 0.0f;
    }
    return 1;
}

/* The rest of a stage: at frame `hit` one use is spent (the last one ends the
 * item), at `rearm` the next stage starts. */
inline void KartDriver::TickStage(float hit, float rearm) {
    stageTimer += dt;
    if (stageTimer >= hit && stageArmed == 1) {
        stageArmed = 0;
        if (itemResult > 0 && --itemResult == 0) {
            ClearCurrentItem();
            frameEnd = 2.0f + animFrame;
        }
    }
    if (stageTimer >= rearm && itemResult != 0) {
        stageArmed = 1;
        stageTimer = 0.0f;
    }
}

/* KartDriver::TickBiyoyonPunch @ 0x8003E8BC: the spring punch (ITEM_BIYOYON_PUNCH);
 * waits out the wind-up, then runs the stage timer like TickBeroAttack. */
int KartDriver::TickBiyoyonPunch() {
    if (animFrame < 10.0f) {
        animFrame += dt;
        if (animFrame >= 10.0f) {
            stageTimer = 0.0f;
        }
        return 1;
    }
    if (stageTimer <= 0.0f) {
        float scale = 0.0f;

        if (stageLength < 0.0f) {
            if (targetPicker != 0 && targetPicker->GetTarget() != 0) {
                int rank = targetPicker->GetTarget()->side;

                if (rank == 1) {
                    rank = 2;
                } else if (rank == 2) {
                    rank = 1;
                }
                scale = rank;
            }
        } else {
            scale = stageLength;
        }
        animFrame = 20.0f * scale + 10.0f + dt;
        seSlots[currentISESlot]->StopEffect(0, 1);
    }
    TickStage(16.0f, 19.0f);
    return 1;
}

/* KartDriver::TickBeroAttack @ 0x8003E694: the tongue attack (ITEM_BERO, in
 * KARTANIM_BIYOYONPUNCH): runs the repeating stage timer, clearing the
 * item when its uses run out. */
int KartDriver::TickBeroAttack() {
    if (stageTimer <= 0.0f) {
        float scale = 0.0f;

        if (stageLength < 0.0f) {
            if (targetPicker != 0 && targetPicker->GetTarget() != 0) {
                scale = targetPicker->GetTarget()->side;
                seSlots[currentISESlot]->SetHomingTarget(targetPicker->GetTarget()->kart, this);
            }
        } else {
            scale = stageLength;
        }
        animFrame = 30.0f * scale + dt;
        seSlots[currentISESlot]->StopEffect(0, 1);
    }
    TickStage(26.0f, 29.0f);
    return 1;
}

/* 0x8003E540: per-frame handler while the kart holds the klaxon: each
 * item-button press sounds it again, the sound stops when itemResult counts
 * down to 10000, and the item is dropped once klaxonTime runs out. */
int KartDriver::TickKlaxon(int buttons) {
    KARTITEM_ASSERT(this != 0);
    KARTITEM_ASSERT(buttons != 0);
    KARTITEM_ASSERT(klaxonTime >= 0.0f);
    KARTITEM_ASSERT(itemResult >= 0);
    KARTITEM_ASSERT(starLocked <= 1);
    if (starLocked == 1) {
        return; /* no value, as in the target: `return 0;` does not match (12-27) */
    }
    if (Input_IsItemButtonPressed(buttons)) {
        UseItem(0, 0);
    }
    if (itemResult > 10000) {
        if (--itemResult == 10000) {
            seSlots[currentISESlot]->StopEffect(0, 1);
        }
    }
    if ((klaxonTime -= 1.0f) < 0.0f) {
        ClearCurrentItem();
        holdPose = HOLDPOSE_EMPTY;
    }
    return 1;
}

/* 0x8003E41C: switch to animation state `state` (-1 = none) and play the
 * sound effect tied to states 0x17 and 0x1C. */
void SetAnimState(void *obj, int state, int param, unsigned char loop,
                  float speed, float blendIn, float blendOut, float weight)
{
    KartDriver *self = (KartDriver *)obj;

    if (state != KARTANIM_NONE && self->parts[state] == 0) {
        return;
    }
    int prev = self->currentState;
    if (prev == KARTANIM_HANDLE) {
        self->previousState = prev + self->holdPose;
    } else if (prev == KARTANIM_NONE) {
        self->previousState = prev + self->holdPose;
    } else {
        self->previousState = prev;
    }
    self->currentState = state;
    self->animLoop = loop;
    self->dt = speed;
    self->blendStep = blendIn;
    self->speed = blendOut;
    self->frameEnd = weight;
    self->stateBlend = 0.0f;
    self->returnBlend = 0.0f;
    self->animFrame = 0.0f;
    self->animParam = param;
    self->stageTimer = 0.0f;
    self->itemResult = 10;
    self->stageLength = -1.0f;
    self->stageArmed = 1;
    float *m = *self->model->GetJObjLocalMatrix();
    if (state == KARTANIM_ITEM_ATTACK) {
        SoundMgr_PlaySE(0x68);
        SoundMgr_SetPosXYZ(0x68, m[3], m[7], m[11]);
    } else if (state == KARTANIM_ITEM_B_ATTACK) {
        SoundMgr_PlaySE(0x69);
        SoundMgr_SetPosXYZ(0x69, m[3], m[7], m[11]);
    }
}

/* Each frame while an accessory is shown (the cannon, the Killer): places it
 * at the hand, turning it for the Killer's swing, and runs the cannon's
 * timer: at 30 frames left the shot (the *_HIT item) leaves the muzzle,
 * homing on the locked target for the ranged ones; at 0 the item is gone. */
int KartDriver::UpdateEquipped() {
    float (*bodyMtx)[4];
    Mtx m;

    if (accessory == 0) {
        return 0;
    }
    HSD_JObj *jobj = handNull;
    if (jobj == 0) {
        return 0;
    }
    if (showAccessory == 0) {
        return 0;
    }
    bodyMtx = jobj == 0 ? 0 : HSD_JObjGetMtxPtr(jobj);
    if (spinFrame >= 0) {
        Mtx rot;

        PSMTXCopy(matrixSource, m);
        m[0][3] = m[1][3] = m[2][3] = 0.0f;
        PSMTXRotRad(rot, 'Y', 0.017453292f * -spinAngle);
        PSMTXConcat(rot, m, m);
        if (spinFrame > 1 && spinFrame < 11) {
            if ((spinAngle += 20.0f) >= 200.0f) {
                spinAngle = 200.0f;
            }
        } else if (spinFrame > 26 && spinFrame < 40) {
            if ((spinAngle -= 14.285714f) <= 0.0f) {
                spinAngle = 0.0f;
            }
        }
        spinFrame++;
    } else {
        PSMTXCopy(matrixSource, m);
    }
    m[0][3] = bodyMtx[0][3];
    m[1][3] = bodyMtx[1][3];
    m[2][3] = bodyMtx[2][3];
    accessory->BindMatrixSource(m, 0);
    accessory->DriveAnimMatrix();
    if (equipTimer != 0) {
        equipTimer--;
        if (equipTimer == 0) {
            ClearCurrentItem();
            currentState = KARTANIM_HANDLE;
            animLoop = 1;
            returnBlend = 1.2f;
        }
        if (equipTimer == 30) {
            int id = 0;
            int alias = 0xFF;
            float (*muzzleMtx)[4];
            Vec pos;
            Vec dir;

            if (currentItemId == ITEM_BANANA_HOU_2) {
                id = ITEM_BANANA_HOU_2_HIT;
                alias = ITEM_BANANA_HOU_2_HIT;
            } else if (currentItemId == ITEM_DOKU_BANANA_HOU_2) {
                id = ITEM_DOKU_BANANA_HOU_2_HIT;
                alias = ITEM_DOKU_BANANA_HOU_2_HIT;
            } else if (currentItemId == ITEM_KINOKO_HOU_2) {
                id = ITEM_KINOKO_HOU_2_HIT;
                alias = ITEM_KINOKO_HOU_2_HIT;
            } else if (currentItemId == ITEM_KILLER_2) {
                id = ITEM_KILLER_2_HIT;
                alias = ITEM_KILLER_2_HIT;
            }
            ItemObject *obj = ItemObject_SpawnWithAlias(id, alias);
            jobj = bazookaItemJoint;
            muzzleMtx = jobj == 0 ? 0 : HSD_JObjGetMtxPtr(jobj);
            Mtx_GetTranslation(&pos, muzzleMtx);
            dir.x = m[0][2];
            dir.y = 0.0f;
            dir.z = m[2][2];
            PSVECNormalize(&dir, &dir);
            ItemObject_WritePositionTo(obj, pos);
            ItemObject_SetDirection(obj, dir);
            ItemObject_SetOwner(obj, contextSlot, this);
            if (itemKind == ITEMTARGET_RANGED && homingMarker->IsLockedOn() && targetPicker != 0 &&
                targetPicker->GetTarget() != 0) {
                ItemObject_SetHomingTarget(obj, targetPicker->GetTarget()->kart);
            }
        }
    }
    return 1;
}

/* KartDriver::ShowCannonAmmo @ 0x8003DDAC: show the bazooka accessory's
 * joint for the shot (banana, poison banana, dash mushroom or killer) and
 * hide the other three. */
int KartDriver::ShowCannonAmmo(int index) {
    if (accessory == 0) {
        return 0;
    }
    switch (index) {
    case 0:
        if (bazookaBananaJoint) accessory->ShowJObj(bazookaBananaJoint, JOBJ_HIDDEN);
        if (bazookaPoisonBananaJoint) accessory->HideJObj(bazookaPoisonBananaJoint, JOBJ_HIDDEN);
        if (bazookaDashMushroomJoint) accessory->HideJObj(bazookaDashMushroomJoint, JOBJ_HIDDEN);
        if (bazookaKillerJoint) accessory->HideJObj(bazookaKillerJoint, JOBJ_HIDDEN);
        break;
    case 1:
        if (bazookaBananaJoint) accessory->HideJObj(bazookaBananaJoint, JOBJ_HIDDEN);
        if (bazookaPoisonBananaJoint) accessory->ShowJObj(bazookaPoisonBananaJoint, JOBJ_HIDDEN);
        if (bazookaDashMushroomJoint) accessory->HideJObj(bazookaDashMushroomJoint, JOBJ_HIDDEN);
        if (bazookaKillerJoint) accessory->HideJObj(bazookaKillerJoint, JOBJ_HIDDEN);
        break;
    case 2:
        if (bazookaBananaJoint) accessory->HideJObj(bazookaBananaJoint, JOBJ_HIDDEN);
        if (bazookaPoisonBananaJoint) accessory->HideJObj(bazookaPoisonBananaJoint, JOBJ_HIDDEN);
        if (bazookaDashMushroomJoint) accessory->ShowJObj(bazookaDashMushroomJoint, JOBJ_HIDDEN);
        if (bazookaKillerJoint) accessory->HideJObj(bazookaKillerJoint, JOBJ_HIDDEN);
        break;
    default:
        if (bazookaBananaJoint) accessory->HideJObj(bazookaBananaJoint, JOBJ_HIDDEN);
        if (bazookaPoisonBananaJoint) accessory->HideJObj(bazookaPoisonBananaJoint, JOBJ_HIDDEN);
        if (bazookaDashMushroomJoint) accessory->HideJObj(bazookaDashMushroomJoint, JOBJ_HIDDEN);
        if (bazookaKillerJoint) accessory->ShowJObj(bazookaKillerJoint, JOBJ_HIDDEN);
        break;
    }
    return 1;
}

/* 0x8003DCD4: true if from->to points behind the kart: its XZ cosine
 * with the kart's forward axis is below -0.4 (more than about 114 degrees
 * apart). */
unsigned char KartDriver::IsBehind(Vec *from, Vec *to) {
    float(*m)[4] = GetKartRootMtx();
    Vec fwd;
    Vec dir;

    fwd.x = m[0][2];
    fwd.y = 0.0f;
    fwd.z = m[2][2];
    dir.x = to->x - from->x;
    dir.y = 0.0f;
    dir.z = to->z - from->z;
    PSVECNormalize(&fwd, &fwd);
    PSVECNormalize(&dir, &dir);
    if (PSVECDotProduct(&fwd, &dir) < (-0.4f)) {
        return 1;
    }
    return 0;
}
