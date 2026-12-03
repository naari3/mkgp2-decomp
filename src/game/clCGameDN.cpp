#include "game/singleton.h"
extern "C" { unsigned char SoundMgr_IsActive(int); void SoundMgr_Stop(int); }
/* clCGameDN::clCGameDN (0x80213210): constructor of the jump-distance
 * minigame mode. Builds the player kart, camera, HUD, goal lines and
 * landing-grid objects. */

#include "game/types/size_t.h"
#include "game/types/Vec3.h"
#include "game/types/XZ.h"
#include "game/types/Rect.h"
#include "game/types/clInputInterface.h"
#include "game/types/KartMove.h"
#include "game/types/ResCtrl.h"
typedef Vec3 Vec;

void *operator new(size_t size);
void operator delete(void *p) throw();

extern "C" {
/* .rodata 0x803C3858..0x803C3DD8 (owned by this TU so the pool base matches) */
static const unsigned int JumpDistanceMode_Init_rodata_803C3858[0x102] = {
    0x00000000, 0x00000000, 0x00000000, 0x3F800000, 0x3F333333, 0x3F666666,
    0x00000000, 0x00000000, 0x43FA0000, 0x42855556, 0x447A0000, 0x42855556,
    0x44FA0000, 0x42855556, 0x453B8000, 0x42855556, 0x457A0000, 0x42855556,
    0x459C4000, 0x42855556, 0x00000000, 0x00000000, 0x43FA0000, 0x42855556,
    0x447A0000, 0x42855556, 0x44FA0000, 0x42855556, 0x453B8000, 0x42855556,
    0x457A0000, 0x42855556, 0x459C4000, 0x42855556, 0x00000000, 0x00000000,
    0x43FA0000, 0x42855556, 0x447A0000, 0x42855556, 0x44FA0000, 0x42855556,
    0x453B8000, 0x42855556, 0x457A0000, 0x42855556, 0x459C4000, 0x42855556,
    0x00000000, 0x00000000, 0x43FA0000, 0x42855556, 0x447A0000, 0x42855556,
    0x44FA0000, 0x42855556, 0x453B8000, 0x42855556, 0x457A0000, 0x42855556,
    0x459C4000, 0x42855556, 0x00000000, 0x00000000, 0x43FA0000, 0x42855556,
    0x447A0000, 0x42855556, 0x44FA0000, 0x42855556, 0x453B8000, 0x42855556,
    0x457A0000, 0x42855556, 0x459C4000, 0x42855556, 0x00000000, 0x00000000,
    0x43FA0000, 0x42855556, 0x447A0000, 0x42855556, 0x44FA0000, 0x42855556,
    0x453B8000, 0x42855556, 0x457A0000, 0x42855556, 0x459C4000, 0x42855556,
    0x00000000, 0x00000000, 0x43FA0000, 0x42855556, 0x447A0000, 0x42855556,
    0x44FA0000, 0x42855556, 0x453B8000, 0x42855556, 0x457A0000, 0x42855556,
    0x459C4000, 0x42855556, 0x00000000, 0x00000000, 0x43FA0000, 0x42855556,
    0x447A0000, 0x42855556, 0x44FA0000, 0x42855556, 0x453B8000, 0x42855556,
    0x457A0000, 0x42855556, 0x459C4000, 0x42855556, 0x00000000, 0x00000000,
    0x43FA0000, 0x42855556, 0x447A0000, 0x42855556, 0x44FA0000, 0x42855556,
    0x453B8000, 0x42855556, 0x457A0000, 0x42855556, 0x459C4000, 0x42855556,
    0x00000000, 0x00000000, 0x43FA0000, 0x42855556, 0x447A0000, 0x42855556,
    0x44FA0000, 0x42855556, 0x453B8000, 0x42855556, 0x457A0000, 0x42855556,
    0x459C4000, 0x42855556, 0x00000000, 0x00000000, 0x43FA0000, 0x42855556,
    0x447A0000, 0x42855556, 0x44FA0000, 0x42855556, 0x453B8000, 0x42855556,
    0x457A0000, 0x42855556, 0x459C4000, 0x42855556, 0x00000000, 0x00000000,
    0x43FA0000, 0x42855556, 0x447A0000, 0x42855556, 0x44FA0000, 0x42855556,
    0x453B8000, 0x42855556, 0x457A0000, 0x42855556, 0x459C4000, 0x42855556,
    0x00000000, 0x00000000, 0x43FA0000, 0x42A6AAAB, 0x447A0000, 0x42A6AAAB,
    0x44FA0000, 0x42A6AAAB, 0x453B8000, 0x42A6AAAB, 0x457A0000, 0x42A6AAAB,
    0x459C4000, 0x42A6AAAB, 0x00000000, 0x00000000, 0x43FA0000, 0x42A6AAAB,
    0x447A0000, 0x42A6AAAB, 0x44FA0000, 0x42A6AAAB, 0x453B8000, 0x42A6AAAB,
    0x457A0000, 0x42A6AAAB, 0x459C4000, 0x42A6AAAB, 0x00000000, 0x00000000,
    0x43FA0000, 0x42A6AAAB, 0x447A0000, 0x42A6AAAB, 0x44FA0000, 0x42A6AAAB,
    0x453B8000, 0x42A6AAAB, 0x457A0000, 0x42A6AAAB, 0x459C4000, 0x42A6AAAB,
    0x00000000, 0x00000000, 0x43FA0000, 0x42A6AAAB, 0x447A0000, 0x42A6AAAB,
    0x44FA0000, 0x42A6AAAB, 0x453B8000, 0x42A6AAAB, 0x457A0000, 0x42A6AAAB,
    0x459C4000, 0x42A6AAAB, 0x00000000, 0x00000000, 0x43FA0000, 0x42A6AAAB,
    0x447A0000, 0x42A6AAAB, 0x44FA0000, 0x42A6AAAB, 0x453B8000, 0x42A6AAAB,
    0x457A0000, 0x42A6AAAB, 0x459C4000, 0x42A6AAAB, 0x00000000, 0x00000000,
    0x43FA0000, 0x42A6AAAB, 0x447A0000, 0x42A6AAAB, 0x44FA0000, 0x42A6AAAB,
    0x453B8000, 0x42A6AAAB, 0x457A0000, 0x42A6AAAB, 0x459C4000, 0x42A6AAAB,
};
static const unsigned int lbl_803C3C60[12] = {
    0x44340000, 0x00000000, 0xC5AFF000, 0x43F00000, 0x00000000, 0xC5AFF000,
    0x43F00000, 0x00000000, 0xC505C000, 0x44340000, 0x00000000, 0xC505C000,
};
static const unsigned int lbl_803C3C90[12] = {
    0x44480000, 0x00000000, 0xC5CB2000, 0x43C80000, 0x00000000, 0xC5CB2000,
    0x43C80000, 0x00000000, 0xC4BB8000, 0x44480000, 0x00000000, 0xC4BB8000,
};
static const unsigned int lbl_803C3CC0[12] = {
    0x44480000, 0x00000000, 0xC5D61000, 0x43C80000, 0x00000000, 0xC5D61000,
    0x43C80000, 0x00000000, 0xC48FC000, 0x44480000, 0x00000000, 0xC48FC000,
};
extern const float JumpDistanceMode_rodata_803C3CF0[14] = {
    330.0f, 63.25f, 318.0f, 79.25f, 358.0f, 79.25f, 399.0f, 79.25f,
    355.0f, 38.25f, 380.0f, 38.25f, 405.0f, 38.25f,
};
static const float s_gridX[5] = { 490.0f, 523.0f, 556.0f, 589.0f, 622.0f };
static const float s_gridY[3] = { 43.0f, 78.0f, 113.0f };
static const Vec s_markerScale = { 0.0f, 0.0f, -5.0f };
extern const Rect JumpDistanceMode_UpdateGameplay_rodata_803C3D54 = { 300.0f, -7500.0f, 1000.0f, -800.0f };
extern const float JumpDistanceMode_HandlePhysics_rodata_803C3D64[7] = { 1900.0f, -7800.0f, 2100.0f, -7400.0f, 0.0f, 0.0f, 0.0f };
extern const Vec3 JumpDistanceMode_rodata_803C3D80 = { 0.0f, 0.0f, 0.0f };


extern char __vt__7clCGame[];
extern char __vt__9clCGameDN[];
extern int g_ccClass;
extern int g_characterId;
extern int g_kartStartSlot;
extern unsigned char g_lakituStartAnimDone;
extern void *g_playerRenderObj;
extern void *g_raceCamera;
extern unsigned char g_raceEnded;
extern float g_raceTimeRemaining;
extern int g_reverseRoundFlag;
extern struct WeatherSystem *g_weatherSystem;
extern int lbl_806D12BC;

void DrawManager_GetOrCreate(void);
void SetResourceLoadingFlag(unsigned char on);
void DMAChannelManager_Init(void);
void TransitionEffect_GetOrCreate(void);
void SoundChannels_ClearAll(void);
void ItemObjectManager_Init(void);
void CourseObjectManager_Init(void);
void *GetCourseDataPtr(void);
struct HSD_LObj *HSD_LObjLoadDesc(void *desc);
void SetActiveCamera(int idx, void *camera);
void ProcessSystemTick(int arg);
void *GetRaceContextPtr(void);
void RankingTable_Init(void *);
void SoundDriver_GetOrCreate(int arg);
int GetDisplayBufferIndex(void);
int GetKartStartSlot(int);
void GetStartPosition(int idx, float *x, float *y, float *z);
float GetCourseStartYaw(void);
void CarObject_SetPosition(void *car, Vec *pos);
struct KartDriver *CarObject_GetRenderObj(struct CarObject *car);
void *CarObject_GetKartMovementPtr(void *car);
void KartMovement_EquipItem(void *obj, int item);
void ItemSelectChildSprite_SetItem(void *obj, int item, int arg);
void SetPlayerCarObject(void *car);
const char **GetKartModelNameEntry(int chara, int arg);
void Vec3_Subtract(const Vec *a, const Vec *b, Vec *out);
void Vec3_Normalize(Vec *src, Vec *dst);
void Scene3D_GetCameraPos(void *scene, float *a, float *b);
void Scene3D_SetupProjection(void *scene, float a, float b);
void HUD_RegisterOverlay(void *hud, int id, int arg);
void SetCourseScene3D(void *scene);
int MiniGame_GetTimerValue(void);
void PreloadEffectResources(int id);
float *MiniGame_GetCourseData(void);
void clCSModel_SetScreenScale(void *obj, float a, float b);
void clCSModel_SetScale(void *obj, float x, float y, float z);
void clCSModel_SetPos(void *obj, float x, float y, float z);
void InitRumbleController(int arg);
void SetRumbleOutput(int a, int b);
}

