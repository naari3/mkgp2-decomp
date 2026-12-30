/*
 * clCGameDN, the jump-distance minigame mode (types/clCGameDN.h): drive off
 * the ramp, and the distance flown past the goal line is scored and paid out
 * in coins. The constructor builds the player kart, camera, HUD, goal lines
 * and landing-grid objects; then Update, Draw, the per-frame physics, the
 * gameplay states and the landing prediction.
 */
#include "game/DegToRad.h"
#include "game/ChallengeGoalLine.h"
#include "game/ChallengeDrive.h"
#include "game/InputButtons.h"
#include "game/SoundIds.h"
#include "game/clJobRunner.h"
#include "game/types/KartVisual.h"
#include "game/LUT_Trig.h"
#include "game/DrawManagerFrame.h"
#include "game/SceneFog.h"
#include "game/clItemBoxManager.h"
#include "game/GameIds.h"
#include "game/HudManager.h"
#include "game/RaceSound.h"
#include "game/miyazakishare/DListUtil.h"
#include "game/Rumble.h"
#include "game/clsound/ClSound.h"
#include "game/HudPartMask.h"

#include "game/types/Vec.h"
#include "game/types/XZ.h"
#include "game/MiniGame.h"
#include "game/types/Rect.h"
#include "game/types/clInputInterface.h"
#include "game/types/ResCtrl.h"
#include "game/types/operator_new.h"

#include "game/ChallengeFrame.h"
#include "game/unused_zero.h"
#include "game/speed_curves.h"
#include "game/types/GoalLinePair.h"
#include "game/SoundOnceInline.h"
#include "game/types/Vec2.h"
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
#include "game/car.h"
#include "game/KartItem.h"
#include <dolphin/mtx.h>
#include "game/RaceSoundInline.h"
#include "game/PreloadEffectResources.h"
#include "game/types/KartDriver.h"
#include "game/CourseEnvironment.h"
#include "game/types/clShadow.h"
#include "game/types/clCarObject.h"
#include "game/RaceSelection.h"
#include "game/ItemSelectChildSprite.h"
#include "game/types/LakituStart.h"
#include "game/types/clCamera.h"
#include "game/ChallengeGoalCamera.h"
#include "game/KartMovement.h"
#include "game/types/clCGameDN.h"
#include "game/types/clCSModel.h"
#include "game/types/HSD_LObj.h"
#include "game/ItemObjectManager.h"
#include "game/BootDispatcher.h"
#include "game/types/clScreenEffect.h"
#include "game/ClRomTable_PurgeAll.h"
#include "game/SpriteHandle.h"
#include "game/RaceGameSetup.h"
#include "game/ChallengeSetup.h"
#include "game/RaceBeginInline.h"
#include "game/RaceGameTeardown.h"
#include "game/types/Vec3c.h"
#include "game/types/mem_fns.h"
#include "game/SpriteGroupCreate.h"
#include "game/Terrain.h"
#include "game/CoinMilage.h"
#include "game/MathInline.h"
#include "game/types/teSingleton.h"
#include "sysdolphin/baselib/state.h"
#include "game/SceneDrawInline.h"
#include "game/InputMgr.h"
#include "game/MtxTranslationInline.h"
#include "game/KeepWithin.h"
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

/* The screen positions of the HUD's seven sprites, in digits[] order. */
extern const Vec2 g_jumpDistanceHudPos[7] = {
    {330.0f, 63.25f}, {318.0f, 79.25f}, {358.0f, 79.25f}, {399.0f, 79.25f},
    {355.0f, 38.25f}, {380.0f, 38.25f}, {405.0f, 38.25f},
};

static const float s_gridX[5] = { 490.0f, 523.0f, 556.0f, 589.0f, 622.0f };
static const float s_gridY[3] = { 43.0f, 78.0f, 113.0f };
static const Vec s_markerPos = { 0.0f, 0.0f, -5.0f };
extern const Rect g_jumpDistanceStartZone = { 300.0f, -7500.0f, 1000.0f, -800.0f };
/* The goal zone, then three zeros nothing reads. */
struct GoalZone {
    Rect rect;
    float unused[3];
};
extern const GoalZone g_jumpDistanceGoalZone = { { 1900.0f, -7800.0f, 2100.0f, -7400.0f }, { 0.0f, 0.0f, 0.0f } };

