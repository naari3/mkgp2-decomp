/*
 * 0x80210A50..0x802143E4: clCGameDN, the jump-distance minigame mode
 * (types/clCGameDN.h): drive off the ramp, and the distance flown past the
 * goal line is scored and paid out in coins. The constructor (0x80213210)
 * builds the player kart, camera, HUD, goal lines and landing-grid
 * objects; then Update, Draw, the per-frame physics, the gameplay states
 * and the landing prediction.
 */
#include "game/types/KartVisual.h"
#include "game/LUT_Trig.h"
#include "game/DrawManagerFrame.h"
#include "game/types/KartModelFiles.h"
#include "game/SceneFog.h"
#include "game/types/clItemBoxManager.h"
#include "game/Scene3D.h"
#include "game/GameIds.h"
#include "game/HudManager.h"
#include "game/RaceSound.h"
#include "game/miyazakishare/DListUtil.h"
#include "game/Rumble.h"
#include "game/clsound/ClSound.h"
#include "game/singleton.h"
#include "game/HudPartMask.h"

#include "game/types/size_t.h"
#include "game/types/Vec.h"
#include "game/types/XZ.h"
#include "game/MiniGame.h"
#include "game/types/Rect.h"
#include "game/types/clInputInterface.h"
#include "game/types/ResCtrl.h"
#include "game/types/operator_new.h"

extern "C" {
/* .rodata 0x803C3858..0x803C3DD8 (owned by this TU so the pool base matches) */
#include "game/unused_zero.h"
#include "game/speed_curves.h"
#include "game/types/GoalLinePair.h"
static const GoalLinePair sGoalLine0 = {
    { { 720.0f, 0.0f, -5630.0f }, { 480.0f, 0.0f, -5630.0f } },
    { { 480.0f, 0.0f, -2140.0f }, { 720.0f, 0.0f, -2140.0f } },
};
static const GoalLinePair sGoalLine1 = {
    { { 800.0f, 0.0f, -6500.0f }, { 400.0f, 0.0f, -6500.0f } },
    { { 400.0f, 0.0f, -1500.0f }, { 800.0f, 0.0f, -1500.0f } },
};
static const GoalLinePair sGoalLine2 = {
    { { 800.0f, 0.0f, -6850.0f }, { 400.0f, 0.0f, -6850.0f } },
    { { 400.0f, 0.0f, -1150.0f }, { 800.0f, 0.0f, -1150.0f } },
};
extern const float g_jumpDistanceHudPos[14] = {
    330.0f, 63.25f, 318.0f, 79.25f, 358.0f, 79.25f, 399.0f, 79.25f,
    355.0f, 38.25f, 380.0f, 38.25f, 405.0f, 38.25f,
};
static const float s_gridX[5] = { 490.0f, 523.0f, 556.0f, 589.0f, 622.0f };
static const float s_gridY[3] = { 43.0f, 78.0f, 113.0f };
static const Vec s_markerPos = { 0.0f, 0.0f, -5.0f };
extern const Rect g_jumpDistanceStartZone = { 300.0f, -7500.0f, 1000.0f, -800.0f };
extern const float g_jumpDistanceGoalZone[7] = { 1900.0f, -7800.0f, 2100.0f, -7400.0f, 0.0f, 0.0f, 0.0f };


#include "game/RaceClock.h"

#include "game/clDrawManager.h"
#include "game/clRom.h"
#include "game/SceneDrawList.h"
#include "game/TransitionEffect.h"
#include "sound/SoundChannels.h"
#include "game/DrawEffectPoolFns.h"
#include "game/clGameMain.h"
#include "sysdolphin/baselib/lobj.h"
#include "game/clGame.h"
#include "game/RaceContext.h"
#include "game/clItemBoxManager.h"
#include "game/car.h"
#include "game/KartItem.h"
#include "game/types/mtx_fns.h"
#include "game/RaceSoundInline.h"
struct clCamera;
#include "game/PreloadEffectResources.h"
}

#include "game/types/KartDriver.h"
#include "game/types/CourseEnvironment.h"
#include "game/types/clShadow.h"
#include "game/types/clCarObject.h"
#include "game/RaceSelection.h"
#include "game/ItemSelectChildSprite.h"
#include "game/types/LakituStart.h"
#include "game/types/clCamera.h"
#include "game/types/ChallengeGoalCamera.h"
/* PredictLanding steps a copy of the kart movement. */
#include "game/KartMovement.h"
#include "game/HudManager.h"
struct SpriteHandle;
#include "game/types/clCGameDN.h"
inline TimerDisplay::~TimerDisplay() {
    for (int i = 0; i < 7; i++) {
        SpriteHandle_Destroy(digits[i]);
    }
}
#include "game/types/RaceSound.h"
#include "game/types/clCSModel.h"

inline JDCamera::JDCamera(clCamera *s) {
    state = 0;
    cobj = s;
    pos.x = pos.y = pos.z = t = 0.0f;
    vel.x = vel.y = vel.z = 0.0f;
}

inline GoalLine::GoalLine(const GoalLinePair *pair) {
    pts = g_reverseRoundFlag == 0 ? pair->fwd : pair->rev;
    PSVECSubtract(&pts[1], &pts[0], &dir);
    PSVECNormalize(&dir, &dir);
    normal.x = -dir.z;
    normal.y = dir.y;
    normal.z = dir.x;
}

