/* clEnemyThink: the controller of one computer kart (0x801E5A84..0x801E8CB8).
 *
 * One TU (GC/2.6, -inline deferred). It used to be 37 units cut out of it
 * function by function. The compiler now emits the class's vtable (with the
 * clHitReaction part, the `this -= 12` thunks at the end of the TU, and the
 * overriders appended to the primary table, which KartController_Update calls
 * through), the RTTI records and class names, and the weak AIOwn<T>
 * destructors after the constructor. docs/notes/rtti_classes.md,
 * "clEnemyThink".
 *
 * Most accessors still read the object through the byte views they were
 * matched with; they keep their C names, which the rest of the game calls.
 */
#include "game/types/size_t.h"
#include "game/types/Vec3c.h"
#include "game/types/clEnemyItemDegu.h"

void *operator new(size_t);
void operator delete(void *) throw();

extern "C" {
extern const float lbl_806DA388, lbl_806DA38C, lbl_806DA390, lbl_806DA394;
extern const float lbl_806DA398, lbl_806DA3B0, lbl_806DA3B4, lbl_806DA3B8;
extern const float lbl_806DA3BC, lbl_806DA3C0, lbl_806DA3D0;
extern const double lbl_806DA3A0, lbl_806DA3A8;
void Mtx4x4_TransposeTo4x3(const void *, void *);
void *GetEnemyParam();
extern int g_roundIndex, g_cupId;
}

/* ---- the object's parts -------------------------------------------------- */

struct AIPosition {
    float x, y, z;
    AIPosition() {}
    ~AIPosition() {}
};
struct AIDriver {
    char opaque[0x304];
    void *bus;
    void *warp;
    char tail[0x384 - 0x30c];
    AIDriver(int, void *, float *, int, int, int);
    ~AIDriver();
};
struct AITornado {
    char opaque[0x154];
    AITornado(int, AIDriver *, void *, int, float, float, float);
    ~AITornado();
};
struct AIAudio {
    char opaque[0x38];
    AIAudio(void *, unsigned char, unsigned char, int, float *);
    ~AIAudio();
};
struct AIExtra {
    char opaque[0x58];
    AIExtra(int, int);
    ~AIExtra();
};
struct AIRun {
    virtual ~AIRun();
};
struct AIRun2 : AIRun {
    char opaque[0x194];
    AIRun2(AIDriver *, AITornado *, int, int, int);
};
struct AIRun1 : AIRun {
    char opaque[0x194];
    AIRun1(AIDriver *, AITornado *, int, int, int);
};
struct AISteering {
    char opaque[0x118];
    AISteering(AIDriver *, AITornado *);
    ~AISteering();
};
struct AIAux {
    char opaque[0x8c];
    AIAux(AIDriver *, AITornado *);
    ~AIAux();
};
template<class T> struct AIOwn {
    T *p;
    AIOwn() {}
    ~AIOwn() throw() { delete p; }
    void reset(T *q) throw() {
        if (p != q) { delete p; p = q; }
    }
};

struct AIIncomingItem;
struct AICollisionDriver;

class clItemBoxResponder {
public:
    clItemBoxResponder(void *pos);
    virtual int Respond(float *x, float *y, float *z) = 0;
    virtual ~clItemBoxResponder();
    void *owner;
    int registered;
};

class clHitReaction {
public:
    clHitReaction();
    virtual int ApplyIncomingItem(AIIncomingItem *item);
    virtual void Method1();
    virtual int Collide(AICollisionDriver *other);
    virtual int Method3();
    virtual int CancelItem() = 0;
    virtual unsigned int GrantItem(int item, unsigned char force) = 0;
    virtual ~clHitReaction();
};

class clEnemyThink : public clItemBoxResponder, clHitReaction {
public:
    clEnemyThink(void *owner, int id, int character, int arg);
    virtual int Respond(float *x, float *y, float *z);
    virtual ~clEnemyThink();
    virtual int ApplyIncomingItem(AIIncomingItem *item);
    virtual int Collide(AICollisionDriver *other);
    virtual int CancelItem();
    virtual unsigned int GrantItem(int item, unsigned char force);

    AIOwn<AIDriver> driver;               /* 0x10 */
    AIOwn<AITornado> tornado;             /* 0x14 */
    AIOwn<AIAudio> audio;                 /* 0x18 */
    AIOwn<AIExtra> extra;                 /* 0x1C */
    AIOwn<AIRun> run;                     /* 0x20 */
    AIOwn<clEnemyItemInterface> item;     /* 0x24 */
    AIOwn<AISteering> steering;           /* 0x28 */
    AIOwn<AIAux> aux;                     /* 0x2C */
    AIPosition position;                  /* 0x30 */
    AIPosition previous;                  /* 0x3C */
    float matrix[12];                     /* 0x48 */
    void *path;                           /* 0x78 */
    int pathId, kartId, characterId, arg7;
    float f8c, f90;
    unsigned char flag94;
    int f98, f9c, fa0;
    float fa4;
    int fa8, fac, fb0, fb4, fb8, fbc, fc0, fc4, fc8, fcc;
    int fd0, fd4, fd8, fdc, fe0, fe4, fe8, fec, ff0;
};

/* ==== declarations ==================================================== */


extern "C" unsigned char PathFollower_IsItemLocked(void *follower);
typedef struct AIItemDriver {
    unsigned char reserved[0x304];
    void *bus;
} AIItemDriver;
typedef struct AIItemController {
    unsigned char reserved00[0x10];
    AIItemDriver *driver;
    void *visual;
    void *audio;
    void *reserved1C;
    void *movement;
    void *holder;
    void *steering;
    void *follower;
    unsigned char reserved30[0x68];
    int restoreTimer, restoreItem, cooldown;
    float speed;
    int category;
    int timer52, timer1B, timer23, timer1D, timer1C;
    int timer1A, timer22, timer55, timer75, speedTimer;
    int timer26, timer99, timer9A, timer8C, timer9B, timer9D;
} AIItemController;
extern "C" {
extern void *fn_801DB8F0(void);
extern int fn_801DB800(void *, int);
extern int fn_801DB8A4(void *, int);
extern void ItemHolder_SetItem(void *, int, int);
extern void ItemHolder_Update(void *);
extern int ItemHolder_GetEffectCategory(void *);
extern void ItemEffectBus_OrMask(void *, unsigned long long);
extern void ItemEffectBus_ClearMask(void *, unsigned long long);
extern void ItemEffectBus_ApplyItemConfirm(void *, int);
extern void ItemEffectBus_ApplyItemEventClear(void *, int);
extern void TornadoEffect_ApplyItemVisual_Compact(void *, int, int);
extern void TornadoEffect_ApplyItemVisual_Primary(void *, int);
extern void fn_801EC7F0(void *, int);
extern void fn_801EC7E8(void *, float);
extern void fn_801DEF94(void *);
void AI_UpdateItemEffects(AIItemController *self);
}

static inline void ResetEffects(AIItemController *self, int category) {
    self->timer52 = 0;
    self->timer1B = 0;
    self->timer1D = 0;
    self->timer1A = 0;
    self->timer22 = 0;
    self->speedTimer = 0;
    self->timer1C = 0;
    self->timer55 = 0;
    self->timer75 = 0;
    self->timer23 = 0;
    self->category = category;
}
typedef struct AIItemSlotView {
    unsigned char pad_0[0x24];
    int f_24;
} AIItemSlotView;

