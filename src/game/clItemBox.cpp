#include "game/types/clItemBox.h"
#include "game/clNormal3D.h"
#include "game/types/HSD_JObj.h"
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
#include "game/types/size_t.h"
#include "game/types/operator_new.h"

extern "C" {
#include "game/Debug.h"
}

#include "game/types/GXChannel.h"

extern "C" clItemBoxStep g_itemBoxStepTable[4];

/*
 * clItemBoxManager channel binding and asset lifetime, 0x8005F194..0x8005F53C.
 */

#include "game/types/clNormal3D.h"

extern "C" {
int g_itemBoxBoundChannel = -1; /* which of the three channels is bound, -1: none */
GXChannel *g_itemBoxChannelB;
GXChannel *g_itemBoxChannelA;
GXChannel *g_itemBoxDebrisChannel;
clNormal3D *g_itemBoxModel;
HSD_JObj *g_itemBoxJointB;
HSD_JObj *g_itemBoxJointA;
clNormal3D *g_itemBoxDebrisModel;
HSD_JObj *g_itemBoxDebrisJoint;

#include "sysdolphin/baselib/jobj.h"

void clItemBoxManager_UnbindCurrent(void);
void clItemBoxManager_Bind(int index);
void clItemBoxManager_TeardownAssets(void);
void clItemBoxManager_LoadAssets(void);
}

/* Same body as clItemBoxManager_UnbindCurrent. Calling that instead gives
 * the same code (the unit is deferred), but the compiler numbers its labels
 * differently and extab_renumber.py then reports two renames that would
 * land on .sdata2 objects (RISKY, 12-26), so the copy stays for now. */
static inline void clItemBoxManager_UnbindInline(void)
{
    switch (g_itemBoxBoundChannel) {
    case 0:
        g_itemBoxChannelA->Unbind();
        break;
    case 1:
        g_itemBoxChannelB->Unbind();
        break;
    case 2:
        g_itemBoxDebrisChannel->Unbind();
        break;
    default:
        DebugPrintf("error id\n");
        break;
    }
    g_itemBoxBoundChannel = -1;
}

void clItemBoxManager_LoadAssets(void)
{
    if (g_itemBoxModel == 0) {
        g_itemBoxModel = new clNormal3D((const char *)"item_box.dat", 1);
        JObj_Hide(g_itemBoxModel, ResolveJointByName(g_itemBoxModel, "item_box_hahen_null1_joint"), JOBJ_HIDDEN);
        g_itemBoxJointB = ResolveJointByName(g_itemBoxModel, "item_box_b_box_joint");
        g_itemBoxJointA = ResolveJointByName(g_itemBoxModel, "item_box_a_box_joint");
        HSD_JObjSetFlags(g_itemBoxJointA, 0x400);
    }
    if (g_itemBoxDebrisModel == 0) {
        g_itemBoxDebrisModel = new clNormal3D((const char *)"item_box.dat", 0);
        JObj_Hide(g_itemBoxDebrisModel, ResolveJointByName(g_itemBoxDebrisModel, "item_box_item_box_null_joint"), JOBJ_HIDDEN);
        g_itemBoxDebrisJoint = ResolveJointByName(g_itemBoxDebrisModel, "item_box_hahen_null1_joint");
    }
    g_itemBoxChannelB = new GXChannel(g_itemBoxJointB, HSD_JObjGetDObj(g_itemBoxJointB), 1, 0);
    g_itemBoxChannelA = new GXChannel(g_itemBoxJointA, HSD_JObjGetDObj(g_itemBoxJointA), 1, 0);
    g_itemBoxDebrisChannel = new GXChannel(g_itemBoxDebrisJoint, HSD_JObjGetDObj(g_itemBoxDebrisJoint), 1, 0);
}

void clItemBoxManager_TeardownAssets(void)
{
    delete g_itemBoxChannelB;
    g_itemBoxChannelB = 0;
    delete g_itemBoxChannelA;
    g_itemBoxChannelA = 0;
    delete g_itemBoxDebrisChannel;
    g_itemBoxDebrisChannel = 0;
    delete g_itemBoxModel;
    g_itemBoxModel = 0;
    g_itemBoxJointB = 0;
    g_itemBoxJointA = 0;
    delete g_itemBoxDebrisModel;
    g_itemBoxDebrisModel = 0;
    g_itemBoxDebrisJoint = 0;
}

void clItemBoxManager_Bind(int index)
{
    if (g_itemBoxBoundChannel != -1) {
        DebugPrintf("before bind is no unbind\n");
        clItemBoxManager_UnbindInline();
    }
    switch (index) {
    case 0:
        g_itemBoxChannelA->Bind();
        break;
    case 1:
        g_itemBoxChannelB->Bind();
        break;
    case 2:
        g_itemBoxDebrisChannel->Bind();
        break;
    default:
        DebugPrintf("error id\n");
        break;
    }
    g_itemBoxBoundChannel = index;
}

void clItemBoxManager_UnbindCurrent(void)
{
    clItemBoxManager_UnbindInline();
}

#include "game/Terrain.h"

clItemBox::clItemBox(float x, float z)
    : baseHeight(0.0f), debris(0), position(x, 0.0f, z),
      rotation(0.0f), step(PMF_OF(&clItemBox::PopOut)), state(ITEMBOX_POP_OUT),
      phase(0.0f), timer(0.0f), scale(0.0f)
{
    state = ITEMBOX_POP_OUT;
    if (!Terrain_GetGroundHeight(&position, &position.y, 0, 0)) {
        DebugPrintf("clItemBox::setup::clGroundColl::chkPoint no ground search\n");
    }
    baseHeight = position.y;
    if (!debris) {
        debris = new DebrisBurst;
    }
}