#include "game/types/KartDriver.h"

#include "game/types/CourseEnvironment.h"
#include "game/types/clShadow.h"
struct CarObject { virtual void v0(); virtual ~CarObject(); char pad004[0x28-4]; KartMove *move; char pad02C[0xD4-0x2C]; unsigned char stepping; char tail[0x118-0xD5]; CarObject(int, int, float, float, float, int, int, int, int, int, int); };
static inline int GetCC() { return g_ccClass; }
static inline int GetChara() { return g_characterId; }
struct CtorCar { char data[0x118]; CtorCar(int, int, float, float, float, int, int, int, int, int, int); };
struct PlayerCar : CtorCar {
    PlayerCar(Vec *pos, int chara, int cc)
        : CtorCar(GetDisplayBufferIndex(), chara, pos->x, pos->z, GetCourseStartYaw(), cc, 0, 1, 7, 0, 0) {}
};
struct ItemSlot { char data[0x44]; ItemSlot(int arg); ~ItemSlot(); };
#include "game/types/LakituStart.h"
#include "game/types/clCamera.h"
#include "game/types/ChallengeGoalCamera.h"
/* The 0x324-byte copy of the kart movement that PredictLanding steps. */
struct KartMovement {
    unsigned char pad_000[0x40];
    float pos[3];
    unsigned char pad_04C[0x1F8];
    unsigned char gate244;
    unsigned char pad_245[0x78];
    unsigned char airborne;
    unsigned char pad_2BE[0x16];
    float steer2d4;
    unsigned char pad_2D8[0x4C];
    KartMovement(const KartMovement &src);
    ~KartMovement();
};
#include "game/types/HUD.h"
struct SpriteHandle;
extern "C" void SpriteHandle_Destroy(SpriteHandle *);
#include "game/types/clCGameDN.h"
inline TimerDisplay::~TimerDisplay() { for (int i=0;i<7;i++) SpriteHandle_Destroy(digits[i]); }
#include "game/types/WeatherSystem.h"
#include "game/types/clCSModel.h"

inline JDCamera::JDCamera(void *s) {
    state = 0;
    cobj = s;
    pos.x = pos.y = pos.z = t = 0.0f;
    vel.x = vel.y = vel.z = 0.0f;
}

inline GoalLine::GoalLine(const GoalLinePair *pair) {
        pts = g_reverseRoundFlag == 0 ? pair->fwd : pair->rev;
        Vec3_Subtract(&pts[1], &pts[0], &dir);
        Vec3_Normalize(&dir, &dir);
        normal.x = -dir.z;
        normal.y = dir.y;
        normal.z = dir.x;
}

inline JumpGauge::~JumpGauge() { if (SoundMgr_IsActive(0x42)) SoundMgr_Stop(0x42); }
inline void JumpGauge::Set(int n) {
        count = n;
        div = n;
        step = 1.0f / div;
}
inline JumpGauge::JumpGauge() {
        start = 0;
        running = 0;
        landed = 0;
        count = 0;
        div = 1;
        step = 1.0f;
        spin = 0.0f;
        lift = 0.0f;
        Set(3);
}

inline LandingGrid::~LandingGrid() { delete markers[0]; delete markers[1]; }

inline LandingGrid::LandingGrid(const char *m0, const char *m1, const Vec *pos, const float *xs, const float *ys) {
    int i;

    markers[0] = 0;
    next = 0;
    pending = 0;
    delay = 0;
    spin = 0.0f;
    sparkle = 0;
    markers[0] = new clCSModel((void *)m0, 1);
    clCSModel_SetScreenScale(markers[0], 0.0f, 1.0f);
    clCSModel_SetScale(markers[0], 0.015f, 0.015f, 0.015f);
    clCSModel_SetPos(markers[0], pos->x, pos->y, pos->z);
    markers[1] = new clCSModel((void *)m1, 1);
    clCSModel_SetScreenScale(markers[1], 0.0f, 1.0f);
    clCSModel_SetScale(markers[1], 0.015f, 0.015f, 0.015f);
    clCSModel_SetPos(markers[1], pos->x, pos->y, pos->z);
    for (i = 0; i < 15; i++) {
        cells[i].x = cells2[i].x = xs[i % 5];
        cells[i].y = cells2[i].y = ys[i / 5];
        cells[i].rot = cells2[i].rot = 0.0f;
        cells[i].alpha = cells2[i].alpha = 0.0f;
        cells[i].frame = cells2[i].frame = 0;
        cells[i].visible = cells2[i].visible = 0;
        cells[i].slots[0].age = cells2[i].slots[0].age = -1;
        cells[i].slots[1].age = cells2[i].slots[1].age = -1;
        cells[i].slots[2].age = cells2[i].slots[2].age = -1;
        cells[i].slots[3].age = cells2[i].slots[3].age = -1;
        cells[i].slots[4].age = cells2[i].slots[4].age = -1;
    }
}


#include "game/types/VObj.h"
#include "game/types/HsdObj.h"


extern "C" {
extern void *g_raceCamera;
extern VObj *g_itemBoxManager;
extern VObj *g_screenEffect;
extern VObj *g_drawManager;
void SetRumbleOutput(int a, int b);
void DestroyRumbleController(void);
void WeatherSystem_Dtor(VObj *w, int del);
void SetActiveCamera(int a, void *cam);
void SetPlayerCarObject(void *car);
void SpriteHandle_Destroy(SpriteHandle *h);
void ItemObjectManager_Reset(void);
void VfxSlotMgr_Shutdown(void);
void ClRomTable_PurgeAll(void);
void *GetRaceContextPtr(void);
void RankingTable_Init(void *ctx);
void SceneDrawList_Reset(void);
void SpriteHandle_ResetAll(void);
void SetResourceLoadingFlag(unsigned char on);
void clRom_PurgeAll(void);
}


