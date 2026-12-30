/* The kart driver's items and set-up: the item handlers and effect state, then
 * KartDriver::InitFull's parts (item use, reactions, joints, the per-frame
 * item state machine, the constructor), the destructor and the display block
 * constructor. One unit: the parts share one float literal pool
 * (tools/float_pool_bounds.py). The state machine calls KartDriver::TickKlaxon
 * out of line: it is just too heavy to auto-inline (see there). */
/* The kart driver's C++ member objects (KartDriver::InitFull constructs
 * them) are declared first, so the C parts below find the tags defined. */
#include "game/DegToRad.h"
#include "game/FloatStep.h"
#include "game/SoundIds.h"
#include "game/KartItem.h"
#include "game/types/RaceContextArray.h"
#include "game/HomingMarker.h"
#include "game/types/clCamera.h"
#include "game/types/ItemClassRow.h"
#include "game/MtxTranslationInline.h"
#include "game/GameIds.h"
#include "game/ItemObjectManager.h"
#include "game/types/clCarObject.h"
#include "game/types/ISESlot.h"
#include "game/RaceSound.h"
#include "game/miyazakishare/DListUtil.h"
#include "game/voice/RaceVoice.h"
#include "game/types/RearTargetPicker.h"
#include "game/types/clFAllDisp.h"
#include "game/types/clMslDisp.h"
#include "game/types/clRubDisp.h"
#include "game/types/clRubStar.h"
#include "game/clNormal3D.h"
#include "game/ItemEffectBusPrivate.h"
#include "game/types/KartTireFX.h"
#include "game/types/ItemUseStats.h"
#include "game/clGame.h"
#include "game/types/KartAnimId.h"
#include "game/types/KartDriver.h"
#include "game/PathCursor.h"
#include "game/types/HSD_JObj.h"
#include "game/types/Vec.h"
#include "sysdolphin/baselib/jobj.h"
#include <dolphin/mtx.h>
#include "game/ItemObjectAccess.h"
#include "game/ItemTracker.h"
#include "game/types/RearTarget.h"
#include "game/car.h"
#include "game/speed_curves.h"
#include "game/types/CharacterData.h"
#include "game/ItemClassTable.h"
#include "game/KartJointData.h"
#include "game/Cull_SphereInFrustum.h"
#include "game/types/ScopedTimer.h"
#include "game/types/KartModelFiles.h"
#include "game/BootDispatcher.h"
#include "game/types/clShadow.h"
#include "game/types/operator_new.h"
#include "game/JObjInline.h"
#include "game/SoundOnceInline.h"
#include "game/KeepWithin.h"

/* Work byte 0 of the held item set: the klaxon and the conga blast their
 * ring, a hammer swings (HornWork::blast, ShellHoldWork::fired). */
inline void KartDriver::FireHeldItem() {
    seSlots[currentISESlot]->SetItemWorkByte(0, 1);
}

/* The klaxon's honk comes 6 frames after a press: UseItem sets
 * KartDriver::usesLeft to KLAXON_HONK_AT + 6 and TickKlaxon counts it
 * down. */
enum { KLAXON_HONK_AT = 10000 };

/* The model file tables. Their strings are literals: the compiler places an
 * initializer's literals in .rodata while it parses it, which is where the
 * target has them. */
/* 118 item kinds (ITEM_*) in an order of their own, green shell, banana,
 * tornado, ..., then two zeros. Nothing reads it. */
static unsigned char s_unreadItemOrder[120] = {
    ITEM_MIDORI_KOURA, ITEM_BANANA, ITEM_TATUMAKI, ITEM_BLACK_KOURA, ITEM_DOKU_BANANA_HOU_2, ITEM_GOLD_KOURA,
    ITEM_GOLD_BANANA, ITEM_BANANA_HOU_2, ITEM_HIGH_BEAM, ITEM_PIE, ITEM_TARAI, ITEM_ENRAKU, ITEM_GOLD_TARAI,
    ITEM_TERESA, ITEM_KAKUKAKU_TIYA, ITEM_DEKATIBI_TIYA, ITEM_ONBORO_HANDLE, ITEM_HARISENBON, ITEM_KLAXON,
    ITEM_GABYOU, ITEM_NEBANEBA_OIL, ITEM_DENGEKI_STICK, ITEM_RAI_UN, ITEM_YUKI_GUMO, ITEM_KANNSYAKU_DAMA,
    ITEM_AKIKAN, ITEM_JIGEN_BAKUDAN_SMALL, ITEM_JIGEN_BAKUDAN_BIG, ITEM_HANDLE_KIN, ITEM_MEMAI_KIN,
    ITEM_ITEM_FUUIN_MISILE, ITEM_MAGIC_HAND, ITEM_KINOKO_HOU_2, ITEM_AMA_GUMO, ITEM_USO_ALARM,
    ITEM_JUMP_FUUIN_MISILE, ITEM_DASH_KINOKO, ITEM_KYUUSYUU_KINOKO, ITEM_TOUMEI_KINOKO, ITEM_NURUNURU_KINOKO,
    ITEM_KYODAIKA_KINOKO, ITEM_HEAVY_KINOKO, ITEM_SHIELD, ITEM_HANSYA_SHIELD, ITEM_RAKUGAKI_PEN,
    ITEM_WARAI_BUKURO, ITEM_ONCHI_SPEAKER, ITEM_STAR, ITEM_FIRE_BALL_M, ITEM_FIRE_BALL_L, ITEM_HAMMER_M,
    ITEM_HAMMER_L, ITEM_BLOCK_M, ITEM_BLOCK_L, ITEM_SPECIAL_COIN_M, ITEM_SPECIAL_COIN_L, ITEM_WANWAN,
    ITEM_PRINCESS_DRINK, ITEM_PRINCESS_BIRD, ITEM_FRYING_PAN, ITEM_PAKKUN_FLOWER, ITEM_CAKE, ITEM_HEART,
    ITEM_SHELL_BODY, ITEM_KUPPA_NO_KOURA, ITEM_HONOO_NO_MOTO, ITEM_KILLER_2, ITEM_NIKU, ITEM_DOSSUN,
    ITEM_WARIO_CAR, ITEM_HANAKUSO_BAKUDAN, ITEM_BIYOYON_PUNCH, ITEM_ONARA, ITEM_NINNIKU, ITEM_BOM_HEI,
    ITEM_TAMAGO_BODY, ITEM_GOROGOR_TAMAGO, ITEM_HARISEN, ITEM_NAZO_NO_TAMAGO, ITEM_MELON, ITEM_BERO,
    ITEM_MIRACLE_KINOKO, ITEM_DOKU_KINOKO, ITEM_KINOKO_HAMMER, ITEM_KINOKO_NO_KONA, ITEM_GENKI_KINOKO,
    ITEM_GENKAKU_KINOKO, ITEM_STAR_BANANA, ITEM_TARU, ITEM_10T_HAMMER, ITEM_JUMBO_BANANA, ITEM_OISII_BANANA,
    ITEM_CONGA, ITEM_POWER_ESA, ITEM_POOKA, ITEM_PIKOPIKO_HAMMER, ITEM_PIKOPIKO_HAMMER_W, ITEM_RARRY_X,
    ITEM_FAIRY, ITEM_BOSS_GARAGA, ITEM_MONSTER_SHIELD, ITEM_PETIT_MONSTER, ITEM_MONSTER_HAMMER,
    ITEM_BIKUURI_BALL, ITEM_MONSTER_ESA, ITEM_REIKONKA, ITEM_TATUMAKI_HIT, ITEM_HIGH_BEAM_HIT,
    ITEM_ENRAKU_HIT, ITEM_NEBANEBA_OIL_HIT, ITEM_PAKKUN_FLOWER_HIT, ITEM_HONOO_NO_MOTO_HIT, ITEM_KILLER_2_HIT,
    ITEM_ONARA_HIT, ITEM_KINOKO_NO_KONA_HIT, ITEM_RARRY_X_HIT, ITEM_BIKUURI_BALL_HIT, ITEM_BOMB_EXPLOSION,
};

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

