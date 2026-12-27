/*
 * The enemy (CPU kart) hit-posture TU, 0x801DE848..0x801E5A84.
 *
 * Two parts, in source order (the unit is compiled with -inline deferred, so
 * the binary has them in reverse):
 *  - clEnemyHitPostureInterface and its eleven postures (clEnemyHitJump ..
 *    clEnemyHitNormal, the names come from the RTTI records), each with a
 *    4x4 rotation/translation pair and a frame timer, and the manager that
 *    owns one of each and plays the posture an item hit asks for;
 *  - the waypoint behaviour that queues {waypoint, duration} steps in a
 *    std::deque (the MSL deque/cdeque members at the end of .text).
 *
 * Until 2026-12-01 this was 15 units (DriveBehavior_HandleWpType.c ..
 * fn_801E5A18.cpp, docs/reports/tu_boundary_audit.md M8).
 *
 * -sym on: the out-of-line template and inline functions are generated in
 * the target's extab order, and each lands in the .text section of the file
 * it is defined in (this file, <deque>, <memory>, <cdeque>), which
 * gives the target's .text order with no reorder tool.
 */
#include <deque>
#include "game/MathLib.h"

#include "game/types/Vec3f.h"
#include "game/types/ItemObject.h"

extern "C" {

/* MathLib.c defines it on float *; MathLib.h does not declare it */
void Vec3_Normalize_SafeXZY(Vec3f *dst, const Vec3f *src);

#include "game/EnemyItemTable.h"

/* Tuning values, set up by the static initializer at the end of the file. */
extern const float g_enemyHitSmallAngle, g_enemyHitMediumAngle, g_enemyHitLargeAngle, g_enemyHitFuttobiAngle, g_enemyUnusedAngle360;
extern const float g_enemyHitGaragaScale, g_enemyHitSlipAngle, g_enemyWeaveLimit, g_enemyWeaveStep, g_enemyUnusedAngle8;
extern const float g_enemyUnusedAngle0_8, g_enemyDriveType5Speed, g_enemyDriveType6Speed, g_enemyDriveType34Accel, g_enemyUnusedAngle5;
}

/* ------------------------------------------------------------------------ */
/* Hit postures                                                             */
/* ------------------------------------------------------------------------ */

#include "game/ItemEffectBusPrivate.h"
#include "game/types/KartDriver.h"

extern "C" {

extern const float kEnemyKartExtent[3] = {9.6f, 9.6f, 12.0f};
}

#include "game/types/SteerMgr.h"


class clEnemyHitPostureInterface {
public:
    clEnemyHitPostureInterface() : timer(0), scale(0.0f) {
        rot.Init();
        trans.Init();
    }
    virtual ~clEnemyHitPostureInterface();
    virtual int Start(int item) = 0;
    virtual unsigned char IsBlocking() = 0;
    virtual unsigned char IsDone() = 0;
    virtual void Update() = 0;

    Mtx44f rot;
    Mtx44f trans;
    int item;   /* the item id Start was given */
    int timer;
    float scale;

protected:
    /* Raise the kart by its rolled height: |h sin(ang)| while it leans less
     * than 90 degrees either way, the full height otherwise. The wrapped
     * angle n is computed but not used, in all three hit postures. */
    void LiftForRoll(float ang) {
        float n = ang;
        float h;
        while (6.2831855f <= n) {
            n -= 6.2831855f;
        }
        while (n < 0.0f) {
            n += 6.2831855f;
        }
        h = kEnemyKartExtent[1];
        if (ang < 1.5707964f || 4.712389f < ang) {
            float sv = sin(ang);
            trans.m[3][0] = 0.0f;
            trans.m[3][1] = __fabs(h * sv);
            trans.m[3][2] = 0.0f;
        } else {
            trans.m[3][0] = 0.0f;
            trans.m[3][1] = h;
            trans.m[3][2] = 0.0f;
        }
    }
};

#define ENEMY_HIT_POSTURE(name)               \
    class name : public clEnemyHitPostureInterface { \
    public:                                   \
        name() {}                             \
        virtual ~name();                      \
        virtual int Start(int item);          \
        virtual unsigned char IsBlocking();             \
        virtual unsigned char IsDone();                 \
        virtual void Update();                \
    };

