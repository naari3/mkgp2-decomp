/*
 * 0x80125948..0x80126CC4: clCGameDemoKP, the Koopa challenge demo. A real
 * class like clCGameDemoRB (ChallengeDemoUra.cpp): the unit emits its base
 * lists, __vt__9clCGameKP, RTTI and names. -inline deferred, so the members are in
 * reverse address order.
 */
/* The scene classes under their real names; the inline clACamera dtor makes
 * the unit emit (and the linker fold) clACamera's table, leaving its names at
 * the end of the pool as in the target. */
#define DemoSceneBase clCamera
#define DemoScene clACamera
#define DEMO_SCENE_INLINE_DTOR
#include "game/ChallengeDemoPrivate.h"
#include "game/types/clCGameDemo.h"
/* .rodata 0x80355A58..0x80356070: this TU's pool. The constructor reaches
 * its string literals through the hoisted section base like the target. */
extern "C" {
/* camera key table shared through a header (same bytes in clFlowKart_Init) */
extern const unsigned int lbl_80355A58[0xFF];
const unsigned int lbl_80355A58[0xFF] = {
    0x3F800000, 0x3F333333, 0x3F666666, 0x00000000, 0x00000000, 0x43FA0000,
    0x42855556, 0x447A0000, 0x42855556, 0x44FA0000, 0x42855556, 0x453B8000,
    0x42855556, 0x457A0000, 0x42855556, 0x459C4000, 0x42855556, 0x00000000,
    0x00000000, 0x43FA0000, 0x42855556, 0x447A0000, 0x42855556, 0x44FA0000,
    0x42855556, 0x453B8000, 0x42855556, 0x457A0000, 0x42855556, 0x459C4000,
    0x42855556, 0x00000000, 0x00000000, 0x43FA0000, 0x42855556, 0x447A0000,
    0x42855556, 0x44FA0000, 0x42855556, 0x453B8000, 0x42855556, 0x457A0000,
    0x42855556, 0x459C4000, 0x42855556, 0x00000000, 0x00000000, 0x43FA0000,
    0x42855556, 0x447A0000, 0x42855556, 0x44FA0000, 0x42855556, 0x453B8000,
    0x42855556, 0x457A0000, 0x42855556, 0x459C4000, 0x42855556, 0x00000000,
    0x00000000, 0x43FA0000, 0x42855556, 0x447A0000, 0x42855556, 0x44FA0000,
    0x42855556, 0x453B8000, 0x42855556, 0x457A0000, 0x42855556, 0x459C4000,
    0x42855556, 0x00000000, 0x00000000, 0x43FA0000, 0x42855556, 0x447A0000,
    0x42855556, 0x44FA0000, 0x42855556, 0x453B8000, 0x42855556, 0x457A0000,
    0x42855556, 0x459C4000, 0x42855556, 0x00000000, 0x00000000, 0x43FA0000,
    0x42855556, 0x447A0000, 0x42855556, 0x44FA0000, 0x42855556, 0x453B8000,
    0x42855556, 0x457A0000, 0x42855556, 0x459C4000, 0x42855556, 0x00000000,
    0x00000000, 0x43FA0000, 0x42855556, 0x447A0000, 0x42855556, 0x44FA0000,
    0x42855556, 0x453B8000, 0x42855556, 0x457A0000, 0x42855556, 0x459C4000,
    0x42855556, 0x00000000, 0x00000000, 0x43FA0000, 0x42855556, 0x447A0000,
    0x42855556, 0x44FA0000, 0x42855556, 0x453B8000, 0x42855556, 0x457A0000,
    0x42855556, 0x459C4000, 0x42855556, 0x00000000, 0x00000000, 0x43FA0000,
    0x42855556, 0x447A0000, 0x42855556, 0x44FA0000, 0x42855556, 0x453B8000,
    0x42855556, 0x457A0000, 0x42855556, 0x459C4000, 0x42855556, 0x00000000,
    0x00000000, 0x43FA0000, 0x42855556, 0x447A0000, 0x42855556, 0x44FA0000,
    0x42855556, 0x453B8000, 0x42855556, 0x457A0000, 0x42855556, 0x459C4000,
    0x42855556, 0x00000000, 0x00000000, 0x43FA0000, 0x42855556, 0x447A0000,
    0x42855556, 0x44FA0000, 0x42855556, 0x453B8000, 0x42855556, 0x457A0000,
    0x42855556, 0x459C4000, 0x42855556, 0x00000000, 0x00000000, 0x43FA0000,
    0x42A6AAAB, 0x447A0000, 0x42A6AAAB, 0x44FA0000, 0x42A6AAAB, 0x453B8000,
    0x42A6AAAB, 0x457A0000, 0x42A6AAAB, 0x459C4000, 0x42A6AAAB, 0x00000000,
    0x00000000, 0x43FA0000, 0x42A6AAAB, 0x447A0000, 0x42A6AAAB, 0x44FA0000,
    0x42A6AAAB, 0x453B8000, 0x42A6AAAB, 0x457A0000, 0x42A6AAAB, 0x459C4000,
    0x42A6AAAB, 0x00000000, 0x00000000, 0x43FA0000, 0x42A6AAAB, 0x447A0000,
    0x42A6AAAB, 0x44FA0000, 0x42A6AAAB, 0x453B8000, 0x42A6AAAB, 0x457A0000,
    0x42A6AAAB, 0x459C4000, 0x42A6AAAB, 0x00000000, 0x00000000, 0x43FA0000,
    0x42A6AAAB, 0x447A0000, 0x42A6AAAB, 0x44FA0000, 0x42A6AAAB, 0x453B8000,
    0x42A6AAAB, 0x457A0000, 0x42A6AAAB, 0x459C4000, 0x42A6AAAB, 0x00000000,
    0x00000000, 0x43FA0000, 0x42A6AAAB, 0x447A0000, 0x42A6AAAB, 0x44FA0000,
    0x42A6AAAB, 0x453B8000, 0x42A6AAAB, 0x457A0000, 0x42A6AAAB, 0x459C4000,
    0x42A6AAAB, 0x00000000, 0x00000000, 0x43FA0000, 0x42A6AAAB, 0x447A0000,
    0x42A6AAAB, 0x44FA0000, 0x42A6AAAB, 0x453B8000, 0x42A6AAAB, 0x457A0000,
    0x42A6AAAB, 0x459C4000, 0x42A6AAAB,
};
}
/* The model file and the camera path joint. */
char *lbl_806CF4B8 = "challenge_demo_KP.dat";
char *lbl_806CF4BC = "KP_callenge_player_set_joint";
extern "C" {
float lbl_806CF4C0 = 1.0f;
extern void ScreenParticleLayer_Draw(void *);
extern void MObjDefaultClass_Restore();
extern void MObjDefaultClass_Override();
}