inline JumpGauge::~JumpGauge() {
    if (SoundMgr_IsActive(0x42)) {
        SoundMgr_Stop(0x42);
    }
}
inline void JumpGauge::Set(int n) {
    count = n;
    div = n;
    step = 1.0f / div;
}
inline JumpGauge::JumpGauge() {
    start = 0;
    running = 0;
    landed = 0;
    count = 0;
    div = 1;
    step = 1.0f;
    spin = 0.0f;
    lift = 0.0f;
    Set(3);
}

inline LandingGrid::~LandingGrid() {
    delete markers[0];
    delete markers[1];
}

inline LandingGrid::LandingGrid(const char *m0, const char *m1, const Vec *pos, const float *xs, const float *ys) {
    int i;

    markers[0] = 0;
    next = 0;
    pending = 0;
    delay = 0;
    spin = 0.0f;
    sparkle = 0;
    markers[0] = new clCSModel(m0, 1);
    markers[0]->SetScreenScale(0.0f, 1.0f);
    markers[0]->SetScale(0.015f, 0.015f, 0.015f);
    markers[0]->SetPos(pos->x, pos->y, pos->z);
    markers[1] = new clCSModel(m1, 1);
    markers[1]->SetScreenScale(0.0f, 1.0f);
    markers[1]->SetScale(0.015f, 0.015f, 0.015f);
    markers[1]->SetPos(pos->x, pos->y, pos->z);
    for (i = 0; i < 15; i++) {
        cells[i].x = cells2[i].x = xs[i % 5];
        cells[i].y = cells2[i].y = ys[i / 5];
        cells[i].rot = cells2[i].rot = 0.0f;
        cells[i].alpha = cells2[i].alpha = 0.0f;
        cells[i].frame = cells2[i].frame = 0;
        cells[i].visible = cells2[i].visible = 0;
        for (int k = 0; k < 5; k++) cells[i].slots[k].age = cells2[i].slots[k].age = -1;
    }
}

#include "game/types/HsdObj.h"
#include "game/ItemObjectManager.h"
#include "game/BootDispatcher.h"


extern "C" {
#include "game/types/clScreenEffect.h"
#include "game/types/clDrawManager.h"
#include "game/ClRomTable_PurgeAll.h"
/* int alpha and colour, as ItemAliasSprite.h and SpritePairOwner.h above */
#include "game/SpriteHandle.h"
}

/* TimerDisplay::TimerDisplay (0x80213A64): builds the seven digit/label sprites
 * from one local ResCtrl descriptor, resetting it between sprites. */
/* The descriptor is reset through a null-checking helper. The check folds
 * away, but it splits the block, so the tens digit stays computed before
 * the reset call instead of being substituted into its use. */
static inline void ResetDesc(ResCtrl *rc) {
    if (rc) {
        rc->Clear();
    }
}
inline TimerDisplay::TimerDisplay(int input) {
    value = 0;
    target = input;
    exiting = 0;
    slide = 0.0f;
    ResCtrl desc;
    desc.resId = RES_DN_DISTANCE_PANEL;
    desc.Show(g_jumpDistanceHudPos[0], g_jumpDistanceHudPos[1], 1.0f);
    digits[0] = desc.CreateHandle(4);
    ResetDesc(&desc);
    desc.resId = RES_BLANK;
    desc.Show(g_jumpDistanceHudPos[2], g_jumpDistanceHudPos[3], 1.0f);
    digits[1] = desc.CreateHandle(4);
    desc.Show(g_jumpDistanceHudPos[4], g_jumpDistanceHudPos[5], 1.0f);
    digits[2] = desc.CreateHandle(4);
    ResetDesc(&desc);
    desc.resId = RES_DN_DISTANCE_DIGIT_0;
    desc.Show(g_jumpDistanceHudPos[6], g_jumpDistanceHudPos[7], 1.0f);
    digits[3] = desc.CreateHandle(4);
    int digit = (input / 100) % 10;
    ResetDesc(&desc);
    int id = RES_BLANK;
    if (digit != 0) {
        id = digit + RES_DN_DISTANCE_DIGIT_0;
    }
    desc.resId = id;
    desc.Show(g_jumpDistanceHudPos[8], g_jumpDistanceHudPos[9], 1.0f);
    desc.scaleY = desc.scaleX = 0.7f;
    digits[4] = desc.CreateHandle(4);
    int tens = (input / 10) % 10;
    ResetDesc(&desc);
    desc.resId = tens + RES_DN_DISTANCE_DIGIT_0;
    desc.Show(g_jumpDistanceHudPos[10], g_jumpDistanceHudPos[11], 1.0f);
    desc.scaleY = desc.scaleX = 0.7f;
    digits[5] = desc.CreateHandle(4);
    ResetDesc(&desc);
    desc.resId = input % 10 + RES_DN_DISTANCE_DIGIT_0;
    desc.Show(g_jumpDistanceHudPos[12], g_jumpDistanceHudPos[13], 1.0f);
    desc.scaleY = desc.scaleX = 0.7f;
    digits[6] = desc.CreateHandle(4);
}

#include "game/RaceGameSetup.h"
#include "game/ChallengeSetup.h"

