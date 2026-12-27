/* clEnemyThink: the controller of one computer kart (0x801E5A84..0x801E8CB8).
 *
 * One TU (GC/2.6, -inline deferred, -sym on). It used to be 37 units cut out of it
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
#include "game/ItemTracker.h"
#include "game/KartItem.h"
#include "game/Terrain.h"
#include "game/GameIds.h"
#include "game/types/KartTuningEntry.h"
#include "game/types/Vec3c.h"
#include "game/types/clEnemyItemDegu.h"

#include "game/types/operator_new.h"

#include "game/clGame.h"
extern "C" {
#include "game/Mtx4x4_TransposeTo4x3.h"
}

/* ---- the object's parts -------------------------------------------------- */

#include "game/types/clEnemyThink.h"

/* ==== declarations ==================================================== */


extern "C" {
#include "game/EnemyItemTable.h"
void AI_UpdateItemEffects(class clEnemyThink *self);
}

static inline void ResetEffects(clEnemyThink *self, int category) {
    self->highBeamTimer = 0;
    self->nurunuruTimer = 0;
    self->heavyTimer = 0;
    self->kyuusyuuTimer = 0;
    self->shieldTimer = 0;
    self->speedTimer = 0;
    self->toumeiTimer = 0;
    self->rakugakiTimer = 0;
    self->hanakusoTimer = 0;
    self->hansyaShieldTimer = 0;
    self->category = category;
}

extern "C" {
#include "game/KartAudioChannel.h"

}
#include "game/ItemEffectBusPrivate.h"
static inline unsigned char HasFlag(unsigned long long flags, unsigned long long mask) {
    if ((flags & mask) == 0) {
        return 0;
    }
    return 1;
}
static inline float Length(float value) {
    volatile float result;
    if (value > 0.0f) {
        double estimate = __frsqrte(value);
        estimate = 0.5 * estimate * (3.0 - value * (estimate * estimate));
        estimate = 0.5 * estimate * (3.0 - value * (estimate * estimate));
        estimate = 0.5 * estimate * (3.0 - value * (estimate * estimate));
        result = value * estimate;
        return result;
    }
    return value;
}
/* Matches with common-subexpression elimination off: the driver pointer is
 * kept in a local while its status pointer is re-read for the store. */
struct ItemVariants { int items[3]; };
static inline void ItemVectorLength(float &value) {
    volatile float result;
    if (value > 0.0f) {
        double estimate = __frsqrte(value);
        estimate = 0.5 * estimate * (3.0 - value * (estimate * estimate));
        estimate = 0.5 * estimate * (3.0 - value * (estimate * estimate));
        estimate = 0.5 * estimate * (3.0 - value * (estimate * estimate));
        result = value * estimate;
        value = result;
    }
}
extern "C" const int kEnemyItemVariants[3];

