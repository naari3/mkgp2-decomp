/*
 * 0x80210078..0x80210A50: clCGameDemoYI, the demo scene of the coin
 * challenge minigame (clCGameYI; challenge_demo_YI.dat): the player's kart
 * on the course with collision and a line of coins. A real class like clCGameDemoDN
 * (clCGameDemoDN.cpp): the unit emits its base lists, vtable, RTTI and
 * names. -inline deferred, so the members are in reverse address order.
 */

#include "game/DemoKartScene.h"
#include "game/types/clDrawManager.h"
#include "game/types/KartDriver.h"
#include "game/types/InputManager.h"
#include "game/clNormal3D.h"
#include "game/DrawManagerFrame.h"
#include "game/MtxTranslationInline.h"
#include "game/Scene3D.h"
#include "game/Terrain.h"
#include "game/types/clCGameDemo.h"
/* The model file, the camera path joint and the coin joint prefix. */
char *g_demoYIDatName = "challenge_demo_YI.dat";
char *g_demoYIPlayerJointName = "YI_challengete_player_set_joint";
char *g_demoYICoinJointPrefix = "YI_challengete_coin";
struct LineBuffer {
    unsigned int words[12];
    float rect[4];
    unsigned int tail[2];
};

#include "game/types/CollisionFile.h"
#include "game/types/clCGameDemoYI.h"
#include "game/JObjInline.h"
#include "game/types/str_fns.h"
/* Not from CObjLineBuffer.h, Cull_SphereInFrustum.h and CoinSystem.h: this
 * unit reads the camera's frustum as a LineBuffer and hands CoinSystem_Init
 * its DemoCoinSet, where the headers say CameraFrustum, float * and CoinSpawn *. */
extern "C" {
LineBuffer *CObj_GetFrustum(clCamera *scene);
void Cull_BeginFrame(void *view, LineBuffer *buf);
void CoinRows_DrawTimed(void);
void CoinSystem_TimedUpdate(void);
void CoinRows_CollectAll(void);
#include "game/types/clCSPlayDemoDeleteView.h"
#include "game/clGame.h"
void CoinSystem_Init(DemoCoinSet *coins, int mode); /* see above */
}

clCGameDemoYI::clCGameDemoYI() {
    first = 1;
    time = 0.0f;
    scene = 0;
    drawHandle = -1;
    normal = 0;
    driver = 0;
    tornado = 0;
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
    tornado = new TornadoEffect(0, driver, 0.0f, 0.0f, g_characterId, 0, 0.0f);
    joint = normal->ResolveJointByName(g_demoYIPlayerJointName);
    ProcessSystemTick(0);
    DemoScene_FinishSetup(&scene, &normal, &drawHandle);
    for (int i = 0; i < 50; i++) {
        char name[0x40];
        sprintf(name, "%s_%d_joint", g_demoYICoinJointPrefix, i);
        HSD_JObj *jobj = normal->ResolveJointByName(name);
        if (jobj) {
            coins.entries[i].x = HSD_JObjGetTranslationX(jobj);
            coins.entries[i].y = HSD_JObjGetTranslationY(jobj);
            coins.entries[i].z = HSD_JObjGetTranslationZ(jobj);
        } else {
            coins.entries[i].x = 0.0f;
            coins.entries[i].y = 0.0f;
            coins.entries[i].z = 0.0f;
        }
        coins.entries[i].flags = 1;
    }
    coins.mode = 2;
    CoinSystem_Init(&coins, 1);
    CoinRows_CollectAll();
}

clCGameDemoYI::~clCGameDemoYI() {
    Frame_SetHook(0, 0);
    if (drawHandle >= 0) {
        TransparentDraw_RemoveByOwner(drawHandle);
    }
    CoinSystem_Shutdown();
    SetPlayerCarObject(0);
    SetCourseScene3D(0);
    delete scene;
    delete collision;
    delete normal;
    delete tornado;
    delete driver;
    DemoScene_ReleaseManagers();
}

int clCGameDemoYI::Update() {
    if (first) {
        first = 0;
    } else {
        if ((time += 1.0f) >= 300.0f) {
            return 0xF;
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
        fwd.x = matrix[0][2];
        fwd.y = matrix[1][2];
        fwd.z = matrix[2][2];
        PSVECNormalize(&d, &d);
        PSVECNormalize(&fwd, &fwd);
        Vec c;
        PSVECCrossProduct(&d, &fwd, &c);
        asin(c.x + c.y + c.z);
    }
    float speed = 0.06981111f * dist;
    driver->ItemStateMachine_Timed(0, 0.0f, speed);
    TornadoEffect_Tick(tornado, GetDisplayBufferIndex());
    CoinSystem_TimedUpdate();
    Vec eye;
    Vec target;
    scene->GetEyePosition(&eye);
    scene->GetInterest(&target);
    ItemObjectManager_Update();
    VfxSlotMgr_Update(eye, target);
    return GetInputManager()->GetPlayer(0)->IsPressed(0x400) ? 0xF : -2;
}

void clCGameDemoYI::Draw() {
    if (scene->Ready() == 1) {
        DrawManager_Get()->ResetBuckets();
        TransparentDraw_SortAndDispatch();
        scene->DebugFlush();
        LineBuffer buf = *CObj_GetFrustum(scene);
        for (int k = 0; k < 4; k++) buf.rect[k] += 20.0f;
        Cull_BeginFrame(scene->GetViewMatrix_Cached(), &buf);
        SceneFog_Apply();
        normal->RenderJObjTree(7);
        driver->RenderTimed(0, 1);
        CoinRows_DrawTimed();
        Scene_DrawItemsAndFlush();
        float t = time;
        unsigned char alpha = 0;
        if (t < 30.0f) {
            alpha = 255.0f - 255.0f * DemoClamp(t / 30.0f, 0.0f, 1.0f);
        }
        if (t > 270.0f) {
            alpha = 255.0f - 255.0f * DemoClamp((300.0f - t) / 30.0f, 0.0f, 1.0f);
        }
        if (alpha) {
            DebugDraw_ScreenFill(scene, 0, 0, 0, alpha, 0, 1.0f);
        }
        scene->Render();
        HSD_StateInvalidate(0x7F);
    }
}