extern "C" SpriteHandle *SpriteHandle_CreateDefault(ResCtrl *, int);
extern "C" void ResCtrl_Clear(ResCtrl *);

/* TimerDisplay::TimerDisplay (0x80213A64): builds the seven digit/label sprites
 * from one local ResCtrl descriptor, resetting it between sprites. */
/* The descriptor is reset through a null-checking helper. The check folds
 * away, but it splits the block, so the tens digit stays computed before
 * the reset call instead of being substituted into its use. */
static inline void ResetDesc(ResCtrl *rc) {
    if (rc) ResCtrl_Clear(rc);
}
TimerDisplay::TimerDisplay(int input) {
    value = 0;
    target = input;
    exiting = 0;
    slide = 0.0f;
    ResCtrl desc;
    desc.resId = 0x1b72;
    desc.flag = 1;
    desc.x = JumpDistanceMode_rodata_803C3CF0[0];
    desc.y = JumpDistanceMode_rodata_803C3CF0[1];
    desc.z = 1.0f;
    digits[0] = SpriteHandle_CreateDefault(&desc, 4);
    ResetDesc(&desc);
    desc.resId = 0x1ecd;
    desc.flag = 1;
    desc.x = JumpDistanceMode_rodata_803C3CF0[2];
    desc.y = JumpDistanceMode_rodata_803C3CF0[3];
    desc.z = 1.0f;
    digits[1] = SpriteHandle_CreateDefault(&desc, 4);
    desc.flag = 1;
    desc.x = JumpDistanceMode_rodata_803C3CF0[4];
    desc.y = JumpDistanceMode_rodata_803C3CF0[5];
    desc.z = 1.0f;
    digits[2] = SpriteHandle_CreateDefault(&desc, 4);
    ResetDesc(&desc);
    desc.resId = 0x1b73;
    desc.flag = 1;
    desc.x = JumpDistanceMode_rodata_803C3CF0[6];
    desc.y = JumpDistanceMode_rodata_803C3CF0[7];
    desc.z = 1.0f;
    digits[3] = SpriteHandle_CreateDefault(&desc, 4);
    int digit = (input / 100) % 10;
    ResetDesc(&desc);
    int id = 0x1ecd;
    if (digit != 0) id = digit + 0x1b73;
    desc.resId = id;
    desc.flag = 1;
    desc.x = JumpDistanceMode_rodata_803C3CF0[8];
    desc.y = JumpDistanceMode_rodata_803C3CF0[9];
    desc.z = 1.0f;
    desc.scaleY = desc.scaleX = 0.7f;
    digits[4] = SpriteHandle_CreateDefault(&desc, 4);
    int tens = (input / 10) % 10;
    ResetDesc(&desc);
    desc.resId = tens + 0x1b73;
    desc.flag = 1;
    desc.x = JumpDistanceMode_rodata_803C3CF0[10];
    desc.y = JumpDistanceMode_rodata_803C3CF0[11];
    desc.z = 1.0f;
    desc.scaleY = desc.scaleX = 0.7f;
    digits[5] = SpriteHandle_CreateDefault(&desc, 4);
    ResetDesc(&desc);
    desc.resId = input % 10 + 0x1b73;
    desc.flag = 1;
    desc.x = JumpDistanceMode_rodata_803C3CF0[12];
    desc.y = JumpDistanceMode_rodata_803C3CF0[13];
    desc.z = 1.0f;
    desc.scaleY = desc.scaleX = 0.7f;
    digits[6] = SpriteHandle_CreateDefault(&desc, 4);
}

clCGameDN::clCGameDN() {
    Vec pos;
    float camA, camB;
    float *course;

    car = 0;
    lakitu = 0;
    env = 0;
    scene = 0;
    goalCam = 0;
    itemSlot = 0;
    shadow = 0;
    lights = 0;
    hud = 0;
    timer = 0;
    lines[0] = 0;
    lines[1] = 0;
    lines[2] = 0;
    gauge = 0;
    introCam = 0;
    ready = 0;
    reached = 0;
    endDelay = 0;
    resultFrames = 0;
    state = 0;
    target = 100.0f;
    distance = 0.0f;
    speed = 0.0f;
    x6C = 0;
    x6D = 0;
    sim = 0;
    launchTimer = 0.0f;
    x78 = 0;
    pastGoal = 0;
    DrawManager_GetOrCreate();
    SetResourceLoadingFlag(0);
    DMAChannelManager_Init();
    TransitionEffect_GetOrCreate();
    SoundChannels_ClearAll();
    ItemObjectManager_Init();
    CourseObjectManager_Init();
    env = new CourseEnvironment;
    lights = HSD_LObjLoadDesc(GetCourseDataPtr());
    shadow = new clShadow(1000.0f, 0.1f, 0x100, 0x100, lights);
    SetActiveCamera(0, shadow);
    g_raceCamera = shadow;
    ProcessSystemTick(0);
    RankingTable_Init(GetRaceContextPtr());
    lbl_806D12BC = 0;
    SoundDriver_GetOrCreate(0);
    g_kartStartSlot = GetKartStartSlot(GetDisplayBufferIndex());
    GetStartPosition(0, &pos.x, &pos.y, &pos.z);
    car = (CarObject *)new PlayerCar(&pos, GetChara(), GetCC());
    CarObject_SetPosition(car, &pos);
    {
        KartDriver *r = CarObject_GetRenderObj(car);
        r->visible_238 = 1;
    }
    {
        KartDriver *r = CarObject_GetRenderObj(car);
        r->forceDraw = 1;
    }
    KartMovement_EquipItem(CarObject_GetRenderObj(car), 0x17);
    itemSlot = new ItemSlot(0);
    ItemSelectChildSprite_SetItem(itemSlot, 0x17, 0);
    SetPlayerCarObject(car);
    g_playerRenderObj = CarObject_GetRenderObj(car);
    lakitu = new LakituStart("jyugemu_start.dat", 0, 0.0f, 0.0f, 0.0f);
    scene = new clCamera(*GetKartModelNameEntry(g_characterId, -1));
    goalCam = new ChallengeGoalCamera;
    sim = new KartMovement(*(KartMovement *)CarObject_GetKartMovementPtr(car));
    introCam = new JDCamera(scene);
    lines[0] = new GoalLine((const GoalLinePair *)lbl_803C3C60);
    lines[1] = new GoalLine((const GoalLinePair *)lbl_803C3C90);
    lines[2] = new GoalLine((const GoalLinePair *)lbl_803C3CC0);
    ProcessSystemTick(0);
    Scene3D_GetCameraPos(scene, &camA, &camB);
    camA += 10.0f;
    Scene3D_SetupProjection(scene, camA, camB);
    hud = new HUD(0);
    HUD_RegisterOverlay(hud, 6, 0);
    HUD_RegisterOverlay(hud, 0x11, 0);
    HUD_RegisterOverlay(hud, 0x12, 0);
    HUD_RegisterOverlay(hud, 0xE, 0);
    g_lakituStartAnimDone = 0;
    SetCourseScene3D(scene);
    g_raceEnded = 0;
    g_raceTimeRemaining = MiniGame_GetTimerValue();
    last.x = last.y = last.z = 0.0f;
    PreloadEffectResources(1);
    PreloadEffectResources(9);
    PreloadEffectResources(0xA);
    course = MiniGame_GetCourseData();
    if (course != 0) {
        target = *course;
    }
    timer = new TimerDisplay(target);
    gauge = new JumpGauge;
    grid = new LandingGrid("mario_coin.dat", "k_kira13.dat", &s_markerScale, s_gridX, s_gridY);
    coinIdx = 0;
    coinCount = 0;
    if (g_weatherSystem == 0) {
        g_weatherSystem = new WeatherSystem(1);
    }
    SetResourceLoadingFlag(1);
    InitRumbleController(0);
    SetRumbleOutput(0, 1);
    SetRumbleOutput(1, 1);
}

