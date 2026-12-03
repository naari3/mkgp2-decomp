/*
 * 0x8020F44C..0x80210078: kart demo scene with extra course objects and
 * three background models.
 */

#include "game/DemoKartScene.h"
#include "game/types/clCGameDemo.h"

extern "C" void PtrVec_InsertFill(void *v, void *pos, int n, const void *val);

template <class T> struct PtrVecData {
    int cap;
    int count;
    T *data;
    PtrVecData() : cap(0), count(0), data(0) {}
    ~PtrVecData() {
        if (data) {
            operator delete(data);
        }
    }
};

template <class T> struct PtrVecBase : PtrVecData<T> {
    PtrVecBase() {}
    ~PtrVecBase() {}
};

template <class T> struct PtrVec : PtrVecBase<T> {
    PtrVec() {}
    ~PtrVec() {}
    T *begin() { return this->data; }
    T *end() { return this->data + this->count; }
    void push_back(const T &v) { PtrVec_InsertFill(this, end(), 1, &v); }
};

/* The stadium effects the demo runs (sizes only; defined in clDNFlash.cpp,
 * clDNLensflare.cpp, clDNStartCamera.cpp). Their base is clMapEffectParts,
 * seen here without its inline destructor so the unit emits no copy. */
struct DemoObj {
    virtual ~DemoObj();
    virtual void Update();
    virtual void Draw();
};

struct clDNFlash : DemoObj {
    char pad[0x1300 - 4];
    clDNFlash(HSD_JObj *joint);
};

struct clDNLensflare : DemoObj {
    char pad[0x14 - 4];
    clDNLensflare();
};

struct clDNStartCamera : DemoObj {
    char pad[0x158 - 4];
    clDNStartCamera(HSD_JObj *joint);
};

extern "C" {
extern const char lbl_803C36A8[] = "challenge_demo_dn.dat";
extern const char lbl_803C36C0[] = "DN_stadium_waluigi_null_joint";
extern const char lbl_803C36E0[] = "DNA_waluigi_tv.dat";
extern const char lbl_803C36F4[] = "DNA_audience_all.dat";
extern const char lbl_803C370C[] = "DNA_dino_f.dat";
extern const char lbl_803C371C[] = "DNA_dino_as.dat";
extern const char lbl_803C372C[] = "DNA_dino_a_walk.dat";
extern const char lbl_803C3740[] = "DNA_spotlight_a.dat";
extern const char lbl_803C3754[] = "DNA_dino_b.dat";
extern const char lbl_803C3764[] = "DNA_airship_as.dat";
extern const char lbl_803C3778[] = "DNA_startgate_challenge.dat";
const char *g_demoDNStadiumModels[9] = {lbl_803C36E0, lbl_803C36F4, lbl_803C370C, lbl_803C371C, lbl_803C372C, lbl_803C3740, lbl_803C3754, lbl_803C3764, lbl_803C3778};
extern const char *g_demoDNDatName;
extern const char *g_demoDNWaluigiJointName;


extern char lbl_806DAD1C[7];
extern char lbl_806DAD24[5];
}


struct clCGameDemoDN : clCGameDemo {
    unsigned char first;
    float time;
    clACamera *scene;
    int drawHandle;
    clNormal3D *normal;
    DemoDriver *driver;
    DemoTornado *tornado;
    Mtx matrix;
    HSD_JObj *joint;
    PtrVec<DemoObj *> objs;
    PtrVec<clNormal3D *> models;
    clCGameDemoDN();
    virtual int Update();
    virtual void Draw();
    virtual ~clCGameDemoDN();
};

