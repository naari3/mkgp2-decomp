/*
 * 0x80126CC4..0x80127584: challenge demo that drives the kart past the
 * challenge object model (MH_challenge_obj.dat).
 */
#include "game/DemoKartScene.h"
#include "game/types/clJobRunner.h"
#include "game/types/KartDriver.h"
#include "game/types/InputManager.h"
#include "game/clNormal3D.h"
#include "game/DrawManagerFrame.h"
#include "game/MtxTranslationInline.h"
#include "game/types/clCGameDemoMR.h"
#include "game/JObjInline.h"
#include "game/types/math_fns.h"

extern "C" {
const char *g_challengeMapMHFile = "MH_challenge_map.dat";
const char *g_challengeDemoMHPlayerJoint = "MH_challenge_demo_player_set_joint";
}

/* Loads the challenge map with its camera, the challenge object and the
 * player's kart (a demo driver and visual) on the map's player joint. */
clCGameDemoMR::clCGameDemoMR() {
    first = 1;
    time = 0.0f;
    scene = 0;
    drawHandle = -1;
    normal = 0;
    driver = 0;
    visual = 0;
    joint = 0;
    PSMTXIdentity(matrix);
    DemoScene_InitManagers();
    scene = new clACamera(g_challengeMapMHFile, -1.0f, 0.0f);
    scene->Start(0.0f, 1.0f);
    normal = new clNormal3D(g_challengeMapMHFile, 0);
    normal->SetAnimLoop(0.0f, 0, 1.0f, 0.0f, 0.0f);
    ProcessSystemTick(0);
    driver = new DemoDriver(g_characterId, matrix);
    visual = new KartVisual(0, driver, 0.0f, 0.0f, g_characterId, 0, 0.0f);
    joint = normal->ResolveJointByName(g_challengeDemoMHPlayerJoint);
    ProcessSystemTick(0);
    obj = new clNormal3D("MH_challenge_obj.dat", 0);
    obj->SetAnimLoop(0.0f, 0, 1.0f, 0.0f, 0.0f);
    DemoScene_FinishSetup(&scene, &normal, &drawHandle);
}

clCGameDemoMR::~clCGameDemoMR() {
    DemoScene_Detach(drawHandle);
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
    } else {
        if ((time += 1.0f) >= 260.0f) {
            return SCENE_CHALLENGE;
        }
    }
    normal->SetAnimFrame(time);
    normal->Exec();
    DemoScene_SeekCamera(scene, time);
    scene->Tick(-1.0f);
    obj->SetAnimFrame(time);
    obj->Exec();
    Vec prev;
    Mtx_GetTranslation(&prev, matrix);
    float angle = 0.0f;
    PSMTXScale(matrix, 1.45f, 1.45f, 1.45f);
    HSD_JObj *j = joint;
    HSD_JObjSetupMatrix(j);
    PSMTXConcat(j->mtx, matrix, matrix);
    Vec cur;
    Mtx_GetTranslation(&cur, matrix);
    Vec d;
    PSVECSubtract(&cur, &prev, &d);
    float dist = PSVECMag(&d);
    if (0.0f != dist && time > 0.0f) {
        Vec fwd;
        Mtx_GetAxisZ(&fwd, matrix);
        PSVECNormalize(&d, &d);
        PSVECNormalize(&fwd, &fwd);
        Vec c;
        PSVECCrossProduct(&d, &fwd, &c);
        angle = 4.0f * asinf(c.x + c.y + c.z);
    }
    driver->ItemStateMachine_Timed(0, angle, 4.0f * 3.1415f / 180.0f * dist);
    visual->Tick(GetDisplayBufferIndex());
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
        DemoScene_DrawFade(&scene, time, 260.0f);
        scene->Render();
        HSD_StateInvalidate(HSD_STATE_EVERY_GROUP);
    }
}