clCGameDN::~clCGameDN() {
    SetRumbleOutput(0, 0);
    SetRumbleOutput(1, 0);
    DestroyRumbleController();
    if (g_weatherSystem != 0) {
        delete g_weatherSystem;
        g_weatherSystem = 0;
    }
    SetActiveCamera(0, 0);
    delete grid;
    delete sim;
    if (introCam != 0) {
        delete introCam;
    }
    delete scene;
    delete lakitu;
    delete goalCam;
    SetPlayerCarObject(0);
    delete car;
    delete itemSlot;
    g_raceCamera = 0;
    if (shadow != 0) {
        delete shadow;
    }
    if (lights != 0) {
        ObjUnref(lights);
    }
    delete env;
    delete gauge;
    delete timer;
    delete hud;
    if (lines[2] != 0) {
        delete lines[2];
    }
    if (lines[1] != 0) {
        delete lines[1];
    }
    if (lines[0] != 0) {
        delete lines[0];
    }
    ItemObjectManager_Reset();
    VfxSlotMgr_Shutdown();
    ClRomTable_PurgeAll();
    RankingTable_Init(GetRaceContextPtr());
    delete g_itemBoxManager;
    g_itemBoxManager = 0;
    SceneDrawList_Reset();
    delete g_screenEffect;
    g_screenEffect = 0;
    SpriteHandle_ResetAll();
    SetResourceLoadingFlag(0);
    clRom_PurgeAll();
    delete g_drawManager;
    g_drawManager = 0;
}

struct KartRender {
    char pad000[0x20];
    void *jobj;
    char pad024[0x1CC - 0x24];
    float scale1CC;
    char pad1D0[0x1D8 - 0x1D0];
    float speed;
    float GetSpeed() const { return speed; }
    char pad1DC[0x320 - 0x1DC];
    float lift;
    char pad324[0x37C - 0x324];
    float scale37C;
};



/* Kart root position (dtor dtor_80036E40). */
struct KartPos {
    float x, y, z;
    KartPos() {}
    void Set(float px, float py, float pz) { x = px; y = py; z = pz; }
    ~KartPos() {}
};

extern "C" {

float *KartDriver_GetKartRootMtx(void *r);
float *CarObject_GetTransformMatrix(CarObject *car);
void *KartItem_GetCarObjectSoundCh(CarObject *car);
float TornadoEffect_GetField114(void *t);
void CarObject_FrameUpdate(CarObject *car, int a);
unsigned char CarObject_IsAirborne(CarObject *car);
void CarObject_SetMatrix(CarObject *car, float *mtx);
void KartDriver_TickAction_79244(KartRender *r, float t);
void Object_SetField14_IfValid(void *jobj, float v);
}


extern "C" { void *memcpy(void *,const void *,unsigned long); int SoundMgr_FadeOut(int,int); }
static inline float MultiplySpeed(float factor, float speed) {
    return factor * speed;
}

static inline void AddLift(CarObject *car, float lift) {
    ((KartRender *)CarObject_GetRenderObj(car))->lift += lift;
}

extern "C" void JumpGauge_Update(JumpGauge *g, CarObject *car) {
    if ((g->running || g->start) && car != 0) {
        KartPos pos;
        float *m = KartDriver_GetKartRootMtx(((KartRender *)CarObject_GetRenderObj(car)));
        pos.Set(m[3], m[7], m[11]);
        if (g->start == 1) {
            g->start = 0;
            if (!g->running && !g->landed) {
                g->running = 1;
                ((KartRender *)CarObject_GetRenderObj(car))->scale37C = g->step;
                ((KartRender *)CarObject_GetRenderObj(car))->scale1CC = g->step;
                {
                    float speed = ((KartRender *)CarObject_GetRenderObj(car))->GetSpeed();
                    float factor = g->step;
                    factor = MultiplySpeed(factor, speed);
                    ((KartRender *)CarObject_GetRenderObj(car))->speed = factor;
                }
                g->lift = -(98.67f * (1.0f - g->step));
            }
        }
        if (g->running == 1 && g->landed == 1) {
            g->start = 0;
            g->running = 0;
            g->landed = 0;
            car->stepping = 1;
            { KartRender *r = ((KartRender *)CarObject_GetRenderObj(car)); r->scale37C = 1.0f; }
            { KartRender *r = ((KartRender *)CarObject_GetRenderObj(car)); r->scale1CC = 1.0f; }
            {
                float speed = ((KartRender *)CarObject_GetRenderObj(car))->GetSpeed();
                float factor = g->div;
                factor = MultiplySpeed(factor, speed);
                ((KartRender *)CarObject_GetRenderObj(car))->speed = factor;
            }
            if (((KartRender *)CarObject_GetRenderObj(car))->jobj != 0) {
                Object_SetField14_IfValid(((KartRender *)CarObject_GetRenderObj(car))->jobj, 1.0f);
            }
            return;
        }
        if (++g->count >= g->div) {
            g->count = 0;
            float h = TornadoEffect_GetField114(KartItem_GetCarObjectSoundCh(car));
            memcpy(g->mtx, CarObject_GetTransformMatrix(car), 0x40);
            car->stepping = 1;
            CarObject_FrameUpdate(car, 0);
            car->stepping = 0;
            if (!CarObject_IsAirborne(car)) {
                if (SoundMgr_IsActive(0x42) == 1) {
                    SoundMgr_FadeOut(0x42, 1);
                }
                g->landed = 1;
            }
            m = KartDriver_GetKartRootMtx(((KartRender *)CarObject_GetRenderObj(car)));
            float x = m[3];
            float y = m[7];
            float z = m[11];
            float cur[16];
            memcpy(cur, CarObject_GetTransformMatrix(car), 0x40);
            for (int i = 0; i < 16; i++) {
                g->delta[i] = g->step * (cur[i] - g->mtx[i]);
            }
            g->delta[12] = g->step * (x - pos.x);
            g->delta[13] = g->step * (y - pos.y);
            g->delta[14] = g->step * (z - pos.z);
            g->spin = g->step * (TornadoEffect_GetField114(KartItem_GetCarObjectSoundCh(car)) - h);
            {
                float lift = g->lift;
                KartRender *r = ((KartRender *)CarObject_GetRenderObj(car));
                r->lift += lift;
            }
            if (((KartRender *)CarObject_GetRenderObj(car))->jobj != 0) {
                Object_SetField14_IfValid(((KartRender *)CarObject_GetRenderObj(car))->jobj, g->step);
            }
        }
        float lift = g->lift;
        KartRender *r = ((KartRender *)CarObject_GetRenderObj(car));
        r->lift += lift;
        g->mtx[12] = pos.x;
        g->mtx[13] = pos.y;
        g->mtx[14] = pos.z;
        for (int i = 0; i < 16; i++) {
            g->mtx[i] += g->delta[i];
        }
        CarObject_SetMatrix(car, g->mtx);
        KartDriver_TickAction_79244(((KartRender *)CarObject_GetRenderObj(car)), g->spin * g->count);
    }
}

extern "C" {
void *memcpy(void *dst, const void *src, unsigned long n);
unsigned char IsCardValid(void);
float Cosf_LUT_Wrap(float x);
float LUT_Sin12Bit(float x);
int SoundMgr_FadeOut(int se, int a);
void SoundMgr_PlaySE(int se);
extern const float g_randTable64[64];
}

static inline void TickSlot(GridSlot *s, float rise) {
    if (s->age >= 0) {
        s->y += rise;
        if (++s->age >= 10) {
            s->age = -1;
        }
    }
}

