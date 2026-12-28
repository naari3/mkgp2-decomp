/* 0x801341E4..0x8013558C: clCGamePC, the challenge game of the PAC-MAN STAGE
 * (CUP_PC_CHALLENGE, MiniGame_CreateByCupId): a run to the finish line through
 * obstacle gates, some with electric (biribiri) poles. */
#include "game/types/RaceSound.h"
#include "game/GameIds.h"
#include "game/DrawManagerFrame.h"
#include "game/types/clItemBoxManager.h"
#include "game/ClRomTable_PurgeAll.h"
#include "game/Scene3D.h"
#include "game/clNormal3D.h"
#include "game/types/clCarObject.h"
#include "game/types/clNormal3D.h"
#include "game/HudManager.h"
#include "game/types/clDrawManager.h"
#include "game/types/clScreenEffect.h"
#include "game/HudPartMask.h"
#include "game/types/size_t.h"
#include "game/BiribiriLand_private.h"
#include "game/singleton.h"
#include "game/CourseEnvironment.h"
#include "game/DrawEffectPoolFns.h"
#include "game/ItemObjectManager.h"
#include "game/types/ItemObject.h"
#include "game/car.h"
#include "game/TransitionEffect.h"
#include "game/TransparentDraw.h"
#include "game/clDrawManager.h"
#include "sysdolphin/baselib/state.h"
#include "game/speed_curves.h"
#include "game/SceneFog.h"
#include "game/RaceSound.h"
#include "game/miyazakishare/DListUtil.h"
#include "game/clsound/ClSound.h"
#include "game/types/LakituStart.h"
#include "game/types/ChallengeGoalCamera.h"
#include "game/types/clShadow.h"
#include "game/types/clCamera.h"
#include "game/types/CourseEnvironment.h"
#include "game/types/clJobRunner.h"
#include "game/types/clCGame.h"
#include "game/types/clCGamePC.h"
#include "game/types/clInputInterface.h"
#include "game/ChallengeGoalCamera.h"
#include "game/InputMgr.h"
#include "game/RaceContext.h"
#include "game/KartItem.h"
#include "game/MiniGame.h"
#include "game/types/CoinTable.h"
#include "game/CoinMilage.h"
#include "game/PathCursor.h"
#include "game/types/mtx_fns.h"
#include "game/types/mem_fns.h"
#include "game/clGame.h"
#include "game/types/KartModelFiles.h"
#include "game/types/teSingleton.h"
#include "game/RaceClock.h"
#include "game/SceneDrawInline.h"
#include "game/types/operator_new.h"
#include "game/SceneDrawList.h"
#include "game/BootDispatcher.h"
#include "game/clRom.h"
#include "game/RaceGameTeardown.h"
#include "sound/SoundChannels.h"
#include "game/clGameMain.h"
#include "sysdolphin/baselib/lobj.h"
#include "game/clItemBoxManager.h"
#include "game/PreloadEffectResources.h"
#include "game/RaceSelection.h"
#include "game/types/KartDriver.h"
#include "game/RaceGameSetup.h"
#include "game/MtxTranslationInline.h"
#include "game/ChallengeSetup.h"
extern "C" {

float g_biribiriGlowYOffset = -20.0f;

struct BiribiriObstacleDesc {
    Vec a;
    Vec b;
    float yaw;
    int model;
    unsigned char glow;
};

/* --- .rodata of this scene (0x80357B00..0x803580F8) --- */
/* Table at the start of this scene's .rodata (0x80357B00); no code reference. */

/* Model archives (referenced from the scene's .data table). */
/* Model archive table (the scene's .data). */
extern const char *g_biribiriObjFiles[7] = {
    "obj_red.dat", "obj_blue.dat", "obj_yellow.dat", "obj_pink.dat", "obj_purple.dat", "obj_UFO.dat", "packland_biribiri.dat",
};

/* Obstacle gates: two posts, gate yaw, post model, electric pole flag. */
extern const BiribiriObstacleDesc g_biribiriObstacles[BIRIBIRI_OBSTACLES] = {
    {{113.0f, 0.0f, -1700.0f}, {-113.0f, 0.0f, -1700.0f}, 0.0f, 0, 0},
    {{113.0f, 0.0f, -3900.0f}, {-113.0f, 0.0f, -3900.0f}, 0.0f, 1, 0},
    {{113.0f, 0.0f, -5800.0f}, {-113.0f, 0.0f, -5800.0f}, 0.0f, 2, 0},
    {{113.0f, 0.0f, -7400.0f}, {-113.0f, 0.0f, -7400.0f}, 0.0f, 3, 0},
    {{1450.0f, 0.0f, -8724.0f}, {1450.0f, 0.0f, -8950.0f}, -1.5707964f, 2, 0},
    {{2735.0f, 0.0f, -8724.0f}, {2735.0f, 0.0f, -8950.0f}, -1.5707964f, 0, 1},
    {{4035.0f, 0.0f, -8724.0f}, {4035.0f, 0.0f, -8950.0f}, -1.5707964f, 1, 0},
    {{5100.0f, 0.0f, -8724.0f}, {5100.0f, 0.0f, -8950.0f}, -1.5707964f, 3, 1},
    {{6000.0f, 0.0f, -8724.0f}, {6000.0f, 0.0f, -8950.0f}, -1.5707964f, 0, 1},
};

} /* extern "C" */

