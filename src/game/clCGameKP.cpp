/* clCGameKP, 0x8012BF5C..0x801313D0: the Koopa coin challenge
 * (CUP_KP_CHALLENGE): the coin game, boss Koopa and his fireballs, the coin
 * shells and the coin particles. */
#include "game/DegToRad.h"
#include "game/InputButtons.h"
#include "game/SoundIds.h"
#include "game/types/HSD_RenderMode.h"
#include "game/types/Vec.h"
#include "game/Clamp.h"
#include "game/MenuInputReset.h"
#include "game/TerrainFlags.h"
#include "game/ItemEffectBusPrivate.h"
#include "game/types/KartModelFiles.h"
#include "game/DrawManagerFrame.h"
#include "game/types/EffectHandle.h"
#include "game/Scene3D.h"
#include "game/ClRomTable_PurgeAll.h"
#include "game/clNormal3D.h"
#include "game/ItemObjectManager.h"
#include "game/types/clCarObject.h"
#include "game/types/DemoVfx.h"
#include "game/HudManager.h"
#include "game/RaceSound.h"
#include "game/GameIds.h"
#include "game/miyazakishare/DListUtil.h"
#include "game/Rumble.h"
#include "game/types/CastleDebris.h"
#include "game/clsound/ClSound.h"
#include "game/HudPartMask.h"
#include "game/types/ZoneVolume.h"
#include "game/speed_curves.h"
#include "game/types/LakituStart.h"
#include "game/types/ChallengeGoalCamera.h"

#include "game/singleton.h"

#include "game/types/clItemBoxManager.h"
#include "game/types/GXChannel.h"
#include "game/CourseEnvironment.h"
#include "game/DrawEffectPoolFns.h"
#include "game/clGame.h"
#include "sysdolphin/baselib/jobj.h"
#include "game/types/mtx_fns.h"
#include "game/TransitionEffect.h"
#include "game/TransparentDraw.h"
#include "game/clDrawManager.h"
#include "game/SceneFog.h"
#include "game/types/clScreenEffect.h"
#include "game/types/clDrawManager.h"
#include "sysdolphin/baselib/state.h"
#include "game/ChallengeGoalCamera.h"
#include "game/LUT_Trig.h"
#include "game/Debug.h"
#include "game/cmd.h"
#include "game/InputMgr.h"
#include "game/SpriteGroupCreate.h"
#include "game/RaceContext.h"
#include "game/MiniGame.h"
#include "game/KartItem.h"
#include "game/types/KPPlayerKart.h"
#include "game/CoinMilage.h"
#include "game/types/clMenuInput.h"
#include "game/RaceClock.h"
#include "game/ZoneList.h"
#include "game/SceneDrawList.h"
#include "game/BootDispatcher.h"
#include "game/clRom.h"
#include "game/types/operator_new.h"
#include "game/PreloadEffectResources.h"
#include "sound/SoundChannels.h"
#include "game/clItemBoxManager.h"
#include "game/ServiceButtonPrivate.h"
#include "game/RaceSoundInline.h"
#include "game/types/HSD_JObj.h"
#include "game/types/clNormal3D.h"
#include "game/types/ShotVec.h"
#include "game/types/KartDriver.h"
#include "game/types/clCGame.h"
#include "game/types/clCGameKP.h"
#include "game/JObjInline.h"
#include "game/types/CoinInput.h"
#include "game/HomingMarker.h"
#include "game/MtxTranslationInline.h"
#include "game/HsdRefInline.h"
#include "game/types/CourseEnvironment.h"
#include "game/InputCmd.h"
#include "game/types/KartVisual.h"
#include "game/types/KartAudioChannel.h"
#include "game/types/RaceSound.h"
#include "game/types/teSingleton.h"
#include "game/QuantizeInput.h"
#include "game/os_time.h"
#include "game/RaceGameSetup.h"
#include "game/ChallengeSetup.h"
#include "game/SceneDrawInline.h"
#include "game/RaceGameTeardown.h"
struct CoinVObj {
    virtual ~CoinVObj();
    virtual unsigned char Begin();
    virtual void Draw();
};

extern "C" {
extern float g_koopaFlameOuterScale;
extern float g_koopaFlameOuterAlpha;
extern float g_koopaFlameInnerScale;
extern float g_koopaFlameInnerAlpha;
struct RaceSound; extern RaceSound *g_raceSound;

extern float g_koopaFlameScaleMin;
extern float g_koopaFlameScaleRange;
extern float g_koopaFlameVelScale;
extern float g_koopaFlameGrowMin;
extern float g_koopaFlameGrowRange;
int g_koopaFireballCooldown;
extern float g_koopaFireballAngleOther;
extern float g_koopaFireballAngleKoopa;

}

/* The scene classes under their real names. clACamera's destructor is
 * inline, so this unit emits a weak copy of its table (the linker keeps
 * clCGameDemoWC.cpp's and drops this one), which leaves the names
 * "clACamera", "clCamera" at the end of the pool as in the target. */
#include "game/types/clACamera.h"

struct DefeatDemo {
    clNormal3D *body;
    clNormal3D *hand;
    clNormal3D *effect;
    clACamera *scene;
    float frame;
    unsigned char first;
    HSD_JObj *spinA;
    HSD_JObj *spinB;
    HSD_JObj *spinC;
    HSD_JObj *wheelA;
    HSD_JObj *wheelB;
    float wheelAngleA;
    float wheelAngleB;
    HSD_JObj *flash;

    DefeatDemo();
    ~DefeatDemo();
    void Update();
};

struct KoopaFlame {
    float life;
    Vec vel;
    Vec pos;
    float scale;
    float alpha;
    float grow;
};

struct KoopaFireball {
    clNormal3D *model;
    HSD_JObj *jobj;
    float angle;
    int cooldown;
    unsigned char active;
    int rnd64;
    int rnd48;
    unsigned char first;
    Vec dir;
    KoopaFlame flames[64];

    KoopaFireball(const char *modelPath) {
        model = 0;
        jobj = 0;
        angle = 0.0f;
        cooldown = 0;
        active = 0;
        first = 1;
        rnd64 = 0;
        rnd48 = 0;
        dir.x = 0.0f;
        dir.y = 0.0f;
        dir.z = 0.0f;
        for (int i = 0; i < 64; i++) {
            flames[i].life = -1.0f;
        }
        model = new clNormal3D(modelPath, 1);
    }
    ~KoopaFireball() { delete model; }
    void Draw();
    unsigned char HitsPlayer(const Vec &pos);
    void SetActive(unsigned char on);
    void Update();
};

/* How Bowser breathes fire (BossKoopa::attack). */
enum KoopaAttack {
    KOOPA_ATTACK_NORMAL,
    KOOPA_ATTACK_QUICK,  /* 1.2 times as fast */
    KOOPA_ATTACK_SLOW,   /* the breath itself at 3/4 speed */
    KOOPA_ATTACK_REVENGE /* after being hit: back and forth once more */
};

struct BossKoopa {
    /* state / reqState: the animation playing, an index into anims (the
     * _tamb, _frame, _damage_l and _damage_r models); STOPPED once the
     * race is over. */
    enum State { KOOPA_IDLE, KOOPA_FLAME, KOOPA_DAMAGE_L, KOOPA_DAMAGE_R, KOOPA_STOPPED };
    clNormal3D *anims[4];
    int state;
    int reqState;
    float frame;
    unsigned char justChanged;
    float timer;
    int attack;
    KoopaFireball *fireball;
    int wait;
    int waitMin;
    int waitMax;
    int waitRndIdx;
    int attackRndIdx;

    BossKoopa(int waitMin, int waitMax);
    ~BossKoopa();
    void Draw();
    void UpdateAnim();
};

/* The black shell the player's kart throws at Koopa: its homing target
 * effect, model, flight state and the zone it must stay in. */