ENEMY_HIT_POSTURE(clEnemyHitNormal)
ENEMY_HIT_POSTURE(clEnemyHitSmall)
ENEMY_HIT_POSTURE(clEnemyHitMedium)
ENEMY_HIT_POSTURE(clEnemyHitLarge)
ENEMY_HIT_POSTURE(clEnemyHitFuttobi)
ENEMY_HIT_POSTURE(clEnemyHitGaraga)
ENEMY_HIT_POSTURE(clEnemyHitPress)
ENEMY_HIT_POSTURE(clEnemyHitAir)
ENEMY_HIT_POSTURE(clEnemyHitSlip)

class clEnemyHitTornado : public clEnemyHitPostureInterface {
public:
    clEnemyHitTornado() : phase(-1) {}
    virtual ~clEnemyHitTornado();
    virtual int Start(int item);
    virtual unsigned char IsBlocking();
    virtual unsigned char IsDone();
    virtual void Update();

    int phase;
};

ENEMY_HIT_POSTURE(clEnemyHitJump)

#include "game/ItemEffectBus.h"
#include "game/TornadoEffect.h"


static inline float Mul2(float a, float b) {
    return a * b;
}

/* Scales its own by-value parameter. Unlike Mul2, the parameter is a named
 * copy of the argument: the copy coalesces during register allocation, so
 * the block is scheduled again afterwards (regalloc_patterns, rule
 * coalesced-copy-reschedules-block). */
static inline float Scaled(float v, float k) {
    v *= k;
    return v;
}


static inline float Lerp(float a, float b, float t) {
    t *= b - a;
    t += a;
    return t;
}

clEnemyHitPostureInterface::~clEnemyHitPostureInterface() {}

clEnemyHitNormal::~clEnemyHitNormal() {}

int clEnemyHitNormal::Start(int item) { return 0; }

unsigned char clEnemyHitNormal::IsBlocking() { return 0; }

unsigned char clEnemyHitNormal::IsDone() { return 0; }

void clEnemyHitNormal::Update() {}

clEnemyHitSmall::~clEnemyHitSmall() {}

int clEnemyHitSmall::Start(int item) {
    this->timer = 30;
    return 30;
}

unsigned char clEnemyHitSmall::IsBlocking() { return 0; }

unsigned char clEnemyHitSmall::IsDone() { return 0; }

void clEnemyHitSmall::Update() {
    Mtx44f m;
    float x = (float)(30 - this->timer);
    float f;
    float ang;
    if (x < 15.0f) {
        f = x / 15.0f;
    } else {
        f = (15.0f - (x - 15.0f)) / 15.0f;
    }
    ang = g_enemyHitSmallAngle * f;
    m.RotX(ang);
    m.Mul(this->rot);
    this->rot = m;
    LiftForRoll(ang);
}

clEnemyHitMedium::~clEnemyHitMedium() {}

int clEnemyHitMedium::Start(int item) {
    this->timer = 60;
    return 60;
}

unsigned char clEnemyHitMedium::IsBlocking() { return 0; }

unsigned char clEnemyHitMedium::IsDone() { return 0; }

void clEnemyHitMedium::Update() {
    Mtx44f m;
    float ang = g_enemyHitMediumAngle * ((float)(60 - this->timer) / 60.0f);
    m.RotX(ang);
    m.Mul(this->rot);
    this->rot = m;
    LiftForRoll(ang);
}

clEnemyHitLarge::~clEnemyHitLarge() {}

int clEnemyHitLarge::Start(int item) {
    this->timer = 90;
    return 90;
}

unsigned char clEnemyHitLarge::IsBlocking() { return 0; }

unsigned char clEnemyHitLarge::IsDone() { return 0; }

void clEnemyHitLarge::Update() {
    Mtx44f m;
    float ang = g_enemyHitLargeAngle * ((float)(90 - this->timer) / 90.0f);
    m.RotX(ang);
    m.Mul(this->rot);
    this->rot = m;
    LiftForRoll(ang);
}

clEnemyHitFuttobi::~clEnemyHitFuttobi() {}

int clEnemyHitFuttobi::Start(int item) {
    this->timer = 60;
    return 60;
}

unsigned char clEnemyHitFuttobi::IsBlocking() { return 1; }

unsigned char clEnemyHitFuttobi::IsDone() { return 0; }

