#include "game/types/clItemBox.h"
/* --- owned .rodata 0x802EDF20..0x802EDFD8 (tools/own_data.py) --- */
#include "game/types/size_t.h"
#pragma force_active on
extern "C" const char clItemBox_Ctor_GroundSnap_rodata_802EDF20[184] = { 99, 108, 73, 116, 101, 109, 66, 111, 120, 58, 58, 115, 101, 116, 117, 112, 58, 58, 99, 108, 71, 114, 111, 117, 110, 100, 67, 111, 108, 108, 58, 58, 99, 104, 107, 80, 111, 105, 110, 116, 32, 110, 111, 32, 103, 114, 111, 117, 110, 100, 32, 115, 101, 97, 114, 99, 104, 10, 0, 0, 105, 116, 101, 109, 95, 98, 111, 120, 46, 100, 97, 116, 0, 0, 0, 0, 105, 116, 101, 109, 95, 98, 111, 120, 95, 104, 97, 104, 101, 110, 95, 110, 117, 108, 108, 49, 95, 106, 111, 105, 110, 116, 0, 0, 105, 116, 101, 109, 95, 98, 111, 120, 95, 98, 95, 98, 111, 120, 95, 106, 111, 105, 110, 116, 0, 0, 0, 0, 105, 116, 101, 109, 95, 98, 111, 120, 95, 97, 95, 98, 111, 120, 95, 106, 111, 105, 110, 116, 0, 0, 0, 0, 105, 116, 101, 109, 95, 98, 111, 120, 95, 105, 116, 101, 109, 95, 98, 111, 120, 95, 110, 117, 108, 108, 95, 106, 111, 105, 110, 116, 0, 0, 0, 0 };
#pragma force_active reset
/*
 * clItemBox: item box objects and the manager's assets, 0x8005EA94..0x8005F5CC.
 * The parts below were separate split TUs. The .data at 0x803F9C60 holds the
 * compiler's member-function-pointer constants (&clItemBox::PopOut, ...): two
 * from the constructors, four from the step table initializer, which the
 * __sinit (clItemBoxManager_InitStateTable) copies into clItemBox_data_803F9CA8.
 * Built with -inline deferred, which emits functions in reverse source order,
 * so the source runs from the asset functions down to TransitionToDebris.
 * The PMF temporaries are created at parse time, which puts the GroundSnap
 * constant (0x803F9C60) before the XYZ one (0x803F9C6C), as in the target.
 */
void *operator new(size_t);
void operator delete(void *);

extern "C" {
extern const float lbl_806D29A8;
void DebugPrintf(const char *, ...);
}

class GXChannel {
public:
    GXChannel(void *jobj, void *texObj, int a, int b);
    unsigned char data[0x14];
};

extern "C" clItemBoxStep clItemBox_data_803F9CA8[4];

/*
 * clItemBoxManager channel binding and asset lifetime, 0x8005F194..0x8005F53C.
 */

#include "game/types/Normal3D.h"

extern "C" {
extern int clItemBox_data_806CEEA0;
extern GXChannel *clItemBox_bss_806D10B0;
extern GXChannel *clItemBox_bss_806D10B4;
extern GXChannel *clItemBox_bss_806D10B8;
extern Normal3D *clItemBox_bss_806D10BC;
extern void *clItemBox_bss_806D10C0;
extern void *clItemBox_bss_806D10C4;
extern Normal3D *clItemBox_bss_806D10C8;
extern void *clItemBox_bss_806D10CC;
extern char lbl_802EDEF8[];
extern char lbl_802EDF14[];

void GXChannel_Bind(GXChannel *channel);
void GXChannel_Unbind(GXChannel *channel);
void dtor_8007D9C4(GXChannel *channel, int flag);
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
    switch (clItemBox_data_806CEEA0) {
    case 0:
        GXChannel_Unbind(clItemBox_bss_806D10B4);
        break;
    case 1:
        GXChannel_Unbind(clItemBox_bss_806D10B0);
        break;
    case 2:
        GXChannel_Unbind(clItemBox_bss_806D10B8);
        break;
    default:
        DebugPrintf(lbl_802EDF14);
        break;
    }
    clItemBox_data_806CEEA0 = -1;
}

void clItemBoxManager_LoadAssets(void)
{
    char *strings = lbl_802EDEF8;

    if (clItemBox_bss_806D10BC == 0) {
        clItemBox_bss_806D10BC = new Normal3D(strings + 0x64, 1);
        JObj_Hide(clItemBox_bss_806D10BC, ResolveJointByName(clItemBox_bss_806D10BC, strings + 0x74), 0x10);
        clItemBox_bss_806D10C0 = ResolveJointByName(clItemBox_bss_806D10BC, strings + 0x90);
        clItemBox_bss_806D10C4 = ResolveJointByName(clItemBox_bss_806D10BC, strings + 0xA8);
        HSD_JObjSetFlags(clItemBox_bss_806D10C4, 0x400);
    }
    if (clItemBox_bss_806D10C8 == 0) {
        clItemBox_bss_806D10C8 = new Normal3D(strings + 0x64, 0);
        JObj_Hide(clItemBox_bss_806D10C8, ResolveJointByName(clItemBox_bss_806D10C8, strings + 0xC0), 0x10);
        clItemBox_bss_806D10CC = ResolveJointByName(clItemBox_bss_806D10C8, strings + 0x74);
    }
    clItemBox_bss_806D10B0 = new GXChannel(clItemBox_bss_806D10C0, HSD_JObjGetDObj(clItemBox_bss_806D10C0), 1, 0);
    clItemBox_bss_806D10B4 = new GXChannel(clItemBox_bss_806D10C4, HSD_JObjGetDObj(clItemBox_bss_806D10C4), 1, 0);
    clItemBox_bss_806D10B8 = new GXChannel(clItemBox_bss_806D10CC, HSD_JObjGetDObj(clItemBox_bss_806D10CC), 1, 0);
}

