#include "game/types/clItemBox.h"
/* --- owned .rodata 0x802EDF20..0x802EDFD8 (tools/own_data.py) --- */
#include "game/types/size_t.h"
extern "C" const char clItemBox_Ctor_GroundSnap_rodata_802EDF20[184] = { 99, 108, 73, 116, 101, 109, 66, 111, 120, 58, 58, 115, 101, 116, 117, 112, 58, 58, 99, 108, 71, 114, 111, 117, 110, 100, 67, 111, 108, 108, 58, 58, 99, 104, 107, 80, 111, 105, 110, 116, 32, 110, 111, 32, 103, 114, 111, 117, 110, 100, 32, 115, 101, 97, 114, 99, 104, 10, 0, 0, 105, 116, 101, 109, 95, 98, 111, 120, 46, 100, 97, 116, 0, 0, 0, 0, 105, 116, 101, 109, 95, 98, 111, 120, 95, 104, 97, 104, 101, 110, 95, 110, 117, 108, 108, 49, 95, 106, 111, 105, 110, 116, 0, 0, 105, 116, 101, 109, 95, 98, 111, 120, 95, 98, 95, 98, 111, 120, 95, 106, 111, 105, 110, 116, 0, 0, 0, 0, 105, 116, 101, 109, 95, 98, 111, 120, 95, 97, 95, 98, 111, 120, 95, 106, 111, 105, 110, 116, 0, 0, 0, 0, 105, 116, 101, 109, 95, 98, 111, 120, 95, 105, 116, 101, 109, 95, 98, 111, 120, 95, 110, 117, 108, 108, 95, 106, 111, 105, 110, 116, 0, 0, 0, 0 };
/*
 * clItemBox: item box objects, the manager's assets and the debris burst with
 * its responder, 0x8005D954..0x8005F5CC (GC/2.6). The .data at 0x803F9C60 holds the
 * compiler's member-function-pointer constants (&clItemBox::PopOut, ...): two
 * from the constructors, four from the step table initializer, which the
 * __sinit (clItemBoxManager_InitStateTable) copies into g_itemBoxStepTable.
 * Built with -inline deferred, which emits functions in reverse source order,
 * so the source runs from the asset functions down to TransitionToDebris, the
 * step functions and last the debris responder. The float pool
 * (0x806D29A8..0x806D2A10) comes from the literals in that emission order.
 * The PMF temporaries are created at parse time, which puts the GroundSnap
 * constant (0x803F9C60) before the XYZ one (0x803F9C6C), as in the target.
 */
void *operator new(size_t);
void operator delete(void *);

extern "C" {
void DebugPrintf(const char *, ...);
}

#include "game/types/GXChannel.h"

extern "C" clItemBoxStep g_itemBoxStepTable[4];

/*
 * clItemBoxManager channel binding and asset lifetime, 0x8005F194..0x8005F53C.
 */

#include "game/types/Normal3D.h"

extern "C" {
extern int g_itemBoxBoundChannel;
extern GXChannel *g_itemBoxChannelB;
extern GXChannel *g_itemBoxChannelA;
extern GXChannel *g_itemBoxDebrisChannel;
extern Normal3D *g_itemBoxModel;
extern void *g_itemBoxJointB;
extern void *g_itemBoxJointA;
extern Normal3D *g_itemBoxDebrisModel;
extern void *g_itemBoxDebrisJoint;
extern char lbl_802EDEF8[];
extern char lbl_802EDF14[];

void GXChannel_Bind(GXChannel *channel);
void GXChannel_Unbind(GXChannel *channel);
void GXChannel_Dtor(GXChannel *channel, int flag);
void Object_DtorWithGXSync(void *object, int flag);
void *ResolveJointByName(void *object, const char *name);
void JObj_Hide(void *object, void *jobj, int flags);
void HSD_JObjSetFlags(void *jobj, int flags);
void *HSD_JObjGetDObj(void *jobj);

void clItemBoxManager_UnbindCurrent(void);
void clItemBoxManager_Bind(int index);
void clItemBoxManager_TeardownAssets(void);
void clItemBoxManager_LoadAssets(void);
}