extern "C" void LandingGrid_Update(LandingGrid *g) {
    if (IsCardValid()) {
        float rise = 0.3f;
        for (int i = 0; i < 15; i++) {
            for (int j = 0; j < 5; j++) {
                TickSlot(&g->cells[i].slots[j], rise);
            }
            if (g->cells[i].visible > 0) {
                g->cells[i].y -= 0.5f * Cosf_LUT_Wrap(2.25f * g->cells[i].frame);
                g->cells[i].rot += 10.0f;
                g->cells[i].alpha = 1.0f - g->cells[i].frame / 40.0f;
                if ((g->cells[i].frame & 3) == 0) {
                    for (int j = 0; j < 5; j++) {
                        if (g->cells[i].slots[j].age < 0) {
                            g->cells[i].slots[j].age = 0;
                            g->cells[i].slots[j].x = 10.0f * LUT_Sin12Bit(360.0f * g_randTable64[g->sparkle]) + g->cells[i].x;
                            g->cells[i].slots[j].y = 5.0f * LUT_Sin12Bit(360.0f * g_randTable64[g->sparkle]) + g->cells[i].y;
                            if (++g->sparkle >= 64) {
                                g->sparkle = 0;
                            }
                            break;
                        }
                    }
                }
                if (g->cells[i].frame >= 50) {
                    g->cells2[i].visible = 1;
                    g->cells[i].visible = 0;
                }
                if (g->cells[i].frame < 300) {
                    g->cells[i].frame++;
                }
            }
            if (g->cells2[i].visible > 0) {
                if (g->cells2[i].frame < 40) {
                    g->cells2[i].alpha = g->cells2[i].frame / 40.0f;
                }
                g->cells2[i].rot = g->spin;
                if (g->cells2[i].frame < 300) {
                    g->cells2[i].frame++;
                }
            }
        }
        g->spin += 1.0f;
        if (g->spin > 360.0f) {
            g->spin -= 360.0f;
        }
        if (g->pending > 0 && g->delay <= 0) {
            g->cells[g->next].visible = 1;
            g->next++;
            g->pending--;
            g->delay = 10;
            if (SoundMgr_IsActive(0xAB) == 1) {
                SoundMgr_Stop(0xAB);
            }
            SoundMgr_PlaySE(0xAB);
        }
        if (g->delay > 0) {
            g->delay--;
        }
    }
}



extern "C" {
extern unsigned char g_raceEnded, g_lakituStartAnimDone;
extern float g_raceTimeRemaining;
extern WeatherSystem *g_weatherSystem;
extern VObj *g_screenEffect;
extern const float JumpDistanceMode_rodata_803C3CF0[14];
void *GetRaceContextPtr();
void ItemObjectManager_PerFrameUpdate(void *);

void ItemSelectChildSprite_Update(void *, unsigned char);
void JumpDistanceMode_HandlePhysics(clCGameDN *);
void JumpDistanceMode_UpdateGameplay(clCGameDN *);
void Fog_UpdateFromCourseScene3D();
int CObj_GetInterest(void *, Vec3 *);
int CObj_GetEyePosition(void *, Vec3 *);
int CObj_LoadIntoGX(void *, Vec3 *);
void Vec3_Subtract(const Vec3 *, const Vec3 *, Vec3 *);
float LUT_Cosine(float);
float LUT_Sine(float);
unsigned char Terrain_RaycastWall(Vec3 *, Vec3 *, Vec3 *, Vec3 *);
void LakituStart_UpdateCountdown(void *);
void CourseEnvironment_UpdateAndCullZones_Timed(void *);
void ItemObjectManager_Update();
#ifdef __MWERKS__
void VfxSlotMgr_Update(Vec3, Vec3);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void VfxSlotMgr_Update(Vec3 *, Vec3 *);
static inline void VfxSlotMgr_Update_ByValue(Vec3 a0, Vec3 a1) { VfxSlotMgr_Update(&a0, &a1); }
#define VfxSlotMgr_Update VfxSlotMgr_Update_ByValue
#endif
unsigned char IsRaceStarted();

void HudManager_SetSpeed(void *, float);
float CarObject_CalcSpeedRatio(void *);
void HudManager_SetSpeedPercent(void *, float);
float KartItem_GetCurrentSpeedWithBonus(void *);
void HudManager_SetKartSpeed(void *, float);
void HUD_FrameUpdate(void *);
void SpriteHandle_SetPos(void *, float, float);
void SpriteLayer_SetResource(void *, int);
void SpriteHandle_RecomputeCull(void *);
void RumbleUpdate();
void TransitionEffect_Tick(void *);
void SetCoinCount(int);
int MiniGame_GetTargetDistance();
int NokoNokoChallenge_CalcResultText(void *, int, int);
void HudManager_ShowChallengeResult(void *, int, int, int);

void KartMovement_ResetOnGoal(void *);
void KartMovement_ResetOnTimeout(void *);
void NokoNokoChallenge_SaveResult(void *, int, unsigned char);
int Object_SetByte10_Return1(void *, int);
unsigned char HudManager_ResultOverlayDone(void *);
int NokoNokoChallenge_TransitionToResult(void *);
void WeatherSystem_Update(void *);
}

static inline float JD_sqrtf(float x) {
    volatile float y;
    if (x > 0.0f) {
        double guess = __frsqrte(x);
        guess = 0.5 * guess * (3.0 - x * (guess * guess));
        guess = 0.5 * guess * (3.0 - x * (guess * guess));
        guess = 0.5 * guess * (3.0 - x * (guess * guess));
        y = (float)(x * guess);
        return y;
    }
    return x;
}

static inline void *getTransition() {
    return SINGLETON_INSTANCE(g_screenEffect);
}

static inline float Wave(const JDCamera *c) {
    return LUT_Sine(0.017453292f * c->t);
}

/* Multiplying through an inline keeps the two squares from fusing into fmadds. */
static inline float JD_mul(float a, float b) { return a * b; }

static inline void UpdateIntroCamera(JDCamera *cam) {
    Vec3 eye, at, pos, d;
    Vec3 save, hit, normal;
    switch (cam->state) {
    case 0:
        break;
    case 1: {
        float len;
        float r;

        CObj_GetInterest(cam->cobj, &eye);
        CObj_GetEyePosition(cam->cobj, &at);
        Vec3_Subtract(&eye, &at, &d);
        len = JD_sqrtf(JD_mul(d.x, d.x) + JD_mul(d.z, d.z));
        r = 1.4f * len;
        pos.x = r * LUT_Cosine(1.570796f) + eye.x;
        pos.z = r * LUT_Sine(1.570796f) + eye.z;
        pos.y = eye.y;
        CObj_LoadIntoGX(cam->cobj, &pos);
        break;
    }
    case 2:
        cam->state = 3;
        break;
    case 3:
        CObj_LoadIntoGX(cam->cobj, &cam->pos);
        break;
    case 4:
        if (cam->t < 90.0f) {
            float s;

            save = cam->pos;
            s = Wave(cam);
            cam->pos.x += cam->vel.x * s;
            cam->pos.y += cam->vel.y * s;
            cam->pos.z += cam->vel.z * s;
            cam->t += 3.0f;
            if (Terrain_RaycastWall(&save, &cam->pos, &hit, &normal) == 1) {
                cam->pos = save;
                cam->t = 90.0f;
            }
        }
        CObj_LoadIntoGX(cam->cobj, &cam->pos);
        break;
    }
}

static inline void UpdateTimer(TimerDisplay *timer) {
    int i;
    if (timer->exiting == 1) {
        float k;

        if (timer->slide >= 1.0f) return;
        k = -640.0f;
        timer->slide += 0.1f;
        for (i = 0; i < 7; i++) {
            SpriteHandle_SetPos(timer->digits[i], k * timer->slide + JumpDistanceMode_rodata_803C3CF0[i * 2], JumpDistanceMode_rodata_803C3CF0[i * 2 + 1]);
        }
    }
    {
        int value = timer->value;
        int hundreds = value / 100 % 10;
        int tens = value / 10 % 10;
        int ones = value % 10;
        int hundredsRes = 0x1ECD;
        int tensRes = hundredsRes;

        if (hundreds != 0) {
            hundredsRes = hundreds + 0x1B73;
            tensRes = tens + 0x1B73;
        } else if (tens != 0) {
            tensRes = tens + 0x1B73;
        }
        SpriteLayer_SetResource(timer->digits[1], hundredsRes);
        SpriteLayer_SetResource(timer->digits[2], tensRes);
        SpriteLayer_SetResource(timer->digits[3], ones + 0x1B73);
    }
    {
        int j;
        for (j = 0; j < 7; j++, timer = (TimerDisplay *)((char *)timer + 4)) {
            SpriteHandle_RecomputeCull(timer->digits[0]);
        }
    }
}