extern "C" {

/* BiribiriLand_UpdateObstacles (0x80134A8C): the obstacles' own update, an
 * inline function like their Draw, hit test and destroy helpers. It is too large to be expanded, so its one copy is emitted behind
 * its first user, clCGamePC::Update, while its two local initialisers are
 * written here, where it is parsed: ahead of the class names in .rodata. */

inline void BiribiriLand_UpdateObstacles(BiribiriObstacles *obs) {
    Vec nearest = { 0.0f, 0.0f, 0.0f };
    Vec camera = { 0.0f, 0.0f, 0.0f };
    Vec d;
    float best = -1.0f;
    float dist;
    unsigned int i;

    if (GetCourseScene3D() != 0) {
        GetCourseScene3D()->GetEyePosition(&camera);
    }
    for (i = 0; i < BIRIBIRI_OBSTACLES; i++) {
        float lift;
        obs->obstacles[i].phase += 1.0f;
        if (obs->obstacles[i].phase >= 120.0f) {
            obs->obstacles[i].phase = 0.0f;
        }
        lift = 0.0f;
        if (g_biribiriObstacles[i].glow) {
            lift = 5.0f * LUT_Sin12Bit(3.0f * obs->obstacles[i].phase) + 5.0f;
        }
        obs->obstacles[i].a = g_biribiriObstacles[i].a;
        obs->obstacles[i].b = g_biribiriObstacles[i].b;
        obs->obstacles[i].a.y += lift;
        obs->obstacles[i].b.y += lift;
        obs->obstacles[i].center.x = 0.5f * (obs->obstacles[i].a.x + obs->obstacles[i].b.x);
        obs->obstacles[i].center.y = 0.5f * (obs->obstacles[i].a.y + obs->obstacles[i].b.y) + 5.8f;
        obs->obstacles[i].center.z = 0.5f * (obs->obstacles[i].a.z + obs->obstacles[i].b.z);
        if (obs->obstacles[i].hit == 0) {
            if (best < 0.0f) {
                nearest = obs->obstacles[i].center;
                PSVECSubtract(&nearest, &camera, &d);
                best = PSVECSquareMag(&d);
            } else {
                PSVECSubtract(&obs->obstacles[i].center, &camera, &d);
                dist = PSVECSquareMag(&d);
                if (dist < best) {
                    best = dist;
                    nearest = obs->obstacles[i].center;
                }
            }
        }
    }
    obs->model[6]->Exec();
    if (dist >= 0.0f) {
        if (!SoundMgr_IsActive(0x91)) {
            SoundMgr_PlaySE(0x91);
        }
        SoundMgr_SetPos(0x91, &nearest);
    } else if (SoundMgr_IsActive(0x91)) {
        SoundMgr_Stop(0x91);
    }
}


/* === clCGamePC::Update === */
extern void BiribiriLand_UpdateObstacles(BiribiriObstacles *obs);
} /* extern "C" */