extern "C" {
extern unsigned char fn_801E9290(int);
extern int ItemHolder_GetItemType(void *holder);
extern void SoundObj_PlaySE(void *sound, int seId);
extern int KartItem_CancelIfNotForced(void *item);
extern void fn_801E9094(void *holder);

}
struct AICollisionStatus {
    char pad[8];
    AICollisionDriver *target;
    char padC[4];
    unsigned long long flags;
};
struct AICollisionDriver {
    char pad[0x304];
    AICollisionStatus *status;
};
struct AICollisionController {
    char pad[0x10];
    AICollisionDriver *driver;
    char pad14[0x14];
    void *effect;
    char pad2C[4];
    float x, y, z;
};
extern "C" {
extern float *KartDriver_GetKartRootMtx(void *);
extern void fn_801DF24C(void *, int);
}
static inline unsigned char HasFlag(unsigned long long flags, unsigned long long mask) {
    if ((flags & mask) == 0) return 0;
    return 1;
}
static inline float Length(float value) {
    volatile float result;
    if (value > lbl_806DA388) {
        double estimate = __frsqrte(value);
        estimate = lbl_806DA3A0 * estimate * (lbl_806DA3A8 - value * (estimate * estimate));
        estimate = lbl_806DA3A0 * estimate * (lbl_806DA3A8 - value * (estimate * estimate));
        estimate = lbl_806DA3A0 * estimate * (lbl_806DA3A8 - value * (estimate * estimate));
        result = value * estimate;
        return result;
    }
    return value;
}
/* Matches with common-subexpression elimination off: the driver pointer is
 * kept in a local while its status pointer is re-read for the store. */
struct AIIncomingItem {
    unsigned char reserved00[8];
    int item;
    unsigned char reserved0C[0xAC];
    Vec3c velocity;
};
extern "C" {
unsigned char ItemEffectBus_ArmTornadoAndQuery(void *, int);
unsigned char ItemObject_GetByteAt0xEC(void *, int);
int fn_801DB878(void *, int);
int fn_801DB848(void *, int);
void fn_801DF010(void *, int, void *);
void fn_801DEAF4(void *, int);
void KartItemAudio_PlaySEByItemId(void *, int);
}
struct ItemVariants { int items[3]; };
static inline void ItemVectorLength(float &value) {
    volatile float result;
    if (value > lbl_806DA388) {
        double estimate = __frsqrte(value);
        estimate = lbl_806DA3A0 * estimate * (lbl_806DA3A8 - value * (estimate * estimate));
        estimate = lbl_806DA3A0 * estimate * (lbl_806DA3A8 - value * (estimate * estimate));
        estimate = lbl_806DA3A0 * estimate * (lbl_806DA3A8 - value * (estimate * estimate));
        result = value * estimate;
        value = result;
    }
}
extern "C" const int KartController_Update_rodata_803BD770[3];
struct AI_UseItemSlot {
    virtual void f0();
    virtual void f1();
    virtual void useItem(void *item); // vtable[+0x10]
};
struct AI_UseItemAgent {
    char pad[0x24];
    AI_UseItemSlot *slot;   // +0x24
    char pad2[4];           // +0x28
    void *path;             // +0x2C  PathFollower*
};
typedef struct AIFlagView {
    unsigned char pad_0[0x94];
    unsigned char f_94;
} AIFlagView;
typedef struct AIPositionView {
    unsigned char pad_0[0x30];
    int f_30;
} AIPositionView;
typedef struct AIRenderView {
    unsigned char pad_0[0x10];
    int f_10;
    unsigned char pad_14[0x68];
    int f_7C;
} AIRenderView;

extern "C" {
extern void fn_801EC820(void *phys, float v);
extern void fn_801EC828(void *phys, float v);
extern void PhysicsState_SetPosition(void *phys, float *pos);
extern int fn_801DD1B0(void *self);
extern void fn_801EC810(void *phys, int v);
extern unsigned int fn_801EC6CC(void *ctx);
extern float fn_801EC74C(void *phys);
extern float fn_801EC754(void *phys);
extern double fn_801EC75C(void *ctx);
extern unsigned int ItemHolder_HasItem(void *holder);
extern int fn_801EC77C(void *phys);
extern void fn_801EC9AC(void *phys);
extern void KartItem_DispatchEffectRenderByState(void *item);
extern void KartDriver_RenderTimed(void *driver, int pass, int arg);
extern void KartItem_FlushPendingRender_v2(void *item);
extern void KartItem_FlushRenderIfReady(void *item);
extern void KartItem_FlushPendingRender(void *item);
extern void TornadoEffect_SubmitRender(void *item);

}
struct KCVec { float x,y,z; };
struct KCMatrix {
    float m[4][4];
    KCMatrix() {
        m[3][3]=m[2][2]=m[1][1]=m[0][0]=0.0f;
        m[1][3]=m[1][2]=m[1][0]=m[0][3]=m[0][2]=m[0][1]=0.0f;
        m[3][2]=m[3][1]=m[3][0]=m[2][3]=m[2][1]=m[2][0]=0.0f;
        m[0][0]=m[1][1]=m[2][2]=m[3][3]=lbl_806DA390;
    }
    void setTranslation(const AIPosition &position) {
        float z=position.z, y=position.y, x=position.x;
        m[3][0]=x; m[3][1]=y; m[3][2]=z;
    }
    // Use a cursor reference when the caller advances its retained first row.
    template<class Cursor>
    KCMatrix &multiply(const KCMatrix &b, Cursor row) {
        float out[16];
        const float *column;
        float *output=out;
        const float *right=&b.m[0][0];
        int n=0;
        for (int i=0; i<4; ++i) {
            column=right;
            for(int j=0;j<4;++j,++column) {
                float v=row[0]*column[0];
                v+=row[1]*column[4];
                v+=row[2]*column[8];
                v+=row[3]*column[12];
                output[n+j]=v;
            }
            row+=4;
            n+=4;
        }
        for(int i=0;i<16;++i) (&m[0][0])[i]=out[i];
        return *this;
    }
};
extern "C" {
extern void *g_shadowAreaMgr;
unsigned char fn_801DF358(void *),fn_801DF318(void *),fn_801DEC5C(void *),fn_801DEC3C(void *);
float fn_801DF310(void *),fn_801DEC44(void *),fn_801DEC54(void *),fn_801DEC4C(void *);
int fn_801DF398(void *),fn_801DF308(void *),fn_801EC784(void *);
void PhysicsState_SetAccel(void *,int),PhysicsState_SetBrake(void *,int);
void PhysicsState_SetSpeedImmediate(void *,float,float),PhysicsState_AccelInterpolate(void *,float,float);
void PhysicsState_SetField90(void *,float),PhysicsState_SetField94(void *,float);
void PhysicsState_SetGrounded(void *,int),PhysicsState_SetFlag188(void *,int);
void *WarpDashMgr_GetInstance(int);
int WarpZone_FindContaining(void *,float,float,float);
#ifdef __MWERKS__
void WarpZone_CalcExitPosition(void *,int,float *,float *,float *,float *,float,float,float);
#else
/* The definition orders its int and float parameters differently; see docs/notes/port_abi.md. */
extern void WarpZone_CalcExitPosition(void *, int, float, float, float, float *, float *, float *, float *);
static inline void WarpZone_CalcExitPosition_Reordered(void *a0, int a1, float *a2, float *a3, float *a4, float *a5, float a6, float a7, float a8) { WarpZone_CalcExitPosition(a0, a1, a6, a7, a8, a2, a3, a4, a5); }
#define WarpZone_CalcExitPosition WarpZone_CalcExitPosition_Reordered
#endif
void fn_801EC830(void *,float),fn_801ECA14(void *);
void RenderObj_ToggleLapSegment(void *,int),KartPhysics_UpdateSmoothing(void *);
void fn_801EC7B4(void *,int),fn_801DF008(void *,int),fn_801DF3B0(void *),fn_801DEC74(void *),fn_801ECB04(void *);
void ItemEffectBus_SnapshotAndFullReset(void *);
int PhysicsState_GetCollisionKartIdx(void *);
KCMatrix *fn_801DF3A8(void *),*fn_801DEC6C(void *),*PhysicsState_GetOrientMatrixPtr(void *),*fn_801DF3A0(void *);
AIPosition *PhysicsState_GetPositionPtr(void *);
void *KartDriver_GetJObjRootIfReady(void *);
void PSMTXMultVec(const void *,const void *,void *),PSVECAdd(const void *,const void *,void *),PSVECScale(const void *,void *,float);
float Object_GetJObjRotationZ(void *),Object_GetJObjRotationX(void *),PhysicsState_GetHeading(void *);
#ifdef __MWERKS__
void CollisionObject_SetPosAndBounds(void *,const void *,const void *,float,float,float);
#else
/* The definition orders its int and float parameters differently; see docs/notes/port_abi.md. */
extern void CollisionObject_SetPosAndBounds(void *, float, float, float, const void *, const void *);
static inline void CollisionObject_SetPosAndBounds_Reordered(void *a0, const void *a1, const void *a2, float a3, float a4, float a5) { CollisionObject_SetPosAndBounds(a0, a3, a4, a5, a1, a2); }
#define CollisionObject_SetPosAndBounds CollisionObject_SetPosAndBounds_Reordered
#endif
void PhysicsState_SetCollidedObject(void *,void *);
float PhysicsState_GetSpeed(void *),PhysicsState_GetAngularVelocity(void *);
void RenderObj_ItemStateMachine_Timed(void *,int,float,float);
void TornadoEffect_SetScalePairB0BC(void *,float,float),TornadoEffect_SetColorPairC8CC(void *,int,int);
unsigned char Terrain_GetGroundHeightWithPenetration(const void *,float *,void *,int *,float);
void TornadoEffect_SetMatrixRow0_5c(void *,float,float,float),TornadoEffect_SetMatrix1c(void *,const void *),TornadoEffect_Tick(void *,int);
unsigned char ShadowAreaMgr_QueryPoint(void *,float,float,float);
void TornadoEffect_TriggerField140(void *),ItemEffectBus_TickTornadoCooldown(void *);
unsigned char fn_801DE6E0(void *);
int fn_801EC700(void *),fn_801EC698(void *);
void OverlayText(int,int,void *,const char *,...);
}
extern "C" {
extern void *g_pathSystem;
void Path_ResetCursorForKart(void *, int);
void GetStartPosition(int, float *, float *, float *);
int PathManager_RegisterCarObject(void *, float *, float *, float *, int, AIDriver *, int);
void DebugPrintf(const char *, ...);
void KartItem_SetField2ac(AIDriver *, int);
struct AITuning { char opaque[0x2c]; int runType; };
AITuning *GetKartTuningEntry(void *, int, int, int);
int IsTimerModeEnabled();
}
extern "C" {
extern float lbl_806D1910;
extern float lbl_806D1914;
}
extern "C" {
unsigned int OSGetTick(void);
void Profiler_RecordFrame(int slot, float value);
void KartController_Update(clEnemyThink *self);
}

