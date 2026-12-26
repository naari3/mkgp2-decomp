/* Constructs the menu input (game/types/clMenuInput.h), which an earlier header already declares. */
#define CLMENUINPUT_CONSTRUCTED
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
#include "game/mapeffect/WeatherSystem.h"
#include "game/GameIds.h"
#include "game/miyazakishare/DListUtil.h"
#include "game/Rumble.h"
#include "game/types/CastleDebris.h"
#include "game/clsound/ClSound.h"
#include "game/types/text_word.h"
#include "game/HudPartMask.h"
#include "game/types/ZoneVolume.h"
#include "game/speed_curves.h"
#include "game/types/LakituStart.h"
#include "game/types/ChallengeGoalCamera.h"

/* Assertion strings used by the JObj helpers. */
/*
 * 0x8012BF5C..0x801313D0: coin game, boss Koopa, shells and coin particles.
 */

#include "game/singleton.h"

#include "game/types/clItemBoxManager.h"
struct CoinVObj {
    virtual ~CoinVObj();
    virtual unsigned char Begin();
    virtual void Draw();
};

#include "game/types/GXChannel.h"

extern "C" {
#include "game/CourseEnvironment.h"
#include "game/DrawEffectPoolFns.h"
#include "game/clGame.h"
#include "sysdolphin/baselib/jobj.h"
#include "game/KartItemRender.h"
#include "game/types/mtx_fns.h"
#include "game/TransitionEffect.h"
#include "game/TransparentDraw.h"
#include "game/clDrawManager.h"
#include "game/SceneFog.h"
extern float g_koopaFlameOuterScale;
extern float g_koopaFlameOuterAlpha;
extern float g_koopaFlameInnerScale;
extern float g_koopaFlameInnerAlpha;
#include "game/types/clScreenEffect.h"
#include "game/types/clDrawManager.h"
#include "sysdolphin/baselib/state.h"
#include "game/ChallengeGoalCamera.h"
#include "game/LUT_Trig.h"
#include "game/Debug.h"
struct InputManager;
#include "game/cmd.h"
#include "game/InputMgr.h"
#include "game/SpriteGroupCreate.h"
#include "game/RaceContext.h"
#include "game/LakituStart.h"
#include "game/MiniGame.h"
#include "game/CObjLineBuffer.h"
#include "game/KartItem.h"
#include "game/types/KartPreview.h"
#include "game/CoinMilage.h"
#include "game/KartAudioChannel.h"
extern void VfxSlotMgr_Update(Vec3 *, Vec3 *); /* on this unit's Vec3; DrawEffectPool.c takes Vec * */
#include "sysdolphin/baselib/debug.h"
#include "game/MenuInput.h"
extern float g_raceTimeRemaining;
struct WeatherSystem; extern WeatherSystem *g_weatherSystem;

extern float Saturate_Double(float, float, float); /* with StrPcbDevice.h in place of this copy the unit does not build the same */
extern float g_koopaFlameScaleMin;
extern float g_koopaFlameScaleRange;
extern float g_koopaFlameVelScale;
extern float g_koopaFlameGrowMin;
extern float g_koopaFlameGrowRange;
int g_koopaFireballCooldown;
#include "game/ZoneList.h"
#include "game/SceneDrawList.h"
#include "game/BootDispatcher.h"
#include "game/clRom.h"
#include "game/MemoryManager_Alloc.h"
#include "game/PreloadEffectResources.h"
#include "sound/SoundChannels.h"
#include "game/clItemBoxManager.h"
void StrPcb_ForceRun_Neutral(void *pcb); /* with StrPcbDevice.h in place of this copy the unit does not build the same */
/* The steering wheel force board, StrPcb (game/StrPcbLifetimePrivate.h);
 * this unit reads only its gain. */
struct CoinStrPcb {
    unsigned char pad0[0x48];
    float gain;  /* StrPcb::gain: wheel force factor, ramps to 1 after a reset */
};
extern struct CoinStrPcb *StrPcb_GetInstance(void);
extern void StrPcb_ResetCommands_Neutral(struct CoinStrPcb *, int);
#include "game/clMenuInput.h"
extern unsigned long OSGetTick(void); /* SDK; dolphin headers need MSL C */
extern float g_koopaFireballAngleOther;
extern float g_koopaFireballAngleKoopa;
extern void StrPcb_ResetCommands_Zero(struct CoinStrPcb *, int);
extern int abs(int);
#include "game/CoinInputConst.h"
struct clCGameKP;
struct DefeatDemo;
struct BossKoopa;
struct KoopaFireball;
struct CoinShell;
void Shell_UpdateState(CoinShell *self);
class clMenuInput;
void CGameCoin_ProcessInput(clMenuInput *s); /* types/CoinInput.h defines it inline; this unit calls it out of line */

}

#include "game/types/HSD_JObj.h"

#include "game/types/clNormal3D.h"

/* The scene classes under their real names. clACamera's destructor is
 * inline, so this unit emits a weak copy of its table (the linker keeps
 * clCGameDemoWC/Dtor.cpp's and drops this one), which leaves the names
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
    Vec3 vel;
    Vec3 pos;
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
    Vec3 dir;
    KoopaFlame flames[64];

    KoopaFireball(const char *modelPath) {
        int i;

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
        for (i = 0; i < 64; i++) {
            flames[i].life = -1.0f;
        }
        model = new clNormal3D(modelPath, 1);
    }
    ~KoopaFireball() { delete model; }
    void Draw();
    unsigned char HitsPlayer(const Vec3 &pos);
    void SetActive(unsigned char on);
    float Rand64();
    float Rand48();
    void Update();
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
    float Rand64();
    float Rand48();
    void UpdateAnim();
};

/* The shell Koopa throws: its homing target effect, model, flight state and
 * the zone it must stay in. */
struct EffectHandle;
struct CoinShell {
    /* state: what the shell is doing. It drops in from above, lands by the
     * kart, is picked up (fading in while Koopa's rival aims it), rolls when
     * thrown, and fades out after a hit or off the ground; a fireball hit
     * while held drops it. */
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
    Vec3 aim;
    Vec3 vel;
    float speed;
    CoinShell(HSD_JObj *target, float spd);
    ~CoinShell();
    void Aim(const float *target);
    void Arm(const float *target);
    void Draw();
    void EndFlight();
    unsigned char IsFlying();
    unsigned char IsReady();
    void Launch();
    void LaunchFromJoint();
    void UpdateAim(const float *target);
};

inline void CoinShell::Draw() {
    if (this->state == CoinShell::SHELL_NONE) {
        return;
    }
    if (this->alpha <= 0.0f) {
        return;
    }
    this->model->SetAnimBinding(this->mtx, 0);
    Object_DriveAnimMatrix(this->model);
    Object_SetColorAlphaOnly(this->model, this->alpha, 0);
    Object_RenderJObjTree(this->model, 7);
    this->effect->Draw();
}

