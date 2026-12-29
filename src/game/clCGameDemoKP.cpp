/*
 * 0x80125948..0x80126CC4: clCGameDemoKP, the Koopa challenge demo. A real
 * class like clCGameDemoRB (clCGameDemoRB.cpp): the unit emits its base
 * lists, vtable, RTTI and names. -inline deferred, so the members are in
 * reverse address order.
 */
/* The scene classes under their real names; the inline clACamera dtor makes
 * the unit emit (and the linker fold) clACamera's table, leaving its names at
 * the end of the pool as in the target. */
#include "game/types/SceneLightSlot.h"
#include "game/Clamp.h"
#include "game/DegToRad.h"
#include "game/miyazakishare/DListUtil.h"
#include "game/SoundIds.h"
#include "game/types/clJobRunner.h"
#include "game/types/HSD_JObj.h"
#include "game/types/KartDriver.h"
#include "game/types/InputManager.h"
#include "game/clNormal3D.h"
#include "game/DrawManagerFrame.h"
#include "game/DemoKartScene.h"
#include "game/MtxTranslationInline.h"
#include "game/types/DemoVfx.h"
#include "game/GameIds.h"
#include "game/clsound/ClSound.h"
#include "game/types/clCGameDemo.h"
#include "game/types/clCGameDemoKP.h"
#include "game/StrPcbDevice.h"
#include "game/JObjInline.h"
#include "game/types/math_fns.h"
/* .rodata 0x80355A58..0x80356070: this TU's pool. The constructor reaches
 * its string literals through the hoisted section base like the target. */
#include "game/speed_curves.h"
#include "sysdolphin/baselib/jobj.h"

/* Deleting dispatch slot shared by scene and draw-manager objects. */
struct DemoMode {
    void *vtable;
    unsigned char first;
    unsigned char pad[3];
    float frame;
    clACamera *camera;
    int owner;
    clNormal3D *world, *extra, *effect;
    HSD_JObj *joint;
    HSD_JObj *joints[5];
    KartDriver *driver;
    KartVisual *visual;
    Mtx matrix;
    HSD_JObj *anchor;
    void *vfx;
};

/* The model file and the camera path joint. */
const char *g_demoKPDatName = "challenge_demo_KP.dat";
const char *g_demoKPPlayerJointName = "KP_callenge_player_set_joint";
extern "C" {
float g_demoKPEffectTexU = 1.0f;

extern float g_demoKPEffectTexU;
float g_demoKPEffectTexV;
}

/* Loads the demo scene and camera (challenge_demo_KP.dat), the player's
 * kart, Bowser (Mecha Bowser when the player is Bowser), the wind effects
 * (ef_cm5_02_opening.dat) and the scene's lava and sky joints. */
