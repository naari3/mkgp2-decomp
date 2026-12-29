/* clCGameWC, the challenge game of the WARIO STAGE (CUP_WC_CHALLENGE): the
 * kart drives backwards (clCarObject::SetReverse), with the camera turned
 * round, through a field of bananas to the goal line before time runs out.
 * The class's RTTI is emitted here. */
#include "game/DegToRad.h"
#include "game/types/ItemObject.h"
#include "game/MtxTranslationInline.h"
#include "game/DrawManagerFrame.h"
#include "game/ClRomTable_PurgeAll.h"
#include "game/ItemObjectManager.h"
#include "game/types/clCarObject.h"
#include "game/HudManager.h"
#include "game/GameIds.h"
#include "game/RaceSound.h"
#include "game/clsound/ClSound.h"
#include "game/HudPartMask.h"
#include "game/ChallengeGoalCamera.h"
#include "game/types/clCamera.h"
#include "game/types/clShadow.h"
#include "game/types/clCGame.h"
#include "game/types/operator_new.h"
#include "game/RaceContext.h"
#include "game/SceneDrawList.h"
#include "game/clRom.h"
#include "game/clGame.h"
#include "game/types/clScreenEffect.h"
#include "game/clDrawManager.h"
#include "game/clItemBoxManager.h"
#include "game/car.h"
#include "game/DrawEffectPoolFns.h"
#include "game/TransitionEffect.h"
#include "sysdolphin/baselib/state.h"
#include "game/types/Vec.h"
#include "game/types/Vec2.h"
#include "game/types/clInputInterface.h"
#include "game/types/BananaField.h"
#include "game/KartMovement.h"
#include "game/CourseEnvironment.h"
#include "game/InputMgr.h"
#include "game/KartItem.h"
#include "game/MathLib.h"
#include "game/MiniGame.h"
#include "game/CoinMilage.h"
#include "game/PathCursor.h"
#include <dolphin/mtx.h>
#include "game/DrawEffectPool.h"
#include "game/RaceClock.h"
#include "game/clGameMain.h"
#include "game/PreloadEffectResources.h"
#include "sysdolphin/baselib/lobj.h"
#include "sound/SoundChannels.h"
#include "game/RaceSelection.h"
#include "game/types/KartDriver.h"
#include "game/types/clCGameWC.h"
#include "game/BootDispatcher.h"
#include "game/types/teSingleton.h"
#include "game/RaceGameSetup.h"
#include "game/ChallengeInput.h"
#include "game/SceneDrawInline.h"
#include "game/RaceGameTeardown.h"
#include "game/ChallengeGoalLine.h"
#include "game/ChallengeSetup.h"
#include "game/ChallengeFrame.h"
#include "game/RaceSoundInline.h"
#include "game/SafeDelete.h"
#include "game/RaceBeginInline.h"

struct RaceSound; extern RaceSound *g_raceSound;

extern "C" {

extern const Vec2 g_reverseStartQuad[4] = {
    {1045.0f,-340.0f}, {913.4f,250.0f}, {650.0f,330.9f}, {650.0f,-150.0f}
};
Vec g_reverseChallengeCamEye;
Vec g_reverseChallengeCamInterest;
}

/* The edges of g_reverseStartQuad, each from its corner to the next. */
struct RCQuadEdges {
    Vec2 e[4];
    RCQuadEdges() {
        for (int i = 0; i < 3; i++) {
            e[i].x = g_reverseStartQuad[i + 1].x - g_reverseStartQuad[i].x;
            e[i].y = g_reverseStartQuad[i + 1].y - g_reverseStartQuad[i].y;
        }
        e[3].x = g_reverseStartQuad[0].x - g_reverseStartQuad[3].x;
        e[3].y = g_reverseStartQuad[0].y - g_reverseStartQuad[3].y;
    }
};

/* Whether p is inside g_reverseStartQuad seen from above. */
static unsigned char RC_InsideStartQuad(Vec *p, const RCQuadEdges &edges) {
    float dx = p->x - g_reverseStartQuad[1].x;
    float dz = -(p->z - g_reverseStartQuad[1].y);
    if (dz * edges.e[0].x + dx * edges.e[0].y > 0.0f) {
        return 0;
    }
    if (dz * edges.e[1].x + dx * edges.e[1].y > 0.0f) {
        return 0;
    }
    dx = p->x - g_reverseStartQuad[3].x;
    dz = -(p->z - g_reverseStartQuad[3].y);
    if (dz * edges.e[2].x + dx * edges.e[2].y > 0.0f) {
        return 0;
    }
    if (dz * edges.e[3].x + dx * edges.e[3].y > 0.0f) {
        return 0;
    }
    return 1;
}