void clEnemyHitFuttobi::Update() {
    Mtx44f m;
    float angle;
    float f;
    angle = g_enemyHitFuttobiAngle;
    f = (1.0f / 60.0f) * (float)(60 - this->timer);
    m.RotX(angle * f);
    m.Mul(this->rot);
    this->rot = m;
    {
        float s = sin(Scaled(f, 3.1415927f));
        this->trans.SetTrans(0.0f, Scaled(s, 70.0f), 0.0f);
    }
}

clEnemyHitGaraga::~clEnemyHitGaraga() {}

int clEnemyHitGaraga::Start(int item) {
    this->item = item;
    this->timer = EnemyItemTable_GetDuration(EnemyItemTable_Get(), item);
    return this->timer;
}

unsigned char clEnemyHitGaraga::IsBlocking() { return 1; }

unsigned char clEnemyHitGaraga::IsDone() { return 0; }

void clEnemyHitGaraga::Update() {
    float k = g_enemyHitGaragaScale;
    int d = EnemyItemTable_GetDuration(EnemyItemTable_Get(), this->item);
    int e = d - this->timer;
    float scale = 1.0f;
    float h;
    float ang = k * ((1.0f / (float)d) * (float)e);
    Mtx44f m;
    if (e < 0) {
        h = 0.0f;
        scale -= h;
    } else if (e < d - 10) {
        h = 0.6f * (float)e;
        if (h > 16.0f) {
            h = 16.0f;
        }
        scale -= 0.8f * (h / 16.0f);
    } else {
        h = 16.0f * (float)(d - e) / 10.0f;
        ang = 0.0f;
        scale -= 0.8f * (h / 16.0f);
    }
    m.RotY(ang);
    m.Mul(this->rot);
    this->rot = m;
    this->rot.m[0][0] *= scale;
    this->rot.m[0][1] *= scale;
    this->rot.m[0][2] *= scale;
    this->rot.m[1][0] *= scale;
    this->rot.m[1][1] *= scale;
    this->rot.m[1][2] *= scale;
    this->rot.m[2][0] *= scale;
    this->rot.m[2][1] *= scale;
    this->rot.m[2][2] *= scale;
    this->trans.m[3][0] = 0.0f;
    this->trans.m[3][1] = h;
    this->trans.m[3][2] = 0.0f;
}

clEnemyHitPress::~clEnemyHitPress() {}

int clEnemyHitPress::Start(int item) {
    this->timer = 30;
    return 30;
}

unsigned char clEnemyHitPress::IsBlocking() { return 1; }

unsigned char clEnemyHitPress::IsDone() { return 0; }

void clEnemyHitPress::Update() {
    int e = 30 - this->timer;
    if (e < 30) {
        this->rot.m[1][1] = Lerp(0.2f, 1.0f, (1.0f / 30.0f) * (float)(30 - e));
        { float v = Lerp(1.0f, 1.2f, Mul2((float)e, 1.0f / 30.0f)); this->rot.m[0][0] = v; this->rot.m[2][2] = v; }
    } else if (e < 50) {
        this->rot.m[1][1] = Lerp(0.2f, 1.2f, 0.05f * (float)(e - 30));
        { float v = Lerp(0.8f, 1.2f, 0.05f * (float)(50 - e)); this->rot.m[0][0] = v; this->rot.m[2][2] = v; }
    } else if (e < 30) {
        this->rot.m[1][1] = Lerp(1.0f, 1.2f, -0.05f * (float)(30 - e));
        { float v = Lerp(0.8f, 1.0f, -0.05f * (float)(e - 50)); this->rot.m[0][0] = v; this->rot.m[2][2] = v; }
    }
}

clEnemyHitAir::~clEnemyHitAir() {}

int clEnemyHitAir::Start(int item) {
    this->timer = 60000;
    return 60000;
}

unsigned char clEnemyHitAir::IsBlocking() { return 1; }

unsigned char clEnemyHitAir::IsDone() { return 0; }

void clEnemyHitAir::Update() {}

clEnemyHitSlip::~clEnemyHitSlip() {}

int clEnemyHitSlip::Start(int item) {
    this->timer = 60;
    return 60;
}

unsigned char clEnemyHitSlip::IsBlocking() { return 0; }

unsigned char clEnemyHitSlip::IsDone() { return 1; }