struct BlackShell {
    /* state: what the shell is doing. It drops in from above, lands by the
     * kart, is picked up (fading in while the player's kart holds it), rolls
     * when thrown, and fades out after a hit or off the ground; a fireball
     * hit while held drops it. */
    enum State {
        SHELL_NONE, SHELL_DROPPING, SHELL_LANDED, SHELL_HELD,
        SHELL_ROLLING, SHELL_FADING, SHELL_DROPPED
    };
    EffectHandle *effect;
    clNormal3D *model;
    int state;
    float t;
    float mtx[3][4];
    float alpha;
    HSD_JObj *joint;
    ZoneVolume *ground;
    unsigned char landed;
    unsigned char pad4D[3];
    Vec aim;
    Vec vel;
    float speed;
    BlackShell(HSD_JObj *hand, float spd); /* hand: the driver's right-hand null joint */
    ~BlackShell();
    void Aim(const float *target);
    void Arm(const float *target);
    void Draw();
    void EndFlight();
    unsigned char IsFlying();
    unsigned char IsReady();
    void Launch();
    void LaunchFromJoint();
    void UpdateAim(const float *target);
    void AttachToJoint();
    void UpdateRolling();

    void Update();
};

/* Draws the shell at its matrix and alpha, and its effect. */
inline void BlackShell::Draw() {
    if (state == BlackShell::SHELL_NONE) {
        return;
    }
    if (alpha <= 0.0f) {
        return;
    }
    model->SetAnimBinding(mtx, 0);
    model->DriveAnimMatrix();
    model->SetColorAlphaOnly(alpha, 0);
    model->RenderJObjTree(7);
    effect->Draw();
}

static inline void SetTranslation(float (*m)[4], const Vec &pos) {
    m[0][3] = pos.x;
    m[1][3] = pos.y;
    m[2][3] = pos.z;
}

/* Draws each live flame twice, an outer and an inner billboard, scaled
 * and faded by g_koopaFlameOuter* / Inner*; the inner one fades out over its
 * last 10 frames. */
inline void KoopaFireball::Draw() {
    float(*proj)[4];
    float scale;
    float alpha;
    float m[3][4];
    float rot[3][4];

    if (jobj == 0) {
        return;
    }
    proj = GetCourseScene3D()->GetInvViewMatrix();
    GXChannel channel(model->GetRootJObj(), HSD_JObjGetDObj(model->GetRootJObj()), RENDER_XLU, 1);
    for (int i = 0; i < 64; i++) {
        if (flames[i].life < 0.0f) {
            continue;
        }
        scale = flames[i].scale * g_koopaFlameOuterScale;
        alpha = flames[i].alpha * g_koopaFlameOuterAlpha;
        PSMTXScale(m, scale, scale, 1.0f);
        PSMTXConcat(m, proj, m);
        PSMTXRotRad(rot, 'X', MTXDegToRad(-45.0f));
        PSMTXConcat(m, rot, m);
        SetTranslation(m, flames[i].pos);
        model->SetColorAlphaOnly(alpha, 0);
        channel.PushTransform(m);
        scale = flames[i].scale * g_koopaFlameInnerScale;
        alpha = flames[i].alpha * g_koopaFlameInnerAlpha;
        if (flames[i].life < 10.0f) {
            alpha *= 0.1f * flames[i].life;
        }
        PSMTXScale(m, scale, scale, 1.0f);
        PSMTXConcat(m, proj, m);
        SetTranslation(m, flames[i].pos);
        model->SetColorAlphaOnly(alpha, 0);
        channel.PushTransform(m);
    }
}

inline void BossKoopa::Draw() {
    if (state >= 4) {
        return;
    }
    anims[state]->RenderJObjTree(7);
    fireball->Draw();
}

inline void ShotVec::Zero() {
    x = y = z = 0.0f;
}

#define CGAMECOIN_ZERO 0.0f
#define CGAMECOIN_KP
#include "game/CGameCoin.hpp"

/* The coin game classes (RTTI names "clCGameKP", "clCGame", "clJobRunner",
 * "clCGameKPCoin", "clCGameCoinBase"). */
struct InputCmd; struct KartVisual;
struct LakituStart; struct CourseEnvironment; struct ChallengeGoalCamera;
struct HudManager; struct CastleDebris; struct DemoVfx; struct KPCourseData; struct clCGameKPCoin;
/* Koopa coin challenge (MiniGame). The destructor is declared first, so it
 * is the key function: see the note at its definition. */
/* The coins shot out of a hit (seven trail points each). */

/* .rodata starts with sSpeedCurves (game/speed_curves.h); nothing in the
 * target reads the seven floats after it. */
extern "C" const float g_kpUnreadFloats[7] = { 0.0f, 0.0f, 0.0f, 60.0f, 200.0f, 70.0f, 70.0f };
static const ZoneSrc s_shellPathData = {
    { { -78.0f, 0.0f, -198.0f }, { 54.0f, 0.0f, -198.0f }, { 305.0f, 0.0f, 325.0f }, { -267.0f, 0.0f, 318.0f } },
    4, 0.0f, 0.0f,
};
static const Vec s_shellStart = { 0.0f, 0.0f, 365.0f };
static const float s_laneTargets[15] = { -70.5f, -55.0f, 70.5f, -43.5f, -55.0f, -4.0f, 0.0f, -55.0f, -4.0f, 40.0f, -55.0f, -5.5f, 68.5f, -55.0f, 72.0f };
static const float s_laneYaw[5] = { 12.0f, 6.0f, 0.0f, -8.0f, -16.0f };
/* The course parameters used when the mini game has none (KPCourseData). */
static const KPCourseData s_defaultCourse = { 120, 5.0f, 20, 120, 1 };
/* .sdata: the tuning values, then the RTTI records. */
float g_koopaFireballAngleOther = -18.0f;
float g_koopaFireballAngleKoopa = -38.0f;
float g_koopaFlameScaleMin = 0.2f;
float g_koopaFlameScaleRange = 0.2f;
float g_koopaFlameVelScale = 1.5f;
float g_koopaFlameGrowMin = 0.12f;
float g_koopaFlameGrowRange = 0.12f;
float g_koopaFlameOuterScale = 1.0f;
float g_koopaFlameOuterAlpha = 0.8f;
float g_koopaFlameInnerScale = 0.7f;
float g_koopaFlameInnerAlpha = 1.0f;

inline void clACamera::CoinScene3D_SetAnimFrame(float frame) {
    if (this->frame < 0.0f || frame < 0.0f) {
        return;
    }
    restart = 1;
    this->frame = frame;
}

inline void clACamera::CoinScene3D_UpdateAnim() {
    if (speed == -1.0f) {
        return;
    }
    if (restart) {
        restart = 0;
    } else {
        frame += speed;
    }
    HSD_CObjReqAnim(cobj, frame);
    HSD_CObjAnim(cobj);
}

/* Holds the shell in the driver's hand: the joint's matrix turned a
 * quarter round Z, 2.5 along its Y axis. */
inline void BlackShell::AttachToJoint() {
    float(*jm)[4];
    float m[3][4];

    if (joint != 0) {
        jm = HSD_JObjGetMtxPtr(joint);
        PSMTXCopy(jm, mtx);
        PSMTXRotRad(m, 'Z', MTXDegToRad(-90.0f));
        PSMTXConcat(mtx, m, mtx);
        PSMTXScale(m, 1.0f, 1.0f, 1.0f);
        PSMTXConcat(mtx, m, mtx);
        mtx[0][3] = 2.5f * mtx[0][1] + jm[0][3];
        mtx[1][3] = 2.5f * mtx[1][1] + jm[1][3];
        mtx[2][3] = 2.5f * mtx[2][1] + jm[2][3];
    }
}

/* Coin game update and its inline helpers. */
#include "game/types/clInputInterface.h"

/* Throws a coin of kind (0, 1 or 2: slower, flatter or higher with a
 * trail) from pos in direction angle, when card play is on. */
