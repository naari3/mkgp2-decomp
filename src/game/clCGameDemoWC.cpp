/* This unit emits the weak copy of clACamera's destructor. */
#include "game/DemoKartScene.h"
#include "game/types/InputManager.h"
#include "game/clNormal3D.h"
#include "game/DrawManagerFrame.h"
#include "game/types/clCGameDemo.h"
#include "game/singleton.h"
extern "C" {
const char *g_challengeMapWCFile = "WC_challenge_map.dat";
const char *g_challengeDemoWCPlayerJoint = "challenge_demo_player_set_joint";
#include "game/KartItem.h"
}
#include "game/types/clWCBlossom.h"
#include "game/types/clCGameDemoWC.h"
float g_demoWCEventFrames[6] = {0.0f,30.0f,120.0f,130.0f,220.0f,-1.0f};
int g_demoWCEventActions[6] = {0,2,0,1,2,0};
void clCGameDemo::Draw() {}
int clCGameDemo::Update() {}
clCGameDemoWC::clCGameDemoWC() {
    first = 1;
    frame = 0.0f;
    scene = 0;
    drawHandle = -1;
    normal = 0;
    driver = 0;
    tornado = 0;
    joint = 0;
    PSMTXIdentity(matrix);
    DemoScene_InitManagers();
    scene = new clACamera(g_challengeMapWCFile, -1.0f, 0.0f);
    scene->Start(0.0f, 1.0f);
    normal = new clNormal3D(g_challengeMapWCFile, 0);
    normal->SetAnimLoop(0.0f, 0, 1.0f, 0.0f, 0.0f);
    ProcessSystemTick(0);
    driver = new DemoDriver(g_characterId, matrix);
    tornado = new TornadoEffect(0, driver, 0.0f, 0.0f, g_characterId, 0, 0.0f);
    joint = normal->ResolveJointByName(g_challengeDemoWCPlayerJoint);
    event = 0;
    blossom = new clWCBlossom;
    DemoScene_FinishSetup(&scene, &normal, &drawHandle);
}

#include "game/JObjInline.h"
static inline void SceneSetFrame(clACamera *scene, float frame) {
    if (!(scene->frame < 0.0f) && !(frame < 0.0f)) {
        scene->restart = 1;
        scene->frame = frame;
    }
}

int clCGameDemoWC::Update() {
    Vec previous, current, delta, eye, target;
    float distance;
    HSD_JObj *joint;
    if (this->first) {
        this->first = 0;
    } else {
        if (270.0f <= (this->frame += 1.0f)) {
            return 15;
        }
    }
    this->normal->SetAnimFrame(this->frame);
    this->normal->Exec();
    SceneSetFrame(this->scene, this->frame);
    this->scene->Tick(-1.0f);
    this->blossom->Update();
    previous.x = this->matrix[0][3];
    previous.y = this->matrix[1][3];
    previous.z = this->matrix[2][3];
    PSMTXScale(this->matrix, 1.45f, 1.45f, 1.45f);
    joint = this->joint;
    HSD_JObjSetupMatrix(joint);
    PSMTXConcat(joint->mtx, this->matrix, this->matrix);
    current.x = this->matrix[0][3];
    current.y = this->matrix[1][3];
    current.z = this->matrix[2][3];
    PSVECSubtract(&current, &previous, &delta);
    distance = -1.0f * PSVECMag(&delta);
    if (0.0f <= g_demoWCEventFrames[this->event] && g_demoWCEventFrames[this->event] <= this->frame) {
        KartDriver *driver = this->driver;
        switch (g_demoWCEventActions[this->event]) {
        case 0:
            driver->CancelAndQueueDefault();
            break;
        case 1:
            driver->SetAnimWallHitB();
            break;
        case 2:
            driver->SetAnimWallHitA();
            break;
        }
        this->event++;
    }
    this->driver->ItemStateMachine_Timed(0, 0.0f, 0.06981111f * distance);
    TornadoEffect_Tick(this->tornado, GetDisplayBufferIndex());
    this->scene->GetEyePosition(&eye);
    this->scene->GetInterest(&target);
    ItemObjectManager_Update();
    VfxSlotMgr_Update(eye, target);
    return GetInputManager()->GetPlayer(0)->IsPressed(0x400) ? 15 : -2;
}

static inline float Clamp(float v, float lo, float hi) {
    if (v < lo) {
        return lo;
    }
    if (v > hi) {
        return hi;
    }
    return v;
}

void clCGameDemoWC::Draw() {
    unsigned char alpha;
    float frame;
    if (this->scene->Ready() == 1) {
        DemoScene_BeginDraw(&this->scene);
        this->normal->RenderJObjTree(7);
        this->driver->RenderTimed(0, 1);
        this->blossom->Draw();
        Scene_DrawItemsAndFlush();
        alpha = 0;
        frame = this->frame;
        if (frame < 30.0f) {
            alpha = 255.0f - 255.0f * Clamp(frame / 30.0f, 0.0f, 1.0f);
        }
        if (frame > 240.0f) {
            alpha = 255.0f - 255.0f * Clamp((270.0f - frame) / 30.0f, 0.0f, 1.0f);
        }
        if (alpha) {
            DebugDraw_ScreenFill(this->scene, 0, 0, 0, alpha, 0, 1.0f);
        }
        this->scene->Render();
        HSD_StateInvalidate(0x7f);
    }
}

clCGameDemoWC::~clCGameDemoWC() {
    Frame_SetHook(0, 0);
    if (drawHandle >= 0) {
        TransparentDraw_RemoveByOwner(drawHandle);
    }
    SetPlayerCarObject(0);
    SetCourseScene3D(0);
    delete scene;
    delete normal;
    delete blossom;
    delete tornado;
    delete driver;
    DemoScene_ReleaseManagers();
}

/* Empty debug hooks (called from clEzMenu with arguments); the original
 * bodies were compiled out. Last in the file, so -inline deferred emits
 * them first, at 0x800ADDA0. */
extern "C" void DebugHook_SetPhase(int phase) {
}

extern "C" void DebugHook_Flush(void) {
}

extern "C" void DebugHook_EzMenuDone(struct clEzMenu *) {
}