/* Particle/VFX holder (0x898 bytes, ctor fn_8016F010). */
struct DemoVfx {
    unsigned char opaque[0x898];
    DemoVfx();
    ~DemoVfx();
};

struct clCGameDemoKP : clCGameDemo {
    unsigned char first;
    float time;
    DemoScene *scene;
    int drawHandle;
    DemoNormal *normal;
    DemoNormal *extra;
    DemoNormal *effect;
    HSD_JObj *joint;
    HSD_JObj *effectJoints[5];
    DemoDriver *driver;
    DemoTornado *tornado;
    Mtx matrix;
    HSD_JObj *anchor;
    DemoVfx *vfx;
    HSD_JObj *bones[5];
    float boneFrame;
    float boneSpeed;
    clCGameDemoKP();
    virtual int Update();
    virtual void Draw();
    virtual ~clCGameDemoKP();
};


extern "C" {
extern char lbl_806D6F24[7];
extern char lbl_806D6F2C[5];
extern float lbl_806CF4C0;
extern float lbl_806D1508;
void HSD_JObjSetMtxDirtySub(HSD_JObj *jobj);
void HSD_JObjSetFlagsAll(HSD_JObj *jobj, unsigned int flags);
void HSD_JObjClearFlagsAll(HSD_JObj *jobj, unsigned int flags);
float Saturate_Double(float v, float lo, float hi);
void SoundMgr_Play(int id);
void JObjTree_SetAdjustColorAlpha(HSD_JObj *jobj, unsigned char alpha);
void JObjTree_TranslateTObjs(HSD_JObj *jobj, float u, float v);
void ScreenParticleLayer_Update(DemoVfx *vfx);
}