/* Each character's handlebar and its three tambourine parts, which take the
 * place of parts 0, 5, 10 and 15 in the WC challenge
 * (KartDriver::InitFull). */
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
    { 0, "robo_mario_hyouji_b.dat", "robo_mario_bone_a.dat", "robo_mario_bone_b.dat", 0, 0, sRoboMarioMotionFiles, 0.0f, 0, 0.0f, 0 },
    { 0, "robo_mario_hyouji_w.dat", "robo_mario_bone_a.dat", "robo_mario_bone_b.dat", 0, 0, sRoboMarioMotionFiles, 0.0f, 0, 0.0f, 0 },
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

typedef struct HSD_AObj HSD_AObj;
typedef struct HSD_DObj HSD_DObj;
typedef struct HSD_RObj HSD_RObj;

extern const char *g_jointNameInfo, *g_jointNameHandNull, *g_jointNameHandGoo, *g_jointNameHandPa, *g_jointNameHead;

/* The item-use counters. Their .data (the two switch tables of the inline
 * category steps) starts four-byte aligned right behind the rest of this
 * file's .data. */
void ItemUseStats::RegisterUse()
{
    used = 1;
    Increment(GetItemDataEntry_Bounded(itemId)->category);
}

void ItemUseStats::DecrementForItem(int itemId)
{
    Decrement(GetItemDataEntry_Bounded(itemId)->category);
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

/* Counts one use of an item of the category. */
void ItemUseStats::Increment(int category)
{
    switch (category) {
    case ITEMCAT_HAMMER:
        hammer++;
        break;
    case ITEMCAT_POWERUP:
    case ITEMCAT_FOOD:
    case ITEMCAT_KART_GEAR:
    case ITEMCAT_BURST:
    case ITEMCAT_DASH:
        selfUse++;
        break;
    case ITEMCAT_THROW:
    case ITEMCAT_PIE:
    case ITEMCAT_UNUSED:
        thrown++;
        break;
    case ITEMCAT_DROP:
    case ITEMCAT_CANNON:
        dropped++;
        break;
    }
}

/* Takes one use of an item of the category back. */
void ItemUseStats::Decrement(int category)
{
    switch (category) {
    case ITEMCAT_HAMMER:
        hammer--;
        break;
    case ITEMCAT_POWERUP:
    case ITEMCAT_FOOD:
    case ITEMCAT_KART_GEAR:
    case ITEMCAT_BURST:
    case ITEMCAT_DASH:
        selfUse--;
        break;
    case ITEMCAT_THROW:
    case ITEMCAT_PIE:
    case ITEMCAT_UNUSED:
        thrown--;
        break;
    case ITEMCAT_DROP:
    case ITEMCAT_CANNON:
        dropped--;
        break;
    }
    KeepAtLeast(selfUse, 0);
    KeepAtLeast(hammer, 0);
    KeepAtLeast(thrown, 0);
    KeepAtLeast(dropped, 0);
}

ItemClassRow *GetItemDataEntry_Bounded(int id)
{
    if (id >= ITEM_COUNT) {
        return 0;
    }
    return GetItemDataEntry(id);
}

/* The two constructors (empty and full). The full one then builds the models
 * and parts in KartDriver::InitFull. */
KartDriver::KartDriver()
{
    Init();
}

KartDriver::KartDriver(int disp, int chara, float (*matrix)[4], int slot, int a22C, int kartType)
{
    Init();
    InitFull(disp, chara, matrix, slot, a22C, kartType);
}

/* Clears the members; both constructors above run it first. */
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
    animSpeed = 0.0f;
    animStep = 1.0f;
    inBlendStep = 0.0f;
    inBlend = 0.0f;
    outBlendStep = 0.0f;
    outBlend = 0.0f;
    animFrame = 0.0f;
    frameEnd = 60.0f;
    currentState = KARTANIM_HANDLE;
    animLoop = 1;
    holdPose = HOLDPOSE_EMPTY;
    handPose = HANDPOSE_GOO;
    lastHandPose = -1;
    previousState = currentState;
    contextSlot = -1;
    unk230 = 1;
    refusesItems = 0;
    iseActive = 0;
    noItems = 0;
    noItemsClearPending = 0;
    effectPhase = EFFECTPHASE_WAITING;
    SetGoalReached(0);
    currentISESlot = -1;
    currentItemId = -1;
    throwBack = 0;
    itemKind = ITEMTARGET_NONE;
    finished = 0;
    SetParticipantIndex(-1);
    lapsLeft = 999;
    rankFixed = 0;
    rank = 0;
    raceSlot = 0;
    effectsEnabled = 0;
    coins = 0;
    localPlayer = 0;
    turnTransition = 1.0f;
    turnBank = KARTANIM_TAMB_CEN;
    velocity.x = 0.0f;
    velocity.y = 0.0f;
    velocity.z = 0.0f;
    swingPending = 0;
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
    clShadow *raceShadow = g_raceShadow;
    if (raceShadow != 0 && shadow != 0) {
        raceShadow->DeleteObject(shadow->GetRootJObj());
    }
}

/* Releases the kart's scene objects, effect slots and helpers (deleted
 * through their virtual destructors) and unbinds the race slot. */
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
    RaceSlot_SetDriverPtr(raceSlot, 0);
}

/* Shows or hides one of the driver's heads (happy, normal, sad), when the
 * driver has it. */
inline void KartDriver::ShowHead(HSD_JObj *head)
{
    if (head) {
        driver->ShowJObj(head, JOBJ_HIDDEN);
    }
}

inline void KartDriver::HideHead(HSD_JObj *head)
{
    if (head) {
        driver->HideJObj(head, JOBJ_HIDDEN);
    }
}

/* Peach's ponytail is a model of its own on the head. */
inline void KartDriver::FindPonytail() {
    if (chara == CHARA_PEACH) {
        ponytailJoint = driver->ResolveJointByName("chara_peach_pony_null_joint");
        ponytail = new clNormal3D("peach_pony.dat", 0);
        ponytail->SetAnimLoop(0.0f, 0, 1.0f, 0.0f, 30.0f);
    } else {
        ponytailJoint = 0;
        ponytail = 0;
    }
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
    FindPonytail();
    HideHead(headHappyJoint);
    ShowHead(headNormalJoint);
    HideHead(headSadJoint);
    engineRestY = GetJointByIdx(KARTJOINT_ENGINE)[1][3];
    bodyRestY = GetJointByIdx(KARTJOINT_BODY)[1][3];
    sway = 1.0f;
    swayPhase = 0.0f;
}

/* The driver's fist and open-hand joints, or for Mametch, who has no
 * hands, the happy, normal and sad face joints. */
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

/* Registers the driver in its race slot and context and ties its models to
 * matrix. */
inline void KartDriver::EnterRace(int id, int characterId, float (*matrix)[4], int slot) {
    RaceSlot_SetDriverPtr(raceSlot, this);
    if (raceSlot == g_kartStartSlot)
        localPlayer = 1;
    else
        localPlayer = 0;
    matrixSource = matrix;
    contextSlot = GetRaceContextPtr()->AllocDriver(id, characterId, matrix, this, slot);
    model->BindMatrixSource(matrix);
    driver->BindMatrixSource(matrix);
    driver->DriveAnimAndSkin(0.0f, 1.0f, 0);
}

/* The aiming aids, for the player at this cabinet only. */
inline void KartDriver::CreateItemDisplays() {
    if (localPlayer == 1) {
        fAllDisp = new clFAllDisp();
        mslDisp = new clMslDisp();
        if (fAllDisp) {
            fAllDisp->SetPos(390.0f, 350.0f);
        }
        if (mslDisp) {
            mslDisp->SetPos(310.0f, 180.0f);
        }
    } else {
        fAllDisp = 0;
        mslDisp = 0;
    }
}

