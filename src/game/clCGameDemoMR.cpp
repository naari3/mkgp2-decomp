/*
 * 0x80126CC4..0x80127584: challenge demo that drives the kart past the
 * challenge object model (MH_challenge_obj.dat).
 */
#include "game/DemoKartScene.h"
#include "game/clJobRunner.h"
#include "game/types/KartDriver.h"
#include "game/types/InputManager.h"
#include "game/clNormal3D.h"
#include "game/DrawManagerFrame.h"
#include "game/MtxTranslationInline.h"
#include "game/types/clCGameDemoMR.h"
#include "game/JObjInline.h"
#include "game/types/math_fns.h"
#include "game/DemoSceneInline.h"

const char *g_challengeMapMHFile = "MH_challenge_map.dat";
const char *g_challengeDemoMHPlayerJoint = "MH_challenge_demo_player_set_joint";

/* Loads the challenge map with its camera, the challenge object and the
 * player's kart (a demo driver and visual) on the map's player joint. */
clCGameDemoMR::clCGameDemoMR() {
    first = 1;
    time = 0.0f;
    scene = 0;
    lightsOwner = -1;
    normal = 0;
    driver = 0;
    visual = 0;
    joint = 0;
    PSMTXIdentity(matrix);
    DemoScene_Load(scene, normal, g_challengeMapMHFile);
    DemoScene_CreateKart(driver, visual, matrix, 0);
    joint = normal->ResolveJointByName(g_challengeDemoMHPlayerJoint);
    ProcessSystemTick(0);
    obj = new clNormal3D("MH_challenge_obj.dat", 0);
    obj->SetAnimLoop();
    DemoScene_FinishSetup(&scene, &normal, &lightsOwner);
}

clCGameDemoMR::~clCGameDemoMR() {
    DemoScene_Detach(lightsOwner);
    delete scene;
    delete normal;
    delete obj;
    delete visual;
    delete driver;
    DemoScene_ReleaseManagers();
}

/* One frame: the map, camera and object at frame `time`, the kart moved to
 * the joint (scaled 1.45) and steered by how its path turns. Returns
 * SCENE_CHALLENGE after 260 frames or when INPUT_CANCEL skips the demo,
 * FLOWJUMP_STAY otherwise. */
int clCGameDemoMR::Update() {
    if (first) {
        first = 0;
    } else if ((time += 1.0f) >= 260.0f) {
        return SCENE_CHALLENGE;
    }
    DemoScene_Seek(normal, scene, time);
    obj->SetAnimFrame(time);
    obj->Exec();
    Vec prev;
    Mtx_GetTranslation(&prev, matrix);
    float angle = 0.0f;
    DemoScene_PlaceOnJoint(joint, matrix, 1.45f);
    Vec cur;
    Mtx_GetTranslation(&cur, matrix);
    Vec heading;
    PSVECSubtract(&cur, &prev, &heading);
    float dist = PSVECMag(&heading);
    if (dist != 0.0f && time > 0.0f) {
        Vec fwd;
        Mtx_GetAxisZ(&fwd, matrix);
        PSVECNormalize(&heading, &heading);
        PSVECNormalize(&fwd, &fwd);
        Vec turn;
        PSVECCrossProduct(&heading, &fwd, &turn);
        angle = 4.0f * asinf(turn.x + turn.y + turn.z);
    }
    DemoScene_DriveKart(driver, visual, angle, dist);
    Vec eye;
    Vec target;
    scene->GetEyePosition(&eye);
    scene->GetInterest(&target);
    ItemObjectManager_Update();
    VfxSlotMgr_Update(eye, target);
    return GetInputManager()->GetPlayer(0)->IsPressed(INPUT_CANCEL) ? SCENE_CHALLENGE : FLOWJUMP_STAY;
}

void clCGameDemoMR::Draw() {
    if (scene->Ready() == 1) {
        DemoScene_BeginDraw(&scene);
        normal->RenderJObjTree(7);
        obj->RenderJObjTree(7);
        driver->RenderTimed(KART_RENDER_ALL, 1);
        Scene_DrawItemsAndFlush();
        DemoScene_EndDraw(scene, time, 260.0f);
    }
}
