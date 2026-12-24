
/* sdata symbols referenced from asm */
/*
 * 0x801313D0..0x801341E4: Suika ball minigame.
 */

#include "game/SceneFog.h"
#include "game/ClRomTable_PurgeAll.h"
#include "game/Scene3D.h"
#include "game/ItemObjectManager.h"
#include "game/clNormal3D.h"
#include "game/types/clCarObject.h"
#include "game/HudManager.h"
#include "game/miyazakishare/DListUtil.h"
#include "game/mapeffect/WeatherSystem.h"
#include "game/clsound/ClSound.h"
#include "game/types/Vec3.h"
#include "game/HudPartMask.h"
#include "game/types/LakituStart.h"
#include "game/types/ChallengeGoalCamera.h"
#include "game/types/Trail.h"
#include "game/types/Shot.h"
#include "game/types/ShotSet.h"

#include "game/types/Deletable.h"

struct Destroyable {
    virtual void v0();
    virtual void Destroy(int flag);
};

#include "game/types/HSD_LObj.h"

#include "game/types/Quat.h"

#include "game/types/HSD_JObj.h"

#include "game/types/InputPlayer.h"

#include "game/types/SuikaBallObj.h"

struct SuikaSlot {
    clNormal3D *objA;
    clNormal3D *objB;
    HSD_JObj **bufA;
    HSD_JObj **bufB;
    int count;
};

#include "game/types/clJobRunner.h"
#include "game/types/clCGame.h"
struct clCamera; struct clShadow;
struct clCGameMRCoin; struct CourseEnvironment;
#include "game/types/clCGameMR.h"
typedef clCGameMR SuikaBall;

/* TOP-END */

extern "C" {
#include "game/CourseEnvironment.h"
#include "game/DrawEffectPoolFns.h"
extern void GXBegin(int type, int fmt, unsigned short n);
extern void GXClearVtxDesc(void);
extern void GXLoadPosMtxImm(void *mtx, unsigned int id);
extern void GXSetBlendMode(int type, int src, int dst, int op);
extern void GXSetChanCtrl(int chan, unsigned char enable, int amb, int mat, unsigned int lights, int diff, int attn);
extern void GXSetCullMode(int mode);
extern void GXSetCurrentMtx(unsigned int id);
extern void GXSetNumChans(unsigned char n);
extern void GXSetNumTevStages(unsigned char n);
extern void GXSetNumTexGens(unsigned char n);
extern void GXSetTevOp(int stage, int mode);
extern void GXSetTevOrder(int stage, int coord, int map, int color);
extern void GXSetVtxAttrFmt(int fmt, int attr, int cnt, int type, unsigned char frac);
extern void GXSetVtxDesc(int attr, int type);
extern void GXSetZMode(unsigned char compare, int func, unsigned char update);
extern void *HSD_CObjGetCurrent(void);
extern void *HSD_CObjGetViewingMtxPtr(void *cobj);
extern void HSD_StateInvalidate(int state);
#include "game/SpriteGroupCreate.h"
#include "game/car.h"
#include "game/LakituStart.h"
#include "game/TransitionEffect.h"
#include "game/TransparentDraw.h"
extern void __assert(const char *file, int line, const char *cond);
#include "game/clDrawManager.h"
#include "game/types/clScreenEffect.h"
#include "game/types/clDrawManager.h"
extern const Vec3 g_suikaBallFenceEdges[4][2];
#include "game/ChallengeGoalCamera.h"
#include "game/Debug.h"
struct InputManager;
extern struct InputManager *GetInputManager(void);
#include "game/InputMgr.h"
#include "game/RaceContext.h"
extern float (*KartDriver_GetKartRootMtx(struct KartDriver *drv))[4];
extern void KartMovement_ResetOnGoal(struct KartDriver *drv);
extern void KartMovement_ResetOnTimeout(struct KartDriver *drv);
extern void KartReaction_Rear(struct KartDriver *drv);
#include "game/LUT_Trig.h"
#include "game/MiniGame.h"
#include "game/CObjLineBuffer.h"
#include "game/CoinMilage.h"
extern void SuikaBallObj_UpdatePhysics(SuikaBallObj *ball, float (*mtx)[4], Vec3 *delta, float radius);
extern float Vec3_Dot(Vec3 *a, Vec3 *b);
extern void Vec3_Subtract(Vec3 *a, Vec3 *b, Vec3 *out);
#ifdef __MWERKS__
extern void VfxSlotMgr_Update(Vec3 eye, Vec3 at);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void VfxSlotMgr_Update(Vec3 *, Vec3 *);
static inline void VfxSlotMgr_Update_ByValue(Vec3 eye, Vec3 at) { VfxSlotMgr_Update(&eye, &at); }
#define VfxSlotMgr_Update VfxSlotMgr_Update_ByValue
#endif
extern double atan2(double y, double x);
#include "game/clGame.h"
#include "game/types/KartModelFiles.h"
extern float g_raceTimeRemaining;
struct WeatherSystem; extern WeatherSystem *g_weatherSystem;
extern unsigned int lbl_806D72E0;
extern unsigned int lbl_806D72E4;
extern unsigned int lbl_806D72E8;
Vec3 g_suikaCamEye;
Vec3 g_suikaCamInterest;
#include "game/MemoryManager_Alloc.h"
#include "game/SceneDrawList.h"
#include "game/clRom.h"
extern Deletable *g_itemBoxManager;
extern char __vt__9clCGameMR[];
void SoundChannels_ClearAll(void);
#include "game/clGameMain.h"
HSD_LObj *HSD_LObjLoadDesc(void *desc);
#include "game/clItemBoxManager.h"
#include "game/PreloadEffectResources.h"
#include "sysdolphin/baselib/jobj.h"
void Vec3_Normalize(Vec3 *src, Vec3 *dst);
extern void *__vt__15clCGameCoinBase[];
extern void *__vt__13clCGameMRCoin[];
#include "game/Terrain.h"

#pragma section R ".extab_user"

#pragma section R ".extabindex_user"

}

