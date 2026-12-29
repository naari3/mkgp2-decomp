/*
 * 0x80210078..0x80210A50: clCGameDemoYI, the demo scene of the coin
 * challenge minigame (clCGameYI; challenge_demo_YI.dat): the player's kart
 * on the course with collision and a line of coins. A real class like clCGameDemoDN
 * (clCGameDemoDN.cpp): the unit emits its base lists, vtable, RTTI and
 * names. -inline deferred, so the members are in reverse address order.
 */

#include "game/DemoKartScene.h"
#include "game/InputButtons.h"
#include "game/types/clDrawManager.h"
#include "game/types/clJobRunner.h"
#include "game/types/KartDriver.h"
#include "game/types/InputManager.h"
#include "game/clNormal3D.h"
#include "game/DrawManagerFrame.h"
#include "game/MtxTranslationInline.h"
#include "game/Scene3D.h"
#include "game/Terrain.h"
#include "game/types/clCGameDemo.h"
#include "game/types/CollisionFile.h"
#include "game/types/clCGameDemoYI.h"
#include "game/JObjInline.h"
#include "game/types/str_fns.h"
#include "game/types/clCamera.h"
#include "game/Cull_SphereInFrustum.h"
#include "game/CoinSystem.h"
#include "game/types/clCSPlayDemoDeleteView.h"
#include "game/clGame.h"
/* The model file, the camera path joint and the coin joint prefix. */
const char *g_demoYIDatName = "challenge_demo_YI.dat";
const char *g_demoYIPlayerJointName = "YI_challengete_player_set_joint";
const char *g_demoYICoinJointPrefix = "YI_challengete_coin";

/* The intro of the Yoshi Island challenge game: the camera run with the
 * player's kart on a joint, and the 50 coins placed on the
 * g_demoYICoinJointPrefix joints. */
clCGameDemoYI::clCGameDemoYI() {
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
    scene = new clACamera(g_demoYIDatName, -1.0f, 0.0f);
    scene->Start(0.0f, 1.0f);
    normal = new clNormal3D(g_demoYIDatName, 0);
    normal->SetAnimLoop(0.0f, 0, 1.0f, 0.0f, 0.0f);
    ProcessSystemTick(0);
    collision = new CollisionFile(GetCollisionFilename());
    Collision_SetGlobalData(collision->collision, 0);
    driver = new DemoDriver(g_characterId, matrix);
    visual = new KartVisual(0, driver, 0.0f, 0.0f, g_characterId, 0, 0.0f);
    joint = normal->ResolveJointByName(g_demoYIPlayerJointName);
    ProcessSystemTick(0);
    DemoScene_FinishSetup(&scene, &normal, &drawHandle);
    for (int i = 0; i < 50; i++) {
        char name[0x40];
        sprintf(name, "%s_%d_joint", g_demoYICoinJointPrefix, i);
        HSD_JObj *jobj = normal->ResolveJointByName(name);
        if (jobj) {
            coins[i].x = HSD_JObjGetTranslationX(jobj);
            coins[i].y = HSD_JObjGetTranslationY(jobj);
            coins[i].z = HSD_JObjGetTranslationZ(jobj);
        } else {
            coins[i].x = 0.0f;
            coins[i].y = 0.0f;
            coins[i].z = 0.0f;
        }
        coins[i].flags = 1;
    }
    coins[50].flags = 2;
    CoinSystem_Init(coins, COIN_KIND_ITEM);
    CoinRows_CollectAll();
}

clCGameDemoYI::~clCGameDemoYI() {
    Frame_SetHook(0, 0);
    if (drawHandle >= 0) {
        SceneLights_RemoveByOwner(drawHandle);
    }
    CoinSystem_Shutdown();
    SetPlayerCarObject(0);
    SetCourseScene3D(0);
    delete scene;
    delete collision;
    delete normal;
    delete visual;
    delete driver;
    DemoScene_ReleaseManagers();
}

/* As clCGameDemoDN::Update, over 300 frames and with the kart scaled 1.45;
 * the same thrown-away asin is here too. */
int clCGameDemoYI::Update() {
    if (first) {
        first = 0;
    } else {
        if ((time += 1.0f) >= 300.0f) {
            return SCENE_CHALLENGE;
        }
    }
    normal->SetAnimFrame(time);
    normal->Exec();
    DemoScene_SeekCamera(scene, time);
    scene->Tick(-1.0f);
    Vec prev;
    Mtx_GetTranslation(&prev, matrix);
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
        asin(c.x + c.y + c.z);
    }
    float speed = 4.0f * 3.1415f / 180.0f * dist;
    driver->ItemStateMachine_Timed(0, 0.0f, speed);
    visual->Tick(GetDisplayBufferIndex());
    CoinSystem_TimedUpdate();
    Vec eye;
    Vec target;
    scene->GetEyePosition(&eye);
    scene->GetInterest(&target);
    ItemObjectManager_Update();
    VfxSlotMgr_Update(eye, target);
    return GetInputManager()->GetPlayer(0)->IsPressed(INPUT_CANCEL) ? SCENE_CHALLENGE : FLOWJUMP_STAY;
}

void clCGameDemoYI::Draw() {
    if (scene->Ready() == 1) {
        teSingleton<clDrawManager>::GetInstance()->ResetBuckets();
        SceneLights_SelectNearest();
        scene->DebugFlush();
        CameraFrustum frustum = *scene->GetFrustum();
        /* sic: adds to the top plane's x, y, z and d. Widening the frustum
         * would add to the d of each of the four planes. */
        for (int k = 0; k < 4; k++) (&frustum.top.x)[k] += 20.0f;
        Cull_BeginFrame(scene->GetViewMatrix_Cached(), &frustum);
        SceneFog_Apply();
        normal->RenderJObjTree(7);
        driver->RenderTimed(KART_RENDER_ALL, 1);
        CoinRows_DrawTimed();
        Scene_DrawItemsAndFlush();
        DemoScene_DrawFade(&scene, time, 300.0f);
        scene->Render();
        HSD_StateInvalidate(HSD_STATE_EVERY_GROUP);
    }
}
