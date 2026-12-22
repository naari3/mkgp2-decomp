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
 * it is defined in (this file, <deque>, game/SteerPtr.h, <cdeque>), which
 * gives the target's .text order with no reorder tool.
 */
#include <deque>

#include "game/types/Vec3f.h"

extern "C" {
double sin(double);
double cos(double);

void Vec3_Copy(Vec3f *dst, const Vec3f *src);
void Vec3_Normalize_SafeXZY(Vec3f *dst, const Vec3f *src);
void Vec3_Scale(float s, Vec3f *dst, const Vec3f *src);

void *EnemyItemTable_Get(void);
void EnemyItemTable_Release(void);
int EnemyItemTable_HasPushBack(void *tbl, int item);
int EnemyItemTable_GetDriveType(void *tbl, int idx);
float EnemyItemTable_GetDriveParam(void *tbl, int idx);
int EnemyItemTable_GetPosture(void *tbl, int item);
int EnemyItemTable_GetDuration(void *tbl, int item);

extern const float lbl_806DA2D0, lbl_806DA2D4, lbl_806DA2DC;
extern const float lbl_806DA30C;

/* Tuning values, set up by the static initializer at the end of the file. */
extern const float g_enemyHitSmallAngle, g_enemyHitMediumAngle, g_enemyHitLargeAngle, g_enemyHitFuttobiAngle, clEnemyHitPosture_bss_806D18D8;
extern const float g_enemyHitGaragaScale, g_enemyHitSlipAngle, g_enemyWeaveLimit, g_enemyWeaveStep, clEnemyHitPosture_bss_806D18EC;
extern const float clEnemyHitPosture_bss_806D18F0, g_enemyDriveType5Speed, g_enemyDriveType6Speed, g_enemyDriveType34Accel, clEnemyHitPosture_bss_806D1900;
}

/* ------------------------------------------------------------------------ */
/* Hit postures                                                             */
/* ------------------------------------------------------------------------ */

#include "game/ItemEffectBusPrivate.h"
#include "game/types/KartDriver.h"

extern "C" {
void ItemEffectBus_ApplyItemEventClear(ItemEffectBus *bus, int item);
void ItemEffectBus_ApplyItemEventSet(ItemEffectBus *bus, int item, int arg);
void ItemEffectBus_ClearMask(ItemEffectBus *bus, unsigned long long mask);
void ItemEffectBus_OrMask(ItemEffectBus *bus, unsigned long long mask);
void TornadoEffect_ApplyItemVisual_Primary(void *effect, int item);
void TornadoEffect_ApplyItemVisual_Secondary(void *effect, int item, int on);

extern const float kEnemyKartExtent[3] = {9.6f, 9.6f, 12.0f};
}

struct Mtx44f {
    float m[4][4];

    void Identity() {
        int i, j;
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 4; j++) {
                m[i][j] = 0.0f;
            }
        }
        m[0][0] = m[1][1] = m[2][2] = m[3][3] = 1.0f;
    }

    void Init() {
        int i;
        for (i = 0; i < 16; i++) {
            (&m[0][0])[i] = 0.0f;
        }
        m[0][0] = m[1][1] = m[2][2] = m[3][3] = 1.0f;
    }

    void SetTrans(float x, float y, float z) {
        m[3][0] = x;
        m[3][1] = y;
        m[3][2] = z;
    }

    void Copy(const Mtx44f &o) {
        int i, j;
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 4; j++) {
                m[i][j] = o.m[i][j];
            }
        }
    }

    void RotX(float a) {
        float c;
        float s;
        Identity();
        c = cos(a);
        s = sin(a);
        m[2][2] = c;
        m[2][1] = -s;
        m[1][2] = s;
        m[1][1] = c;
    }

    void RotY(float a) {
        float c;
        float s;
        Identity();
        c = cos(a);
        s = sin(a);
        m[0][0] = c;
        m[0][2] = -s;
        m[2][0] = s;
        m[2][2] = c;
    }

    void Mul(const Mtx44f &b) {
        float r[16];
        float *t = r;
        int j;
        int n;
        int i;
        n = 0;
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 4; j++) {
                float s = (&m[0][0])[n + 0] * (&b.m[0][0])[j];
                s += (&m[0][0])[n + 1] * (&b.m[0][0])[4 + j];
                s += (&m[0][0])[n + 2] * (&b.m[0][0])[8 + j];
                s += (&m[0][0])[n + 3] * (&b.m[0][0])[12 + j];
                t[n + j] = s;
            }
            n += 4;
        }
        for (i = 0; i < 16; i++) {
            (&m[0][0])[i] = t[i];
        }
    }
};

