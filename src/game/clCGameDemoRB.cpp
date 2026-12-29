/*
 * 0x80127ECC..0x801287F8: the RB challenge demo: the kart follows
 * RL_demo_plyer_set_joint of the animated challenge map beside Robo Mario
 * (robo_mario_b.dat, robo_mario_w.dat on the ura course), steered by its
 * own turn, for 490 frames or until INPUT_CANCEL is pressed.
 */
#include "game/TerrainFlags.h"
#include "game/ItemEffectBusPrivate.h"
#include "game/DemoKartScene.h"
#include "game/types/clJobRunner.h"
#include "game/types/InputManager.h"
#include "game/clNormal3D.h"
#include "game/DrawManagerFrame.h"
#include "game/MtxTranslationInline.h"
#include "game/types/KartDriver.h"
#include "game/types/clCGameDemo.h"
#include "game/types/clCGameDemoRB.h"
#include "game/MiniGame.h"
#include "game/JObjInline.h"
#include "game/types/math_fns.h"

#include "game/types/KartVisual.h"
extern "C" {
extern const char *g_roboMarioBFile;
extern const char *g_roboMarioWFile;
extern const char *g_challengeMapRLFile;
extern const char *g_challengeDemoRLPlayerJoint;

const char *g_challengeMapRLFile = "RL_challenge_map.dat";
const char *g_challengeDemoRLPlayerJoint = "RL_demo_plyer_set_joint";
const char *g_roboMarioBFile = "robo_mario_b.dat";
const char *g_roboMarioWFile = "robo_mario_w.dat";
}

/* Loads the challenge map with its camera, Robo Mario (the white one on the
 * ura course) and the player's kart on the map's player joint. */
clCGameDemoRB::clCGameDemoRB() {
    first = 1;
    time = 0.0f;
    scene = 0;
    drawHandle = -1;
    normal = 0;
    obj = 0;
    driver = 0;
    visual = 0;
    PSMTXIdentity(matrix);
    joint = 0;
    DemoScene_InitManagers();
    scene = new clACamera(g_challengeMapRLFile, -1.0f, 0.0f);
    scene->Start(0.0f, 1.0f);
    normal = new clNormal3D(g_challengeMapRLFile, 0);
    normal->SetAnimLoop(0.0f, 0, 1.0f, 0.0f, 0.0f);
    ProcessSystemTick(0);
    driver = new DemoDriver(g_characterId, matrix);
    visual = new KartVisual(0, driver, 0.0f, 0.0f, g_characterId, 1, 0.0f);
    visual->ResetTireStrength(0.0f, 1.0f);
    visual->SetTerrainTypes(TERRAINF_ROAD, TERRAINF_ROAD);
    joint = normal->ResolveJointByName(g_challengeDemoRLPlayerJoint);
    ProcessSystemTick(0);
    if (IsUraCourseFromSubMode() == 0) {
        obj = new clNormal3D(g_roboMarioBFile, 0);
    } else {
        obj = new clNormal3D(g_roboMarioWFile, 0);
    }
    obj->SetAnimLoop(0.0f, 0, 1.0f, 0.0f, 0.0f);
    DemoScene_FinishSetup(&scene, &normal, &drawHandle);
}

clCGameDemoRB::~clCGameDemoRB() {
    DemoScene_Detach(drawHandle);
    delete scene;
    delete normal;
    delete obj;
    delete visual;
    delete driver;
    DemoScene_ReleaseManagers();
}

/* One frame: the map, camera and Robo Mario at frame `time`, the kart on the
 * joint, steered by its own turn. Returns SCENE_CHALLENGE after 490 frames or
 * when INPUT_CANCEL skips the demo, FLOWJUMP_STAY otherwise. */
int clCGameDemoRB::Update() {
    if (first) {
        first = 0;
    } else {
        if ((time += 1.0f) >= 490.0f) {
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
    driver->itemBus->SnapshotAndFullReset();
    driver->ItemStateMachine_Timed(0, angle, 4.0f * 3.1415f / 180.0f * dist);
    visual->Tick(GetDisplayBufferIndex());
    driver->itemBus->TickStruckFrames();
    Vec eye;
    Vec target;
    scene->GetEyePosition(&eye);
    scene->GetInterest(&target);
    ItemObjectManager_Update();
    VfxSlotMgr_Update(eye, target);
    return GetInputManager()->GetPlayer(0)->IsPressed(INPUT_CANCEL) ? SCENE_CHALLENGE : FLOWJUMP_STAY;
}

void clCGameDemoRB::Draw() {
    if (scene->Ready() == 1) {
        DemoScene_BeginDraw(&scene);
        normal->RenderJObjTree(7);
        driver->RenderTimed(KART_RENDER_ALL, 1);
        Scene_DrawItemsAndFlush();
        obj->RenderJObjTree(7);
        DemoScene_DrawFade(&scene, time, 490.0f);
        scene->Render();
        HSD_StateInvalidate(HSD_STATE_EVERY_GROUP);
    }
}