void clEnemyHitSlip::Update() {
    Mtx44f m;
    m.RotY((1.0f / 60.0f) * (g_enemyHitSlipAngle * (float)(60 - this->timer)));
    m.Mul(this->rot);
    this->rot = m;
}

clEnemyHitTornado::~clEnemyHitTornado() {}

int clEnemyHitTornado::Start(int item) {
    this->timer = 120;
    this->phase = 0;
    return 120;
}

unsigned char clEnemyHitTornado::IsBlocking() { return 1; }

unsigned char clEnemyHitTornado::IsDone() { return 0; }

void clEnemyHitTornado::Update() {
    int e = 120 - this->timer;
    if (this->phase == 0) {
        float sn;
        float f;
        float spin;
        float r;
        float cs;
        float a;
        f = (float)e / 90.0f;
        a = 3.1415927f;
        a *= f;
        spin = 37.699112f;
        spin *= f;
        r = 20.0f * (float)sin(a);
        sn = sin(spin);
        cs = cos(spin);
        this->trans.m[3][0] = r * sn;
        this->trans.m[3][1] = 50.0f * f;
        this->trans.m[3][2] = r * cs;
        if (e >= 90) {
            this->phase = 1;
            this->trans.m[3][0] = 0.0f;
            this->trans.m[3][1] = 50.0f;
            this->trans.m[3][2] = 0.0f;
        }
    } else if (this->phase == 1) {
        float f = (float)(e - 90) / 15.0f;
        float a = 1.5707964f;
        a *= f;
        float c = cos(a);
        this->trans.m[3][0] = 0.0f;
        this->trans.m[3][1] = 50.0f * c;
        this->trans.m[3][2] = 0.0f;
        if (e >= 105) {
            this->phase = 2;
            this->trans.m[3][0] = 0.0f;
            this->trans.m[3][1] = 0.0f;
            this->trans.m[3][2] = 0.0f;
        }
    } else if (this->phase == 2) {
        float f = (float)(e - 105) / 15.0f;
        float v = 0.5f;
        float base = v;
        v *= f;
        v += base;
        this->rot.m[1][1] = v;
        if (e >= 120) {
            this->rot.m[1][1] = 1.0f;
            this->phase = -1;
        }
    }
}

clEnemyHitJump::~clEnemyHitJump() {}

int clEnemyHitJump::Start(int item) {
    this->timer = 20;
    return 20;
}

unsigned char clEnemyHitJump::IsBlocking() { return 0; }

unsigned char clEnemyHitJump::IsDone() { return 0; }

/* --- steering actions --- */

void clEnemyHitJump::Update() {
    float s = sin(Mul2((float)(20 - this->timer) / 20.0f, 3.1415927f));
    this->trans.SetTrans(0.0f, Scaled(s, 5.0f), 0.0f);
}

SteerMgr::SteerMgr(KartDriver *kart, TornadoEffect *effect) {
    int i;
    EnemyItemTable_Get();
    this->kart = kart;
    this->effect = effect;
    state = POSTURE_NORMAL;
    hold = 0;
    pad18 = 0;
    scale = 1.0f;
    cur = 0;
    pad08 = 0;
    item = 0;
    timer = 0;
    savedItem = 0;
    pad2C = 0;
    rot.Init();
    trans.Init();
    a0.reset(new clEnemyHitNormal);
    a1.reset(new clEnemyHitSmall);
    a2.reset(new clEnemyHitMedium);
    a3.reset(new clEnemyHitLarge);
    a4.reset(new clEnemyHitFuttobi);
    a5.reset(new clEnemyHitGaraga);
    a6.reset(new clEnemyHitPress);
    a7.reset(new clEnemyHitAir);
    a8.reset(new clEnemyHitSlip);
    a9.reset(new clEnemyHitTornado);
    a10.reset(new clEnemyHitJump);
    for (i = 0; i < 11; i++) {
        actions[i] = 0;
    }
    actions[0] = a0.get();
    actions[1] = a1.get();
    actions[2] = a2.get();
    actions[3] = a3.get();
    actions[4] = a4.get();
    actions[5] = a5.get();
    actions[6] = a6.get();
    actions[7] = a7.get();
    actions[8] = a8.get();
    actions[9] = a9.get();
    actions[10] = a10.get();
    push[0] = 0.0f;
    push[1] = 0.0f;
    push[2] = 0.0f;
}