extern "C" {
struct InputManager;
/* clCGame.cpp's challenge helpers, as MiniGame.h declares them, except that
 * the brake flag is a bool here: this unit passes its condition directly
 * (no mask before the call), the others pass an int. */
struct clCGame;

class clScreenEffect;
class clDrawManager;
Vec g_biribiriCamEye;
Vec g_biribiriCamInterest;
}

/* The finish line: two end points, their direction and its normal. */
struct BLGoalLine {
    Vec a;
    Vec b;
    Vec dir;
    Vec normal;
    BLGoalLine() {
        a.x = 6249.4f;
        a.y = 0.0f;
        a.z = -8690.3f;
        b.x = 6249.4f;
        b.y = 0.0f;
        b.z = -8983.7f;
        PSVECSubtract(&b, &a, &dir);
        PSVECNormalize(&dir, &dir);
        normal.x = -dir.z;
        normal.y = dir.y;
        normal.z = dir.x;
    }
    unsigned char CheckGoal(Vec *pos);
};

extern "C" {

/* --- Lakitu archive (tail of the scene's .rodata) --- */

} /* extern "C" */

/* === clCGamePC::clCGamePC: C++ ctor (same template as clCGameWC::clCGameWC / clCGameRB::clCGameRB) === */

extern "C" {
extern const char *g_biribiriObjFiles[];
}

struct BLObstacles {
    clNormal3D *model[7];
    BiribiriObstacle obstacles[BIRIBIRI_OBSTACLES];
    BLObstacles() {
        int i;
        unsigned int j;
        for (i = 0; i < 7; i++) {
            model[i] = new clNormal3D(g_biribiriObjFiles[i], 0);
            if (i <= 5) {
                model[i]->SetJObjScaleXYZ(12.5f, 12.5f, 12.5f);
            }
        }
        model[6]->SetAnimLoop(0.0f, 0, 1.0f, 0.0f, 0.0f);
        for (j = 0; j < BIRIBIRI_OBSTACLES; j++) {
            Vec d;
            obstacles[j].a = g_biribiriObstacles[j].a;
            obstacles[j].b = g_biribiriObstacles[j].b;
            obstacles[j].center.x = 0.5f * (obstacles[j].a.x + obstacles[j].b.x);
            obstacles[j].center.y = 0.5f * (obstacles[j].a.y + obstacles[j].b.y) + 5.8f;
            obstacles[j].center.z = 0.5f * (obstacles[j].a.z + obstacles[j].b.z);
            d.x = obstacles[j].b.x - obstacles[j].a.x;
            d.y = obstacles[j].b.y - obstacles[j].a.y;
            d.z = obstacles[j].b.z - obstacles[j].a.z;
            PSVECNormalize(&d, &d);
            obstacles[j].direction.x = -d.z;
            obstacles[j].direction.y = d.y;
            obstacles[j].direction.z = d.x;
            obstacles[j].phase = 0.0f;
            obstacles[j].hit = 0;
        }
    }
};

/* ASSUMED, not in the target (matching_rules §0, dead-stripped user rule): never called. dynamic_cast builds the type
 * records while it is parsed, so the class names land here in .rodata, in
 * front of the Lakitu archive name, as in the target
 * (docs/notes/rtti_classes.md, clCGameDK precedent). It stands ahead of
 * Draw, the first function generated: "clCGame", the one name short enough
 * for .sdata2, is the first object of the unit's pool (0x806D7318), ahead
 * of Draw's 0x806D7320. */
static inline clCGamePC *clCGamePC_CheckType(clJobRunner *p) {
    return dynamic_cast<clCGamePC *>(p);
}

/* Builds the challenge: course, light and shadow, the player's kart at the
 * start, Lakitu, camera, HUD, the timer, the gates and the goal line. */