clCGameDN::clCGameDN() {
    Vec pos;
    const float *course;

    car = 0;
    lakitu = 0;
    env = 0;
    scene = 0;
    goalCam = 0;
    itemSlot = 0;
    shadow = 0;
    lights = 0;
    hud = 0;
    timer = 0;
    lines[0] = 0;
    lines[1] = 0;
    lines[2] = 0;
    gauge = 0;
    jumpCam = 0;
    ready = 0;
    reached = 0;
    endDelay = 0;
    resultFrames = 0;
    state = STATE_DRIVE;
    target = 100.0f;
    distance = 0.0f;
    speed = 0.0f;
    unused6C = 0;
    unused6D = 0;
    sim = 0;
    launchTimer = 0.0f;
    unused78 = 0;
    pastGoal = 0;
    RaceGame_InitManagers();
    env = new CourseEnvironment;
    lights = HSD_LObjLoadDesc(GetCourseLightDesc());
    shadow = new clShadow(1000.0f, 0.1f, 0x100, 0x100, lights);
    RaceGame_StartWithCamera(&shadow);
    g_kartStartSlot = GetKartStartSlot(GetDisplayBufferIndex());
    GetStartPosition(0, &pos.x, &pos.y, &pos.z);
    car =
        new clCarObject(GetDisplayBufferIndex(), GetChara(), pos.x, pos.z, GetCourseStartYaw(), GetCcClass(), 0, 1, 7, 0, 0);
    car->SetPosition(&pos);
    {
        KartDriver *r = car->GetDriver();
        r->effectsEnabled = 1;
    }
    {
        KartDriver *r = car->GetDriver();
        r->localPlayer = 1;
    }
    car->GetDriver()->EquipItem(ITEM_DASH_KINOKO);
    itemSlot = new ItemSelectChildSprite(0);
    itemSlot->SetItem(ITEM_DASH_KINOKO, 0);
    SetPlayerCarObject(car);
    g_playerRenderObj = car->GetDriver();
    lakitu = new LakituStart("jyugemu_start.dat", 0, 0.0f, 0.0f, 0.0f);
    scene = new clCamera(GetKartModelNameEntry(g_characterId, -1)->full);
    goalCam = new ChallengeGoalCamera;
    sim = new KartMovement(*car->GetMovement());
    jumpCam = new JDCamera(scene);
    lines[0] = new GoalLine(&sGoalLine0);
    lines[1] = new GoalLine(&sGoalLine1);
    lines[2] = new GoalLine(&sGoalLine2);
    ProcessSystemTick(0);
    ChallengeGame_WidenView(&scene);
    ChallengeGame_CreateHud(&hud);
    g_lakituStartAnimDone = 0;
    SetCourseScene3D(scene);
    g_raceEnded = 0;
    g_raceTimeRemaining = MiniGame_GetTimerValue();
    last.x = last.y = last.z = 0.0f;
    PreloadEffectResources(1);
    PreloadEffectResources(9);
    PreloadEffectResources(0xA);
    course = (const float *)MiniGame_GetCourseData();
    if (course != 0) {
        target = *course;
    }
    timer = new TimerDisplay(target);
    gauge = new JumpGauge;
    grid = new LandingGrid("mario_coin.dat", "k_kira13.dat", &s_markerPos, s_gridX, s_gridY);
    coinIdx = 0;
    coinCount = 0;
    if (g_raceSound == 0) {
        g_raceSound = new RaceSound(1);
    }
    SetResourceLoadingFlag(1);
    InitRumbleController(0);
    SetRumbleOutput(0, 1);
    SetRumbleOutput(1, 1);
}

#include "game/RaceGameTeardown.h"

clCGameDN::~clCGameDN() {
    SetRumbleOutput(0, 0);
    SetRumbleOutput(1, 0);
    DestroyRumbleController();
    RaceSound_Destroy();
    Frame_SetHook(0, 0);
    delete grid;
    delete sim;
    if (jumpCam != 0) {
        delete jumpCam;
    }
    delete scene;
    delete lakitu;
    delete goalCam;
    SetPlayerCarObject(0);
    delete car;
    delete itemSlot;
    g_raceCamera = 0;
    if (shadow != 0) {
        delete shadow;
    }
    if (lights != 0) {
        ObjUnref(lights);
    }
    delete env;
    delete gauge;
    delete timer;
    delete hud;
    if (lines[2] != 0) {
        delete lines[2];
    }
    if (lines[1] != 0) {
        delete lines[1];
    }
    if (lines[0] != 0) {
        delete lines[0];
    }
    RaceGame_ReleaseManagers();
    SpriteHandle_ResetAll();
    SetResourceLoadingFlag(0);
    clRom_PurgeAll();
    teSingleton<clDrawManager>::DeleteInstance();
}

#include "game/types/Vec3c.h"
#include "game/types/mem_fns.h"
static inline float MultiplySpeed(float factor, float speed) { return factor * speed; }

/* The slow motion of a small hop: the kart's physics runs once every div
 * frames and its matrix, tyre spin and sway are interpolated in between
 * (step = 1 / div); it ends when the kart lands. */