clCGameDemoKP::clCGameDemoKP() {
    first = 1;
    time = 0.0f;
    scene = 0;
    drawHandle = -1;
    normal = 0;
    extra = 0;
    joint = 0;
    effect = 0;
    for (int i = 0; i < 5; i++) {
        effectJoints[i] = 0;
    }
    driver = 0;
    visual = 0;
    anchor = 0;
    PSMTXIdentity(matrix);
    vfx = 0;
    for (int i = 0; i < 5; i++) {
        sceneJoints[i] = 0;
    }
    skyDomeYaw = 0.0f;
    skyCloudYaw = 0.0f;
    DemoScene_InitManagers();
    scene = new clACamera(g_demoKPDatName, -1.0f, 0.0f);
    scene->Start(0.0f, 1.0f);
    normal = new clNormal3D(g_demoKPDatName, 0);
    normal->SetAnimLoop(0.0f, 0, 1.0f, 0.0f, 0.0f);
    ProcessSystemTick(0);
    driver = new DemoDriver(g_characterId, matrix);
    visual = new KartVisual(0, driver, 0.0f, 0.0f, g_characterId, 0, 0.0f);
    anchor = normal->ResolveJointByName(g_demoKPPlayerJointName);
    if (g_characterId == CHARA_BOWSER) {
        extra = new clNormal3D("boss_meka_koopa.dat", 0);
        joint = extra->ResolveJointByName("challenge_meka_koopa_effect_set_joint");
    } else {
        extra = new clNormal3D("boss_koopa.dat", 0);
        joint = extra->ResolveJointByName("challenge_koopa_effect_set_joint");
    }
    extra->SetAnimLoop(0.0f, 0, 1.0f, 0.0f, 0.0f);
    ProcessSystemTick(0);
    MObjDefaultClass_Override();
    effect = new clNormal3D("ef_cm5_02_opening.dat", 0);
    MObjDefaultClass_Restore();
    effect->SetAnimLoop(0.0f, 0, 1.0f, 0.0f, 0.0f);
    effectJoints[0] = effect->ResolveJointByName("_circle_wind2_joint");
    effectJoints[1] = effect->ResolveJointByName("_circle_wind4_joint");
    effectJoints[2] = effect->ResolveJointByName("_wind_sphere_joint");
    effectJoints[3] = effect->ResolveJointByName("_b_wind_joint");
    effectJoints[4] = effect->ResolveJointByName("_g_wind_joint");
    sceneJoints[0] = normal->ResolveJointByName("KP_callenge_zyougan01_joint");
    sceneJoints[1] = normal->ResolveJointByName("KP_callenge_zyougan02_joint");
    sceneJoints[2] = normal->ResolveJointByName("KP_callenge_zyougan03_joint");
    sceneJoints[3] = normal->ResolveJointByName("KP_callenge_kp01_skydome_joint");
    sceneJoints[4] = normal->ResolveJointByName("KP_callenge_kp03_skycloud_joint");
    g_raceCamera = 0;
    g_lakituStartAnimDone = 0;
    SetCourseScene3D(scene);
    drawHandle = SceneLights_RegisterArchive(normal->archive, SCENELIGHT_LOCAL);
    vfx = new DemoVfx;
    SetResourceLoadingFlag(1);
}

/* Frees the scene, Bowser, the effects and the kart. */
clCGameDemoKP::~clCGameDemoKP() {
    DemoScene_Detach(drawHandle);
    delete scene;
    delete normal;
    delete extra;
    delete effect;
    delete visual;
    delete driver;
    delete vfx;
    DemoScene_ReleaseManagers();
}

/* One frame (380 in all): plays scene, camera, Bowser and the effects at
 * the frame (SE_HEAVY_LAND at 75), grows and fades the wind rings (85-100,
 * 90-105) and the wind sphere under Bowser (to 80), fades the winds out at
 * 120-125 (its time test is always true), scrolls the lava and turns the
 * sky, and drives the kart along the scene's player joint; SCENE_CHALLENGE at
 * the end or on INPUT_CANCEL, else FLOWJUMP_STAY. */
