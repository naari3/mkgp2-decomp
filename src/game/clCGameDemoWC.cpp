/* clCGameDemoWC: the intro demo of the reverse-run challenge (clCGameWC).
 * The kart rides the demo map's player joint for 270 frames among the
 * cherry blossoms (clWCBlossom), playing the hand poses of
 * g_demoWCEventActions at g_demoWCEventFrames (DemoWCAction); INPUT_CANCEL
 * skips it. This unit also emits the weak copy of clACamera's destructor. */
#include "game/DemoKartScene.h"
#include "game/clJobRunner.h"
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
/* What the driver does at each frame of g_demoWCEventFrames; a negative frame
 * ends the list. */
enum DemoWCAction {
    DEMOWC_HANDS_DOWN,
    DEMOWC_SURPRISE_B,
    DEMOWC_SURPRISE_A
};
float g_demoWCEventFrames[6] = { 0.0f, 30.0f, 120.0f, 130.0f, 220.0f, -1.0f };
int g_demoWCEventActions[6] = { DEMOWC_HANDS_DOWN, DEMOWC_SURPRISE_A, DEMOWC_HANDS_DOWN,
                                DEMOWC_SURPRISE_B, DEMOWC_SURPRISE_A, DEMOWC_HANDS_DOWN };
void clCGameDemo::Draw() {}
int clCGameDemo::Update() {}
/* Loads the challenge map with its camera, the blossoms and the player's
 * kart on the map's player joint. */
clCGameDemoWC::clCGameDemoWC() {
    first = 1;
    frame = 0.0f;
    scene = 0;
    lightsOwner = -1;
    normal = 0;
    driver = 0;
    visual = 0;
    joint = 0;
    PSMTXIdentity(matrix);
    DemoScene_Load(scene, normal, g_challengeMapWCFile);
    DemoScene_CreateKart(driver, visual, matrix, 0);
    joint = normal->ResolveJointByName(g_challengeDemoWCPlayerJoint);
    event = 0;
    blossom = new clWCBlossom;
    DemoScene_FinishSetup(&scene, &normal, &lightsOwner);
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
    } else if (270.0f <= (frame += 1.0f)) {
        return SCENE_CHALLENGE;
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
        case DEMOWC_HANDS_DOWN:
            driver->ResetHoldPose();
            break;
        case DEMOWC_SURPRISE_B:
            driver->SurpriseB();
            break;
        case DEMOWC_SURPRISE_A:
            driver->SurpriseA();
            break;
        }
        event++;
    }
    driver->ItemStateMachine_Timed(0, 0.0f, 4.0f * 3.1415f / 180.0f * distance);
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
        DemoScene_EndDraw(scene, frame, 270.0f);
    }
}

clCGameDemoWC::~clCGameDemoWC() {
    DemoScene_Detach(lightsOwner);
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
void DebugHook_SetPhase(int phase) {
}

void DebugHook_Flush() {
}

void DebugHook_EzMenuDone(struct clEzMenu *) {
}