void clItemBoxManager_TeardownAssets(void)
{
    dtor_8007D9C4(clItemBox_bss_806D10B0, 1);
    clItemBox_bss_806D10B0 = 0;
    dtor_8007D9C4(clItemBox_bss_806D10B4, 1);
    clItemBox_bss_806D10B4 = 0;
    dtor_8007D9C4(clItemBox_bss_806D10B8, 1);
    clItemBox_bss_806D10B8 = 0;
    Object_DtorWithGXSync(clItemBox_bss_806D10BC, 1);
    clItemBox_bss_806D10BC = 0;
    clItemBox_bss_806D10C0 = 0;
    clItemBox_bss_806D10C4 = 0;
    Object_DtorWithGXSync(clItemBox_bss_806D10C8, 1);
    clItemBox_bss_806D10C8 = 0;
    clItemBox_bss_806D10CC = 0;
}

void clItemBoxManager_Bind(int index)
{
    if (clItemBox_data_806CEEA0 != -1) {
        DebugPrintf(lbl_802EDEF8);
        clItemBoxManager_UnbindInline();
    }
    switch (index) {
    case 0:
        GXChannel_Bind(clItemBox_bss_806D10B4);
        break;
    case 1:
        GXChannel_Bind(clItemBox_bss_806D10B0);
        break;
    case 2:
        GXChannel_Bind(clItemBox_bss_806D10B8);
        break;
    default:
        DebugPrintf(lbl_802EDF14);
        break;
    }
    clItemBox_data_806CEEA0 = index;
}

void clItemBoxManager_UnbindCurrent(void)
{
    clItemBoxManager_UnbindInline();
}

extern "C" unsigned char Terrain_GetGroundHeight(Vec3f *, float *, Vec3f *, unsigned int *);

clItemBox::clItemBox(float x, float z)
    : baseHeight(lbl_806D29A8), debris(0), position(x, lbl_806D29A8, z),
      rotation(lbl_806D29A8), step(PMF_OF(&clItemBox::PopOut)), state(0),
      phase(lbl_806D29A8), timer(lbl_806D29A8), scale(lbl_806D29A8)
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
    : baseHeight(lbl_806D29A8), debris(0), position(x, y, z),
      rotation(lbl_806D29A8), step(PMF_OF(&clItemBox::PopOut)), state(0),
      phase(lbl_806D29A8), timer(lbl_806D29A8), scale(lbl_806D29A8)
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
    step = clItemBox_data_803F9CA8[state];
    if (state == 1 || state == 0 || state == 3) {
        return 1;
    }
    return 0;
}

/* Draw an item box: through the debris responder in channel 2, otherwise
 * as the shared box model placed, spun and faded per box, when it is on
 * screen and in front of the camera. */
extern "C" {
extern const float lbl_806D29E0;
extern const double lbl_806D29F0;
extern const float lbl_806D2A04;
extern const float lbl_806D2A08;
extern const float lbl_806D2A0C;
extern void clItemBoxResponder_DrawDebris(DebrisBurst *self);
extern unsigned char Cull_SphereVisibleEx(const Vec3f *pos, Vec3f *out, float radius);
extern void Object_SetColorAlphaOnly(void *object, float alpha, int joint);
extern void Object_SetJObjPositionXYZ(void *object, float x, float y, float z);
extern void Object_SetJObjRotationY(void *object, float y);
extern void *Object_GetJObjLocalMatrix(void *object);
extern void GXChannel_PushTransform(GXChannel *ch, void *mtx);
}

static inline void clItemBox_DrawModel(clItemBox *self)
{
    Object_SetColorAlphaOnly(clItemBox_bss_806D10BC, self->scale, 0);
    Object_SetJObjPositionXYZ(clItemBox_bss_806D10BC, self->position.x, lbl_806D2A0C + self->position.y, self->position.z);
    Object_SetJObjRotationY(clItemBox_bss_806D10BC, lbl_806D29F0 * (lbl_806D29E0 * self->rotation));
    if (clItemBox_data_806CEEA0 == 0) {
        GXChannel_PushTransform(clItemBox_bss_806D10B4, Object_GetJObjLocalMatrix(clItemBox_bss_806D10BC));
    } else {
        GXChannel_PushTransform(clItemBox_bss_806D10B0, Object_GetJObjLocalMatrix(clItemBox_bss_806D10BC));
    }
}

void clItemBox::Draw()
{
    Vec3f view;

    if (state == 3) {
        return;
    }
    if (clItemBox_data_806CEEA0 == 2) {
        clItemBoxResponder_DrawDebris(debris);
        return;
    }
    if (debris->active == 1) {
        return;
    }
    if (!Cull_SphereVisibleEx(&position, &view, lbl_806D2A04) || view.z < lbl_806D2A08) {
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
    step = clItemBox_data_803F9CA8[state];
    timer = 0.0f;
    DebrisBurst_Burst(debris, &position, hx, hy, hz);
}

extern "C" {
clItemBoxStep clItemBox_data_803F9CA8[4] = {
    PMF_OF(&clItemBox::PopOut),
    PMF_OF(&clItemBox::Bobbing),
    PMF_OF(&clItemBox::Debris),
    PMF_OF(&clItemBox::Idle),
};
}