struct clCamera;

/* PredictLanding steps a copy of the kart movement. */
struct SpriteHandle;
inline TimerDisplay::~TimerDisplay() {
    for (int i = 0; i < 7; i++) {
        SpriteHandle_Destroy(digits[i]);
    }
}

inline JDCamera::JDCamera(clCamera *scene) {
    state = 0;
    cobj = scene;
    pos.x = pos.y = pos.z = t = 0.0f;
    vel.x = vel.y = vel.z = 0.0f;
}

inline GoalLine::GoalLine(const GoalLinePair *pair) {
    pts = g_reverseRoundFlag == 0 ? pair->fwd : pair->rev;
    GoalLine_FindNormal(&pts[0], &pts[1], dir, normal);
}

inline JumpGauge::~JumpGauge() {
    SoundMgr_StopIfPlaying(SE_AMBIENCE_DN);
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
    delete models[0];
    delete models[1];
}

/* The coin and spark models and 15 empty places, 5 to a row. */
inline LandingGrid::LandingGrid(const char *m0, const char *m1, const Vec *pos, const float *xs, const float *ys) {
    models[0] = 0;
    next = 0;
    pending = 0;
    delay = 0;
    spin = 0.0f;
    sparkRnd = 0;
    models[0] = new clCSModel(m0, 1);
    models[0]->SetScreenScale(0.0f, 1.0f);
    models[0]->SetScale(0.015f, 0.015f, 0.015f);
    models[0]->SetPos(pos->x, pos->y, pos->z);
    models[1] = new clCSModel(m1, 1);
    models[1]->SetScreenScale(0.0f, 1.0f);
    models[1]->SetScale(0.015f, 0.015f, 0.015f);
    models[1]->SetPos(pos->x, pos->y, pos->z);
    for (int i = 0; i < 15; i++) {
        rising[i].x = settled[i].x = xs[i % 5];
        rising[i].y = settled[i].y = ys[i / 5];
        rising[i].rot = settled[i].rot = 0.0f;
        rising[i].alpha = settled[i].alpha = 0.0f;
        rising[i].frame = settled[i].frame = 0;
        rising[i].visible = settled[i].visible = 0;
        for (int k = 0; k < 5; k++) rising[i].sparks[k].age = settled[i].sparks[k].age = -1;
    }
}

/* int alpha and colour, as ItemAliasSprite.h and SpritePairOwner.h above */

/* The descriptor is reset through a null-checking helper. The check folds
 * away, but it splits the block, so the tens digit stays computed before
 * the reset call instead of being substituted into its use. */
static void ResetDesc(ResCtrl *rc) {
    if (rc) {
        rc->Clear();
    }
}

/* Part i of the display at its place on the screen. */
inline void TimerDisplay::CreatePart(ResCtrl &desc, int i) {
    desc.Show(g_jumpDistanceHudPos[i].x, g_jumpDistanceHudPos[i].y);
    digits[i] = desc.CreateHandle(4);
}

/* A smaller digit, for the distance to reach. */
inline void TimerDisplay::CreateDigit(ResCtrl &desc, int i, int resId) {
    desc.resId = resId;
    desc.Show(g_jumpDistanceHudPos[i].x, g_jumpDistanceHudPos[i].y);
    desc.scaleY = desc.scaleX = 0.7f;
    digits[i] = desc.CreateHandle(4);
}

/* The panel, the three digits of the distance flown (blank, blank, 0) and the
 * three of the distance to reach (input), all from one descriptor that is
 * reset in between. */
inline TimerDisplay::TimerDisplay(int input) {
    value = 0;
    target = input;
    exiting = 0;
    slide = 0.0f;
    ResCtrl desc;
    desc.resId = RES_DN_DISTANCE_PANEL;
    CreatePart(desc, 0);
    ResetDesc(&desc);
    desc.resId = RES_BLANK;
    CreatePart(desc, 1);
    CreatePart(desc, 2);
    ResetDesc(&desc);
    desc.resId = RES_DN_DISTANCE_DIGIT_0;
    CreatePart(desc, 3);
    int digit = (input / 100) % 10;
    ResetDesc(&desc);
    int id = RES_BLANK;
    if (digit != 0) {
        id = digit + RES_DN_DISTANCE_DIGIT_0;
    }
    CreateDigit(desc, 4, id);
    int tens = (input / 10) % 10;
    ResetDesc(&desc);
    CreateDigit(desc, 5, tens + RES_DN_DISTANCE_DIGIT_0);
    ResetDesc(&desc);
    CreateDigit(desc, 6, input % 10 + RES_DN_DISTANCE_DIGIT_0);
}