inline void clCGameCoinBase::Spawn(int kind, const Vec &pos, float angle) {
    if (!IsCardPlayAvailable()) {
        return;
    }
    DebugPrintf("Start to KPCoin. Coin kind is %d.  %s - %d\n", kind, "CGameCoin.hpp", 0x1F2);
    if (SoundMgr_IsActive(SE_COIN) == 1) {
        SoundMgr_Stop(SE_COIN);
    }
    SoundMgr_PlaySE(SE_COIN);
    int idx = 0;
    for (int i = 0; i < 6; i++) {
        if (shots[i].active == 0) {
            idx = i;
            break;
        }
    }
    shots[idx].active = 1;
    shots[idx].timer = 0;
    shots[idx].alpha = 0.0f;
    shots[idx].rot = 0.0f;
    shots[idx].pos.x = pos.x;
    shots[idx].pos.y = pos.y;
    shots[idx].pos.z = pos.z;
    shots[idx].vel.x = 3.0f * LUTTrig_SinDeg(angle);
    shots[idx].vel.y = 3.0f;
    shots[idx].vel.z = 3.0f * LUTTrig_CosDeg(angle);
    switch (kind) {
    case 0:
        shots[idx].vel.x *= 0.9f;
        shots[idx].vel.z *= 0.9f;
        break;
    case 1:
        shots[idx].vel.x *= 1.45f;
        shots[idx].vel.z *= 1.45f;
        shots[idx].vel.y *= 0.73f;
        break;
    case 2:
        shots[idx].vel.x *= 0.9f;
        shots[idx].vel.z *= 0.9f;
        shots[idx].vel.y *= 1.4f;
        trailCount = 10;
        break;
    }
}

inline unsigned char BlackShell::IsReady() {
    if (state == BlackShell::SHELL_HELD && t >= 60.0f) {
        return 1;
    }
    return 0;
}

inline unsigned char BlackShell::IsFlying() {
    if (state == BlackShell::SHELL_ROLLING) {
        return 1;
    }
    return 0;
}

static int CoinHitIsNear(int hit) {
    unsigned char near = 1;
    if (!(hit == 0 || hit == 1)) {
        near = 0;
    }
    return near != 0;
}

inline void BlackShell::Aim(const float *target) {
    aim.x = target[0];
    aim.y = target[1];
    aim.z = target[2];
    effect->SetPosition(&aim);
}

inline void BlackShell::UpdateAim(const float *target) {
    if (state == BlackShell::SHELL_HELD) {
        Aim(target);
    }
}

inline void BlackShell::Arm(const float *target) {
    if (state == BlackShell::SHELL_LANDED) {
        Aim(target);
        effect->Arm();
        state = BlackShell::SHELL_HELD;
        t = 0.0f;
        alpha = 0.0f;
        AttachToJoint();
    }
}

/* Whether a live flame is within 20 of pos across the ground. The height
 * test reads d.y after it was zeroed, so it compares pos.y itself with 5. */
inline unsigned char KoopaFireball::HitsPlayer(const Vec &pos) {
    Vec d;
    for (int i = 0; i < 64; i++) {
        if (flames[i].life < 0.0f) {
            continue;
        }
        PSVECSubtract(&pos, &flames[i].pos, &d);
        d.y = 0.0f;
        if (!(PSVECSquareMag(&d) < 400.0f)) {
            continue;
        }
        float dy = pos.y - d.y;
        if (dy < 0.0f) {
            dy = -dy;
        }
        if (dy < 5.0f) {
            return 1;
        }
    }
    return 0;
}

inline void BlackShell::EndFlight() {
    if (state == BlackShell::SHELL_ROLLING) {
        state = BlackShell::SHELL_FADING;
        t = 0.0f;
        alpha = 1.0f;
        SoundMgr_PlaySE(SE_BLOCK_SHATTER);
    }
}

/* Starts the throw from the hand joint, heading for aim. */
inline void BlackShell::LaunchFromJoint() {
    float m[3][4];
    HSD_JObj *j = joint;
    if (j != 0) {
        HSD_JObjSetupMatrix(j);
        PSMTXRotRad(mtx, 'Y', MTXDegToRad(180.0f));
        PSMTXScale(m, 1.0f, 1.0f, 1.0f);
        PSMTXConcat(mtx, m, mtx);
        mtx[0][3] = 2.5f * mtx[0][1] + j->mtx[0][3];
        mtx[1][3] = 2.5f * mtx[1][1] + j->mtx[1][3];
        mtx[2][3] = 2.5f * mtx[2][1] + j->mtx[2][3];
        vel.x = aim.x - mtx[0][3];
        vel.y = aim.y - mtx[1][3];
        vel.z = aim.z - mtx[2][3];
        PSVECNormalize(&vel, &vel);
    }
}

inline void BlackShell::Launch() {
    if (IsReady()) {
        effect->Reset();
        state = BlackShell::SHELL_ROLLING;
        t = 0.0f;
        alpha = 1.0f;
        landed = 0;
        LaunchFromJoint();
    }
}

inline void KoopaFireball::SetActive(unsigned char on) {
    if (active != on) {
        active = on;
        if (active) {
            cooldown = 0;
            first = 1;
        }
    }
}

/* Rolls the thrown shell on, spinning; once it has reached the ground
 * area it fades when it leaves it or falls below -110. */
inline void BlackShell::UpdateRolling() {
    Vec pos;
    float m[3][4];

    t += 1.0f;
    Mtx_GetTranslation(&pos, mtx);
    PSMTXScale(m, 1.0f, 1.0f, 1.0f);
    PSMTXConcat(mtx, m, mtx);
    PSMTXRotRad(m, 'Y', MTXDegToRad(30.0f));
    PSMTXConcat(mtx, m, mtx);
    pos.x += vel.x * speed;
    pos.y += vel.y * speed;
    pos.z += vel.z * speed;
    mtx[0][3] = pos.x;
    mtx[1][3] = pos.y;
    mtx[2][3] = pos.z;
    if (!landed) {
        if (ground->Contains(&pos) == 1) {
            landed = 1;
        }
    } else if (pos.y < -110.0f || !ground->Contains(&pos)) {
        state = BlackShell::SHELL_FADING;
        t = 0.0f;
    }
}

inline BossKoopa::~BossKoopa() {
    delete fireball;
    for (int i = 0; i < 4; i++) {
        delete anims[i];
    }
    if (SoundMgr_IsActive(SE_KOOPA_FLAME) == 1) {
        SoundMgr_Stop(SE_KOOPA_FLAME);
    }
}

inline DefeatDemo::~DefeatDemo() {
    delete body;
    delete hand;
    delete effect;
    delete scene;
}

struct PlayerDriver : KartDriver {
    PlayerDriver(int chara, void *start) : KartDriver(GetDisplayBufferIndex(), chara, start, 0, 0, 0) {}
};

/* The black shell (it_a_03_black_shell.dat) thrown from hand at speed
 * spd, with its effect and the ground area it may roll on. */
inline BlackShell::BlackShell(HSD_JObj *hand, float spd) {
    effect = 0;
    model = 0;
    state = SHELL_NONE;
    t = 0.0f;
    alpha = 0.0f;
    joint = 0;
    ground = 0;
    landed = 0;
    aim.x = 0.0f;
    aim.y = 0.0f;
    aim.z = 0.0f;
    effect = new EffectHandle;
    model = new clNormal3D("it_a_03_black_shell.dat", 1);
    model->SetFlags(RENDER_XLU, 0);
    joint = hand;
    speed = spd;
    ground = new ZoneVolume(&s_shellPathData, 1);
}

static inline void StartAnim(clNormal3D *&model) {
    model->SetAnimLoop(0.0f, 0, 1.0f, 0.0f, 0.0f);
    model->SetJObjPositionXYZ(0.0f, 15.0f, 40.0f);
}

inline BlackShell::~BlackShell() {
    delete effect;
    delete model;
    delete ground;
}

/* The unit defers code generation (-inline deferred, -sym on), so the
 * functions below are written highest address first.
 *
 * ASSUMED from the order of the exception tables: the helper classes' step
 * functions and constructors (DefeatDemo, BossKoopa, KoopaFireball,
 * BlackShell) are inline (members written in their class bodies in the
 * original, probably). An inline function is generated right behind the
 * function that first names it, last named first: Update is followed by
 * DefeatDemo::Update, the coins' Update, BossKoopa::UpdateAnim (which brings
 * KoopaFireball::Update), BlackShell::Update and clMenuInput::ProcessInput, the
 * reverse of the order Update calls them in; the constructor is followed by
 * the two helper constructors the same way. The coin class (CGameCoin.hpp)
 * and the input step (types/CoinInput.h) are inline functions of their
 * headers and get .text sections of their own behind this file's.
 *
 * The coins' Draw comes in front of clCGameKP::DrawRace in the tables: see
 * clCGameKP::DrawDefeat at the end of the file (ASSUMED, dropped by the
 * linker). No order file is needed. */
