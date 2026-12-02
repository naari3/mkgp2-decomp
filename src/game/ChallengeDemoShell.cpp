/*
 * 0x80124F2C..0x80125948: challenge demo with the nokonoko shells. The kart
 * gets a shell item, fires it at frame 100 and hit effects spawn on the
 * frames listed in ChallengeDemoShell_rodata_803559CC.
 */
#pragma cplusplus on
#include "game/DemoKartScene.h"
#include "game/types/KartDriver.h"
#include "game/types/clCGameDemo.h"

extern "C" {



extern const char *ChallengeDemoShell_data_806CF498;
extern const char *ChallengeDemoShell_data_806CF49C;
extern char lbl_806D6EDC[7];
extern char lbl_806D6EE4[5];
int sprintf(char *s, const char *format, ...);
void KartMovement_EquipItem(DemoDriver *driver, int item);
unsigned char RenderObj_UseItem(DemoDriver *driver, unsigned char a, unsigned char b);
void *DrawEffect_SpawnWithDescriptor(unsigned char type, const Vec *pos);
}

struct clCGameDemoDK : clCGameDemo {
    unsigned char first;
    float time;
    DemoScene *scene;
    int drawHandle;
    DemoNormal *normal;
    DemoNormal *shells;
    DemoDriver *driver;
    DemoTornado *tornado;
    Mtx matrix;
    HSD_JObj *joint;
    clCGameDemoDK();
    virtual int Update();
    virtual void Draw();
    virtual ~clCGameDemoDK();
};

static const float ChallengeDemoShell_rodata_803559CC[10] = {102.0f,120.0f,129.0f,151.0f,167.0f,170.0f,188.0f,210.0f,222.0f,228.0f};

static inline void SetupJointMatrix(HSD_JObj *jobj) {
    if (jobj == 0) {
        __assert(lbl_806D6EDC, 0x47C, lbl_806D6EE4);
    }
    if (jobj != 0) {
        if (jobj == 0) {
            __assert(lbl_806D6EDC, 0x25D, lbl_806D6EE4);
        }
        unsigned int flags = jobj->flags;
        unsigned char dirty = 0;
        if (!(flags & 0x00800000) && (flags & 0x40)) {
            dirty = 1;
        }
        if (dirty) {
            HSD_JObjSetupMatrixSub(jobj);
        }
    }
}

clCGameDemoDK::clCGameDemoDK() {
    first = 1;
    time = 0.0f;
    scene = 0;
    drawHandle = -1;
    normal = 0;
    driver = 0;
    tornado = 0;
    joint = 0;
    PSMTXIdentity(matrix);
    SetResourceLoadingFlag(0);
    DrawManager_GetOrCreate();
    DMAChannelManager_Init();
    SoundChannels_ClearAll();
    ItemObjectManager_Init();
    CourseObjectManager_Init();
    scene = new DemoScene(ChallengeDemoShell_data_806CF498, -1.0f, 0.0f);
    scene->Start(0.0f, 1.0f);
    normal = new DemoNormal(ChallengeDemoShell_data_806CF498, 0);
    clNormal3D_SetScale(normal, 0.0f, 0, 1.0f, 0.0f, 0.0f);
    ProcessSystemTick(0);
    driver = new DemoDriver(g_characterId, matrix);
    tornado = new DemoTornado(0, driver, 0.0f, 0.0f, g_characterId, 0, 0.0f);
    joint = ResolveJointByName(normal, ChallengeDemoShell_data_806CF49C);
    KartMovement_EquipItem(driver, 6);
    ProcessSystemTick(0);
    shells = new DemoNormal("challenge_demo_nokonoko.dat", 0);
    clNormal3D_SetScale(shells, 0.0f, 0, 1.0f, 0.0f, 0.0f);
    g_raceCamera = 0;
    g_lakituStartAnimDone = 0;
    SetCourseScene3D(scene);
    drawHandle = SceneDrawList_RegisterArchive(normal->archive, 4);
    SetResourceLoadingFlag(1);
}