SteerMgr::~SteerMgr() {
    EnemyItemTable_Release();
}

void SteerMgr::Update() {
    clEnemyHitPostureInterface *a;
    this->rot.Identity();
    this->trans.Identity();
    if (this->state == POSTURE_AIR && !this->hold) {
        this->state = POSTURE_PRESS;
        this->cur = this->a6.get();
        this->cur->Start(0);
        this->timer = EnemyItemTable_GetDuration(EnemyItemTable_Get(), this->savedItem);
        this->timer += 30;
        this->savedItem = 0;
    }
    a = this->cur;
    if (a) {
        int active = 0;
        a->rot.Identity();
        a->trans.Identity();
        if (a->timer > 0) {
            a->Update();
            a->timer--;
            active = 1;
        }
        this->rot.Copy(this->cur->rot);
        this->trans.Copy(this->cur->trans);
        if (!(unsigned char)active) {
            this->kart->itemBus->slipYawRate = 0.0f;
            this->cur = 0;
            this->state = POSTURE_NORMAL;
        }
    }
    if (this->timer > 0) {
        this->timer--;
        if (this->timer <= 0) {
            ClearItem();
        }
    }
    this->push[0] = 0.0f;
    this->push[1] = 0.0f;
    this->push[2] = 0.0f;
}

Mtx44f *SteerMgr::GetRotMatrix() {
    return &this->rot;
}

Mtx44f *SteerMgr::GetTransMatrix() {
    return &this->trans;
}

int SteerMgr::GetState() {
    return this->state;
}

unsigned char SteerMgr::IsBlocking() const {
    if (this->cur) {
        return this->cur->IsBlocking();
    }
    return 0;
}

unsigned char SteerMgr::IsDone() const {
    clEnemyHitPostureInterface *a = this->cur;
    if (a) {
        return a->IsDone();
    }
    return 0;
}

float SteerMgr::GetScale() {
    return this->scale;
}

float *SteerMgr::GetPush() {
    return this->push;
}

static inline void ForceAction(SteerMgr *self, int state) {
    ItemEffectBus *bus;
    int t;
    if (self->item == 0) {
            bus = self->kart->itemBus;
            EnemyItemTable_Get();
            self->state = state;
            self->cur = self->actions[state];
            t = self->cur->Start(self->item);
            if (state == POSTURE_SLIP) {
                bus->slipYawRate = g_enemyHitSlipAngle / 60.0f;
            }
            self->item = 2;
            self->timer = t;
    }
}

void SteerMgr::ForcePosture(int state) {
    if (state <= POSTURE_NORMAL || state >= POSTURE_COUNT || state == POSTURE_AIR) {
        return;
    }
    ForceAction(this, state);
}

void SteerMgr::ApplyItemHit(int item, ItemObject *other) {
    ItemEffectBus *bus;
    EnemyItemTable *tbl;
    int st;
    int t;
    if (this->state != POSTURE_NORMAL) {
        return;
    }
    if (this->item != 0) {
        ClearItem();
    }
    this->item = item;
    if (item <= 0 || item >= 0x115) {
        this->item = 0;
        return;
    }
    bus = this->kart->itemBus;
    ItemEffectBus_ApplyItemEventSet(bus, this->item, 0);
    TornadoEffect_ApplyItemVisual_Secondary(this->effect, this->item, 1);
    if (item == 0x6b || item == 0x102) {
        ItemEffectBus_OrMask(bus, 0x20000000000ULL);
    }
    if (this->hold) {
        this->state = POSTURE_AIR;
        this->savedItem = this->item;
        this->cur = this->a7.get();
        this->cur->Start(0);
        return;
    }
    tbl = EnemyItemTable_Get();
    if (EnemyItemTable_HasPushBack(tbl, this->item) && other) {
        Vec3f v;
        Vec3_Copy(&v, (Vec3f *)&other->velocity);
        Vec3f tmp = v;
        Vec3_Normalize_SafeXZY(&v, &tmp);
        Vec3_Scale(6.0f, &v, &v);
        this->push[0] = -v.x;
        this->push[1] = -v.y;
        this->push[2] = -v.z;
    }
    st = EnemyItemTable_GetPosture(tbl, this->item);
    this->state = st;
    this->cur = this->actions[st];
    t = this->cur->Start(this->item);
    if (st == POSTURE_SLIP) {
        bus->slipYawRate = g_enemyHitSlipAngle / 60.0f;
    }
    this->timer = EnemyItemTable_GetDuration(tbl, this->item);
    if (this->item != 0x6b && this->item != 0x102) {
        this->timer += t;
    }
}