inline void KoopaFireball::Draw() {
    float (*proj)[4];
    int i;
    float scale;
    float alpha;
    float m[3][4];
    float rot[3][4];

    if (this->jobj == 0) {
        return;
    }
    proj = CObj_GetProjMatrix_Cached(GetCourseScene3D());
    GXChannel channel(Archive_GetRootJObj(this->model), HSD_JObjGetDObj(Archive_GetRootJObj(this->model)), 0x40000000, 1);
    for (i = 0; i < 64; i++) {
        if (this->flames[i].life < 0.0f) {
            continue;
        }
        scale = this->flames[i].scale * g_koopaFlameOuterScale;
        alpha = this->flames[i].alpha * g_koopaFlameOuterAlpha;
        PSMTXScale(m, scale, scale, 1.0f);
        PSMTXConcat(m, proj, m);
        PSMTXRotRad(rot, 'X', -0.7853982f);
        PSMTXConcat(m, rot, m);
        m[0][3] = this->flames[i].pos.x;
        m[1][3] = this->flames[i].pos.y;
        m[2][3] = this->flames[i].pos.z;
        Object_SetColorAlphaOnly(this->model, alpha, 0);
        channel.PushTransform(m);
        scale = this->flames[i].scale * g_koopaFlameInnerScale;
        alpha = this->flames[i].alpha * g_koopaFlameInnerAlpha;
        if (this->flames[i].life < 10.0f) {
            alpha *= 0.1f * this->flames[i].life;
        }
        PSMTXScale(m, scale, scale, 1.0f);
        PSMTXConcat(m, proj, m);
        m[0][3] = this->flames[i].pos.x;
        m[1][3] = this->flames[i].pos.y;
        m[2][3] = this->flames[i].pos.z;
        Object_SetColorAlphaOnly(this->model, alpha, 0);
        channel.PushTransform(m);
    }
}

inline void BossKoopa::Draw() {
    if (this->state >= 4) {
        return;
    }
    Object_RenderJObjTree(this->anims[this->state], 7);
    this->fireball->Draw();
}

#include "game/types/ShotVec.h"
inline void ShotVec::Zero() { x = y = z = 0.0f; }

#define CGAMECOIN_ZERO 0.0f
#define CGAMECOIN_KP
#include "game/CGameCoin.hpp"

/* The coin game classes (RTTI names "clCGameKP", "clCGame", "clJobRunner",
 * "clCGameKPCoin", "clCGameCoinBase"). */
#include "game/types/clJobRunner.h"
struct InputCmd; struct TornadoEffect;
struct LakituStart; struct CourseEnvironment; struct ChallengeGoalCamera;
struct HudManager; struct CastleDebris; struct DemoVfx; struct KPCourseData; struct clCGameKPCoin;
struct KartAudioChannel;
#include "game/types/KartDriver.h"
#include "game/types/clCGame.h"
/* Koopa coin challenge (MiniGame). The destructor is declared first, so it
 * is the key function: see the note at its definition. */
/* The coins shot out of a hit (seven trail points each). */

#include "game/types/clCGameKP.h"

/* .rodata starts with sSpeedCurves (game/speed_curves.h); nothing in the target reads the seven floats after it. */
extern "C" const float clCGameKP_rodata_80356B2C[7] = { 0.0f, 0.0f, 0.0f, 60.0f, 200.0f, 70.0f, 70.0f };
static const ZoneSrc s_shellPathData = {
    { { -78.0f, 0.0f, -198.0f }, { 54.0f, 0.0f, -198.0f }, { 305.0f, 0.0f, 325.0f }, { -267.0f, 0.0f, 318.0f } },
    4, 0.0f, 0.0f,
};
static const float s_shellStart[3] = { 0.0f, 0.0f, 365.0f };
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

#include "game/JObjInline.h"

static inline void CoinScene3D_SetAnimFrame(clACamera *scene, float frame) {
    if (scene->frame < 0.0f || frame < 0.0f) {
        return;
    }
    scene->restart = 1;
    scene->frame = frame;
}

static inline void CoinScene3D_UpdateAnim(clACamera *scene) {
    if (scene->speed == -1.0f) {
        return;
    }
    if (scene->restart) {
        scene->restart = 0;
    } else {
        scene->frame += scene->speed;
    }
    HSD_CObjReqAnim(scene->cobj, scene->frame);
    HSD_CObjAnim(scene->cobj);
}

#include "game/types/CoinInput.h"

static inline float (*CoinJObj_GetMtxPtr(HSD_JObj *jobj))[4] {
    HSD_JObjSetupMatrix(jobj);
    return jobj->mtx;
}

static inline void Shell_AttachToJoint(CoinShell *self) {
    float (*jm)[4];
    float m[3][4];

    if (self->joint != 0) {
        jm = CoinJObj_GetMtxPtr(self->joint);
        PSMTXCopy(jm, self->mtx);
        PSMTXRotRad(m, 'Z', -1.5707964f);
        PSMTXConcat(self->mtx, m, self->mtx);
        PSMTXScale(m, 1.0f, 1.0f, 1.0f);
        PSMTXConcat(self->mtx, m, self->mtx);
        self->mtx[0][3] = 2.5f * self->mtx[0][1] + jm[0][3];
        self->mtx[1][3] = 2.5f * self->mtx[1][1] + jm[1][3];
        self->mtx[2][3] = 2.5f * self->mtx[2][1] + jm[2][3];
    }
}

/* Coin game update and its inline helpers. */
#include "game/types/clInputInterface.h"

static inline void CoinShot_Spawn(clCGameCoinBase *pm, int kind, const Vec3 &pos, float angle) {
    int idx;

    if (!IsCardValid()) {
        return;
    }
    DebugPrintf("Start to KPCoin. Coin kind is %d.  %s - %d\n", kind, "CGameCoin.hpp", 0x1F2);
    if (SoundMgr_IsActive(0xAB) == 1) {
        SoundMgr_Stop(0xAB);
    }
    SoundMgr_PlaySE(0xAB);
    idx = 0;
    for (int i = 0; i < 6; i++) {
        if (pm->shots[i].active == 0) {
            idx = i;
            break;
        }
    }
    pm->shots[idx].active = 1;
    pm->shots[idx].timer = 0;
    pm->shots[idx].alpha = 0.0f;
    pm->shots[idx].rot = 0.0f;
    pm->shots[idx].pos.x = pos.x;
    pm->shots[idx].pos.y = pos.y;
    pm->shots[idx].pos.z = pos.z;
    pm->shots[idx].vel.x = 3.0f * Cosf_LUT_Wrap(angle);
    pm->shots[idx].vel.y = 3.0f;
    pm->shots[idx].vel.z = 3.0f * Sinf_LUT_Wrap(angle);
    switch (kind) {
    case 0:
        pm->shots[idx].vel.x *= 0.9f;
        pm->shots[idx].vel.z *= 0.9f;
        break;
    case 1:
        pm->shots[idx].vel.x *= 1.45f;
        pm->shots[idx].vel.z *= 1.45f;
        pm->shots[idx].vel.y *= 0.73f;
        break;
    case 2:
        pm->shots[idx].vel.x *= 0.9f;
        pm->shots[idx].vel.z *= 0.9f;
        pm->shots[idx].vel.y *= 1.4f;
        pm->trailCount = 10;
        break;
    }
}

inline unsigned char CoinShell::IsReady() {
    if (this->state == CoinShell::SHELL_HELD && this->t >= 60.0f) return 1;
    return 0;
}

inline unsigned char CoinShell::IsFlying() {
    if (this->state == CoinShell::SHELL_ROLLING) return 1;
    return 0;
}

static inline int CoinHitIsNear(int hit) {
    unsigned char near = 1;
    if (!(hit == 0 || hit == 1)) near = 0;
    return near != 0;
}

/* Copy the SDK vector as an aggregate, preserving its component bits. */
#pragma cplusplus off
#include "game/types/c_region.h"
C_REGION_BEGIN
static inline void CoinVec_Copy(Vec3 *dst, const Vec3 *src) {
    *dst = *src;
}
C_REGION_END
#pragma cplusplus on
#include "game/HomingMarker.h"

