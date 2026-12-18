/*
 * 0x80169E34..0x8016A2C0: the flock of birds on the DK course (three markers
 * that fly along a curve when a kart comes close), clDKBirdB, and the weak
 * copy of its base clMapEffectParts that mwld kept for every map effect
 * (other units' tables point at its Enable / Draw). One TU with its .rodata
 * (model name, paths, names, the two DebugPrintf texts), .data (base table,
 * base list, clDKBirdB table) and .sdata (model name pointer, two records).
 *
 * -inline deferred, so the definitions below are in reverse address order.
 * clMapEffectParts is declared in game/types/clMapEffectParts.h (inline dtor) and
 * its Update and Draw are defined in game/clMapEffectParts_impl.h, included
 * last: the key function Update is then seen last, its inline destructor is
 * generated first, and under -sym on the two headers' .text follows the
 * file's (Enable, defined here first, is the file's last function).
 */

#include "game/types/Vec3f.h"

#include "game/types/MarkerPath.h"

typedef struct DKBirdMarker {
    int state;
    float t;
    float frame;
    Vec3f pos;
    float rotY;
} DKBirdMarker;

#include "game/types/KartDriver.h"

#include "game/types/clNormal3D.h"

extern "C" {
extern unsigned char Cull_SphereVisible(Vec3f *, float);
extern void Object_SetField8_AndDirty(clNormal3D *, float);
extern void clNormal3D_Exec(clNormal3D *);
extern void Object_SetJObjPositionVec(clNormal3D *, Vec3f *);
extern void Object_SetJObjRotationY(clNormal3D *, float);
extern void Object_RenderJObjTree(clNormal3D *, int);
extern KartDriver *GetKartSlotKartVariant(int);
extern float *KartDriver_GetKartRootMtx(KartDriver *);
extern void Vec3_Subtract(const Vec3f *, Vec3f *, Vec3f *);
extern float PSVECSquareMag(Vec3f *);
extern void Curve_SinArcPoint(const Vec3f *, const Vec3f *, const Vec3f *, Vec3f *, float);
extern double atan2(double, double);
extern void MemoryManager_Free(void *);
extern void MemoryManager_TimedFree(void *);
extern void DebugPrintf(const char *, ...);
extern void clNormal3D_SetScale(clNormal3D *, float, int, float, float, float);
extern void *AllocArray(int);
}

#include "game/types/size_t.h"
void *operator new(size_t);
void operator delete(void *) throw();

static const char *sModelName = "DKA_bbird.dat";
static const MarkerPath sPaths[3] = {
    { { 495.8888f, 219.7291f, -338.612f }, { 837.8581f, 86.7647f, -338.786f }, { 1179.826f, 219.7291f, -338.96f } },
    { { 839.8747f, 303.484f, 1954.701f }, { 646.2736f, 79.5133f, 1742.35f }, { 416.6758f, 94.8638f, 1459.574f } },
    { { -386.827f, 219.7291f, -1117.14f }, { -44.8578f, 86.7647f, -1117.32f }, { 297.111f, 219.7291f, -1117.49f } }
};

#include "game/types/clMapEffectParts.h"

/* The flock of birds on the DK course: three markers that fly along a curve
 * when a kart comes close. */
#include "game/types/clDKBirdB.h"

void clMapEffectParts::Enable(bool) {}

clDKBirdB::clDKBirdB() {
    DebugPrintf(" CreateMapEffect : clDKBirdB\n");
    model = new clNormal3D(sModelName, 0);
    clNormal3D_SetScale(model, 0.0f, 0, 1.0f, 0.0f, 0.0f);
    markers = (DKBirdMarker *)AllocArray(sizeof(DKBirdMarker) * 3);
    markers[0].state = 0;
    markers[1].state = 0;
    markers[2].state = 0;
}

clDKBirdB::~clDKBirdB() {
    delete model;
    MemoryManager_Free(markers);
    DebugPrintf(" DeleteMapEffect : clDKBirdB\n");
}

void clDKBirdB::Update() {
    clDKBirdB *self = this;
    int i;
    KartDriver *kart;
    Vec3f kp;
    Vec3f d;

    for (i = 0; i < 8; i++) {
        kart = GetKartSlotKartVariant(i);
        if (kart && kart->localPlayer) {
            kp.x = KartDriver_GetKartRootMtx(kart)[3];
            kp.y = KartDriver_GetKartRootMtx(kart)[7];
            kp.z = KartDriver_GetKartRootMtx(kart)[11];
            for (i = 0; i < 3; i++) {
                Vec3_Subtract(&sPaths[i].trigger, &kp, &d);
                if (PSVECSquareMag(&d) < 1000000.0f) {
                    if (self->markers[i].state == 0) {
                        self->markers[i].state = 1;
                        self->markers[i].t = 0.0f;
                        self->markers[i].frame = 0.0f;
                        kp = sPaths[i].start;
                    }
                } else if (self->markers[i].state == 2) {
                    self->markers[i].state = 0;
                }
                if (self->markers[i].state == 1) {
                    self->markers[i].frame += 1.0f;
                    self->markers[i].t += 0.0055555557f;
                    if (self->markers[i].t < 1.0f) {
                        d.x = self->markers[i].pos.x;
                        d.y = self->markers[i].pos.y;
                        d.z = self->markers[i].pos.z;
                        Curve_SinArcPoint(&sPaths[i].start, &sPaths[i].trigger, &sPaths[i].end, &self->markers[i].pos,
                                    self->markers[i].t);
                        self->markers[i].rotY = atan2(self->markers[i].pos.x - d.x,
                                                      self->markers[i].pos.z - d.z);
                    } else {
                        self->markers[i].state = 2;
                    }
                }
            }
            return;
        }
    }
}

void clDKBirdB::Draw() {
    int i;

    for (i = 0; i < 3; i++) {
        if (markers[i].state == 1 && Cull_SphereVisible(&markers[i].pos, 30.0f)) {
            Object_SetField8_AndDirty(model, markers[i].frame);
            clNormal3D_Exec(model);
            Object_SetJObjPositionVec(model, &markers[i].pos);
            Object_SetJObjRotationY(model, markers[i].rotY);
            Object_RenderJObjTree(model, 7);
        }
    }
}

/* ASSUMED: a function the linker dropped. The pool starts with 1.0f and
 * 0.0f, in that order, ahead of Draw's 30; under -inline deferred that is
 * code written after Draw (generated first). Its name and body are not
 * known; this one restarts a marker's flight. */
void clDKBirdB_RestartMarker(DKBirdMarker *m) {
    m->state = 1;
    m->frame = 1.0f;
    m->t = 0.0f;
}

#include "game/clMapEffectParts_impl.h"
