/*
 * The enemy (CPU kart) hit-posture TU, 0x801DE848..0x801E5A84.
 *
 * Two parts, in source order (the unit is compiled with -inline deferred, so
 * the binary has them in reverse):
 *  - clEnemyHitPostureInterface and its eleven postures (clEnemyHitJump ..
 *    clEnemyHitNormal, the names come from the RTTI records), each with a
 *    4x4 rotation/translation pair and a frame timer, and the manager that
 *    owns one of each and plays the posture an item hit asks for;
 *  - DriveBehavior, which queues the {item, duration} steps of an item hit in a
 *    std::deque (the MSL deque/cdeque members at the end of .text).
 *
 * -sym on: the out-of-line template and inline functions are generated in
 * the target's extab order, and each lands in the .text section of the file
 * it is defined in (this file, <deque>, <memory>, <cdeque>), which
 * gives the target's .text order with no reorder tool.
 */
#include "game/types/KartVisual.h"
#include "game/MathLib.h"
#include "game/types/Vec.h"
#include "game/types/ItemObject.h"
#include "game/ItemEffectBusPrivate.h"
#include "game/types/KartDriver.h"
#include "game/types/HitPostureMgr.h"
#include "game/types/DriveBehavior.h"
#include "game/DegToRad.h"
#include "game/types/math_fns.h"
#include "game/EnemyItemTable.h"
#include "game/GameIds.h"
#include <deque>

extern "C" {
/* Tuning values, set up by the static initializer at the end of the file. */
extern const float g_enemyHitSmallAngle, g_enemyHitMediumAngle, g_enemyHitLargeAngle, g_enemyHitFuttobiAngle, g_enemyUnusedAngle360;
extern const float g_enemyHitGaragaAngle, g_enemyHitSlipAngle, g_enemyWeaveLimit, g_enemyWeaveStep, g_enemyUnusedAngle8;
extern const float g_enemyUnusedAngle0_8, g_enemyVeer20Yaw, g_enemyVeer40Yaw, g_enemyDriveTurnStep, g_enemyUnusedAngle5;
}

/* ------------------------------------------------------------------------ */
/* Hit postures                                                             */
/* ------------------------------------------------------------------------ */

extern "C" {
extern const float kEnemyKartExtent[3] = {9.6f, 9.6f, 12.0f};
}

class clEnemyHitPostureInterface {
public:
    clEnemyHitPostureInterface() : timer(0), scale(0.0f) {
        rot.Identity();
        trans.Identity();
    }
    virtual ~clEnemyHitPostureInterface();
    virtual int Start(int item) = 0;
    virtual unsigned char IsBlocking() = 0;
    virtual unsigned char LocksSteering() = 0;
    virtual void Update() = 0;

    Matrix44 rot;
    Matrix44 trans;
    int item;   /* the item id Start was given */
    int timer;
    float scale;

protected:
    /* Where the posture moves the kart to. */
    void MoveTo(float x, float y, float z) {
        trans.m[3][0] = x;
        trans.m[3][1] = y;
        trans.m[3][2] = z;
    }