inline void CoinShell::Aim(const float *target) {
    this->aim.x = target[0];
    this->aim.y = target[1];
    this->aim.z = target[2];
    this->effect->SetPosition(&this->aim);
}

inline void CoinShell::UpdateAim(const float *target) {
    if (this->state == CoinShell::SHELL_HELD) Aim(target);
}

inline void CoinShell::Arm(const float *target) {
    if (this->state == CoinShell::SHELL_LANDED) {
        Aim(target);
        this->effect->Arm();
        this->state = CoinShell::SHELL_HELD;
        this->t = 0.0f;
        this->alpha = 0.0f;
        Shell_AttachToJoint(this);
    }
}

inline unsigned char KoopaFireball::HitsPlayer(const Vec3 &pos) {
    Vec3 d;
    float dy;
    for (int i = 0; i < 64; i++) {
        if (this->flames[i].life < 0.0f) continue;
        Vec3_Subtract((Vec3 *)&pos, &this->flames[i].pos, &d);
        d.y = 0.0f;
        if (!(PSVECSquareMag(&d) < 400.0f)) continue;
        dy = pos.y - d.y;
        if (dy < 0.0f) dy = -dy;
        if (dy < 5.0f) return 1;
    }
    return 0;
}

inline void CoinShell::EndFlight() {
    if (this->state == CoinShell::SHELL_ROLLING) {
        this->state = CoinShell::SHELL_FADING;
        this->t = 0.0f;
        this->alpha = 1.0f;
        SoundMgr_PlaySE(0xC9);
    }
}

inline void CoinShell::LaunchFromJoint() {
    float m[3][4];
    HSD_JObj *j = this->joint;
    if (j != 0) {
        HSD_JObjSetupMatrix(j);
        PSMTXRotRad(this->mtx, 'Y', 3.1415927f);
        PSMTXScale(m, 1.0f, 1.0f, 1.0f);
        PSMTXConcat(this->mtx, m, this->mtx);
        this->mtx[0][3] = 2.5f * this->mtx[0][1] + j->mtx[0][3];
        this->mtx[1][3] = 2.5f * this->mtx[1][1] + j->mtx[1][3];
        this->mtx[2][3] = 2.5f * this->mtx[2][1] + j->mtx[2][3];
        this->vel.x = this->aim.x - this->mtx[0][3];
        this->vel.y = this->aim.y - this->mtx[1][3];
        this->vel.z = this->aim.z - this->mtx[2][3];
        Vec3_Normalize(&this->vel, &this->vel);
    }
}

inline void CoinShell::Launch() {
    if (IsReady()) {
        this->effect->Reset();
        this->state = CoinShell::SHELL_ROLLING;
        this->t = 0.0f;
        this->alpha = 1.0f;
        this->landed = 0;
        LaunchFromJoint();
    }
}


inline void KoopaFireball::SetActive(unsigned char on) {
    if (this->active != on) {
        this->active = on;
        if (this->active) {
            this->cooldown = 0;
            this->first = 1;
        }
    }
}

inline float BossKoopa::Rand64() {
    if (this->waitRndIdx >= 64) {
        this->waitRndIdx = 0;
    }
    return g_randTable64[this->waitRndIdx++];
}

inline float BossKoopa::Rand48() {
    if (this->attackRndIdx >= 48) {
        this->attackRndIdx = 0;
    }
    return g_randTable48[this->attackRndIdx++];
}

inline float KoopaFireball::Rand64() {
    if (this->rnd64 >= 64) {
        this->rnd64 = 0;
    }
    return g_randTable64[this->rnd64++];
}

inline float KoopaFireball::Rand48() {
    if (this->rnd48 >= 48) {
        this->rnd48 = 0;
    }
    return g_randTable48[this->rnd48++];
}

static inline void Shell_UpdateRolling(CoinShell *self) {
    Vec3 pos;
    float m[3][4];

    self->t += 1.0f;
    pos.x = self->mtx[0][3];
    pos.y = self->mtx[1][3];
    pos.z = self->mtx[2][3];
    PSMTXScale(m, 1.0f, 1.0f, 1.0f);
    PSMTXConcat(self->mtx, m, self->mtx);
    PSMTXRotRad(m, 'Y', 0.5235988f);
    PSMTXConcat(self->mtx, m, self->mtx);
    pos.x = self->vel.x * self->speed + pos.x;
    pos.y = self->vel.y * self->speed + pos.y;
    pos.z = self->vel.z * self->speed + pos.z;
    self->mtx[0][3] = pos.x;
    self->mtx[1][3] = pos.y;
    self->mtx[2][3] = pos.z;
    if (!self->landed) {
        if (self->ground->Contains(&pos) == 1) {
            self->landed = 1;
        }
    } else if (pos.y < -110.0f || !self->ground->Contains(&pos)) {
        self->state = CoinShell::SHELL_FADING;
        self->t = 0.0f;
    }
}

#include "game/types/HsdObj.h"

inline BossKoopa::~BossKoopa() {
    int i;

    delete fireball;
    for (i = 0; i < 4; i++) {
        delete anims[i];
    }
    if (SoundMgr_IsActive(0x37) == 1) {
        SoundMgr_Stop(0x37);
    }
}

inline DefeatDemo::~DefeatDemo() {
    delete body;
    delete hand;
    delete effect;
    delete scene;
}

#include "game/types/InputState.h"
static inline InputState *input_state(void)
{
    if (g_pInputState == 0) {
        return 0;
    }
    return g_pInputState;
}
#include "game/types/clMenuInput.h"

#include "game/types/CourseEnvironment.h"
#include "game/InputCmd.h"
struct PlayerDriver : KartDriver {
    PlayerDriver(int chara, void *start) : KartDriver(GetDisplayBufferIndex(), chara, start, 0, 0, 0) {}
};
#include "game/types/TornadoEffect.h"
#include "game/types/KartAudioChannel.h"
#include "game/HudManager.h"
#include "game/types/WeatherSystem.h"
#include "game/types/EffectHandle.h"
#include "game/types/CastleDebris.h"
#include "game/types/DemoVfx.h"
#include "game/ItemEffectBus.h"
#include "game/TornadoEffect.h"
#include "game/singleton/ScreenEffect.h"
#include "game/singleton/DrawManager.h"
#include "game/QuantizeInput.h"

inline CoinShell::CoinShell(HSD_JObj *target, float spd) {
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
    model->SetFlags(0x40000000, 0);
    joint = target;
    speed = spd;
    ground = new ZoneVolume(&s_shellPathData, 1);
}

inline CoinShell::~CoinShell() {
    delete effect;
    delete model;
    delete ground;
}

#define OS_BUS_CLOCK (*(unsigned long *)0x800000F8)
#define OS_TIMER_CLOCK (OS_BUS_CLOCK / 4)
#define OSTicksToSeconds(ticks) ((ticks) / OS_TIMER_CLOCK)