int clCGameDN::Update() {
    int i;
    Vec3 projection, scissor;

    if (ready == 0) {
        ready = 1;
    }
    ItemObjectManager_PerFrameUpdate(GetRaceContextPtr());
    JumpGauge_Update(gauge, car);
    ItemSelectChildSprite_Update(itemSlot, ready);
    JumpDistanceMode_HandlePhysics(this);
    Fog_UpdateFromCourseScene3D();
    UpdateIntroCamera(introCam);
    LakituStart_UpdateCountdown(lakitu);
    CourseEnvironment_UpdateAndCullZones_Timed(env);
    if (g_raceEnded == 0) {
        JumpDistanceMode_UpdateGameplay(this);
    }
    CObj_GetEyePosition(scene, &projection);
    CObj_GetInterest(scene, &scissor);
    ItemObjectManager_Update();
    VfxSlotMgr_Update(projection, scissor);
    if (IsRaceStarted() == 1 && g_raceEnded != 1 && state < 2 && g_raceTimeRemaining >= 0.0f) {
        if (gauge->running == 0) {
            g_raceTimeRemaining = g_raceTimeRemaining - 0.016666668f;
        } else {
            g_raceTimeRemaining = g_raceTimeRemaining - 0.016666668f * gauge->step;
        }
        if (g_raceTimeRemaining < 0.0f) {
            g_raceTimeRemaining = 0.0f;
            g_raceEnded = 1;
        }
    }
    LandingGrid_Update(grid);
    HudManager_SetSpeed(hud, g_raceTimeRemaining);
    HudManager_SetSpeedPercent(hud, 100.0f * CarObject_CalcSpeedRatio(car));
    HudManager_SetKartSpeed(hud, KartItem_GetCurrentSpeedWithBonus(car));
    HUD_FrameUpdate(hud);
    UpdateTimer(timer);
    RumbleUpdate();
    TransitionEffect_Tick(getTransition());
    if (g_raceEnded == 1) {
        if (endDelay > 0) {
            endDelay--;
        } else {
            if (resultFrames == 0) {
                float distance;
                int ok;

                if (coinCount > 15) {
                    coinCount = 15;
                }
                grid->pending = coinCount - grid->next;
                SetCoinCount(coinCount);
                ok = MiniGame_GetTargetDistance();
                distance = this->distance;
                ok = distance >= (float)ok;
                if (reached != 0) {
                    HudManager_ShowChallengeResult(hud, 1, NokoNokoChallenge_CalcResultText(this, 1, ok), (int)distance);
                    KartMovement_ResetOnGoal(CarObject_GetRenderObj(car));
                } else {
                    HudManager_ShowChallengeResult(hud, 0, NokoNokoChallenge_CalcResultText(this, 0, ok), (int)distance);
                    KartMovement_ResetOnTimeout(CarObject_GetRenderObj(car));
                }
                NokoNokoChallenge_SaveResult(this, coinCount, reached);
                {
                    TimerDisplay *t = timer;
                    t->slide = 0.0f;
                    t->exiting = 1;
                }
                Object_SetByte10_Return1(scene, 1);
                g_lakituStartAnimDone = 0;
            } else if (HudManager_ResultOverlayDone(hud)) {
                return NokoNokoChallenge_TransitionToResult(this);
            }
            resultFrames++;
        }
    }
    if (g_weatherSystem) {
        WeatherSystem_Update(g_weatherSystem);
    }
    return -2;
}

struct DrawMan;
struct TransitionEffect;
struct ItemBoxManager;

extern "C" {
extern VObj *g_drawManager;
extern VObj *g_screenEffect;
extern VObj *g_itemBoxManager;
extern const unsigned int lbl_806DC190;
extern const unsigned int lbl_806DC1B0;
extern const unsigned int lbl_806DC1B8;
void clDrawMan_Buckets_Reset(VObj *dm);
void clDrawMan_SetMaxClipZ(VObj *dm, float z);
void clDrawMan_EndFrame_NoOp(VObj *dm);
void clDrawMan_Buckets_Dispatch(VObj *dm);
void TransparentDraw_SortAndDispatch(void);
void CObj_DebugVizPathFlush(clCamera *scene);
void SceneFog_Apply(void);
void KartItem_RenderPipelinedWithEffects(void *kart, int a);
void Object_RenderJObjIfWithinRange(void *obj);
void CourseEnvironment_RenderObjects_Timed(void *env);
void Subsystem36c_DispatchPass2_Timed(void *env);
void Subsystem36c_DispatchPass4_Timed(void *env);
void ItemSelectChildSprite_Draw(void *p);
void clItemBoxManager_Draw(VObj *m);
void ItemObjectManager_Render(void);
void DrawEffect_TickAndCull(void);
void TransitionEffect_RenderPass(VObj *t, int pass);
void HudManager_DrawMasked(void *p, unsigned int color);
void HudManager_DrawAll(void *p);
unsigned char IsCardValid(void);
void HSD_StateInvalidate(int state);
}

static inline VObj *GetDrawMan() {
    return SINGLETON_INSTANCE(g_drawManager);
}

static inline VObj *GetTransition() {
    return SINGLETON_INSTANCE(g_screenEffect);
}

static inline VObj *GetItemBoxMan() {
    return SINGLETON_INSTANCE(g_itemBoxManager);
}

extern "C" { void clCSModel_SetScreenPos(clCSModel *,float,float); void clCSModel_SetRotationY(clCSModel *,float); void clCSModel_SetAlpha(clCSModel *,float); }
static inline void DrawDigit(LandingGrid *d, GridCell *g) {
    GridCell *h = g;
    clCSModel_SetScreenPos(d->markers[0], h->x, g->y);
    clCSModel_SetRotationY(d->markers[0], 0.017453292f * h->rot);
    clCSModel_SetAlpha(d->markers[0], h->alpha);
    d->markers[0]->Draw();
    for (int i = 0; i < 5; i++) {
        GridSlot *t = &h->slots[i];
        if (t->age >= 0) {
            clCSModel_SetScreenPos(d->markers[1], t->x, t->y);
            clCSModel_SetAlpha(d->markers[1], 1.0f - (float)t->age / 10.0f);
            d->markers[1]->Draw();
        }
    }
}

void clCGameDN::Draw() {
    if (ready) {
        if (scene->Ready() == 1) {
            clDrawMan_Buckets_Reset(GetDrawMan());
            clDrawMan_SetMaxClipZ(GetDrawMan(), 2000.0f);
            TransparentDraw_SortAndDispatch();
            CObj_DebugVizPathFlush(scene);
            SceneFog_Apply();
            KartItem_RenderPipelinedWithEffects(car, 0);
            Object_RenderJObjIfWithinRange(lakitu);
            CourseEnvironment_RenderObjects_Timed(env);
            ItemSelectChildSprite_Draw(itemSlot);
            clItemBoxManager_Draw(GetItemBoxMan());
            Subsystem36c_DispatchPass2_Timed(env);
            ItemObjectManager_Render();
            DrawEffect_TickAndCull();
            clDrawMan_EndFrame_NoOp(GetDrawMan());
            clDrawMan_Buckets_Dispatch(GetDrawMan());
            Subsystem36c_DispatchPass4_Timed(env);
            TransitionEffect_RenderPass(GetTransition(), 2);
            TransitionEffect_RenderPass(GetTransition(), 4);
            HudManager_DrawMasked(hud, lbl_806DC1B0 | lbl_806DC190);
            scene->Render();
        }
        int i;
        LandingGrid *d = grid;
        if (IsCardValid()) {
            for (i = 0; i < 15; i++) {
                if (d->cells[i].visible) {
                    DrawDigit(d, &d->cells[i]);
                }
                if (d->cells2[i].visible) {
                    DrawDigit(d, &d->cells2[i]);
                }
            }
        }
        HudManager_DrawMasked(hud, lbl_806DC1B8);
        HudManager_DrawAll(hud);
        TransitionEffect_RenderPass(GetTransition(), 1);
        HSD_StateInvalidate(0x7F);
    }
}