void clCGameKP::InitFields() { /* 0x80130A88 size:0xD4 */
    cmd = 0;
    driver = 0;
    visual = 0;
    audio = 0;
    PSMTXIdentity(kartMtx);
    playerKart = 0;
    blackShell = 0;
    jumpT = -1.0f;
    hitT = -1.0f;
    course = 0;
    shellWait = 0;
    yaw = 0.0f;
    lane = 2;
    laneTarget = 2;
    lakitu = 0;
    env = 0;
    scene = 0;
    goalCam = 0;
    coinVObj = 0;
    lights = 0;
    hud = 0;
    koopa = 0;
    debris = 0;
    demoVfx = 0;
    defeatDemo = 0;
    active = 0;
    startSePlaying = 0;
    demoMode = 0;
    defeated = 0;
    demoFrame = 0;
    lavaJointA = 0;
    lavaJointB = 0;
    lavaJointC = 0;
    skydome = 0;
    skycloud = 0;
    skydomeAngle = 0.0f;
    skycloudAngle = 0.0f;
}

/* Bowser's four animations (idle, fire, recoil left and right; the
 * mechanical Bowser when the player is Bowser), the fire breath on the
 * fire animation's flame joint, and random table positions from the clock
 * for the wait and the attack choice. */
inline BossKoopa::BossKoopa(int waitMin, int waitMax) { /* 0x8013068C size:0x3FC */

    for (int k = 0; k < 4; k++) {
        anims[k] = 0;
    }
    state = KOOPA_IDLE;
    reqState = KOOPA_IDLE;
    frame = 0.0f;
    justChanged = 1;
    timer = 0.0f;
    wait = 60;
    attack = KOOPA_ATTACK_NORMAL;
    fireball = 0;
    waitRndIdx = OSTicksToSeconds(OSGetTick()) % 64;
    attackRndIdx = OSTicksToSeconds(OSGetTick()) % 48;
    this->waitMin = waitMin;
    this->waitMax = waitMax;
    fireball = new KoopaFireball("koopa_fire.dat");
    if (g_characterId == CHARA_BOWSER) {
        anims[0] = new clNormal3D("boss_meka_koopa_tamb.dat", 0);
        anims[1] = new clNormal3D("boss_meka_koopa_frame.dat", 0);
        anims[2] = new clNormal3D("boss_meka_koopa_damage_l.dat", 0);
        anims[3] = new clNormal3D("boss_meka_koopa_damage_r.dat", 0);
        fireball->jobj = anims[1]->ResolveJointByName("_2challenge_meka_koopa_flame_null_joint");
        fireball->angle = g_koopaFireballAngleKoopa;
    } else {
        anims[0] = new clNormal3D("boss_koopa_tamb.dat", 0);
        anims[1] = new clNormal3D("boss_koopa_frame.dat", 0);
        anims[2] = new clNormal3D("boss_koopa_damage_l.dat", 0);
        anims[3] = new clNormal3D("boss_koopa_damage_r.dat", 0);
        fireball->jobj = anims[1]->ResolveJointByName("_2challenge_koopa_flame_null_1_joint");
        fireball->angle = g_koopaFireballAngleOther;
    }
    StartAnim(anims[0]);
    StartAnim(anims[1]);
    StartAnim(anims[2]);
    StartAnim(anims[3]);
}

/* Loads the ending scene, Bowser (the mecha one when the player is
 * Bowser), the koopadead effect and the camera, and finds the lava, sky dome,
 * cloud and lava-flow joints it animates. */
inline DefeatDemo::DefeatDemo() { /* 0x801303E4 size:0x2A8 */

    body = 0;
    hand = 0;
    effect = 0;
    scene = 0;
    frame = 0.0f;
    first = 1;
    spinA = 0;
    spinB = 0;
    spinC = 0;
    wheelA = 0;
    wheelB = 0;
    wheelAngleA = 0.0f;
    wheelAngleB = 0.0f;
    flash = 0;
    if (g_characterId == CHARA_BOWSER) {
        body = new clNormal3D("challenge_demo_KP_end.dat", 0);
        hand = new clNormal3D("boss_meka_koopa_end.dat", 0);
    } else {
        body = new clNormal3D("challenge_demo_KP_end.dat", 0);
        hand = new clNormal3D("boss_koopa_end.dat", 0);
    }
    effect = new clNormal3D("koopadead.dat", 0);
    body->SetAnimLoop(0.0f, 0, 1.0f, 0.0f, 0.0f);
    hand->SetAnimLoop(0.0f, 0, 1.0f, 0.0f, 0.0f);
    effect->SetAnimLoop(0.0f, 0, 1.0f, 0.0f, 0.0f);
    scene = new clACamera("challenge_demo_KP_end.dat");
    scene->Start(0.0f, 1.0f);
    spinA = body->ResolveJointByName("KP_callenge_zyougan01_joint");
    spinB = body->ResolveJointByName("KP_callenge_zyougan02_joint");
    spinC = body->ResolveJointByName("KP_callenge_zyougan03_joint");
    wheelA = body->ResolveJointByName("KP_callenge_kp01_skydome_joint");
    wheelB = body->ResolveJointByName("KP_callenge_kp03_skycloud_joint");
    flash = effect->ResolveJointByName("kpch_maguma_fluid_parts_chmf_in_joint");
}

/* Builds the Koopa challenge: the course, the player's kart and driver,
 * Bowser and his fireball, the shell, the castle debris, the coins, Lakitu,
 * the cameras, the defeat demo and the sound. */
clCGameKP::clCGameKP() {
    float x, y, z;

    InitFields();
    RaceGame_InitManagers();
    env = new CourseEnvironment;
    coinVObj = 0;
    lights = 0;
    g_raceCamera = 0;
    ProcessSystemTick(0);
    cmd = new InputCmd(0x3C);
    GetRaceContextPtr()->ClearSlots();
    g_pcbSlotMode = 0;
    clItemBoxManager_GetOrCreate(0);
    GetStartPosition(0, &x, &y, &z);
    driver = new PlayerDriver(g_characterId, kartMtx);
    driver->effectsEnabled = 1;
    visual = new KartVisual(1, driver, 0.0f, 0.0f, g_characterId, 1, 0.0f);
    visual->ResetTireStrength(0.0f, 1.0f);
    visual->SetTerrainTypes(TERRAINF_ROAD, TERRAINF_ROAD);
    audio = new KartAudioChannel(g_characterId, 1, 1, 0, 0);
    audio->StopEngineSE(1);
    playerKart = new KPPlayerKart(g_characterId, kartMtx);
    lakitu = new LakituStart("jyugemu_start.dat", 0, 0.0f, 0.0f, 0.0f);
    scene = new clCamera(GetKartModelNameEntry(g_characterId, -1)->full);
    goalCam = new ChallengeGoalCamera;
    ProcessSystemTick(0);
    ChallengeGame_CreateHud(&hud);
    g_lakituStartAnimDone = 0;
    SetCourseScene3D(scene);
    g_raceEnded = 0;
    g_raceTimeRemaining = MiniGame_GetTimerValue();
    PreloadEffectResources(FXSET_CUP_KP);
    PreloadEffectResources(FXSET_KART);
    PreloadEffectResources(FXSET_ITEM_HIT);
    course = (KPCourseData *)MiniGame_GetCourseData();
    if (course == 0) {
        course = (KPCourseData *)&s_defaultCourse;
    }
    blackShell = new BlackShell(playerKart->rHandNull, course->speed);
    koopa = new BossKoopa(course->koopaWaitMin, course->koopaWaitMax);
    debris = new CastleDebris;
    demoVfx = new DemoVfx;
    defeatDemo = new DefeatDemo;
    lavaJointA = env->ResolveJointInSlot0("KP_castle_zyougan01_joint");
    lavaJointB = env->ResolveJointInSlot0("KP_castle_zyougan02_joint");
    lavaJointC = env->ResolveJointInSlot0("KP_castle_zyougan03_joint");
    skydome = env->ResolveJointInSlot0("KP_castle_kp01_skydome_joint");
    skycloud = env->ResolveJointInSlot0("KP_castle_kp03_skycloud_joint");
    particles = new clCGameKPCoin("mario_coin.dat", "k_kira13.dat");
    if (g_raceSound == 0) {
        g_raceSound = new RaceSound(1);
    }
    InitRumbleController(0);
    SetResourceLoadingFlag(1);
    MenuInput_CreateNeutral();
    teSingleton<clMenuInput>::GetInstance()->SetEnabled(1);
}