/* The unit defers code generation (-inline deferred, -sym on), so the
 * functions below are written highest address first.
 *
 * ASSUMED from the order of the exception tables: the helper classes' step
 * functions and constructors (DefeatDemo, BossKoopa, KoopaFireball,
 * CoinShell) are inline (members written in their class bodies in the
 * original, probably). An inline function is generated right behind the
 * function that first names it, last named first: Update is followed by
 * DefeatDemo::Update, the coins' Update, BossKoopa::UpdateAnim (which brings
 * KoopaFireball::Update), Shell_UpdateState and CGameCoin_ProcessInput, the
 * reverse of the order Update calls them in; the constructor is followed by
 * the two helper constructors the same way. The coin class (CGameCoin.hpp)
 * and the input step (types/CoinInput.h) are inline functions of their
 * headers and get .text sections of their own behind this file's.
 *
 * The coins' Draw comes in front of clCGameKP::DrawRace in the tables: see
 * clCGameKP_DrawDefeat at the end of the file (ASSUMED, dropped by the
 * linker). No order file is needed. */
void clCGameKP::InitFields() { /* 0x80130A88 size:0xD4 */
    this->cmd = 0;
    this->driver = 0;
    this->tornado = 0;
    this->audio = 0;
    PSMTXIdentity(this->kartMtx);
    this->rival = 0;
    this->shellSet = 0;
    this->jumpT = -1.0f;
    this->hitT = -1.0f;
    this->course = 0;
    this->shellWait = 0;
    this->yaw = 0.0f;
    this->lane = 2;
    this->laneTarget = 2;
    this->lakitu = 0;
    this->env = 0;
    this->scene = 0;
    this->goalCam = 0;
    this->m60 = 0;
    this->lights = 0;
    this->hud = 0;
    this->koopa = 0;
    this->debris = 0;
    this->demoVfx = 0;
    this->defeatDemo = 0;
    this->active = 0;
    this->m7D = 0;
    this->demoMode = 0;
    this->defeated = 0;
    this->demoFrame = 0;
    this->lavaJointA = 0;
    this->lavaJointB = 0;
    this->lavaJointC = 0;
    this->skydome = 0;
    this->skycloud = 0;
    this->skydomeAngle = 0.0f;
    this->skycloudAngle = 0.0f;
}

inline BossKoopa::BossKoopa(int waitMin, int waitMax) { /* 0x8013068C size:0x3FC */

    anims[0] = 0;
    anims[1] = 0;
    anims[2] = 0;
    anims[3] = 0;
    state = KOOPA_IDLE;
    reqState = KOOPA_IDLE;
    frame = 0.0f;
    justChanged = 1;
    timer = 0.0f;
    wait = 60;
    attack = 0;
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
        fireball->jobj = ResolveJointByName(anims[1], "_2challenge_meka_koopa_flame_null_joint");
        fireball->angle = g_koopaFireballAngleKoopa;
    } else {
        anims[0] = new clNormal3D("boss_koopa_tamb.dat", 0);
        anims[1] = new clNormal3D("boss_koopa_frame.dat", 0);
        anims[2] = new clNormal3D("boss_koopa_damage_l.dat", 0);
        anims[3] = new clNormal3D("boss_koopa_damage_r.dat", 0);
        fireball->jobj = ResolveJointByName(anims[1], "_2challenge_koopa_flame_null_1_joint");
        fireball->angle = g_koopaFireballAngleOther;
    }
    clNormal3D_SetAnimLoop(anims[0], 0.0f, 0, 1.0f, 0.0f, 0.0f);
    Object_SetJObjPositionXYZ(anims[0], 0.0f, 15.0f, 40.0f);
    clNormal3D_SetAnimLoop(anims[1], 0.0f, 0, 1.0f, 0.0f, 0.0f);
    Object_SetJObjPositionXYZ(anims[1], 0.0f, 15.0f, 40.0f);
    clNormal3D_SetAnimLoop(anims[2], 0.0f, 0, 1.0f, 0.0f, 0.0f);
    Object_SetJObjPositionXYZ(anims[2], 0.0f, 15.0f, 40.0f);
    clNormal3D_SetAnimLoop(anims[3], 0.0f, 0, 1.0f, 0.0f, 0.0f);
    Object_SetJObjPositionXYZ(anims[3], 0.0f, 15.0f, 40.0f);
}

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
    clNormal3D_SetAnimLoop(body, 0.0f, 0, 1.0f, 0.0f, 0.0f);
    clNormal3D_SetAnimLoop(hand, 0.0f, 0, 1.0f, 0.0f, 0.0f);
    clNormal3D_SetAnimLoop(effect, 0.0f, 0, 1.0f, 0.0f, 0.0f);
    scene = new clACamera("challenge_demo_KP_end.dat");
    scene->Start(0.0f, 1.0f);
    spinA = ResolveJointByName(body, "KP_callenge_zyougan01_joint");
    spinB = ResolveJointByName(body, "KP_callenge_zyougan02_joint");
    spinC = ResolveJointByName(body, "KP_callenge_zyougan03_joint");
    wheelA = ResolveJointByName(body, "KP_callenge_kp01_skydome_joint");
    wheelB = ResolveJointByName(body, "KP_callenge_kp03_skycloud_joint");
    flash = ResolveJointByName(effect, "kpch_maguma_fluid_parts_chmf_in_joint");
}

#include "game/RaceGameSetup.h"

#include "game/SceneDrawInline.h"

clCGameKP::clCGameKP() {
    float x, y, z;

    InitFields();
    RaceGame_InitManagers();
    env = new CourseEnvironment;
    m60 = 0;
    lights = 0;
    g_raceCamera = 0;
    ProcessSystemTick(0);
    cmd = new InputCmd(0x3C);
    RankingTable_Init(GetRaceContextPtr());
    g_pcbSlotMode = 0;
    clItemBoxManager_GetOrCreate(0);
    GetStartPosition(0, &x, &y, &z);
    driver = new PlayerDriver(g_characterId, kartMtx);
    driver->effectsEnabled = 1;
    tornado = new TornadoEffect(1, driver, 0.0f, 0.0f, g_characterId, 1, 0.0f);
    TireEffect_ResetSpin(tornado, 0.0f, 1.0f);
    TornadoEffect_SetTerrainTypes(tornado, 1, 1);
    audio = new KartAudioChannel(g_characterId, 1, 1, 0, 0);
    KartAudioChannel_ResetSEsAndSetFlag(audio, 1);
    rival = new KartPreview(g_characterId, kartMtx);
    lakitu = new LakituStart("jyugemu_start.dat", 0, 0.0f, 0.0f, 0.0f);
    scene = new clCamera(GetKartModelNameEntry(g_characterId, -1)->full);
    goalCam = new ChallengeGoalCamera;
    ProcessSystemTick(0);
    hud = new HudManager(0);
    hud->RegisterOverlay(HUD_TIMER, 0);
    hud->RegisterOverlay(HUD_UNUSED_17, 0);
    hud->RegisterOverlay(HUD_UNUSED_18, 0);
    hud->RegisterOverlay(HUD_UNUSED_14, 0);
    g_lakituStartAnimDone = 0;
    SetCourseScene3D(scene);
    g_raceEnded = 0;
    g_raceTimeRemaining = MiniGame_GetTimerValue();
    PreloadEffectResources(5);
    PreloadEffectResources(9);
    PreloadEffectResources(0xA);
    course = (KPCourseData *)MiniGame_GetCourseData();
    if (course == 0) {
        course = (KPCourseData *)&s_defaultCourse;
    }
    shellSet = new CoinShell(rival->rHandNull, course->speed);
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
    if (g_weatherSystem == 0) {
        g_weatherSystem = new WeatherSystem(1);
    }
    InitRumbleController(0);
    SetResourceLoadingFlag(1);
    if (input_state() == 0) {
        new clMenuInput;
    }
    StrPcb_ForceRun_Neutral(StrPcb_GetInstance());
    StrPcb_ResetCommands_Neutral(StrPcb_GetInstance(), 1);
    {
        InputState *in = input_state();
        in->enabled = 1;
        in->held = 0;
        in->edge = 0;
    }
}