class clEnemyHitPostureInterface {
public:
    clEnemyHitPostureInterface() : timer(0), scale(0.0f) {
        rot.Init();
        trans.Init();
    }
    virtual ~clEnemyHitPostureInterface();
    virtual int Start(int item) = 0;
    virtual int IsBlocking() = 0;
    virtual int IsDone() = 0;
    virtual void Update() = 0;

    Mtx44f rot;
    Mtx44f trans;
    int arg;
    int timer;
    float scale;
};

#define ENEMY_HIT_POSTURE(name)               \
    class name : public clEnemyHitPostureInterface { \
    public:                                   \
        name() {}                             \
        virtual ~name();                      \
        virtual int Start(int item);          \
        virtual int IsBlocking();             \
        virtual int IsDone();                 \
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
    virtual int IsBlocking();
    virtual int IsDone();
    virtual void Update();

    int phase;
};

ENEMY_HIT_POSTURE(clEnemyHitJump)

#include "game/SteerPtr.h"

class SteerMgr {
public:
    SteerMgr(KartDriver *kart, void *effect);
    ~SteerMgr();

    KartDriver *kart;
    void *effect;
    int pad08;
    int state;
    unsigned char hold;
    int pad14;
    int pad18;
    float push[3];
    int savedItem;
    int pad2C;
    int item;
    int timer;
    float scale;
    Mtx44f rot;
    Mtx44f trans;
    clEnemyHitPostureInterface *cur;
    clEnemyHitPostureInterface *actions[11];
    SteerPtr<clEnemyHitNormal> a0;
    SteerPtr<clEnemyHitSmall> a1;
    SteerPtr<clEnemyHitMedium> a2;
    SteerPtr<clEnemyHitLarge> a3;
    SteerPtr<clEnemyHitFuttobi> a4;
    SteerPtr<clEnemyHitGaraga> a5;
    SteerPtr<clEnemyHitPress> a6;
    SteerPtr<clEnemyHitAir> a7;
    SteerPtr<clEnemyHitSlip> a8;
    SteerPtr<clEnemyHitTornado> a9;
    SteerPtr<clEnemyHitJump> a10;
};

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

int clEnemyHitNormal::IsBlocking() { return 0; }

int clEnemyHitNormal::IsDone() { return 0; }

void clEnemyHitNormal::Update() {}

clEnemyHitSmall::~clEnemyHitSmall() {}

int clEnemyHitSmall::Start(int item) {
    this->timer = 30;
    return 30;
}

int clEnemyHitSmall::IsBlocking() { return 0; }

int clEnemyHitSmall::IsDone() { return 0; }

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
    {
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
            this->trans.m[3][0] = 0.0f;
            this->trans.m[3][1] = __fabs(h * sv);
            this->trans.m[3][2] = 0.0f;
        } else {
            this->trans.m[3][0] = 0.0f;
            this->trans.m[3][1] = h;
            this->trans.m[3][2] = 0.0f;
        }
    }
}

clEnemyHitMedium::~clEnemyHitMedium() {}

int clEnemyHitMedium::Start(int item) {
    this->timer = 60;
    return 60;
}

int clEnemyHitMedium::IsBlocking() { return 0; }

int clEnemyHitMedium::IsDone() { return 0; }

void clEnemyHitMedium::Update() {
    Mtx44f m;
    float ang = g_enemyHitMediumAngle * ((float)(60 - this->timer) / 60.0f);
    m.RotX(ang);
    m.Mul(this->rot);
    this->rot = m;
    {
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
            this->trans.m[3][0] = 0.0f;
            this->trans.m[3][1] = __fabs(h * sv);
            this->trans.m[3][2] = 0.0f;
        } else {
            this->trans.m[3][0] = 0.0f;
            this->trans.m[3][1] = h;
            this->trans.m[3][2] = 0.0f;
        }
    }
}

clEnemyHitLarge::~clEnemyHitLarge() {}

int clEnemyHitLarge::Start(int item) {
    this->timer = 90;
    return 90;
}

int clEnemyHitLarge::IsBlocking() { return 0; }

int clEnemyHitLarge::IsDone() { return 0; }