class ScopedTimer {
public:
    ScopedTimer(int slot) { m_slot = slot; m_startTick = OSGetTick(); }
    ~ScopedTimer() {
        Profiler_RecordFrame(m_slot, (float)(((OSGetTick() - m_startTick) << 3) / ((*(volatile unsigned int *)0x800000F8 >> 2) / 125000)) / lbl_806DA3C0);
    }
private:
    unsigned int m_startTick;
    int m_slot;
};

/* ==== definitions, last first ============================================
 * The TU is built with -inline deferred, which generates the functions in the
 * reverse of their source order; so they are written here from the end of
 * the TU (0x801E8C7C) back to its start (0x801E5A84). */

/* 0x801E8C7C */
extern "C" {
void fn_801E8C7C(void) {
    lbl_806D1910 = lbl_806DA3C0;
    lbl_806D1914 = lbl_806DA3D0;
}
}
__declspec(section ".ctors") static void (*const s_fn_801E8C7C_ctor)(void) = fn_801E8C7C;

/* 0x801E83C8, 0x801E81D8.
 * FAKEMATCH: tools/text_order.json moves the weak ~clEnemyItemInterface
 * (fn_801E89A0) from after the destructor to after the constructor. Here the
 * destructor's inline AIOwn<clEnemyItemInterface>::~AIOwn is its first user;
 * in the original it was the constructor (rtti_classes.md, "clEnemyThink"). */
clEnemyThink::clEnemyThink(void *owner, int id, int character, int arg)
    : clItemBoxResponder(&position), clHitReaction() {
    driver.p = 0; tornado.p = 0; audio.p = 0; extra.p = 0;
    run.p = 0; item.p = 0; steering.p = 0; aux.p = 0;
    driver.reset(new AIDriver(6, owner, matrix, id, 0, 0));
    tornado.reset(new AITornado(0, driver.p, owner, 0, 0.0f, 0.0f, 0.0f));
    audio.reset(new AIAudio(owner, 0, 1, id, matrix));
    extra.reset(new AIExtra(1, id));
    run.reset(0);
    item.reset(0);
    steering.reset(new AISteering(driver.p, tornado.p));
    aux.reset(new AIAux(driver.p, tornado.p));
    path = g_pathSystem;
    pathId = -1;
    kartId = id;
    characterId = character % 10;
    arg7 = arg;
    f8c = 0.0f;
    f90 = 0.0f;
    flag94 = 0;
    f98 = 0; f9c = 0; fa0 = 0; fc4 = 0; fac = 0; fd0 = 0;
    fa4 = 1.0f;
    fb0 = 0; fb8 = 0; fc0 = 0; fbc = 0;
    fd4 = 0; fd8 = 0; fdc = 0; fe0 = 0; fe4 = 0; fe8 = 0;
    fa8 = -1; fec = 0; ff0 = 0;
    GetStartPosition(kartId, &position.x, &position.y, &position.z);
    float m[16];
    int i;
    float *cursor = m;
    for (i = 0; i < 16; ++i) *cursor++ = 0.0f;
    m[0] = m[5] = m[10] = m[15] = 1.0f;
    float y, z, x;
    z = position.z;
    y = position.y;
    x = position.x;
    m[12] = x; m[13] = y; m[14] = z;
    Mtx4x4_TransposeTo4x3(m, matrix);
    driver.p->warp = (clHitReaction *)this;
    if (path) {
        pathId = PathManager_RegisterCarObject(path, &position.x, &position.y, &position.z, 0, driver.p, -1);
        if (pathId == -1) DebugPrintf("clEnemyThink : entry error.\n");
    }
    KartItem_SetField2ac(driver.p, pathId);
    int round = g_roundIndex;
    int cup = g_cupId;
    AITuning *tuning = GetKartTuningEntry(GetEnemyParam(), cup, round, id);
    if (tuning->runType % 2 == 1)
        run.reset(new AIRun2(driver.p, tornado.p, kartId, pathId, characterId));
    else
        run.reset(new AIRun1(driver.p, tornado.p, kartId, pathId, characterId));
    if (IsTimerModeEnabled() == 1)
        item.reset(new clEnemyItemDegu(driver.p, tornado.p, kartId, characterId));
}