#include "game/RaceGameTeardown.h"

clCGameKP::~clCGameKP() { /* 0x8012F8B4 size:0x3A4 */
    delete particles;
    DestroyRumbleController();
    if (g_weatherSystem != 0) {
        delete g_weatherSystem;
        g_weatherSystem = 0;
    }
    SetActiveCamera(0, 0);
    SetCourseScene3D(0);
    delete scene;
    delete lakitu;
    delete goalCam;
    SetPlayerCarObject(0);
    delete driver;
    VisualEffectHolder_Dtor(tornado, 1);
    AudioChannel_DtorWithSeStop(audio, 1);
    delete rival;
    delete cmd;
    g_raceCamera = 0;
    if (m60 != 0) {
        delete m60;
    }
    if (lights != 0) {
        ObjUnref(lights);
    }
    delete env;
    delete hud;
    delete shellSet;
    delete koopa;
    delete debris;
    delete demoVfx;
    delete defeatDemo;
    RaceGame_ReleaseManagers();
    SetResourceLoadingFlag(0);
    clRom_PurgeAll();
    delete g_drawManager;
    g_drawManager = 0;
}

extern "C" inline void Shell_UpdateState(CoinShell *self) { /* 0x8012F45C size:0x458 */
    if (self->state == CoinShell::SHELL_NONE) {
        return;
    }
    switch (self->state) {
    case CoinShell::SHELL_HELD:
        Shell_AttachToJoint(self);
        if (self->t < 60.0f) {
            self->t += 1.0f;
            self->alpha = Saturate_Double(self->t / 60.0f, 0.0f, 1.0f);
        }
        break;
    case CoinShell::SHELL_DROPPING:
        self->mtx[1][3] -= 0.2f;
        break;
    case CoinShell::SHELL_ROLLING:
        Shell_UpdateRolling(self);
        break;
    case CoinShell::SHELL_FADING:
        if (self->t < 30.0f) {
            self->t += 1.0f;
            self->alpha = -self->alpha * (self->t / 30.0f) + self->alpha;
        } else {
            self->state = CoinShell::SHELL_NONE;
            self->t = 0.0f;
            self->alpha = 0.0f;
        }
        break;
    case CoinShell::SHELL_DROPPED:
        if (self->t < 30.0f) {
            self->t += 1.0f;
            Shell_AttachToJoint(self);
            self->alpha = -self->alpha * (self->t / 30.0f) + self->alpha;
        } else {
            self->state = CoinShell::SHELL_NONE;
            self->t = 0.0f;
            self->alpha = 0.0f;
        }
        break;
    }
    self->effect->Update();
}

inline void KoopaFireball::Update() { /* 0x8012F07C size:0x3E0 */
    float (*mtx)[4];
    int i;
    float m[3][4];
    Vec3 d;
    float dot;

    if (this->jobj == 0) {
        return;
    }
    if (this->cooldown != 0) {
        this->cooldown--;
    }
    if (this->active) {
        mtx = CoinJObj_GetMtxPtr(this->jobj);
        for (i = 0; i < 64; i++) {
            if (this->flames[i].life < 0.0f) {
                this->flames[i].pos.x = mtx[0][3];
                this->flames[i].pos.y = mtx[1][3];
                this->flames[i].pos.z = mtx[2][3];
                this->flames[i].vel.x = mtx[0][2];
                this->flames[i].vel.y = mtx[1][2];
                this->flames[i].vel.z = mtx[2][2];
                PSMTXRotRad(m, 'X', 0.017453292f * this->angle);
                PSMTXMultVec(m, &this->flames[i].vel, &this->flames[i].vel);
                this->flames[i].scale = g_koopaFlameScaleRange * this->Rand64() + g_koopaFlameScaleMin;
                this->flames[i].grow = g_koopaFlameGrowRange * this->Rand48() + g_koopaFlameGrowMin;
                this->flames[i].alpha = 1.0f - 0.2f * this->Rand48();
                if (this->cooldown != 0) {
                    this->flames[i].alpha *= 0.5f;
                }
                this->flames[i].life = 0.0f;
                if (this->cooldown == 0) {
                    if (this->first) {
                        this->cooldown = g_koopaFireballCooldown;
                        this->first = 0;
                        this->dir.x = mtx[0][2];
                        this->dir.y = mtx[1][2];
                        this->dir.z = mtx[2][2];
                        Vec3_Normalize(&this->dir, &this->dir);
                    } else {
                        d.x = mtx[0][2];
                        d.y = mtx[1][2];
                        d.z = mtx[2][2];
                        Vec3_Normalize(&d, &d);
                        dot = Vec3_Dot(&d, &this->dir);
                        if (dot < 0.0f) {
                            dot = -dot;
                        }
                        if (dot > 0.999f) {
                            this->cooldown = g_koopaFireballCooldown;
                        } else {
                            this->cooldown = 0;
                        }
                        this->dir.x = d.x;
                        this->dir.y = d.y;
                        this->dir.z = d.z;
                    }
                }
                break;
            }
        }
    }
    for (i = 0; i < 64; i++) {
        if (this->flames[i].life >= 0.0f) {
            this->flames[i].pos.x += this->flames[i].vel.x * g_koopaFlameVelScale;
            this->flames[i].pos.y += this->flames[i].vel.y * g_koopaFlameVelScale;
            this->flames[i].pos.z += this->flames[i].vel.z * g_koopaFlameVelScale;
            if (this->flames[i].vel.y < 0.5f) {
                this->flames[i].vel.y += 0.01f;
                if (this->flames[i].vel.y > 0.5f) {
                    this->flames[i].vel.y = 0.5f;
                }
            }
            this->flames[i].scale += this->flames[i].grow;
            if ((this->flames[i].life += 1.0f) >= 64.0f) {
                this->flames[i].life = -1.0f;
            }
        }
    }
}