static inline void clItemBoxManager_UnbindInline(void)
{
    switch (g_itemBoxBoundChannel) {
    case 0:
        GXChannel_Unbind(g_itemBoxChannelA);
        break;
    case 1:
        GXChannel_Unbind(g_itemBoxChannelB);
        break;
    case 2:
        GXChannel_Unbind(g_itemBoxDebrisChannel);
        break;
    default:
        DebugPrintf(lbl_802EDF14);
        break;
    }
    g_itemBoxBoundChannel = -1;
}

void clItemBoxManager_LoadAssets(void)
{
    char *strings = lbl_802EDEF8;

    if (g_itemBoxModel == 0) {
        g_itemBoxModel = new Normal3D(strings + 0x64, 1);
        JObj_Hide(g_itemBoxModel, ResolveJointByName(g_itemBoxModel, strings + 0x74), 0x10);
        g_itemBoxJointB = ResolveJointByName(g_itemBoxModel, strings + 0x90);
        g_itemBoxJointA = ResolveJointByName(g_itemBoxModel, strings + 0xA8);
        HSD_JObjSetFlags(g_itemBoxJointA, 0x400);
    }
    if (g_itemBoxDebrisModel == 0) {
        g_itemBoxDebrisModel = new Normal3D(strings + 0x64, 0);
        JObj_Hide(g_itemBoxDebrisModel, ResolveJointByName(g_itemBoxDebrisModel, strings + 0xC0), 0x10);
        g_itemBoxDebrisJoint = ResolveJointByName(g_itemBoxDebrisModel, strings + 0x74);
    }
    g_itemBoxChannelB = new GXChannel((HSD_JObj *)g_itemBoxJointB, (HSD_DObj *)HSD_JObjGetDObj(g_itemBoxJointB), 1, 0);
    g_itemBoxChannelA = new GXChannel((HSD_JObj *)g_itemBoxJointA, (HSD_DObj *)HSD_JObjGetDObj(g_itemBoxJointA), 1, 0);
    g_itemBoxDebrisChannel = new GXChannel((HSD_JObj *)g_itemBoxDebrisJoint, (HSD_DObj *)HSD_JObjGetDObj(g_itemBoxDebrisJoint), 1, 0);
}

void clItemBoxManager_TeardownAssets(void)
{
    GXChannel_Dtor(g_itemBoxChannelB, 1);
    g_itemBoxChannelB = 0;
    GXChannel_Dtor(g_itemBoxChannelA, 1);
    g_itemBoxChannelA = 0;
    GXChannel_Dtor(g_itemBoxDebrisChannel, 1);
    g_itemBoxDebrisChannel = 0;
    Object_DtorWithGXSync(g_itemBoxModel, 1);
    g_itemBoxModel = 0;
    g_itemBoxJointB = 0;
    g_itemBoxJointA = 0;
    Object_DtorWithGXSync(g_itemBoxDebrisModel, 1);
    g_itemBoxDebrisModel = 0;
    g_itemBoxDebrisJoint = 0;
}

void clItemBoxManager_Bind(int index)
{
    if (g_itemBoxBoundChannel != -1) {
        DebugPrintf(lbl_802EDEF8);
        clItemBoxManager_UnbindInline();
    }
    switch (index) {
    case 0:
        GXChannel_Bind(g_itemBoxChannelA);
        break;
    case 1:
        GXChannel_Bind(g_itemBoxChannelB);
        break;
    case 2:
        GXChannel_Bind(g_itemBoxDebrisChannel);
        break;
    default:
        DebugPrintf(lbl_802EDF14);
        break;
    }
    g_itemBoxBoundChannel = index;
}

void clItemBoxManager_UnbindCurrent(void)
{
    clItemBoxManager_UnbindInline();
}

extern "C" unsigned char Terrain_GetGroundHeight(Vec3f *, float *, Vec3f *, unsigned int *);

clItemBox::clItemBox(float x, float z)
    : baseHeight(0.0f), debris(0), position(x, 0.0f, z),
      rotation(0.0f), step(PMF_OF(&clItemBox::PopOut)), state(0),
      phase(0.0f), timer(0.0f), scale(0.0f)
{
    state = 0;
    if (!Terrain_GetGroundHeight(&position, &position.y, 0, 0)) {
        DebugPrintf(clItemBox_Ctor_GroundSnap_rodata_802EDF20);
    }
    baseHeight = position.y;
    if (!debris) {
        debris = new DebrisBurst;
    }
}

