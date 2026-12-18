/* This unit emits the weak copy of clACamera's destructor. */
#define DEMO_SCENE_INLINE_DTOR
#include "game/DemoKartScene.h"
#include "game/types/clCGameDemo.h"
#include "game/singleton.h"
extern "C" {
const char *g_challengeMapWCFile = "WC_challenge_map.dat";
const char *g_challengeDemoWCPlayerJoint = "challenge_demo_player_set_joint";
void KartItem_CancelAndQueueDefault(DemoDriver *);
void SetAnimWallHitA(DemoDriver *);
void SetAnimWallHitB(DemoDriver *);
}
#include "game/types/clWCBlossom.h"
#include "game/types/clCGameDemoWC.h"
float g_demoWCEventFrames[6] = {0.0f,30.0f,120.0f,130.0f,220.0f,-1.0f};
int g_demoWCEventActions[6] = {0,2,0,1,2,0};
void clCGameDemo::Draw() {}
int clCGameDemo::Update() {}
clCGameDemoWC::clCGameDemoWC()
{
    first = 1;
    frame = 0.0f;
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
    scene = new clACamera(g_challengeMapWCFile, (-1.0f), 0.0f);
    scene->Start(0.0f, 1.0f);
    normal = new clNormal3D(g_challengeMapWCFile, 0);
    clNormal3D_SetScale(normal, 0.0f, 0, 1.0f, 0.0f, 0.0f);
    ProcessSystemTick(0);
    driver = new DemoDriver(g_characterId, matrix);
    tornado = new TornadoEffect(0, driver, 0.0f, 0.0f, g_characterId, 0, 0.0f);
    joint = ResolveJointByName(normal, g_challengeDemoWCPlayerJoint);
    event = 0;
    blossom = new clWCBlossom;
    g_raceCamera = 0;
    g_lakituStartAnimDone = 0;
    SetCourseScene3D(scene);
    drawHandle = SceneDrawList_RegisterArchive(normal->archive, 4);
    SetResourceLoadingFlag(1);
}

/* HSD jobj.h inlines retain their independent argument assertions. */
static inline int JointMatrixIsDirty(HSD_JObj *joint)
{
    unsigned char dirty;
    if (!joint) __assert("jobj.h", 0x25d, "jobj");
    dirty = 0;
    if (!(joint->flags & 0x800000) && (joint->flags & 0x40)) dirty = 1;
    return dirty;
}
static inline void JointSetupMatrix(HSD_JObj *joint)
{
    if (!joint) __assert("jobj.h", 0x47c, "jobj");
    if (joint && JointMatrixIsDirty(joint)) HSD_JObjSetupMatrixSub(joint);
}
static inline void SceneSetFrame(clACamera *scene, float frame)
{
    if (!(scene->frame < 0.0f) && !(frame < 0.0f)) {
        scene->restart = 1;
        scene->frame = frame;
    }
}

int clCGameDemoWC::Update()
{
    Vec previous, current, delta, eye, target;
    float distance;
    HSD_JObj *joint;
    if (this->first) this->first = 0;
    else {
        if (270.0f <= (this->frame += 1.0f)) return 15;
    }
    Object_SetField8_AndDirty(this->normal, this->frame);
    clNormal3D_Exec(this->normal);
    SceneSetFrame(this->scene, this->frame);
    this->scene->Tick((-1.0f));
    this->blossom->Update();
    previous.x = this->matrix[0][3];
    previous.y = this->matrix[1][3];
    previous.z = this->matrix[2][3];
    PSMTXScale(this->matrix, 1.45f, 1.45f, 1.45f);
    joint = this->joint;
    JointSetupMatrix(joint);
    PSMTXConcat(joint->mtx, this->matrix, this->matrix);
    current.x = this->matrix[0][3];
    current.y = this->matrix[1][3];
    current.z = this->matrix[2][3];
    Vec3_Subtract(&current, &previous, &delta);
    distance = (-1.0f) * Vec3_Magnitude(&delta);
    if (0.0f <= g_demoWCEventFrames[this->event] && g_demoWCEventFrames[this->event] <= this->frame) {
        DemoDriver *driver = this->driver;
        switch (g_demoWCEventActions[this->event]) {
        case 0: KartItem_CancelAndQueueDefault(driver); break;
        case 1: SetAnimWallHitB(driver); break;
        case 2: SetAnimWallHitA(driver); break;
        }
        this->event++;
    }
    RenderObj_ItemStateMachine_Timed(this->driver, 0, 0.0f, 0.06981111f * distance);
    TornadoEffect_Tick(this->tornado, GetDisplayBufferIndex());
    CObj_GetEyePosition(this->scene, &eye);
    CObj_GetInterest(this->scene, &target);
    ItemObjectManager_Update();
    VfxSlotMgr_Update(eye, target);
    return InputMgr_GetPlayer(GetInputManager(), 0)->IsPressed(0x400) ? 15 : -2;
}

static inline float Clamp(float v, float lo, float hi)
{
    if (v < lo) return lo;
    if (v > hi) return hi;
    return v;
}

void clCGameDemoWC::Draw()
{
    unsigned char alpha;
    float frame;
    if (this->scene->Ready() == 1) {
        clDrawMan_Buckets_Reset(SINGLETON_INSTANCE(g_drawManager));
        TransparentDraw_SortAndDispatch();
        CObj_DebugVizPathFlush(this->scene);
        SceneFog_Apply();
        Object_RenderJObjTree(this->normal, 7);
        KartDriver_RenderTimed(this->driver, 0, 1);
        this->blossom->Draw();
        ItemObjectManager_Render();
        DrawEffect_TickAndCull();
        clDrawMan_EndFrame_NoOp(SINGLETON_INSTANCE(g_drawManager));
        clDrawMan_Buckets_Dispatch(SINGLETON_INSTANCE(g_drawManager));
        alpha = 0;
        frame = this->frame;
        if (frame < 30.0f)
            alpha = 255.0f - 255.0f * Clamp(frame / 30.0f, 0.0f, 1.0f);
        if (frame > 240.0f)
            alpha = 255.0f - 255.0f * Clamp((270.0f - frame) / 30.0f, 0.0f, 1.0f);
        if (alpha) DebugDraw_ScreenFill(this->scene, 0, 0, 0, alpha, 0, 1.0f);
        this->scene->Render();
        HSD_StateInvalidate(0x7f);
    }
}

clCGameDemoWC::~clCGameDemoWC()
{
    SetActiveCamera(0, 0);
    if (drawHandle >= 0) TransparentDraw_RemoveByOwner(drawHandle);
    SetPlayerCarObject(0);
    SetCourseScene3D(0);
    delete scene;
    Object_DtorWithGXSync(normal, 1);
    delete blossom;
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

/* Empty debug hooks (called from clEzMenu with arguments); the original
 * bodies were compiled out. Last in the file, so -inline deferred emits
 * them first, at 0x800ADDA0. */
extern "C" void clCGameDemoWC_StubBlr_800adda8(void) {
}

extern "C" void clCGameDemoWC_StubBlr_800adda4(void) {
}

extern "C" void clCGameDemoWC_StubBlr_800adda0(void) {
}