inline void BossKoopa::UpdateAnim() { /* 0x8012EC44 size:0x438 */
    float r;
    float t;

    if (this->state != this->reqState) {
        this->state = this->reqState;
        this->frame = 0.0f;
        this->justChanged = 1;
        this->timer = 0.0f;
        if (this->state == BossKoopa::KOOPA_IDLE) {
            this->wait = (int)((this->waitMax - this->waitMin) * this->Rand64() + this->waitMin);
        }
    }
    if (this->state == BossKoopa::KOOPA_STOPPED) {
        return;
    }
    if (this->justChanged) {
        this->justChanged = 0;
    } else {
        this->timer += 1.0f;
    }
    switch (this->state) {
    case BossKoopa::KOOPA_IDLE:
        if (this->timer >= 60.0f) {
            this->timer = 0.0f;
        }
        this->frame = this->timer;
        if (IsRaceStarted()) {
            if (this->wait > 0) {
                this->wait--;
            } else {
                this->reqState = BossKoopa::KOOPA_FLAME;
                r = this->Rand48();
                if (r < 0.5f) {
                    this->attack = 0;
                } else if (r < 0.75f) {
                    this->attack = 1;
                } else {
                    this->attack = 2;
                }
            }
        }
        break;
    case BossKoopa::KOOPA_FLAME:
        switch (this->attack) {
        case 0:
            this->frame = this->timer;
            if (this->timer > 198.0f) {
                this->reqState = BossKoopa::KOOPA_IDLE;
            }
            break;
        case 1:
            this->frame = 1.2f * this->timer;
            if (this->timer > 165.0f) {
                this->reqState = BossKoopa::KOOPA_IDLE;
            }
            break;
        case 2:
            t = this->timer;
            if (t < 60.0f) {
                this->frame = t;
            } else {
                this->frame = 0.75f * (t - 60.0f) + 60.0f;
            }
            if (this->timer > 244.0f) {
                this->reqState = BossKoopa::KOOPA_IDLE;
            }
            break;
        case 3:
            t = this->timer;
            if (t <= 150.0f) {
                this->frame = t;
            } else if (t <= 200.0f) {
                this->frame = 150.0f - (t - 150.0f);
            } else {
                this->frame = t - 100.0f;
            }
            if (this->timer > 298.0f) {
                this->reqState = BossKoopa::KOOPA_IDLE;
            }
            break;
        }
        break;
    case BossKoopa::KOOPA_DAMAGE_L:
    case BossKoopa::KOOPA_DAMAGE_R:
        this->frame = this->timer;
        if (this->timer >= 69.0f) {
            this->reqState = BossKoopa::KOOPA_FLAME;
            this->attack = 3;
        }
        break;
    }
    this->anims[this->state]->SetAnimFrame(this->frame);
    clNormal3D_Exec(this->anims[this->state]);
    if (this->state == BossKoopa::KOOPA_FLAME && this->frame >= 60.0f && this->frame <= 150.0f) {
        this->fireball->SetActive(1);
        if (!SoundMgr_IsActive(0x37)) {
            SoundMgr_PlaySE(0x37);
        }
    } else {
        this->fireball->SetActive(0);
        if (SoundMgr_IsActive(0x37) == 1) {
            SoundMgr_Stop(0x37);
        }
    }
    this->fireball->Update();
}

inline void DefeatDemo::Update() { /* 0x8012E69C size:0x5A8 */
    float s;

    if (this->first == 1) {
        this->first = 0;
    } else {
        this->frame += 1.0f;
        if (this->frame >= 270.0f) {
            this->frame = 269.0f;
        }
    }
    if (this->frame == 180.0f && g_characterId != CHARA_BOWSER) {
        SoundMgr_Play(0x13B);
    }
    CoinScene3D_SetAnimFrame(this->scene, this->frame);
    CoinScene3D_UpdateAnim(this->scene);
    this->body->SetAnimFrame(this->frame);
    clNormal3D_Exec(this->body);
    this->hand->SetAnimFrame(this->frame);
    clNormal3D_Exec(this->hand);
    this->effect->SetAnimFrame(this->frame);
    clNormal3D_Exec(this->effect);
    JObjTree_TranslateTObjs(this->spinA, 0.0f, 0.002f);
    JObjTree_TranslateTObjs(this->spinB, 0.0f, -0.002f);
    JObjTree_TranslateTObjs(this->spinC, 0.0f, -0.002f);
    this->wheelAngleA += 0.00087266444f;
    if (this->wheelAngleA >= 6.283184f) {
        this->wheelAngleA -= 6.283184f;
    }
    this->wheelAngleB += 0.0005817763f;
    if (this->wheelAngleB >= 6.283184f) {
        this->wheelAngleB -= 6.283184f;
    }
    HSD_JObjSetRotationY(this->wheelA, this->wheelAngleA);
    HSD_JObjSetRotationY(this->wheelB, this->wheelAngleB);
    if (this->frame < 192.0f || this->frame > 230.0f) {
        HSD_JObjSetFlagsAll(this->flash, JOBJ_HIDDEN);
    } else {
        HSD_JObjClearFlagsAll(this->flash, JOBJ_HIDDEN);
        s = Saturate_Double((this->frame - 192.0f) / 3.0f, 0.0f, 1.0f);
        HSD_JObjSetScaleX(this->flash, 0.5f * s + 0.5f);
        HSD_JObjSetScaleZ(this->flash, 0.5f * s + 0.5f);
        if (this->frame < 198.0f) {
            HSD_JObjSetScaleY(this->flash, 8.0f * Saturate_Double((this->frame - 192.0f) / 6.0f, 0.0f, 1.0f) + 1.0f);
        } else {
            HSD_JObjSetScaleY(this->flash, 9.0f - 8.8f * Saturate_Double((this->frame - 198.0f) / 32.0f, 0.0f, 1.0f));
        }
    }
}