clItemBox::clItemBox(float x, float y, float z)
    : baseHeight(0.0f), debris(0), position(x, y, z),
      rotation(0.0f), step(PMF_OF(&clItemBox::PopOut)), state(0),
      phase(0.0f), timer(0.0f), scale(0.0f)
{
    state = 0;
    baseHeight = position.y;
    if (!debris) {
        debris = new DebrisBurst;
    }
}

clItemBox::~clItemBox()
{
    delete debris;
    debris = 0;
}

/* Run the item box's current step function, then load the step function
 * for the state it returned. Returns 1 while the box is idle/visible. */

int clItemBox::Tick()
{
    state = PMF_CALL(this, step)();
    step = g_itemBoxStepTable[state];
    if (state == 1 || state == 0 || state == 3) {
        return 1;
    }
    return 0;
}

/* Draw an item box: through the debris responder in channel 2, otherwise
 * as the shared box model placed, spun and faded per box, when it is on
 * screen and in front of the camera. */
extern "C" {
extern int clItemBoxResponder_DrawDebris(DebrisBurst *self);
extern unsigned char Cull_SphereVisibleEx(const Vec3f *pos, Vec3f *out, float radius);
extern void Object_SetColorAlphaOnly(void *object, float alpha, int joint);
extern void Object_SetJObjPositionXYZ(void *object, float x, float y, float z);
extern void Object_SetJObjRotationY(void *object, float y);
extern void *Object_GetJObjLocalMatrix(void *object);
extern void GXChannel_PushTransform(GXChannel *ch, void *mtx);
}

static inline void clItemBox_DrawModel(clItemBox *self)
{
    Object_SetColorAlphaOnly(g_itemBoxModel, self->scale, 0);
    Object_SetJObjPositionXYZ(g_itemBoxModel, self->position.x, 8.0f + self->position.y, self->position.z);
    Object_SetJObjRotationY(g_itemBoxModel, 0.017453292519943295 * (360.0f * self->rotation));
    if (g_itemBoxBoundChannel == 0) {
        GXChannel_PushTransform(g_itemBoxChannelA, Object_GetJObjLocalMatrix(g_itemBoxModel));
    } else {
        GXChannel_PushTransform(g_itemBoxChannelB, Object_GetJObjLocalMatrix(g_itemBoxModel));
    }
}

void clItemBox::Draw()
{
    Vec3f view;

    if (state == 3) {
        return;
    }
    if (g_itemBoxBoundChannel == 2) {
        clItemBoxResponder_DrawDebris(debris);
        return;
    }
    if (debris->active == 1) {
        return;
    }
    if (!Cull_SphereVisibleEx(&position, &view, 15.0f) || view.z < -2000.0f) {
        return;
    }
    clItemBox_DrawModel(this);
}

/* clItemBox_TransitionToDebris (0x8005EA94): the item box was hit.  Switch to
 * the debris step (state 2) and burst all 15 debris pieces out of the box:
 * each flies in a random direction (flipped to the hit's side), biased by
 * 1.5x the hit direction, with a random scale and spin. */

extern "C" {
extern float HSD_Randf(void);
extern float Saturate_Double(float v, float lo, float hi);
}

static inline void DebrisBurst_Burst(DebrisBurst *debris, const Vec3f *pos, float dx, float dy, float dz)
{
    unsigned int i;
    float rx;
    float ry;
    float rz;

    debris->active = 1;
    for (i = 0; i < 15; i++) {
        BoxParticle &particle = debris->particles[i];
        particle.x = pos->x;
        particle.y = pos->y;
        particle.z = pos->z;
        rx = 6.0f * (2.0f * (HSD_Randf() - 0.5f));
        ry = 6.0f * (2.0f * (HSD_Randf() - 0.5f));
        rz = 6.0f * (2.0f * (HSD_Randf() - 0.5f));
        if (dx * rx + dy * ry + dz * rz < 0.0f) {
            rx = -rx;
            ry = -ry;
            rz = -rz;
        }
        particle.vx = rx + 1.5f * dx;
        particle.vy = ry + 1.5f * dy;
        particle.vz = rz + 1.5f * dz;
        particle.acceleration = 0.75f;
        particle.scale = Saturate_Double(3.0f * HSD_Randf(), 0.2f, 3.0f);
        particle.rotation = 360.0f * HSD_Randf();
        particle.spin = 360.0f * HSD_Randf();
        particle.age = 0.3f;
    }
}

