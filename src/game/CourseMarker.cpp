/*
 * 0x80169E34..0x8016A2C0: the flock of birds on the DK course (three markers
 * that fly along a curve when a kart comes close), clDKBirdB, and the weak
 * copy of its base clMapEffectParts that mwld kept for every map effect
 * (other units' tables point at its Unk14 / Draw). One TU with its .rodata
 * (model name, paths, names, the two DebugPrintf texts), .data (base table,
 * base list, clDKBirdB table) and .sdata (model name pointer, two records).
 *
 * GC/1.3.2 in normal mode gives the data order and every function body.
 * Two marked FAKEMATCHes (docs/notes/rtti_classes.md, "clDKBirdB"):
 * - clMapEffectParts_Probe below is never called; parsing its dynamic_cast
 *   allocates the base name before ~clDKBirdB's text, where the target has
 *   it (the original compiler made the weak base table on demand).
 * - The weak base functions come out ~, Update, Draw, Unk14; the target has
 *   Unk14 first. tools/text_order.json moves it (tools/reorder_text.py).
 */

#include "game/types/Vec3f.h"

#include "game/types/MarkerPath.h"

typedef struct Marker {
    int state;
    float t;
    float frame;
    Vec3f pos;
    float rotY;
} Marker;

#include "game/types/KartDriver.h"

struct clNormal3D {
    char _opaque[0x5C];
    clNormal3D(void *res, int flags);
};

extern "C" {
extern unsigned char fn_801379F0(Vec3f *, float);
extern void Object_SetField8_AndDirty(clNormal3D *, float);
extern void clNormal3D_Exec(clNormal3D *);
extern void Object_SetJObjPositionVec(clNormal3D *, Vec3f *);
extern void Object_SetJObjRotationY(clNormal3D *, float);
extern void Object_RenderJObjTree(clNormal3D *, int);
extern KartDriver *GetKartSlotKartVariant(int);
extern float *KartDriver_GetKartRootMtx(KartDriver *);
extern void Vec3_Subtract(const Vec3f *, Vec3f *, Vec3f *);
extern float PSVECSquareMag(Vec3f *);
extern void fn_80181F18(const Vec3f *, const Vec3f *, const Vec3f *, Vec3f *, float);
extern double atan2(double, double);
extern void Object_DtorWithGXSync(clNormal3D *, int);
extern void MemoryManager_Free(void *);
extern void MemoryManager_TimedFree(void *);
extern void DebugPrintf(const char *, ...);
extern void clNormal3D_SetScale(clNormal3D *, int, float, float, float, float);
extern void *FUN_8003b120(int);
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

/* Base of the course map effects; every member is inline, so each unit that
 * needs the table makes a weak copy (this unit's is the one linked). */
class clMapEffectParts {
public:
    clMapEffectParts() {}
    virtual ~clMapEffectParts() {}
    virtual void Update() {}
    virtual void Draw() {}
    virtual void Unk14() {}
};

/* The flock of birds on the DK course: three markers that fly along a curve
 * when a kart comes close. */
class clDKBirdB : public clMapEffectParts {
public:
    clDKBirdB();
    virtual ~clDKBirdB();
    virtual void Update();
    virtual void Draw();
    clNormal3D *model;
    Marker *markers;
};

void clDKBirdB::Draw() {
    int i;

    for (i = 0; i < 3; i++) {
        if (markers[i].state == 1 && fn_801379F0(&markers[i].pos, 30.0f)) {
            Object_SetField8_AndDirty(model, markers[i].frame);
            clNormal3D_Exec(model);
            Object_SetJObjPositionVec(model, &markers[i].pos);
            Object_SetJObjRotationY(model, markers[i].rotY);
            Object_RenderJObjTree(model, 7);
        }
    }
}

void clDKBirdB::Update() {
    clDKBirdB *self = this;
    int i;
    KartDriver *kart;
    Vec3f kp;
    Vec3f d;

    for (i = 0; i < 8; i++) {
        kart = GetKartSlotKartVariant(i);
        if (kart && kart->forceDraw) {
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
                        fn_80181F18(&sPaths[i].start, &sPaths[i].trigger, &sPaths[i].end, &self->markers[i].pos,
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

/* FAKEMATCH: never called, see the top of the file. */
static inline void *clMapEffectParts_Probe(clMapEffectParts *p) { return dynamic_cast<void *>(p); }

clDKBirdB::~clDKBirdB() {
    Object_DtorWithGXSync(model, 1);
    MemoryManager_Free(markers);
    DebugPrintf(" DeleteMapEffect : clDKBirdB\n");
}

clDKBirdB::clDKBirdB() {
    DebugPrintf(" CreateMapEffect : clDKBirdB\n");
    model = new clNormal3D((void *)sModelName, 0);
    clNormal3D_SetScale(model, 0, 0.0f, 1.0f, 0.0f, 0.0f);
    markers = (Marker *)FUN_8003b120(sizeof(Marker) * 3);
    markers[0].state = 0;
    markers[1].state = 0;
    markers[2].state = 0;
}