/* Builds the challenge: course, light and shadow, the kart (driving
 * backwards) at the start, Lakitu, camera, HUD, the timer, the banana field
 * and the goal line. */
clCGameWC::clCGameWC() {
    Vec pos;

    RaceGame_InitManagers();
    ChallengeGame_CreateCourse(environment, lights, shadow);
    Vec3_Set(&pos, 0.0f, 0.0f, 0.0f);
    car = new clCarObject(GetDisplayBufferIndex(), GetChara(), pos.x, pos.z,
                          Angle_Wrap(GetCourseStartYaw() + DEG_TO_RAD(180.0f)), 0, 0, 1, 0, 0, 0);
    car->SetPosition(&pos);
    car->GetDriver()->EnableEffects();
    SetPlayerCarObject(car);
    ChallengeGame_CreateCameras(lakitu, scene, goalCam, 0.0f);
    ChallengeGame_FinishView(&scene, &hud);
    RaceGame_BeginWithCamera(scene);
    g_raceTimeRemaining = MiniGame_GetTimerValue();
    PreloadEffectResources(FXSET_CUP_MR);
    PreloadRaceEffects();
    started = 0;
    finished = 0;
    cleared = 0;
    resultFrame = 0;
    x48 = 0;
    banana = new BananaField(IsUraCourseFromSubMode());
    prevPos.x = 0.0f;
    prevPos.y = 0.0f;
    prevPos.z = 0.0f;
    car->SetReverse(1);
    dirLine = new ChallengeGoalLine(150.0f, 0.0f, -3100.0f, -150.0f, 0.0f, -3100.0f);
    edges = new RCQuadEdges;
    RaceSound_Create();
    SetResourceLoadingFlag(1);
}

/* One frame. Inside the start quad the game steers the kart round to face yaw
 * 170..190 at full throttle; the camera is turned 180 degrees about the kart;
 * a banana of the field hits it as an ITEM_BANANA would; the goal line or the
 * end of time ends it and pays coins for the time taken. Same frame as
 * clCGameYI::Update. */
/* The idle test is an inline helper: written in Update's body, its 0.1f is
 * CSE'd early and lands before 1.0f in .sdata2. */