int clCGameKP::Update() { /* 0x8012C538 size:0x2164 */
    ItemEffectBus *bus;
    clInputInterface *pad;
    CoinShell *ss;
    Vec3 pos;
    Vec3 side;
    Vec3 fwd;
    Vec3 eye;
    Vec3 at;
    Vec3 shellPos;
    Vec3 coinPos;
    Vec3 eye2;
    Vec3 at2;
    float tmp[3][4];
    float spawnMtx[3][4];
    float steer;
    float accel;
    float brake;
    float steer2;
    unsigned char busy;
    unsigned char hitFlame;
    int hit;
    int n;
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
        if (m7D == 0) {
            SoundMgr_Play(0x33);
            m7D = 1;
        }
    } else if (m7D == 1) {
        ClSound_FadeOut(0x33, 1);
        m7D = 0;
    }
    {
        InputState *input = g_pInputState;
        CGameCoin_ProcessInput(SINGLETON_INSTANCE(input));
    }
    ItemObjectManager_PerFrameUpdate(GetRaceContextPtr());
    pad = InputMgr_GetPlayer(GetInputManager(), 0);
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 370.0f;

    if (demoMode == 0) {
        steer = pad->GetSteering();
        bus = driver->itemBus;
        ItemEffectBus_SnapshotAndFullReset(bus);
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
            Shell_UpdateState(shellSet);

            struct ShellUpdate {
                CoinShell *active;
                int particleKind;
            } shell;
            shell.active = shellSet;
            switch (shell.active->state) {
            case CoinShell::SHELL_NONE:
                if (shellWait > 0) {
                    shellWait--;
                } else if (shell.active->state == CoinShell::SHELL_NONE) {
                    shell.active->state = CoinShell::SHELL_DROPPING;
                    shell.active->t = 0.0f;
                    shell.active->alpha = 1.0f;
                    PSMTXRotRad(shell.active->mtx, 'Y', -1.5707964f);
                    PSMTXScale(spawnMtx, 0.8f, 0.8f, 0.8f);
                    PSMTXConcat(shell.active->mtx, spawnMtx, shell.active->mtx);
                    shell.active->mtx[0][3] = s_shellStart[0];
                    shell.active->mtx[1][3] = 50.0f + s_shellStart[1];
                    shell.active->mtx[2][3] = s_shellStart[2];
                }
                break;
            case CoinShell::SHELL_DROPPING:
                if (shell.active->mtx[1][3] < 12.0f + kartMtx[1][3]) {
                    if (shell.active->state == CoinShell::SHELL_DROPPING) {
                        shell.active->state = CoinShell::SHELL_LANDED;
                        shell.active->t = 0.0f;
                        shell.active->alpha = 0.0f;
                    }
                }
                break;
            case CoinShell::SHELL_LANDED:
                if (rival->AnimHoldShell()) {
                    shellSet->Arm(s_laneTargets + laneTarget * 3);
                    shellWait = course->shellWait;
                    SetRumbleOutput(0, 1);
                    SetRumbleOutput(1, 1);
                }
                break;
            case CoinShell::SHELL_HELD:
                if (!busy) {
                    if (shell.active->IsReady()
                        && Input_IsItemButtonPressed(pad->GetPressed(0xE3FF))
                        && rival->AnimThrowShell()) {
                        SetRumbleOutput(0, 0);
                        SetRumbleOutput(1, 0);
                        SetRumbleMode(0, 4, 0x1E);
                        SoundMgr_PlaySE(0x68);
                        shellSet->Launch();
                        busy = 1;
                    }
                }
                break;
            case CoinShell::SHELL_ROLLING:
                shellPos.x = shell.active->mtx[0][3];
                shellPos.y = shell.active->mtx[1][3];
                shellPos.z = shell.active->mtx[2][3];
                hit = debris->TriggerNear(&shellPos, 5.0f);
                if (hit >= 0) {
                    ss = shellSet;
                    if (ss->state == CoinShell::SHELL_ROLLING) {
                        ss->state = CoinShell::SHELL_FADING;
                        ss->t = 0.0f;
                        ss->alpha = 1.0f;
                        SoundMgr_PlaySE(0xC9);
                    }
                    if (hit == 0 || hit == 3) {
                        koopa->reqState = BossKoopa::KOOPA_DAMAGE_L;
                    }
                    if (hit == 1 || hit == 2) {
                        koopa->reqState = BossKoopa::KOOPA_DAMAGE_R;
                    }
                    SoundObj_PlaySE(audio, 0xB);
                    rival->AnimShellHit();
                    if (debris->CountActive() < 4) {
                        DebugPrintf("Hit No = %d\n", hit);
                        shell.particleKind = CoinHitIsNear(hit);
                        CoinShot_Spawn(particles, shell.particleKind, shellPos, 30.0f);
                        CoinShot_Spawn(particles, shell.particleKind, shellPos, 0.0f);
                        CoinShot_Spawn(particles, shell.particleKind, shellPos, -30.0f);
                    }
                }
                break;
            }

            if (!busy && cmd->GetDetectedFlag()) {
                jumpT = 0.0f;
                TornadoEffect_SuppressTireEffect(tornado);
                SoundObj_PlaySE_Direct(audio, 0x56);
                rival->AnimJump();
                busy = 1;
            }
            if (!busy) {
                InputState *laneInput = (InputState *)g_pInputState; /* the no-op cast keeps the target load into r3 */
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
                        shellSet->UpdateAim(s_laneTargets + laneTarget * 3);
                        TornadoEffect_SuppressTireEffect(tornado);
                        SoundObj_PlaySE_Direct(audio, 0x56);
                        rival->AnimJump();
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
                TornadoEffect_ResumeTireEffect(tornado, 0.5f);
                SoundObj_PlaySE_Direct(audio, 0x57);
            } else if (jumpT > 35.0f) {
                jumpT = -1.0f;
            }
        }
        if (lane != laneTarget) {
            laneT += 1.0f;
            if (laneT < 15.0f) {
                yaw = s_laneYaw[lane]
                    + laneT * (s_laneYaw[laneTarget] - s_laneYaw[lane]) / 15.0f;
                pos.y += 5.0f * LUT_Sin12Bit(12.0f * laneT);
            } else {
                yaw = s_laneYaw[laneTarget];
            }
            if (15.0f == laneT) {
                TornadoEffect_ResumeTireEffect(tornado, 0.2f);
                SoundObj_PlaySE_Direct(audio, 0x57);
            } else if (laneT > 20.0f) {
                lane = laneTarget;
            }
        }

        PSMTXScale(me->kartMtx, 1.0f, 1.0f, 1.0f);
        PSMTXRotRad(tmp, 'Y', 0.017453292f * (180.0f + yaw));
        PSMTXConcat(tmp, me->kartMtx, me->kartMtx);
        PSMTXTrans(tmp, pos.x, pos.y, pos.z);
        PSMTXConcat(tmp, me->kartMtx, me->kartMtx);

        koopa->UpdateAnim();
        fb = koopa->fireball;
        hitFlame = fb->HitsPlayer(pos);
        if (hitFlame) {
            ss = shellSet;
            if (ss->state == CoinShell::SHELL_HELD && course->loseShellOnHit) {
                SetRumbleOutput(0, 0);
                SetRumbleOutput(1, 0);
                ss = shellSet;
                if (ss->state == CoinShell::SHELL_HELD) {
                    ss->state = CoinShell::SHELL_DROPPED;
                    ss->t = 0.0f;
                    ss->effect->Reset();
                }
                rival->AnimDropShell();
            }
            ss = shellSet;
            if (ss->IsFlying()) {
                ss->EndFlight();
            }
            ItemEffectBus_ApplyItemEventSet(driver->itemBus, 0x5F, 1);
            TornadoEffect_ApplyItemVisual_Secondary(tornado, 0x5F, 1);
            SoundObj_PlaySE(audio, 0xC);
            rival->AnimFireballHit();
            this->hitT = 0.0f;
        }
        if (this->hitT >= 0.0f) {
            float hitT = this->hitT;
            hitT += 1.0f;
            this->hitT = hitT;
            if (hitT > 60.0f) {
                ItemEffectBus_ApplyItemEventClear(driver->itemBus, 0x5F);
                TornadoEffect_ApplyItemVisual_Primary(tornado, 0x5F);
                this->hitT = -1.0f;
            }
        }
        RenderObj_ItemStateMachine_Timed(driver, 0, 0.0f, 0.0f);
        TornadoEffect_Tick(tornado, GetDisplayBufferIndex());
        SoundVolumePan_Update(audio);
        rival->Update(-steer);
        ItemEffectBus_TickTornadoCooldown(driver->itemBus);

        at.x = eye.x = 0.0f;
        at.y = eye.y = 0.0f;
        at.z = eye.z = 370.0f;
        side.x = kartMtx[0][1];
        side.y = kartMtx[1][1];
        side.z = kartMtx[2][1];
        fwd.x = kartMtx[0][2];
        fwd.y = kartMtx[1][2];
        fwd.z = kartMtx[2][2];
        Vec3_Normalize(&side, &side);
        Vec3_Normalize(&fwd, &fwd);
        eye.x = eye.x - 40.0f * fwd.x;
        eye.y = eye.y - 40.0f * fwd.y;
        eye.z = eye.z - 40.0f * fwd.z;
        eye.y += 23.0f;
        at.y += 17.3f;
        CObj_LoadIntoGX(scene, &eye);
        CObj_ApplyViewport(scene, &at);
    } else if (defeated == 0) {
        PSMTXScale(me->kartMtx, 1.0f, 1.0f, 1.0f);
        PSMTXRotRad(tmp, 'Y', 3.1415927f);
        PSMTXConcat(tmp, me->kartMtx, me->kartMtx);
        PSMTXTrans(tmp, pos.x, pos.y, pos.z);
        PSMTXConcat(tmp, me->kartMtx, me->kartMtx);
        RenderObj_ItemStateMachine_Timed(driver, 0, 0.0f, 0.0f);
        TornadoEffect_Tick(tornado, GetDisplayBufferIndex());
        rival->Update(0.0f);
        ChallengeGoalCamera_Update(goalCam, scene, kartMtx[0]);
    }

    Fog_UpdateFromCourseScene3D();
    lakitu->UpdateCountdown();
    env->UpdateAndCullZones_Timed();
    particles->Update();
    debris->Update();
    demoVfx->Update();
    JObjTree_TranslateTObjs(lavaJointA, 0.0f, 0.002f);
    JObjTree_TranslateTObjs(lavaJointB, 0.0f, -0.002f);
    JObjTree_TranslateTObjs(lavaJointC, 0.0f, -0.002f);
    skydomeAngle += 0.00087266444f;
    if (skydomeAngle >= 6.283184f) {
        skydomeAngle -= 6.283184f;
    }
    skycloudAngle += 0.0005817763f;
    if (skycloudAngle >= 6.283184f) {
        skycloudAngle -= 6.283184f;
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
            g_raceTimeRemaining -= 0.016666668f;
            if (g_raceTimeRemaining < 0.0f) {
                g_raceTimeRemaining = 0.0f;
                demoMode = 1;
                SetRumbleOutput(0, 0);
                SetRumbleOutput(1, 0);
            }
        }
    }
    hud->SetSpeed(g_raceTimeRemaining);
    hud->FrameUpdate();
    {
        clScreenEffect *transition = g_screenEffect;
        TransitionEffect_Tick(SINGLETON_INSTANCE(transition));
    }

    if (demoMode != 0) {
        if (demoFrame == 0) {
            coins = 0;
            n = debris->CountActive();
            divisor = NokoNokoChallenge_GetCoinDivisor();
            if (divisor != 0) {
                if (n > 0 && n <= 4) {
                    coins = divisor->byCount[n - 1];
                } else {
                    coins = 0;
                }
                SetCoinCount(coins);
            }
            if (defeated) {
                koopa->reqState = BossKoopa::KOOPA_STOPPED;
                if (SoundMgr_IsActive(0x37) == 1) {
                    SoundMgr_Stop(0x37);
                }
                hud->ShowChallengeResult(1, CalcResultText(1, 0), debris->CountActive());
                SetCourseScene3D(defeatDemo->scene);
                g_raceEnded = 1;
                g_lakituStartAnimDone = 0;
            } else {
                koopa->reqState = BossKoopa::KOOPA_STOPPED;
                if (SoundMgr_IsActive(0x37) == 1) {
                    SoundMgr_Stop(0x37);
                }
                rival->StartPose();
                hud->ShowChallengeResult(0, CalcResultText(0, 0), debris->CountActive());
                scene->SetMode(1);
                WeatherSystem_OnFinish(0);
                g_lakituStartAnimDone = 0;
            }
            SaveResult(coins, defeated);
        } else if (defeated) {
            defeatDemo->Update();
        }
        demoFrame++;
        if (demoFrame == 200 && defeated == 1) {
            CObj_GetInterest(defeatDemo->scene, &coinPos);
            CoinShot_Spawn(particles, 2, coinPos, 10.0f);
            CoinShot_Spawn(particles, 2, coinPos, 25.0f);
            CoinShot_Spawn(particles, 2, coinPos, 50.0f);
            CoinShot_Spawn(particles, 2, coinPos, -10.0f);
            CoinShot_Spawn(particles, 2, coinPos, -25.0f);
            CoinShot_Spawn(particles, 2, coinPos, -50.0f);
        }
        if (hud->ResultOverlayDone()) {
            return TransitionToResult();
        }
    } else {
        CObj_GetEyePosition(scene, &eye);
        CObj_GetInterest(scene, &at);
        ItemObjectManager_Update();
        CoinVec_Copy(&at2, &at);
        CoinVec_Copy(&eye2, &eye);
        VfxSlotMgr_Update(&eye2, &at2);
    }
    if (g_weatherSystem != 0) {
        g_weatherSystem->Update();
    }
    RumbleUpdate();
    return -2;
}