clCGameDemoDK::~clCGameDemoDK() {
    SetActiveCamera(0, 0);
    if (drawHandle >= 0) {
        TransparentDraw_RemoveByOwner(drawHandle);
    }
    SetPlayerCarObject(0);
    SetCourseScene3D(0);
    delete scene;
    Object_DtorWithGXSync(normal, 1);
    Object_DtorWithGXSync(shells, 1);
    VisualEffectHolder_Dtor(tornado, 1);
    KartDriver_Dtor(driver, 1);
    ItemObjectManager_Reset();
    VfxSlotMgr_Shutdown();
    ClRomTable_PurgeAll();
    SceneDrawList_Reset();
    delete g_drawManager;
    g_drawManager = 0;
    SetResourceLoadingFlag(0);
    clRom_PurgeAll();
}


int clCGameDemoDK::Update() {
    if (first) {
        first = 0;
    } else {
        if ((time += 1.0f) >= 260.0f) {
            return 0xF;
        }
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
    Object_SetField8_AndDirty(shells, time);
    clNormal3D_Exec(shells);
    Vec prev;
    prev.x = matrix[0][3];
    prev.y = matrix[1][3];
    prev.z = matrix[2][3];
    float angle = 0.0f;
    PSMTXScale(matrix, 1.45f, 1.45f, 1.45f);
    HSD_JObj *j = joint;
    SetupJointMatrix(j);
    PSMTXConcat(j->mtx, matrix, matrix);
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
    Vec t;
    Vec eye;
    Vec target;
    for (unsigned int i = 0; i < 10; i++) {
        if (time == ChallengeDemoShell_rodata_803559CC[i]) {
            char name[0x100];
            sprintf(name, "challenge_demo_hit_%d_joint", i + 1);
            HSD_JObj *hj = ResolveJointByName(shells, name);
            if (hj != 0) {
                SetupJointMatrix(hj);
                t.x = hj->mtx[0][3];
                t.y = hj->mtx[1][3];
                t.z = hj->mtx[2][3];
                t.y += 5.0f;
                Vec p = t;
                DrawEffect_SpawnWithDescriptor(2, &p);
            }
        }
    }
    if (100.0f == time) {
        RenderObj_UseItem(driver, 0, 0);
        ((KartDriver *)driver)->itemResult = -1;
    }
    CObj_LoadProjMatrix(scene, &eye);
    CObj_ApplyScissor(scene, &target);
    ItemObjectManager_Update();
    VfxSlotMgr_Update(eye, target);
    if (InputMgr_GetPlayer(GetInputManager(), 0)->Pressed(0x400)) {
        return 0xF;
    }
    return -2;
}


void clCGameDemoDK::Draw() {
    if (scene->Ready() == 1) {
        clDrawMan_Buckets_Reset(GetDrawMan());
        TransparentDraw_SortAndDispatch();
        CObj_DebugVizPathFlush(scene);
        SceneFog_Apply();
        Object_RenderJObjTree(normal, 7);
        Object_RenderJObjTree(shells, 7);
        if (time >= 100.0f) {
            KartDriver_RenderTimed(driver, 0, 1);
            ItemObjectManager_Render();
            DrawEffect_TickAndCull();
        }
        clDrawMan_EndFrame_NoOp(GetDrawMan());
        clDrawMan_Buckets_Dispatch(GetDrawMan());
        float t = time;
        unsigned char alpha = 0;
        if (t < 30.0f) {
            alpha = 255.0f - 255.0f * DemoClamp(t / 30.0f, 0.0f, 1.0f);
        }
        if (t > 230.0f) {
            alpha = 255.0f - 255.0f * DemoClamp((260.0f - t) / 30.0f, 0.0f, 1.0f);
        }
        if (alpha) {
            DebugDraw_ScreenFill(scene, 0, 1.0f, 0, 0, alpha, 0);
        }
        scene->Render();
        HSD_StateInvalidate(0x7F);
    }
}