int clCGameWC::Update() {
    ItemObject info;
    Vec pos;
    Vec eye;
    Vec at;
    Vec dir;
    Vec kartPos;
    Vec off;
    Vec delta;
    Vec cur;
    Vec p;
    float accel;
    float brake;
    float steer;
    float a;
    bool holding;

    if (started == 0) {
        started = 1;
    }
    GetRaceContextPtr()->PerFrameUpdate();
    clInputInterface *input = GetInputManager()->GetPlayer(0);
    if (g_raceEnded != 1) {
        if (g_autoAccelerate == 0) {
            a = input->GetAccelerator();
        } else {
            a = 0.8f;
        }
        accel = a;
        brake = input->GetBrake();
        steer = input->GetSteering();
        holding = false;
        if (Input_IsIdle(a, brake) && IsRaceStarted()) {
            holding = true;
        }
        if (HandleBrakeInput(holding) == 1) {
            accel = 1.0f;
        }
        Mtx44_GetTranslation_RowMajor(&pos, car->GetDriver()->GetKartRootMtx());
        if (RC_InsideStartQuad(&pos, *edges) == 1) {
            int yaw = car->movement->yaw;
            if (yaw < 0) {
                yaw = -yaw % 360 - 360;
            } else {
                yaw = yaw % 360;
            }
            if (yaw >= 0 && yaw < 170) {
                steer = 1.0f;
            }
            if (yaw > 190 && yaw < 360) {
                steer = -1.0f;
            }
            accel = 1.0f;
        }
        car->ApplyInput(steer, accel, brake, IsRaceStarted());
        car->FrameUpdate(0);
        car->UpdateCamera(scene, 0);
        scene->GetEyePosition(&eye);
        scene->GetInterest(&at);
        Vec3_Subtract_DestFirst(&dir, &at, &eye);
        Mtx44_GetTranslation_RowMajor(&kartPos, car->GetDriver()->GetKartRootMtx());
        Vec3_Subtract_DestFirst(&off, &eye, &kartPos);
        Vec2_RotateY(&off, &off, DEG_TO_RAD(180.0f));
        Vec3_Add_DestFirst(&eye, &kartPos, &off);
        Vec2_RotateY(&dir, &dir, DEG_TO_RAD(180.0f));
        Vec3_Add_DestFirst(&at, &eye, &dir);
        scene->SetEyePosition(&eye);
        scene->SetInterest(&at);
    } else {
        Challenge_CoastKart(car, 0.5f);
        goalCam->Update(scene, car->GetDriver()->GetKartRootMtx());
    }
    Challenge_UpdateSurroundings(lakitu, environment);
    float(*m)[4] = (float(*)[4])car->GetDriver()->GetKartRootMtx();
    Mtx_GetTranslation(&cur, m);
    PSVECSubtract(&cur, &prevPos, &delta);
    prevPos = cur;
    banana->CheckCollision(m, &delta);
    if (banana->hit) {
        memset(&info, 0, sizeof(info));
        info.position = cur;
        info.kind = ITEM_BANANA;
        car->HandleObstacleHit(
            &info);
    }
    if (finished == 0) {
        Mtx44_GetTranslation_RowMajor(&p, car->GetDriver()->GetKartRootMtx());
        if (dirLine->IsPassed(&p)) {
            cleared = 1;
            finished = 1;
            car->GetDriver()->ResetOnGoal();
        }
    }
    scene->GetEyePosition(&g_reverseChallengeCamEye);
    scene->GetInterest(&g_reverseChallengeCamInterest);
    ItemObjectManager_Update();
    VfxSlotMgr_Update(g_reverseChallengeCamEye, g_reverseChallengeCamInterest);
    if (IsRaceStarted() && finished == 0) {
        if (0.0f <= g_raceTimeRemaining) {
            g_raceTimeRemaining -= 1.0f / 60.0f;
            if (g_raceTimeRemaining < 0.0f) {
                g_raceTimeRemaining = 0.0f;
                finished = 1;
                car->GetDriver()->ResetOnTimeout();
            }
        }
    }
    Challenge_UpdateHud(hud, car);
    teSingleton<clScreenEffect>::GetInstance()->Tick();
    if (finished) {
        if (resultFrame == 0) {
            int t = (float)MiniGame_GetTimerValue() - g_raceTimeRemaining;
            int coins = 0;
            CoinTable *tbl = MiniGame_GetCoinTable();
            if (tbl != 0 && cleared == 1) {
                for (int i = 0; tbl->steps[i].coins > 0; i++) {
                    if (t <= tbl->steps[i].threshold) {
                        coins = tbl->steps[i].coins;
                        break;
                    }
                }
            }
            SetChallengeCoins(coins);
            if (cleared) {
                hud->ShowChallengeResult(1, CalcResultText(1, 0), (int)g_raceTimeRemaining);
                scene->SetMode(CAMERA_ORBIT);
            } else {
                hud->ShowChallengeResult(0, CalcResultText(0, 0), (int)g_raceTimeRemaining);
                scene->SetMode(CAMERA_ORBIT);
            }
            SaveResult(coins, cleared);
            g_raceEnded = 1;
            g_lakituStartAnimDone = 0;
        } else if (hud->ResultOverlayDone()) {
            return TransitionToResult();
        }
        resultFrame++;
    }
    RaceSound_UpdateFrame();
    return FLOWJUMP_STAY;
}

/* Draws the course, kart, Lakitu, items and bananas, then the HUD. */
void clCGameWC::Draw() {
    if (started) {
        if (scene->Ready() == 1) {
            Scene_BeginDraw(scene);
            Challenge_DrawKartAndCourse(car, lakitu, environment);
            environment->RenderSubsystemPass2_Timed();
            ItemObjectManager_Render();
            banana->Render();
            hud->DrawMasked(g_hudPartMask6);
            DrawEffect_TickAndCull();
            DrawManager_FlushFrame();
            environment->RenderSubsystemPass4_Timed();
            Challenge_DrawScreenEffects();
            hud->DrawMasked(g_hudPartMask14 | g_hudPartMask6);
            scene->Render();
        }
        Challenge_DrawHudAndFade(hud);
    }
}

/* Frees all of it again and purges the ROM cache. */
clCGameWC::~clCGameWC() {
    SAFE_DELETE(g_raceSound);
    Frame_SetHook(0, 0);
    ChallengeGame_DeleteCameras(lakitu, scene, goalCam);
    SetPlayerCarObject(0);
    delete car;
    ChallengeGame_DeleteCourse(environment, lights, shadow);
    delete hud;
    if (dirLine) {
        delete dirLine;
    }
    ChallengeGame_ReleaseAll();
}