/* HSD_JObj transform block (jobj.h). */
struct DemoJObjXform {
    char pad00[0x1C];
    float rotX, rotY, rotZ, rotW;
    float scaleX, scaleY, scaleZ;
    float transX, transY, transZ;
};

/* jobj.h inlines */
static inline unsigned char DemoJObjMtxIsDirty(HSD_JObj *jobj) {
    unsigned char result;
    if (!jobj) {
        __assert(lbl_806D6F24, 0x25D, lbl_806D6F2C);
    }
    result = 0;
    if (!(jobj->flags & 0x800000) && (jobj->flags & 0x40)) {
        result = 1;
    }
    return result;
}

static inline void DemoJObjSetMtxDirty(HSD_JObj *jobj) {
    if (jobj && !DemoJObjMtxIsDirty(jobj)) {
        HSD_JObjSetMtxDirtySub(jobj);
    }
}

static inline void DemoJObjSetupMatrix(HSD_JObj *jobj) {
    if (!jobj) {
        return;
    }
    if (DemoJObjMtxIsDirty(jobj)) {
        HSD_JObjSetupMatrixSub(jobj);
    }
}

static inline float (*DemoJObjGetMtxPtr(HSD_JObj *jobj))[4] {
    if (!jobj) {
        __assert(lbl_806D6F24, 0x47C, lbl_806D6F2C);
    }
    DemoJObjSetupMatrix(jobj);
    return jobj->mtx;
}

static inline void DemoJObjSetRotationY(HSD_JObj *jobj, float y) {
    if (!jobj) {
        __assert(lbl_806D6F24, 0x2B8, lbl_806D6F2C);
    }
    if (jobj->flags & 0x20000) {
        __assert(lbl_806D6F24, 0x2B9, "!(jobj->flags & JOBJ_USE_QUATERNION)");
    }
    ((DemoJObjXform *)jobj)->rotY = y;
    if (!(jobj->flags & 0x2000000)) {
        DemoJObjSetMtxDirty(jobj);
    }
}

static inline void DemoJObjSetScaleX(HSD_JObj *jobj, float x) {
    if (!jobj) {
        __assert(lbl_806D6F24, 0x325, lbl_806D6F2C);
    }
    ((DemoJObjXform *)jobj)->scaleX = x;
    if (!(jobj->flags & 0x2000000)) {
        DemoJObjSetMtxDirty(jobj);
    }
}

static inline void DemoJObjSetScaleY(HSD_JObj *jobj, float y) {
    if (!jobj) {
        __assert(lbl_806D6F24, 0x333, lbl_806D6F2C);
    }
    ((DemoJObjXform *)jobj)->scaleY = y;
    if (!(jobj->flags & 0x2000000)) {
        DemoJObjSetMtxDirty(jobj);
    }
}

static inline void DemoJObjSetScaleZ(HSD_JObj *jobj, float z) {
    if (!jobj) {
        __assert(lbl_806D6F24, 0x341, lbl_806D6F2C);
    }
    ((DemoJObjXform *)jobj)->scaleZ = z;
    if (!(jobj->flags & 0x2000000)) {
        DemoJObjSetMtxDirty(jobj);
    }
}

static inline void DemoJObjSetTranslate(HSD_JObj *jobj, const Vec *t) {
    if (!jobj) {
        __assert(lbl_806D6F24, 0x3A9, lbl_806D6F2C);
    }
    ((DemoJObjXform *)jobj)->transX = t->x;
    ((DemoJObjXform *)jobj)->transY = t->y;
    ((DemoJObjXform *)jobj)->transZ = t->z;
    if (!(jobj->flags & 0x2000000)) {
        DemoJObjSetMtxDirty(jobj);
    }
}