/* .rodata pool 0x80357008..0x80357B00, defined before its first use */
struct JointSetDesc {
    const char *model;
    const char *setModel;
    const char *const *joints;
    int count;
};
#include "game/speed_curves.h"
/* Three zero floats next to the table in .rodata. Nothing reads them
 * (ASSUMED: one more unused static constant of a shared header). */
static const float sUnusedZero[3] = { 0.0f, 0.0f, 0.0f };
extern "C" const char *const g_kinopioJointNames[20] = {
    "MH_challenge_kino_a_joint", "MH_challenge_kino_set_a1_joint",
    "MH_challenge_kino_a_joint", "MH_challenge_kino_set_a2_joint",
    "MH_challenge_kino_a_joint", "MH_challenge_kino_set_a3_joint",
    "MH_challenge_kino_b_joint", "MH_challenge_kino_set_b1_joint",
    "MH_challenge_kino_b_joint", "MH_challenge_kino_set_b2_joint",
    "MH_challenge_kino_b_joint", "MH_challenge_kino_set_b3_joint",
    "MH_challenge_kino_c_joint", "MH_challenge_kino_set_c1_joint",
    "MH_challenge_kino_c_joint", "MH_challenge_kino_set_c2_joint",
    "MH_challenge_kino_d_joint", "MH_challenge_kino_set_d1_joint",
    "MH_challenge_kino_d_joint", "MH_challenge_kino_set_d2_joint",
};
extern "C" const char *const g_monteJointNames[12] = {
    "MH_challenge_monte_a_joint", "MH_challenge_monte_set_a1_joint",
    "MH_challenge_monte_a_joint", "MH_challenge_monte_set_a2_joint",
    "MH_challenge_monte_a_joint", "MH_challenge_monte_set_a3_joint",
    "MH_challenge_monte_b_joint", "MH_challenge_monte_set_b1_joint",
    "MH_challenge_monte_b_joint", "MH_challenge_monte_set_b2_joint",
    "MH_challenge_monte_b_joint", "MH_challenge_monte_set_b3_joint",
};
extern "C" const char *const g_poihanaJointNames[16] = {
    "MH_challenge_poihana_a_joint", "MH_challenge_poihana_set_a1_joint",
    "MH_challenge_poihana_a_joint", "MH_challenge_poihana_set_a2_joint",
    "MH_challenge_poihana_a_joint", "MH_challenge_poihana_set_a3_joint",
    "MH_challenge_poihana_b_joint", "MH_challenge_poihana_set_b1_joint",
    "MH_challenge_poihana_c_joint", "MH_challenge_poihana_set_c1_joint",
    "MH_challenge_poihana_d_joint", "MH_challenge_poihana_set_d1_joint",
    "MH_challenge_poihana_d_joint", "MH_challenge_poihana_set_d2_joint",
    "MH_challenge_poihana_d_joint", "MH_challenge_poihana_set_d3_joint",
};
static const JointSetDesc s_jointSets[3] = {
    { "MH_challenge_kinopio.dat", "MH_challenge_kinopio_set.dat", g_kinopioJointNames, 10 },
    { "MH_challenge_monte.dat", "MH_challenge_monte_set.dat", g_monteJointNames, 6 },
    { "MH_challenge_poihana.dat", "MH_challenge_poihana_set.dat", g_poihanaJointNames, 8 },
};
extern "C" const Vec3 g_suikaBallFenceEdges[4][2] = {
    { { 1603.87f, 0.0f, 875.05f }, { 1659.19f, 0.0f, 958.76f } },
    { { 1166.56f, 0.0f, 949.29f }, { 1142.48f, 0.0f, 1045.98f } },
    { { 648.89f, 0.0f, 991.32f }, { 684.98f, 0.0f, 1083.0f } },
    { { 313.91f, 0.0f, 960.16f }, { 260.2f, 0.0f, 1042.56f } },
};