    /* Raise the kart by its rolled height: |h sin(ang)| while it leans less
     * than 90 degrees either way, the full height otherwise. The wrapped
     * angle n is computed but not used, in all three hit postures. */
    void LiftForRoll(float ang) {
        float n = ang;
        while (MTXDegToRad(360.0f) <= n) {
            n -= MTXDegToRad(360.0f);
        }
        while (n < 0.0f) {
            n += MTXDegToRad(360.0f);
        }
        float h = kEnemyKartExtent[1];
        if (ang < MTXDegToRad(90.0f) || MTXDegToRad(270.0f) < ang) {
            float sv = sinf(ang);
            trans.m[3][0] = 0.0f;
            trans.m[3][1] = fabsf(h * sv);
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
        virtual unsigned char LocksSteering();                 \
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
    virtual unsigned char LocksSteering();
    virtual void Update();

    int phase;
};

ENEMY_HIT_POSTURE(clEnemyHitJump)

static float Mul2(float a, float b) { return a * b; }

/* Scales its own by-value parameter. Unlike Mul2, the parameter is a named
 * copy of the argument: the copy coalesces during register allocation, so
 * the block is scheduled again afterwards (regalloc_patterns, rule
 * coalesced-copy-reschedules-block). */
static float Scaled(float value, float factor) {
    value *= factor;
    return value;
}

static float Lerp(float a, float b, float t) {
    t *= b - a;
    t += a;
    return t;
}

clEnemyHitPostureInterface::~clEnemyHitPostureInterface() {}

clEnemyHitNormal::~clEnemyHitNormal() {}

int clEnemyHitNormal::Start(int item) { return 0; }

unsigned char clEnemyHitNormal::IsBlocking() { return 0; }

unsigned char clEnemyHitNormal::LocksSteering() { return 0; }

void clEnemyHitNormal::Update() {}

clEnemyHitSmall::~clEnemyHitSmall() {}

int clEnemyHitSmall::Start(int item) {
    timer = 30;
    return 30;
}

unsigned char clEnemyHitSmall::IsBlocking() { return 0; }

unsigned char clEnemyHitSmall::LocksSteering() { return 0; }

/* Rolls to g_enemyHitSmallAngle and back over 30 frames. */
void clEnemyHitSmall::Update() {
    float x = (float)(30 - timer);
    float f;
    if (x < 15.0f) {
        f = x / 15.0f;
    } else {
        f = (15.0f - (x - 15.0f)) / 15.0f;
    }
    float ang = g_enemyHitSmallAngle * f;
    rot.RotateX(ang);
    LiftForRoll(ang);
}

clEnemyHitMedium::~clEnemyHitMedium() {}

int clEnemyHitMedium::Start(int item) {
    timer = 60;
    return 60;
}

unsigned char clEnemyHitMedium::IsBlocking() { return 0; }

unsigned char clEnemyHitMedium::LocksSteering() { return 0; }

/* One roll of g_enemyHitMediumAngle over 60 frames (Large: 720 degrees over 90). */
void clEnemyHitMedium::Update() {
    float ang = g_enemyHitMediumAngle * ((float)(60 - timer) / 60.0f);
    rot.RotateX(ang);
    LiftForRoll(ang);
}

clEnemyHitLarge::~clEnemyHitLarge() {}

int clEnemyHitLarge::Start(int item) {
    timer = 90;
    return 90;
}

unsigned char clEnemyHitLarge::IsBlocking() { return 0; }

unsigned char clEnemyHitLarge::LocksSteering() { return 0; }

void clEnemyHitLarge::Update() {
    float ang = g_enemyHitLargeAngle * ((float)(90 - timer) / 90.0f);
    rot.RotateX(ang);
    LiftForRoll(ang);
}

clEnemyHitFuttobi::~clEnemyHitFuttobi() {}

int clEnemyHitFuttobi::Start(int item) {
    timer = 60;
    return 60;
}

unsigned char clEnemyHitFuttobi::IsBlocking() { return 1; }

unsigned char clEnemyHitFuttobi::LocksSteering() { return 0; }

/* Thrown up in an arc 70 high while rolling a full turn, over 60 frames. */
void clEnemyHitFuttobi::Update() {
    float angle = g_enemyHitFuttobiAngle;
    float f = (1.0f / 60.0f) * (float)(60 - timer);
    rot.RotateX(angle * f);
    trans.SetTranslation(0.0f, Scaled(sinf(Scaled(f, MTXDegToRad(180.0f))), 70.0f), 0.0f);
}

clEnemyHitGaraga::~clEnemyHitGaraga() {}

int clEnemyHitGaraga::Start(int item) {
    this->item = item;
    timer = EnemyItemTable::Get()->GetDuration(item);
    return timer;
}

unsigned char clEnemyHitGaraga::IsBlocking() { return 1; }

unsigned char clEnemyHitGaraga::LocksSteering() { return 0; }

/* Spins and shrinks (to 0.2) while lifted up to 16 for the item's duration;
 * the last 10 frames set it down again. */
void clEnemyHitGaraga::Update() {
    float k = g_enemyHitGaragaAngle; /* the whole turn over the item's duration */
    int d = EnemyItemTable::Get()->GetDuration(item);
    int e = d - timer;
    float scale = 1.0f;
    float h;
    float ang = (1.0f / (float)d) * (float)e * k;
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
    rot.RotateY(ang);
    rot.Scale(scale);
    MoveTo(0.0f, h, 0.0f);
}

clEnemyHitPress::~clEnemyHitPress() {}

int clEnemyHitPress::Start(int item) {
    timer = 30;
    return 30;
}

unsigned char clEnemyHitPress::IsBlocking() { return 1; }

unsigned char clEnemyHitPress::LocksSteering() { return 0; }

/* Pressed flat (height 0.2 growing back to 1, a little wider) over 30 frames.
 * Only the first stage can run: the timer starts at 30, so e never reaches 30,
 * and the third test repeats e < 30 (probably meant 70). */
void clEnemyHitPress::Update() {
    int e = 30 - timer;
    if (e < 30) {
        rot.m[1][1] = Lerp(0.2f, 1.0f, (1.0f / 30.0f) * (float)(30 - e));
        float sideScale = Lerp(1.0f, 1.2f, Mul2((float)e, 1.0f / 30.0f));
        rot.m[0][0] = sideScale;
        rot.m[2][2] = sideScale;
    } else if (e < 50) {
        rot.m[1][1] = Lerp(0.2f, 1.2f, 0.05f * (float)(e - 30));
        float sideScale = Lerp(0.8f, 1.2f, 0.05f * (float)(50 - e));
        rot.m[0][0] = sideScale;
        rot.m[2][2] = sideScale;
    } else if (e < 30) {
        rot.m[1][1] = Lerp(1.0f, 1.2f, -0.05f * (float)(30 - e));
        float sideScale = Lerp(0.8f, 1.0f, -0.05f * (float)(e - 50));
        rot.m[0][0] = sideScale;
        rot.m[2][2] = sideScale;
    }
}

clEnemyHitAir::~clEnemyHitAir() {}

int clEnemyHitAir::Start(int item) {
    timer = 60000;
    return 60000;
}

unsigned char clEnemyHitAir::IsBlocking() { return 1; }

unsigned char clEnemyHitAir::LocksSteering() { return 0; }

void clEnemyHitAir::Update() {}

clEnemyHitSlip::~clEnemyHitSlip() {}

int clEnemyHitSlip::Start(int item) {
    timer = 60;
    return 60;
}

unsigned char clEnemyHitSlip::IsBlocking() { return 0; }

unsigned char clEnemyHitSlip::LocksSteering() { return 1; }

/* Spins round g_enemyHitSlipAngle over 60 frames. */
void clEnemyHitSlip::Update() {
    float ang = (1.0f / 60.0f) * (g_enemyHitSlipAngle * (float)(60 - timer));
    rot.RotateY(ang);
}

clEnemyHitTornado::~clEnemyHitTornado() {}

/* clEnemyHitTornado::phase */
enum EnemyTornadoPhase { TORNADO_OVER = -1, TORNADO_RISE, TORNADO_DROP, TORNADO_GROW };

int clEnemyHitTornado::Start(int item) {
    timer = 120;
    phase = TORNADO_RISE;
    return 120;
}

unsigned char clEnemyHitTornado::IsBlocking() { return 1; }

unsigned char clEnemyHitTornado::LocksSteering() { return 0; }

/* Carried up in a spiral to 50 over 90 frames, dropped in 15, then grows
 * from half height back to full in 15. */
void clEnemyHitTornado::Update() {
    int e = 120 - timer;
    if (phase == TORNADO_RISE) {
        float f = (float)e / 90.0f;
        float angle = MTXDegToRad(180.0f);
        angle *= f;
        float spin = MTXDegToRad(2160.0f);
        spin *= f;
        float r = 20.0f * sinf(angle);
        float sn = sinf(spin);
        float cs = cosf(spin);
        MoveTo(r * sn, 50.0f * f, r * cs);
        if (e >= 90) {
            phase = TORNADO_DROP;
            MoveTo(0.0f, 50.0f, 0.0f);
        }
    } else if (phase == TORNADO_DROP) {
        float angle = MTXDegToRad(90.0f);
        angle *= (float)(e - 90) / 15.0f;
        MoveTo(0.0f, 50.0f * cosf(angle), 0.0f);
        if (e >= 105) {
            phase = TORNADO_GROW;
            MoveTo(0.0f, 0.0f, 0.0f);
        }
    } else if (phase == TORNADO_GROW) {
        float yScale = 0.5f;
        float base = yScale;
        yScale *= (float)(e - 105) / 15.0f;
        yScale += base;
        rot.m[1][1] = yScale;
        if (e >= 120) {
            rot.m[1][1] = 1.0f;
            phase = TORNADO_OVER;
        }
    }
}

clEnemyHitJump::~clEnemyHitJump() {}

int clEnemyHitJump::Start(int item) {
    timer = 20;
    return 20;
}

unsigned char clEnemyHitJump::IsBlocking() { return 0; }

unsigned char clEnemyHitJump::LocksSteering() { return 0; }

/* A hop 5 high over 20 frames. */
void clEnemyHitJump::Update() {
    trans.SetTranslation(0.0f, Scaled(sinf(DegToRad(180.0f) * ((float)(20 - timer) / 20.0f)), 5.0f), 0.0f);
}

/* Creates one action for every hit posture and indexes them by posture. */
HitPostureMgr::HitPostureMgr(KartDriver *kart, KartVisual *effect) {
    EnemyItemTable::Get();
    this->kart = kart;
    this->effect = effect;
    state = POSTURE_NORMAL;
    hold = 0;
    unused18 = 0;
    scale = 1.0f;
    cur = 0;
    unused08 = 0;
    item = 0;
    timer = 0;
    savedItem = 0;
    unused2C = 0;
    rot.Identity();
    trans.Identity();
    normal.reset(new clEnemyHitNormal);
    small.reset(new clEnemyHitSmall);
    medium.reset(new clEnemyHitMedium);
    large.reset(new clEnemyHitLarge);
    futtobi.reset(new clEnemyHitFuttobi);
    garaga.reset(new clEnemyHitGaraga);
    press.reset(new clEnemyHitPress);
    air.reset(new clEnemyHitAir);
    slip.reset(new clEnemyHitSlip);
    tornado.reset(new clEnemyHitTornado);
    jump.reset(new clEnemyHitJump);
    for (int i = 0; i < POSTURE_COUNT; i++) {
        actions[i] = 0;
    }
    actions[POSTURE_NORMAL] = normal.get();
    actions[POSTURE_SMALL] = small.get();
    actions[POSTURE_MEDIUM] = medium.get();
    actions[POSTURE_LARGE] = large.get();
    actions[POSTURE_FUTTOBI] = futtobi.get();
    actions[POSTURE_GARAGA] = garaga.get();
    actions[POSTURE_PRESS] = press.get();
    actions[POSTURE_AIR] = air.get();
    actions[POSTURE_SLIP] = slip.get();
    actions[POSTURE_TORNADO] = tornado.get();
    actions[POSTURE_JUMP] = jump.get();
    for (int i = 0; i < 3; i++) {
        push[i] = 0.0f;
    }
}

HitPostureMgr::~HitPostureMgr() { EnemyItemTable::Release(); }

/* Once a frame: runs the current posture until its timer ends, and ends the
 * item effect when the item's timer does. A kart that was hit while held
 * (POSTURE_AIR) is pressed flat once it is let go, for the item's duration + 30. */
void HitPostureMgr::Update() {
    rot.Identity();
    trans.Identity();
    if (state == POSTURE_AIR && !hold) {
        state = POSTURE_PRESS;
        cur = press.get();
        cur->Start(0);
        timer = EnemyItemTable::Get()->GetDuration(savedItem);
        timer += 30;
        savedItem = 0;
    }
    clEnemyHitPostureInterface *a = cur;
    if (a) {
        int active = 0;
        a->rot.Identity();
        a->trans.Identity();
        if (a->timer > 0) {
            a->Update();
            a->timer--;
            active = 1;
        }
        rot.Set(cur->rot);
        trans.Set(cur->trans);
        if (!(unsigned char)active) {
            kart->itemBus->slipYawRate = 0.0f;
            cur = 0;
            state = POSTURE_NORMAL;
        }
    }
    if (timer > 0) {
        timer--;
        if (timer <= 0) {
            ClearItem();
        }
    }
    for (int i = 0; i < 3; i++) {
        push[i] = 0.0f;
    }
}

Matrix44 *HitPostureMgr::GetRotMatrix() { return &rot; }

Matrix44 *HitPostureMgr::GetTransMatrix() { return &trans; }

int HitPostureMgr::GetState() { return state; }

unsigned char HitPostureMgr::IsBlocking() const {
    if (cur) {
        return cur->IsBlocking();
    }
    return 0;
}

unsigned char HitPostureMgr::LocksSteering() const {
    if (cur) {
        return cur->LocksSteering();
    }
    return 0;
}

float HitPostureMgr::GetScale() { return scale; }

float *HitPostureMgr::GetPush() { return push; }

/* Starts a posture with no item (only when no item effect is running). The
 * posture's item is set to ITEM_HAMMER_M all the same, so when its timer ends
 * ClearItem clears that item's event and visual, which were never set. */
inline void HitPostureMgr::ForceAction(int state) {
    if (item == 0) {
        ItemEffectBus *bus = kart->itemBus;
        EnemyItemTable::Get();
        this->state = state;
        cur = actions[state];
        int t = cur->Start(item);
        if (state == POSTURE_SLIP) {
            bus->slipYawRate = g_enemyHitSlipAngle / 60.0f;
        }
        item = ITEM_HAMMER_M;
        timer = t;
    }
}

void HitPostureMgr::ForcePosture(int state) {
    if (state <= POSTURE_NORMAL || state >= POSTURE_COUNT || state == POSTURE_AIR) {
        return;
    }
    ForceAction(state);
}

/* A computer kart struck by item: starts the item's effect, its posture from
 * EnemyItemTable and, for items with push-back, a push of 6 along the other
 * object's velocity. While held the kart only waits in POSTURE_AIR.
 * Ignored unless the kart is in POSTURE_NORMAL. */
void HitPostureMgr::ApplyItemHit(int item, ItemObject *other) {
    if (state != POSTURE_NORMAL) {
        return;
    }
    if (this->item != 0) {
        ClearItem();
    }
    this->item = item;
    if (item <= 0 || item >= ITEM_COUNT) {
        this->item = 0;
        return;
    }
    ItemEffectBus *bus = kart->itemBus;
    bus->ApplyItemEventSet(this->item, 0);
    effect->SetSecondaryItemVisual(this->item, 1);
    if (item == ITEM_BOSS_GARAGA || item == ITEM_BOSS_GARAGA_ALIAS) {
        bus->OrMask(ITEMFX_SPIN);
    }
    if (hold) {
        state = POSTURE_AIR;
        savedItem = this->item;
        cur = air.get();
        cur->Start(0);
        return;
    }
    EnemyItemTable *tbl = EnemyItemTable::Get();
    if (tbl->HasPushBack(this->item) && other) {
        Vec v;
        Vec3_Copy(&v, &other->velocity);
        Vec raw = v;
        Vec3_NormalizeOrForward(&v, &raw);
        Vec3_Scale(6.0f, &v, &v);
        push[0] = -v.x;
        push[1] = -v.y;
        push[2] = -v.z;
    }
    int st = tbl->GetPosture(this->item);
    state = st;
    cur = actions[st];
    int t = cur->Start(this->item);
    if (st == POSTURE_SLIP) {
        bus->slipYawRate = g_enemyHitSlipAngle / 60.0f;
    }
    timer = tbl->GetDuration(this->item);
    if (this->item != ITEM_BOSS_GARAGA && this->item != ITEM_BOSS_GARAGA_ALIAS) {
        timer += t;
    }
}

void HitPostureMgr::SetHold(int hold) { this->hold = hold; }

/* Ends the item's effect and visual. */
void HitPostureMgr::ClearItem() {
    ItemEffectBus *bus = kart->itemBus;
    bus->ApplyItemEventClear(item);
    effect->ClearItemVisual(item);
    item = 0;
    timer = 0;
    scale = 1.0f;
    bus->ClearMask(ITEMFX_SPIN);
}

/* ------------------------------------------------------------------------ */
/* The driving after an item hit (EnemyItemTable's drive types)            */
/* ------------------------------------------------------------------------ */

extern "C" {
extern const int kEnemyPostureDurations[POSTURE_COUNT] = {0, 30, 60, 90, 60, 0, 30, 0, 1, 120, 0};

}

DriveBehavior::DriveBehavior(KartDriver *owner, KartVisual *visual) : queue(1) {
    this->owner = owner;
    this->visual = visual;
    EnemyItemTable::Get();
    direction = 0;
    itemLocked = 0;
    noJump = 0;
    yawBias = 0.0f;
    speedFactor = 1.0f;
    turnStep = g_enemyDriveTurnStep;
    item = 0;
    remaining = 0;
    mtx.Identity();
}

DriveBehavior::~DriveBehavior() { EnemyItemTable::Release(); }

/* Once a frame: applies the current drive step and moves to the next queued
 * one when it ends. */
void DriveBehavior::Update() {
    mtx.Identity();
    ApplyDriveType(item);
    if (remaining > 0) {
        --remaining;
        if (remaining <= 0) {
            queue.pop_front();
            if (queue.size() == 0) {
                remaining = 0;
                item = 0;
            } else {
                remaining = queue.front().duration;
                item = queue.front().item;
                switch (EnemyItemTable::Get()->GetDriveType(item)) {
                case DRIVE_WEAVE:
                case DRIVE_WEAVE_B:
                    direction = 1;
                    yawBias = 0.0f;
                    turnStep = g_enemyDriveTurnStep;
                    break;
                case DRIVE_VEER_20:
                    yawBias = g_enemyVeer20Yaw;
                    break;
                case DRIVE_VEER_40:
                    yawBias = g_enemyVeer40Yaw;
                    break;
                case DRIVE_SHRINK:
                    break;
                case DRIVE_SQUASH:
                    phase = 0.0f;
                    break;
                }
            }
        }
    }
}

Matrix44 *DriveBehavior::GetMatrix() { return &mtx; }

unsigned char DriveBehavior::IsItemLocked() { return itemLocked; }

unsigned char DriveBehavior::IsNoJump() { return noJump; }

float DriveBehavior::GetYawBias() { return yawBias; }

float DriveBehavior::GetTurnStep() { return turnStep; }

float DriveBehavior::GetSpeedFactor() { return speedFactor; }

unsigned char DriveBehavior::ShouldJump() { return jump; }

/* Replaces the queue with two steps: a plain one lasting the posture's time
 * (kEnemyPostureDurations), then the item's drive type for its duration. */
void DriveBehavior::QueueItemReaction(int id) {
    if (item != 0) {
        remaining = 0;
        item = 0;
        queue.clear();
    }
    if (remaining <= 0 && item == 0) {
        DriveStep q;
        DriveStep p;
        switch (EnemyItemTable::Get()->GetDriveType(id)) {
        case DRIVE_WEAVE:
        case DRIVE_WEAVE_B:
            direction = 1;
            yawBias = 0.0f;
            turnStep = g_enemyDriveTurnStep;
            break;
        case DRIVE_VEER_20:
            yawBias = g_enemyVeer20Yaw;
            break;
        case DRIVE_VEER_40:
            yawBias = g_enemyVeer40Yaw;
            break;
        case DRIVE_SQUASH:
            phase = 0.0f;
            break;
        case DRIVE_SHRINK:
            break;
        }
        p.duration = EnemyItemTable::Get()->GetDuration(id);
        p.item = id;
        queue.push_front(p);
        q.duration = kEnemyPostureDurations[EnemyItemTable::Get()->GetPosture(id)];
        q.item = 0;
        queue.push_front(q);
        remaining = q.duration;
        item = q.item;
    }
}

/* The next yaw of a weave between -limit and limit. */
inline float DriveBehavior::Weave(float limit, float step) {
    float current = yawBias;
    if (current > limit) {
        direction = -1;
    }
    if (current < -limit) {
        direction = 1;
    }
    return step * direction + yawBias;
}

/* Sets this frame's yaw bias, scale matrix, item lock, no-jump and jump flags
 * and speed factor from the item's drive type. The yaw bias set when a step
 * starts is set again here every frame, to the same value for the veer steps
 * (the weave steps build on it). */
void DriveBehavior::ApplyDriveType(int item) {
    float yaw;
    float turnStep = g_enemyDriveTurnStep;
    yaw = 0.0f;
    float limit = g_enemyWeaveLimit;
    float step = g_enemyWeaveStep;
    switch (EnemyItemTable::Get()->GetDriveType(item)) {
    case DRIVE_WEAVE: 
        yaw = Weave(limit, step);
        break;
    case DRIVE_WEAVE_B: 
        yaw = Weave(limit, step);
        break;
    case DRIVE_VEER_20:
        yaw = g_enemyVeer20Yaw;
        break;
    case DRIVE_VEER_40:
        yaw = g_enemyVeer40Yaw;
        break;
    case DRIVE_WEAVE_KEEP: 
        yaw = Weave(limit, step);
        break;
    case DRIVE_ITEM_LOCK:
        itemLocked = 1;
        break;
    case DRIVE_NO_JUMP:
        noJump = 1;
        break;
    case DRIVE_SHRINK:
        for (int i = 0; i < 3; i++) {
            mtx.m[i][i] = 0.75f;
        }
        break;
    case DRIVE_SQUASH: {
        phase += 1.0f / 120.0f;
        if (phase > 1.0f) {
            phase -= 1.0f;
        }
        float wave = sinf(MTXDegToRad(180.0f) * phase);
        float first = 1.1f * wave + 0.1f;
        wave = 1.0f - wave;
        wave = 1.1f * wave + 0.1f;
        mtx.m[0][0] = first;
        mtx.m[1][1] = wave;
        break;
    }
    case DRIVE_JUMP:
        if (!jump) {
            jump = 1;
        }
        break;
    default:
        direction = 0;
        itemLocked = 0;
        noJump = 0;
        yawBias = 0.0f;
        this->turnStep = g_enemyDriveTurnStep;
        if (jump) {
            jump = 0;
        }
        break;
    }
    yawBias = yaw;
    this->turnStep = turnStep;
    speedFactor = EnemyItemTable::Get()->GetDriveParam(item);
}

/* ------------------------------------------------------------------------ */
/* Tuning values, initialised at run time by __sinit.                       */
/* ------------------------------------------------------------------------ */

/* g_enemyUnusedAngle*: set up like the others, never read. Every value is a round number of degrees (45, 360, 720, 15, 0.8, ...).
 * Going through an inline function is what makes the compiler initialise
 * them at run time; the product itself is folded. */

extern "C" {
extern const float g_enemyHitSmallAngle = DegToRad(45.0f);
extern const float g_enemyHitMediumAngle = DegToRad(360.0f);
extern const float g_enemyHitLargeAngle = DegToRad(720.0f);
extern const float g_enemyHitFuttobiAngle = DegToRad(360.0f);
extern const float g_enemyUnusedAngle360 = DegToRad(360.0f);
extern const float g_enemyHitGaragaAngle = DegToRad(1440.0f);
extern const float g_enemyHitSlipAngle = DegToRad(720.0f);
extern const float g_enemyWeaveLimit = DegToRad(15.0f);
extern const float g_enemyWeaveStep = DegToRad(0.8f);
extern const float g_enemyUnusedAngle8 = DegToRad(8.0f);
extern const float g_enemyUnusedAngle0_8 = DegToRad(0.8f);
extern const float g_enemyVeer20Yaw = DegToRad(20.0f);
extern const float g_enemyVeer40Yaw = DegToRad(40.0f);
extern const float g_enemyDriveTurnStep = DegToRad(0.0f);
extern const float g_enemyUnusedAngle5 = DegToRad(5.0f);
}