/* Per-frame physics (0x80211550), gameplay state machine (0x80210CD4) and
 * landing prediction (0x80210A50). */
extern "C" {
extern unsigned char lbl_806D1290;
extern const XZ lbl_806DCF60, lbl_806DCF68;
void *GetInputManager(void);
clInputInterface *InputMgr_GetPlayer(void *mgr, int idx);
unsigned char NokoNokoChallenge_HandleBrakeInput(clCGameDN *self, int brake);
void CarObject_ApplyInput(CarObject *car, float steer, float accel, float brake, unsigned char started);
unsigned char Input_IsItemButtonPressed(int buttons);
unsigned char RenderObj_UseItem(void *ro, int a, int b);
void CarObject_ApplyDriftBoost(CarObject *car, int kind, float amount);
void KartItem_UpdateShadowBillboardAndViewport(CarObject *car, void *view, int a);
float KartMovement_GetVelocityMagnitude(void *ro);
float *KartMovement_GetVelocityPtr(void *ro);
float Vec3_Dot(const void *a, const Vec3 *b);
void ChallengeGoalCamera_Update(void *cam, void *view, float *mtx);
unsigned char Terrain_GetGroundHeight(Vec3 *pos, float *height, int a, int b);
void SoundMgr_SetVolumeScale(int id, float v);
void JumpDistanceMode_PredictLanding(clCGameDN *self);
struct CoinStep { int threshold; int coins; };
struct CoinTable { CoinStep *steps; };
CoinTable *NokoNokoChallenge_GetCoinDivisor(void);
void KartMovement_PhysicsStep(void *km, float a, float b, float c, int flag);
}

static inline float WrapAngle(float a) {
    while (a >= 360.0f) {
        a -= 360.0f;
    }
    while (a < 0.0f) {
        a += 360.0f;
    }
    return a;
}

static inline unsigned char IsInFront(GoalLine *goal, float *mtx) {
    Vec3 pos = JumpDistanceMode_rodata_803C3D80;
    Vec3 d;

    pos.x = mtx[3];
    pos.z = mtx[11];
    Vec3_Subtract(&pos, goal->pts, &d);
    return Vec3_Dot(&d, &goal->normal) > 0.0f ? 1 : 0;
}

static inline unsigned char InRect(const Rect *r, const XZ &p) {
    if (p.x < r->minX) {
        return 0;
    }
    if (p.x > r->maxX) {
        return 0;
    }
    if (p.z < r->minZ) {
        return 0;
    }
    if (p.z > r->maxZ) {
        return 0;
    }
    return 1;
}

extern "C" void JumpDistanceMode_HandlePhysics(clCGameDN *self) {
    int braking;
    int buttons;
    GoalLine *goal;
    clInputInterface *pad;
    float steer;
    float brake;
    float accel;
    float goalSteer;
    float *mtx;

    pad = InputMgr_GetPlayer(GetInputManager(), 0);
    if (g_raceEnded != 1 && self->state < 1) {
        steer = pad->GetSteering();
        brake = pad->GetBrake();
        if (lbl_806D1290 == 0) {
            accel = pad->GetAccelerator();
        } else {
            accel = 0.8f;
        }
        braking = 0;
        if (accel < 0.1f && brake < 0.1f && IsRaceStarted()) {
            braking = 1;
        }
        if (NokoNokoChallenge_HandleBrakeInput(self, braking) == 1) {
            accel = 1.0f;
        }
        CarObject_ApplyInput(self->car, steer, accel, brake, IsRaceStarted());
        buttons = 0;
        if (IsRaceStarted() == 1) {
            buttons = pad->GetPressed(0xE7FF);
            if (Input_IsItemButtonPressed(pad->GetPressed(0xE3FF)) && RenderObj_UseItem(CarObject_GetRenderObj(self->car), 0, 0)) {
                CarObject_ApplyDriftBoost(self->car, 5, 3.0f);
                ItemSelectChildSprite_SetItem(self->itemSlot, -1, 0);
                SetRumbleOutput(0, 0);
                SetRumbleOutput(1, 0);
            }
        }
        CarObject_FrameUpdate(self->car, buttons);
        KartItem_UpdateShadowBillboardAndViewport(self->car, self->scene, 0);
    } else if (self->state == 1 || self->state == 2) {
        CarObject_ApplyInput(self->car, 0.0f, 0.0f, 0.0f, 1);
        CarObject_FrameUpdate(self->car, 0);
        KartItem_UpdateShadowBillboardAndViewport(self->car, self->scene, 0);
    } else if (self->state == 3) {
        float heading;

        if (KartMovement_GetVelocityMagnitude(CarObject_GetRenderObj(self->car)) > self->speed) {
            self->speed = KartMovement_GetVelocityMagnitude(CarObject_GetRenderObj(self->car));
        }
        steer = 0.0f;
        heading = self->car->move->yaw;
        heading = WrapAngle(heading);
        if (g_reverseRoundFlag == 0) {
            if (heading <= 175.0f) {
                steer = -0.5f;
            } else if (heading >= 185.0f) {
                steer = 0.5f;
            }
        } else {
            if (heading <= 355.0f && heading >= 180.0f) {
                steer = -0.5f;
            } else if (heading >= 5.0f) {
                steer = 0.5f;
            }
        }
        CarObject_ApplyInput(self->car, steer, self->speed, 0.0f, 1);
        CarObject_FrameUpdate(self->car, 0);
        KartItem_UpdateShadowBillboardAndViewport(self->car, self->scene, 0);
        if (self->speed < 0.8f) {
            self->speed += 0.02f;
        }
    } else if (self->state == 4) {
        void *ro;

        goalSteer = 0.0f;
        ro = CarObject_GetRenderObj(self->car);
        goal = self->lines[2];
        if (IsInFront(goal, KartDriver_GetKartRootMtx(ro)) == 1) {
            if (g_reverseRoundFlag == 0) {
                goalSteer = 0.0f;
                if (KartMovement_GetVelocityPtr(CarObject_GetRenderObj(self->car))[2] > 0.0f) {
                    goalSteer = 0.0f;
                }
            } else {
                goalSteer = -0.0f;
                if (KartMovement_GetVelocityPtr(CarObject_GetRenderObj(self->car))[2] < 0.0f) {
                    goalSteer = 0.0f;
                }
            }
        }
        CarObject_ApplyInput(self->car, goalSteer, self->speed > 0.8f ? 0.8f : self->speed, 0.0f, 1);
        CarObject_FrameUpdate(self->car, 0);
        KartItem_UpdateShadowBillboardAndViewport(self->car, self->scene, 0);
        if (self->speed > 0.0f) {
            self->speed -= 0.02f;
        }
    } else {
        CarObject_ApplyInput(self->car, 0.0f, 0.0f, 0.0f, 1);
        CarObject_FrameUpdate(self->car, 0);
        ChallengeGoalCamera_Update(self->goalCam, self->scene, KartDriver_GetKartRootMtx(CarObject_GetRenderObj(self->car)));
    }
    mtx = KartDriver_GetKartRootMtx(CarObject_GetRenderObj(self->car));
    {
        XZ p = lbl_806DCF68;

        p.x = mtx[3];
        p.z = mtx[11];
        if (InRect((const Rect *)JumpDistanceMode_HandlePhysics_rodata_803C3D64, p) == 1) {
            self->pastGoal = 1;
        }
    }
}

static inline unsigned char InStartZone(float *mtx) {
    XZ p = lbl_806DCF60;

    p.x = mtx[3];
    p.z = mtx[11];
    return InRect(&JumpDistanceMode_UpdateGameplay_rodata_803C3D54, p);
}

static inline unsigned char IsLeaving(clCGameDN *self) {
    void *ro = CarObject_GetRenderObj(self->car);
    GoalLine *goal = self->lines[0];

    return InStartZone(KartDriver_GetKartRootMtx(ro)) == 0 ? 1 : (Vec3_Dot(KartMovement_GetVelocityPtr(ro), &goal->normal) < 0.0f ? 1 : 0);
}