#include "game/singleton.h"

#include <dolphin/gx/GXVert.h>

static inline void DrawCardWalls(void)
{
    void *cobj;
    float top;
    float bottom;
    int i;

    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, 0, GX_SRC_VTX, GX_SRC_VTX, 0, GX_DF_NONE, GX_AF_NONE);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXSetZMode(1, GX_LEQUAL, 1);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    cobj = HSD_CObjGetCurrent();
    if (cobj != 0) {
        GXSetCurrentMtx(GX_PNMTX0);
        GXLoadPosMtxImm(HSD_CObjGetViewingMtxPtr(cobj), GX_PNMTX0);
        GXSetCullMode(GX_CULL_NONE);
    }
    top = -180.0f;
    bottom = -200.0f;
    for (i = 0; i < 4; i++) {
        GXBegin(GX_QUADS, GX_VTXFMT0, 4);
        GXPosition3f32(g_suikaBallFenceEdges[i][1].x, top, g_suikaBallFenceEdges[i][1].z);
        GXColor1u32(0xE0202000);
        GXPosition3f32(g_suikaBallFenceEdges[i][0].x, top, g_suikaBallFenceEdges[i][0].z);
        GXColor1u32(0xE0202000);
        GXPosition3f32(g_suikaBallFenceEdges[i][0].x, bottom, g_suikaBallFenceEdges[i][0].z);
        GXColor1u32(0xE0202080);
        GXPosition3f32(g_suikaBallFenceEdges[i][1].x, bottom, g_suikaBallFenceEdges[i][1].z);
        GXColor1u32(0xE0202080);
    }
    GXSetCullMode(GX_CULL_BACK);
    HSD_StateInvalidate(0x7e);
}

/* A goal or checkpoint line: two end points, the direction between them
 * and its normal in the ground plane. */
/* The goal line's end points and the ball's start height and depth stay
 * named: the pool has the first end point before the second, while the
 * literals of these by-value arguments are numbered last argument first. */