void JumpGauge::Update(clCarObject *car) {
    if ((running || start) && car != 0) {
        Vec3c pos;
        float (*m)[4] = car->GetDriver()->GetKartRootMtx();
        pos.Set(m[0][3], m[1][3], m[2][3]);
        if (start == 1) {
            start = 0;
            if (!running && !landed) {
                running = 1;
                car->GetDriver()->animStep = step;
                car->GetDriver()->dt = step;
                {
                    float speed = car->GetDriver()->GetSpeed();
                    float factor = step;
                    factor = MultiplySpeed(factor, speed);
                    car->GetDriver()->speed = factor;
                }
                this->lift = -(98.67f * (1.0f - step));
            }
        }
        if (running == 1 && landed == 1) {
            start = 0;
            running = 0;
            landed = 0;
            car->physicsOn = 1;
            {
                KartDriver *r = car->GetDriver();
                r->animStep = 1.0f;
            }
            {
                KartDriver *r = car->GetDriver();
                r->dt = 1.0f;
            }
            {
                float speed = car->GetDriver()->GetSpeed();
                float factor = div;
                factor = MultiplySpeed(factor, speed);
                car->GetDriver()->speed = factor;
            }
            if (car->GetDriver()->ponytail != 0) {
                (car->GetDriver()->ponytail)->SetAnimSpeed(1.0f);
            }
            return;
        }
        if (++count >= div) {
            count = 0;
            float h = car->GetVisual()->GetSpinAngle();
            memcpy(&mtx, car->GetTransformMatrix(), 0x40);
            car->physicsOn = 1;
            car->FrameUpdate(0);
            car->physicsOn = 0;
            if (!car->IsAirborne()) {
                if (SoundMgr_IsActive(0x42) == 1) {
                    SoundMgr_FadeOut(0x42, 1);
                }
                landed = 1;
            }
            m = car->GetDriver()->GetKartRootMtx();
            float x = m[0][3];
            float y = m[1][3];
            float z = m[2][3];
            Matrix44 cur;
            memcpy(&cur, car->GetTransformMatrix(), 0x40);
            for (int i = 0; i < 16; i++) {
                delta.v[i] = step * (cur.v[i] - mtx.v[i]);
            }
            delta.m[3][0] = step * (x - pos.x);
            delta.m[3][1] = step * (y - pos.y);
            delta.m[3][2] = step * (z - pos.z);
            spin = step * (car->GetVisual()->GetSpinAngle() - h);
            {
                float lift = this->lift;
                KartDriver *r = car->GetDriver();
                r->swayPhase += lift;
            }
            if (car->GetDriver()->ponytail != 0) {
                (car->GetDriver()->ponytail)->SetAnimSpeed(step);
            }
        }
        float lift = this->lift;
        KartDriver *r = car->GetDriver();
        r->swayPhase += lift;
        mtx.m[3][0] = pos.x;
        mtx.m[3][1] = pos.y;
        mtx.m[3][2] = pos.z;
        for (int i = 0; i < 16; i++) {
            mtx.v[i] += delta.v[i];
        }
        car->SetMatrix(mtx.v);
        (car->GetDriver())->AddTireSpin(spin * count);
    }
}

extern "C" {
#include "game/SpriteGroupCreate.h"
}

static inline void TickSlot(GridSlot *s, float rise) {
    if (s->age >= 0) {
        s->y += rise;
        if (++s->age >= 10) {
            s->age = -1;
        }
    }
}

/* The coins won: one more cell appears every 10 frames (with a sound) while
 * pending > 0, sparkles and then turns into a spinning coin. Only when card
 * play is available. */
void LandingGrid::Update() {
    if (IsCardPlayAvailable()) {
        float rise = 0.3f;
        for (int i = 0; i < 15; i++) {
            for (int j = 0; j < 5; j++) {
                TickSlot(&cells[i].slots[j], rise);
            }
            if (cells[i].visible > 0) {
                cells[i].y -= 0.5f * LUTTrig_SinDeg(2.25f * cells[i].frame);
                cells[i].rot += 10.0f;
                cells[i].alpha = 1.0f - cells[i].frame / 40.0f;
                if ((cells[i].frame & 3) == 0) {
                    for (int j = 0; j < 5; j++) {
                        if (cells[i].slots[j].age < 0) {
                            cells[i].slots[j].age = 0;
                            cells[i].slots[j].x =
                                10.0f * LUT_Sin12Bit(360.0f * g_randTable64[sparkle]) + cells[i].x;
                            cells[i].slots[j].y =
                                5.0f * LUT_Sin12Bit(360.0f * g_randTable64[sparkle]) + cells[i].y;
                            if (++sparkle >= 64) {
                                sparkle = 0;
                            }
                            break;
                        }
                    }
                }
                if (cells[i].frame >= 50) {
                    cells2[i].visible = 1;
                    cells[i].visible = 0;
                }
                if (cells[i].frame < 300) {
                    cells[i].frame++;
                }
            }
            if (cells2[i].visible > 0) {
                if (cells2[i].frame < 40) {
                    cells2[i].alpha = cells2[i].frame / 40.0f;
                }
                cells2[i].rot = spin;
                if (cells2[i].frame < 300) {
                    cells2[i].frame++;
                }
            }
        }
        spin += 1.0f;
        if (spin > 360.0f) {
            spin -= 360.0f;
        }
        if (pending > 0 && delay <= 0) {
            cells[next].visible = 1;
            next++;
            pending--;
            delay = 10;
            if (SoundMgr_IsActive(0xAB) == 1) {
                SoundMgr_Stop(0xAB);
            }
            SoundMgr_PlaySE(0xAB);
        }
        if (delay > 0) {
            delay--;
        }
    }
}

extern "C" {

#include "game/Terrain.h"
#include "game/DrawEffectPoolFns.h"

#include "game/CoinMilage.h"
}

#include "game/MathInline.h"
class clScreenEffect;

inline float JDCamera::Wave() const { return LUTTrig_CosRad(0.017453292f * t); }

/* Takes a reference: by value, z * z lands in f1 and x * x in f2. */
static inline float Square(const float &a) { return a * a; }

/* HOP: the eye swings out to the side of the kart; FLIGHT: it waits at the
 * point PredictLanding chose; LANDED: it drifts on for 30 frames (easing out)
 * unless a wall is in the way. */