void clCGameKP::Draw() { /* 0x8012C2CC size:0x26C */
    DefeatDemo *demo;

    if (active == 0) {
        return;
    }
    if (demoMode == 0) {
        DrawRace();
    } else if (defeated != 0) {
        if (defeatDemo->scene->Ready() == 1) {
            clDrawMan_Buckets_Reset(DrawManager_Get());
            TransparentDraw_SortAndDispatch();
            defeatDemo->scene->DebugFlush();
            SceneFog_Apply();
            demo = defeatDemo;
            Object_RenderJObjTree(demo->body, 7);
            Object_RenderJObjTree(demo->hand, 7);
            Object_RenderJObjTree(demo->effect, 7);
            demoVfx->Draw();
            particles->Draw();
            DrawManager_FlushFrame();
            TransitionEffect_RenderPass(ScreenEffect_Get(), SCREENFX_IRIS);
            TransitionEffect_RenderPass(ScreenEffect_Get(), SCREENFX_SHAKE);
            defeatDemo->scene->Render();
        }
    } else {
        if (scene->Ready() == 1) {
            clDrawMan_Buckets_Reset(DrawManager_Get());
            Scene_DrawTransparentAndFog(&scene);
            rival->Draw();
            Object_RenderJObjIfWithinRange(lakitu);
            env->RenderObjects_Timed();
            env->RenderSubsystemPass2_Timed();
            demoVfx->Draw();
            DrawManager_FlushFrame();
            TransitionEffect_RenderPass(ScreenEffect_Get(), SCREENFX_IRIS);
            TransitionEffect_RenderPass(ScreenEffect_Get(), SCREENFX_SHAKE);
            scene->Render();
        }
    }
    hud->DrawMasked(g_hudPartMask16);
    hud->DrawAll();
    TransitionEffect_RenderPass(ScreenEffect_Get(), SCREENFX_FADE);
    HSD_StateInvalidate(0x7F);
}

void clCGameKP::DrawRace() { /* 0x8012BF5C size:0x370 */
    if (this->scene->Ready() == 1) {
        clDrawMan_Buckets_Reset(DrawManager_Get());
        Scene_DrawTransparentAndFog(&this->scene);
        KartItem_DispatchEffectRenderByState(this->tornado);
        this->rival->Draw();
        KartItem_EndRenderOverride(this->tornado);
        Object_RenderJObjIfWithinRange(this->lakitu);
        this->env->RenderObjects_Timed();
        this->debris->Draw();
        this->env->RenderSubsystemPass2_Timed();
        this->particles->Draw();
        this->shellSet->Draw();
        ItemObjectManager_Render();
        this->koopa->Draw();
        DrawEffect_TickAndCull();
        this->demoVfx->Draw();
        DrawManager_FlushFrame();
        this->env->RenderSubsystemPass4_Timed();
        TransitionEffect_RenderPass(ScreenEffect_Get(), SCREENFX_IRIS);
        TransitionEffect_RenderPass(ScreenEffect_Get(), SCREENFX_SHAKE);
        this->scene->Render();
    }
}

/* ASSUMED: not in the target. A function read after clCGameKP::DrawRace and
 * dropped by the linker. The target generates the coins' Draw before
 * DrawRace although DrawRace is the first function of this file's text, and
 * this file's text section is opened before the coin header's: so a function
 * of this file was generated first and named the coins' Draw, and it is not
 * in the image. Only that much is known; the body is the defeat scene's draw
 * as Draw() has it. */
extern "C" void clCGameKP_DrawDefeat(clCGameKP *self) {
    if (self->defeatDemo->scene->Ready() == 1) {
        clDrawMan_Buckets_Reset(DrawManager_Get());
        TransparentDraw_SortAndDispatch();
        self->defeatDemo->scene->DebugFlush();
        SceneFog_Apply();
        self->demoVfx->Draw();
        self->particles->Draw();
        DrawManager_FlushFrame();
        self->defeatDemo->scene->Render();
    }
}
