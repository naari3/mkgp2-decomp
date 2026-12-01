/* Draft for docs/notes/rtti_classes.md "Tried and left: clDKBirdB": every
 * function the right size, name/vtable/base-destructor order wrong. */
/*
 * 0x80169E34..0x8016A2C0: clDKBirdB, the three birds of the DK course that
 * fly up along a curve when a kart comes close, and the out-of-line members
 * of their base clMapEffectParts (Enable, the deleting destructor, Update,
 * Draw), whose vtable this unit therefore owns.
 *
 * One TU (was CourseMarker.cpp and the autodata it read), compiled with
 * -inline deferred: the definitions are in reverse address order. It owns
 * .rodata 0x8036C8B0..0x8036C990, .data 0x80490FE0..0x80491020 and .sdata
 * 0x806CF9D8..0x806CF9F0; the compiler emits the class names, RTTI, base
 * list and both vtables.
 */
#include "game/types/clMapEffectParts.h"
#include "game/types/clNormal3D.h"
#include "game/types/Vec3f.h"
#include "game/types/KartDriver.h"

/* A bird's flight: from start up through trigger (also the point a kart has
 * to come near) to end. */
struct MarkerPath {
    Vec3f start;
    Vec3f trigger;
    Vec3f end;
};

typedef struct Marker {
    int state;
    float t;
    float frame;
    Vec3f pos;
    float rotY;
} Marker;

extern "C" {
unsigned char fn_801379F0(Vec3f *, float);
void Object_SetField8_AndDirty(clNormal3D *, float);
void clNormal3D_Exec(clNormal3D *);
void Object_SetJObjPositionVec(clNormal3D *, Vec3f *);
void Object_SetJObjRotationY(clNormal3D *, float);
void Object_RenderJObjTree(clNormal3D *, int);
KartDriver *GetKartSlotKartVariant(int);
float *KartDriver_GetKartRootMtx(KartDriver *);
void Vec3_Subtract(const Vec3f *, Vec3f *, Vec3f *);
float PSVECSquareMag(Vec3f *);
void fn_80181F18(const Vec3f *, const Vec3f *, const Vec3f *, Vec3f *, float);
double atan2(double, double);
void MemoryManager_Free(void *);
void DebugPrintf(const char *, ...);
void clNormal3D_SetScale(clNormal3D *, int, float, float, float, float);
void *FUN_8003b120(int);
}

class clDKBirdB : public clMapEffectParts {
public:
    clNormal3D *model;
    Marker *markers;

    clDKBirdB();
    virtual ~clDKBirdB();
    virtual void Update();
    virtual void Draw();
};

static const char *sModel = "DKA_bbird.dat";
static const MarkerPath sPaths[3] = {
    { { 495.8888f, 219.7291f, -338.612f }, { 837.8581f, 86.7647f, -338.786f }, { 1179.826f, 219.7291f, -338.96f } },
    { { 839.8747f, 303.484f, 1954.701f }, { 646.2736f, 79.5133f, 1742.35f }, { 416.6758f, 94.8638f, 1459.574f } },
    { { -386.827f, 219.7291f, -1117.14f }, { -44.8578f, 86.7647f, -1117.32f }, { 297.111f, 219.7291f, -1117.49f } }
};

/* Definitions in address order. */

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
                    if (markers[i].state == 0) {
                        markers[i].state = 1;
                        markers[i].t = 0.0f;
                        markers[i].frame = 0.0f;
                        kp = sPaths[i].start;
                    }
                } else if (markers[i].state == 2) {
                    markers[i].state = 0;
                }
                if (markers[i].state == 1) {
                    markers[i].frame += 1.0f;
                    markers[i].t += 0.0055555557f;
                    if (markers[i].t < 1.0f) {
                        d.x = markers[i].pos.x;
                        d.y = markers[i].pos.y;
                        d.z = markers[i].pos.z;
                        fn_80181F18(&sPaths[i].start, &sPaths[i].trigger, &sPaths[i].end, &markers[i].pos,
                                    markers[i].t);
                        markers[i].rotY = atan2(markers[i].pos.x - d.x,
                                                      markers[i].pos.z - d.z);
                    } else {
                        markers[i].state = 2;
                    }
                }
            }
            return;
        }
    }
}

clDKBirdB::~clDKBirdB() {
    delete model;
    MemoryManager_Free(markers);
    DebugPrintf(" DeleteMapEffect : clDKBirdB\n");
}

clDKBirdB::clDKBirdB() {
    DebugPrintf(" CreateMapEffect : clDKBirdB\n");
    model = new clNormal3D(sModel, 0);
    clNormal3D_SetScale(model, 0, 0.0f, 1.0f, 0.0f, 0.0f);
    markers = (Marker *)FUN_8003b120(sizeof(Marker) * 3);
    markers[0].state = 0;
    markers[1].state = 0;
    markers[2].state = 0;
}

void clMapEffectParts::Enable(bool on) {
}

void clMapEffectParts::Update() {
}

void clMapEffectParts::Draw() {
}