/* The course, the kart with its dash mushroom, the cameras, the three lines
 * along the way, the distance display and the landing grid. */
clCGameDN::clCGameDN() {
    Vec pos;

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
    for (int i = 0; i < 3; i++) {
        lines[i] = 0;
    }
    gauge = 0;
    jumpCam = 0;
    ready = 0;
    reached = false;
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
    ChallengeGame_CreateCourse(env, lights, shadow);
    g_kartStartSlot = GetKartStartSlot(GetDisplayBufferIndex());
    GetStartPosition(0, &pos.x, &pos.y, &pos.z);
    car =
        new clCarObject(GetDisplayBufferIndex(), GetChara(), pos.x, pos.z, GetCourseStartYaw(),
                        GetCcClass(), 0, 1, 7, 0, 0);
    car->SetPosition(&pos);
    ChallengeGame_MakeLocalKart(car);
    car->GetDriver()->EquipItem(ITEM_DASH_KINOKO);
    itemSlot = new ItemSelectChildSprite(0);
    itemSlot->SetItem(ITEM_DASH_KINOKO, 0);
    SetPlayerCarObject(car);
    g_playerRenderObj = car->GetDriver();
    ChallengeGame_CreateCameras(lakitu, scene, goalCam, 0.0f);
    sim = new KartMovement(*car->GetMovement());
    jumpCam = new JDCamera(scene);
    lines[0] = new GoalLine(&sGoalLine0);
    lines[1] = new GoalLine(&sGoalLine1);
    lines[2] = new GoalLine(&sGoalLine2);
    ChallengeGame_FinishView(&scene, &hud);
    ChallengeGame_BeginTimed(scene);
    last.x = last.y = last.z = 0.0f;
    PreloadEffectResources(FXSET_CUP_MR);
    PreloadRaceEffects();
    const float *course = (const float *)MiniGame_GetCourseData();
    if (course != 0) {
        target = *course;
    }
    timer = new TimerDisplay(target);
    gauge = new JumpGauge;
    grid = new LandingGrid("mario_coin.dat", "k_kira13.dat", &s_markerPos, s_gridX, s_gridY);
    coinIdx = 0;
    coinCount = 0;
    RaceSound_Create();
    SetResourceLoadingFlag(1);
    InitRumbleController(0);
    SetRumbleOutput(0, 1);
    SetRumbleOutput(1, 1);
}