clCGamePC::clCGamePC() {
    Vec pos;

    car = 0;
    lakitu = 0;
    environment = 0;
    scene = 0;
    goalCamera = 0;
    shadow = 0;
    lights = 0;
    hud = 0;
    visible = 0;
    brake = 0;
    finished = 0;
    success = 0;
    resultTimer = 0;
    obstacles = 0;
    goal = 0;
    unused.x = 0.0f;
    unused.y = 0.0f;
    unused.z = 0.0f;
    RaceGame_InitManagers();
    environment = new CourseEnvironment;
    lights = HSD_LObjLoadDesc(GetCourseLightDesc());
    shadow = new clShadow(1000.0f, 0.1f, 0x100, 0x100, lights);
    RaceGame_StartWithCamera(&shadow);
    GetStartPosition(0, &pos.x, &pos.y, &pos.z);
    car = new clCarObject(GetDisplayBufferIndex(), GetChara(), pos.x, pos.z, GetCourseStartYaw(), 0, 0, 1, 3,
                          0, 0);
    car->SetPosition(&pos);
    {
        KartDriver *r = car->GetDriver();
        r->effectsEnabled = 1;
    }
    SetPlayerCarObject(car);
    lakitu = new LakituStart("jyugemu_start.dat", 0, 0.0f, 0.0f, 0.0f);
    scene = new clCamera(GetKartModelNameEntry(g_characterId, -1)->full);
    goalCamera = new ChallengeGoalCamera;
    ProcessSystemTick(0);
    ChallengeGame_WidenView(&scene);
    ChallengeGame_CreateHud(&hud);
    g_lakituStartAnimDone = 0;
    SetCourseScene3D(scene);
    g_raceEnded = 0;
    g_raceTimeRemaining = MiniGame_GetTimerValue();
    PreloadEffectResources(1);
    PreloadEffectResources(9);
    PreloadEffectResources(0xA);
    obstacles = (BiribiriObstacles *)new BLObstacles;
    goal = new BLGoalLine;
    if (g_raceSound == 0) {
        g_raceSound = new RaceSound(1);
    }
    SetResourceLoadingFlag(1);
}

/* ref_DEC follows the canonical HSD object.h inline. */
static inline int BiribiriRefDec(BiribiriLight *obj) {
    unsigned char unreferenced;
    if ((unreferenced = (obj->references == (unsigned short)0xFFFF))) {
        return unreferenced;
    }
    return obj->references-- == 0;
}

static inline void BiribiriLightDelete(BiribiriLight *obj) {
    if (obj) {
        obj->info->release(obj);
        obj->info->destroy(obj);
    }
}

static inline void BiribiriLightUnref(BiribiriLight *obj) {
    if (obj && BiribiriRefDec(obj)) {
        BiribiriLightDelete(obj);
    }
}

static inline void BiribiriCameraRelease(clShadow *camera) {
    if (camera) {
        delete camera;
    }
}

static inline void BiribiriDestroyObstacles(BiribiriObstacles *obstacles) {
    if (obstacles) {
        int i;
        for (i = 0; i < 7; i++) {
            delete obstacles->model[i];
        }
        delete obstacles;
    }
}

/* Frees all of it again (the car through its virtual destructor) and purges
 * the ROM cache. */
clCGamePC::~clCGamePC() {
    {
        if (g_raceSound) {
            delete g_raceSound;
            g_raceSound = 0;
        }
        Frame_SetHook(0, 0);
        delete this->scene;
        delete this->lakitu;
        delete this->goalCamera;
        SetPlayerCarObject(0);
        delete this->car;
        g_raceCamera = 0;
        BiribiriCameraRelease(this->shadow);
        if (this->lights) {
            BiribiriLightUnref(this->lights);
        }
        delete this->environment;
        delete this->hud;
        BiribiriDestroyObstacles(this->obstacles);
        if (this->goal) {
            delete this->goal;
        }
        RaceGame_ReleaseManagers();
        SetResourceLoadingFlag(0);
        clRom_PurgeAll();
        teSingleton<clDrawManager>::DeleteInstance();
    }
}

/* 1 when pos passes under the bar of a gate not touched yet, within 10 of
 * its line; marks that gate touched and plays sound 0x90. */
inline unsigned char BiribiriObstacles::CheckHit(Vec *pos) {
    unsigned int i;
    Vec d;

    for (i = 0; i < BIRIBIRI_OBSTACLES; i++) {
        if (obstacles[i].hit == 0) {
            float dot;
            PSVECSubtract(pos, &obstacles[i].a, &d);
            dot = PSVECDotProduct(&d, &obstacles[i].direction);
            if (dot < 10.0f && dot > (-10.0f) && pos->y < obstacles[i].center.y) {
                obstacles[i].hit = 1;
                SoundMgr_PlaySE(0x90);
                return 1;
            }
        }
    }
    return 0;
}