#include "game/types/Vec.h"
struct GoalSegment {
    Vec3 p0, p1, dir, normal;
    GoalSegment(Vec a, Vec b) { Set(a, b); }
    /* From the six coordinates: the two points are locals, filled in order
     * (a's constants are pooled ahead of b's), and go to Set() by value. */
    GoalSegment(float ax, float ay, float az, float bx, float by, float bz) {
        Vec a;
        Vec b;
        a.x = ax; a.y = ay; a.z = az;
        b.x = bx; b.y = by; b.z = bz;
        Set(a, b);
    }
    void Set(Vec a, Vec b) {
        p0.x = a.x;
        p0.y = a.y;
        p0.z = a.z;
        p1.x = b.x;
        p1.y = b.y;
        p1.z = b.z;
        Vec3_Subtract(&p1, &p0, &dir);
        Vec3_Normalize(&dir, &dir);
        normal.x = -dir.z;
        normal.y = dir.y;
        normal.z = dir.x;
    }
};
struct GoalLineSet {
    GoalSegment *lines[4];
    int next;
    GoalLineSet(const Vec3 (*tbl)[2]) {
        next = 0;
        for (int i = 0; i < 4; i++) {
            lines[i] = new GoalSegment(*(const Vec *)&tbl[i][0], *(const Vec *)&tbl[i][1]);
        }
    }
};
static inline float Gate_Side(GoalSegment *gate, Vec3 *pos)
{
    Vec3 rel;
    Vec3_Subtract(pos, &gate->p0, &rel);
    return Vec3_Dot(&rel, &gate->normal);
}

static inline bool Gate_IsPassed(GoalSegment *gate, Vec3 *pos)
{
    if (Gate_Side(gate, pos) > 0.0f) {
        return true;
    }
    return false;
}

static inline bool GateList_Update(GoalLineSet *list, Vec3 *pos)
{
    if (list->next >= 4) {
        return false;
    }
    if (Gate_IsPassed(list->lines[list->next], pos) == true) {
        list->next++;
        return true;
    }
    return false;
}

static inline int HsdRef_Dec(HsdRefObj *o)
{
    int done = o->ref == (unsigned short)-1;
    if (done) {
        return done;
    }
    return o->ref-- == 0;
}

static inline void HsdObj_Destroy(HsdRefObj *o)
{
    if (o != 0) {
        o->klass->release(o);
        o->klass->destroy(o);
    }
}

static inline void HsdRef_Unref(HsdRefObj *o)
{
    if (o != 0 && HsdRef_Dec(o)) {
        HsdObj_Destroy(o);
    }
}

static inline void FreeBufs(SuikaBall *self)
{
    GoalLineSet *bufs = self->checkpoints;
    if (bufs != 0) {
        for (int i = 0; i < 4; i++) {
            if (bufs->lines[i] != 0) {
                MemoryManager_TimedFree(bufs->lines[i]);
            }
        }
        MemoryManager_TimedFree(bufs);
    }
}

#include "game/types/KartDriver.h"

#include "game/types/CourseEnvironment.h"
#include "game/types/clShadow.h"

static inline int GetChara() { return g_characterId; }

#include "game/types/clCamera.h"
#include "game/HudManager.h"
#include "game/types/WeatherSystem.h"
#include "game/types/clNormal3D.h"

#include "game/types/ShotVec.h"
inline void ShotVec::Zero() { x = y = z = 0.0f; }

/* The coin base's constructor clears with this unit's own zero (float pool,
 * as ShotVec::Zero above). */
#define CGAMECOIN_ZERO 0.0f
#define CGAMECOIN_MR
#include "game/CGameCoin.hpp"

struct JointSet {
    clNormal3D *a;
    clNormal3D *b;
    void **ja;
    void **jb;
    int count;
};
#include "game/types/clSea.h"
#include "game/types/clRipple.h"
#include "game/BootDispatcher.h"
#include "game/JObjInline.h"

/*
 * clCGameMR::clCGameMR: the mode's constructor. The goal line is built from
 * its six coordinates; GoalSegment's constructor fills two local points and
 * hands them to Set() by value, which is the target's stack layout (two
 * points, then their copies).
 * Float literals in the joint-set loop keep 0.0f from being hoisted into f31.
 */
inline void clCGameMR::AddBallToCamera(clShadow *cam) {
    if (cam != 0 && suikaBall->obj != 0) {
        cam->AddObject(Archive_GetRootJObj(suikaBall->obj));
    }
}