clCGameDN::~clCGameDN() {
    StopRumble();
    DestroyRumbleController();
    RaceSound_Destroy();
    Frame_SetHook(0, 0);
    delete grid;
    delete sim;
    if (jumpCam != 0) {
        delete jumpCam;
    }
    ChallengeGame_DeleteCameras(lakitu, scene, goalCam);
    ChallengeGame_DeleteKart(car);
    delete itemSlot;
    ChallengeGame_DeleteCourse(env, lights, shadow);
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

/* The jump begins: the kart moves in slow motion. */
inline void JumpGauge::Begin(clCarObject *car) {
    if (start == 1) {
        start = 0;
        if (!running && !landed) {
            running = 1;
            car->GetDriver()->SetAnimStep(step);
            car->GetDriver()->SetAnimSpeed(step);
            car->GetDriver()->SetOutBlendStep(step * car->GetDriver()->GetOutBlendStep());
            lift = -(98.67f * (1.0f - step));
        }
    }
}

/* The slow motion of a small hop: the kart's physics runs once every div
 * frames and its matrix, tyre spin and sway are interpolated in between
 * (step = 1 / div); it ends when the kart lands. */
void JumpGauge::Update(clCarObject *car) {
    if ((running || start) && car != 0) {
        Vec3c pos;
        float (*m)[4] = car->GetDriver()->GetKartRootMtx();
        pos.Set(m[0][3], m[1][3], m[2][3]);
        Begin(car);
        if (running == 1 && landed == 1) {
            start = 0;
            running = 0;
            landed = 0;
            car->physicsOn = 1;
            car->GetDriver()->SetAnimStep(1.0f);
            car->GetDriver()->SetAnimSpeed(1.0f);
            car->GetDriver()->SetOutBlendStep(div * car->GetDriver()->GetOutBlendStep());
            if (car->GetDriver()->ponytail != 0) {
                car->GetDriver()->ponytail->SetAnimSpeed(1.0f);
            }
            return;
        }
        if (++count >= div) {
            count = 0;
            float before = car->GetVisual()->GetSpinAngle();
            memcpy(&mtx, car->GetTransformMatrix(), sizeof(mtx));
            car->physicsOn = 1;
            car->FrameUpdate(0);
            car->physicsOn = 0;
            if (!car->IsAirborne()) {
                if (SoundMgr_IsActive(SE_AMBIENCE_DN) == 1) {
                    SoundMgr_FadeOut(SE_AMBIENCE_DN, 1);
                }
                landed = 1;
            }
            m = car->GetDriver()->GetKartRootMtx();
            float x = m[0][3];
            float y = m[1][3];
            float z = m[2][3];
            Matrix44 cur;
            memcpy(&cur, car->GetTransformMatrix(), sizeof(cur));
            for (int i = 0; i < 16; i++) {
                delta.v[i] = step * (cur.v[i] - mtx.v[i]);
            }
            delta.m[3][0] = step * (x - pos.x);
            delta.m[3][1] = step * (y - pos.y);
            delta.m[3][2] = step * (z - pos.z);
            spin = step * (car->GetVisual()->GetSpinAngle() - before);
            car->GetDriver()->AddSway(lift);
            if (car->GetDriver()->ponytail != 0) {
                car->GetDriver()->ponytail->SetAnimSpeed(step);
            }
        }
        car->GetDriver()->AddSway(lift);
        mtx.m[3][0] = pos.x;
        mtx.m[3][1] = pos.y;
        mtx.m[3][2] = pos.z;
        for (int i = 0; i < 16; i++) {
            mtx.v[i] += delta.v[i];
        }
        car->SetMatrix(mtx.v);
        car->GetDriver()->AddTireSpin(spin * count);
    }
}

inline void CoinSpark::Tick(float rise) {
    if (age >= 0) {
        y += rise;
        if (++age >= 10) {
            age = -1;
        }
    }
}

/* The coins won: every 10 frames, while pending > 0, one more coin starts to
 * rise (with a sound), leaving a spark every 4 frames. It is gone after 40
 * frames; from frame 50 on the settled coin fades in at its place. Only when
 * card play is available. */
void LandingGrid::Update() {
    if (IsCardPlayAvailable()) {
        for (int i = 0; i < 15; i++) {
            for (int j = 0; j < 5; j++) {
                rising[i].sparks[j].Tick(0.3f);
            }
            if (rising[i].visible > 0) {
                rising[i].y -= 0.5f * LUTTrig_SinDeg(2.25f * rising[i].frame);
                rising[i].rot += 10.0f;
                rising[i].alpha = 1.0f - rising[i].frame / 40.0f;
                if ((rising[i].frame & 3) == 0) {
                    for (int j = 0; j < 5; j++) {
                        if (rising[i].sparks[j].age < 0) {
                            rising[i].sparks[j].age = 0;
                            rising[i].sparks[j].x =
                                10.0f * LUT_Sin12Bit(360.0f * g_randTable64[sparkRnd]) + rising[i].x;
                            rising[i].sparks[j].y =
                                5.0f * LUT_Sin12Bit(360.0f * g_randTable64[sparkRnd]) + rising[i].y;
                            StepRand64(sparkRnd);
                            break;
                        }
                    }
                }
                if (rising[i].frame >= 50) {
                    settled[i].visible = 1;
                    rising[i].visible = 0;
                }
                if (rising[i].frame < 300) {
                    rising[i].frame++;
                }
            }
            if (settled[i].visible > 0) {
                if (settled[i].frame < 40) {
                    settled[i].alpha = settled[i].frame / 40.0f;
                }
                settled[i].rot = spin;
                if (settled[i].frame < 300) {
                    settled[i].frame++;
                }
            }
        }
        spin += 1.0f;
        if (spin > 360.0f) {
            spin -= 360.0f;
        }
        if (pending > 0 && delay <= 0) {
            rising[next].visible = 1;
            next++;
            pending--;
            delay = 10;
            SoundMgr_Restart(SE_COIN);
        }
        if (delay > 0) {
            delay--;
        }
    }
}

class clScreenEffect;

inline float JDCamera::Wave() const { return LUTTrig_CosRad(MTXDegToRad(t)); }

/* Takes a reference: by value, z * z lands in f1 and x * x in f2. */
static float Square(const float &a) { return a * a; }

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
        cobj->GetInterest(&eye);
        cobj->GetEyePosition(&at);
        PSVECSubtract(&eye, &at, &d);
        float distance = 1.4f * sqrtf(Square(d.x) + Square(d.z));
        pos.x = distance * LUTTrig_SinRad(DEG_TO_RAD(90.0f)) + eye.x;
        pos.z = distance * LUTTrig_CosRad(DEG_TO_RAD(90.0f)) + eye.z;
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
            save = this->pos;
            float wave = Wave();
            this->pos.x += vel.x * wave;
            this->pos.y += vel.y * wave;
            this->pos.z += vel.z * wave;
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
    if (exiting == 1) {
        if (slide >= 1.0f) {
            return;
        }
        slide += 0.1f;
        for (int i = 0; i < 7; i++) {
            SpriteHandle_SetPos(digits[i], -640.0f * slide + g_jumpDistanceHudPos[i].x,
                                g_jumpDistanceHudPos[i].y);
        }
    }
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
    for (int i = 0; i < 7; i++) {
        SpriteHandle_RecomputeCull(digits[i]);
    }
}