inline void JDCamera::UpdateJumpCamera() {
    Vec eye, at, pos, d;
    Vec save, hit, normal;
    switch (state) {
    case JDCAM_FOLLOW:
        break;
    case JDCAM_HOP: {
        float len;
        float r;

        cobj->GetInterest(&eye);
        cobj->GetEyePosition(&at);
        PSVECSubtract(&eye, &at, &d);
        len = sqrtf(Square(d.x) + Square(d.z));
        r = 1.4f * len;
        pos.x = r * LUTTrig_SinRad(1.570796f) + eye.x;
        pos.z = r * LUTTrig_CosRad(1.570796f) + eye.z;
        pos.y = eye.y;
        cobj->SetEyePosition(&pos);
        break;
    }
    case JDCAM_FLIGHT_START:
        state = JDCAM_FLIGHT;
        break;
    case JDCAM_FLIGHT:
        cobj->SetEyePosition(&this->pos);
        break;
    case JDCAM_LANDED:
        if (t < 90.0f) {
            float s;

            save = this->pos;
            s = Wave();
            this->pos.x += vel.x * s;
            this->pos.y += vel.y * s;
            this->pos.z += vel.z * s;
            t += 3.0f;
            if (Terrain_RaycastWall(&save, &this->pos, &hit, &normal) == 1) {
                this->pos = save;
                t = 90.0f;
            }
        }
        cobj->SetEyePosition(&this->pos);
        break;
    }
}

/* Shows value (the distance, up to 999) without leading zeros, and slides the
 * panel off to the left once exiting. */
inline void TimerDisplay::UpdateDigits() {
    int i;
    if (exiting == 1) {
        float k;

        if (slide >= 1.0f) {
            return;
        }
        k = -640.0f;
        slide += 0.1f;
        for (i = 0; i < 7; i++) {
            SpriteHandle_SetPos(digits[i], k * slide + g_jumpDistanceHudPos[i * 2],
                                g_jumpDistanceHudPos[i * 2 + 1]);
        }
    }
    {
        int value = this->value;
        int hundreds = value / 100 % 10;
        int tens = value / 10 % 10;
        int ones = value % 10;
        int hundredsRes = RES_BLANK;
        int tensRes = hundredsRes;

        if (hundreds != 0) {
            hundredsRes = hundreds + RES_DN_DISTANCE_DIGIT_0;
            tensRes = tens + RES_DN_DISTANCE_DIGIT_0;
        } else if (tens != 0) {
            tensRes = tens + RES_DN_DISTANCE_DIGIT_0;
        }
        SpriteLayer_SetResource(digits[1], hundredsRes);
        SpriteLayer_SetResource(digits[2], tensRes);
        SpriteLayer_SetResource(digits[3], ones + RES_DN_DISTANCE_DIGIT_0);
    }
    {
        int j;
        for (j = 0; j < 7; j++) {
            SpriteHandle_RecomputeCull(digits[j]);
        }
    }
}

/* The mode's frame. The time limit runs only until the flight and runs slow
 * during a hop. After the end: the result and coins are shown and saved, and
 * the mode returns the next scene once the result overlay is done (-2 until then). */
int clCGameDN::Update() {
    int i;
    Vec eye, interest;

    if (ready == 0) {
        ready = 1;
    }
    GetRaceContextPtr()->PerFrameUpdate();
    gauge->Update(car);
    itemSlot->Update(ready);
    HandlePhysics();
    ClSound_UpdateListenerFromCourseCamera();
    jumpCam->UpdateJumpCamera();
    lakitu->UpdateCountdown();
    env->UpdateAndCullZones_Timed();
    if (g_raceEnded == 0) {
        UpdateGameplay();
    }
    scene->GetEyePosition(&eye);
    scene->GetInterest(&interest);
    ItemObjectManager_Update();
    VfxSlotMgr_Update(eye, interest);
    if (IsRaceStarted() == 1 && g_raceEnded != 1 && state < STATE_FLIGHT && g_raceTimeRemaining >= 0.0f) {
        if (gauge->running == 0) {
            g_raceTimeRemaining = g_raceTimeRemaining - 0.016666668f;
        } else {
            g_raceTimeRemaining = g_raceTimeRemaining - 0.016666668f * gauge->step;
        }
        if (g_raceTimeRemaining < 0.0f) {
            g_raceTimeRemaining = 0.0f;
            g_raceEnded = 1;
        }
    }
    grid->Update();
    hud->SetTimeLeft(g_raceTimeRemaining);
    hud->SetSpeedPercent(100.0f * car->GetSpeedRatio());
    hud->SetKartSpeed(car->GetCurrentSpeed());
    hud->FrameUpdate();
    timer->UpdateDigits();
    RumbleUpdate();
    teSingleton<clScreenEffect>::GetInstance()->Tick();
    if (g_raceEnded == 1) {
        if (endDelay > 0) {
            endDelay--;
        } else {
            if (resultFrames == 0) {
                float distance;
                int ok;

                if (coinCount > 15) {
                    coinCount = 15;
                }
                grid->pending = coinCount - grid->next;
                SetChallengeCoins(coinCount);
                ok = MiniGame_GetTargetDistance();
                distance = this->distance;
                ok = distance >= (float)ok;
                if (reached != 0) {
                    hud->ShowChallengeResult(1, CalcResultText(1, ok), (int)distance);
                    car->GetDriver()->ResetOnGoal();
                } else {
                    hud->ShowChallengeResult(0, CalcResultText(0, ok), (int)distance);
                    car->GetDriver()->ResetOnTimeout();
                }
                SaveResult(coinCount, reached);
                {
                    TimerDisplay *t = timer;
                    t->slide = 0.0f;
                    t->exiting = 1;
                }
                scene->SetMode(CAMERA_ORBIT);
                g_lakituStartAnimDone = 0;
            } else if (hud->ResultOverlayDone()) {
                return TransitionToResult();
            }
            resultFrames++;
        }
    }
    if (g_raceSound) {
        g_raceSound->Update();
    }
    return -2;
}