void SteerMgr::SetHold(int hold) {
    this->hold = hold;
}

void SteerMgr::ClearItem() {
    ItemEffectBus *bus = this->kart->itemBus;
    ItemEffectBus_ApplyItemEventClear(bus, this->item);
    TornadoEffect_ApplyItemVisual_Primary(this->effect, this->item);
    this->item = 0;
    this->timer = 0;
    this->scale = 1.0f;
    ItemEffectBus_ClearMask(bus, 0x20000000000ULL);
}


/* ------------------------------------------------------------------------ */
/* Waypoint behaviour                                                       */
/* ------------------------------------------------------------------------ */

#include "game/types/DriveBehavior.h"

extern "C" {
extern const int kEnemyPostureDurations[POSTURE_COUNT] = {0, 30, 60, 90, 60, 0, 30, 0, 1, 120, 0};

}

DriveBehavior::DriveBehavior(KartDriver *owner, TornadoEffect *tornado) : queue(1) {
    this->owner = owner;
    this->tornado = tornado;
    EnemyItemTable_Get();
    direction = 0;
    itemLocked = 0;
    flag15 = 0;
    speedScale = 0.0f;
    speedFactor = 1.0f;
    acceleration = g_enemyDriveType34Accel;
    waypoint = 0;
    remaining = 0;
    mtx.Identity();
}

DriveBehavior::~DriveBehavior() {
    EnemyItemTable_Release();
}

void DriveBehavior::Update() {
    this->mtx.Identity();
    HandleWpType(this->waypoint);
    if (this->remaining > 0) {
        --this->remaining;
        if (this->remaining <= 0) {
            this->queue.pop_front();
            if (this->queue.size() == 0) {
                this->remaining = 0;
                this->waypoint = 0;
            } else {
                this->remaining = this->queue.front().duration;
                this->waypoint = this->queue.front().waypoint;
                switch (EnemyItemTable_GetDriveType(EnemyItemTable_Get(), this->waypoint)) {
                case 3:
                case 4:
                    this->direction = 1;
                    this->speedScale = 0.0f;
                    this->acceleration = g_enemyDriveType34Accel;
                    break;
                case 5: this->speedScale = g_enemyDriveType5Speed; break;
                case 6: this->speedScale = g_enemyDriveType6Speed; break;
                case 10: break;
                case 11: this->phase = 0.0f; break;
                }
            }
        }
    }
}

DriveMtx *DriveBehavior::GetMatrix() {
    return &this->mtx;
}

unsigned char DriveBehavior::IsItemLocked() {
    return this->itemLocked;
}

unsigned char DriveBehavior::GetWpType9Flag() {
    return this->flag15;
}

float DriveBehavior::GetSpeedScale() {
    return this->speedScale;
}

float DriveBehavior::GetAcceleration() {
    return this->acceleration;
}

float DriveBehavior::GetSpeedFactor() {
    return this->speedFactor;
}

unsigned char DriveBehavior::ShouldSpin() {
    return this->spin;
}

void DriveBehavior::QueueItemReaction(int wp) {
    DriveStep q;
    DriveStep p;

    if (this->waypoint != 0) {
        this->remaining = 0;
        this->waypoint = 0;
        this->queue.clear();
    }
    if (this->remaining <= 0 && this->waypoint == 0) {
        switch (EnemyItemTable_GetDriveType(EnemyItemTable_Get(), wp)) {
        case 3:
        case 4:
            this->direction = 1;
            this->speedScale = 0.0f;
            this->acceleration = g_enemyDriveType34Accel;
            break;
        case 5:
            this->speedScale = g_enemyDriveType5Speed;
            break;
        case 6:
            this->speedScale = g_enemyDriveType6Speed;
            break;
        case 11:
            this->phase = 0.0f;
            break;
        case 10:
            break;
        }
        p.duration = EnemyItemTable_GetDuration(EnemyItemTable_Get(), wp);
        p.waypoint = wp;
        this->queue.push_front(p);
        q.duration = kEnemyPostureDurations[EnemyItemTable_GetPosture(EnemyItemTable_Get(), wp)];
        q.waypoint = 0;
        this->queue.push_front(q);
        this->remaining = q.duration;
        this->waypoint = q.waypoint;
    }
}

