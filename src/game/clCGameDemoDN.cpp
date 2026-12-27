/*
 * 0x8020F44C..0x80210078: clCGameDemoDN, the demo scene of the
 * jump-distance minigame (clCGameDN) in the Dino Dino Jungle stadium
 * (challenge_demo_dn.dat): the player's kart, the
 * stadium's flashes, lens flare and start camera, and the first three of
 * the stadium props (the Waluigi TV hangs from its joint).
 */

#include "game/DemoKartScene.h"
#include "game/types/KartDriver.h"
#include "game/types/InputManager.h"
#include "game/clNormal3D.h"
#include "game/DrawManagerFrame.h"
#include "game/MtxTranslationInline.h"
#include "game/types/clCGameDemoDN.h"
#include "game/types/clDNFlash.h"
#include "game/types/clDNLensflare.h"
#include "game/types/clDNStartCamera.h"
#include "game/JObjInline.h"

extern "C" {
/* The demo scene's model file and the joint the Waluigi TV hangs from. */
const char *g_demoDNDatName = "challenge_demo_dn.dat";
const char *g_demoDNWaluigiJointName = "DN_stadium_waluigi_null_joint";
/* The stadium props loaded with the scene. */
const char *g_demoDNStadiumModels[9] = {
    "DNA_waluigi_tv.dat", "DNA_audience_all.dat", "DNA_dino_f.dat",
    "DNA_dino_as.dat", "DNA_dino_a_walk.dat", "DNA_spotlight_a.dat",
    "DNA_dino_b.dat", "DNA_airship_as.dat", "DNA_startgate_challenge.dat",
};
}

clCGameDemoDN::clCGameDemoDN() {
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
    scene = new clACamera(g_demoDNDatName, -1.0f, 0.0f);
    scene->Start(0.0f, 1.0f);
    normal = new clNormal3D(g_demoDNDatName, 0);
    normal->SetAnimLoop(0.0f, 0, 1.0f, 0.0f, 0.0f);
    ProcessSystemTick(0);
    driver = new DemoDriver(g_characterId, matrix);
    tornado = new TornadoEffect(0, driver, 0.0f, 0.0f, g_characterId, 0, 0.0f);
    joint = normal->ResolveJointByName(g_demoDNWaluigiJointName);
    g_playerRenderObj = driver;
    objs.push_back(new clDNFlash(normal->ResolveJointByName("DN_stadium_DNA_all_joint")));
    objs.push_back(new clDNLensflare);
    objs.push_back(new clDNStartCamera(normal->ResolveJointByName("DN_stadium_DNA_all_joint")));
    ProcessSystemTick(0);
    clNormal3D *m = 0;
    for (int i = 0; i < 3; i++) {
        m = new clNormal3D(g_demoDNStadiumModels[i], 0);
        m->SetAnimLoop(0.0f, 0, 1.0f, 0.0f, 0.0f);
        models.push_back(m);
    }
    DemoScene_FinishSetup(&scene, &normal, &drawHandle);
}
clCGameDemoDN::~clCGameDemoDN() {
    Frame_SetHook(0, 0);
    g_playerRenderObj = 0;
    if (drawHandle >= 0) {
        TransparentDraw_RemoveByOwner(drawHandle);
    }
    SetPlayerCarObject(0);
    SetCourseScene3D(0);
    for (clMapEffectParts **o = objs.begin(); o != objs.end(); o++) {
        delete *o;
    }
    for (clNormal3D **m = models.begin(); m != models.end(); m++) {
        delete *m;
    }
    delete scene;
    delete normal;
    delete tornado;
    delete driver;
    DemoScene_ReleaseManagers();
}

int clCGameDemoDN::Update() {
    if (first) {
        first = 0;
    } else {
        if ((time += 1.0f) >= 270.0f) {
            return 0xF;
        }
    }
    normal->SetAnimFrame(time);
    normal->Exec();
    DemoScene_SeekCamera(scene, time);
    scene->Tick(-1.0f);
    Vec prev;
    Mtx_GetTranslation(&prev, matrix);
    PSMTXScale(matrix, 1.0f, 1.0f, 1.0f);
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
    Vec eye;
    Vec target;
    scene->GetEyePosition(&eye);
    scene->GetInterest(&target);
    ItemObjectManager_Update();
    VfxSlotMgr_Update(eye, target);
    for (clNormal3D **m = models.begin(); m != models.end(); m++) {
        (*m)->Exec();
        (*m)->DriveAnimMatrix();
    }
    for (clMapEffectParts **o = objs.begin(); o != objs.end(); o++) {
        (*o)->Update();
    }
    return GetInputManager()->GetPlayer(0)->IsPressed(0x400) ? 0xF : -2;
}

void clCGameDemoDN::Draw() {
    if (scene->Ready() == 1) {
        DemoScene_BeginDraw(&scene);
        normal->RenderJObjTree(7);
        for (clNormal3D **m = models.begin(); m != models.end(); m++) {
            (*m)->RenderJObjTree(7);
        }
        for (clMapEffectParts **o = objs.begin(); o != objs.end(); o++) {
            (*o)->Draw();
        }
        driver->RenderTimed(0, 1);
        Scene_DrawItemsAndFlush();
        float t = time;
        unsigned char alpha = 0;
        if (t < 30.0f) {
            alpha = 255.0f - 255.0f * DemoClamp(t / 30.0f, 0.0f, 1.0f);
        }
        if (t > 240.0f) {
            alpha = 255.0f - 255.0f * DemoClamp((270.0f - t) / 30.0f, 0.0f, 1.0f);
        }
        if (alpha) {
            DebugDraw_ScreenFill(scene, 0, 0, 0, alpha, 0, 1.0f);
        }
        scene->Render();
        HSD_StateInvalidate(0x7F);
    }
}