struct DrawMan;
struct TransitionEffect;
struct ItemBoxManager;

extern "C" {
#include "game/TransparentDraw.h"
#include "game/CourseEnvironment.h"
class clItemBoxManager;
#include "game/types/teSingleton.h"
class clDrawManager;
#include "sysdolphin/baselib/state.h"
}

inline void LandingGrid::DrawDigit(GridCell *g) {
    GridCell *h = g;
    markers[0]->SetScreenPos(h->x, g->y);
    markers[0]->SetRotationY(0.017453292f * h->rot);
    markers[0]->SetAlpha(h->alpha);
    markers[0]->Draw();
    for (int i = 0; i < 5; i++) {
        GridSlot *t = &h->slots[i];
        if (t->age >= 0) {
            markers[1]->SetScreenPos(t->x, t->y);
            markers[1]->SetAlpha(1.0f - (float)t->age / 10.0f);
            markers[1]->Draw();
        }
    }
}

#include "game/SceneDrawInline.h"

void clCGameDN::Draw() {
    if (ready) {
        if (scene->Ready() == 1) {
            teSingleton<clDrawManager>::GetInstance()->ResetBuckets();
            teSingleton<clDrawManager>::GetInstance()->SetMaxClipZ(2000.0f);
            Scene_DrawTransparentAndFog(&scene);
            car->Render(0);
            lakitu->RenderJObjIfWithinRange();
            env->RenderObjects_Timed();
            itemSlot->Draw();
            teSingleton<clItemBoxManager>::GetInstance()->Draw();
            env->RenderSubsystemPass2_Timed();
            Scene_DrawItemsAndFlush();
            env->RenderSubsystemPass4_Timed();
            teSingleton<clScreenEffect>::GetInstance()->RenderPass(SCREENFX_IRIS);
            teSingleton<clScreenEffect>::GetInstance()->RenderPass(SCREENFX_SHAKE);
            hud->DrawMasked(g_hudPartMask14 | g_hudPartMask6);
            scene->Render();
        }
        int i;
        LandingGrid *d = grid;
        if (IsCardPlayAvailable()) {
            for (i = 0; i < 15; i++) {
                if (d->cells[i].visible) {
                    d->DrawDigit(&d->cells[i]);
                }
                if (d->cells2[i].visible) {
                    d->DrawDigit(&d->cells2[i]);
                }
            }
        }
        hud->DrawMasked(g_hudPartMask16);
        hud->DrawAll();
        teSingleton<clScreenEffect>::GetInstance()->RenderPass(SCREENFX_FADE);
        HSD_StateInvalidate(0x7F);
    }
}

/* Per-frame physics (0x80211550), gameplay state machine (0x80210CD4) and
 * landing prediction (0x80210A50). */
extern "C" {
struct InputManager;
#include "game/InputMgr.h"
#include "game/ChallengeGoalCamera.h"
#include "game/MtxTranslationInline.h"
}

static inline float WrapAngle(float a) {
    while (a >= 360.0f) {
        a -= 360.0f;
    }
    while (a < 0.0f) {
        a += 360.0f;
    }
    return a;
}

/* Whether the kart is on the far side of the goal line (along its normal). */
static inline unsigned char IsInFront(GoalLine *goal, float (*mtx)[4]) {
    Vec pos = {0.0f, 0.0f, 0.0f};
    Vec d;

    pos.x = mtx[0][3];
    pos.z = mtx[2][3];
    PSVECSubtract(&pos, goal->pts, &d);
    return PSVECDotProduct(&d, &goal->normal) > 0.0f ? 1 : 0;
}

inline unsigned char Rect::InRect(const XZ &p) const {
    if (p.x < minX) {
        return 0;
    }
    if (p.x > maxX) {
        return 0;
    }
    if (p.z < minZ) {
        return 0;
    }
    if (p.z > maxZ) {
        return 0;
    }
    return 1;
}

static inline unsigned char InStartZone(float (*mtx)[4]) {
    XZ p = {0.0f, 0.0f};

    p.x = mtx[0][3];
    p.z = mtx[2][3];
    return g_jumpDistanceStartZone.InRect(p);
}

/* The kart's input: the player drives until the hop; in the air nothing; after
 * landing it is steered straight on (toward 180 degrees, or 0 on the reverse
 * course) speeding up; past the last line it rolls to a stop. An item press
 * gives a boost. Note: every goalSteer branch gives 0. */
