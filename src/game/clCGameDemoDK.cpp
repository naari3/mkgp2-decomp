/* 0x80124F2C..0x80125948: clCGameDemoDK, the DK STAGE challenge demo (260
 * frames): the kart, holding the 10-ton hammer, uses it at frame 100, and a
 * green hit flash goes off at each Noko Noko shell on the frames in
 * sShellHitFrames. Button bit 0x400 skips it. */
#include "game/GameIds.h"
#include "game/DemoKartScene.h"
#include "game/types/InputManager.h"
#include "game/clNormal3D.h"
#include "game/DrawManagerFrame.h"
#include "game/MtxTranslationInline.h"
#include "game/types/KartDriver.h"
#include "game/types/clCGameDemo.h"
#include "game/types/clCGameDemoDK.h"
#include "game/JObjInline.h"
#include "game/types/math_fns.h"

#include "game/types/str_fns.h"
#include "game/KartItem.h"
#include "game/DrawEffectPool.h"
extern "C" {

const char *g_challengeDemoDKFile = "challenge_demo_DK.dat";
const char *g_challengeDemoDKPlayerJoint = "DK_challenge_demo_player_set_joint";
struct DrawEffect;
}

static const float sShellHitFrames[10] = {102.0f,120.0f,129.0f,151.0f,167.0f,170.0f,188.0f,210.0f,222.0f,228.0f};

/* Loads the demo scene and camera (challenge_demo_DK.dat), the player's
 * kart with the hammer, and the shells' animation. */
clCGameDemoDK::clCGameDemoDK() {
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
    scene = new clACamera(g_challengeDemoDKFile, -1.0f, 0.0f);
    scene->Start(0.0f, 1.0f);
    normal = new clNormal3D(g_challengeDemoDKFile, 0);
    normal->SetAnimLoop(0.0f, 0, 1.0f, 0.0f, 0.0f);
    ProcessSystemTick(0);
    driver = new DemoDriver(g_characterId, matrix);
    visual = new KartVisual(0, driver, 0.0f, 0.0f, g_characterId, 0, 0.0f);
    joint = normal->ResolveJointByName(g_challengeDemoDKPlayerJoint);
    driver->EquipItem(ITEM_10T_HAMMER);
    ProcessSystemTick(0);
    shells = new clNormal3D("challenge_demo_nokonoko.dat", 0);
    shells->SetAnimLoop(0.0f, 0, 1.0f, 0.0f, 0.0f);
    DemoScene_FinishSetup(&scene, &normal, &drawHandle);
}

/* Frees the scene, kart and shells. */
clCGameDemoDK::~clCGameDemoDK() {
    Frame_SetHook(0, 0);
    if (drawHandle >= 0) {
        SceneLights_RemoveByOwner(drawHandle);
    }
    SetPlayerCarObject(0);
    SetCourseScene3D(0);
    delete scene;
    delete normal;
    delete shells;
    delete visual;
    delete driver;
    DemoScene_ReleaseManagers();
}

/* One frame: plays scene, camera and shells at the frame, drives the kart
 * along the scene's player joint (steering from its turn), uses the hammer
 * at frame 100, flashes the shell hits; 0xF at the end or on button bit
 * 0x400, else -2. */
int clCGameDemoDK::Update() {
    if (first) {
        first = 0;
    } else {
        if ((time += 1.0f) >= 260.0f) {
            return 0xF;
        }
    }
    normal->SetAnimFrame(time);
    normal->Exec();
    DemoScene_SeekCamera(scene, time);
    scene->Tick(-1.0f);
    shells->SetAnimFrame(time);
    shells->Exec();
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
    driver->ItemStateMachine_Timed(0, angle, 0.06981111f * dist);
    visual->Tick(GetDisplayBufferIndex());
    Vec t;
    Vec eye;
    Vec target;
    for (unsigned int i = 0; i < 10; i++) {
        if (time == sShellHitFrames[i]) {
            char name[0x100];
            sprintf(name, "challenge_demo_hit_%d_joint", i + 1);
            HSD_JObj *hj = shells->ResolveJointByName(name);
            if (hj != 0) {
                HSD_JObjSetupMatrix(hj);
                Mtx_GetTranslation(&t, hj->mtx);
                t.y += 5.0f;
                DrawEffect_SpawnWithDescriptor(DRAWFX_HIT_FLASH_GREEN, t);
            }
        }
    }
    if (100.0f == time) {
        driver->UseItem(0, 0);
        driver->itemResult = -1;
    }
    scene->GetEyePosition(&eye);
    scene->GetInterest(&target);
    ItemObjectManager_Update();
    VfxSlotMgr_Update(eye, target);
    if (GetInputManager()->GetPlayer(0)->IsPressed(0x400)) {
        return 0xF;
    }
    return -2;
}

/* Draws the scene and shells, from frame 100 the kart and items, then the
 * fade at the end. */
void clCGameDemoDK::Draw() {
    if (scene->Ready() == 1) {
        DemoScene_BeginDraw(&scene);
        normal->RenderJObjTree(7);
        shells->RenderJObjTree(7);
        if (time >= 100.0f) {
            driver->RenderTimed(KART_RENDER_ALL, 1);
            ItemObjectManager_Render();
            DrawEffect_TickAndCull();
        }
        DrawManager_FlushFrame();
        DemoScene_DrawFade(&scene, time, 260.0f);
        scene->Render();
        HSD_StateInvalidate(0x7F);
    }
}