clItemBox::clItemBox(float x, float y, float z)
    : baseHeight(0.0f), debris(0), position(x, y, z),
      rotation(0.0f), step(PMF_OF(&clItemBox::PopOut)), state(ITEMBOX_POP_OUT),
      phase(0.0f), timer(0.0f), scale(0.0f)
{
    state = ITEMBOX_POP_OUT;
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
    if (state == ITEMBOX_BOBBING || state == ITEMBOX_POP_OUT || state == ITEMBOX_GONE) {
        return 1;
    }
    return 0;
}

/* Draw an item box: through the debris responder in channel 2, otherwise
 * as the shared box model placed, spun and faded per box, when it is on
 * screen and in front of the camera. */
extern "C" {
extern int clItemBoxResponder_DrawDebris(DebrisBurst *self);
#include "game/Cull_SphereInFrustum.h"
}

inline void clItemBox::DrawModel() {
    Object_SetColorAlphaOnly(g_itemBoxModel, this->scale, 0);
    Object_SetJObjPositionXYZ(g_itemBoxModel, this->position.x, 8.0f + this->position.y, this->position.z);
    Object_SetJObjRotationY(g_itemBoxModel, 0.017453292519943295 * (360.0f * this->rotation));
    if (g_itemBoxBoundChannel == 0) {
        g_itemBoxChannelA->PushTransform(g_itemBoxModel->GetJObjLocalMatrix());
    } else {
        g_itemBoxChannelB->PushTransform(g_itemBoxModel->GetJObjLocalMatrix());
    }
}

void clItemBox::Draw()
{
    Vec3f view;

    if (state == ITEMBOX_GONE) {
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
    DrawModel();
}

/* clItemBox_TransitionToDebris (0x8005EA94): the item box was hit.  Switch to
 * the debris step (state 2) and burst all 15 debris pieces out of the box:
 * each flies in a random direction (flipped to the hit's side), biased by
 * 1.5x the hit direction, with a random scale and spin. */

extern "C" {
#include "sysdolphin/baselib/random.h"
#include "game/StrPcbDevice.h"
}

inline void DebrisBurst::Burst(const Vec3 *pos, float dx, float dy, float dz) {
    unsigned int i;
    float rx;
    float ry;
    float rz;

    this->active = 1;
    for (i = 0; i < 15; i++) {
        BoxParticle &particle = this->particles[i];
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
    state = ITEMBOX_DEBRIS;
    step = g_itemBoxStepTable[state];
    timer = 0.0f;
    debris->Burst(&position, hx, hy, hz);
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

extern "C" {
#include "game/types/math_fns.h"
#include "game/Mtx4x4_TransposeTo4x3.h"
void clItemBoxResponder_DrawDebrisParticle(DebrisParticle *p);
}

bool clItemBox::IsPickedUp() {
    return this->state == ITEMBOX_GONE;
}

void clItemBox::ResetTimer() {
    this->timer = 0.0f;
}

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
        return ITEMBOX_BOBBING;
    }
    return ITEMBOX_POP_OUT;
}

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
    return ITEMBOX_BOBBING;
}

int clItemBox::Debris()
{
    int finished = DebrisBurst_Tick(debris) ? 0 : 1;
    return ITEMBOX_DEBRIS + finished;  /* ITEMBOX_GONE once the burst ends */
}

int clItemBox::Idle()
{
    timer += (1.0f / 180.0f);
    if (timer < 1.0f) {
        timer = 1.0f;
        return ITEMBOX_GONE;
    }
    rotation = 0.0f;
    phase = 0.0f;
    timer = 0.0f;
    scale = 0.0f;
    state = ITEMBOX_POP_OUT;
    return ITEMBOX_POP_OUT;
}

BoxParticle::BoxParticle() : age(0.0f)
{
}

extern "C" {
}

#include "game/types/Vec3c.h"
inline void DebrisBurst::Start(const Vec3c &pos, const Vec &direction) {
    unsigned int i;
    float bz, by, bx, x, y, dz, dy, dx;
    dz = direction.z;
    dy = direction.y;
    dx = direction.x;
    this->active = 1;
    bz = 1.5f * dz;
    by = 1.5f * dy;
    bx = 1.5f * dx;
    for (i = 0; i < 15; ++i) {
        BoxParticle &p = this->particles[i];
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
DebrisResponder::DebrisResponder(Vec position, Vec direction)
{
    debris = new DebrisBurst;
    Vec3c pos(position.x, position.y, position.z);
    debris->Start(pos, direction);
}

extern "C" unsigned char clItemBoxResponder_TickDebris(DebrisResponder *self)
{
    return DebrisBurst_Tick(self->debris) == 0;
}

#include "game/Matrix44Inline.h"

extern "C" void clItemBoxResponder_DrawDebrisParticle(DebrisParticle *particle)
{
    float transform[3][4];
    Matrix44 m;
    Mtx44Identity(&m);
    Mtx44RotateY(&m, &m, particle->rotation);
    Mtx44RotateX(&m, &m, particle->spin);
    Mtx44SetTranslation(&m, particle->x, particle->y, particle->z);
    m.v[0] *= particle->scale; m.v[4] *= particle->scale; m.v[8] *= particle->scale;
    m.v[1] *= particle->scale; m.v[5] *= particle->scale; m.v[9] *= particle->scale;
    m.v[2] *= particle->scale; m.v[6] *= particle->scale; m.v[10] *= particle->scale;
    Mtx4x4_TransposeTo4x3(&m, transform);
    g_itemBoxDebrisChannel->PushTransform(transform);
}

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
        DebugPrintf("before bind is no unbind\n");
        clItemBoxManager_UnbindInline();
    }
    g_itemBoxDebrisChannel->Bind();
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