void clCGameDN::HandlePhysics() {
    bool braking;
    int buttons;
    GoalLine *goal;
    clInputInterface *pad;
    float steer;
    float brake;
    float accel;
    float goalSteer;
    float (*mtx)[4];

    pad = GetInputManager()->GetPlayer(0);
    if (g_raceEnded != 1 && state < STATE_HOP) {
        steer = pad->GetSteering();
        brake = pad->GetBrake();
        if (g_autoAccelerate == 0) {
            accel = pad->GetAccelerator();
        } else {
            accel = 0.8f;
        }
        braking = false;
        if (accel < 0.1f && brake < 0.1f && IsRaceStarted()) {
            braking = true;
        }
        if (HandleBrakeInput(braking) == 1) {
            accel = 1.0f;
        }
        car->ApplyInput(steer, accel, brake, IsRaceStarted());
        buttons = 0;
        if (IsRaceStarted() == 1) {
            buttons = pad->GetPressed(0xE7FF);
            if (Input_IsItemButtonPressed(pad->GetPressed(0xE3FF)) && car->GetDriver()->UseItem(0, 0)) {
                car->ApplyBoost(5, 3.0f);
                itemSlot->SetItem(-1, 0);
                SetRumbleOutput(0, 0);
                SetRumbleOutput(1, 0);
            }
        }
        car->FrameUpdate(buttons);
        car->UpdateCamera(scene, 0);
    } else if (state == STATE_HOP || state == STATE_FLIGHT) {
        car->ApplyInput(0.0f, 0.0f, 0.0f, 1);
        car->FrameUpdate(0);
        car->UpdateCamera(scene, 0);
    } else if (state == STATE_LANDED) {
        float heading;

        if (car->GetDriver()->GetVelocityMagnitude() > speed) {
            speed = car->GetDriver()->GetVelocityMagnitude();
        }
        steer = 0.0f;
        heading = car->movement->yaw;
        heading = WrapAngle(heading);
        if (g_reverseRoundFlag == 0) {
            if (heading <= 175.0f) {
                steer = -0.5f;
            } else if (heading >= 185.0f) {
                steer = 0.5f;
            }
        } else {
            if (heading <= 355.0f && heading >= 180.0f) {
                steer = -0.5f;
            } else if (heading >= 5.0f) {
                steer = 0.5f;
            }
        }
        car->ApplyInput(steer, speed, 0.0f, 1);
        car->FrameUpdate(0);
        car->UpdateCamera(scene, 0);
        if (speed < 0.8f) {
            speed += 0.02f;
        }
    } else if (state == STATE_STOPPING) {
        KartDriver *ro;

        goalSteer = 0.0f;
        ro = car->GetDriver();
        goal = lines[2];
        if (IsInFront(goal, ro->GetKartRootMtx()) == 1) {
            if (g_reverseRoundFlag == 0) {
                goalSteer = 0.0f;
                if (car->GetDriver()->GetVelocityPtr()->z > 0.0f) {
                    goalSteer = 0.0f;
                }
            } else {
                goalSteer = -0.0f;
                if (car->GetDriver()->GetVelocityPtr()->z < 0.0f) {
                    goalSteer = 0.0f;
                }
            }
        }
        car->ApplyInput(goalSteer, speed > 0.8f ? 0.8f : speed, 0.0f, 1);
        car->FrameUpdate(0);
        car->UpdateCamera(scene, 0);
        if (speed > 0.0f) {
            speed -= 0.02f;
        }
    } else {
        car->ApplyInput(0.0f, 0.0f, 0.0f, 1);
        car->FrameUpdate(0);
        ChallengeGoalCamera_Update(goalCam, scene, car->GetDriver()->GetKartRootMtx());
    }
    mtx = car->GetDriver()->GetKartRootMtx();
    {
        XZ p = {0.0f, 0.0f};

        p.x = mtx[0][3];
        p.z = mtx[2][3];
        if (((const Rect *)g_jumpDistanceGoalZone)->InRect(p) == 1) {
            pastGoal = 1;
        }
    }
}

/* Whether the airborne kart has left the start zone or is going backward:
 * then it is not a jump. */
inline unsigned char clCGameDN::IsLeaving() {
    KartDriver *ro = car->GetDriver();
    GoalLine *goal = lines[0];

    return InStartZone(ro->GetKartRootMtx()) == 0
               ? 1
               : (PSVECDotProduct(ro->GetVelocityPtr(), &goal->normal) < 0.0f ? 1 : 0);
}

static unsigned char AddDistance(clCGameDN *self);

/* DRIVE: a kart 6 above the ground inside the start zone hops (slow motion);
 * crossing the first goal line from the start zone starts the flight.
 * FLIGHT: the distance counts until it lands; LANDED -> STOPPING at the
 * second line; the game ends when the kart stands still. Without card play
 * the challenge is reached only when the distance beats the target. */