clCGameDemoKP::clCGameDemoKP() {
    first = 1;
    time = 0.0f;
    scene = 0;
    drawHandle = -1;
    normal = 0;
    extra = 0;
    joint = 0;
    effect = 0;
    effectJoints[0] = 0;
    effectJoints[1] = 0;
    effectJoints[2] = 0;
    effectJoints[3] = 0;
    effectJoints[4] = 0;
    driver = 0;
    tornado = 0;
    anchor = 0;
    PSMTXIdentity(matrix);
    vfx = 0;
    bones[0] = 0;
    bones[1] = 0;
    bones[2] = 0;
    bones[3] = 0;
    bones[4] = 0;
    boneFrame = 0.0f;
    boneSpeed = 0.0f;
    SetResourceLoadingFlag(0);
    DrawManager_GetOrCreate();
    DMAChannelManager_Init();
    SoundChannels_ClearAll();
    ItemObjectManager_Init();
    CourseObjectManager_Init();
    scene = new DemoScene(lbl_806CF4B8, -1.0f, 0.0f);
    scene->Start(0.0f, 1.0f);
    normal = new DemoNormal(lbl_806CF4B8, 0);
    clNormal3D_SetScale(normal, 0.0f, 0, 1.0f, 0.0f, 0.0f);
    ProcessSystemTick(0);
    driver = new DemoDriver(g_characterId, matrix);
    tornado = new DemoTornado(0, driver, 0.0f, 0.0f, g_characterId, 0, 0.0f);
    anchor = ResolveJointByName(normal, lbl_806CF4BC);
    if (g_characterId == 4) {
        extra = new DemoNormal("boss_meka_koopa.dat", 0);
        joint = ResolveJointByName(extra, "challenge_meka_koopa_effect_set_joint");
    } else {
        extra = new DemoNormal("boss_koopa.dat", 0);
        joint = ResolveJointByName(extra, "challenge_koopa_effect_set_joint");
    }
    clNormal3D_SetScale(extra, 0.0f, 0, 1.0f, 0.0f, 0.0f);
    ProcessSystemTick(0);
    MObjDefaultClass_Override();
    effect = new DemoNormal("ef_cm5_02_opening.dat", 0);
    MObjDefaultClass_Restore();
    clNormal3D_SetScale(effect, 0.0f, 0, 1.0f, 0.0f, 0.0f);
    effectJoints[0] = ResolveJointByName(effect, "_circle_wind2_joint");
    effectJoints[1] = ResolveJointByName(effect, "_circle_wind4_joint");
    effectJoints[2] = ResolveJointByName(effect, "_wind_sphere_joint");
    effectJoints[3] = ResolveJointByName(effect, "_b_wind_joint");
    effectJoints[4] = ResolveJointByName(effect, "_g_wind_joint");
    bones[0] = ResolveJointByName(normal, "KP_callenge_zyougan01_joint");
    bones[1] = ResolveJointByName(normal, "KP_callenge_zyougan02_joint");
    bones[2] = ResolveJointByName(normal, "KP_callenge_zyougan03_joint");
    bones[3] = ResolveJointByName(normal, "KP_callenge_kp01_skydome_joint");
    bones[4] = ResolveJointByName(normal, "KP_callenge_kp03_skycloud_joint");
    g_raceCamera = 0;
    g_lakituStartAnimDone = 0;
    SetCourseScene3D(scene);
    drawHandle = SceneDrawList_RegisterArchive(normal->archive, 4);
    vfx = new DemoVfx;
    SetResourceLoadingFlag(1);
}