clCGameKP::~clCGameKP() { /* 0x8012F8B4 size:0x3A4 */
    delete particles;
    DestroyRumbleController();
    RaceSound_Destroy();
    Frame_SetHook(0, 0);
    SetCourseScene3D(0);
    delete scene;
    delete lakitu;
    delete goalCam;
    SetPlayerCarObject(0);
    delete driver;
    delete visual;
    delete audio;
    delete playerKart;
    delete cmd;
    g_raceCamera = 0;
    if (coinVObj != 0) {
        delete coinVObj;
    }
    if (lights != 0) {
        HsdRef_Unref(lights);
    }
    delete env;
    delete hud;
    delete blackShell;
    delete koopa;
    delete debris;
    delete demoVfx;
    delete defeatDemo;
    RaceGame_ReleaseManagers();
    SetResourceLoadingFlag(0);
    clRom_PurgeAll();
    teSingleton<clDrawManager>::DeleteInstance();
}

/* The black shell: held in the hand it fades in over 60 frames, dropping
 * it sinks 0.2 a frame, rolling it runs UpdateRolling, and after a hit or
 * when knocked out of the hand it fades over 30 frames and is gone. */
inline void BlackShell::Update() { /* 0x8012F45C size:0x458 */
    if (state == BlackShell::SHELL_NONE) {
        return;
    }
    switch (state) {
    case BlackShell::SHELL_HELD:
        AttachToJoint();
        if (t < 60.0f) {
            t += 1.0f;
            alpha = Saturate<float>(t / 60.0f, 0.0f, 1.0f);
        }
        break;
    case BlackShell::SHELL_DROPPING:
        mtx[1][3] -= 0.2f;
        break;
    case BlackShell::SHELL_ROLLING:
        UpdateRolling();
        break;
    case BlackShell::SHELL_FADING:
        if (t < 30.0f) {
            t += 1.0f;
            alpha += -alpha * (t / 30.0f);
        } else {
            state = BlackShell::SHELL_NONE;
            t = 0.0f;
            alpha = 0.0f;
        }
        break;
    case BlackShell::SHELL_DROPPED:
        if (t < 30.0f) {
            t += 1.0f;
            AttachToJoint();
            alpha += -alpha * (t / 30.0f);
        } else {
            state = BlackShell::SHELL_NONE;
            t = 0.0f;
            alpha = 0.0f;
        }
        break;
    }
    effect->Update();
}

/* The fire breath: while live, one of the 64 flames starts each frame at
 * the mouth joint, aimed by `angle`, at a random size, growth and alpha
 * (half alpha during the cooldown, which starts once the breath's
 * direction holds still). Every flame drifts along its velocity, rising
 * a little more each frame, grows, and dies after 64 frames. */
inline void KoopaFireball::Update() { /* 0x8012F07C size:0x3E0 */
    float(*mtx)[4];
    float m[3][4];
    Vec d;

    if (jobj == 0) {
        return;
    }
    if (cooldown != 0) {
        cooldown--;
    }
    if (active) {
        mtx = HSD_JObjGetMtxPtr(jobj);
        for (int i = 0; i < 64; i++) {
            if (flames[i].life < 0.0f) {
                Mtx_GetTranslation(&flames[i].pos, mtx);
                Mtx_GetAxisZ(&flames[i].vel, mtx);
                PSMTXRotRad(m, 'X', MTXDegToRad(angle));
                PSMTXMultVec(m, &flames[i].vel, &flames[i].vel);
                flames[i].scale = g_koopaFlameScaleRange * NextRand64(rnd64) + g_koopaFlameScaleMin;
                flames[i].grow = g_koopaFlameGrowRange * NextRand48(rnd48) + g_koopaFlameGrowMin;
                flames[i].alpha = 1.0f - 0.2f * NextRand48(rnd48);
                if (cooldown != 0) {
                    flames[i].alpha *= 0.5f;
                }
                flames[i].life = 0.0f;
                if (cooldown == 0) {
                    if (first) {
                        cooldown = g_koopaFireballCooldown;
                        first = 0;
                        Mtx_GetAxisZ(&dir, mtx);
                        PSVECNormalize(&dir, &dir);
                    } else {
                        Mtx_GetAxisZ(&d, mtx);
                        PSVECNormalize(&d, &d);
                        float dot = PSVECDotProduct(&d, &dir);
                        if (dot < 0.0f) {
                            dot = -dot;
                        }
                        if (dot > 0.999f) {
                            cooldown = g_koopaFireballCooldown;
                        } else {
                            cooldown = 0;
                        }
                        dir = d;
                    }
                }
                break;
            }
        }
    }
    for (int i = 0; i < 64; i++) {
        if (flames[i].life >= 0.0f) {
            flames[i].pos.x += flames[i].vel.x * g_koopaFlameVelScale;
            flames[i].pos.y += flames[i].vel.y * g_koopaFlameVelScale;
            flames[i].pos.z += flames[i].vel.z * g_koopaFlameVelScale;
            if (flames[i].vel.y < 0.5f) {
                flames[i].vel.y += 0.01f;
                if (flames[i].vel.y > 0.5f) {
                    flames[i].vel.y = 0.5f;
                }
            }
            flames[i].scale += flames[i].grow;
            if ((flames[i].life += 1.0f) >= 64.0f) {
                flames[i].life = -1.0f;
            }
        }
    }
}

/* Bowser's animation and attacks. Idle, he waits a random time once the
 * race is on, then breathes fire: the normal attack (half the time), a
 * quicker one or a slower one. Hit on either side, he recoils for 69 frames
 * and answers with the revenge attack, whose animation runs back and
 * forward again. The fireball is live, with SE_KOOPA_FLAME, from frame 60
 * to 150 of an attack. KOOPA_STOPPED freezes him. */