inline unsigned char BLGoalLine::CheckGoal(Vec *pos) {
    Vec d;

    PSVECSubtract(pos, &a, &d);
    return PSVECDotProduct(&d, &normal) > 0.0f;
}

/* One frame: drives the kart (slowed to half speed after the end), counts
 * the time down, zaps the kart as by ITEM_DENGEKI_STICK when it touches a
 * bar, and at the goal or when time runs out pays the coins for the time
 * taken and shows the result. */
int clCGamePC::Update() {
    clInputInterface *input;

    if (this->visible == 0) {
        this->visible = 1;
    }
    GetRaceContextPtr()->PerFrameUpdate();
    input = GetInputManager()->GetPlayer(0);
    if (g_raceEnded != 1) {
        float accelerator;
        float brake;
        if (g_autoAccelerate == 0) {
            accelerator = input->GetAccelerator();
        } else {
            accelerator = 0.8f;
        }
        brake = input->GetBrake();
        if (HandleBrakeInput(accelerator < 0.1f && brake < 0.1f && IsRaceStarted()) == 1) {
            accelerator = 1.0f;
        }
        this->car->ApplyInput(input->GetSteering(), accelerator, brake, IsRaceStarted());
        this->car->FrameUpdate(0);
        this->car->UpdateCamera(this->scene, 0);
    } else {
        this->car->ApplyInput(0.0f, 0.0f, 0.0f, 1);
        this->car->SetSpeedScale(0.5f);
        this->car->FrameUpdate(0);
        ChallengeGoalCamera_Update(this->goalCamera, this->scene, this->car->GetDriver()->GetKartRootMtx());
    }
    ClSound_UpdateListenerFromCourseCamera();
    this->lakitu->UpdateCountdown();
    this->environment->UpdateAndCullZones_Timed();
    BiribiriLand_UpdateObstacles(this->obstacles);
    if (this->finished == 0) {
        Vec pos;
        float(*mtx)[4] = this->car->GetDriver()->GetKartRootMtx();
        Mtx_GetTranslation(&pos, mtx);
        if (this->obstacles->CheckHit(&pos)) {
            ItemObject info;
            this->car->GetDriver()->ReactRear();
            memset(&info, 0, sizeof(info));
            info.position = pos;
            info.kind = ITEM_DENGEKI_STICK;
            this->car->HandleObstacleHit(
                &info);
        }
        if (this->goal->CheckGoal(&pos)) {
            this->success = 1;
            this->finished = 1;
            this->car->CancelEffects();
            this->car->GetDriver()->ResetOnGoal();
        }
    }
    this->scene->GetEyePosition(&g_biribiriCamEye);
    this->scene->GetInterest(&g_biribiriCamInterest);
    ItemObjectManager_Update();
    VfxSlotMgr_Update(g_biribiriCamEye, g_biribiriCamInterest);
    if (IsRaceStarted() && this->finished == 0 && g_raceTimeRemaining >= 0.0f) {
        g_raceTimeRemaining -= 0.016666668f;
        if (g_raceTimeRemaining < 0.0f) {
            g_raceTimeRemaining = 0.0f;
            this->finished = 1;
            this->car->CancelEffects();
            this->car->GetDriver()->ResetOnTimeout();
        }
    }
    this->hud->SetTimeLeft(g_raceTimeRemaining);
    this->hud->SetSpeedPercent(100.0f * this->car->GetSpeedRatio());
    this->hud->SetKartSpeed(this->car->GetCurrentSpeed());
    this->hud->FrameUpdate();
    teSingleton<clScreenEffect>::GetInstance()->Tick();
    if (this->finished) {
        if (this->resultTimer == 0) {
            int time;
            int coins;
            time = (int)(MiniGame_GetTimerValue() - g_raceTimeRemaining);
            coins = 0;
            CoinTable *ranks = NokoNokoChallenge_GetCoinDivisor();
            if (ranks != 0 && this->success == 1) {
                int i;
                for (i = 0; ranks->steps[i].coins > 0; i++) {
                    if (time <= ranks->steps[i].threshold) {
                        coins = ranks->steps[i].coins;
                        break;
                    }
                }
            }
            SetChallengeCoins(coins);
            if (this->success) {
                this->hud->ShowChallengeResult(1, CalcResultText(1, 0), (int)g_raceTimeRemaining);
                this->scene->SetMode(CAMERA_ORBIT);
            } else {
                this->hud->ShowChallengeResult(0, CalcResultText(0, 0), (int)g_raceTimeRemaining);
                this->scene->SetMode(CAMERA_ORBIT);
            }
            SaveResult(coins, this->success);
            g_raceEnded = 1;
            g_lakituStartAnimDone = 0;
        } else if (this->hud->ResultOverlayDone()) {
            return TransitionToResult();
        }
        this->resultTimer++;
    }
    if (g_raceSound) {
        g_raceSound->Update();
    }
    return -2;
}