void clItemBox::TransitionToDebris(float hx, float hy, float hz)
{
    state = 2;
    step = g_itemBoxStepTable[state];
    timer = 0.0f;
    DebrisBurst_Burst(debris, &position, hx, hy, hz);
}

extern "C" {
clItemBoxStep g_itemBoxStepTable[4] = {
    PMF_OF(&clItemBox::PopOut),
    PMF_OF(&clItemBox::Bobbing),
    PMF_OF(&clItemBox::Debris),
    PMF_OF(&clItemBox::Idle),
};
}

/* Step functions, debris burst and its responder (0x8005D954..0x8005EA94). */
#include "game/ItemBoxDebrisUpdate.h"
#include "game/types/DebrisResponder.h"
#include "game/types/Matrix.h"

extern "C" {
double cos(double);
double sin(double);
void Mtx4x4_TransposeTo4x3(const void *, void *);
void clItemBoxResponder_DrawDebrisParticle(DebrisParticle *p);
}

extern "C" bool clItemBox_IsPickedUp(clItemBox *self)
{
    return self->state == 3;
}

extern "C" void clItemBox_ResetTimer(clItemBox *self)
{
    self->timer = 0.0f;
}

#pragma exceptions on
int clItemBox::PopOut()
{
    timer += 1.0f / 60.0f;
    /* The animation converts degrees to float radians before calling sin. */
    position.y = 3.0f * (float)sin((float)(0.017453292519943295 *
                                          (90.0f * timer))) + baseHeight;
    scale = timer;
    rotation += 0.0125f;
    if (timer >= 1.0f) {
        scale = 1.0f;
        return 1;
    }
    return 0;
}

#pragma exceptions on
int clItemBox::Bobbing()
{
    float wave;

    phase += 0.01f;
    wave = (float)sin((float)(0.017453292519943295 * (360.0f * phase)));
    position.y = 3.0f + baseHeight;
    position.y += 0.6f * (3.0f * wave);
    if (phase >= 1.0f) {
        phase -= 1.0f;
    }
    rotation += 1.0f / 60.0f;
    return 1;
}

int clItemBox::Debris()
{
    int finished = DebrisBurst_Tick(debris) ? 0 : 1;
    return 2 + finished;
}

int clItemBox::Idle()
{
    timer += (1.0f / 180.0f);
    if (timer < 1.0f) {
        timer = 1.0f;
        return 3;
    }
    rotation = 0.0f;
    phase = 0.0f;
    timer = 0.0f;
    scale = 0.0f;
    state = 0;
    return 0;
}

BoxParticle::BoxParticle() : age(0.0f)
{
}

extern "C" {
float HSD_Randf(void);
float Saturate_Double(float, float, float);
}

struct SpawnVec {
    float x, y, z;
    SpawnVec(float a, float b, float c) : x(a), y(b), z(c) {}
    ~SpawnVec() {}
};
static inline void DebrisBurst_Start(DebrisBurst *b, const SpawnVec &pos, const DebrisVec &direction)
{
    unsigned int i;
    float bz, by, bx, x, y, dz, dy, dx;
    dz = direction.z;
    dy = direction.y;
    dx = direction.x;
    b->active = 1;
    bz = 1.5f * dz;
    by = 1.5f * dy;
    bx = 1.5f * dx;
    for (i = 0; i < 15; ++i) {
        BoxParticle &p = b->particles[i];
        p.x = pos.x;
        p.y = pos.y;
        p.z = pos.z;
        x = 6.0f * (2.0f * (HSD_Randf() - 0.5f));
        y = 6.0f * (2.0f * (HSD_Randf() - 0.5f));
        float z = 6.0f * (2.0f * (HSD_Randf() - 0.5f));
        if (dx * x + dy * y + dz * z < 0.0f) {
            x = -x;
            y = -y;
            z = -z;
        }
        p.vx = x + bx; p.vy = y + by; p.vz = z + bz;
        p.acceleration = 0.75f;
        p.scale = Saturate_Double(3.0f * HSD_Randf(), 0.2f, 3.0f);
        p.rotation = 360.0f * HSD_Randf();
        p.spin = 360.0f * HSD_Randf();
        p.age = 0.3f;
    }
}
DebrisResponder::DebrisResponder(DebrisVec position, DebrisVec direction)
{
    debris = new DebrisBurst;
    SpawnVec pos(position.x, position.y, position.z);
    DebrisBurst_Start(debris, pos, direction);
}