int clCGameDemoKP::Update() {
    if (first) {
        first = 0;
    } else {
        time += 1.0f;
        if (time >= 380.0f) {
            return SCENE_CHALLENGE;
        }
    }
    if (75.0f == time) {
        SoundMgr_Play(SE_HEAVY_LAND);
    }
    normal->SetAnimFrame(time);
    normal->Exec();
    DemoScene_SeekCamera(scene, time);
    scene->Tick(-1.0f);
    extra->SetAnimFrame(time);
    extra->Exec();
    effect->SetAnimFrame(time);
    effect->Exec();
    if (effectJoints[0]) {
        if (time < 85.0f || time > 100.0f) {
            HSD_JObjSetFlagsAll(effectJoints[0], JOBJ_HIDDEN);
        } else {
            HSD_JObjClearFlagsAll(effectJoints[0], JOBJ_HIDDEN);
            float k = Saturate<float>((time - 85.0f) / 15.0f, 0.0f, 1.0f);
            HSD_JObjSetScaleX(effectJoints[0], 1.2f * k + 1.0f);
            HSD_JObjSetScaleY(effectJoints[0], 0.5f * k + 1.0f);
            HSD_JObjSetScaleZ(effectJoints[0], 1.2f * k + 1.0f);
            JObjTree_SetAdjustColorAlpha(effectJoints[0], 255 - (int)(255.0f * k));
        }
    }
    if (effectJoints[1]) {
        if (time < 90.0f || time > 105.0f) {
            HSD_JObjSetFlagsAll(effectJoints[1], JOBJ_HIDDEN);
        } else {
            HSD_JObjClearFlagsAll(effectJoints[1], JOBJ_HIDDEN);
            float k = Saturate<float>((time - 90.0f) / 15.0f, 0.0f, 1.0f);
            HSD_JObjSetScaleX(effectJoints[1], 1.2f * k + 1.0f);
            HSD_JObjSetScaleY(effectJoints[1], 0.5f * k + 1.0f);
            HSD_JObjSetScaleZ(effectJoints[1], 1.2f * k + 1.0f);
            JObjTree_SetAdjustColorAlpha(effectJoints[1], 255 - (int)(255.0f * k));
        }
    }
    if (effectJoints[2] && joint) {
        if (time > 80.0f) {
            HSD_JObjSetFlagsAll(effectJoints[2], JOBJ_HIDDEN);
        } else {
            float(*m)[4] = HSD_JObjGetMtxPtr(joint);
            Vec pos;
            Mtx_GetTranslation(&pos, m);
            pos.y += -265.0f;
            pos.z += -28.0f;
            HSD_JObjSetTranslate(effectJoints[2], &pos);
            if (time >= 70.0f) {
                float k = Saturate<float>((time - 70.0f) / 10.0f, 0.0f, 1.0f);
                HSD_JObjSetScaleX(effectJoints[2], 0.8f * k + 1.0f);
                HSD_JObjSetScaleY(effectJoints[2], 1.0f - 0.9f * k);
            }
            JObjTree_TranslateTObjs(effectJoints[2], g_demoKPEffectTexU, g_demoKPEffectTexV);
        }
    }
    if (effectJoints[3] && effectJoints[4]) {
        if (time >= 90.0f || time <= 125.0f) {
            unsigned char level = 255.0f * Saturate<float>((time - 120.0f) / 5.0f, 0.0f, 1.0f);
            JObjTree_SetAdjustColorAlpha(effectJoints[3], 255 - level);
            JObjTree_SetAdjustColorAlpha(effectJoints[4], 255 - level);
        }
    }
    JObjTree_TranslateTObjs(sceneJoints[0], 0.0f, 0.002f);
    JObjTree_TranslateTObjs(sceneJoints[1], 0.0f, -0.002f);
    JObjTree_TranslateTObjs(sceneJoints[2], 0.0f, -0.002f);
    skyDomeYaw += DEG_TO_RAD(1.0f) / 20.0f;
    if (skyDomeYaw >= DEG_TO_RAD(360.0f)) {
        skyDomeYaw -= DEG_TO_RAD(360.0f);
    }
    skyCloudYaw += DEG_TO_RAD(1.0f) / 30.0f;
    if (skyCloudYaw >= DEG_TO_RAD(360.0f)) {
        skyCloudYaw -= DEG_TO_RAD(360.0f);
    }
    HSD_JObjSetRotationY(sceneJoints[3], skyDomeYaw);
    HSD_JObjSetRotationY(sceneJoints[4], skyCloudYaw);
    Vec prev;
    Mtx_GetTranslation(&prev, matrix);
    float angle = 0.0f;
    PSMTXScale(matrix, 1.45f, 1.45f, 1.45f);
    PSMTXConcat(HSD_JObjGetMtxPtr(anchor), matrix, matrix);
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
    vfx->Update();
    if (GetInputManager()->GetPlayer(0)->IsPressed(INPUT_CANCEL)) {
        return SCENE_CHALLENGE;
    }
    return FLOWJUMP_STAY;
}

/* Draws the scene, Bowser, kart, items and effects, then the fade at the
 * end. */
void clCGameDemoKP::Draw() {
    if (scene->Ready() == 1) {
        DemoScene_BeginDraw(&scene);
        normal->RenderJObjTree(7);
        extra->RenderJObjTree(7);
        driver->RenderTimed(KART_RENDER_ALL, 1);
        ItemObjectManager_Render();
        DrawEffect_TickAndCull();
        effect->RenderJObjTree(7);
        vfx->Draw();
        DrawManager_FlushFrame();
        DemoScene_DrawFade(&this->scene, time, 380.0f);
        scene->Render();
        HSD_StateInvalidate(HSD_STATE_EVERY_GROUP);
    }
}