clCGameDemoKP::~clCGameDemoKP() {
    SetActiveCamera(0, 0);
    if (drawHandle >= 0) TransparentDraw_RemoveByOwner(drawHandle);
    SetPlayerCarObject(0);
    SetCourseScene3D(0);
    delete scene;
    Object_DtorWithGXSync(normal, 1);
    Object_DtorWithGXSync(extra, 1);
    Object_DtorWithGXSync(effect, 1);
    VisualEffectHolder_Dtor(tornado, 1);
    KartDriver_Dtor(driver, 1);
    delete vfx;
    ItemObjectManager_Reset();
    VfxSlotMgr_Shutdown();
    ClRomTable_PurgeAll();
    SceneDrawList_Reset();
    delete g_drawManager;
    g_drawManager = 0;
    SetResourceLoadingFlag(0);
    clRom_PurgeAll();
}

int clCGameDemoKP::Update() {
    if (first) {
        first = 0;
    } else {
        time += 1.0f;
        if (time >= 380.0f) {
            return 0xF;
        }
    }
    if (75.0f == time) {
        SoundMgr_Play(0xB5);
    }
    Object_SetField8_AndDirty(normal, time);
    clNormal3D_Exec(normal);
    {
        DemoScene *s = scene;
        float t = time;
        if (!(s->frame < 0.0f) && !(t < 0.0f)) {
            s->active = 1;
            s->frame = t;
        }
    }
    scene->Tick(-1.0f);
    Object_SetField8_AndDirty(extra, time);
    clNormal3D_Exec(extra);
    Object_SetField8_AndDirty(effect, time);
    clNormal3D_Exec(effect);
    if (effectJoints[0]) {
        if (time < 85.0f || time > 100.0f) {
            HSD_JObjSetFlagsAll(effectJoints[0], 0x10);
        } else {
            HSD_JObjClearFlagsAll(effectJoints[0], 0x10);
            float k = Saturate_Double((time - 85.0f) / 15.0f, 0.0f, 1.0f);
            DemoJObjSetScaleX(effectJoints[0], 1.2f * k + 1.0f);
            DemoJObjSetScaleY(effectJoints[0], 0.5f * k + 1.0f);
            DemoJObjSetScaleZ(effectJoints[0], 1.2f * k + 1.0f);
            JObjTree_SetAdjustColorAlpha(effectJoints[0], 255 - (int)(255.0f * k));
        }
    }
    if (effectJoints[1]) {
        if (time < 90.0f || time > 105.0f) {
            HSD_JObjSetFlagsAll(effectJoints[1], 0x10);
        } else {
            HSD_JObjClearFlagsAll(effectJoints[1], 0x10);
            float k = Saturate_Double((time - 90.0f) / 15.0f, 0.0f, 1.0f);
            DemoJObjSetScaleX(effectJoints[1], 1.2f * k + 1.0f);
            DemoJObjSetScaleY(effectJoints[1], 0.5f * k + 1.0f);
            DemoJObjSetScaleZ(effectJoints[1], 1.2f * k + 1.0f);
            JObjTree_SetAdjustColorAlpha(effectJoints[1], 255 - (int)(255.0f * k));
        }
    }
    if (effectJoints[2] && joint) {
        if (time > 80.0f) {
            HSD_JObjSetFlagsAll(effectJoints[2], 0x10);
        } else {
            float (*m)[4] = DemoJObjGetMtxPtr(joint);
            Vec pos;
            pos.x = m[0][3];
            pos.y = m[1][3];
            pos.z = m[2][3];
            pos.y += -265.0f;
            pos.z += -28.0f;
            DemoJObjSetTranslate(effectJoints[2], &pos);
            if (time >= 70.0f) {
                float k = Saturate_Double((time - 70.0f) / 10.0f, 0.0f, 1.0f);
                DemoJObjSetScaleX(effectJoints[2], 0.8f * k + 1.0f);
                DemoJObjSetScaleY(effectJoints[2], 1.0f - 0.9f * k);
            }
            JObjTree_TranslateTObjs(effectJoints[2], lbl_806CF4C0, lbl_806D1508);
        }
    }
    if (effectJoints[3] && effectJoints[4]) {
        if (time >= 90.0f || time <= 125.0f) {
            float k = Saturate_Double((time - 120.0f) / 5.0f, 0.0f, 1.0f);
            unsigned char level = 255.0f * k;
            JObjTree_SetAdjustColorAlpha(effectJoints[3], 255 - level);
            JObjTree_SetAdjustColorAlpha(effectJoints[4], 255 - level);
        }
    }
    JObjTree_TranslateTObjs(bones[0], 0.0f, 0.002f);
    JObjTree_TranslateTObjs(bones[1], 0.0f, -0.002f);
    JObjTree_TranslateTObjs(bones[2], 0.0f, -0.002f);
    boneFrame += 0.00087266444f;
    if (boneFrame >= 6.283184f) {
        boneFrame -= 6.283184f;
    }
    boneSpeed += 0.0005817763f;
    if (boneSpeed >= 6.283184f) {
        boneSpeed -= 6.283184f;
    }
    DemoJObjSetRotationY(bones[3], boneFrame);
    DemoJObjSetRotationY(bones[4], boneSpeed);
    Vec prev;
    prev.x = matrix[0][3];
    prev.y = matrix[1][3];
    prev.z = matrix[2][3];
    float angle = 0.0f;
    PSMTXScale(matrix, 1.45f, 1.45f, 1.45f);
    PSMTXConcat(DemoJObjGetMtxPtr(anchor), matrix, matrix);
    Vec cur;
    cur.x = matrix[0][3];
    cur.y = matrix[1][3];
    cur.z = matrix[2][3];
    Vec d;
    Vec3_Subtract(&cur, &prev, &d);
    float dist = Vec3_Magnitude(&d);
    if (0.0f != dist && time > 0.0f) {
        Vec fwd;
        fwd.x = matrix[0][2];
        fwd.y = matrix[1][2];
        fwd.z = matrix[2][2];
        Vec3_Normalize(&d, &d);
        Vec3_Normalize(&fwd, &fwd);
        Vec c;
        PSVECCrossProduct(&d, &fwd, &c);
        angle = 4.0f * (float)asin(c.x + c.y + c.z);
    }
    RenderObj_ItemStateMachine_Timed(driver, 0, angle, 0.06981111f * dist);
    TornadoEffect_Tick(tornado, GetDisplayBufferIndex());
    Vec eye;
    Vec target;
    CObj_LoadProjMatrix(scene, &eye);
    CObj_ApplyScissor(scene, &target);
    ItemObjectManager_Update();
    VfxSlotMgr_Update(eye, target);
    ScreenParticleLayer_Update(vfx);
    if (InputMgr_GetPlayer(GetInputManager(), 0)->Pressed(0x400)) {
        return 0xF;
    }
    return -2;
}