static inline void CheckTakeoff(clCGameDN *self) {
    void *ro;
    GoalLine *goal;

    if (self->pastGoal == 0) {
        ro = CarObject_GetRenderObj(self->car);
        goal = self->lines[0];
        if (IsInFront(goal, KartDriver_GetKartRootMtx(ro)) == 1) {
            if (InStartZone(KartDriver_GetKartRootMtx(CarObject_GetRenderObj(self->car))) == 1) {
                self->speed = KartMovement_GetVelocityMagnitude(CarObject_GetRenderObj(self->car));
                JumpDistanceMode_PredictLanding(self);
                self->introCam->state = 2;
                self->state = 2;
            }
        }
    }
}

static unsigned char AddDistance(clCGameDN *self);

extern "C" void JumpDistanceMode_UpdateGameplay(clCGameDN *self) {
    switch (self->state) {
    case 0:
        if (CarObject_IsAirborne(self->car) == 1) {
            if (IsLeaving(self) != 1) {
                float *mtx = KartDriver_GetKartRootMtx(CarObject_GetRenderObj(self->car));
                Vec3 pos;
                float ground;

                pos.x = mtx[3];
                pos.y = mtx[7];
                pos.z = mtx[11];
                ground = 0.0f;
                Terrain_GetGroundHeight(&pos, &ground, 0, 0);
                if (pos.y - ground >= 6.0f) {
                    JumpGauge *landing;

                    self->last = pos;
                    landing = self->gauge;
                    if (SoundMgr_IsActive(0x42) == 0) {
                        SoundMgr_PlaySE(0x42);
                        SoundMgr_SetVolumeScale(0x42, 0.8f);
                    }
                    landing->start = 1;
                    landing->count = landing->div;
                    self->introCam->state = 1;
                    self->state = 1;
                    self->launchTimer = 0.016666668f;
                }
            }
        } else {
            {
            void *ro;
            GoalLine *goal;
        
            if (self->pastGoal == 0) {
                ro = CarObject_GetRenderObj(self->car);
                goal = self->lines[0];
                if (IsInFront(goal, KartDriver_GetKartRootMtx(ro)) == 1) {
                    if (InStartZone(KartDriver_GetKartRootMtx(CarObject_GetRenderObj(self->car))) == 1) {
                        self->speed = KartMovement_GetVelocityMagnitude(CarObject_GetRenderObj(self->car));
                        JumpDistanceMode_PredictLanding(self);
                        self->introCam->state = 2;
                        self->state = 2;
                    }
                }
            }
                }
        }
        break;
    case 1:
        AddDistance(self);
        self->launchTimer += 0.016666668f;
        if (self->gauge->running == 0) {
            self->introCam->state = 0;
            self->launchTimer = 0.0f;
            self->state = 0;
        }
        {
    void *ro;
    GoalLine *goal;

    if (self->pastGoal == 0) {
        ro = CarObject_GetRenderObj(self->car);
        goal = self->lines[0];
        if (IsInFront(goal, KartDriver_GetKartRootMtx(ro)) == 1) {
            if (InStartZone(KartDriver_GetKartRootMtx(CarObject_GetRenderObj(self->car))) == 1) {
                self->speed = KartMovement_GetVelocityMagnitude(CarObject_GetRenderObj(self->car));
                JumpDistanceMode_PredictLanding(self);
                self->introCam->state = 2;
                self->state = 2;
            }
        }
    }
        }
        break;
    case 2:
        if (CarObject_IsAirborne(self->car) == 0) {
            self->state = 3;
            self->introCam->state = 4;
            break;
        }
        AddDistance(self);
        break;
    case 3: {
        void *ro = CarObject_GetRenderObj(self->car);
        GoalLine *goal = self->lines[1];

        if (IsInFront(goal, KartDriver_GetKartRootMtx(ro)) == 1) {
            self->state = 4;
        }
        break;
    }
    case 4:
        if (0.0f == KartMovement_GetVelocityMagnitude(CarObject_GetRenderObj(self->car))) {
            self->introCam->state = 0;
            g_raceEnded = 1;
            self->reached = 1;
            if (IsCardValid() == 0) {
                self->reached = self->target < self->distance;
            }
            self->endDelay = 30;
            self->state = 5;
        }
        break;
    case 5:
        break;
    }
}

static inline float DistXZ(const Vec3 *a, const Vec3 *b) {
    return JD_sqrtf((a->x - b->x) * (a->x - b->x) + (a->z - b->z) * (a->z - b->z));
}

/* Expanded in both places of JumpDistanceMode_UpdateGameplay that call it; the
 * stand-alone copy is still emitted (it numbers the sqrt doubles, 3.6f and 100.0f
 * in the float pool before the caller's 6.0f) and dropped by the linker. */
static unsigned char AddDistance(clCGameDN *self) {
    float *mtx = KartDriver_GetKartRootMtx(CarObject_GetRenderObj(self->car));
    Vec3 pos;
    float len;
    int shown;
    TimerDisplay *display;
    CoinTable *tbl;

    pos.x = mtx[3];
    pos.y = mtx[7];
    pos.z = mtx[11];
    len = DistXZ(&pos, &self->last);
    self->distance += 3.6f * len / 100.0f;
    self->last = pos;
    display = self->timer;
    shown = (int)self->distance;
    if (display->value != shown) {
        SoundMgr_PlaySE(0x1B);
    }
    display->value = shown;
    tbl = NokoNokoChallenge_GetCoinDivisor();
    if ((int)self->distance >= tbl->steps[self->coinIdx].threshold && tbl->steps[self->coinIdx].coins > 0) {
        self->coinCount = tbl->steps[self->coinIdx].coins;
        self->grid->pending = self->coinCount - self->grid->next;
        self->coinIdx++;
        return 1;
    }
    return 0;
}

extern "C" void JumpDistanceMode_PredictLanding(clCGameDN *self) {
    Vec land;
    Vec root;
    Vec dir;
    Vec tgt;
    Vec hitPos;
    Vec hitN;
    float *m;
    JDCamera *cam;
    unsigned char grounded;
    int i;
    float camX;
    float camZ;
    float camY;
    const float off = 50.0f;

    memcpy(self->sim, CarObject_GetKartMovementPtr(self->car), sizeof(KartMovement));
    grounded = 0;
    for (i = 0; i < 0xFFFF; i++) {
        if (self->launchTimer < 1.0f) {
            self->launchTimer += 0.016666668f;
            if (self->launchTimer >= 1.0f) {
                self->sim->steer2d4 = 80.0f;
            }
        }
        KartMovement_PhysicsStep(self->sim, 0.0f, 0.0f, 0.0f, 1);
        if (self->sim->gate244 == 1) {
            grounded = 1;
        }
        if (self->sim->airborne == 0) {
            break;
        }
    }
    land.x = self->sim->pos[0];
    land.y = self->sim->pos[1];
    land.z = self->sim->pos[2];
    m = KartDriver_GetKartRootMtx(CarObject_GetRenderObj(self->car));
    root.x = m[3];
    root.y = m[7];
    root.z = m[11];
    Vec3_Subtract(&land, &root, &dir);
    dir.y = 0.0f;
    Vec3_Normalize(&dir, &dir);
    tgt.x = off * dir.z + land.x;
    tgt.z = off * dir.x + land.z;
    tgt.y = 5.0f + land.y;
    if (grounded == 1) {
        tgt.z = off * -dir.x + land.z;
    }
    if (Terrain_RaycastWall(&root, &tgt, &hitPos, &hitN) == 1 || Terrain_RaycastWall(&land, &tgt, &hitPos, &hitN) == 1) {
        tgt.x = off * -dir.z + land.x;
    }
    if (!grounded) {
        camX = 0.1f * (land.x - tgt.x);
        camY = 0.5f;
        camZ = 0.1f * (land.z - tgt.z);
    } else {
        camX = 0.1f * (land.x - tgt.x);
        camY = 0.5f;
        camZ = 0.1f * (land.z - tgt.z);
    }
    cam = self->introCam;
    cam->pos.x = tgt.x;
    cam->pos.y = tgt.y;
    cam->pos.z = tgt.z;
    cam->vel.x = camX;
    cam->vel.y = camY;
    cam->vel.z = camZ;
}