/* Lets the counter slide out. */
inline void TimerDisplay::Exit() {
    slide = 0.0f;
    exiting = 1;
}

/* The clock runs, slower during the jump. */
inline void clCGameDN::CountTimeDown() {
    if (IsRaceStarted() == 1 && g_raceEnded != 1 && state < STATE_FLIGHT && g_raceTimeRemaining >= 0.0f) {
        if (gauge->running == 0) {
            g_raceTimeRemaining -= 1.0f / 60.0f;
        } else {
            g_raceTimeRemaining -= (1.0f / 60.0f) * gauge->step;
        }
        if (g_raceTimeRemaining < 0.0f) {
            g_raceTimeRemaining = 0.0f;
            g_raceEnded = 1;
        }
    }
}

/* The flight is over: hands out the coins and shows whether the target distance
 * was reached. */
inline void clCGameDN::ShowResult() {
    KeepAtMost(coinCount, 15);
    grid->pending = coinCount - grid->next;
    SetChallengeCoins(coinCount);
    int ok = MiniGame_GetTargetDistance();
    ok = distance >= (float)ok;
    if (reached) {
        hud->ShowChallengeResult(1, RecordResult(1, ok), (int)distance);
        car->GetDriver()->ResetOnGoal();
    } else {
        hud->ShowChallengeResult(0, RecordResult(0, ok), (int)distance);
        car->GetDriver()->ResetOnTimeout();
    }
    PlayResultSounds(coinCount, reached);
    timer->Exit();
    scene->SetMode(CAMERA_ORBIT);
    g_lakituStartAnimDone = 0;
}

/* The mode's frame. The time limit runs only until the flight and runs slow
 * during a hop. After the end: the result and coins are shown and saved, and
 * the mode returns the next scene once the result overlay is done (-2 until
 * then). */
int clCGameDN::Update() {
    Vec eye, interest;

    if (ready == 0) {
        ready = 1;
    }
    GetRaceContextPtr()->PerFrameUpdate();
    gauge->Update(car);
    itemSlot->Update(ready);
    HandlePhysics();
    clSound::updateListenerFromCourseCamera();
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
    CountTimeDown();
    grid->Update();
    Challenge_UpdateHud(hud, car);
    timer->UpdateDigits();
    RumbleUpdate();
    teSingleton<clScreenEffect>::GetInstance()->Tick();
    if (g_raceEnded == 1) {
        if (endDelay > 0) {
            endDelay--;
        } else {
            if (resultFrames == 0) {
                ShowResult();
            } else if (hud->ResultOverlayDone()) {
                return TransitionToResult();
            }
            resultFrames++;
        }
    }
    RaceSound_UpdateFrame();
    return FLOWJUMP_STAY;
}