void clCGameDemoKP::Draw()
{
    if (scene->Ready() == 1) {
        clDrawMan_Buckets_Reset(GetDrawMan());
        TransparentDraw_SortAndDispatch();
        CObj_DebugVizPathFlush(scene);
        SceneFog_Apply();
        Object_RenderJObjTree(normal, 7);
        Object_RenderJObjTree(extra, 7);
        KartDriver_RenderTimed(driver, 0, 1);
        ItemObjectManager_Render();
        DrawEffect_TickAndCull();
        Object_RenderJObjTree(effect, 7);
        ScreenParticleLayer_Draw(vfx);
        clDrawMan_EndFrame_NoOp(GetDrawMan());
        clDrawMan_Buckets_Dispatch(GetDrawMan());
        unsigned char alpha = 0;
        float frame = time;
        if (frame < 30.0f) alpha = (255.0f - 255.0f * DemoClamp(frame / 30.0f, 0.0f, 1.0f));
        if (frame > 350.0f) alpha = (255.0f - 255.0f * DemoClamp((380.0f - frame) / 30.0f, 0.0f, 1.0f));
        if ((unsigned char)alpha) DebugDraw_ScreenFill(scene, 0, 1.0f, 0, 0, alpha, 0);
        scene->Render();
        HSD_StateInvalidate(0x7f);
    }
}