static inline float DriveWave(float phase) {
    return sin(3.1415927f * phase);
}

void DriveBehavior::HandleWpType(int waypoint) {
    float speed;
    float acceleration;
    float limit;
    float step;
    acceleration = g_enemyDriveType34Accel;
    speed = 0.0f;
    limit = g_enemyWeaveLimit;
    step = g_enemyWeaveStep;
    switch (EnemyItemTable_GetDriveType(EnemyItemTable_Get(), waypoint)) {
    case 3: {
        float current = this->speedScale;
        if (current > limit) this->direction = -1;
        if (current < -limit) this->direction = 1;
        speed = step * this->direction + this->speedScale;
        break;
    }
    case 4: {
        float current = this->speedScale;
        if (current > limit) this->direction = -1;
        if (current < -limit) this->direction = 1;
        speed = step * this->direction + this->speedScale;
        break;
    }
    case 5: speed = g_enemyDriveType5Speed; break;
    case 6: speed = g_enemyDriveType6Speed; break;
    case 7: {
        float current = this->speedScale;
        if (current > limit) this->direction = -1;
        if (current < -limit) this->direction = 1;
        speed = step * this->direction + this->speedScale;
        break;
    }
    case 8: this->itemLocked = 1; break;
    case 9: this->flag15 = 1; break;
    case 10:
        this->mtx.m[0][0] = 0.75f;
        this->mtx.m[1][1] = 0.75f;
        this->mtx.m[2][2] = 0.75f;
        break;
    case 11: {
        float wave;
        float first;
        this->phase += 0.008333334f;
        if (this->phase > 1.0f) this->phase -= 1.0f;
        wave = DriveWave(this->phase);
        first = 1.1f * wave + 0.1f;
        wave = 1.0f - wave;
        wave = 1.1f * wave + 0.1f;
        this->mtx.m[0][0] = first;
        this->mtx.m[1][1] = wave;
        break;
    }
    case 12:
        if (!this->spin) this->spin = 1;
        break;
    default:
        this->direction = 0;
        this->itemLocked = 0;
        this->flag15 = 0;
        this->speedScale = 0.0f;
        this->acceleration = g_enemyDriveType34Accel;
        if (this->spin) this->spin = 0;
        break;
    }
    this->speedScale = speed;
    this->acceleration = acceleration;
    this->speedFactor = EnemyItemTable_GetDriveParam(EnemyItemTable_Get(), waypoint);
}


/* ------------------------------------------------------------------------ */
/* Tuning values, initialised at run time by __sinit.                       */
/* ------------------------------------------------------------------------ */

/* g_enemyUnusedAngle*: set up like the others, never read. Every value is a round number of degrees (45, 360, 720, 15, 0.8, ...).
 * Going through an inline function is what makes the compiler initialise
 * them at run time; the product itself is folded. */

#include "game/DegToRad.h"

extern "C" {

extern const float g_enemyHitSmallAngle = DegToRad(45.0f);
extern const float g_enemyHitMediumAngle = DegToRad(360.0f);
extern const float g_enemyHitLargeAngle = DegToRad(720.0f);
extern const float g_enemyHitFuttobiAngle = DegToRad(360.0f);
extern const float g_enemyUnusedAngle360 = DegToRad(360.0f);
extern const float g_enemyHitGaragaScale = DegToRad(1440.0f);
extern const float g_enemyHitSlipAngle = DegToRad(720.0f);
extern const float g_enemyWeaveLimit = DegToRad(15.0f);
extern const float g_enemyWeaveStep = DegToRad(0.8f);
extern const float g_enemyUnusedAngle8 = DegToRad(8.0f);
extern const float g_enemyUnusedAngle0_8 = DegToRad(0.8f);
extern const float g_enemyDriveType5Speed = DegToRad(20.0f);
extern const float g_enemyDriveType6Speed = DegToRad(40.0f);
extern const float g_enemyDriveType34Accel = DegToRad(0.0f);
extern const float g_enemyUnusedAngle5 = DegToRad(5.0f);
}