extern "C" unsigned char clItemBoxResponder_TickDebris(DebrisResponder *self)
{
    return DebrisBurst_Tick(self->debris) == 0;
}

static inline void Identity(Matrix *m)
{
    int i;
    for (i = 0; i < 16; ++i) m->v[i] = 0.0f;
    m->v[0] = m->v[5] = m->v[10] = m->v[15] = 1.0f;
}

static inline void Concat(Matrix *out, const Matrix *a, const Matrix *b)
{
    float tmp[16];
    float *m;
    int k, i, j;
    if (out == a || out == b) m = tmp;
    else m = out->v;
    k = 0;
    for (i = 0; i < 4; ++i) {
        for (j = 0; j < 4; ++j) {
            float sum = a->v[k] * b->v[j];
            sum += a->v[k + 1] * b->v[4 + j];
            sum += a->v[k + 2] * b->v[8 + j];
            sum += a->v[k + 3] * b->v[12 + j];
            m[k + j] = sum;
        }
        k += 4;
    }
    if (out == a || out == b) {
        for (i = 0; i < 16; ++i) out->v[i] = tmp[i];
    }
}

static inline float Cosine(float angle) { return (float)cos(angle); }
static inline float Sine(float angle) { return (float)sin(angle); }

static inline void RotateY(Matrix *out, const Matrix *in, float angle)
{
    Matrix rot;
    float c, s;
    Identity(&rot);
    c = Cosine(angle);
    s = Sine(angle);
    rot.v[0] = c; rot.v[8] = s; rot.v[10] = c; rot.v[2] = -s;
    Concat(&rot, &rot, in);
    *out = rot;
}

static inline void RotateX(Matrix *out, const Matrix *in, float angle)
{
    Matrix rot;
    float c, s;
    Identity(&rot);
    c = Cosine(angle);
    s = Sine(angle);
    rot.v[10] = c; rot.v[6] = s; rot.v[5] = c; rot.v[9] = -s;
    Concat(&rot, &rot, in);
    *out = rot;
}

static inline void SetTranslation(Matrix *m, float x, float y, float z)
{
    m->v[12] = x; m->v[13] = y; m->v[14] = z;
}

#pragma push
#pragma use_lmw_stmw on
extern "C" void clItemBoxResponder_DrawDebrisParticle(DebrisParticle *particle)
{
    float transform[3][4];
    Matrix m;
    Identity(&m);
    RotateY(&m, &m, particle->rotation);
    RotateX(&m, &m, particle->spin);
    SetTranslation(&m, particle->x, particle->y, particle->z);
    m.v[0] *= particle->scale; m.v[4] *= particle->scale; m.v[8] *= particle->scale;
    m.v[1] *= particle->scale; m.v[5] *= particle->scale; m.v[9] *= particle->scale;
    m.v[2] *= particle->scale; m.v[6] *= particle->scale; m.v[10] *= particle->scale;
    Mtx4x4_TransposeTo4x3(&m, transform);
    GXChannel_PushTransform(g_itemBoxDebrisChannel, transform);
}
#pragma pop

extern "C" int clItemBoxResponder_DrawDebris(DebrisBurst *self)
{
    unsigned int i;

    if (self->active == 0) {
        return 0;
    }
    for (i = 0; i < 15; i++) {
        clItemBoxResponder_DrawDebrisParticle(&self->particles[i]);
    }
    return 1;
}

extern "C" void clItemBoxResponder_Rebind(DebrisResponder *self)
{
    if (g_itemBoxBoundChannel != -1) {
        DebugPrintf(lbl_802EDEF8);
        clItemBoxManager_UnbindInline();
    }
    GXChannel_Bind(g_itemBoxDebrisChannel);
    g_itemBoxBoundChannel = 2;
    clItemBoxResponder_DrawDebris(self->debris);
    clItemBoxManager_UnbindInline();
}

BoxParticle::~BoxParticle()
{
    age = 0.0f;
}

DebrisResponder::~DebrisResponder()
{
    delete debris;
}