struct TransitionEffect;

class clItemBoxManager;
class clDrawManager;

/* Draws a coin and its sparks, which fade over their 10 frames. */
inline void LandingGrid::DrawCoin(GridCoin *coin) {
    GridCoin *part = coin;
    models[0]->SetScreenPos(part->x, coin->y);
    models[0]->SetRotationY(MTXDegToRad(part->rot));
    models[0]->SetAlpha(part->alpha);
    models[0]->Draw();
    for (int i = 0; i < 5; i++) {
        CoinSpark *t = &part->sparks[i];
        if (t->age >= 0) {
            models[1]->SetScreenPos(t->x, t->y);
            models[1]->SetAlpha(1.0f - (float)t->age / 10.0f);
            models[1]->Draw();
        }
    }
}

/* The rising and the settled coins, on cabinets with cards. */
inline void LandingGrid::Draw() {
    if (IsCardPlayAvailable()) {
        for (int i = 0; i < 15; i++) {
            if (rising[i].visible) {
                DrawCoin(&rising[i]);
            }
            if (settled[i].visible) {
                DrawCoin(&settled[i]);
            }
        }
    }
}

void clCGameDN::Draw() {
    if (ready) {
        if (scene->Ready() == 1) {
            Challenge_BeginScene(scene);
            Challenge_DrawKartAndCourse(car, lakitu, env);
            itemSlot->Draw();
            teSingleton<clItemBoxManager>::GetInstance()->Draw();
            env->RenderSubsystemPass2_Timed();
            Scene_DrawItemsAndFlush();
            Challenge_DrawOverCourse(env);
            hud->DrawMasked(g_hudPartMask14 | g_hudPartMask6);
            scene->Render();
        }
        grid->Draw();
        Challenge_DrawHudAndFade(hud);
    }
}

/* Per-frame physics, gameplay state machine and landing prediction. */

/* To 0 up to 360 degrees. */
static float WrapAngle(float a) {
    while (a >= 360.0f) {
        a -= 360.0f;
    }
    while (a < 0.0f) {
        a += 360.0f;
    }
    return a;
}

/* Whether the kart is on the far side of the goal line (along its normal). */
inline unsigned char GoalLine::IsInFront(float (*mtx)[4]) {
    Vec pos = {0.0f, 0.0f, 0.0f};
    Vec offset;

    pos.x = mtx[0][3];
    pos.z = mtx[2][3];
    PSVECSubtract(&pos, pts, &offset);
    return PSVECDotProduct(&offset, &normal) > 0.0f ? 1 : 0;
}

/* Whether the kart is past the line. */
static inline unsigned char HasPassed(GoalLine *goal, KartDriver *ro) {
    return goal->IsInFront(ro->GetKartRootMtx());
}

/* Whether the point is inside the rectangle, edges included. */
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

static unsigned char InStartZone(float (*mtx)[4]) {
    XZ p = {0.0f, 0.0f};

    p.x = mtx[0][3];
    p.z = mtx[2][3];
    return g_jumpDistanceStartZone.InRect(p);
}

/* Steers back to the course's heading, within 5 degrees. */
static inline void SteerStraight(float heading, float &steer) {
    if (g_reverseRoundFlag == 0) {
        if (heading <= 175.0f) {
            steer = -0.5f;
        } else if (heading >= 185.0f) {
            steer = 0.5f;
        }
    } else if (heading <= 355.0f && heading >= 180.0f) {
        steer = -0.5f;
    } else if (heading >= 5.0f) {
        steer = 0.5f;
    }
}

/* The kart's input: the player drives until the hop; in the air nothing; after
 * landing it is steered straight on (toward 180 degrees, or 0 on the reverse
 * course) speeding up; past the last line it rolls to a stop. An item press
 * gives a boost. Note: every goalSteer branch gives 0. */