static inline void SetupJointMatrix(HSD_JObj *jobj) {
    if (jobj == 0) {
        __assert(lbl_806DAD1C, 0x47C, lbl_806DAD24);
    }
    if (jobj != 0) {
        if (jobj == 0) {
            __assert(lbl_806DAD1C, 0x25D, lbl_806DAD24);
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
    SetResourceLoadingFlag(0);
    DrawManager_GetOrCreate();
    DMAChannelManager_Init();
    SoundChannels_ClearAll();
    ItemObjectManager_Init();
    CourseObjectManager_Init();
    scene = new clACamera(g_demoDNDatName, -1.0f, 0.0f);
    scene->Start(0.0f, 1.0f);
    normal = new clNormal3D(g_demoDNDatName, 0);
    clNormal3D_SetScale(normal, 0.0f, 0, 1.0f, 0.0f, 0.0f);
    ProcessSystemTick(0);
    driver = new DemoDriver(g_characterId, matrix);
    tornado = new DemoTornado(0, driver, 0.0f, 0.0f, g_characterId, 0, 0.0f);
    joint = ResolveJointByName(normal, g_demoDNWaluigiJointName);
    g_playerRenderObj = driver;
    objs.push_back(new clDNFlash(ResolveJointByName(normal, "DN_stadium_DNA_all_joint")));
    objs.push_back(new clDNLensflare);
    objs.push_back(new clDNStartCamera(ResolveJointByName(normal, "DN_stadium_DNA_all_joint")));
    ProcessSystemTick(0);
    clNormal3D *m = 0;
    for (int i = 0; i < 3; i++) {
        m = new clNormal3D(g_demoDNStadiumModels[i], 0);
        clNormal3D_SetScale(m, 0.0f, 0, 1.0f, 0.0f, 0.0f);
        models.push_back(m);
    }
    g_raceCamera = 0;
    g_lakituStartAnimDone = 0;
    SetCourseScene3D(scene);
    drawHandle = SceneDrawList_RegisterArchive(normal->archive, 4);
    SetResourceLoadingFlag(1);
}
clCGameDemoDN::~clCGameDemoDN() {
    SetActiveCamera(0, 0);
    g_playerRenderObj = 0;
    if (drawHandle >= 0) {
        TransparentDraw_RemoveByOwner(drawHandle);
    }
    SetPlayerCarObject(0);
    SetCourseScene3D(0);
    for (DemoObj **o = objs.begin(); o != objs.end(); o++) {
        delete *o;
    }
    for (clNormal3D **m = models.begin(); m != models.end(); m++) {
        delete *m;
    }
    delete scene;
    delete normal;
    delete tornado;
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

int clCGameDemoDN::Update() {
    if (first) {
        first = 0;
    } else {
        if ((time += 1.0f) >= 270.0f) {
            return 0xF;
        }
    }
    Object_SetField8_AndDirty(normal, time);
    clNormal3D_Exec(normal);
    {
        clACamera *s = scene;
        float t = time;
        if (!(s->frame < 0.0f) && !(t < 0.0f)) {
            s->restart = 1;
            s->frame = t;
        }
    }
    scene->Tick(-1.0f);
    Vec prev;
    prev.x = matrix[0][3];
    prev.y = matrix[1][3];
    prev.z = matrix[2][3];
    PSMTXScale(matrix, 1.0f, 1.0f, 1.0f);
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
        asin(c.x + c.y + c.z);
    }
    float speed = 0.06981111f * dist;
    RenderObj_ItemStateMachine_Timed(driver, 0, 0.0f, speed);
    TornadoEffect_Tick(tornado, GetDisplayBufferIndex());
    Vec eye;
    Vec target;
    CObj_LoadProjMatrix(scene, &eye);
    CObj_ApplyScissor(scene, &target);
    ItemObjectManager_Update();
    VfxSlotMgr_Update(eye, target);
    for (clNormal3D **m = models.begin(); m != models.end(); m++) {
        clNormal3D_Exec(*m);
        Object_DriveAnimMatrix(*m);
    }
    for (DemoObj **o = objs.begin(); o != objs.end(); o++) {
        (*o)->Update();
    }
    return InputMgr_GetPlayer(GetInputManager(), 0)->IsPressed(0x400) ? 0xF : -2;
}

void clCGameDemoDN::Draw() {
    if (scene->Ready() == 1) {
        clDrawMan_Buckets_Reset(GetDrawMan());
        TransparentDraw_SortAndDispatch();
        CObj_DebugVizPathFlush(scene);
        SceneFog_Apply();
        Object_RenderJObjTree(normal, 7);
        for (clNormal3D **m = models.begin(); m != models.end(); m++) {
            Object_RenderJObjTree(*m, 7);
        }
        for (DemoObj **o = objs.begin(); o != objs.end(); o++) {
            (*o)->Draw();
        }
        KartDriver_RenderTimed(driver, 0, 1);
        ItemObjectManager_Render();
        DrawEffect_TickAndCull();
        clDrawMan_EndFrame_NoOp(GetDrawMan());
        clDrawMan_Buckets_Dispatch(GetDrawMan());
        float t = time;
        unsigned char alpha = 0;
        if (t < 30.0f) {
            alpha = 255.0f - 255.0f * DemoClamp(t / 30.0f, 0.0f, 1.0f);
        }
        if (t > 240.0f) {
            alpha = 255.0f - 255.0f * DemoClamp((270.0f - t) / 30.0f, 0.0f, 1.0f);
        }
        if (alpha) {
            DebugDraw_ScreenFill(scene, 0, 1.0f, 0, 0, alpha, 0);
        }
        scene->Render();
        HSD_StateInvalidate(0x7F);
    }
}