/* Draws each gate's two poles (with their glow on the gates that have one)
 * and, until the kart has touched it, the electric bar between them. */
inline void BiribiriObstacles::DrawObstacles() {
    unsigned int i;

    for (i = 0; i < BIRIBIRI_OBSTACLES; i++) {
        int model = g_biribiriObstacles[i].model;
        float yaw = g_biribiriObstacles[i].yaw;
        if (model != 0) {
            yaw += 3.141592f;
        }
        this->model[model]->SetJObjPositionVec(&obstacles[i].a);
        this->model[model]->SetJObjRotationY(yaw);
        this->model[model]->RenderJObjTree(7);
        if (g_biribiriObstacles[i].glow) {
            this->model[5]->SetJObjPositionX(obstacles[i].a.x);
            this->model[5]->SetJObjPositionY(obstacles[i].a.y + g_biribiriGlowYOffset);
            this->model[5]->SetJObjPositionZ(obstacles[i].a.z);
            this->model[5]->SetJObjRotationY(yaw);
            this->model[5]->RenderJObjTree(7);
        }
        this->model[model]->SetJObjPositionVec(&obstacles[i].b);
        this->model[model]->SetJObjRotationY(yaw);
        this->model[model]->RenderJObjTree(7);
        if (g_biribiriObstacles[i].glow) {
            this->model[5]->SetJObjPositionX(obstacles[i].b.x);
            this->model[5]->SetJObjPositionY(obstacles[i].b.y + g_biribiriGlowYOffset);
            this->model[5]->SetJObjPositionZ(obstacles[i].b.z);
            this->model[5]->SetJObjRotationY(yaw);
            this->model[5]->RenderJObjTree(7);
        }
        if (obstacles[i].hit == 0) {
            this->model[6]->SetJObjPositionVec(&obstacles[i].center);
            this->model[6]->SetJObjRotationY(yaw);
            this->model[6]->RenderJObjTree(7);
        }
    }
}

/* Draws the course, kart, Lakitu, gates and items, then the HUD. */
void clCGamePC::Draw() {
    if (this->visible == 0) {
        return;
    }
    if (this->scene->Ready() == 1) {
        teSingleton<clDrawManager>::GetInstance()->ResetBuckets();
        Scene_DrawTransparentAndFog(&this->scene);
        this->car->Render(0);
        this->lakitu->RenderJObjIfWithinRange();
        this->environment->RenderObjects_Timed();
        this->environment->RenderSubsystemPass2_Timed();
        this->obstacles->DrawObstacles();
        Scene_DrawItemsAndFlush();
        this->environment->RenderSubsystemPass4_Timed();
        teSingleton<clScreenEffect>::GetInstance()->RenderPass(SCREENFX_IRIS);
        teSingleton<clScreenEffect>::GetInstance()->RenderPass(SCREENFX_SHAKE);
        this->scene->Render();
    }
    this->hud->DrawMasked(g_hudPartMask16);
    this->hud->DrawAll();
    teSingleton<clScreenEffect>::GetInstance()->RenderPass(SCREENFX_FADE);
    HSD_StateInvalidate(0x7f);
}