clEnemyThink::~clEnemyThink() {
    if (path && pathId != -1) Path_ResetCursorForKart(path, pathId);
}

/* 0x801E8140: per-frame update with a profiler slot */
extern "C" void KartController_TimedUpdate(clEnemyThink *self) {
    ScopedTimer timer(0x27);
    KartController_Update(self);
}

/* 0x801E6ED4: per-frame update */
#pragma force_active on
extern "C" {
// Shared AI tuning curves, followed by kart bounds and attachment offsets.
static const float KartController_Update_rodata_803BD320[255] = {
    1.0f, 0.7f, 0.9f, 0.0f, 0.0f, 500.0f, 66.6666718f,
    1000.0f, 66.6666718f, 2000.0f, 66.6666718f, 3000.0f, 66.6666718f, 4000.0f,
    66.6666718f, 5000.0f, 66.6666718f, 0.0f, 0.0f, 500.0f, 66.6666718f,
    1000.0f, 66.6666718f, 2000.0f, 66.6666718f, 3000.0f, 66.6666718f, 4000.0f,
    66.6666718f, 5000.0f, 66.6666718f, 0.0f, 0.0f, 500.0f, 66.6666718f,
    1000.0f, 66.6666718f, 2000.0f, 66.6666718f, 3000.0f, 66.6666718f, 4000.0f,
    66.6666718f, 5000.0f, 66.6666718f, 0.0f, 0.0f, 500.0f, 66.6666718f,
    1000.0f, 66.6666718f, 2000.0f, 66.6666718f, 3000.0f, 66.6666718f, 4000.0f,
    66.6666718f, 5000.0f, 66.6666718f, 0.0f, 0.0f, 500.0f, 66.6666718f,
    1000.0f, 66.6666718f, 2000.0f, 66.6666718f, 3000.0f, 66.6666718f, 4000.0f,
    66.6666718f, 5000.0f, 66.6666718f, 0.0f, 0.0f, 500.0f, 66.6666718f,
    1000.0f, 66.6666718f, 2000.0f, 66.6666718f, 3000.0f, 66.6666718f, 4000.0f,
    66.6666718f, 5000.0f, 66.6666718f, 0.0f, 0.0f, 500.0f, 66.6666718f,
    1000.0f, 66.6666718f, 2000.0f, 66.6666718f, 3000.0f, 66.6666718f, 4000.0f,
    66.6666718f, 5000.0f, 66.6666718f, 0.0f, 0.0f, 500.0f, 66.6666718f,
    1000.0f, 66.6666718f, 2000.0f, 66.6666718f, 3000.0f, 66.6666718f, 4000.0f,
    66.6666718f, 5000.0f, 66.6666718f, 0.0f, 0.0f, 500.0f, 66.6666718f,
    1000.0f, 66.6666718f, 2000.0f, 66.6666718f, 3000.0f, 66.6666718f, 4000.0f,
    66.6666718f, 5000.0f, 66.6666718f, 0.0f, 0.0f, 500.0f, 66.6666718f,
    1000.0f, 66.6666718f, 2000.0f, 66.6666718f, 3000.0f, 66.6666718f, 4000.0f,
    66.6666718f, 5000.0f, 66.6666718f, 0.0f, 0.0f, 500.0f, 66.6666718f,
    1000.0f, 66.6666718f, 2000.0f, 66.6666718f, 3000.0f, 66.6666718f, 4000.0f,
    66.6666718f, 5000.0f, 66.6666718f, 0.0f, 0.0f, 500.0f, 66.6666718f,
    1000.0f, 66.6666718f, 2000.0f, 66.6666718f, 3000.0f, 66.6666718f, 4000.0f,
    66.6666718f, 5000.0f, 66.6666718f, 0.0f, 0.0f, 500.0f, 83.3333359f,
    1000.0f, 83.3333359f, 2000.0f, 83.3333359f, 3000.0f, 83.3333359f, 4000.0f,
    83.3333359f, 5000.0f, 83.3333359f, 0.0f, 0.0f, 500.0f, 83.3333359f,
    1000.0f, 83.3333359f, 2000.0f, 83.3333359f, 3000.0f, 83.3333359f, 4000.0f,
    83.3333359f, 5000.0f, 83.3333359f, 0.0f, 0.0f, 500.0f, 83.3333359f,
    1000.0f, 83.3333359f, 2000.0f, 83.3333359f, 3000.0f, 83.3333359f, 4000.0f,
    83.3333359f, 5000.0f, 83.3333359f, 0.0f, 0.0f, 500.0f, 83.3333359f,
    1000.0f, 83.3333359f, 2000.0f, 83.3333359f, 3000.0f, 83.3333359f, 4000.0f,
    83.3333359f, 5000.0f, 83.3333359f, 0.0f, 0.0f, 500.0f, 83.3333359f,
    1000.0f, 83.3333359f, 2000.0f, 83.3333359f, 3000.0f, 83.3333359f, 4000.0f,
    83.3333359f, 5000.0f, 83.3333359f, 0.0f, 0.0f, 500.0f, 83.3333359f,
    1000.0f, 83.3333359f, 2000.0f, 83.3333359f, 3000.0f, 83.3333359f, 4000.0f,
    83.3333359f, 5000.0f, 83.3333359f,
};
static const KCVec lbl_803BD71C = {9.6f, 9.6f, 12.0f};
static const KCVec lbl_803BD728[4] = {
    {7.20000029f, 0.0f, 9.6f},
    {-7.20000029f, 0.0f, 9.6f},
    {7.20000029f, 0.0f, -9.6f},
    {-7.20000029f, 0.0f, -9.6f},
};
static const KCVec lbl_803BD758 = {0.0f, 4.8f, 2.4f};
static const KCVec lbl_803BD764 = {0.0f, 12.0f, 0.0f};
extern const int KartController_Update_rodata_803BD770[3] = {73,43,62};
}
#pragma force_active reset