inline void BossKoopa::UpdateAnim() { /* 0x8012EC44 size:0x438 */
    float r;
    float t;

    if (state != reqState) {
        state = reqState;
        frame = 0.0f;
        justChanged = 1;
        timer = 0.0f;
        if (state == BossKoopa::KOOPA_IDLE) {
            wait = (int)((waitMax - waitMin) * NextRand64(waitRndIdx) + waitMin);
        }
    }
    if (state == BossKoopa::KOOPA_STOPPED) {
        return;
    }
    if (justChanged) {
        justChanged = 0;
    } else {
        timer += 1.0f;
    }
    switch (state) {
    case BossKoopa::KOOPA_IDLE:
        if (timer >= 60.0f) {
            timer = 0.0f;
        }
        frame = timer;
        if (IsRaceStarted()) {
            if (wait > 0) {
                wait--;
            } else {
                reqState = BossKoopa::KOOPA_FLAME;
                r = NextRand48(attackRndIdx);
                if (r < 0.5f) {
                    attack = KOOPA_ATTACK_NORMAL;
                } else if (r < 0.75f) {
                    attack = KOOPA_ATTACK_QUICK;
                } else {
                    attack = KOOPA_ATTACK_SLOW;
                }
            }
        }
        break;
    case BossKoopa::KOOPA_FLAME:
        switch (attack) {
        case KOOPA_ATTACK_NORMAL:
            frame = timer;
            if (timer > 198.0f) {
                reqState = BossKoopa::KOOPA_IDLE;
            }
            break;
        case KOOPA_ATTACK_QUICK:
            frame = 1.2f * timer;
            if (timer > 165.0f) {
                reqState = BossKoopa::KOOPA_IDLE;
            }
            break;
        case KOOPA_ATTACK_SLOW:
            t = timer;
            if (t < 60.0f) {
                frame = t;
            } else {
                frame = 0.75f * (t - 60.0f) + 60.0f;
            }
            if (timer > 244.0f) {
                reqState = BossKoopa::KOOPA_IDLE;
            }
            break;
        case KOOPA_ATTACK_REVENGE:
            t = timer;
            if (t <= 150.0f) {
                frame = t;
            } else if (t <= 200.0f) {
                frame = 150.0f - (t - 150.0f);
            } else {
                frame = t - 100.0f;
            }
            if (timer > 298.0f) {
                reqState = BossKoopa::KOOPA_IDLE;
            }
            break;
        }
        break;
    case BossKoopa::KOOPA_DAMAGE_L:
    case BossKoopa::KOOPA_DAMAGE_R:
        frame = timer;
        if (timer >= 69.0f) {
            reqState = BossKoopa::KOOPA_FLAME;
            attack = KOOPA_ATTACK_REVENGE;
        }
        break;
    }
    anims[state]->SetAnimFrame(frame);
    anims[state]->Exec();
    if (state == BossKoopa::KOOPA_FLAME && frame >= 60.0f && frame <= 150.0f) {
        fireball->SetActive(1);
        if (!SoundMgr_IsActive(SE_KOOPA_FLAME)) {
            SoundMgr_PlaySE(SE_KOOPA_FLAME);
        }
    } else {
        fireball->SetActive(0);
        if (SoundMgr_IsActive(SE_KOOPA_FLAME) == 1) {
            SoundMgr_Stop(SE_KOOPA_FLAME);
        }
    }
    fireball->Update();
}

/* The defeat demo after a win, 270 frames: Bowser's defeat sound at 180
 * (not when the player is Bowser), the scene, body, hand and effect
 * animations at the frame, the lava scrolling and the sky turning as in
 * the race, and the flash from frame 192 to 230. */
inline void DefeatDemo::Update() { /* 0x8012E69C size:0x5A8 */
    float s;

    if (first == 1) {
        first = 0;
    } else {
        frame += 1.0f;
        if (frame >= 270.0f) {
            frame = 269.0f;
        }
    }
    if (frame == 180.0f && g_characterId != CHARA_BOWSER) {
        SoundMgr_Play(SE_KP_DEFEAT);
    }
    scene->CoinScene3D_SetAnimFrame(frame);
    scene->CoinScene3D_UpdateAnim();
    body->SetAnimFrame(frame);
    body->Exec();
    hand->SetAnimFrame(frame);
    hand->Exec();
    effect->SetAnimFrame(frame);
    effect->Exec();
    JObjTree_TranslateTObjs(spinA, 0.0f, 0.002f);
    JObjTree_TranslateTObjs(spinB, 0.0f, -0.002f);
    JObjTree_TranslateTObjs(spinC, 0.0f, -0.002f);
    wheelAngleA += DEG_TO_RAD(1.0f) / 20.0f;
    if (wheelAngleA >= DEG_TO_RAD(360.0f)) {
        wheelAngleA -= DEG_TO_RAD(360.0f);
    }
    wheelAngleB += DEG_TO_RAD(1.0f) / 30.0f;
    if (wheelAngleB >= DEG_TO_RAD(360.0f)) {
        wheelAngleB -= DEG_TO_RAD(360.0f);
    }
    HSD_JObjSetRotationY(wheelA, wheelAngleA);
    HSD_JObjSetRotationY(wheelB, wheelAngleB);
    if (frame < 192.0f || frame > 230.0f) {
        HSD_JObjSetFlagsAll(flash, JOBJ_HIDDEN);
    } else {
        HSD_JObjClearFlagsAll(flash, JOBJ_HIDDEN);
        s = Saturate<float>((frame - 192.0f) / 3.0f, 0.0f, 1.0f);
        HSD_JObjSetScaleX(flash, 0.5f * s + 0.5f);
        HSD_JObjSetScaleZ(flash, 0.5f * s + 0.5f);
        if (frame < 198.0f) {
            HSD_JObjSetScaleY(flash,
                              8.0f * Saturate<float>((frame - 192.0f) / 6.0f, 0.0f, 1.0f) + 1.0f);
        } else {
            HSD_JObjSetScaleY(flash,
                              9.0f - 8.8f * Saturate<float>((frame - 198.0f) / 32.0f, 0.0f, 1.0f));
        }
    }
}

/* One frame of the Bowser challenge. Before the start the fog sound plays.
 * The kart stays in front of Bowser in one of five lanes: left and right on
 * the menu input hop it to the next lane, and an input pattern the command
 * detector (cmd) picks up makes it jump. A black shell drops in by the kart,
 * is picked up, and the item button throws it at the lane's target; a shell
 * that reaches one of the four castle pieces knocks it off, with Bowser
 * recoiling to that side and a burst of particles. Bowser's fireball takes
 * a held shell away (when the course says so) and puts the kart under the
 * fireball hit (ITEM_FIRE_BALL_M) for 60 frames. The lava scrolls and the
 * sky turns. Knocking off all four pieces or running out of time ends it:
 * coins by the pieces knocked off, the result overlay, and the defeat demo
 * after a win. Returns TransitionToResult() once the overlay is done, else
 * FLOWJUMP_STAY. */