void clCGameDN::HandlePhysics() {
    float steer;
    float brake;
    float (*mtx)[4];

    clInputInterface *pad = GetInputManager()->GetPlayer(0);
    if (g_raceEnded != 1 && state < STATE_HOP) {
        steer = pad->GetSteering();
        brake = pad->GetBrake();
        float accel = Challenge_Accelerator(pad);
        if (HandleBrakeInput(Challenge_HoldsBrake(accel, brake)) == 1) {
            accel = 1.0f;
        }
        car->ApplyInput(steer, accel, brake, IsRaceStarted());
        int buttons = 0;
        if (IsRaceStarted() == 1) {
            buttons = pad->GetPressed(INPUT_ANY);
            if (Input_IsItemButtonPressed(pad->GetPressed(INPUT_ANY_BUT_CANCEL)) && car->GetDriver()->UseItem(0, 0)) {
                car->ApplyBoost(SPEEDCLASS_DASH, 3.0f);
                itemSlot->SetItem(-1, 0);
                StopRumble();
            }
        }
        car->FrameUpdate(buttons);
        car->UpdateCamera(scene, 0);
    } else if (state == STATE_HOP || state == STATE_FLIGHT) {
        car->ApplyInput(0.0f, 0.0f, 0.0f, 1);
        car->FrameUpdate(0);
        car->UpdateCamera(scene, 0);
    } else if (state == STATE_LANDED) {
        if (car->GetDriver()->GetVelocityMagnitude() > speed) {
            speed = car->GetDriver()->GetVelocityMagnitude();
        }
        steer = 0.0f;
        float heading = WrapAngle(car->movement->yaw);
        SteerStraight(heading, steer);
        car->ApplyInput(steer, speed, 0.0f, 1);
        car->FrameUpdate(0);
        car->UpdateCamera(scene, 0);
        if (speed < 0.8f) {
            speed += 0.02f;
        }
    } else if (state == STATE_STOPPING) {
        float goalSteer = 0.0f;
        if (HasPassed(lines[2], car->GetDriver()) == 1) {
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
        goalCam->Update(scene, car->GetDriver()->GetKartRootMtx());
    }
    mtx = car->GetDriver()->GetKartRootMtx();
    XZ p = {0.0f, 0.0f};

    p.x = mtx[0][3];
    p.z = mtx[2][3];
    if (g_jumpDistanceGoalZone.rect.InRect(p) == 1) {
        pastGoal = 1;
    }
}

/* Whether the airborne kart has left the start zone or is going backward:
 * then it is not a jump. */
inline unsigned char clCGameDN::IsLeaving() {
    KartDriver *driver = car->GetDriver();
    GoalLine *goal = lines[0];

    return InStartZone(driver->GetKartRootMtx()) == 0
               ? 1
               : (PSVECDotProduct(driver->GetVelocityPtr(), &goal->normal) < 0.0f ? 1 : 0);
}

/* Starts the gauge, with the wind's sound. */
inline void JumpGauge::Start() {
    if (SoundMgr_IsActive(SE_AMBIENCE_DN) == 0) {
        SoundMgr_PlaySE(SE_AMBIENCE_DN);
        SoundMgr_SetVolumeScale(SE_AMBIENCE_DN, 0.8f);
    }
    start = 1;
    count = div;
}

/* The kart leaves the ramp: keeps its speed and works out the landing. */
inline void clCGameDN::StartFlight() {
    speed = car->GetDriver()->GetVelocityMagnitude();
    PredictLanding();
    jumpCam->state = JDCAM_FLIGHT_START;
    state = STATE_FLIGHT;
}

/* Six or more above the ground the leap has begun: the clock slows down and
 * the jump camera takes over. */
inline void clCGameDN::CheckLeap() {
    float (*mtx)[4] = car->GetDriver()->GetKartRootMtx();
    Vec pos;

    Mtx_GetTranslation(&pos, mtx);
    float ground = 0.0f;
    Terrain_GetGroundHeight(&pos, &ground);
    if (pos.y - ground >= 6.0f) {
        last = pos;
        gauge->Start();
        jumpCam->state = JDCAM_HOP;
        state = STATE_HOP;
        launchTimer = 1.0f / 60.0f;
    }
}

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
                CheckLeap();
            }
        } else if (pastGoal == 0 && HasPassed(lines[0], car->GetDriver()) == 1) {
            if (InStartZone(car->GetDriver()->GetKartRootMtx()) == 1) {
                StartFlight();
            }
        }
        break;
    case STATE_HOP:
        AddDistance();
        launchTimer += 1.0f / 60.0f;
        if (gauge->running == 0) {
            jumpCam->state = JDCAM_FOLLOW;
            launchTimer = 0.0f;
            state = STATE_DRIVE;
        }
        if (pastGoal == 0 && HasPassed(lines[0], car->GetDriver()) == 1) {
            if (InStartZone(car->GetDriver()->GetKartRootMtx()) == 1) {
                StartFlight();
            }
        }
        break;
    case STATE_FLIGHT:
        if (car->IsAirborne() == 0) {
            state = STATE_LANDED;
            jumpCam->state = JDCAM_LANDED;
            break;
        }
        AddDistance();
        break;
    case STATE_LANDED:
        if (HasPassed(lines[1], car->GetDriver()) == 1) {
            state = STATE_STOPPING;
        }
        break;
    case STATE_STOPPING:
        if (car->GetDriver()->GetVelocityMagnitude() == 0.0f) {
            jumpCam->state = JDCAM_FOLLOW;
            g_raceEnded = 1;
            reached = true;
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

static float DistXZ(const Vec *from, const Vec *to) {
    return sqrtf((from->x - to->x) * (from->x - to->x) + (from->z - to->z) * (from->z - to->z));
}

/* Expanded in both places of UpdateGameplay that call it; the stand-alone copy
 * is still emitted (it numbers the sqrt doubles, 3.6f and 100.0f in the float
 * pool before the caller's 6.0f) and dropped by the linker. Adds this frame's
 * ground distance (3.6 / 100 per unit) and pays the next coin step of the table
 * once it is reached; 1 when it did. */
unsigned char clCGameDN::AddDistance() {
    float (*mtx)[4] = car->GetDriver()->GetKartRootMtx();
    Vec pos;
    int shown;

    Mtx_GetTranslation(&pos, mtx);
    distance += 3.6f * DistXZ(&pos, &last) / 100.0f;
    last = pos;
    TimerDisplay *display = timer;
    shown = (int)distance;
    if (display->value != shown) {
        SoundMgr_PlaySE(SE_NUMBER_CHANGE);
    }
    display->value = shown;
    CoinTable *tbl = MiniGame_GetCoinTable();
    if ((int)distance >= tbl->steps[coinIdx].threshold && tbl->steps[coinIdx].coins > 0) {
        coinCount = tbl->steps[coinIdx].coins;
        grid->pending = coinCount - grid->next;
        coinIdx++;
        return 1;
    }
    return 0;
}

/* Puts the camera at `at`, drifting by (vx, vy, vz) a frame. */
inline void JDCamera::Place(const Vec &at, float vx, float vy, float vz) {
    pos = at;
    SetVec(&vel, vx, vy, vz);
}

/* A second after the start the kart may fall at full speed. */
inline void clCGameDN::TickLaunch() {
    if (launchTimer < 1.0f) {
        launchTimer += 1.0f / 60.0f;
        if (launchTimer >= 1.0f) {
            sim->maxFallSpeed = 80.0f;
        }
    }
}

/* Runs a copy of the kart's movement until it lands, and puts the flight
 * camera 50 to the side of that point (the other side if a wall is between).
 * Note: both branches give the camera the same drift. */
void clCGameDN::PredictLanding() {
    Vec land;
    Vec root;
    Vec dir;
    Vec target;
    Vec hitPos;
    Vec hitN;
    float (*m)[4];
    float camX;
    float camZ;
    float camY;
    const float off = 50.0f;

    memcpy(sim, car->GetMovement(), sizeof(KartMovement));
    unsigned char grounded = 0;
    for (int i = 0; i < 0xFFFF; i++) {
        TickLaunch();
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
    target.x = off * dir.z + land.x;
    target.z = off * dir.x + land.z;
    target.y = 5.0f + land.y;
    if (grounded == 1) {
        target.z = off * -dir.x + land.z;
    }
    if (Terrain_RaycastWall(&root, &target, &hitPos, &hitN) == 1 ||
        Terrain_RaycastWall(&land, &target, &hitPos, &hitN) == 1) {
        target.x = off * -dir.z + land.x;
    }
    if (!grounded) {
        camX = 0.1f * (land.x - target.x);
        camY = 0.5f;
        camZ = 0.1f * (land.z - target.z);
    } else {
        camX = 0.1f * (land.x - target.x);
        camY = 0.5f;
        camZ = 0.1f * (land.z - target.z);
    }
    jumpCam->Place(target, camX, camY, camZ);
}