#include "game/clEnemyRunInterface.h"
extern "C" {
#include "game/KartItemRender.h"

}
struct KCMatrix {
    float m[4][4];
    KCMatrix() {
        m[3][3]=m[2][2]=m[1][1]=m[0][0]=0.0f;
        m[1][3]=m[1][2]=m[1][0]=m[0][3]=m[0][2]=m[0][1]=0.0f;
        m[3][2]=m[3][1]=m[3][0]=m[2][3]=m[2][1]=m[2][0]=0.0f;
        m[0][0]=m[1][1]=m[2][2]=m[3][3]=1.0f;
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
    /* The product by plain indexing. The cursor form above is for the first
     * and the last product of KartController_Update, which take the first
     * row from the caller's pointer. */
    KCMatrix &operator*=(const KCMatrix &b) {
        float out[16];
        float *output=out;
        const float *right=&b.m[0][0];
        int n=0;
        for (int i=0; i<4; ++i) {
            for (int j=0; j<4; ++j) {
                float v=m[i][0]*right[j];
                v+=m[i][1]*right[4+j];
                v+=m[i][2]*right[8+j];
                v+=m[i][3]*right[12+j];
                output[n+j]=v;
            }
            n+=4;
        }
        for (int i=0; i<16; ++i) (&m[0][0])[i]=out[i];
        return *this;
    }
};
extern "C" {
extern class clShadowManager *g_shadowAreaMgr;
#include "game/WarpDashMgr.h"
#include "game/clEnemyRunInterface.h"
#include "game/types/mtx_fns.h"
#include "game/TornadoEffect.h"
#include "game/ShadowAreaMgr.h"
#include "game/Profiler.h"
}
extern "C" {
#include "game/ThinkBoxCreate.h"
#include "game/PathManager.h"
#include "game/types/PathManager.h"
#include "game/clGame.h"
#include "game/Debug.h"
#include "game/clEnemyParam.h"
}
extern "C" {
void KartController_Update(clEnemyThink *self);
}

#define SCOPEDTIMER_DIVISOR 1000000.0f
#include "game/types/ScopedTimer.h"

/* ==== definitions, last first ============================================
 * The TU is built with -inline deferred, which generates the functions in the
 * reverse of their source order; so they are written here from the end of
 * the TU (0x801E8C7C) back to its start (0x801E5A84). */

/* 0x801E8C7C: __sinit_clEnemyThink_cpp. Nothing in the game reads these. */
static inline float Tuned(float v) { return v; }
#include "game/DegToRad.h"
extern "C" {
float clEnemyThink_bss_806D1910 = Tuned(1000000.0f);
float clEnemyThink_bss_806D1914 = DegToRad(6.5f);
}

/* 0x801E83C8, 0x801E81D8. Under -sym on the weak ~clEnemyItemInterface and
 * the AIOwn destructors are their headers' .text, after this file's
 * (rtti_classes.md, "clEnemyThink"). */
clEnemyThink::clEnemyThink(int chara, int id, int character, int slot)
    : clItemBoxResponder(&position.x), clHitReaction() {
    driver.p = 0;
    tornado.p = 0;
    audio.p = 0;
    extra.p = 0;
    run.p = 0;
    item.p = 0;
    steering.p = 0;
    aux.p = 0;
    driver.reset(new KartDriver(6, chara, matrix, id, 0, 0));
    tornado.reset(new TornadoEffect(0, driver.p, 0.0f, 0.0f, chara, 0, 0.0f));
    audio.reset(new KartAudioChannel(chara, 0, 1, id, matrix));
    extra.reset(new CollisionObject(1, id));
    run.reset(0);
    item.reset(0);
    steering.reset(new SteerMgr(driver.p, tornado.p));
    aux.reset(new DriveBehavior(driver.p, tornado.p));
    path = g_pathSystem;
    pathId = -1;
    kartId = id;
    characterId = character % 10;
    this->slot = slot;
    maxSpeed = 0.0f;
    minSpeed = 0.0f;
    itemBoxHit = 0;
    restoreTimer = 0;
    restoreItem = 0;
    cooldown = 0;
    shieldTimer = 0;
    highBeamTimer = 0;
    speedTimer = 0;
    fa4 = 1.0f;
    nurunuruTimer = 0;
    heavyTimer = 0;
    kyuusyuuTimer = 0;
    toumeiTimer = 0;
    specialCoinTimer = 0;
    starTimer = 0;
    magnetTimer = 0;
    uniboTimer = 0;
    bananaTrainTimer = 0;
    pumpTimer = 0;
    category = -1;
    itemTimer = 0;
    hitTimer = 0;
    GetStartPosition(kartId, &position.x, &position.y, &position.z);
    float m[16];
    int i;
    float *cursor = m;
    for (i = 0; i < 16; ++i) {
        *cursor++ = 0.0f;
    }
    m[0] = m[5] = m[10] = m[15] = 1.0f;
    float y, z, x;
    z = position.z;
    y = position.y;
    x = position.x;
    m[12] = x;
    m[13] = y;
    m[14] = z;
    Mtx4x4_TransposeTo4x3(m, matrix);
    driver.p->hitReaction = this;
    if (path) {
        pathId = path->RegisterCarObject(&position.x, &position.y, &position.z, 0, driver.p, -1);
        if (pathId == -1) {
            DebugPrintf("clEnemyThink : entry error.\n");
        }
    }
    KartItem_SetParticipantIndex(driver.p, pathId);
    int round = g_roundIndex;
    int cup = g_cupId;
    KartTuningEntry *tuning = GetKartTuningEntry(GetEnemyParam(), cup, round, id);
    if (tuning->runType % 2 == 1) {
        run.reset(new clEnemyRunType2(driver.p, tornado.p, kartId, pathId, characterId));
    } else {
        run.reset(new clEnemyRunType1(driver.p, tornado.p, kartId, pathId, characterId));
    }
    if (IsTimerModeEnabled() == 1) {
        item.reset(new clEnemyItemDegu(driver.p, tornado.p, kartId, characterId));
    }
}

clEnemyThink::~clEnemyThink() {
    if (path && pathId != -1) {
        Path_ResetCursorForKart(path, pathId);
    }
}

/* 0x801E8140: per-frame update with a profiler slot */
extern "C" void KartController_TimedUpdate(clEnemyThink *self) {
    ScopedTimer timer(0x27);
    KartController_Update(self);
}

/* 0x801E6ED4: per-frame update */
extern "C" {
// Shared AI tuning curves, followed by kart bounds and attachment offsets.
#include "game/speed_curves.h"
#include "game/ItemEffectBus.h"
#include "game/TornadoEffect.h"
#include "game/types/clNormal3D.h"
static const Vec sKartBounds = {9.6f, 9.6f, 12.0f};
static const Vec sKartCorners[4] = {
    {7.2000003f, 0.0f, 9.6f},
    {-7.2000003f, 0.0f, 9.6f},
    {7.2000003f, 0.0f, -9.6f},
    {-7.2000003f, 0.0f, -9.6f},
};
static const Vec sKartCentreOffset = {0.0f, 4.8f, 2.4f};
static const Vec sKartAttachOffset = {0.0f, 12.0f, 0.0f};
extern const int kEnemyItemVariants[3] = {73,43,62};
}

static inline void TransformOffset(const KCMatrix *matrix, Vec *offset) {
    float mtx[3][4];
    Mtx4x4_TransposeTo4x3(matrix, mtx);
    PSMTXMultVec(mtx, offset, offset);
}
/* The point (x, y, z) times the row-vector matrix, written out through a
 * cursor (docs/thread_tips.md, "A cursor that is advanced by hand"). */
static inline void TransformPoint(const KCMatrix &mat, float x, float y, float z, Vec &out) {
    float *dst = &out.x;
    *dst++ = mat.m[3][0] + (z * mat.m[2][0] + (mat.m[0][0] * x + y * mat.m[1][0]));
    *dst++ = mat.m[3][1] + (z * mat.m[2][1] + (mat.m[0][1] * x + y * mat.m[1][1]));
    *dst++ = mat.m[3][2] + (z * mat.m[2][2] + (x * mat.m[0][2] + y * mat.m[1][2]));
}

static TornadoEffect *UpdateTerrainColors(clEnemyThink *self, const KCMatrix &mat);
static void HalfStep(clEnemyThink *self, Vec &velocity);
extern "C" void KartController_Update(clEnemyThink *self) {
    if (!self->path) {
        return;
    }
    self->previous.x = self->position.x;
    self->previous.y = self->position.y;
    self->previous.z = self->position.z;
    if (self->steering.p->IsBlocking()) {
        self->run.p->SetAccel(0);
    } else {
        self->run.p->SetAccel(1);
    }
    if (self->steering.p->IsDone()) {
        self->run.p->SetBrake(0);
    } else {
        self->run.p->SetBrake(1);
    }
    DriveBehavior *aux = self->aux.p;
    float steeringScale = self->steering.p->GetScale();
    float auxScale = aux->GetSpeedFactor();
    float scale = auxScale * steeringScale;
    if (scale < 1.0f) {
        self->run.p->SetSpeedImmediate(self->minSpeed * scale, self->maxSpeed * scale);
    } else {
        self->run.p->AccelInterpolate(self->minSpeed * scale, self->maxSpeed * scale);
    }
    clEnemyRunInterface *physics = self->run.p;
    physics->SetYawBias(self->aux.p->GetSpeedScale());
    physics = self->run.p;
    physics->SetTurnStep(self->aux.p->GetAcceleration());
    unsigned char grounded = 0;
    if (self->steering.p->GetState() == 0 && !self->aux.p->GetWpType9Flag()) {
        grounded = 1;
    }
    self->run.p->SetGrounded(grounded);
    self->run.p->SetWarped(0);
    WarpDashMgr *warp = WarpDashMgr_GetInstance(0);
    int zone = WarpZone_FindContaining(warp, self->position.x, self->position.y, self->position.z);
    if ((zone != -1 && g_cupId == CUP_YI) || zone == self->driver.p->lapSegment) {
        AIPosition exit;
        float angle;
        WarpZone_CalcExitPosition(warp, zone, &exit.x, &exit.y, &exit.z, &angle, self->position.x, self->position.y,
                                  self->position.z);
        self->run.p->SetPosition(&exit.x);
        self->run.p->AddYaw(angle);
        PhysicsState_RenewLine(self->run.p);
        RenderObj_ToggleLapSegment(self->driver.p, -1);
        self->run.p->SetWarped(1);
    }
    KartPhysics_UpdateSmoothing(self->run.p);
    physics = self->run.p;
    physics->AddPush(self->steering.p->GetPush());
    SteerMgr *steering = self->steering.p;
    steering->SetHold(self->run.p->IsColliding());
    self->steering.p->Update();
    self->aux.p->Update();
    if (self->aux.p->ShouldSpin()) {
        self->run.p->StartSpin();
    }
    ItemEffectBus *bus = self->driver.p->itemBus;
    ItemEffectBus_SnapshotAndFullReset(bus);
    self->Collide((KartDriver *)self->run.p->GetCollisionKartIdx());
    KCMatrix mat;
    KCMatrix *world = &mat;
    const float *baseRow = world->m[0];
    {
        KCMatrix *rhs = (KCMatrix *)self->steering->GetRotMatrix();
        const float *row = world->m[0];
        world->multiply<const float *&>(*rhs, row);
    }
    *world *= *(KCMatrix *)self->aux->GetMatrix();
    *world *= *PhysicsState_GetOrientMatrixPtr(self->run.get());
    AIPosition *pos = PhysicsState_GetPositionPtr(self->run.p);
    self->position.x = pos->x;
    self->position.y = pos->y;
    self->position.z = pos->z;
    mat.setTranslation(self->position);
    world->multiply<const float *&>(*(KCMatrix *)self->steering->GetTransMatrix(), baseRow);
    KCMatrix scaled;
    for (int i = 0; i < 3; ++i) {
        scaled.m[i][i] = 1.2f;
    }
    scaled.multiply<const float *>(mat, scaled.m[0]);
    mat = scaled;
    Vec rotation, bounds, center, velocity;
    HalfStep(self, velocity);
    PSMTXMultVec((const float(*)[4])KartDriver_GetKartRootMtx(self->driver.p), &sKartCentreOffset, &center);
    PSVECAdd(&center, &velocity, &center);
    bounds = sKartBounds;
    PSVECScale(&bounds, &bounds, self->fa4);
    float z = KartDriver_GetJObjRootIfReady(self->driver.p)->GetJObjRotationZ();
    float heading = self->run.p->GetHeading();
    rotation.x = KartDriver_GetJObjRootIfReady(self->driver.p)->GetJObjRotationX();
    rotation.y = heading;
    rotation.z = z;
    self->extra.p->SetPosAndBounds(&center, &rotation, bounds.x, bounds.y, bounds.z);
    self->run.p->SetCollidedObject(self->extra.p);
    Mtx4x4_TransposeTo4x3(&mat, self->matrix);
    float speed = self->run.p->GetSpeed();
    float angular = self->run.p->GetAngularVelocity();
    RenderObj_ItemStateMachine_Timed(self->driver.p, 0, angular, speed);
    Vec offset;
    TornadoEffect *tornado = UpdateTerrainColors(self, mat);
    const Vec *offsetData = &sKartAttachOffset;
    offset.x = offsetData->x;
    offset.y = offsetData->y;
    offset.z = offsetData->z;
    TransformOffset(&mat, &offset);
    TornadoEffect_SetMatrixRow0_5c(tornado, offset.x, offset.y, offset.z);
    TornadoEffect_SetModelMatrix(tornado, &mat.m[0][0]);
    TornadoEffect_Tick(self->tornado.p, 6);
    if (ShadowAreaMgr_QueryPoint(g_shadowAreaMgr, mat.m[3][0], mat.m[3][1], mat.m[3][2]) == 1) {
        TornadoEffect_TriggerShadowArea(self->tornado.p);
    }
    AI_UpdateItemEffects(self);
    ItemEffectBus_TickTornadoCooldown(bus);
    if (EnemyParam_IsDebugTextOn(GetEnemyParam())) {
        int row = self->kartId + 0x14;
        float s = self->run.p->GetSpeed() / 1000.0f / 10.0f;
        int a = self->run.p->GetPath();
        int b = self->run.p->GetWaypointIndex();
        OverlayText(1, 1, row, "GRID %d: speed %6.2f(km/h) line %d-%d", self->kartId, a, b, s);
    }
}

/* 0x801E6E4C .. 0x801E6B0C: accessors */
extern "C" {
void AI_Render(clEnemyThink *self, int arg) {
    if (self->path != 0) {
        KartItem_DispatchEffectRenderByState(self->tornado.p);
        KartDriver_RenderTimed(self->driver.p, 1, arg);
        KartItem_EndRenderOverride(self->tornado.p);
        KartItem_FlushRenderIfReady(self->tornado.p);
        KartDriver_RenderTimed(self->driver.p, 2, arg);
        KartItem_FlushPendingRender(self->tornado.p);
        TornadoEffect_SubmitRender(self->tornado.p);
    }
}

/* Rolls a run-chance entry for the kart (EnemyRunChance_Pick) on its run part. */
void AI_PickRunChance(clEnemyThink *self) {
    clEnemyRunInterface *phys = self->run.p;
    if (phys != 0) {
        phys->PickRunChance();
    }
}

int AI_GetPathId(clEnemyThink *self) { return self->pathId; }

int KartController_GetRenderObj(clEnemyThink *self) { return (int)self->driver.p; }

int AI_GetCollidedObject(clEnemyThink *self) {
    clEnemyRunInterface *phys = self->run.p;
    if (phys != 0) {
        return phys->GetCollidedObject();
    }
    return 0;
}

unsigned char AI_HasItemBoxHit(clEnemyThink *self) { return self->itemBoxHit; }

unsigned int AI_GetItemType(const clEnemyThink *self) {
    clEnemyItemDegu *holder = (clEnemyItemDegu *)self->item.p;
    return holder ? (unsigned int)holder->GetItemType() : 0;
}

unsigned int AI_HasItem(clEnemyThink *self) {
    clEnemyItemDegu *holder = (clEnemyItemDegu *)self->item.p;
    if (holder) {
        return holder->HasItem();
    }
    return 0;
}

void *AI_GetPosition(clEnemyThink *self) { return &self->position; }

float AI_GetYaw(clEnemyThink *self) {
    clEnemyRunInterface *ctx = self->run.p;
    if (ctx) {
        return ctx->GetYaw();
    }
    return 0.0f;
}

float AI_GetYawF(clEnemyThink *self) {
    clEnemyRunInterface *phys = self->run.p;
    if (phys != 0) {
        return phys->GetYawF();
    }
    return 0.0f;
}

float AI_GetMatrixYaw(clEnemyThink *self) {
    clEnemyRunInterface *phys = self->run.p;
    if (phys != 0) {
        return phys->GetMatrixYaw();
    }
    return 0.0f;
}

unsigned int AI_GetLapDifference(const clEnemyThink *self) {
    clEnemyRunInterface *ctx = self->run.p;
    return ctx ? EnemyRun_GetWaypointIndex(ctx) : (unsigned int)-1;
}

void AI_SetAvoidance(clEnemyThink *self, unsigned char v) {
    clEnemyRunInterface *phys = self->run.p;
    if (phys != 0) {
        phys->SetAvoidance(v);
    }
}

void KartController_SetTargetSpeed(clEnemyThink *self, float min, float max) {
    self->maxSpeed = max;
    self->minSpeed = min;
}

void AI_SetItemBoxHit(clEnemyThink *self, unsigned char v) { self->itemBoxHit = v; }

void AI_SetItemRestore(clEnemyThink *self, int enable) {
    self->restoreItem = enable;
    if (enable != 0) {
        self->restoreTimer = 120;
        self->itemTimer = EnemyParam_RollRandRange(self);
    }
}

void AI_UseItem(clEnemyThink *self, void *item) {
    if (self->item.p != 0) {
        if (!self->aux.p->IsItemLocked()) {
            self->item.p->SetTarget((unsigned int)item);
        }
    }
}

void AI_SetPosition(clEnemyThink *self, float *pos) {
    clEnemyRunInterface *phys;
    self->position.x = pos[0];
    self->position.y = pos[1];
    self->position.z = pos[2];
    phys = self->run.p;
    if (phys != 0) {
        phys->SetPosition(pos);
    }
}

void AI_SetYaw(clEnemyThink *self, float v) {
    clEnemyRunInterface *phys = self->run.p;
    if (phys != 0) {
        phys->SetYaw(v);
    }
}

void AI_SetMatrixYaw(clEnemyThink *self, float v) {
    clEnemyRunInterface *phys = self->run.p;
    if (phys != 0) {
        phys->SetMatrixYaw(v);
    }
}
}

/* 0x801E68B4: an item hits this kart */
unsigned char clEnemyThink::ApplyIncomingItem(ItemObject *itemObj, int id) {
    ItemEffectBus *bus = driver.p->itemBus;
    int item = itemObj->kind;
    if (!ItemEffectBus_ArmTornadoAndQuery(bus, item)) {
        return 0;
    }
    if (cooldown > 0) {
        return 0;
    }
    if (item <= 0 || item >= 0x115) {
        return 0;
    }
    float y = itemObj->velocity.y;
    float x = itemObj->velocity.x;
    float z = itemObj->velocity.z;
    Vec3c velocity;
    velocity.x = x;
    velocity.y = y;
    velocity.z = z;
    Vec3c direction(velocity.x, velocity.y, velocity.z);
    float length = (float)direction.x * (float)direction.x + (float)direction.y * (float)direction.y +
                   (float)direction.z * (float)direction.z;
    ItemVectorLength(length);
    if (length <= 0.0f) {
        direction.z = 0.0f;
        direction.y = 0.0f;
        direction.x = 0.0f;
    } else {
        float scale = 1.0f / length;
        direction.x *= scale;
        direction.y *= scale;
        direction.z *= scale;
    }
    if (item == ITEM_NAZO_NO_TAMAGO) {
        ItemVariants variants = *(const ItemVariants *)kEnemyItemVariants;
        item = variants.items[ItemObject_GetWorkByte(itemObj, 0)];
    }
    cooldown = EnemyItemTable_GetCooldown(EnemyItemTable_Get(), item);
    switch (EnemyItemTable_GetReaction(EnemyItemTable_Get(), item)) {
    case 1:
        ItemEffectBus_ApplyItemConfirm(bus, item);
        TornadoEffect_ApplyItemVisual_Compact(tornado.p, item, 1);
        run.p->SetItemHitMode(1);
        return 1;
    case 2:
        ((clEnemyItemDegu *)this->item.p)->Cancel();
        break;
    }
    steering.p->ApplyItemHit(item, itemObj);
    aux.p->QueueItemReaction(item);
    KartItemAudio_PlaySEByItemId(audio.p, item);
    return 1;
}

/* 0x801E66B4: pushed by another kart */
/* The kart this controller drives, and a kart's item bus. Collide reaches
 * the bus through both, twice: the compiler then shares the driver pointer
 * but reads the bus again for `nextTarget = other` (`lwz r5, 0x304(r7)`), as
 * the target does. With the two reads written out (`driver.p->itemBus`, with
 * or without a local) the bus pointer is shared as well, one instruction
 * short; that form was held by `#pragma opt_common_subs off` until 12-24. */
static inline KartDriver *ThinkDriver(clEnemyThink *think) { return (KartDriver *)think->driver.p; }
static inline ItemEffectBus *DriverItemBus(KartDriver *kart) { return kart->itemBus; }

unsigned char clEnemyThink::Collide(KartDriver *otherKart) {
    KartDriver *other = otherKart;
    ItemEffectBus *status;
    float *m;
    float dx, dy, dz;
    float distance, strength;
    if (!other) {
        return 0;
    }
    status = other->itemBus;
    if (HasFlag(DriverItemBus(ThinkDriver(this))->mask, 0x80) == 1) {
        return 0;
    }
    if (HasFlag(status->mask, 0x80) == 1) {
        return 0;
    }
    DriverItemBus(ThinkDriver(this))->nextTarget = other;
    m = KartDriver_GetKartRootMtx(other);
    dx = m[3] - position.x;
    dy = m[7] - position.y;
    dz = m[11] - position.z;
    distance = Length(dx * dx + dy * dy + dz * dz);
    dx /= distance;
    dy /= distance;
    dz /= distance;
    dx *= -1.0f;
    dy *= -1.0f;
    dz *= -1.0f;
    strength = 0.5f * (16.0f - distance);
    dx *= strength;
    dy *= strength;
    dz *= strength;
    position.x += dx;
    position.y += dy;
    position.z += dz;
    if (((status->mask & 0x20000000) != 0)) {
        steering.p->ForcePosture(2);
    }
    return 1;
}

/* 0x801E6670, 0x801E65B8 */
/* Start an item effect for `duration` frames: confirm it on the item bus
 * and show it on the tornado visuals. */
static inline void EffectTimer_Start(clEnemyThink *self, ItemEffectBus *bus, int &timer, int duration, int id) {
    timer = duration;
    ItemEffectBus_ApplyItemConfirm(bus, id);
    TornadoEffect_ApplyItemVisual_Compact(self->tornado.p, id, 1);
}

/* Count an item effect's timer down; when it runs out, clear the effect
 * from the item bus and the tornado visuals. Each timer is named after its
 * item event id (highBeamTimer for 0x52). */
static inline void EffectTimer_Expire(clEnemyThink *self, ItemEffectBus *bus, int &timer, int id) {
    if (timer > 0) {
        --timer;
        if (timer <= 0) {
            ItemEffectBus_ApplyItemEventClear(bus, id);
            TornadoEffect_ApplyItemVisual_Primary(self->tornado.p, id);
            self->category = -1;
        }
    }
}

int clEnemyThink::CancelItem() {
    int result = KartItem_CancelIfNotForced(driver.p);
    ((clEnemyItemDegu *)item.p)->Cancel();
    return result;
}

unsigned char clEnemyThink::GrantItem(int itemId, unsigned char force) {
    if (itemId <= 0) {
        return 0;
    }
    if (force == 0 && ((clEnemyItemDegu *)item.p)->GetItemType() != 0) {
        return 0;
    }
    ((clEnemyItemDegu *)item.p)->SetItem(itemId, 0);
    SoundObj_PlaySE(audio.p, 9);
    if (kyuusyuuTimer > 0) {
        ItemEffectBus_ApplyItemEventClear(driver.p->itemBus, ITEM_KYUUSYUU_KINOKO);
        TornadoEffect_ApplyItemVisual_Primary(tornado.p, ITEM_KYUUSYUU_KINOKO);
        category = -1;
        kyuusyuuTimer = 0;
    }
    return 1;
}

/* 0x801E6594 */
extern "C" {
unsigned char AI_IsItemIdle(clEnemyThink *self) { return ((clEnemyItemDegu *)self->item.p)->IsIdle(); }
}

/* 0x801E5B50: item effect timers */
extern "C" void AI_UpdateItemEffects(clEnemyThink *self) {
    EnemyItemTable *catalog;
    int category;
    ItemEffectBus *bus;
    if (!self->item.p) {
        return;
    }
    if (self->restoreTimer > 0) {
        --self->restoreTimer;
        if (self->restoreTimer <= 0) {
            self->restoreTimer = 0;
            if (self->restoreItem != 0) {
                ((clEnemyItemDegu *)self->item.p)->SetItem(self->restoreItem, 1);
            }
            self->restoreItem = 0;
        }
    }
    bus = self->driver.p->itemBus;
    if (self->cooldown > 0) {
        --self->cooldown;
        ItemEffectBus_OrMask(bus, 0x80000000000000ULL);
    } else {
        ItemEffectBus_ClearMask(bus, 0x80000000000000ULL);
    }
    ((clEnemyItemDegu *)self->item.p)->Tick();
    bus = self->driver.p->itemBus;
    catalog = EnemyItemTable_Get();
    category = ((clEnemyItemDegu *)self->item.p)->GetEffectCategory();
    if (self->category != category) {
        switch (EnemyItemTable_GetEffectKind(EnemyItemTable_Get(), category)) {
        case 14:
            ResetEffects(self, category);
            EffectTimer_Start(self, bus, self->highBeamTimer, EnemyItemTable_GetDuration(catalog, category),
                              ITEM_HIGH_BEAM);
            break;
        case 15:
            ResetEffects(self, category);
            EffectTimer_Start(self, bus, self->nurunuruTimer, EnemyItemTable_GetDuration(catalog, category),
                              ITEM_NURUNURU_KINOKO);
            break;
        case 16:
            ResetEffects(self, category);
            EffectTimer_Start(self, bus, self->hansyaShieldTimer, EnemyItemTable_GetDuration(catalog, category),
                              ITEM_HANSYA_SHIELD);
            break;
        case 17:
            ResetEffects(self, category);
            EffectTimer_Start(self, bus, self->heavyTimer, EnemyItemTable_GetDuration(catalog, category),
                              ITEM_HEAVY_KINOKO);
            break;
        case 18:
            ResetEffects(self, category);
            EffectTimer_Start(self, bus, self->toumeiTimer, EnemyItemTable_GetDuration(catalog, category),
                              ITEM_TOUMEI_KINOKO);
            break;
        case 19:
            ResetEffects(self, category);
            EffectTimer_Start(self, bus, self->kyuusyuuTimer, EnemyItemTable_GetDuration(catalog, category),
                              ITEM_KYUUSYUU_KINOKO);
            break;
        case 20:
            ResetEffects(self, category);
            EffectTimer_Start(self, bus, self->shieldTimer, EnemyItemTable_GetDuration(catalog, category), ITEM_SHIELD);
            break;
        case 21:
            ResetEffects(self, category);
            EffectTimer_Start(self, bus, self->rakugakiTimer, EnemyItemTable_GetDuration(catalog, category),
                              ITEM_RAKUGAKI_PEN);
            break;
        case 22:
            ResetEffects(self, category);
            /* The pen's timer, as in the target: hanakusoTimer is never started. */
            EffectTimer_Start(self, bus, self->rakugakiTimer, EnemyItemTable_GetDuration(catalog, category),
                              ITEM_HANAKUSO_BAKUDAN);
            break;
        case 23:
            ResetEffects(self, category);
            self->speedTimer = EnemyItemTable_GetDuration(catalog, category);
            break;
        case 1:
            ResetEffects(self, -1);
            ItemEffectBus_ApplyItemConfirm(bus, ITEM_DASH_KINOKO);
            TornadoEffect_ApplyItemVisual_Compact(self->tornado.p, ITEM_DASH_KINOKO, 1);
            self->run.p->SetItemHitMode(1);
            break;
        case 24:
            self->steering.p->ClearItem();
            self->category = category;
            ItemEffectBus_ApplyItemConfirm(bus, ITEM_SPECIAL_COIN_M);
            TornadoEffect_ApplyItemVisual_Compact(self->tornado.p, ITEM_SPECIAL_COIN_M, 1);
            self->specialCoinTimer = 30;
            break;
        case 25:
            self->category = category;
            ItemEffectBus_ApplyItemConfirm(bus, ITEM_SUPER_STAR);
            TornadoEffect_ApplyItemVisual_Compact(self->tornado.p, ITEM_SUPER_STAR, 1);
            self->starTimer = 600;
            break;
        case 26:
            self->category = category;
            ItemEffectBus_ApplyItemConfirm(bus, ITEM_MAGNET);
            TornadoEffect_ApplyItemVisual_Compact(self->tornado.p, ITEM_MAGNET, 1);
            self->magnetTimer = 600;
            break;
        case 27:
            self->category = category;
            ItemEffectBus_ApplyItemConfirm(bus, ITEM_UNIBO);
            TornadoEffect_ApplyItemVisual_Compact(self->tornado.p, ITEM_UNIBO, 1);
            self->uniboTimer = 300;
            break;
        case 28:
            self->category = category;
            ItemEffectBus_ApplyItemConfirm(bus, ITEM_BANANA_TRAIN);
            TornadoEffect_ApplyItemVisual_Compact(self->tornado.p, ITEM_BANANA_TRAIN, 1);
            self->bananaTrainTimer = 600;
            break;
        case 29:
            self->category = category;
            ItemEffectBus_ApplyItemConfirm(bus, ITEM_PUMP);
            TornadoEffect_ApplyItemVisual_Compact(self->tornado.p, ITEM_PUMP, 1);
            self->pumpTimer = 600;
            break;
        }
    }
    EffectTimer_Expire(self, bus, self->highBeamTimer, ITEM_HIGH_BEAM);
    EffectTimer_Expire(self, bus, self->nurunuruTimer, ITEM_NURUNURU_KINOKO);
    EffectTimer_Expire(self, bus, self->hansyaShieldTimer, ITEM_HANSYA_SHIELD);
    EffectTimer_Expire(self, bus, self->heavyTimer, ITEM_HEAVY_KINOKO);
    EffectTimer_Expire(self, bus, self->toumeiTimer, ITEM_TOUMEI_KINOKO);
    EffectTimer_Expire(self, bus, self->kyuusyuuTimer, ITEM_KYUUSYUU_KINOKO);
    EffectTimer_Expire(self, bus, self->shieldTimer, ITEM_SHIELD);
    EffectTimer_Expire(self, bus, self->rakugakiTimer, ITEM_RAKUGAKI_PEN);
    EffectTimer_Expire(self, bus, self->hanakusoTimer, ITEM_HANAKUSO_BAKUDAN);
    if (self->speedTimer > 0) {
        --self->speedTimer;
        if (self->speedTimer > 0) {
            self->fa4 = 2.0f;
        } else {
            self->fa4 = 1.0f;
            self->category = -1;
        }
        self->run.p->SetScale(self->fa4);
    }
    EffectTimer_Expire(self, bus, self->specialCoinTimer, ITEM_SPECIAL_COIN_M);
    EffectTimer_Expire(self, bus, self->starTimer, ITEM_SUPER_STAR);
    EffectTimer_Expire(self, bus, self->magnetTimer, ITEM_MAGNET);
    EffectTimer_Expire(self, bus, self->uniboTimer, ITEM_UNIBO);
    EffectTimer_Expire(self, bus, self->bananaTrainTimer, ITEM_BANANA_TRAIN);
    EffectTimer_Expire(self, bus, self->pumpTimer, ITEM_PUMP);
}

/* 0x801E5A84: the key function; the class data come out here */
/* KartController_Update's helpers. They are plain statics that the
 * deferred inliner expands into their caller, but each is still compiled
 * here, so their literals (0.5f, then 1.0f and 10.0f) are pooled right
 * after Respond's, as in the target. */
static TornadoEffect *UpdateTerrainColors(clEnemyThink *self, const KCMatrix &mat) {
    Vec left, right, normal;
    unsigned int color;
    float ground;
    TornadoEffect *tornado = self->tornado.p;
    TornadoEffect_SetTireStrengthAndRate(tornado, 0.0f, 1.0f);
    int leftColor = 0;
    int rightColor = 0;
    TransformPoint(mat, sKartCorners[3].x, sKartCorners[3].y, sKartCorners[3].z, left);
    TransformPoint(mat, sKartCorners[2].x, sKartCorners[2].y, sKartCorners[2].z, right);
    if (Terrain_GetGroundHeightWithPenetration(&left, &ground, &normal, &color, 10.0f)) {
        leftColor = color;
    }
    if (Terrain_GetGroundHeightWithPenetration(&right, &ground, &normal, &color, 10.0f)) {
        rightColor = color;
    }
    TornadoEffect_SetTerrainTypes(tornado, leftColor, rightColor);
    return tornado;
}

static void HalfStep(clEnemyThink *self, Vec &velocity) {
    float half = 0.5f;
    float dx = self->position.x - self->previous.x;
    velocity.x = dx * half;
    float dy = self->position.y - self->previous.y;
    velocity.y = dy * half;
    float dz = self->position.z - self->previous.z;
    velocity.z = dz * half;
}

int clEnemyThink::Respond(float *a, float *b, float *c) {
    int current;

    *a = 0.0f;
    *b = 0.0f;
    *c = 0.0f;
    if (driver.p->goalReached == 1) {
        return 0;
    }
    if (item.p == 0) {
        return 0;
    }
    if (aux.p->IsItemLocked()) {
        return 0;
    }
    current = category;
    if (current == 0x9B) {
        return 0;
    }
    if (current == 0x8C) {
        return 0;
    }
    if (current == 0x9A) {
        return 0;
    }
    if (current == 0x9D) {
        return 0;
    }
    itemBoxHit = 1;
    return 1;
}