void clCGameDN::UpdateGameplay() {
    switch (state) {
    case STATE_DRIVE:
        if (car->IsAirborne() == 1) {
            if (IsLeaving() != 1) {
                float (*mtx)[4] = car->GetDriver()->GetKartRootMtx();
                Vec pos;
                float ground;

                Mtx_GetTranslation(&pos, mtx);
                ground = 0.0f;
                Terrain_GetGroundHeight(&pos, &ground, 0, 0);
                if (pos.y - ground >= 6.0f) {
                    JumpGauge *landing;

                    last = pos;
                    landing = gauge;
                    if (SoundMgr_IsActive(0x42) == 0) {
                        SoundMgr_PlaySE(0x42);
                        SoundMgr_SetVolumeScale(0x42, 0.8f);
                    }
                    landing->start = 1;
                    landing->count = landing->div;
                    jumpCam->state = JDCAM_HOP;
                    state = STATE_HOP;
                    launchTimer = 0.016666668f;
                }
            }
        } else {
            {
                KartDriver *ro;
                GoalLine *goal;

                if (pastGoal == 0) {
                    ro = car->GetDriver();
                    goal = lines[0];
                    if (IsInFront(goal, ro->GetKartRootMtx()) == 1) {
                        if (InStartZone(car->GetDriver()->GetKartRootMtx()) == 1) {
                            speed = car->GetDriver()->GetVelocityMagnitude();
                            PredictLanding();
                            jumpCam->state = JDCAM_FLIGHT_START;
                            state = STATE_FLIGHT;
                        }
                    }
                }
            }
        }
        break;
    case STATE_HOP:
        AddDistance(this);
        launchTimer += 0.016666668f;
        if (gauge->running == 0) {
            jumpCam->state = JDCAM_FOLLOW;
            launchTimer = 0.0f;
            state = STATE_DRIVE;
        }
        {
            KartDriver *ro;
            GoalLine *goal;

            if (pastGoal == 0) {
                ro = car->GetDriver();
                goal = lines[0];
                if (IsInFront(goal, ro->GetKartRootMtx()) == 1) {
                    if (InStartZone(car->GetDriver()->GetKartRootMtx()) == 1) {
                        speed = car->GetDriver()->GetVelocityMagnitude();
                        PredictLanding();
                        jumpCam->state = JDCAM_FLIGHT_START;
                        state = STATE_FLIGHT;
                    }
                }
            }
        }
        break;
    case STATE_FLIGHT:
        if (car->IsAirborne() == 0) {
            state = STATE_LANDED;
            jumpCam->state = JDCAM_LANDED;
            break;
        }
        AddDistance(this);
        break;
    case STATE_LANDED: {
        KartDriver *ro = car->GetDriver();
        GoalLine *goal = lines[1];

        if (IsInFront(goal, ro->GetKartRootMtx()) == 1) {
            state = STATE_STOPPING;
        }
        break;
    }
    case STATE_STOPPING:
        if (0.0f == car->GetDriver()->GetVelocityMagnitude()) {
            jumpCam->state = JDCAM_FOLLOW;
            g_raceEnded = 1;
            reached = 1;
            if (IsCardPlayAvailable() == 0) {
                reached = target < distance;
            }
            endDelay = 30;
            state = STATE_FINISHED;
        }
        break;
    case STATE_FINISHED:
        break;
    }
}

static inline float DistXZ(const Vec *a, const Vec *b) {
    return sqrtf((a->x - b->x) * (a->x - b->x) + (a->z - b->z) * (a->z - b->z));
}

/* Expanded in both places of UpdateGameplay that call it; the
 * stand-alone copy is still emitted (it numbers the sqrt doubles, 3.6f and 100.0f
 * in the float pool before the caller's 6.0f) and dropped by the linker.
 * Adds this frame's ground distance (3.6 / 100 per unit) and pays the next
 * coin step of the table once it is reached; 1 when it did. */
static unsigned char AddDistance(clCGameDN *self) {
    float (*mtx)[4] = self->car->GetDriver()->GetKartRootMtx();
    Vec pos;
    float len;
    int shown;
    TimerDisplay *display;
    CoinTable *tbl;

    Mtx_GetTranslation(&pos, mtx);
    len = DistXZ(&pos, &self->last);
    self->distance += 3.6f * len / 100.0f;
    self->last = pos;
    display = self->timer;
    shown = (int)self->distance;
    if (display->value != shown) {
        SoundMgr_PlaySE(0x1B);
    }
    display->value = shown;
    tbl = NokoNokoChallenge_GetCoinDivisor();
    if ((int)self->distance >= tbl->steps[self->coinIdx].threshold && tbl->steps[self->coinIdx].coins > 0) {
        self->coinCount = tbl->steps[self->coinIdx].coins;
        self->grid->pending = self->coinCount - self->grid->next;
        self->coinIdx++;
        return 1;
    }
    return 0;
}

/* Runs a copy of the kart's movement until it lands, and puts the flight
 * camera 50 to the side of that point (the other side if a wall is between).
 * Note: both branches give the camera the same drift. */
void clCGameDN::PredictLanding() {
    Vec land;
    Vec root;
    Vec dir;
    Vec tgt;
    Vec hitPos;
    Vec hitN;
    float (*m)[4];
    JDCamera *cam;
    unsigned char grounded;
    int i;
    float camX;
    float camZ;
    float camY;
    const float off = 50.0f;

    memcpy(sim, car->GetMovement(), sizeof(KartMovement));
    grounded = 0;
    for (i = 0; i < 0xFFFF; i++) {
        if (launchTimer < 1.0f) {
            launchTimer += 0.016666668f;
            if (launchTimer >= 1.0f) {
                sim->maxFallSpeed = 80.0f;
            }
        }
        sim->PhysicsStep(0.0f, 0.0f, 0.0f, 1);
        if (sim->hit == 1) {
            grounded = 1;
        }
        if (sim->airborne == 0) {
            break;
        }
    }
    land = sim->posXYZ;
    m = car->GetDriver()->GetKartRootMtx();
    Mtx_GetTranslation(&root, m);
    PSVECSubtract(&land, &root, &dir);
    dir.y = 0.0f;
    PSVECNormalize(&dir, &dir);
    tgt.x = off * dir.z + land.x;
    tgt.z = off * dir.x + land.z;
    tgt.y = 5.0f + land.y;
    if (grounded == 1) {
        tgt.z = off * -dir.x + land.z;
    }
    if (Terrain_RaycastWall(&root, &tgt, &hitPos, &hitN) == 1 ||
        Terrain_RaycastWall(&land, &tgt, &hitPos, &hitN) == 1) {
        tgt.x = off * -dir.z + land.x;
    }
    if (!grounded) {
        camX = 0.1f * (land.x - tgt.x);
        camY = 0.5f;
        camZ = 0.1f * (land.z - tgt.z);
    } else {
        camX = 0.1f * (land.x - tgt.x);
        camY = 0.5f;
        camZ = 0.1f * (land.z - tgt.z);
    }
    cam = jumpCam;
    cam->pos = tgt;
    cam->vel.x = camX;
    cam->vel.y = camY;
    cam->vel.z = camZ;
}