int clCGameKP::Update() { /* 0x8012C538 size:0x2164 */
    ItemEffectBus *bus;
    BlackShell *ss;
    Vec pos;
    Vec side;
    Vec fwd;
    Vec eye;
    Vec at;
    Vec shellPos;
    Vec coinPos;
    float stepMtx[3][4];
    float spawnMtx[3][4];
    float steer;
    float accel;
    float brake;
    float steer2;
    unsigned char busy;
    unsigned char hitFlame;
    int hit;
    int debrisCount;
    int coins;
    CoinTable *divisor;
    int dir;
    KoopaFireball *fb;
    clCGameKP *me = this; /* the kart matrix is reached through a copy of
                           * this, which keeps its address from being
                           * computed once for the whole function */

    if (!active) {
        active = 1;
    }
    if (!IsRaceStarted()) {
        if (startSePlaying == 0) {
            SoundMgr_Play(SE_KP_FOG);
            startSePlaying = 1;
        }
    } else if (startSePlaying == 1) {
        ClSound_FadeOut(SE_KP_FOG, 1);
        startSePlaying = 0;
    }
    teSingleton<clMenuInput>::GetInstance()->ProcessInput();
    GetRaceContextPtr()->PerFrameUpdate();
    clInputInterface *pad = GetInputManager()->GetPlayer(0);
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 370.0f;

    if (demoMode == 0) {
        steer = pad->GetSteering();
        bus = driver->itemBus;
        bus->SnapshotAndFullReset();
        if (IsRaceStarted()) {
            busy = 0;
            if (jumpT >= 0.0f || hitT >= 0.0f || lane != laneTarget) {
                busy = 1;
            }
            brake = pad->GetBrake();
            accel = pad->GetAccelerator();
            steer2 = pad->GetSteering();
            cmd->PushSample(0, QuantizeInput(steer2), QuantizeInput(accel), QuantizeInput(brake));
            cmd->TickAndDetectAndClear();
            blackShell->Update();

            struct ShellUpdate {
                BlackShell *active;
                int particleKind;
            } shell;
            shell.active = blackShell;
            switch (shell.active->state) {
            case BlackShell::SHELL_NONE:
                if (shellWait > 0) {
                    shellWait--;
                } else if (shell.active->state == BlackShell::SHELL_NONE) {
                    shell.active->state = BlackShell::SHELL_DROPPING;
                    shell.active->t = 0.0f;
                    shell.active->alpha = 1.0f;
                    PSMTXRotRad(shell.active->mtx, 'Y', MTXDegToRad(-90.0f));
                    PSMTXScale(spawnMtx, 0.8f, 0.8f, 0.8f);
                    PSMTXConcat(shell.active->mtx, spawnMtx, shell.active->mtx);
                    shell.active->mtx[0][3] = s_shellStart.x;
                    shell.active->mtx[1][3] = 50.0f + s_shellStart.y;
                    shell.active->mtx[2][3] = s_shellStart.z;
                }
                break;
            case BlackShell::SHELL_DROPPING:
                if (shell.active->mtx[1][3] < 12.0f + kartMtx[1][3]) {
                    if (shell.active->state == BlackShell::SHELL_DROPPING) {
                        shell.active->state = BlackShell::SHELL_LANDED;
                        shell.active->t = 0.0f;
                        shell.active->alpha = 0.0f;
                    }
                }
                break;
            case BlackShell::SHELL_LANDED:
                if (playerKart->AnimHoldShell()) {
                    blackShell->Arm(s_laneTargets + laneTarget * 3);
                    shellWait = course->shellWait;
                    SetRumbleOutput(0, 1);
                    SetRumbleOutput(1, 1);
                }
                break;
            case BlackShell::SHELL_HELD:
                if (!busy) {
                    if (shell.active->IsReady() && Input_IsItemButtonPressed(pad->GetPressed(INPUT_ANY_BUT_CANCEL)) &&
                        playerKart->AnimThrowShell()) {
                        SetRumbleOutput(0, 0);
                        SetRumbleOutput(1, 0);
                        SetRumbleMode(0, RUMBLE_FLICKER, 0x1E);
                        SoundMgr_PlaySE(SE_ITEM_ATTACK);
                        blackShell->Launch();
                        busy = 1;
                    }
                }
                break;
            case BlackShell::SHELL_ROLLING:
                Mtx_GetTranslation(&shellPos, shell.active->mtx);
                hit = debris->TriggerNear(&shellPos, 5.0f);
                if (hit >= 0) {
                    blackShell->EndFlight();
                    if (hit == 0 || hit == 3) {
                        koopa->reqState = BossKoopa::KOOPA_DAMAGE_L;
                    }
                    if (hit == 1 || hit == 2) {
                        koopa->reqState = BossKoopa::KOOPA_DAMAGE_R;
                    }
                    audio->PlayVoice(CHARAVOICE_HIT_RIVAL);
                    playerKart->AnimShellHit();
                    if (debris->CountActive() < 4) {
                        DebugPrintf("Hit No = %d\n", hit);
                        shell.particleKind = CoinHitIsNear(hit);
                        particles->Spawn(shell.particleKind, shellPos, 30.0f);
                        particles->Spawn(shell.particleKind, shellPos, 0.0f);
                        particles->Spawn(shell.particleKind, shellPos, -30.0f);
                    }
                }
                break;
            }

            if (!busy && cmd->GetDetectedFlag()) {
                jumpT = 0.0f;
                visual->SuppressTireEffect();
                audio->PlaySE(SE_JUMP);
                playerKart->AnimJump();
                busy = 1;
            }
            if (!busy) {
                clMenuInput *const laneInput = teSingleton<clMenuInput>::ms_instance;
                if (SINGLETON_INSTANCE(laneInput) != 0) {
                    dir = SINGLETON_INSTANCE(laneInput)->dir;
                    if (dir == 1) {
                        if (lane < 4) {
                            laneTarget = lane + 1;
                            laneT = 0.0f;
                        }
                    } else if (dir == -1) {
                        if (lane > 0) {
                            laneTarget = lane - 1;
                            laneT = 0.0f;
                        }
                    }
                    if (lane != laneTarget) {
                        blackShell->UpdateAim(s_laneTargets + laneTarget * 3);
                        visual->SuppressTireEffect();
                        audio->PlaySE(SE_JUMP);
                        playerKart->AnimJump();
                    }
                }
            }
        }

        if (jumpT >= 0.0f && demoMode == 0) {
            jumpT += 1.0f;
            if (jumpT < 30.0f) {
                pos.y += 10.0f * LUT_Sin12Bit(6.0f * jumpT);
            }
            if (30.0f == jumpT) {
                visual->ResumeTireEffect(0.5f);
                audio->PlaySE(SE_LAND);
            } else if (jumpT > 35.0f) {
                jumpT = -1.0f;
            }
        }
        if (lane != laneTarget) {
            laneT += 1.0f;
            if (laneT < 15.0f) {
                yaw = s_laneYaw[lane] + laneT * (s_laneYaw[laneTarget] - s_laneYaw[lane]) / 15.0f;
                pos.y += 5.0f * LUT_Sin12Bit(12.0f * laneT);
            } else {
                yaw = s_laneYaw[laneTarget];
            }
            if (15.0f == laneT) {
                visual->ResumeTireEffect(0.2f);
                audio->PlaySE(SE_LAND);
            } else if (laneT > 20.0f) {
                lane = laneTarget;
            }
        }

        PSMTXScale(me->kartMtx, 1.0f, 1.0f, 1.0f);
        PSMTXRotRad(stepMtx, 'Y', MTXDegToRad((180.0f + yaw)));
        PSMTXConcat(stepMtx, me->kartMtx, me->kartMtx);
        PSMTXTrans(stepMtx, pos.x, pos.y, pos.z);
        PSMTXConcat(stepMtx, me->kartMtx, me->kartMtx);

        koopa->UpdateAnim();
        fb = koopa->fireball;
        hitFlame = fb->HitsPlayer(pos);
        if (hitFlame) {
            ss = blackShell;
            if (ss->state == BlackShell::SHELL_HELD && course->loseShellOnHit) {
                SetRumbleOutput(0, 0);
                SetRumbleOutput(1, 0);
                ss = blackShell;
                if (ss->state == BlackShell::SHELL_HELD) {
                    ss->state = BlackShell::SHELL_DROPPED;
                    ss->t = 0.0f;
                    ss->effect->Reset();
                }
                playerKart->AnimDropShell();
            }
            ss = blackShell;
            if (ss->IsFlying()) {
                ss->EndFlight();
            }
            driver->itemBus->ApplyItemEventSet(ITEM_FIRE_BALL_M, 1);
            visual->SetSecondaryItemVisual(ITEM_FIRE_BALL_M, 1);
            audio->PlayVoice(CHARAVOICE_TROUBLE);
            playerKart->AnimFireballHit();
            this->hitT = 0.0f;
        }
        if (this->hitT >= 0.0f) {
            float hitT = this->hitT;
            hitT += 1.0f;
            this->hitT = hitT;
            if (hitT > 60.0f) {
                driver->itemBus->ApplyItemEventClear(ITEM_FIRE_BALL_M);
                visual->ClearItemVisual(ITEM_FIRE_BALL_M);
                this->hitT = -1.0f;
            }
        }
        driver->ItemStateMachine_Timed(0, 0.0f, 0.0f);
        visual->Tick(GetDisplayBufferIndex());
        audio->Update();
        playerKart->Update(-steer);
        driver->itemBus->TickStruckFrames();

        at.x = eye.x = 0.0f;
        at.y = eye.y = 0.0f;
        at.z = eye.z = 370.0f;
        Mtx_GetAxisY(&side, kartMtx);
        Mtx_GetAxisZ(&fwd, kartMtx);
        PSVECNormalize(&side, &side);
        PSVECNormalize(&fwd, &fwd);
        eye.x -= 40.0f * fwd.x;
        eye.y -= 40.0f * fwd.y;
        eye.z -= 40.0f * fwd.z;
        eye.y += 23.0f;
        at.y += 17.3f;
        scene->SetEyePosition(&eye);
        scene->SetInterest(&at);
    } else if (defeated == 0) {
        PSMTXScale(me->kartMtx, 1.0f, 1.0f, 1.0f);
        PSMTXRotRad(stepMtx, 'Y', MTXDegToRad(180.0f));
        PSMTXConcat(stepMtx, me->kartMtx, me->kartMtx);
        PSMTXTrans(stepMtx, pos.x, pos.y, pos.z);
        PSMTXConcat(stepMtx, me->kartMtx, me->kartMtx);
        driver->ItemStateMachine_Timed(0, 0.0f, 0.0f);
        visual->Tick(GetDisplayBufferIndex());
        playerKart->Update(0.0f);
        goalCam->Update(scene, kartMtx);
    }

    ClSound_UpdateListenerFromCourseCamera();
    lakitu->UpdateCountdown();
    env->UpdateAndCullZones_Timed();
    particles->Update();
    debris->Update();
    demoVfx->Update();
    JObjTree_TranslateTObjs(lavaJointA, 0.0f, 0.002f);
    JObjTree_TranslateTObjs(lavaJointB, 0.0f, -0.002f);
    JObjTree_TranslateTObjs(lavaJointC, 0.0f, -0.002f);
    skydomeAngle += DEG_TO_RAD(1.0f) / 20.0f;
    if (skydomeAngle >= DEG_TO_RAD(360.0f)) {
        skydomeAngle -= DEG_TO_RAD(360.0f);
    }
    skycloudAngle += DEG_TO_RAD(1.0f) / 30.0f;
    if (skycloudAngle >= DEG_TO_RAD(360.0f)) {
        skycloudAngle -= DEG_TO_RAD(360.0f);
    }
    HSD_JObjSetRotationY(skydome, skydomeAngle);
    HSD_JObjSetRotationY(skycloud, skycloudAngle);

    if (IsRaceStarted() && demoMode == 0) {
        if (debris->AllActive()) {
            demoMode = 1;
            defeated = 1;
            SetRumbleOutput(0, 0);
            SetRumbleOutput(1, 0);
        } else if (g_raceTimeRemaining >= 0.0f) {
            g_raceTimeRemaining -= 1.0f / 60.0f;
            if (g_raceTimeRemaining < 0.0f) {
                g_raceTimeRemaining = 0.0f;
                demoMode = 1;
                SetRumbleOutput(0, 0);
                SetRumbleOutput(1, 0);
            }
        }
    }
    hud->SetTimeLeft(g_raceTimeRemaining);
    hud->FrameUpdate();
    teSingleton<clScreenEffect>::GetInstance()->Tick();

    if (demoMode != 0) {
        if (demoFrame == 0) {
            coins = 0;
            debrisCount = debris->CountActive();
            divisor = MiniGame_GetCoinTable();
            if (divisor != 0) {
                if (debrisCount > 0 && debrisCount <= 4) {
                    coins = divisor->byCount[debrisCount - 1];
                } else {
                    coins = 0;
                }
                SetChallengeCoins(coins);
            }
            if (defeated) {
                koopa->reqState = BossKoopa::KOOPA_STOPPED;
                if (SoundMgr_IsActive(SE_KOOPA_FLAME) == 1) {
                    SoundMgr_Stop(SE_KOOPA_FLAME);
                }
                hud->ShowChallengeResult(1, CalcResultText(1, 0), debris->CountActive());
                SetCourseScene3D(defeatDemo->scene);
                g_raceEnded = 1;
                g_lakituStartAnimDone = 0;
            } else {
                koopa->reqState = BossKoopa::KOOPA_STOPPED;
                if (SoundMgr_IsActive(SE_KOOPA_FLAME) == 1) {
                    SoundMgr_Stop(SE_KOOPA_FLAME);
                }
                playerKart->StartPose();
                hud->ShowChallengeResult(0, CalcResultText(0, 0), debris->CountActive());
                scene->SetMode(CAMERA_ORBIT);
                RaceSound_OnFinish(0);
                g_lakituStartAnimDone = 0;
            }
            SaveResult(coins, defeated);
        } else if (defeated) {
            defeatDemo->Update();
        }
        demoFrame++;
        if (demoFrame == 200 && defeated == 1) {
            defeatDemo->scene->GetInterest(&coinPos);
            particles->Spawn(2, coinPos, 10.0f);
            particles->Spawn(2, coinPos, 25.0f);
            particles->Spawn(2, coinPos, 50.0f);
            particles->Spawn(2, coinPos, -10.0f);
            particles->Spawn(2, coinPos, -25.0f);
            particles->Spawn(2, coinPos, -50.0f);
        }
        if (hud->ResultOverlayDone()) {
            return TransitionToResult();
        }
    } else {
        scene->GetEyePosition(&eye);
        scene->GetInterest(&at);
        ItemObjectManager_Update();
        VfxSlotMgr_Update(eye, at);
    }
    if (g_raceSound != 0) {
        g_raceSound->Update();
    }
    RumbleUpdate();
    return FLOWJUMP_STAY;
}