void clEnemyHitLarge::Update() {
    Mtx44f m;
    float ang = g_enemyHitLargeAngle * ((float)(90 - this->timer) / 90.0f);
    m.RotX(ang);
    m.Mul(this->rot);
    this->rot = m;
    {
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
            this->trans.m[3][0] = 0.0f;
            this->trans.m[3][1] = __fabs(h * sv);
            this->trans.m[3][2] = 0.0f;
        } else {
            this->trans.m[3][0] = 0.0f;
            this->trans.m[3][1] = h;
            this->trans.m[3][2] = 0.0f;
        }
    }
}

clEnemyHitFuttobi::~clEnemyHitFuttobi() {}

int clEnemyHitFuttobi::Start(int item) {
    this->timer = 60;
    return 60;
}

int clEnemyHitFuttobi::IsBlocking() { return 1; }

int clEnemyHitFuttobi::IsDone() { return 0; }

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
    this->arg = item;
    this->timer = EnemyItemTable_GetDuration(EnemyItemTable_Get(), item);
    return this->timer;
}

int clEnemyHitGaraga::IsBlocking() { return 1; }

int clEnemyHitGaraga::IsDone() { return 0; }

void clEnemyHitGaraga::Update() {
    float k = g_enemyHitGaragaScale;
    int d = EnemyItemTable_GetDuration(EnemyItemTable_Get(), this->arg);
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

int clEnemyHitPress::IsBlocking() { return 1; }

int clEnemyHitPress::IsDone() { return 0; }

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

int clEnemyHitAir::IsBlocking() { return 1; }

int clEnemyHitAir::IsDone() { return 0; }

void clEnemyHitAir::Update() {}

clEnemyHitSlip::~clEnemyHitSlip() {}

int clEnemyHitSlip::Start(int item) {
    this->timer = 60;
    return 60;
}

int clEnemyHitSlip::IsBlocking() { return 0; }

int clEnemyHitSlip::IsDone() { return 1; }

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

int clEnemyHitTornado::IsBlocking() { return 1; }

int clEnemyHitTornado::IsDone() { return 0; }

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
        spin = lbl_806DA30C;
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

int clEnemyHitJump::IsBlocking() { return 0; }

int clEnemyHitJump::IsDone() { return 0; }

/* --- steering actions --- */

void clEnemyHitJump::Update() {
    float s = sin(Mul2((float)(20 - this->timer) / 20.0f, 3.1415927f));
    this->trans.SetTrans(0.0f, Scaled(s, 5.0f), 0.0f);
}

SteerMgr::SteerMgr(KartDriver *kart, void *effect) {
    int i;
    EnemyItemTable_Get();
    this->kart = kart;
    this->effect = effect;
    state = 0;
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

extern "C" {

void SteerMgr_ClearItem(SteerMgr *self);

void SteerMgr_Update(SteerMgr *self) {
    clEnemyHitPostureInterface *a;
    self->rot.Identity();
    self->trans.Identity();
    if (self->state == 7 && !self->hold) {
        self->state = 6;
        self->cur = self->a6.p;
        self->cur->Start(0);
        self->timer = EnemyItemTable_GetDuration(EnemyItemTable_Get(), self->savedItem);
        self->timer += 30;
        self->savedItem = 0;
    }
    a = self->cur;
    if (a) {
        int active = 0;
        a->rot.Identity();
        a->trans.Identity();
        if (a->timer > 0) {
            a->Update();
            a->timer--;
            active = 1;
        }
        self->rot.Copy(self->cur->rot);
        self->trans.Copy(self->cur->trans);
        if (!(unsigned char)active) {
            self->kart->itemBus->timer28 = 0.0f;
            self->cur = 0;
            self->state = 0;
        }
    }
    if (self->timer > 0) {
        self->timer--;
        if (self->timer <= 0) {
            SteerMgr_ClearItem(self);
        }
    }
    self->push[0] = 0.0f;
    self->push[1] = 0.0f;
    self->push[2] = 0.0f;
}

Mtx44f *SteerMgr_GetRotMatrix(SteerMgr *self) {
    return &self->rot;
}

Mtx44f *SteerMgr_GetTransMatrix(SteerMgr *self) {
    return &self->trans;
}

int SteerMgr_GetState(SteerMgr *self) {
    return self->state;
}

int SteerMgr_IsBlocking(const SteerMgr *self) {
    if (self->cur) {
        return self->cur->IsBlocking();
    }
    return 0;
}

int SteerMgr_IsDone(const SteerMgr *self) {
    clEnemyHitPostureInterface *a = self->cur;
    if (a) {
        return a->IsDone();
    }
    return 0;
}

float SteerMgr_GetScale(SteerMgr *self) {
    return self->scale;
}

float *SteerMgr_GetPush(SteerMgr *self) {
    return self->push;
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
            if (state == 8) {
                bus->timer28 = g_enemyHitSlipAngle / 60.0f;
            }
            self->item = 2;
            self->timer = t;
    }
}

void SteerMgr_ForcePosture(SteerMgr *self, int state) {
    if (state <= 0 || state >= 11 || state == 7) {
        return;
    }
    ForceAction(self, state);
}

void SteerMgr_ApplyItemHit(SteerMgr *self, int item, char *other) {
    ItemEffectBus *bus;
    void *tbl;
    int st;
    int t;
    if (self->state != 0) {
        return;
    }
    if (self->item != 0) {
        SteerMgr_ClearItem(self);
    }
    self->item = item;
    if (item <= 0 || item >= 0x115) {
        self->item = 0;
        return;
    }
    bus = self->kart->itemBus;
    ItemEffectBus_ApplyItemEventSet(bus, self->item, 0);
    TornadoEffect_ApplyItemVisual_Secondary(self->effect, self->item, 1);
    if (item == 0x6b || item == 0x102) {
        ItemEffectBus_OrMask(bus, 0x20000000000ULL);
    }
    if (self->hold) {
        self->state = 7;
        self->savedItem = self->item;
        self->cur = self->a7.p;
        self->cur->Start(0);
        return;
    }
    tbl = EnemyItemTable_Get();
    if (EnemyItemTable_HasPushBack(tbl, self->item) && other) {
        Vec3f v;
        Vec3_Copy(&v, (Vec3f *)(other + 0xb8));
        Vec3f tmp = v;
        Vec3_Normalize_SafeXZY(&v, &tmp);
        Vec3_Scale(6.0f, &v, &v);
        self->push[0] = -v.x;
        self->push[1] = -v.y;
        self->push[2] = -v.z;
    }
    st = EnemyItemTable_GetPosture(tbl, self->item);
    self->state = st;
    self->cur = self->actions[st];
    t = self->cur->Start(self->item);
    if (st == 8) {
        bus->timer28 = g_enemyHitSlipAngle / 60.0f;
    }
    self->timer = EnemyItemTable_GetDuration(tbl, self->item);
    if (self->item != 0x6b && self->item != 0x102) {
        self->timer += t;
    }
}

void SteerMgr_SetHold(SteerMgr *self, unsigned char hold) {
    self->hold = hold;
}

void SteerMgr_ClearItem(SteerMgr *self) {
    ItemEffectBus *bus = self->kart->itemBus;
    ItemEffectBus_ApplyItemEventClear(bus, self->item);
    TornadoEffect_ApplyItemVisual_Primary(self->effect, self->item);
    self->item = 0;
    self->timer = 0;
    self->scale = 1.0f;
    ItemEffectBus_ClearMask(bus, 0x20000000000ULL);
}

} /* extern "C" */

/* ------------------------------------------------------------------------ */
/* Waypoint behaviour                                                       */
/* ------------------------------------------------------------------------ */

struct DriveStep {
    int waypoint;
    int duration;
};

struct DriveMtx {
    float m[4][4];

    void Identity() {
        m[0][0] = lbl_806DA2D0; m[0][1] = lbl_806DA2D0; m[0][2] = lbl_806DA2D0; m[0][3] = lbl_806DA2D0;
        m[1][0] = lbl_806DA2D0; m[1][1] = lbl_806DA2D0; m[1][2] = lbl_806DA2D0; m[1][3] = lbl_806DA2D0;
        m[2][0] = lbl_806DA2D0; m[2][1] = lbl_806DA2D0; m[2][2] = lbl_806DA2D0; m[2][3] = lbl_806DA2D0;
        m[3][0] = lbl_806DA2D0; m[3][1] = lbl_806DA2D0; m[3][2] = lbl_806DA2D0; m[3][3] = lbl_806DA2D0;
        m[3][3] = lbl_806DA2DC;
        m[2][2] = lbl_806DA2DC;
        m[1][1] = lbl_806DA2DC;
        m[0][0] = lbl_806DA2DC;
    }
};

class DriveBehavior {
public:
    DriveBehavior(void *owner, void *path);
    ~DriveBehavior();

    void *owner;
    void *path;
    int waypoint;
    int remaining;
    int direction;
    unsigned char itemLocked;
    unsigned char flag15;
    float speedScale;
    float acceleration;
    float speedFactor;
    float phase;
    unsigned char flag28;
    unsigned char pad29[7];
    DriveMtx mtx;
    std::deque<DriveStep> queue;
};

extern "C" {
extern const int kEnemyPostureDurations[11] = {0, 30, 60, 90, 60, 0, 30, 0, 1, 120, 0};
void DriveBehavior_HandleWpType(DriveBehavior *self, int waypoint);
}

DriveBehavior::DriveBehavior(void *owner, void *path) : queue(1) {
    this->owner = owner;
    this->path = path;
    EnemyItemTable_Get();
    direction = 0;
    itemLocked = 0;
    flag15 = 0;
    speedScale = lbl_806DA2D0;
    speedFactor = lbl_806DA2DC;
    acceleration = g_enemyDriveType34Accel;
    waypoint = 0;
    remaining = 0;
    mtx.Identity();
}

DriveBehavior::~DriveBehavior() {
    EnemyItemTable_Release();
}

extern "C" void DriveBehavior_Update(DriveBehavior *self) {
    self->mtx.Identity();
    DriveBehavior_HandleWpType(self, self->waypoint);
    if (self->remaining > 0) {
        --self->remaining;
        if (self->remaining <= 0) {
            self->queue.pop_front();
            if (self->queue.size() == 0) {
                self->remaining = 0;
                self->waypoint = 0;
            } else {
                self->remaining = self->queue.front().duration;
                self->waypoint = self->queue.front().waypoint;
                switch (EnemyItemTable_GetDriveType(EnemyItemTable_Get(), self->waypoint)) {
                case 3:
                case 4:
                    self->direction = 1;
                    self->speedScale = lbl_806DA2D0;
                    self->acceleration = g_enemyDriveType34Accel;
                    break;
                case 5: self->speedScale = g_enemyDriveType5Speed; break;
                case 6: self->speedScale = g_enemyDriveType6Speed; break;
                case 10: break;
                case 11: self->phase = lbl_806DA2D0; break;
                }
            }
        }
    }
}

extern "C" DriveMtx *DriveBehavior_GetMatrix(DriveBehavior *self) {
    return &self->mtx;
}

extern "C" unsigned char PathFollower_IsItemLocked(DriveBehavior *self) {
    return self->itemLocked;
}

extern "C" unsigned char DriveBehavior_GetWpType9Flag(DriveBehavior *self) {
    return self->flag15;
}

extern "C" float DriveBehavior_GetSpeedScale(DriveBehavior *self) {
    return self->speedScale;
}

extern "C" float DriveBehavior_GetAcceleration(DriveBehavior *self) {
    return self->acceleration;
}

extern "C" float DriveBehavior_GetSpeedFactor(DriveBehavior *self) {
    return self->speedFactor;
}

extern "C" unsigned char DriveBehavior_ShouldSpin(DriveBehavior *self) {
    return self->flag28;
}

extern "C" void DriveBehavior_QueueItemReaction(DriveBehavior *self, int wp) {
    DriveStep q;
    DriveStep p;

    if (self->waypoint != 0) {
        self->remaining = 0;
        self->waypoint = 0;
        self->queue.clear();
    }
    if (self->remaining <= 0 && self->waypoint == 0) {
        switch (EnemyItemTable_GetDriveType(EnemyItemTable_Get(), wp)) {
        case 3:
        case 4:
            self->direction = 1;
            self->speedScale = 0.0f;
            self->acceleration = g_enemyDriveType34Accel;
            break;
        case 5:
            self->speedScale = g_enemyDriveType5Speed;
            break;
        case 6:
            self->speedScale = g_enemyDriveType6Speed;
            break;
        case 11:
            self->phase = 0.0f;
            break;
        case 10:
            break;
        }
        p.duration = EnemyItemTable_GetDuration(EnemyItemTable_Get(), wp);
        p.waypoint = wp;
        self->queue.push_front(p);
        q.duration = kEnemyPostureDurations[EnemyItemTable_GetPosture(EnemyItemTable_Get(), wp)];
        q.waypoint = 0;
        self->queue.push_front(q);
        self->remaining = q.duration;
        self->waypoint = q.waypoint;
    }
}

static inline float DriveWave(float phase) {
    return sin(3.1415927410125732f * phase);
}

extern "C" void DriveBehavior_HandleWpType(DriveBehavior *self, int waypoint) {
    float speed;
    float acceleration;
    float limit;
    float step;
    acceleration = g_enemyDriveType34Accel;
    speed = lbl_806DA2D0;
    limit = g_enemyWeaveLimit;
    step = g_enemyWeaveStep;
    switch (EnemyItemTable_GetDriveType(EnemyItemTable_Get(), waypoint)) {
    case 3: {
        float current = self->speedScale;
        if (current > limit) self->direction = -1;
        if (current < -limit) self->direction = 1;
        speed = step * self->direction + self->speedScale;
        break;
    }
    case 4: {
        float current = self->speedScale;
        if (current > limit) self->direction = -1;
        if (current < -limit) self->direction = 1;
        speed = step * self->direction + self->speedScale;
        break;
    }
    case 5: speed = g_enemyDriveType5Speed; break;
    case 6: speed = g_enemyDriveType6Speed; break;
    case 7: {
        float current = self->speedScale;
        if (current > limit) self->direction = -1;
        if (current < -limit) self->direction = 1;
        speed = step * self->direction + self->speedScale;
        break;
    }
    case 8: self->itemLocked = 1; break;
    case 9: self->flag15 = 1; break;
    case 10:
        self->mtx.m[0][0] = lbl_806DA2D4;
        self->mtx.m[1][1] = lbl_806DA2D4;
        self->mtx.m[2][2] = lbl_806DA2D4;
        break;
    case 11: {
        float wave;
        float first;
        self->phase += 0.008333333767950535f;
        if (self->phase > 1.0f) self->phase -= 1.0f;
        wave = DriveWave(self->phase);
        first = 1.1f * wave + 0.1f;
        wave = 1.0f - wave;
        wave = 1.1f * wave + 0.1f;
        self->mtx.m[0][0] = first;
        self->mtx.m[1][1] = wave;
        break;
    }
    case 12:
        if (!self->flag28) self->flag28 = 1;
        break;
    default:
        self->direction = 0;
        self->itemLocked = 0;
        self->flag15 = 0;
        self->speedScale = lbl_806DA2D0;
        self->acceleration = g_enemyDriveType34Accel;
        if (self->flag28) self->flag28 = 0;
        break;
    }
    self->speedScale = speed;
    self->acceleration = acceleration;
    self->speedFactor = EnemyItemTable_GetDriveParam(EnemyItemTable_Get(), waypoint);
}


/* ------------------------------------------------------------------------ */
/* Tuning values (__sinit). Reading the constants through a pointer keeps    */
/* their loads in first-use order.                                          */
/* ------------------------------------------------------------------------ */

extern "C" {
extern const float lbl_806DA358;
extern const float lbl_806DA364;
extern const float lbl_806DA368;
extern const float lbl_806DA36C;
extern const float lbl_806DA370;
extern const float lbl_806DA374;
extern const float lbl_806DA378;
extern const float lbl_806DA37C;
extern const float lbl_806DA380;
extern const float lbl_806DA384;

extern const float g_enemyHitSmallAngle = *(const float *)&lbl_806DA364;
extern const float g_enemyHitMediumAngle = *(const float *)&lbl_806DA358;
extern const float g_enemyHitLargeAngle = *(const float *)&lbl_806DA368;
extern const float g_enemyHitFuttobiAngle = *(const float *)&lbl_806DA358;
extern const float clEnemyHitPosture_bss_806D18D8 = *(const float *)&lbl_806DA358;
extern const float g_enemyHitGaragaScale = *(const float *)&lbl_806DA36C;
extern const float g_enemyHitSlipAngle = *(const float *)&lbl_806DA368;
extern const float g_enemyWeaveLimit = *(const float *)&lbl_806DA370;
extern const float g_enemyWeaveStep = *(const float *)&lbl_806DA374;
extern const float clEnemyHitPosture_bss_806D18EC = *(const float *)&lbl_806DA378;
extern const float clEnemyHitPosture_bss_806D18F0 = *(const float *)&lbl_806DA374;
extern const float g_enemyDriveType5Speed = *(const float *)&lbl_806DA37C;
extern const float g_enemyDriveType6Speed = *(const float *)&lbl_806DA380;
extern const float g_enemyDriveType34Accel = *(const float *)&lbl_806DA2D0;
extern const float clEnemyHitPosture_bss_806D1900 = *(const float *)&lbl_806DA384;
}
