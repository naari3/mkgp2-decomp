/* clCGameDemoWC: the intro demo of the reverse-run challenge (clCGameWC).
 * The kart rides the demo map's player joint for 270 frames among the
 * cherry blossoms (clWCBlossom), playing the hand poses of
 * g_demoWCEventActions at g_demoWCEventFrames (0: hands down, 1 and 2: the
 * two wall-hit animations); INPUT_CANCEL skips it. This unit also
 * emits the weak copy of clACamera's destructor. */
#include "game/DemoKartScene.h"
#include "game/types/clJobRunner.h"
#include "game/types/InputManager.h"
#include "game/clNormal3D.h"
#include "game/DrawManagerFrame.h"
#include "game/types/clCGameDemo.h"
#include "game/types/clWCBlossom.h"
#include "game/types/clCGameDemoWC.h"
#include "game/JObjInline.h"
#include "game/KartItem.h"
#include "game/MtxTranslationInline.h"
extern "C" {
const char *g_challengeMapWCFile = "WC_challenge_map.dat";
const char *g_challengeDemoWCPlayerJoint = "challenge_demo_player_set_joint";
}
float g_demoWCEventFrames[6] = {0.0f,30.0f,120.0f,130.0f,220.0f,-1.0f};
int g_demoWCEventActions[6] = {0,2,0,1,2,0};
void clCGameDemo::Draw() {}
int clCGameDemo::Update() {}
/* Loads the challenge map with its camera, the blossoms and the player's
 * kart on the map's player joint. */
clCGameDemoWC::clCGameDemoWC() {
    first = 1;
    frame = 0.0f;
    scene = 0;
    drawHandle = -1;
    normal = 0;
    driver = 0;
    visual = 0;
    joint = 0;
    PSMTXIdentity(matrix);
    DemoScene_InitManagers();
    scene = new clACamera(g_challengeMapWCFile, -1.0f, 0.0f);
    scene->Start(0.0f, 1.0f);
    normal = new clNormal3D(g_challengeMapWCFile, 0);
    normal->SetAnimLoop(0.0f, 0, 1.0f, 0.0f, 0.0f);
    ProcessSystemTick(0);
    driver = new DemoDriver(g_characterId, matrix);
    visual = new KartVisual(0, driver, 0.0f, 0.0f, g_characterId, 0, 0.0f);
    joint = normal->ResolveJointByName(g_challengeDemoWCPlayerJoint);
    event = 0;
    blossom = new clWCBlossom;
    DemoScene_FinishSetup(&scene, &normal, &drawHandle);
}

inline void clACamera::SetSceneFrame(float frame) {
    DemoScene_SeekCamera(this, frame);
}

/* One frame: the map, camera and blossoms at frame `frame`, the kart on the
 * joint with the hand pose due at this frame. Returns SCENE_CHALLENGE after
 * 270 frames or when INPUT_CANCEL skips the demo, FLOWJUMP_STAY otherwise. */
int clCGameDemoWC::Update() {
    Vec previous, current, delta, eye, target;
    HSD_JObj *joint;
    if (first) {
        first = 0;
    } else {
        if (270.0f <= (frame += 1.0f)) {
            return SCENE_CHALLENGE;
        }
    }
    normal->SetAnimFrame(frame);
    normal->Exec();
    scene->SetSceneFrame(frame);
    scene->Tick(-1.0f);
    blossom->Update();
    Mtx_GetTranslation(&previous, matrix);
    PSMTXScale(matrix, 1.45f, 1.45f, 1.45f);
    joint = this->joint;
    HSD_JObjSetupMatrix(joint);
    PSMTXConcat(joint->mtx, matrix, matrix);
    Mtx_GetTranslation(&current, matrix);
    PSVECSubtract(&current, &previous, &delta);
    float distance = -1.0f * PSVECMag(&delta);
    if (0.0f <= g_demoWCEventFrames[event] && g_demoWCEventFrames[event] <= frame) {
        KartDriver *driver = this->driver;
        switch (g_demoWCEventActions[event]) {
        case 0:
            driver->ResetHoldPose();
            break;
        case 1:
            driver->SurpriseB();
            break;
        case 2:
            driver->SurpriseA();
            break;
        }
        event++;
    }
    this->driver->ItemStateMachine_Timed(0, 0.0f, 4.0f * 3.1415f / 180.0f * distance);
    visual->Tick(GetDisplayBufferIndex());
    scene->GetEyePosition(&eye);
    scene->GetInterest(&target);
    ItemObjectManager_Update();
    VfxSlotMgr_Update(eye, target);
    return GetInputManager()->GetPlayer(0)->IsPressed(INPUT_CANCEL) ? SCENE_CHALLENGE : FLOWJUMP_STAY;
}

void clCGameDemoWC::Draw() {
    if (scene->Ready() == 1) {
        DemoScene_BeginDraw(&scene);
        normal->RenderJObjTree(7);
        driver->RenderTimed(KART_RENDER_ALL, 1);
        blossom->Draw();
        Scene_DrawItemsAndFlush();
        DemoScene_DrawFade(&scene, frame, 270.0f);
        scene->Render();
        HSD_StateInvalidate(HSD_STATE_EVERY_GROUP);
    }
}

clCGameDemoWC::~clCGameDemoWC() {
    DemoScene_Detach(drawHandle);
    delete scene;
    delete normal;
    delete blossom;
    delete visual;
    delete driver;
    DemoScene_ReleaseManagers();
}

/* Empty debug hooks (called from clEzMenu with arguments); the original
 * bodies were compiled out. Last in the file, so -inline deferred emits
 * them first, at 0x800ADDA0. */
extern "C" void DebugHook_SetPhase(int phase) {
}

extern "C" void DebugHook_Flush() {
}

extern "C" void DebugHook_EzMenuDone(struct clEzMenu *) {
}