/* Deferred code generation emits these in target address order. */
static inline void Fireworks_Launch(clCGameCoinBase *fw, Vec3 *pos, float kx, float kz, float spread)
{
    if (IsCardValid()) {
        int i;
        float heading;
        float angle;
        DebugPrintf("Start to MRCoin.  %s - %d\n", "CGameCoin.hpp", 0x2d8);
        if (SoundMgr_IsActive(0xab) == 1) {
            SoundMgr_Stop(0xab);
        }
        SoundMgr_PlaySE(0xab);
        i = 0;
        for (int k = 0; k < 6; k++) {
            if (fw->shots[k].active == 0) {
                i = k;
                break;
            }
        }
        heading = atan2(kx - pos->x, kz - pos->z);
        angle = heading + spread;
        fw->shots[i].active = 1;
        fw->shots[i].timer = 0;
        fw->shots[i].alpha = 0.0f;
        fw->shots[i].rot = 0.0f;
        fw->shots[i].pos.x = pos->x;
        fw->shots[i].pos.y = pos->y;
        fw->shots[i].pos.z = pos->z;
        fw->shots[i].vel.x = 0.7f * LUT_Cosine(angle);
        fw->shots[i].vel.z = 0.7f * LUT_Sine(angle);
        fw->shots[i].vel.y = 1.8199999f;
    }
}

clCGameMR::clCGameMR() {
    Vec3 pos;
    float camA, camB;

    courseData = MiniGame_GetCourseData();
    DrawManager_GetOrCreate();
    SetResourceLoadingFlag(0);
    DMAChannelManager_Init();
    TransitionEffect_GetOrCreate();
    SoundChannels_ClearAll();
    ItemObjectManager_Init();
    CourseObjectManager_Init();
    environment = new CourseEnvironment;
    lights = HSD_LObjLoadDesc(GetCourseDataPtr());
    shadow = new clShadow(1000.0f, 0.1f, 0x100, 0x100, lights);
    SetActiveCamera(0, shadow);
    g_raceCamera = shadow;
    ProcessSystemTick(0);
    RankingTable_Init(GetRaceContextPtr());
    g_pcbSlotMode = 0;
    clItemBoxManager_GetOrCreate(0);
    GetStartPosition(0, &pos.x, &pos.y, &pos.z);
    car = new clCarObject(GetDisplayBufferIndex(), GetChara(), pos.x, pos.z, GetCourseStartYaw(), 0, 0, 1, 0, 0, 0);
    car->SetPosition(&pos);
    {
        KartDriver *r = car->GetDriver();
        r->effectsEnabled = 1;
    }
    SetPlayerCarObject(car);
    lakitu = new LakituStart("jyugemu_start.dat", 0, 0.0f, 0.0f, 0.0f);
    scene = new clCamera(GetKartModelNameEntry(g_characterId, -1)->full);
    goalCamera = new ChallengeGoalCamera;
    ProcessSystemTick(0);
    Scene3D_GetCameraPos(scene, &camA, &camB);
    camA += 10.0f;
    Scene3D_SetupProjection(scene, camA, camB);
    hud = new HudManager(0);
    hud->RegisterOverlay(6, 0);
    hud->RegisterOverlay(0x11, 0);
    hud->RegisterOverlay(0x12, 0);
    hud->RegisterOverlay(0xE, 0);
    g_lakituStartAnimDone = 0;
    SetCourseScene3D(scene);
    g_raceEnded = 0;
    g_raceTimeRemaining = MiniGame_GetTimerValue();
    PreloadEffectResources(1);
    PreloadEffectResources(9);
    PreloadEffectResources(0xA);
    active = 0;
    finished = 0;
    goalReached = 0;
    state = 0;
    bgmOn = 0;
    speedScale = 1.0f;
    prevPos.x = 0.0f;
    prevPos.y = 0.0f;
    prevPos.z = 0.0f;
    if ((suikaBall = new SuikaBallObj("MRO_suikaball.dat")) != 0) {
        suikaBall->SetPos(1950.6f, (-195.0f), 539.1f);
        AddBallToCamera(g_raceCamera);
        if (courseData != 0) {
            suikaBall->SetParams(courseData[0], courseData[1], courseData[2], courseData[3], courseData[4], courseData[5]);
        }
    }
    sea = new clSea;
    ripple = new clRipple;
    goalLine = new GoalSegment((-150.37912f), (-195.0f), 752.06f, (-184.21106f), (-195.0f), 842.5418f);
    slots = (SuikaSlot *)AllocArray(sizeof(JointSet) * 3);
    for (unsigned int i = 0; i < 3; i++) {
        JointSet *s = (JointSet *)&slots[i];
        s->a = new clNormal3D(s_jointSets[i].model, 0);
        clNormal3D_SetAnimLoop(s->a, 0.0f, 0, 1.0f, 0.0f, 0.0f);
        s->b = new clNormal3D(s_jointSets[i].setModel, 0);
        clNormal3D_SetAnimLoop(s->b, 0.0f, 0, 1.0f, 0.0f, 0.0f);
        s->count = s_jointSets[i].count;
        s->ja = (void **)AllocArray(s->count * 4);
        s->jb = (void **)AllocArray(s->count * 4);
        for (int j = 0; j < s->count; j++) {
            s->ja[j] = ResolveJointByName(s->a, s_jointSets[i].joints[j * 2]);
            s->jb[j] = ResolveJointByName(s->b, s_jointSets[i].joints[j * 2 + 1]);
        }
    }
    coinBurst = new clCGameMRCoin("mario_coin.dat", "k_kira13.dat");
    checkpoints = new GoalLineSet(g_suikaBallFenceEdges);
    coins = 0;
    if (g_weatherSystem == 0) {
        g_weatherSystem = new WeatherSystem(1);
    }
    SetResourceLoadingFlag(1);
}