static inline void FlushWithEffects() {
    DrawManager_FlushFrame();
    teSingleton<clScreenEffect>::GetInstance()->RenderPass(SCREENFX_IRIS);
    teSingleton<clScreenEffect>::GetInstance()->RenderPass(SCREENFX_SHAKE);
}

/* The race, the defeat demo after a win, or the course with the kart
 * after a loss, then the HUD and the fade. */
void clCGameKP::Draw() { /* 0x8012C2CC size:0x26C */
    DefeatDemo *demo;

    if (active == 0) {
        return;
    }
    if (demoMode == 0) {
        DrawRace();
    } else if (defeated != 0) {
        if (defeatDemo->scene->Ready() == 1) {
            teSingleton<clDrawManager>::GetInstance()->ResetBuckets();
            SceneLights_SelectNearest();
            defeatDemo->scene->DebugFlush();
            SceneFog_Apply();
            demo = defeatDemo;
            demo->body->RenderJObjTree(7);
            demo->hand->RenderJObjTree(7);
            demo->effect->RenderJObjTree(7);
            demoVfx->Draw();
            particles->Draw();
            FlushWithEffects();
            defeatDemo->scene->Render();
        }
    } else {
        if (scene->Ready() == 1) {
            teSingleton<clDrawManager>::GetInstance()->ResetBuckets();
            Scene_DrawTransparentAndFog(&scene);
            playerKart->Draw();
            lakitu->RenderJObjIfWithinRange();
            env->RenderObjects_Timed();
            env->RenderSubsystemPass2_Timed();
            demoVfx->Draw();
            FlushWithEffects();
            scene->Render();
        }
    }
    hud->DrawMasked(g_hudPartMask16);
    hud->DrawAll();
    teSingleton<clScreenEffect>::GetInstance()->RenderPass(SCREENFX_FADE);
    HSD_StateInvalidate(HSD_STATE_EVERY_GROUP);
}

/* The race scene: course, kart, Lakitu, castle pieces, particles, the
 * black shell, items, Bowser and the effects, then the iris and shake. */
void clCGameKP::DrawRace() { /* 0x8012BF5C size:0x370 */
    if (scene->Ready() == 1) {
        teSingleton<clDrawManager>::GetInstance()->ResetBuckets();
        Scene_DrawTransparentAndFog(&scene);
        visual->DispatchEffectRenderByState();
        playerKart->Draw();
        visual->EndRenderOverride();
        lakitu->RenderJObjIfWithinRange();
        env->RenderObjects_Timed();
        debris->Draw();
        env->RenderSubsystemPass2_Timed();
        particles->Draw();
        blackShell->Draw();
        ItemObjectManager_Render();
        koopa->Draw();
        DrawEffect_TickAndCull();
        demoVfx->Draw();
        DrawManager_FlushFrame();
        env->RenderSubsystemPass4_Timed();
        teSingleton<clScreenEffect>::GetInstance()->RenderPass(SCREENFX_IRIS);
        teSingleton<clScreenEffect>::GetInstance()->RenderPass(SCREENFX_SHAKE);
        scene->Render();
    }
}

/* ASSUMED: not in the target. A function read after clCGameKP::DrawRace and
 * dropped by the linker. The target generates the coins' Draw before
 * DrawRace although DrawRace is the first function of this file's text, and
 * this file's text section is opened before the coin header's: so a function
 * of this file was generated first and named the coins' Draw, and it is not
 * in the image. Only that much is known; the body is the defeat scene's draw
 * as Draw() has it. */
void clCGameKP::DrawDefeat() {
    if (defeatDemo->scene->Ready() == 1) {
        teSingleton<clDrawManager>::GetInstance()->ResetBuckets();
        SceneLights_SelectNearest();
        defeatDemo->scene->DebugFlush();
        SceneFog_Apply();
        demoVfx->Draw();
        particles->Draw();
        DrawManager_FlushFrame();
        defeatDemo->scene->Render();
    }
}