/* The joints of the cannon the ammunition is shown on. */
inline void KartDriver::FindCannonJoints() {
    if (accessory) {
        showAccessory = 0;
        equipTimer = 0;
        bazookaItemJoint = accessory->ResolveJointByName(sBazookaItemJoint);
        bazookaBananaJoint = accessory->ResolveJointByName(sBazookaBananaJoint);
        bazookaPoisonBananaJoint = accessory->ResolveJointByName(sBazookaPoisonBananaJoint);
        bazookaDashMushroomJoint = accessory->ResolveJointByName(sBazookaDashMushroomJoint);
        bazookaKillerJoint = accessory->ResolveJointByName(sBazookaKillerJoint);
    }
}

/* The driver's joints; a special driver (special: 0 or more) has only the head
 * and the hands. */
inline void KartDriver::FindDriverJoints(int characterId, int special) {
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
        special = (g_roundIndex >= ROUND_INDEX_URA_FIRST) ? 1 : 0;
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
    EnterRace(id, characterId, matrix, slot);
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
    FindDriverJoints(characterId, special);
    itemBus = new ItemEffectBus(this);
    FindSpecialJoints(characterId, kartType);
    if (g_raceShadow) {
        if (kartType == KART_ORIGINAL || kartType == KART_ORIGINAL_ENHANCED)
            shadow = new clNormal3D(sSpShadowFiles[characterId], 0);
        else
            shadow = new clNormal3D(sShadowFiles[characterId], 0);
        clShadow *raceShadow = g_raceShadow;
        raceShadow->AddObject(shadow->GetRootJObj());
    } else
        shadow = 0;
    accessory = new clNormal3D(sBazookaModelFile, 0);
    FindCannonJoints();
    CreateItemDisplays();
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

/* The driver's pose between animation `from` and the current one; other
 * players' karts just take the current one. */
inline void KartDriver::BlendFromPart(const int &from, const float &blend) {
    if (localPlayer) {
        other->DriveAnimAndSkin(-1.0f, 0.0f, parts[from]);
        driver->BlendOrCopyTimed(other->GetRootJObj(), animation->GetRootJObj(), blend, driver->GetRootJObj());
    } else {
        BlendRoots(driver->GetRootJObj());
    }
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
    EnterRace(id, characterId, matrix, slot);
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
    if (g_raceShadow) {
        shadow = new clNormal3D(sShadowFiles[characterId], 0);
        clShadow *raceShadow = g_raceShadow;
        raceShadow->AddObject(shadow->GetRootJObj());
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

/* ScopedTimer: the class of the KartDriver::RenderTimed section (one weak
 * destructor per unit) */
int KartDriver::ItemStateMachine_Timed(int input, float steering, float spin) {
    ScopedTimer timer(METRIC_KART_EXEC);
    return ItemStateMachine(input, steering, spin);
}

/* No item in the hand and none used this frame. */
inline void ItemUseStats::Clear() {
    used = 0;
    equipped = 0;
}

/* Eases the steering and how far the driver leans into the turn. */
inline void KartDriver::SteerPose(float steering) {
    Float_Approach(this->steering, steering, g_kartSteerStep);
    this->steering = steering;
    Float_Approach(smoothSteering, steering, g_kartSteerStep);
    if (-0.26f < smoothSteering && smoothSteering < 0.26f) {
        Float_ApproachZero(turnBlend, 0.045f);
    } else if (smoothSteering < 0.0f) {
        if ((turnBlend -= 0.045f) < -1.0f) turnBlend = -1.0f;
    } else {
        if ((turnBlend += 0.045f) > 1.0f) turnBlend = 1.0f;
    }
}

/* Shows the hand of `handPose` (fist, open or finger) and hides the others. */
inline void KartDriver::ShowHand() {
    if (lastHandPose != handPose) {
        if (handPose == HANDPOSE_FIN) {
            if (handGoo) driver->HideJObj(handGoo, JOBJ_HIDDEN);
            if (handPa) driver->HideJObj(handPa, JOBJ_HIDDEN);
            if (handFinJoint) driver->ShowJObj(handFinJoint, JOBJ_HIDDEN);
        } else if (handPose == HANDPOSE_PA) {
            if (handGoo) driver->HideJObj(handGoo, JOBJ_HIDDEN);
            if (handPa) driver->ShowJObj(handPa, JOBJ_HIDDEN);
            if (handFinJoint) driver->HideJObj(handFinJoint, JOBJ_HIDDEN);
        } else {
            if (handGoo) driver->ShowJObj(handGoo, JOBJ_HIDDEN);
            if (handPa) driver->HideJObj(handPa, JOBJ_HIDDEN);
            if (handFinJoint) driver->HideJObj(handFinJoint, JOBJ_HIDDEN);
        }
        lastHandPose = handPose;
    }
}

/* For items thrown at one kart: marks the kart that would be hit. */
inline void KartDriver::AimAtRival(signed char itemType) {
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
}

/* The shadow goes with the kart, or far away while the kart is not seen. */
inline void KartDriver::FollowShadow() {
    if (shadow) {
        if (!itemBus->HasFlag(ITEMFX_INVISIBLE) &&
            (!localPlayer || !g_firstPersonView)) {
            shadow->BindMatrixSource(matrixSource);
        } else {
            Mtx matrix;
            PSMTXCopy(matrixSource, matrix);
            matrix[1][3] += 100000.0f;
            shadow->SetAnimBinding(matrix);
        }
        shadow->DriveAnimMatrix();
    }
}

/* The faster the kart, the higher the ponytail flies. */
inline void KartDriver::SwingPonytail() {
    if (ponytailJoint && ponytail) {
        if ((int)ponytail->GetAnimFrame() % 30 == 0) {
            int frame = 0;
            float speed = PSVECMag(&velocity);
            if (speed > 0.6f)
                frame = 90;
            else if (speed > 0.4f)
                frame = 60;
            else if (speed > 0.2f)
                frame = 30;
            ponytail->StartAnim((float)frame, 1.0f, (float)(frame + 30));
        }
        ponytail->SetAnimBinding(HSD_JObjGetMtxPtr(ponytailJoint));
        ponytail->Exec();
        ponytail->DriveAnimMatrix();
    }
}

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
    itemStats->Clear();
    C_MTXTrans(matrix, 0.0f, 0.0f, 0.0f);
    C_MTXConcat(matrixSource, matrix, matrix);
    model->DriveAnimMatrix();
    SteerPose(steering);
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
            if ((animFrame += animSpeed) >= end) animFrame = 0.0f;
        } else if (currentState == KARTANIM_ITEM_HANDLE) {
            ScopedTimer timer(METRIC_KART_MOTION);
            animation->DriveAnimAndSkin(neutralFrame, 0.0f, parts[holdPose]);
            if (localPlayer) {
                other->DriveAnimAndSkin(-1.0f, 0.0f, parts[0]);
                driver->BlendOrCopyTimed(other->GetRootJObj(), animation->GetRootJObj(), outBlend,
                                         driver->GetRootJObj());
            } else {
                BlendRoots(driver->GetRootJObj());
            }
            if ((outBlend += outBlendStep) >= 1.0f) {
                currentState = KARTANIM_HANDLE;
                animLoop = 1;
            }
        } else if (currentState != KARTANIM_HANDLE) {
            if (currentState != KARTANIM_NONE && animFrame < frameEnd) {
                ScopedTimer timer(METRIC_KART_MOTION);
                animation->DriveAnimAndSkin(animFrame, 0.0f, parts[currentState]);
                animFrame += animSpeed;
                if (inBlend < 1.0f) {
                    ScopedTimer blendTimer(METRIC_KART_MOTION);
                    BlendFromPart(previousState, inBlend);
                    inBlend += inBlendStep;
                } else {
                    ScopedTimer copyTimer(METRIC_KART_MOTION);
                    parts[currentState]->Exec();
                    other->DriveAnimAndSkin(animFrame, 0.0f, parts[currentState]);
                    driver->BlendOrCopyTimed(other->GetRootJObj(), driver->GetRootJObj(), 0.0f, 0);
                }
            } else {
                ScopedTimer timer(METRIC_KART_MOTION);
                animation->DriveAnimAndSkin(neutralFrame, 0.0f, parts[turnBank + holdPose]);
                BlendFromPart(currentState, outBlend);
                outBlend += outBlendStep;
                if (outBlend >= 1.0f) {
                    currentState = KARTANIM_HANDLE;
                    animLoop = 1;
                }
            }
        } else if (-0.26f < turnBlend && turnBlend < 0.26f && -0.26f < steering && steering < 0.26f) {
            turnBank = KARTANIM_TAMB_CEN;
            StepLoop();
            ScopedTimer timer(METRIC_KART_MOTION);
            animation->DriveAnimAndSkin(animFrame, 0.0f, parts[KARTANIM_TAMB_CEN + holdPose]);
            if (turnTransition < 1.0f) {
                ScopedTimer blendTimer(METRIC_KART_MOTION);
                BlendFromPart(holdPose, turnTransition);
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
                BlendFromPart(holdPose, turnTransition);
                StepTransition();
            } else {
                ScopedTimer copyTimer(METRIC_KART_MOTION);
                BlendRoots(driver->GetRootJObj());
            }
        } else if (turnBlend < -0.9f) {
            turnBank = KARTANIM_TAMB_R;
            StepLoop();
            ScopedTimer timer(METRIC_KART_MOTION);
            animation->DriveAnimAndSkin(animFrame, 0.0f, parts[KARTANIM_TAMB_R + holdPose]);
            if (turnTransition < 1.0f) {
                ScopedTimer blendTimer(METRIC_KART_MOTION);
                BlendFromPart(holdPose, turnTransition);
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
                    driver->BlendOrCopyTimed(other->GetRootJObj(), animation->GetRootJObj(),
                                             1.0f - turnTransition, driver->GetRootJObj());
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
    if (positionJoint) {
        float(*matrix)[4];
        if (!positionJoint)
            matrix = 0;
        else
            matrix = HSD_JObjGetMtxPtr(positionJoint);
        driver->SetAnimBinding(matrix);
    }
    driver->DriveAnimMatrix();
    ShowHand();
    if (currentState != KARTANIM_WIN && currentState != KARTANIM_LOSES && holdPose == HOLDPOSE_EMPTY)
        handPose = HANDPOSE_GOO;
    swayPhase += 98.67f;
    float swayY = 0.2f * (sway * LUT_SinDeg(swayPhase));
    steering = swayY + engineRestY;
    HSD_JObjSetTranslateY(engine, steering);
    swayY = 0.08f * (sway * LUT_SinDeg(swayPhase));
    steering = swayY + bodyRestY;
    HSD_JObjSetTranslateY(body, steering);
    if (model && driver && tireFX) tireFX->AddSpin(spin);
    SetSteerYaw(0.6f * this->steering);
    signed char itemType = GetItemDataEntry_Bounded(currentItemId)->targetPick;
    if (currentItemId == ITEM_BANANA_HOU_2)
        itemType = ITEMTARGET_RANGED;
    else if (currentItemId == ITEM_DOKU_BANANA_HOU_2)
        itemType = ITEMTARGET_RANGED;
    else if (currentItemId == ITEM_KINOKO_HOU_2)
        itemType = ITEMTARGET_RANGED;
    AimAtRival(itemType);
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
    FollowShadow();
    if (barJoint) {
        bouncePhase += 10.0f;
        double bounce = __fabs(4.5f * LUT_SinDeg(bouncePhase));
        steering = (float)bounce;
        HSD_JObjSetRotationX(barJoint, DEG_TO_RAD_D(steering));
    }
    if (propellerJoint) baseRotZ += 0.1f;
    SwingPonytail();
    UpdateEquipped();
    if (wallHitTimer != 0) --wallHitTimer;
    if (fAllDisp) fAllDisp->Draw();
    if (mslDisp) {
        if (mslDisp->visible == 1) {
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
            KeepAtLeast(dot, -0.25f);
            clMslDisp *overlay = mslDisp;
            overlay->x = (int)(560.0f * dot) + 310;
            overlay->y = (int)(120.0f * (float)__fabs(dot)) + 180;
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
    return itemBus->HasFlag(ITEMFX_INVISIBLE);
}

/* Draws one of the coarser models in the kart's place. */
static inline void DrawLod(clNormal3D *&lod, float (*source)[4]) {
    lod->BindMatrixSource(source);
    lod->DriveAnimMatrix();
    lod->RenderJObjTree(7);
}

/* The driver with what is in the hands, and the aiming aids. */
inline void KartDriver::RenderDriver(int mode) {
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
            DrawLod(lodFar, matrixSource);
        }
    } else if (lodMid != 0 && dist >= 40000.0f) {
        if (mode == KART_RENDER_ALL || mode == KART_RENDER_KART_AND_DRIVER || mode == KART_RENDER_KART) {
            DrawLod(lodMid, matrixSource);
        }
    } else {
        if (mode == KART_RENDER_ALL || mode == KART_RENDER_KART_AND_DRIVER || mode == KART_RENDER_KART) {
            model->RenderJObjTree(7);
        }
        if ((mode == KART_RENDER_ALL || mode == KART_RENDER_TIRES) && tireFX != 0) {
            tireFX->ApplyAndRender();
        }
    }
    RenderDriver(mode);
    return 1;
}

clNormal3D *KartDriver::GetJObjRootIfReady() {
    if (model == 0 || driver == 0) {
        return 0;
    }
    return model;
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
    if (propellerJoint != 0) {
        HSD_JObjSetRotationZ(propellerJoint, baseRotZ + pitch);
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

static void HSD_JObjSetScaleUniform(HSD_JObj *jobj, float value) {
    Vec scale;
    scale.x = value;
    scale.y = value;
    scale.z = value;
    HSD_JObjSetScale(jobj, &scale);
}

/* Scales the four wheel joints to scale (0 before the models are loaded). */
int KartDriver::SetUniformScale_4Wheels(float scale) {
    if (model == 0 || driver == 0) {
        return 0;
    }
    if (wheel[0] != 0) {
        HSD_JObjSetScaleUniform(wheel[0], scale);
    }
    if (wheel[1] != 0) {
        HSD_JObjSetScaleUniform(wheel[1], scale);
    }
    if (wheel[2] != 0) {
        HSD_JObjSetScaleUniform(wheel[2], scale);
    }
    if (wheel[3] != 0) {
        HSD_JObjSetScaleUniform(wheel[3], scale);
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

inline int KartDriver::SetWheelTranslateY(int index, float y) {
    if (model == 0 || driver == 0) {
        return 0;
    }
    HSD_JObj *jobj = wheel[index];
    if (jobj != 0) {
        HSD_JObjSetTranslateY(jobj, y);
    }
    return 1;
}

int KartDriver::SetWheel0TranslateY(float y) {
    return SetWheelTranslateY(0, y);
}

int KartDriver::SetWheel1TranslateY(float y) {
    return SetWheelTranslateY(1, y);
}

int KartDriver::SetWheel2TranslateY(float y) {
    return SetWheelTranslateY(2, y);
}

int KartDriver::SetWheel3TranslateY(float y) {
    return SetWheelTranslateY(3, y);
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

/* The matrix of one of the kart's joints (KARTJOINT_*), 0 when it has none. */
float (*KartDriver::GetJointByIdx(int idx))[4] {
    if (idx == KARTJOINT_TIRE_FL) {
        return JointMatrix(wheel[0]);
    }
    if (idx == KARTJOINT_TIRE_FR) {
        return JointMatrix(wheel[1]);
    }
    if (idx == KARTJOINT_TIRE_RL) {
        return JointMatrix(wheel[2]);
    }
    if (idx == KARTJOINT_TIRE_RR) {
        return JointMatrix(wheel[3]);
    }
    if (idx == KARTJOINT_GROUND_FL) {
        return JointMatrix(ground[0]);
    }
    if (idx == KARTJOINT_GROUND_FR) {
        return JointMatrix(ground[1]);
    }
    if (idx == KARTJOINT_GROUND_RL) {
        return JointMatrix(ground[2]);
    }
    if (idx == KARTJOINT_GROUND_RR) {
        return JointMatrix(ground[3]);
    }
    if (idx == KARTJOINT_ENGINE) {
        return JointMatrix(engine);
    }
    if (idx == KARTJOINT_BODY) {
        return JointMatrix(body);
    }
    if (idx == KARTJOINT_HAND) {
        return JointMatrix(handNull);
    }
    if (idx == KARTJOINT_TERESA) {
        return JointMatrix(teresa);
    }
    if (idx == KARTJOINT_INFO) {
        return JointMatrix(info);
    }
    if (idx == KARTJOINT_HEAD) {
        return JointMatrix(head);
    }
    if (idx == KARTJOINT_FIRE && fireJoint != 0) {
        return JointMatrix(fireJoint);
    }
    if (idx == KARTJOINT_MUFFLER_L) {
        return JointMatrix(mufflerL);
    }
    if (idx == KARTJOINT_MUFFLER_R) {
        return JointMatrix(mufflerR);
    }
    return 0;
}

/* The rotation of joint `idx` (KartDriver::GetJointByIdx) transposed, with the
 * translation column moved to the bottom row of a 4x4 matrix. */
void KartDriver::GetJointMatrixTransposed(int idx, float out[4][4]) {
    float(*m)[4] = GetJointByIdx(idx);
    PSMTX44Identity(out);
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 3; j++) {
            out[i][j] = m[j][i];
        }
    }
}

/* idx -1 is the kart's root. */
void KartDriver::GetJointPosition(int idx, Vec *out) {
    float(*mtx)[4];
    if (idx == -1) {
        mtx = GetKartRootMtx();
    } else {
        mtx = GetJointByIdx(idx);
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
    SetAnimState(KARTANIM_DAMAGE, 0, 1, g_kartAnimDamageSpeed, g_kartAnimDamageBlendIn,
                 g_kartAnimDamageBlendOut, g_kartAnimDamageFrameEnd);
    return 1;
}

/* The jump animations, all at the same speed and length. */
inline void KartDriver::PlayJumpAnim(int anim) {
    SetAnimState(anim, 0, 1, g_kartAnimJumpSpeed, g_kartAnimJumpBlendIn, g_kartAnimJumpBlendOut,
                 g_kartAnimJumpFrameEnd);
}

/* The surprised animations. */
inline void KartDriver::PlaySurpriseAnim(int anim, float frameEnd) {
    SetAnimState(anim, 0, 1, g_kartAnimSurpriseSpeed, g_kartAnimSurpriseBlendIn, g_kartAnimSurpriseBlendOut,
                 frameEnd);
}

/* The driver uses `item`: the animation once, blending out from frameEnd. */
inline void KartDriver::PlayItemAnim(int anim, ItemClassRow *item, float frameEnd) {
    SetAnimState(anim, item, 0, 1.0f, 0.1f, 0.1f, frameEnd);
}

/* The same with the usual timing. */
inline void KartDriver::PlayItemAnim(int anim, ItemClassRow *item) {
    SetAnimState(anim, item, 0, g_kartAnimUseItemSpeed, g_kartAnimUseItemBlendIn, g_kartAnimUseItemBlendOut,
                 g_kartAnimUseItemFrameEnd);
}

/* A hit from the side, from the plain driving pose only. */
inline int KartDriver::ReactSideHit(int anim, const float &speed, const float &inStep, const float &outStep,
                                    const float &frameEnd) {
    if (animLoop == 0) {
        return 0;
    }
    if (currentState != KARTANIM_HANDLE) {
        return 0;
    }
    if (currentItemId == ITEM_ONARA) {
        return 0;
    }
    SetAnimState(anim, 0, 1, speed, inStep, outStep, frameEnd);
    return 1;
}

int KartDriver::ReactHitL() {
    return ReactSideHit(KARTANIM_HIT_L, g_kartAnimHitLSpeed, g_kartAnimHitLBlendIn, g_kartAnimHitLBlendOut,
                                   g_kartAnimHitLFrameEnd);
}

int KartDriver::ReactHitR() {
    return ReactSideHit(KARTANIM_HIT_R, g_kartAnimHitRSpeed, g_kartAnimHitRBlendIn, g_kartAnimHitRBlendOut,
                                   g_kartAnimHitRFrameEnd);
}

/* The hop (car.cpp, clEnemyRunInterface, clCGameDemoPC): the jump pose of the
 * current hold pose, from the driving pose only. */
int KartDriver::SetAnimJump() {
    if (currentState != KARTANIM_HANDLE) {
        return 0;
    }
    if (holdPose == HOLDPOSE_EMPTY) {
        PlayJumpAnim(KARTANIM_JUMP);
    } else if (holdPose == HOLDPOSE_FART) {
        PlayJumpAnim(KARTANIM_FART_JUMP);
    } else if (holdPose == HOLDPOSE_PICK) {
        PlayJumpAnim(KARTANIM_PICK_JUMP);
    } else {
        PlayJumpAnim(KARTANIM_ITEM_JUMP);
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
        PlaySurpriseAnim(KARTANIM_SURPRISE, g_kartAnimSurpriseFrameEnd);
    } else if (holdPose == HOLDPOSE_FART) {
        PlaySurpriseAnim(KARTANIM_FART_SURPRISE, g_kartAnimSurpriseFrameEnd);
    } else if (holdPose == HOLDPOSE_PICK) {
        PlaySurpriseAnim(KARTANIM_PICK_SURPRISE, g_kartAnimSurpriseFrameEnd);
    } else {
        PlaySurpriseAnim(KARTANIM_ITEM_SURPRISE, g_kartAnimSurpriseFrameEnd);
    }
    animFrame = 0.0f;
    wallHitTimer = 60;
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
        PlaySurpriseAnim(KARTANIM_SURPRISE, 30.0f + g_kartAnimSurpriseFrameEnd);
    } else if (holdPose == HOLDPOSE_FART) {
        PlaySurpriseAnim(KARTANIM_FART_SURPRISE, g_kartAnimSurpriseFrameEnd);
    } else if (holdPose == HOLDPOSE_PICK) {
        PlaySurpriseAnim(KARTANIM_PICK_SURPRISE, g_kartAnimSurpriseFrameEnd);
    } else {
        PlaySurpriseAnim(KARTANIM_ITEM_SURPRISE, 30.0f + g_kartAnimSurpriseFrameEnd);
    }
    animFrame = 30.0f;
    wallHitTimer = 60;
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
    SetAnimState(KARTANIM_JOY, 0, 1, g_kartAnimJoySpeed, g_kartAnimJoyBlendIn,
                 g_kartAnimJoyBlendOut, g_kartAnimJoyFrameEnd);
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
    effectPhase = EFFECTPHASE_WAITING;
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
        mslDisp->visible = 0;
    }
    homingMarker->Stop();
}

/* Drops the held item and shows the WIN pose with the happy head: at the
 * goal, for the winner, and for the character picked on the select
 * screen. */
void KartDriver::ShowWinPose() {
    ClearCurrentItem();
    currentState = KARTANIM_WIN;
    animLoop = 0;
    animFrame = 0.0f;
    animSpeed = 1.0f;
    finished = 1;
    handPose = GetCharacterDataEntry(chara)->goalHandPose;
    ShowHead(headHappyJoint);
    HideHead(headNormalJoint);
    HideHead(headSadJoint);
}

/* Drops the held item and shows the LOSES pose with the sad head: when
 * time runs out, or for a kart that did not win. */
void KartDriver::ShowLosePose() {
    ClearCurrentItem();
    currentState = KARTANIM_LOSES;
    animFrame = 0.0f;
    animSpeed = 1.0f;
    finished = 1;
    handPose = GetCharacterDataEntry(chara)->handPose;
    HideHead(headHappyJoint);
    HideHead(headNormalJoint);
    ShowHead(headSadJoint);
}

int KartDriver::GetCurrentItemId() {
    return currentItemId;
}

/*
 * Cancel the held item and queue the default animation.
 */
void KartDriver::CancelCurrentItem() {
    if (currentISESlot != -1) {
        ClearCurrentItem();
    }
    SetAnimState(KARTANIM_NONE, 0, 1, 1.0f, 1.0f, 0.1f, -1.0f);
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
    return GetItemDataEntry_Bounded(id)->category;
}

/* The kart took item in the hand. */
inline void ItemUseStats::Equip(int item) {
    equipped = 1;
    itemId = item;
}

/* The aiming aid of the items that are thrown ahead or dropped. */
inline void KartDriver::ShowAimLine() {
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
}

/* The cannon shows its ammunition. */
inline void KartDriver::LoadCannon() {
    if (GetItemCategory(currentItemId) == ITEMCAT_CANNON) {
        if (currentItemId == ITEM_BANANA_HOU_2) {
            ShowCannonAmmo(CANNONAMMO_BANANA);
        } else if (currentItemId == ITEM_DOKU_BANANA_HOU_2) {
            ShowCannonAmmo(CANNONAMMO_POISON_BANANA);
        } else if (currentItemId == ITEM_KINOKO_HOU_2) {
            ShowCannonAmmo(CANNONAMMO_DASH_MUSHROOM);
        } else if (currentItemId == ITEM_KILLER_2) {
            ShowCannonAmmo(CANNONAMMO_KILLER);
        }
        showAccessory = 1;
    }
}

/* How the driver holds the item. */
inline void KartDriver::SelectHoldPose() {
    if (chara == CHARA_WARIO && currentItemId == ITEM_ONARA) {
        holdPose = HOLDPOSE_FART;
        handPose = HANDPOSE_GOO;
    } else if (chara == CHARA_WARIO && currentItemId == ITEM_HANAKUSO_BAKUDAN) {
        holdPose = HOLDPOSE_PICK;
        handPose = HANDPOSE_FIN;
    } else if (chara == CHARA_DK && currentItemId == ITEM_JUMBO_BANANA) {
        holdPose = HOLDPOSE_FART;
        handPose = HANDPOSE_PA;
    } else if (chara == CHARA_YOSHI && currentItemId == ITEM_BERO) {
        holdPose = HOLDPOSE_FART;
        handPose = HANDPOSE_GOO;
    } else if (GetItemDataEntry_Bounded(currentItemId)->gripped == 0) {
        holdPose = HOLDPOSE_PA;
        handPose = HANDPOSE_PA;
    } else {
        holdPose = HOLDPOSE_GOO;
        handPose = HANDPOSE_GOO;
    }
}

/* Takes `item` into the hands (only while driving normally, not after the
 * goal, not the item already held): finds a free item slot (ISESlot) and
 * sets it up, picks the target picker's kind, the hold pose and the hand
 * pose, and shows the cannon ammo and the HUD aids the item needs. Returns 0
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
    itemStats->Equip(item);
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
        SetAnimState(KARTANIM_NONE, 0, 1, 1.0f, 1.0f, 0.1f, -1.0f);
        holdPose = HOLDPOSE_EMPTY;
        return 0;
    }
    unsigned char effect = GetItemDataEntry_Bounded(item)->targetPick;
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
    effectPhase = EFFECTPHASE_WAITING;
    currentISESlot = slot;
    currentItemId = item;
    if (targetPicker != 0) {
        targetPicker->Init((signed char)effect);
    }
    a2BC = -1.0f;
    swingPending = 0;
    seSlots[slot]->Init(this, this->slot, contextSlot, item);
    SetAnimState(KARTANIM_ITEM_HANDLE, 0, 1, g_kartAnimHoldShellSpeed, g_kartAnimHoldShellBlendIn,
                 g_kartAnimHoldShellBlendOut, g_kartAnimHoldShellFrameEnd);
    SelectHoldPose();
    LoadCannon();
    spinFrame = -1;
    ShowAimLine();
    if (mslDisp != 0) {
        if ((GetItemCategory(currentItemId) == ITEMCAT_THROW || GetItemCategory(currentItemId) == ITEMCAT_CANNON) &&
            currentItemId != ITEM_KILLER_2 && (signed char)effect == -1) {
            mslDisp->visible = 1;
        }
    }
    swingPending = 0;
    return 1;
}

/* The frames or shots that items used more than once have. */
inline void KartDriver::CountUses() {
    if (currentItemId == ITEM_HAMMER_L) {
        usesLeft = 20;
    } else if (currentItemId == ITEM_HAMMER_M) {
        usesLeft = 20;
    } else if (currentItemId == ITEM_KINOKO_HAMMER) {
        usesLeft = 20;
    } else if (currentItemId == ITEM_PIKOPIKO_HAMMER) {
        usesLeft = 20;
    } else if (currentItemId == ITEM_PIKOPIKO_HAMMER_W) {
        usesLeft = 20;
    } else if (currentItemId == ITEM_10T_HAMMER) {
        usesLeft = 20;
    } else if (currentItemId == ITEM_MONSTER_HAMMER) {
        usesLeft = 20;
    } else if (currentItemId == ITEM_HARISEN) {
        usesLeft = 20;
    } else if (currentItemId == ITEM_BIYOYON_PUNCH) {
        usesLeft = 20;
    } else if (currentItemId == ITEM_BERO) {
        usesLeft = 20;
    } else if (currentItemId == ITEM_DENGEKI_STICK) {
        usesLeft = 20;
    } else if (currentItemId == ITEM_FRYING_PAN) {
        usesLeft = 20;
    } else if (currentItemId == ITEM_CONGA) {
        usesLeft = 2;
    } else if (currentItemId == ITEM_HONOO_NO_MOTO) {
        usesLeft = 3;
    } else if (currentItemId == ITEM_DODEKA_ENPITU) {
        usesLeft = 10;
    } else if (currentItemId == ITEM_SPANNER) {
        usesLeft = 10;
    }
}

/* No new item while one of these is at work. */
inline void KartDriver::CloseItemSlot() {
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
}

/* What the item is aimed at. */
inline void KartDriver::SelectTarget(unsigned char throwBack, ItemClassRow *itemClass) {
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
    ItemClassRow *itemClass = GetItemDataEntry_Bounded(currentItemId);
    itemStats->RegisterUse();
    if (throwBack == 1 && itemClass->canThrowBackward == 0) {
        throwBack = 0;
    }
    SelectTarget(throwBack, itemClass);
    if (currentItemId == ITEM_BIYOYON_PUNCH) {
        PlayItemAnim(KARTANIM_BIYOYONPUNCH, itemClass, 95.0f);
    } else if (currentItemId == ITEM_NINNIKU) {
        PlayItemAnim(KARTANIM_ITEM_EAT, itemClass, 25.0f);
    } else if (currentItemId == ITEM_ONARA) {
        PlayItemAnim(KARTANIM_FART_ATTACK, itemClass, 25.0f);
    } else if (currentItemId == ITEM_PRINCESS_DRINK) {
        PlayItemAnim(KARTANIM_BIYOYONPUNCH, itemClass, 25.0f);
    } else if (currentItemId == ITEM_NIKU) {
        PlayItemAnim(KARTANIM_BIYOYONPUNCH, itemClass, 25.0f);
    } else if (currentItemId == ITEM_KILLER_2) {
        PlayItemAnim(KARTANIM_ITEM_EAT, itemClass, 50.0f);
    } else if (currentItemId == ITEM_HONOO_NO_MOTO) {
        PlayItemAnim(KARTANIM_FART_ATTACK, itemClass, 85.0f);
    } else if (currentItemId == ITEM_OISII_BANANA) {
        PlayItemAnim(KARTANIM_FART_ATTACK, itemClass, 25.0f);
    } else if (currentItemId == ITEM_CONGA) {
        PlayItemAnim(KARTANIM_CONGA, itemClass, 215.0f);
    } else if (currentItemId == ITEM_MONSTER_ESA) {
        PlayItemAnim(KARTANIM_BIYOYONPUNCH, itemClass, 25.0f);
    } else if (currentItemId == ITEM_BERO) {
        PlayItemAnim(KARTANIM_BIYOYONPUNCH, itemClass, 95.0f);
    } else if (throwBack == 1) {
        PlayItemAnim(KARTANIM_ITEM_B_ATTACK, itemClass);
    } else if (currentItemId == ITEM_TARU) {
        PlayItemAnim(KARTANIM_BIYOYONPUNCH, itemClass, 25.0f);
    } else if (itemClass->category == ITEMCAT_THROW) {
        PlayItemAnim(KARTANIM_ITEM_ATTACK, itemClass);
    } else if (itemClass->category == ITEMCAT_PIE) {
        PlayItemAnim(KARTANIM_ITEM_B_ATTACK, itemClass);
    } else if (itemClass->category == ITEMCAT_DROP) {
        PlayItemAnim(KARTANIM_ITEM_B_ATTACK, itemClass);
    } else if (itemClass->category == ITEMCAT_DASH) {
        SetAnimState(KARTANIM_TURBO_LV1, itemClass, 0, g_kartAnimTurboSpeed, g_kartAnimTurboBlendIn,
                     g_kartAnimTurboBlendOut, g_kartAnimTurboFrameEnd);
    } else if (itemClass->category == ITEMCAT_HAMMER) {
        SetAnimState(KARTANIM_HAMMER, itemClass, 0, g_kartAnimHammerSpeed, g_kartAnimHammerBlendIn,
                     g_kartAnimHammerBlendOut, g_kartAnimHammerFrameEnd);
    } else if (itemClass->category == ITEMCAT_FOOD) {
        PlayItemAnim(KARTANIM_ABSORPTION, itemClass);
    } else if (itemClass->category == ITEMCAT_CANNON) {
        SetAnimState(KARTANIM_BAZOOKA, itemClass, 0, g_kartAnimBazookaSpeed,
                     g_kartAnimBazookaBlendIn, g_kartAnimBazookaBlendOut, g_kartAnimBazookaFrameEnd);
    } else {
        PlayItemAnim(KARTANIM_ITEM_ATTACK, itemClass);
    }
    if (currentItemId == ITEM_KLAXON) {
        if (starLocked == 1) {
            starLocked = 0;
            klaxonTime = 60.0f;
        }
        usesLeft = KLAXON_HONK_AT + 6;
    } else {
        holdPose = HOLDPOSE_EMPTY;
    }
    CountUses();
    spinAngle = 0.0f;
    if (currentItemId == ITEM_KILLER_2) {
        spinFrame = 0;
    } else {
        spinFrame = -1;
    }
    if (currentItemId == ITEM_DENGEKI_STICK) {
        seSlots[currentISESlot]->SetItemWorkByte(1, 1);
    }
    if (itemClass->category == ITEMCAT_CANNON) {
        equipTimer = 44;
    }
    if (itemClass->category == ITEMCAT_THROW) {
        swingPending = 1;
    }
    if (throwBack == 1) {
        this->throwBack = 1;
    } else {
        this->throwBack = 0;
    }
    CloseItemSlot();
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
    if (currentState == KARTANIM_NONE) return 0;
    if (currentState == KARTANIM_NONE) return 0;
    if (currentState == KARTANIM_ITEM_ATTACK) return 0;
    if (currentState == KARTANIM_ITEM_B_ATTACK) return 0;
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
    velocity.x = vec->x;
    velocity.y = vec->y;
    velocity.z = vec->z;
    return 1;
}

Vec *KartDriver::GetVelocityPtr() {
    return &velocity;
}

float KartDriver::GetVelocityMagnitude() {
    return PSVECMag(&velocity);
}

/* The laps still to go (never below 0). */
void KartDriver::SetRemainingLaps(int laps) {
    lapsLeft = (laps < 0) ? 0 : laps;
}

/* Adds the driver to the ranking once; later calls return the same rank. */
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
 * Kart rank-slot registration.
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
 * Small field accessors.
 */
void KartDriver::ToggleLapSegment(int segment) {
    if (segment == -1) {
        lapSegment = (lapSegment + 1) % 2;
    } else {
        lapSegment = segment;
    }
}

/* Tells the player's super star panel (clRubStar::OnItem) and this kart's
 * rubDisp which item sticks to the kart (ITEMFX_KIN_STUCK), or -1 for none;
 * KartVisual calls it every frame. */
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

/* Once the use animation reaches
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

/* The fire breath (ITEM_HONOO_NO_MOTO): starts at frame 5 of the animation,
 * repeats frames 15 to 85 once for each use left, then ends. The sound
 * follows the kart. */
int KartDriver::TickHonooNoMoto() {
    if (currentISESlot == -1) {
        return 0;
    }
    if (effectPhase == EFFECTPHASE_WAITING && animFrame >= 5.0f) {
        seSlots[currentISESlot]->RequestRelease(5);
        effectPhase = EFFECTPHASE_RUNNING;
    }
    int se = SE_CHANNEL(raceSlot) | SE_HONOO_NO_MOTO;
    if (effectPhase == EFFECTPHASE_RUNNING) {
        Vec pos;

        SoundMgr_PlayIfStopped(se);
        GetJointPosition(-1, &pos);
        SoundMgr_SetPos(se, &pos);
    }
    if (usesLeft != 0 && animFrame >= 85.0f) {
        animFrame = 15.0f;
        usesLeft--;
    }
    if (effectPhase == EFFECTPHASE_RUNNING && animFrame >= 85.0f) {
        seSlots[currentISESlot]->SetItemLaunch(ITEM_LAUNCH_RELEASE);
        effectPhase = EFFECTPHASE_DONE;
        ClearCurrentItem();
        SoundMgr_Stop(se);
    }
    return 1;
}

/* The conga drum (ITEM_CONGA): repeats frames 10 to 190 of the animation once
 * for each use left and ends at 200. */
int KartDriver::TickConga() {
    if (currentISESlot == -1) {
        return 0;
    }
    if (effectPhase == EFFECTPHASE_WAITING && animFrame >= 14.0f) {
        FireHeldItem();
        effectPhase = EFFECTPHASE_RUNNING;
    }
    if (usesLeft != 0 && animFrame >= 190.0f) {
        animFrame = 10.0f;
        usesLeft--;
    }
    if (effectPhase == EFFECTPHASE_RUNNING && animFrame >= 200.0f) {
        seSlots[currentISESlot]->SetItemLaunch(ITEM_LAUNCH_RELEASE);
        effectPhase = EFFECTPHASE_DONE;
        ClearCurrentItem();
    }
    return 1;
}

/* Spends a use of the item; the last one ends it two frames later. */
inline void KartDriver::SpendUse() {
    if (usesLeft > 0 && --usesLeft == 0) {
        ClearCurrentItem();
        frameEnd = 2.0f + animFrame;
    }
}

/* The hammer swing (KARTANIM_HAMMER): the animation holds one 20-frame swing
 * for each side. At frame 13 of a swing one use is spent (the two toy hammers
 * sound then), at 19 the next swing starts. */
int KartDriver::TickHammerAttack() {
    if (stageTimer <= 0.0f) {
        float side = 0.0f;

        if (attackSide < 0.0f) {
            if (targetPicker != 0 && targetPicker->GetTarget() != 0) {
                side = targetPicker->GetTarget()->side;
            }
        } else {
            side = attackSide;
        }
        animFrame = 20.0f * side + animSpeed;
        FireHeldItem();
    }
    stageTimer += animSpeed;
    if (stageTimer >= 13.0f && stageArmed == 1) {
        stageArmed = 0;
        if (currentItemId == ITEM_PIKOPIKO_HAMMER || currentItemId == ITEM_PIKOPIKO_HAMMER_W) {
            Vec pos;

            SoundMgr_PlaySE(SE_PIKOPIKO_HAMMER);
            GetJointPosition(-1, &pos);
            SoundMgr_SetPos(SE_PIKOPIKO_HAMMER, &pos);
        }
        SpendUse();
    }
    if (stageTimer >= 19.0f && usesLeft != 0) {
        stageArmed = 1;
        stageTimer = 0.0f;
    }
    return 1;
}

/* The rest of a stage: at frame `hit` one use is spent (the last one ends the
 * item), at `rearm` the next stage starts. */
inline void KartDriver::TickStage(float hit, float rearm) {
    stageTimer += animSpeed;
    if (stageTimer >= hit && stageArmed == 1) {
        stageArmed = 0;
        SpendUse();
    }
    if (stageTimer >= rearm && usesLeft != 0) {
        stageArmed = 1;
        stageTimer = 0.0f;
    }
}

/* The spring punch (ITEM_BIYOYON_PUNCH): ten frames of wind-up, then one
 * 20-frame punch for each side as in TickHammerAttack. For a target sides 1
 * and 2 are swapped, for attackSide they are not. */
int KartDriver::TickBiyoyonPunch() {
    if (animFrame < 10.0f) {
        animFrame += animSpeed;
        if (animFrame >= 10.0f) {
            stageTimer = 0.0f;
        }
        return 1;
    }
    if (stageTimer <= 0.0f) {
        float side = 0.0f;

        if (attackSide < 0.0f) {
            if (targetPicker != 0 && targetPicker->GetTarget() != 0) {
                int targetSide = targetPicker->GetTarget()->side;

                if (targetSide == 1) {
                    targetSide = 2;
                } else if (targetSide == 2) {
                    targetSide = 1;
                }
                side = targetSide;
            }
        } else {
            side = attackSide;
        }
        animFrame = 20.0f * side + 10.0f + animSpeed;
        FireHeldItem();
    }
    TickStage(16.0f, 19.0f);
    return 1;
}

/* The tongue attack (ITEM_BERO, in KARTANIM_BIYOYONPUNCH): as
 * TickHammerAttack, with 30 frames for each side. */
int KartDriver::TickBeroAttack() {
    if (stageTimer <= 0.0f) {
        float side = 0.0f;

        if (attackSide < 0.0f) {
            if (targetPicker != 0 && targetPicker->GetTarget() != 0) {
                side = targetPicker->GetTarget()->side;
                seSlots[currentISESlot]->SetHomingTarget(targetPicker->GetTarget()->kart, this);
            }
        } else {
            side = attackSide;
        }
        animFrame = 30.0f * side + animSpeed;
        FireHeldItem();
    }
    TickStage(26.0f, 29.0f);
    return 1;
}

/* Per-frame handler while the kart holds the klaxon: each item-button press
 * honks it again, the honk (FireHeldItem) comes when usesLeft counts down
 * to KLAXON_HONK_AT, and
 * the item is dropped once klaxonTime runs out.
 * The state machine is big, so its inline limit is halved to 256
 * (tools/inltrace.py); the inline call and the local `left` bring this
 * function just over it. */
int KartDriver::TickKlaxon(int buttons) {
    if (starLocked == 1) {
        return; /* no value, as in the target: `return 0;` does not match */
    }
    if (Input_IsItemButtonPressed(buttons)) {
        UseItem(0, 0);
    }
    if (usesLeft > KLAXON_HONK_AT) {
        int left = usesLeft - 1;
        usesLeft = left;
        if (left == KLAXON_HONK_AT) {
            FireHeldItem();
        }
    }
    if ((klaxonTime -= 1.0f) < 0.0f) {
        ClearCurrentItem();
        holdPose = HOLDPOSE_EMPTY;
    }
    return 1;
}

/* Switches to animation `state` (KARTANIM_*); the two attack animations bring
 * their own sound. */
void KartDriver::SetAnimState(int state, ItemClassRow *item, unsigned char loop, float speed, float inStep,
                              float outStep, float frameEnd)
{
    if (state != KARTANIM_NONE && parts[state] == 0) {
        return;
    }
    int prev = currentState;
    if (prev == KARTANIM_HANDLE) {
        previousState = prev + holdPose;
    } else if (prev == KARTANIM_NONE) {
        previousState = prev + holdPose;
    } else {
        previousState = prev;
    }
    currentState = state;
    animLoop = loop;
    animSpeed = speed;
    inBlendStep = inStep;
    outBlendStep = outStep;
    this->frameEnd = frameEnd;
    inBlend = 0.0f;
    outBlend = 0.0f;
    animFrame = 0.0f;
    animItem = item;
    stageTimer = 0.0f;
    usesLeft = 10;
    attackSide = -1.0f;
    stageArmed = 1;
    float *m = *model->GetJObjLocalMatrix();
    if (state == KARTANIM_ITEM_ATTACK) {
        SoundMgr_PlaySE(SE_ITEM_ATTACK);
        SoundMgr_SetPosXYZ(SE_ITEM_ATTACK, m[3], m[7], m[11]);
    } else if (state == KARTANIM_ITEM_B_ATTACK) {
        SoundMgr_PlaySE(SE_ITEM_B_ATTACK);
        SoundMgr_SetPosXYZ(SE_ITEM_B_ATTACK, m[3], m[7], m[11]);
    }
}

/* The cannon swings up by 200 degrees and back. */
inline void KartDriver::SpinCannon() {
    if (spinFrame > 1 && spinFrame < 11) {
        if ((spinAngle += 20.0f) >= 200.0f) {
            spinAngle = 200.0f;
        }
    } else if (spinFrame > 26 && spinFrame < 40) {
        if ((spinAngle -= 100.0f / 7.0f) <= 0.0f) {
            spinAngle = 0.0f;
        }
    }
}

/* The item the bazooka fires, and the kind it counts as. */
inline void KartDriver::GetBazookaShot(int &alias, int &id) {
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
        PSMTXRotRad(rot, 'Y', MTXDegToRad(-spinAngle));
        PSMTXConcat(rot, m, m);
        SpinCannon();
        spinFrame++;
    } else {
        PSMTXCopy(matrixSource, m);
    }
    for (int i = 0; i < 3; i++) {
        m[i][3] = bodyMtx[i][3];
    }
    accessory->BindMatrixSource(m);
    accessory->DriveAnimMatrix();
    if (equipTimer != 0) {
        equipTimer--;
        if (equipTimer == 0) {
            ClearCurrentItem();
            currentState = KARTANIM_HANDLE;
            animLoop = 1;
            outBlend = 1.2f;
        }
        if (equipTimer == 30) {
            int id = 0;
            int alias = 0xFF;
            float (*muzzleMtx)[4];
            Vec pos;
            Vec dir;

            GetBazookaShot(alias, id);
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

/* Show the bazooka accessory's
 * joint for the shot (banana, poison banana, dash mushroom or killer) and
 * hide the other three. */
int KartDriver::ShowCannonAmmo(int index) {
    if (accessory == 0) {
        return 0;
    }
    switch (index) {
    case CANNONAMMO_BANANA:
        if (bazookaBananaJoint) accessory->ShowJObj(bazookaBananaJoint, JOBJ_HIDDEN);
        if (bazookaPoisonBananaJoint) accessory->HideJObj(bazookaPoisonBananaJoint, JOBJ_HIDDEN);
        if (bazookaDashMushroomJoint) accessory->HideJObj(bazookaDashMushroomJoint, JOBJ_HIDDEN);
        if (bazookaKillerJoint) accessory->HideJObj(bazookaKillerJoint, JOBJ_HIDDEN);
        break;
    case CANNONAMMO_POISON_BANANA:
        if (bazookaBananaJoint) accessory->HideJObj(bazookaBananaJoint, JOBJ_HIDDEN);
        if (bazookaPoisonBananaJoint) accessory->ShowJObj(bazookaPoisonBananaJoint, JOBJ_HIDDEN);
        if (bazookaDashMushroomJoint) accessory->HideJObj(bazookaDashMushroomJoint, JOBJ_HIDDEN);
        if (bazookaKillerJoint) accessory->HideJObj(bazookaKillerJoint, JOBJ_HIDDEN);
        break;
    case CANNONAMMO_DASH_MUSHROOM:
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

/* True if from->to points behind the kart: its XZ cosine with the kart's
 * forward axis is below -0.4 (more than about 114 degrees apart). */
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
    if (PSVECDotProduct(&fwd, &dir) < -0.4f) {
        return 1;
    }
    return 0;
}
