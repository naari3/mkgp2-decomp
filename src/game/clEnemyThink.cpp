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
#include "game/MathInline.h"
/* Matches with common-subexpression elimination off: the driver pointer is
 * kept in a local while its status pointer is re-read for the store. */
struct ItemVariants { int items[3]; };
/* MathInline_sqrtf in place, written out: `value = MathInline_sqrtf(value)`
 * does not match. */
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
    driver.p->SetParticipantIndex(pathId);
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
        path->ResetCursorForKart(pathId);
    }
}

/* 0x801E8140: per-frame update with a profiler slot */
void clEnemyThink::TimedUpdate() {
    ScopedTimer timer(0x27);
    Update();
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
void clEnemyThink::Update() {
    if (!this->path) {
        return;
    }
    this->previous.x = this->position.x;
    this->previous.y = this->position.y;
    this->previous.z = this->position.z;
    if (this->steering.p->IsBlocking()) {
        this->run.p->SetAccel(0);
    } else {
        this->run.p->SetAccel(1);
    }
    if (this->steering.p->IsDone()) {
        this->run.p->SetBrake(0);
    } else {
        this->run.p->SetBrake(1);
    }
    DriveBehavior *aux = this->aux.p;
    float steeringScale = this->steering.p->GetScale();
    float auxScale = aux->GetSpeedFactor();
    float scale = auxScale * steeringScale;
    if (scale < 1.0f) {
        this->run.p->SetSpeedImmediate(this->minSpeed * scale, this->maxSpeed * scale);
    } else {
        this->run.p->AccelInterpolate(this->minSpeed * scale, this->maxSpeed * scale);
    }
    clEnemyRunInterface *physics = this->run.p;
    physics->SetYawBias(this->aux.p->GetSpeedScale());
    physics = this->run.p;
    physics->SetTurnStep(this->aux.p->GetAcceleration());
    unsigned char grounded = 0;
    if (this->steering.p->GetState() == 0 && !this->aux.p->GetWpType9Flag()) {
        grounded = 1;
    }
    this->run.p->SetGrounded(grounded);
    this->run.p->SetWarped(0);
    WarpDashMgr *warp = WarpDashMgr_GetInstance(0);
    int zone = WarpZone_FindContaining(warp, this->position.x, this->position.y, this->position.z);
    if ((zone != -1 && g_cupId == CUP_YI) || zone == this->driver.p->lapSegment) {
        AIPosition exit;
        float angle;
        WarpZone_CalcExitPosition(warp, zone, &exit.x, &exit.y, &exit.z, &angle, this->position.x, this->position.y,
                                  this->position.z);
        this->run.p->SetPosition(&exit.x);
        this->run.p->AddYaw(angle);
        PhysicsState_RenewLine(this->run.p);
        this->driver.p->ToggleLapSegment(-1);
        this->run.p->SetWarped(1);
    }
    KartPhysics_UpdateSmoothing(this->run.p);
    physics = this->run.p;
    physics->AddPush(this->steering.p->GetPush());
    SteerMgr *steering = this->steering.p;
    steering->SetHold(this->run.p->IsColliding());
    this->steering.p->Update();
    this->aux.p->Update();
    if (this->aux.p->ShouldSpin()) {
        this->run.p->StartSpin();
    }
    ItemEffectBus *bus = this->driver.p->itemBus;
    ItemEffectBus_SnapshotAndFullReset(bus);
    this->Collide((KartDriver *)this->run.p->GetCollisionKartIdx());
    KCMatrix mat;
    KCMatrix *world = &mat;
    const float *baseRow = world->m[0];
    {
        KCMatrix *rhs = (KCMatrix *)this->steering->GetRotMatrix();
        const float *row = world->m[0];
        world->multiply<const float *&>(*rhs, row);
    }
    *world *= *(KCMatrix *)this->aux->GetMatrix();
    *world *= *PhysicsState_GetOrientMatrixPtr(this->run.get());
    AIPosition *pos = PhysicsState_GetPositionPtr(this->run.p);
    this->position.x = pos->x;
    this->position.y = pos->y;
    this->position.z = pos->z;
    mat.setTranslation(this->position);
    world->multiply<const float *&>(*(KCMatrix *)this->steering->GetTransMatrix(), baseRow);
    KCMatrix scaled;
    for (int i = 0; i < 3; ++i) {
        scaled.m[i][i] = 1.2f;
    }
    scaled.multiply<const float *>(mat, scaled.m[0]);
    mat = scaled;
    Vec rotation, bounds, center, velocity;
    HalfStep(this, velocity);
    PSMTXMultVec((const float(*)[4])this->driver.p->GetKartRootMtx(), &sKartCentreOffset, &center);
    PSVECAdd(&center, &velocity, &center);
    bounds = sKartBounds;
    PSVECScale(&bounds, &bounds, this->fa4);
    float z = this->driver.p->GetJObjRootIfReady()->GetJObjRotationZ();
    float heading = this->run.p->GetHeading();
    rotation.x = this->driver.p->GetJObjRootIfReady()->GetJObjRotationX();
    rotation.y = heading;
    rotation.z = z;
    this->extra.p->SetPosAndBounds(&center, &rotation, bounds.x, bounds.y, bounds.z);
    this->run.p->SetCollidedObject(this->extra.p);
    Mtx4x4_TransposeTo4x3(&mat, this->matrix);
    float speed = this->run.p->GetSpeed();
    float angular = this->run.p->GetAngularVelocity();
    this->driver.p->ItemStateMachine_Timed(0, angular, speed);
    Vec offset;
    TornadoEffect *tornado = UpdateTerrainColors(this, mat);
    const Vec *offsetData = &sKartAttachOffset;
    offset.x = offsetData->x;
    offset.y = offsetData->y;
    offset.z = offsetData->z;
    TransformOffset(&mat, &offset);
    TornadoEffect_SetMatrixRow(tornado, offset.x, offset.y, offset.z);
    TornadoEffect_SetModelMatrix(tornado, &mat.m[0][0]);
    TornadoEffect_Tick(this->tornado.p, 6);
    if (ShadowAreaMgr_QueryPoint(g_shadowAreaMgr, mat.m[3][0], mat.m[3][1], mat.m[3][2]) == 1) {
        TornadoEffect_TriggerShadowArea(this->tornado.p);
    }
    UpdateItemEffects();
    ItemEffectBus_TickTornadoCooldown(bus);
    if (EnemyParam_IsDebugTextOn(GetEnemyParam())) {
        int row = this->kartId + 0x14;
        float s = this->run.p->GetSpeed() / 1000.0f / 10.0f;
        int a = this->run.p->GetPath();
        int b = this->run.p->GetWaypointIndex();
        OverlayText(1, 1, row, "GRID %d: speed %6.2f(km/h) line %d-%d", this->kartId, a, b, s);
    }
}

/* 0x801E6E4C .. 0x801E6B0C: accessors */
extern "C" {
void clEnemyThink::Render(int arg) {
    if (path != 0) {
        KartItem_DispatchEffectRenderByState(tornado.p);
        driver.p->RenderTimed(1, arg);
        KartItem_EndRenderOverride(tornado.p);
        KartItem_FlushRenderIfReady(tornado.p);
        driver.p->RenderTimed(2, arg);
        KartItem_FlushPendingRender(tornado.p);
        TornadoEffect_SubmitRender(tornado.p);
    }
}

/* Rolls a run-chance entry for the kart (EnemyRunChance_Pick) on its run part. */
void clEnemyThink::PickRunChance() {
    clEnemyRunInterface *phys = run.p;
    if (phys != 0) {
        phys->PickRunChance();
    }
}

int clEnemyThink::GetPathId() { return pathId; }

KartDriver *clEnemyThink::GetDriver() { return (KartDriver *)driver.p; }

int clEnemyThink::GetCollidedObject() {
    clEnemyRunInterface *phys = run.p;
    if (phys != 0) {
        return phys->GetCollidedObject();
    }
    return 0;
}

unsigned char clEnemyThink::HasItemBoxHit() { return itemBoxHit; }

unsigned int AI_GetItemType(const clEnemyThink *self) {
    clEnemyItemDegu *holder = (clEnemyItemDegu *)self->item.p;
    return holder ? (unsigned int)holder->GetItemType() : 0;
}

bool clEnemyThink::HasItem() {
    clEnemyItemDegu *holder = (clEnemyItemDegu *)item.p;
    if (holder) {
        return holder->HasItem();
    }
    return 0;
}

void *clEnemyThink::GetPosition() { return &position; }

float clEnemyThink::GetYaw() {
    clEnemyRunInterface *ctx = run.p;
    if (ctx) {
        return ctx->GetYaw();
    }
    return 0.0f;
}

float clEnemyThink::GetYawF() {
    clEnemyRunInterface *phys = run.p;
    if (phys != 0) {
        return phys->GetYawF();
    }
    return 0.0f;
}

float clEnemyThink::GetMatrixYaw() {
    clEnemyRunInterface *phys = run.p;
    if (phys != 0) {
        return phys->GetMatrixYaw();
    }
    return 0.0f;
}

unsigned int AI_GetWaypointIndex(const clEnemyThink *self) {
    clEnemyRunInterface *ctx = self->run.p;
    return ctx ? EnemyRun_GetWaypointIndex(ctx) : (unsigned int)-1;
}

void clEnemyThink::SetAvoidance(unsigned char v) {
    clEnemyRunInterface *phys = run.p;
    if (phys != 0) {
        phys->SetAvoidance(v);
    }
}

void clEnemyThink::SetTargetSpeed(float min, float max) {
    maxSpeed = max;
    minSpeed = min;
}

void clEnemyThink::SetItemBoxHit(unsigned char v) { itemBoxHit = v; }

void clEnemyThink::SetItemRestore(int enable) {
    this->restoreItem = enable;
    if (enable != 0) {
        this->restoreTimer = 120;
        this->itemTimer = EnemyParam_RollRandRange(this);
    }
}

void clEnemyThink::SetItemTarget(void *target) {
    if (item.p != 0) {
        if (!aux.p->IsItemLocked()) {
            item.p->SetTarget((unsigned int)target);
        }
    }
}

void clEnemyThink::SetPosition(float *pos) {
    clEnemyRunInterface *phys;
    position.x = pos[0];
    position.y = pos[1];
    position.z = pos[2];
    phys = run.p;
    if (phys != 0) {
        phys->SetPosition(pos);
    }
}

void clEnemyThink::SetYaw(float v) {
    clEnemyRunInterface *phys = run.p;
    if (phys != 0) {
        phys->SetYaw(v);
    }
}

void clEnemyThink::SetMatrixYaw(float v) {
    clEnemyRunInterface *phys = run.p;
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
        TornadoEffect_SetPrimaryItemVisual(tornado.p, item, 1);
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
    m = other->GetKartRootMtx();
    dx = m[3] - position.x;
    dy = m[7] - position.y;
    dz = m[11] - position.z;
    distance = MathInline_sqrtf(dx * dx + dy * dy + dz * dz);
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
    TornadoEffect_SetPrimaryItemVisual(self->tornado.p, id, 1);
}

/* Count an item effect's timer down; when it runs out, clear the effect
 * from the item bus and the tornado visuals. Each timer is named after its
 * item event id (highBeamTimer for 0x52). */
static inline void EffectTimer_Expire(clEnemyThink *self, ItemEffectBus *bus, int &timer, int id) {
    if (timer > 0) {
        --timer;
        if (timer <= 0) {
            ItemEffectBus_ApplyItemEventClear(bus, id);
            TornadoEffect_ClearItemVisual(self->tornado.p, id);
            self->category = -1;
        }
    }
}

int clEnemyThink::CancelItem() {
    int result = driver.p->CancelIfNotForced();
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
    KartAudioChannel_PlayVoice(audio.p, 9);
    if (kyuusyuuTimer > 0) {
        ItemEffectBus_ApplyItemEventClear(driver.p->itemBus, ITEM_KYUUSYUU_KINOKO);
        TornadoEffect_ClearItemVisual(tornado.p, ITEM_KYUUSYUU_KINOKO);
        category = -1;
        kyuusyuuTimer = 0;
    }
    return 1;
}

/* 0x801E6594 */
extern "C" {
unsigned char clEnemyThink::IsItemIdle() { return ((clEnemyItemDegu *)item.p)->IsIdle(); }
}

/* 0x801E5B50: item effect timers */
void clEnemyThink::UpdateItemEffects() {
    EnemyItemTable *catalog;
    int category;
    ItemEffectBus *bus;
    if (!this->item.p) {
        return;
    }
    if (this->restoreTimer > 0) {
        --this->restoreTimer;
        if (this->restoreTimer <= 0) {
            this->restoreTimer = 0;
            if (this->restoreItem != 0) {
                ((clEnemyItemDegu *)this->item.p)->SetItem(this->restoreItem, 1);
            }
            this->restoreItem = 0;
        }
    }
    bus = this->driver.p->itemBus;
    if (this->cooldown > 0) {
        --this->cooldown;
        ItemEffectBus_OrMask(bus, 0x80000000000000ULL);
    } else {
        ItemEffectBus_ClearMask(bus, 0x80000000000000ULL);
    }
    ((clEnemyItemDegu *)this->item.p)->Tick();
    bus = this->driver.p->itemBus;
    catalog = EnemyItemTable_Get();
    category = ((clEnemyItemDegu *)this->item.p)->GetEffectCategory();
    if (this->category != category) {
        switch (EnemyItemTable_GetEffectKind(EnemyItemTable_Get(), category)) {
        case 14:
            ResetEffects(this, category);
            EffectTimer_Start(this, bus, this->highBeamTimer, EnemyItemTable_GetDuration(catalog, category),
                              ITEM_HIGH_BEAM);
            break;
        case 15:
            ResetEffects(this, category);
            EffectTimer_Start(this, bus, this->nurunuruTimer, EnemyItemTable_GetDuration(catalog, category),
                              ITEM_NURUNURU_KINOKO);
            break;
        case 16:
            ResetEffects(this, category);
            EffectTimer_Start(this, bus, this->hansyaShieldTimer, EnemyItemTable_GetDuration(catalog, category),
                              ITEM_HANSYA_SHIELD);
            break;
        case 17:
            ResetEffects(this, category);
            EffectTimer_Start(this, bus, this->heavyTimer, EnemyItemTable_GetDuration(catalog, category),
                              ITEM_HEAVY_KINOKO);
            break;
        case 18:
            ResetEffects(this, category);
            EffectTimer_Start(this, bus, this->toumeiTimer, EnemyItemTable_GetDuration(catalog, category),
                              ITEM_TOUMEI_KINOKO);
            break;
        case 19:
            ResetEffects(this, category);
            EffectTimer_Start(this, bus, this->kyuusyuuTimer, EnemyItemTable_GetDuration(catalog, category),
                              ITEM_KYUUSYUU_KINOKO);
            break;
        case 20:
            ResetEffects(this, category);
            EffectTimer_Start(this, bus, this->shieldTimer, EnemyItemTable_GetDuration(catalog, category), ITEM_SHIELD);
            break;
        case 21:
            ResetEffects(this, category);
            EffectTimer_Start(this, bus, this->rakugakiTimer, EnemyItemTable_GetDuration(catalog, category),
                              ITEM_RAKUGAKI_PEN);
            break;
        case 22:
            ResetEffects(this, category);
            /* The pen's timer, as in the target: hanakusoTimer is never started. */
            EffectTimer_Start(this, bus, this->rakugakiTimer, EnemyItemTable_GetDuration(catalog, category),
                              ITEM_HANAKUSO_BAKUDAN);
            break;
        case 23:
            ResetEffects(this, category);
            this->speedTimer = EnemyItemTable_GetDuration(catalog, category);
            break;
        case 1:
            ResetEffects(this, -1);
            ItemEffectBus_ApplyItemConfirm(bus, ITEM_DASH_KINOKO);
            TornadoEffect_SetPrimaryItemVisual(this->tornado.p, ITEM_DASH_KINOKO, 1);
            this->run.p->SetItemHitMode(1);
            break;
        case 24:
            this->steering.p->ClearItem();
            this->category = category;
            ItemEffectBus_ApplyItemConfirm(bus, ITEM_SPECIAL_COIN_M);
            TornadoEffect_SetPrimaryItemVisual(this->tornado.p, ITEM_SPECIAL_COIN_M, 1);
            this->specialCoinTimer = 30;
            break;
        case 25:
            this->category = category;
            ItemEffectBus_ApplyItemConfirm(bus, ITEM_SUPER_STAR);
            TornadoEffect_SetPrimaryItemVisual(this->tornado.p, ITEM_SUPER_STAR, 1);
            this->starTimer = 600;
            break;
        case 26:
            this->category = category;
            ItemEffectBus_ApplyItemConfirm(bus, ITEM_MAGNET);
            TornadoEffect_SetPrimaryItemVisual(this->tornado.p, ITEM_MAGNET, 1);
            this->magnetTimer = 600;
            break;
        case 27:
            this->category = category;
            ItemEffectBus_ApplyItemConfirm(bus, ITEM_UNIBO);
            TornadoEffect_SetPrimaryItemVisual(this->tornado.p, ITEM_UNIBO, 1);
            this->uniboTimer = 300;
            break;
        case 28:
            this->category = category;
            ItemEffectBus_ApplyItemConfirm(bus, ITEM_BANANA_TRAIN);
            TornadoEffect_SetPrimaryItemVisual(this->tornado.p, ITEM_BANANA_TRAIN, 1);
            this->bananaTrainTimer = 600;
            break;
        case 29:
            this->category = category;
            ItemEffectBus_ApplyItemConfirm(bus, ITEM_PUMP);
            TornadoEffect_SetPrimaryItemVisual(this->tornado.p, ITEM_PUMP, 1);
            this->pumpTimer = 600;
            break;
        }
    }
    EffectTimer_Expire(this, bus, this->highBeamTimer, ITEM_HIGH_BEAM);
    EffectTimer_Expire(this, bus, this->nurunuruTimer, ITEM_NURUNURU_KINOKO);
    EffectTimer_Expire(this, bus, this->hansyaShieldTimer, ITEM_HANSYA_SHIELD);
    EffectTimer_Expire(this, bus, this->heavyTimer, ITEM_HEAVY_KINOKO);
    EffectTimer_Expire(this, bus, this->toumeiTimer, ITEM_TOUMEI_KINOKO);
    EffectTimer_Expire(this, bus, this->kyuusyuuTimer, ITEM_KYUUSYUU_KINOKO);
    EffectTimer_Expire(this, bus, this->shieldTimer, ITEM_SHIELD);
    EffectTimer_Expire(this, bus, this->rakugakiTimer, ITEM_RAKUGAKI_PEN);
    EffectTimer_Expire(this, bus, this->hanakusoTimer, ITEM_HANAKUSO_BAKUDAN);
    if (this->speedTimer > 0) {
        --this->speedTimer;
        if (this->speedTimer > 0) {
            this->fa4 = 2.0f;
        } else {
            this->fa4 = 1.0f;
            this->category = -1;
        }
        this->run.p->SetScale(this->fa4);
    }
    EffectTimer_Expire(this, bus, this->specialCoinTimer, ITEM_SPECIAL_COIN_M);
    EffectTimer_Expire(this, bus, this->starTimer, ITEM_SUPER_STAR);
    EffectTimer_Expire(this, bus, this->magnetTimer, ITEM_MAGNET);
    EffectTimer_Expire(this, bus, this->uniboTimer, ITEM_UNIBO);
    EffectTimer_Expire(this, bus, this->bananaTrainTimer, ITEM_BANANA_TRAIN);
    EffectTimer_Expire(this, bus, this->pumpTimer, ITEM_PUMP);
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