clCGameMR::~clCGameMR()
{
        delete this->coinBurst;
        FreeBufs(this);
        SoundMgr_Stop(0x24);
        if (g_weatherSystem != 0) {
            delete g_weatherSystem;
            g_weatherSystem = 0;
        }
        SetActiveCamera(0, 0);
        delete this->scene;
        delete this->lakitu;
        delete this->goalCamera;
        SetPlayerCarObject(0);
        delete this->car;
        g_raceCamera = 0;
        if (this->shadow != 0) {
            delete this->shadow;
        }
        if (this->lights != 0) {
            HsdRef_Unref(this->lights);
        }
        delete this->environment;
        delete this->hud;
        delete this->suikaBall;
        if (this->goalLine != 0) {
            MemoryManager_TimedFree(this->goalLine);
        }
        delete this->sea;
        delete this->ripple;
        if (this->slots != 0) {
            for (unsigned int i = 0; i < 3; i++) {
                if (this->slots[i].bufA != 0) {
                    MemoryManager_Free(this->slots[i].bufA);
                }
                if (this->slots[i].bufB != 0) {
                    MemoryManager_Free(this->slots[i].bufB);
                }
                if (this->slots[i].objA != 0) {
                    delete this->slots[i].objA;
                }
                if (this->slots[i].objB != 0) {
                    delete this->slots[i].objB;
                }
            }
            MemoryManager_Free(this->slots);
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
        SetResourceLoadingFlag(0);
        clRom_PurgeAll();
        delete g_drawManager;
        g_drawManager = 0;

}

int clCGameMR::Update()
{
    InputPlayer *pad;
    float (*mtx)[4];
    Vec3 delta;
    Vec3 pos;

    if (this->active == 0) {
        this->active = 1;
    }
    if (!IsRaceStarted()) {
        if (this->bgmOn == 0) {
            SoundMgr_Play(0x24);
            SoundMgr_Play(0xd5);
            this->bgmOn = 1;
        }
    } else if (this->bgmOn == 1) {
        ClSound_FadeOut(0x24, 1);
        ClSound_FadeOut(0xd5, 1);
        this->bgmOn = 0;
    }
    ItemObjectManager_PerFrameUpdate(GetRaceContextPtr());
    pad = InputMgr_GetPlayer(GetInputManager(), 0);
    if (g_raceEnded != 1 && this->state >= 0) {
        float accel;
        float brake;
        int braking;
        if (g_autoAccelerate == 0) {
            accel = pad->GetAccelerator();
        } else {
            accel = 0.8f;
        }
        brake = pad->GetBrake();
        braking = 0;
        if (accel < 0.1f && brake < 0.1f && IsRaceStarted()) {
            braking = 1;
        }
        if (NokoNokoChallenge_HandleBrakeInput(this, braking) == 1) {
            accel = 1.0f;
        }
        this->car->ApplyInput(pad->GetSteering(), accel, brake, IsRaceStarted());
        CarObject_FrameUpdate(this->car, 0);
        this->car->UpdateCamera(this->scene, 0);
    } else if (this->state < 0) {
        this->car->ApplyInput(0.0f, 0.0f, 0.0f, 1);
        this->car->SetSpeedScale(0.5f);
        CarObject_FrameUpdate(this->car, 0);
        this->car->UpdateCamera(this->scene, 0);
    } else {
        this->car->ApplyInput(0.0f, 0.0f, 0.0f, 1);
        this->car->SetSpeedScale(0.5f);
        CarObject_FrameUpdate(this->car, 0);
        ChallengeGoalCamera_Update(this->goalCamera, this->scene, KartDriver_GetKartRootMtx(this->car->GetDriver()));
    }
    Fog_UpdateFromCourseScene3D();
    this->lakitu->UpdateCountdown();
    this->environment->UpdateAndCullZones_Timed();

    mtx = KartDriver_GetKartRootMtx(this->car->GetDriver());
    pos.x = mtx[0][3];
    pos.y = mtx[1][3];
    pos.z = mtx[2][3];
    Vec3_Subtract(&pos, &this->prevPos, &delta);
    this->prevPos.x = pos.x;
    this->prevPos.y = pos.y;
    this->prevPos.z = pos.z;
    SuikaBallObj_UpdatePhysics(this->suikaBall, mtx, &delta, 12.0f);
    if (this->suikaBall->hit) {
        KartReaction_Rear(this->car->GetDriver());
        SoundMgr_PlaySE(0x5d);
        this->speedScale = 0.3f;
    } else {
        this->speedScale += 0.01f;
        if (this->speedScale > 1.0f) {
            this->speedScale = 1.0f;
        }
    }
    this->car->SetSpeedScale(this->speedScale);
    this->sea->Update();
    this->ripple->Update();

    if (this->finished == 0) {
        float kx;
        float kz;

        mtx = KartDriver_GetKartRootMtx(this->car->GetDriver());
        kx = mtx[0][3];
        kz = mtx[2][3];
        pos.x = this->suikaBall->pos.x;
        pos.y = this->suikaBall->pos.y;
        pos.z = this->suikaBall->pos.z;
        if (Gate_Side(this->goalLine, &pos) > 0.0f) {
            this->suikaBall->goal = 1;
            this->goalReached = 1;
            this->finished = 1;
            this->state = -50;
            this->coins += 5;
            Fireworks_Launch(this->coinBurst, &pos, kx, kz, 0.0f);
            Fireworks_Launch(this->coinBurst, &pos, kx, kz, 0.5235987f);
            Fireworks_Launch(this->coinBurst, &pos, kx, kz, -0.5235987f);
            Fireworks_Launch(this->coinBurst, &pos, kx, kz, 1.570796f);
            Fireworks_Launch(this->coinBurst, &pos, kx, kz, -1.570796f);
        }
        if (GateList_Update(this->checkpoints, &pos) == true) {
            if (this->checkpoints->next <= 3) {
                Fireworks_Launch(this->coinBurst, &pos, kx, kz, 0.5235987f);
                Fireworks_Launch(this->coinBurst, &pos, kx, kz, -0.5235987f);
                this->coins += 2;
            } else {
                Fireworks_Launch(this->coinBurst, &pos, kx, kz, 0.5235987f);
                Fireworks_Launch(this->coinBurst, &pos, kx, kz, -0.5235987f);
                Fireworks_Launch(this->coinBurst, &pos, kx, kz, 1.570796f);
                Fireworks_Launch(this->coinBurst, &pos, kx, kz, -1.570796f);
                this->coins += 4;
            }
        }
    }

    for (unsigned int i = 0; i < 3; i++) {
        SuikaSlot *slot = &this->slots[i];
        clNormal3D_Exec(slot->objA);
        clNormal3D_Exec(slot->objB);
    }
    this->coinBurst->Update();
    CObj_GetEyePosition(this->scene, &g_suikaCamEye);
    CObj_GetInterest(this->scene, &g_suikaCamInterest);
    ItemObjectManager_Update();
    VfxSlotMgr_Update(g_suikaCamEye, g_suikaCamInterest);
    if (IsRaceStarted() && this->finished == 0 && g_raceTimeRemaining >= 0.0f) {
        g_raceTimeRemaining -= 0.016666668f;
        if (g_raceTimeRemaining < 0.0f) {
            g_raceTimeRemaining = 0.0f;
            this->finished = 1;
            KartMovement_ResetOnTimeout(this->car->GetDriver());
        }
    }
    this->hud->SetSpeed(g_raceTimeRemaining);
    this->hud->SetSpeedPercent(100.0f * this->car->GetSpeedRatio());
    this->hud->SetKartSpeed(this->car->GetCurrentSpeed());
    this->hud->FrameUpdate();
    TransitionEffect_Tick(SINGLETON_INSTANCE(g_screenEffect));
    if (this->finished != 0) {
        if (this->state == 0) {
            SetCoinCount(this->coins);
            ClSound_FadeOut(0xd5, 2);
            if (this->goalReached != 0) {
                KartMovement_ResetOnGoal(this->car->GetDriver());
                this->hud->ShowChallengeResult(1, NokoNokoChallenge_CalcResultText(this, 1, 0), 0);
                CObj_SetMode(this->scene, 1);
                SoundMgr_Play(0xd6);
            } else {
                this->hud->ShowChallengeResult(0, NokoNokoChallenge_CalcResultText(this, 0, 0), 0);
                CObj_SetMode(this->scene, 1);
            }
            NokoNokoChallenge_SaveResult(this, this->coins, this->goalReached);
            g_raceEnded = 1;
            g_lakituStartAnimDone = 0;
        } else if (this->state > 0 && this->hud->ResultOverlayDone()) {
            return NokoNokoChallenge_TransitionToResult(this);
        }
        this->state++;
    }
    if (g_weatherSystem != 0) {
        g_weatherSystem->Update();
    }
    return -2;
}

void clCGameMR::Draw()
{
    if (this->active == 0) {
        return;
    }
    if (this->scene->Ready() == 1) {
        clDrawMan_Buckets_Reset(SINGLETON_INSTANCE(g_drawManager));
        TransparentDraw_SortAndDispatch();
        this->scene->DebugFlush();
        SceneFog_Apply();
        this->car->Render(0);
        Object_RenderJObjIfWithinRange(this->lakitu);
        this->environment->RenderObjects_Timed();
        this->environment->RenderSubsystemPass2_Timed();
        ItemObjectManager_Render();
        this->suikaBall->Render();
        this->sea->Draw();
        this->ripple->Draw();
        for (unsigned int i = 0; i < 3; i++) {
            SuikaSlot *slot = &this->slots[i];
            for (int j = 0; j < slot->count; j++) {
                if (slot->bufB[j] != 0 && slot->bufA[j] != 0) {
                    Vec3 v;
                    Quat q;
                    HSD_JObjGetTranslation(slot->bufB[j], &v);
                    HSD_JObjSetTranslate(slot->bufA[j], &v);
                    HSD_JObjGetRotation(slot->bufB[j], &q);
                    HSD_JObjSetRotation(slot->bufA[j], &q);
                    HSD_JObjGetScale(slot->bufB[j], &v);
                    HSD_JObjSetScale(slot->bufA[j], &v);
                    slot->objA->RenderJObjEx(slot->bufA[j], 7);
                }
            }
        }
        this->hud->DrawMasked(g_hudPartMask6);
        DrawEffect_TickAndCull();
        if (IsCardValid()) {
            DrawCardWalls();
        }
        this->coinBurst->Draw();
        clDrawMan_EndFrame_NoOp(SINGLETON_INSTANCE(g_drawManager));
        clDrawMan_Buckets_Dispatch(SINGLETON_INSTANCE(g_drawManager));
        this->environment->RenderSubsystemPass4_Timed();
        TransitionEffect_RenderPass(SINGLETON_INSTANCE(g_screenEffect), 2);
        TransitionEffect_RenderPass(SINGLETON_INSTANCE(g_screenEffect), 4);
        this->hud->DrawMasked(g_hudPartMask14 | g_hudPartMask6);
        this->scene->Render();
    }
    this->hud->DrawMasked(g_hudPartMask16);
    ((HudManager *)this->hud)->DrawAll();
    TransitionEffect_RenderPass(SINGLETON_INSTANCE(g_screenEffect), 1);
    HSD_StateInvalidate(0x7f);
}