#pragma inline_max_size(10000)
#pragma inline_max_total_size(100000)
static inline void TransformOffset(const KCMatrix *matrix, KCVec *offset) {
    float mtx[12];
    Mtx4x4_TransposeTo4x3(matrix,mtx);
    PSMTXMultVec(mtx,offset,offset);
}
static inline void TransformRearPoint(const KCVec &point, const KCMatrix &matrix,
                                      float &x, float &y, float &z) {
#ifdef __MWERKS__
    /* fakematch: expand one complete contact before the next. Each expansion
     * retains its own row cursor until the backend merges coefficient loads.
     * Natural: transform the point with the four rows of this affine matrix. */
    for (int offset = 0; offset < 1; ++offset) {
#else
    {
        const int offset = 0;
#endif
        const float *firstRow = matrix.m[offset];
        x = matrix.m[3 + offset][0] + (point.z * matrix.m[2 + offset][0] +
            (firstRow[0] * point.x + point.y * matrix.m[1 + offset][0]));
        y = matrix.m[3 + offset][1] + (point.z * matrix.m[2 + offset][1] +
            (firstRow[1] * point.x + point.y * matrix.m[1 + offset][1]));
        z = matrix.m[3 + offset][2] + (point.z * matrix.m[2 + offset][2] +
            (point.x * firstRow[2] + point.y * matrix.m[1 + offset][2]));
    }
}

static inline void *UpdateTerrainColors(clEnemyThink *self, const KCMatrix &mat, KCVec &left, KCVec &right, KCVec &normal, float &ground, int &color) {
    void *tornado=self->tornado.p;
    TornadoEffect_SetScalePairB0BC(tornado,lbl_806DA388,lbl_806DA390);
    int c0,c1; // Inline locals permit the shared zero to coalesce.
    c0=0; c1=0;
    const KCVec *coords=lbl_803BD728;
    const KCVec &a=coords[3], &b=coords[2];

    float leftXWorld, leftYWorld, leftZWorld;
    float rightXWorld, rightYWorld, rightZWorld;
    TransformRearPoint(a, mat, leftXWorld, leftYWorld, leftZWorld);
    TransformRearPoint(b, mat, rightXWorld, rightYWorld, rightZWorld);
    left.x = leftXWorld;
    left.y = leftYWorld;
    left.z = leftZWorld;
    right.x = rightXWorld;
    right.y = rightYWorld;
    right.z = rightZWorld;
#ifdef __MWERKS__
    /* fakematch: retain the left point's address as a separate value in r3.
     * Natural: query the two transformed points individually. */
    for (int i = 0; i < 1; ++i) {
        if (Terrain_GetGroundHeightWithPenetration(&left + i, &ground, &normal, &color, lbl_806DA394)) c0 = color;
    }
#else
    if (Terrain_GetGroundHeightWithPenetration(&left, &ground, &normal, &color, lbl_806DA394)) c0 = color;
#endif
    if(Terrain_GetGroundHeightWithPenetration(&right,&ground,&normal,&color,lbl_806DA394)) c1=color;
    TornadoEffect_SetColorPairC8CC(tornado,c0,c1);
    return tornado;
}
extern "C" void KartController_Update(clEnemyThink *self) {
    if (!self->path) return;
    self->previous.x=self->position.x;
    self->previous.y=self->position.y;
    self->previous.z=self->position.z;
    if (fn_801DF358(self->steering.p)) PhysicsState_SetAccel(self->run.p,0);
    else PhysicsState_SetAccel(self->run.p,1);
    if (fn_801DF318(self->steering.p)) PhysicsState_SetBrake(self->run.p,0);
    else PhysicsState_SetBrake(self->run.p,1);
    void *aux=self->aux.p;
    float steeringScale=fn_801DF310(self->steering.p);
    float auxScale=fn_801DEC44(aux);
    float scale=auxScale*steeringScale;
    if(scale<lbl_806DA390) PhysicsState_SetSpeedImmediate(self->run.p,self->f90*scale,self->f8c*scale);
    else PhysicsState_AccelInterpolate(self->run.p,self->f90*scale,self->f8c*scale);
    void *physics=self->run.p;
    PhysicsState_SetField90(physics,fn_801DEC54(self->aux.p));
    physics=self->run.p;
    PhysicsState_SetField94(physics,fn_801DEC4C(self->aux.p));
    int grounded=0;
    if(fn_801DF398(self->steering.p)==0 && !fn_801DEC5C(self->aux.p)) grounded=1;
    PhysicsState_SetGrounded(self->run.p,grounded);
    PhysicsState_SetFlag188(self->run.p,0);
    void *warp=WarpDashMgr_GetInstance(0);
    int zone=WarpZone_FindContaining(warp,self->position.x,self->position.y,self->position.z);
    if ((zone!=-1 && g_cupId==7) || zone==*(int *)((char *)self->driver.p+0x24c)) {
        AIPosition exit;
        float angle;
        WarpZone_CalcExitPosition(warp,zone,&exit.x,&exit.y,&exit.z,&angle,self->position.x,self->position.y,self->position.z);
        PhysicsState_SetPosition(self->run.p,&exit.x);
        fn_801EC830(self->run.p,angle);
        fn_801ECA14(self->run.p);
        RenderObj_ToggleLapSegment(self->driver.p,-1);
        PhysicsState_SetFlag188(self->run.p,1);
    }
    KartPhysics_UpdateSmoothing(self->run.p);
    physics=self->run.p;
    fn_801EC7B4(physics,fn_801DF308(self->steering.p));
    void *steering=self->steering.p;
    fn_801DF008(steering,fn_801EC784(self->run.p));
    fn_801DF3B0(self->steering.p);
    fn_801DEC74(self->aux.p);
    if(fn_801DEC3C(self->aux.p)) fn_801ECB04(self->run.p);
    void *bus=*(void **)((char *)self->driver.p+0x304);
    ItemEffectBus_SnapshotAndFullReset(bus);
    self->Collide((AICollisionDriver *)PhysicsState_GetCollisionKartIdx(self->run.p));
    KCMatrix mat;
    const float *baseRow=&mat.m[0][0];
    {
        KCMatrix *rhs = fn_801DF3A8(self->steering.p);
        const float *row = baseRow;
        mat.multiply<const float *&>(*rhs, row);
    }
    {
        KCMatrix *rhs = fn_801DEC6C(self->aux.p);
#ifdef __MWERKS__
        /* fakematch: OR has the scheduling rank of ADDI and encodes as MR here.
         * Natural: copy the retained first row after the matrix getter. */
        const float *row = (const float *)((size_t)baseRow | (size_t)(const void *)baseRow);
#else
        const float *row = baseRow;
#endif
        mat.multiply<const float *&>(*rhs, row);
    }
    {
        KCMatrix *rhs = PhysicsState_GetOrientMatrixPtr(self->run.p);
#ifdef __MWERKS__
        /* fakematch: OR has the scheduling rank of ADDI and encodes as MR here.
         * Natural: copy the retained first row after the matrix getter. */
        const float *row = (const float *)((size_t)(const char *)baseRow | (size_t)baseRow);
#else
        const float *row = baseRow;
#endif
        mat.multiply<const float *&>(*rhs, row);
    }
    AIPosition *pos=PhysicsState_GetPositionPtr(self->run.p);
    self->position.x=pos->x; self->position.y=pos->y; self->position.z=pos->z;
    mat.setTranslation(self->position);
    mat.multiply<const float *&>(*fn_801DF3A0(self->steering.p),baseRow);
    KCMatrix scaled;
#ifdef __MWERKS__
    /* fakematch: the indexed first row retains a coalesced address copy in the fifth product.
     * Natural: assign the scale to the first three diagonal entries. */
    for (int i = 0; i < 1; ++i) {
        scaled.m[2][2] = scaled.m[1][1] = scaled.m[i][i] = lbl_806DA3B8;
    }
#else
    scaled.m[2][2] = scaled.m[1][1] = scaled.m[0][0] = lbl_806DA3B8;
#endif
    scaled.multiply<const float *>(mat, scaled.m[0]);
    mat=scaled;
    KCVec rotation,bounds,center,velocity;
    float dx=self->position.x-self->previous.x;
    velocity.x=dx*lbl_806DA38C;
    float dy=self->position.y-self->previous.y;
    velocity.y=dy*lbl_806DA38C;
    float dz=self->position.z-self->previous.z;
    velocity.z=dz*lbl_806DA38C;
    PSMTXMultVec(KartDriver_GetKartRootMtx(self->driver.p),&lbl_803BD758,&center);
    PSVECAdd(&center,&velocity,&center);
    bounds=lbl_803BD71C;
    PSVECScale(&bounds,&bounds,self->fa4);
    float z=Object_GetJObjRotationZ(KartDriver_GetJObjRootIfReady(self->driver.p));
    float heading=PhysicsState_GetHeading(self->run.p);
    rotation.x=Object_GetJObjRotationX(KartDriver_GetJObjRootIfReady(self->driver.p));
    rotation.y=heading; rotation.z=z;
    CollisionObject_SetPosAndBounds(self->extra.p,&center,&rotation,bounds.x,bounds.y,bounds.z);
    PhysicsState_SetCollidedObject(self->run.p,self->extra.p);
    Mtx4x4_TransposeTo4x3(&mat,self->matrix);
    float speed=PhysicsState_GetSpeed(self->run.p);
    float angular=PhysicsState_GetAngularVelocity(self->run.p);
    RenderObj_ItemStateMachine_Timed(self->driver.p,0,angular,speed);
    KCVec offset,normal,right,left;
    float ground;
    int color;
    void *tornado=UpdateTerrainColors(self,mat,left,right,normal,ground,color);
    const KCVec *offsetData=&lbl_803BD764;
    offset.x=offsetData->x; offset.y=offsetData->y; offset.z=offsetData->z;
    TransformOffset(&mat,&offset);
    TornadoEffect_SetMatrixRow0_5c(tornado,offset.x,offset.y,offset.z);
    TornadoEffect_SetMatrix1c(tornado,&mat);
    TornadoEffect_Tick(self->tornado.p,6);
    if(ShadowAreaMgr_QueryPoint(g_shadowAreaMgr,mat.m[3][0],mat.m[3][1],mat.m[3][2])==1) TornadoEffect_TriggerField140(self->tornado.p);
    AI_UpdateItemEffects((AIItemController *)self);
    ItemEffectBus_TickTornadoCooldown(bus);
    if(fn_801DE6E0(GetEnemyParam())) {
        void *pathpos=(char *)self->kartId+0x14;
        float s=PhysicsState_GetSpeed(self->run.p)/lbl_806DA3BC/lbl_806DA394;
        int a=fn_801EC700(self->run.p);
        int b=fn_801EC698(self->run.p);
        OverlayText(1,1,pathpos,"GRID %d: speed %6.2f(km/h) line %d-%d",self->kartId,a,b,s);
    }
}

/* 0x801E6E4C .. 0x801E6B0C: accessors */
extern "C" {
void fn_801E6E4C(char *self, int arg) {
    if (*(void **)(self + 0x78) != 0) {
        KartItem_DispatchEffectRenderByState(*(void **)(self + 0x14));
        KartDriver_RenderTimed(*(void **)(self + 0x10), 1, arg);
        KartItem_FlushPendingRender_v2(*(void **)(self + 0x14));
        KartItem_FlushRenderIfReady(*(void **)(self + 0x14));
        KartDriver_RenderTimed(*(void **)(self + 0x10), 2, arg);
        KartItem_FlushPendingRender(*(void **)(self + 0x14));
        TornadoEffect_SubmitRender(*(void **)(self + 0x14));
    }
}

void fn_801E6E20(char *self) {
    void *phys = *(void **)(self + 0x20);
    if (phys != 0) {
        fn_801EC9AC(phys);
    }
}

int fn_801E6E18(AIRenderView *obj) {
    return obj->f_7C;
}

int KartController_GetRenderObj(AIRenderView *obj) {
    return obj->f_10;
}

int fn_801E6DDC(char *self) {
    void *phys = *(void **)(self + 0x20);
    if (phys != 0) {
        return fn_801EC77C(phys);
    }
    return 0;
}

unsigned char fn_801E6DD4(AIFlagView *obj) {
    return obj->f_94;
}

unsigned int AI_GetItemType(const char *self) {
    void *holder = *(void *const *)(self + 0x24);
    return holder ? (unsigned int)ItemHolder_GetItemType(holder) : 0;
}

unsigned int AI_HasItem(int self) {
    void *holder = *(void **)(self + 0x24);
    if (holder) {
        return ItemHolder_HasItem(holder);
    }
    return 0;
}

void *fn_801E6D64(AIPositionView *obj) {
    return &obj->f_30;
}

double AI_GetYaw(int self) {
    void *ctx = *(void **)(self + 0x20);
    if (ctx) {
        return fn_801EC75C(ctx);
    }
    return lbl_806DA388;
}

float fn_801E6CFC(char *self) {
    void *phys = *(void **)(self + 0x20);
    if (phys != 0) {
        return fn_801EC754(phys);
    }
    return lbl_806DA388;
}

float fn_801E6CC8(char *self) {
    void *phys = *(void **)(self + 0x20);
    if (phys != 0) {
        return fn_801EC74C(phys);
    }
    return lbl_806DA388;
}

unsigned int AI_GetLapDifference(const char *self) {
    void *ctx = *(void *const *)(self + 0x20);
    return ctx ? fn_801EC6CC(ctx) : (unsigned int)-1;
}

void fn_801E6C68(char *self, int v) {
    void *phys = *(void **)(self + 0x20);
    if (phys != 0) {
        fn_801EC810(phys, v);
    }
}

void KartController_SetTargetSpeed(char *self, float a, float b) {
    *(float *)(self + 0x8C) = b;
    *(float *)(self + 0x90) = a;
}

void fn_801E6C54(char *self, unsigned char v) {
    *(unsigned char *)(self + 0x94) = v;
}

void fn_801E6C10(char *self, int enable) {
    *(int *)(self + 0x9C) = enable;
    if (enable != 0) {
        *(int *)(self + 0x98) = 120;
        *(int *)(self + 0xEC) = fn_801DD1B0(self);
    }
}

void AI_UseItem(AI_UseItemAgent *self, void *item) {
    if (self->slot != 0) {
        if (!PathFollower_IsItemLocked(self->path)) {
            self->slot->useItem(item);
        }
    }
}

void fn_801E6B64(char *self, float *pos) {
    void *phys;
    *(float *)(self + 0x30) = pos[0];
    *(float *)(self + 0x34) = pos[1];
    *(float *)(self + 0x38) = pos[2];
    phys = *(void **)(self + 0x20);
    if (phys != 0) {
        PhysicsState_SetPosition(phys, pos);
    }
}

void fn_801E6B38(char *self, float v) {
    void *phys = *(void **)(self + 0x20);
    if (phys != 0) {
        fn_801EC828(phys, v);
    }
}

void fn_801E6B0C(char *self, float v) {
    void *phys = *(void **)(self + 0x20);
    if (phys != 0) {
        fn_801EC820(phys, v);
    }
}

}

/* 0x801E68B4: an item hits this kart */
int clEnemyThink::ApplyIncomingItem(AIIncomingItem *incoming) {
    AIItemController *self = (AIItemController *)this;
    void *bus = self->driver->bus;
    int item = incoming->item;
    if (!ItemEffectBus_ArmTornadoAndQuery(bus, item)) return 0;
    if (self->cooldown > 0) return 0;
    if (item <= 0 || item >= 0x115) return 0;
    float y = incoming->velocity.y;
    float x = incoming->velocity.x;
    float z = incoming->velocity.z;
    Vec3c velocity;
    velocity.x = x;
    velocity.y = y;
    velocity.z = z;
    Vec3c direction = velocity;
    float length = (float)direction.x * (float)direction.x +
        (float)direction.y * (float)direction.y + (float)direction.z * (float)direction.z;
    ItemVectorLength(length);
    if (length <= lbl_806DA388) {
        direction.z = lbl_806DA388;
        direction.y = lbl_806DA388;
        direction.x = lbl_806DA388;
    } else {
        float scale = lbl_806DA390 / length;
        direction.x *= scale;
        direction.y *= scale;
        direction.z *= scale;
    }
    if (item == 0x77) {
        ItemVariants variants = *(const ItemVariants *)KartController_Update_rodata_803BD770;
        item = variants.items[ItemObject_GetByteAt0xEC(incoming, 0)];
    }
    self->cooldown = fn_801DB878(fn_801DB8F0(), item);
    switch (fn_801DB848(fn_801DB8F0(), item)) {
    case 1:
        ItemEffectBus_ApplyItemConfirm(bus, item);
        TornadoEffect_ApplyItemVisual_Compact(self->visual, item, 1);
        fn_801EC7F0(self->movement, 1);
        return 1;
    case 2:
        fn_801E9094(self->holder);
        break;
    }
    fn_801DF010(self->steering, item, incoming);
    fn_801DEAF4(self->follower, item);
    KartItemAudio_PlaySEByItemId(self->audio, item);
    return 1;
}

/* 0x801E66B4: pushed by another kart */
#pragma opt_common_subs off
int clEnemyThink::Collide(AICollisionDriver *other) {
    AICollisionController *self = (AICollisionController *)this;
    AICollisionStatus *status;
    float *m;
    float dx, dy, dz;
    float distance, strength;
    AICollisionDriver *drv;
    if (!other) return 0;
    status = other->status;
    drv = self->driver;
    if (HasFlag(drv->status->flags, 0x80) == 1) return 0;
    if (HasFlag(status->flags, 0x80) == 1) return 0;
    drv->status->target = other;
    m = KartDriver_GetKartRootMtx(other);
    dx = m[3] - self->x;
    dy = m[7] - self->y;
    dz = m[11] - self->z;
    distance = Length(dx * dx + dy * dy + dz * dz);
    dx /= distance; dy /= distance; dz /= distance;
    dx *= lbl_806DA3B0; dy *= lbl_806DA3B0; dz *= lbl_806DA3B0;
    strength = lbl_806DA38C * (lbl_806DA3B4 - distance);
    dx *= strength; dy *= strength; dz *= strength;
    self->x += dx; self->y += dy; self->z += dz;
    if (((status->flags & 0x20000000) != 0)) fn_801DF24C(self->effect, 2);
    return 1;
}
#pragma opt_common_subs reset

/* 0x801E6670, 0x801E65B8 */
int clEnemyThink::CancelItem() {
    char *self = (char *)this;
    int result = KartItem_CancelIfNotForced(*(void **)(self + 0x10));
    fn_801E9094(*(void **)(self + 0x24));
    return result;
}

unsigned int clEnemyThink::GrantItem(int itemId, unsigned char force) {
    int self = (int)this;
    if (itemId <= 0) {
        return 0;
    }
    if (force == 0 && ItemHolder_GetItemType(*(void **)(self + 0x24)) != 0) {
        return 0;
    }
    ItemHolder_SetItem(*(void **)(self + 0x24), itemId, 0);
    SoundObj_PlaySE(*(void **)(self + 0x18), 9);
    if (*(int *)(self + 0xC0) > 0) {
        ItemEffectBus_ApplyItemEventClear(*(void **)(*(int *)(self + 0x10) + 0x304), 0x1A);
        TornadoEffect_ApplyItemVisual_Primary(*(void **)(self + 0x14), 0x1A);
        *(int *)(self + 0xA8) = -1;
        *(int *)(self + 0xC0) = 0;
    }
    return 1;
}

/* 0x801E6594 */
extern "C" {
unsigned char fn_801E6594(void *p0) {
    return fn_801E9290(((AIItemSlotView *)p0)->f_24);
}
}

/* 0x801E5B50: item effect timers */
extern "C" void AI_UpdateItemEffects(AIItemController *self) {
    void *catalog;
    int category;
    void *bus;
    if (!self->holder) return;
    if (self->restoreTimer > 0) {
        --self->restoreTimer;
        if (self->restoreTimer <= 0) {
            self->restoreTimer = 0;
            if (self->restoreItem != 0) ItemHolder_SetItem(self->holder, self->restoreItem, 1);
            self->restoreItem = 0;
        }
    }
    bus = self->driver->bus;
    if (self->cooldown > 0) {
        --self->cooldown;
        ItemEffectBus_OrMask(bus, 0x80000000000000ULL);
    } else ItemEffectBus_ClearMask(bus, 0x80000000000000ULL);
    ItemHolder_Update(self->holder);
    bus = self->driver->bus;
    catalog = fn_801DB8F0();
    category = ItemHolder_GetEffectCategory(self->holder);
    if (self->category != category) {
        switch (fn_801DB800(fn_801DB8F0(), category)) {
        case 14:
            ResetEffects(self, category);
            self->timer52 = fn_801DB8A4(catalog, category);
            ItemEffectBus_ApplyItemConfirm(bus, 82);
            TornadoEffect_ApplyItemVisual_Compact(self->visual, 82, 1);
            break;
        case 15:
            ResetEffects(self, category);
            self->timer1B = fn_801DB8A4(catalog, category);
            ItemEffectBus_ApplyItemConfirm(bus, 27);
            TornadoEffect_ApplyItemVisual_Compact(self->visual, 27, 1);
            break;
        case 16:
            ResetEffects(self, category);
            self->timer23 = fn_801DB8A4(catalog, category);
            ItemEffectBus_ApplyItemConfirm(bus, 35);
            TornadoEffect_ApplyItemVisual_Compact(self->visual, 35, 1);
            break;
        case 17:
            ResetEffects(self, category);
            self->timer1D = fn_801DB8A4(catalog, category);
            ItemEffectBus_ApplyItemConfirm(bus, 29);
            TornadoEffect_ApplyItemVisual_Compact(self->visual, 29, 1);
            break;
        case 18:
            ResetEffects(self, category);
            self->timer1C = fn_801DB8A4(catalog, category);
            ItemEffectBus_ApplyItemConfirm(bus, 28);
            TornadoEffect_ApplyItemVisual_Compact(self->visual, 28, 1);
            break;
        case 19:
            ResetEffects(self, category);
            self->timer1A = fn_801DB8A4(catalog, category);
            ItemEffectBus_ApplyItemConfirm(bus, 26);
            TornadoEffect_ApplyItemVisual_Compact(self->visual, 26, 1);
            break;
        case 20:
            ResetEffects(self, category);
            self->timer22 = fn_801DB8A4(catalog, category);
            ItemEffectBus_ApplyItemConfirm(bus, 34);
            TornadoEffect_ApplyItemVisual_Compact(self->visual, 34, 1);
            break;
        case 21:
            ResetEffects(self, category);
            self->timer55 = fn_801DB8A4(catalog, category);
            ItemEffectBus_ApplyItemConfirm(bus, 85);
            TornadoEffect_ApplyItemVisual_Compact(self->visual, 85, 1);
            break;
        case 22:
            ResetEffects(self, category);
            self->timer55 = fn_801DB8A4(catalog, category);
            ItemEffectBus_ApplyItemConfirm(bus, 117);
            TornadoEffect_ApplyItemVisual_Compact(self->visual, 117, 1);
            break;
        case 23:
            ResetEffects(self, category);
            self->speedTimer = fn_801DB8A4(catalog, category);
            break;
        case 1:
            ResetEffects(self, -1);
            ItemEffectBus_ApplyItemConfirm(bus, 0x17);
            TornadoEffect_ApplyItemVisual_Compact(self->visual, 0x17, 1);
            fn_801EC7F0(self->movement, 1);
            break;
        case 24:
            fn_801DEF94(self->steering);
            self->category = category;
            ItemEffectBus_ApplyItemConfirm(bus, 0x26);
            TornadoEffect_ApplyItemVisual_Compact(self->visual, 0x26, 1);
            self->timer26 = 30;
            break;
        case 25:
            self->category = category;
            ItemEffectBus_ApplyItemConfirm(bus, 153);
            TornadoEffect_ApplyItemVisual_Compact(self->visual, 153, 1);
            self->timer99 = 600;
            break;
        case 26:
            self->category = category;
            ItemEffectBus_ApplyItemConfirm(bus, 154);
            TornadoEffect_ApplyItemVisual_Compact(self->visual, 154, 1);
            self->timer9A = 600;
            break;
        case 27:
            self->category = category;
            ItemEffectBus_ApplyItemConfirm(bus, 140);
            TornadoEffect_ApplyItemVisual_Compact(self->visual, 140, 1);
            self->timer8C = 300;
            break;
        case 28:
            self->category = category;
            ItemEffectBus_ApplyItemConfirm(bus, 155);
            TornadoEffect_ApplyItemVisual_Compact(self->visual, 155, 1);
            self->timer9B = 600;
            break;
        case 29:
            self->category = category;
            ItemEffectBus_ApplyItemConfirm(bus, 157);
            TornadoEffect_ApplyItemVisual_Compact(self->visual, 157, 1);
            self->timer9D = 600;
            break;
        }
    }
    if (self->timer52 > 0) {
        --self->timer52;
        if (self->timer52 <= 0) {
            ItemEffectBus_ApplyItemEventClear(bus, 82);
            TornadoEffect_ApplyItemVisual_Primary(self->visual, 82);
            self->category = -1;
        }
    }
    if (self->timer1B > 0) {
        --self->timer1B;
        if (self->timer1B <= 0) {
            ItemEffectBus_ApplyItemEventClear(bus, 27);
            TornadoEffect_ApplyItemVisual_Primary(self->visual, 27);
            self->category = -1;
        }
    }
    if (self->timer23 > 0) {
        --self->timer23;
        if (self->timer23 <= 0) {
            ItemEffectBus_ApplyItemEventClear(bus, 35);
            TornadoEffect_ApplyItemVisual_Primary(self->visual, 35);
            self->category = -1;
        }
    }
    if (self->timer1D > 0) {
        --self->timer1D;
        if (self->timer1D <= 0) {
            ItemEffectBus_ApplyItemEventClear(bus, 29);
            TornadoEffect_ApplyItemVisual_Primary(self->visual, 29);
            self->category = -1;
        }
    }
    if (self->timer1C > 0) {
        --self->timer1C;
        if (self->timer1C <= 0) {
            ItemEffectBus_ApplyItemEventClear(bus, 28);
            TornadoEffect_ApplyItemVisual_Primary(self->visual, 28);
            self->category = -1;
        }
    }
    if (self->timer1A > 0) {
        --self->timer1A;
        if (self->timer1A <= 0) {
            ItemEffectBus_ApplyItemEventClear(bus, 26);
            TornadoEffect_ApplyItemVisual_Primary(self->visual, 26);
            self->category = -1;
        }
    }
    if (self->timer22 > 0) {
        --self->timer22;
        if (self->timer22 <= 0) {
            ItemEffectBus_ApplyItemEventClear(bus, 34);
            TornadoEffect_ApplyItemVisual_Primary(self->visual, 34);
            self->category = -1;
        }
    }
    if (self->timer55 > 0) {
        --self->timer55;
        if (self->timer55 <= 0) {
            ItemEffectBus_ApplyItemEventClear(bus, 85);
            TornadoEffect_ApplyItemVisual_Primary(self->visual, 85);
            self->category = -1;
        }
    }
    if (self->timer75 > 0) {
        --self->timer75;
        if (self->timer75 <= 0) {
            ItemEffectBus_ApplyItemEventClear(bus, 117);
            TornadoEffect_ApplyItemVisual_Primary(self->visual, 117);
            self->category = -1;
        }
    }
    if (self->speedTimer > 0) {
        --self->speedTimer;
        if (self->speedTimer > 0) self->speed = lbl_806DA398;
        else {
            self->speed = lbl_806DA390;
            self->category = -1;
        }
        fn_801EC7E8(self->movement, self->speed);
    }
    if (self->timer26 > 0) {
        --self->timer26;
        if (self->timer26 <= 0) {
            ItemEffectBus_ApplyItemEventClear(bus, 38);
            TornadoEffect_ApplyItemVisual_Primary(self->visual, 38);
            self->category = -1;
        }
    }
    if (self->timer99 > 0) {
        --self->timer99;
        if (self->timer99 <= 0) {
            ItemEffectBus_ApplyItemEventClear(bus, 153);
            TornadoEffect_ApplyItemVisual_Primary(self->visual, 153);
            self->category = -1;
        }
    }
    if (self->timer9A > 0) {
        --self->timer9A;
        if (self->timer9A <= 0) {
            ItemEffectBus_ApplyItemEventClear(bus, 154);
            TornadoEffect_ApplyItemVisual_Primary(self->visual, 154);
            self->category = -1;
        }
    }
    if (self->timer8C > 0) {
        --self->timer8C;
        if (self->timer8C <= 0) {
            ItemEffectBus_ApplyItemEventClear(bus, 140);
            TornadoEffect_ApplyItemVisual_Primary(self->visual, 140);
            self->category = -1;
        }
    }
    if (self->timer9B > 0) {
        --self->timer9B;
        if (self->timer9B <= 0) {
            ItemEffectBus_ApplyItemEventClear(bus, 155);
            TornadoEffect_ApplyItemVisual_Primary(self->visual, 155);
            self->category = -1;
        }
    }
    if (self->timer9D > 0) {
        --self->timer9D;
        if (self->timer9D <= 0) {
            ItemEffectBus_ApplyItemEventClear(bus, 157);
            TornadoEffect_ApplyItemVisual_Primary(self->visual, 157);
            self->category = -1;
        }
    }
}

/* 0x801E5A84: the key function; the class data come out here */
int clEnemyThink::Respond(float *a, float *b, float *c) {
    char *self = (char *)this;
    int item;

    *a = lbl_806DA388;
    *b = lbl_806DA388;
    *c = lbl_806DA388;
    if (*(unsigned char *)(*(char **)(self + 0x10) + 0x2B8) == 1) {
        return 0;
    }
    if (*(void **)(self + 0x24) == 0) {
        return 0;
    }
    if (PathFollower_IsItemLocked(*(void **)(self + 0x2C))) {
        return 0;
    }
    item = *(int *)(self + 0xA8);
    if (item == 0x9B) {
        return 0;
    }
    if (item == 0x8C) {
        return 0;
    }
    if (item == 0x9A) {
        return 0;
    }
    if (item == 0x9D) {
        return 0;
    }
    *(unsigned char *)(self + 0x94) = 1;
    return 1;
}
