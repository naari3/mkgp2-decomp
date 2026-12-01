/*
 * 0x8016A654..0x8016ACD4: clDKOstrich, the two ostriches of DK Jungle that
 * run off along a curve when a kart enters their zone and come back to
 * their start once it is out of view.
 *
 * One TU (was mapeffect/Jungle16ADraw.cpp, Jungle16AUpdate.cpp,
 * Scene_8016AABC.cpp and Jungle16ACtor.cpp), compiled with -inline deferred:
 * the definitions are in reverse address order. It owns .rodata
 * 0x8036CA00..0x8036CF68, .data 0x80491048..0x80491070, .sdata
 * 0x806CFA00..0x806CFA18 and .sdata2 0x806D8A40..0x806D8A70; the compiler
 * emits the class names, RTTI, base list and vtable.
 */
#include "game/types/clMapEffectParts.h"
#include "game/types/clNormal3D.h"
#include "game/types/Vec3f.h"

/* The part of HSD_JObj this unit touches. */
struct HSD_JObj {
    char pad00[0x14];
    unsigned int flags;
    char pad18[0x4];
    float rotX;
    float rotY;
    float rotZ;
    char pad28[0x10];
    Vec3f translate;
};

/* An area of the course given by corner points (zone.c). */
struct Zone16A {
    void *data;
    Zone16A(const void *corners, int count);
    ~Zone16A();
};

extern "C" {
void __assert(char *file, int line, char *expr);
void HSD_JObjReqAnimAll(HSD_JObj *, float);
void HSD_JObjAnimAll(HSD_JObj *);
void HSD_JObjSetMtxDirtySub(HSD_JObj *);
unsigned char fn_80137718(Vec3f *pos, Vec3f *view, float radius);
void Object_RenderJObjEx(clNormal3D *, HSD_JObj *, int);
void *GetKartSlotKartVariant(int);
float *KartDriver_GetKartRootMtx(void *);
unsigned char fn_80123480(Zone16A *, Vec3f *);
float fn_80186960(float);
void *GetCourseScene3D();
void CObj_LoadProjMatrix(void *, Vec3f *);
float *CObj_GetViewMatrix_Cached(void *);
float Vec3_Dot(const Vec3f *, const Vec3f *);
void Vec3_Subtract(const Vec3f *, const Vec3f *, Vec3f *);
void DebugPrintf(const char *fmt, ...);
void clNormal3D_SetScale(clNormal3D *, int, float, float, float, float);
HSD_JObj *ResolveJointByName(clNormal3D *, const char *);
void MemoryManager_Free(void *);
void *FUN_8003b120(unsigned long);
}

/* jobj.h inlines */
static inline unsigned char JObjMtxIsDirty(HSD_JObj *j) {
    if (!j) __assert("jobj.h", 0x25d, "jobj");
    unsigned char ret = 0;
    if (!(j->flags & 0x800000) && (j->flags & 0x40)) ret = 1;
    return ret;
}
static inline void JObjSetMtxDirty(HSD_JObj *j) {
    if (j && !JObjMtxIsDirty(j)) HSD_JObjSetMtxDirtySub(j);
}
static inline void JObjSetTranslate(HSD_JObj *j, const Vec3f *p) {
    if (!j) __assert("jobj.h", 0x3a9, "jobj");
    if (!p) __assert("jobj.h", 0x3aa, "translate");
    j->translate.x = p->x; j->translate.y = p->y; j->translate.z = p->z;
    if (!(j->flags & 0x2000000)) JObjSetMtxDirty(j);
}
static inline void JObjSetRotationY(HSD_JObj *j, float y) {
    if (!j) __assert("jobj.h", 0x2b8, "jobj");
    if (j->flags & 0x20000) __assert("jobj.h", 0x2b9, "!(jobj->flags & JOBJ_USE_QUATERNION)");
    j->rotY = y;
    if (!(j->flags & 0x2000000)) JObjSetMtxDirty(j);
}

/* One ostrich: its run from start to end. */
struct OstrichDesc {
    const char *joint;
    Vec3f start;
    float rot;
    Vec3f end;
    float unused;
};

struct Ostrich {
    HSD_JObj *joint;
    int state; /* 0 waiting, 1 running, 2 gone */
    float unused, frame;
    Vec3f pos;
    float rot;
};

class clDKOstrich : public clMapEffectParts {
public:
    clNormal3D *model;
    Zone16A *zone;
    Ostrich *birds;

    clDKOstrich();
    virtual ~clDKOstrich();
    virtual void Update();
    virtual void Draw();
};

static const float sKartTable[255] = {
    1.0f, 0.7f, 0.9f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 83.333336f, 1000.0f, 83.333336f, 2000.0f, 83.333336f, 3000.0f, 83.333336f, 4000.0f, 83.333336f, 5000.0f, 83.333336f, 0.0f, 0.0f, 500.0f, 83.333336f, 1000.0f, 83.333336f, 2000.0f, 83.333336f, 3000.0f, 83.333336f, 4000.0f, 83.333336f, 5000.0f, 83.333336f, 0.0f, 0.0f, 500.0f, 83.333336f, 1000.0f, 83.333336f, 2000.0f, 83.333336f, 3000.0f, 83.333336f, 4000.0f, 83.333336f, 5000.0f, 83.333336f, 0.0f, 0.0f, 500.0f, 83.333336f, 1000.0f, 83.333336f, 2000.0f, 83.333336f, 3000.0f, 83.333336f, 4000.0f, 83.333336f, 5000.0f, 83.333336f, 0.0f, 0.0f, 500.0f, 83.333336f, 1000.0f, 83.333336f, 2000.0f, 83.333336f, 3000.0f, 83.333336f, 4000.0f, 83.333336f, 5000.0f, 83.333336f, 0.0f, 0.0f, 500.0f, 83.333336f, 1000.0f, 83.333336f, 2000.0f, 83.333336f, 3000.0f, 83.333336f, 4000.0f, 83.333336f, 5000.0f, 83.333336f
};

static const char *sModel = "DKA_ostrich.dat";
/* The zone that starts the run: four corners. */
static const float sZone[15] = {
    399.75174f, 0.0f, -1432.4653f, 1296.6237f, 0.0f, -1432.4653f, 1296.6237f, 0.0f, 635.9445f, 399.75174f, 0.0f, 635.9445f, 0.0f, 0.0f, 0.0f
};
static const OstrichDesc sDescs[2] = {
    { "DKA_chara_DKA_ostrich_A_joint", { 817.0809f, 0.0f, -390.742f }, -0.7200006f, { 498.0452f, 0.0f, -307.23f }, -0.7200006f },
    { "DKA_chara_DKA_ostrich_B_joint", { 880.2452f, 0.0f, -417.63f }, 1.5899984f, { 1142.867f, 0.0f, -343.997f }, -0.7200006f },
};

/* Definitions in reverse address order: -inline deferred emits them backwards. */

/* opt_common_subs off: found by tools/pragmasweep.py (keeps the desc
 * pointer increment after the stores). */
#pragma push
#pragma opt_common_subs off
clDKOstrich::clDKOstrich() {
    DebugPrintf(" CreateMapEffect : clDKOstrich\n");
    model = new clNormal3D(sModel, 0);
    clNormal3D_SetScale(model, 0, 0.0f, 1.0f, 0.0f, 0.0f);
    zone = new Zone16A(sZone, 1);
    birds = (Ostrich *)FUN_8003b120(0x40);
    const OstrichDesc *desc = sDescs;
    for (int i = 0; i < 2; ++i) {
        birds[i].joint = ResolveJointByName(model, desc[i].joint);
        birds[i].pos = desc[i].start;
        birds[i].rot = desc[i].rot;
        birds[i].state = 0;
        birds[i].unused = 0.0f;
        birds[i].frame = 0.0f;
    }
}
#pragma pop

clDKOstrich::~clDKOstrich() {
    delete model;
    delete zone;
    MemoryManager_Free(birds);
    DebugPrintf(" DeleteMapEffect : clDKOstrich\n");
}

void clDKOstrich::Update() {
    const OstrichDesc *d;
    int i;
    unsigned char hit;
    hit = 0;
    for (i=0; i<8; ++i) {
        void *kart = GetKartSlotKartVariant(i);
        if (kart) {
            Vec3f p;
            p.x = KartDriver_GetKartRootMtx(kart)[3];
            p.y = KartDriver_GetKartRootMtx(kart)[7];
            p.z = KartDriver_GetKartRootMtx(kart)[11];
            if (fn_80123480(zone, &p)) hit = 1;
        }
    }
    for (i=0; i<2; ++i) {
        Ostrich *m = &birds[i];
        d = &sDescs[i];
        switch (m->state) {
        case 0:
            if (hit) m->state = 1;
            break;
        case 1:
            m->frame += 1.0f;
            if (m->frame > 25.0f) {
                float t = 1.0f - fn_80186960(90.0f * ((m->frame - 25.0f) / 155.0f));
                m->pos.x = t * (d->end.x - d->start.x) + d->start.x;
                m->pos.y = t * (d->end.y - d->start.y) + d->start.y;
                m->pos.z = t * (d->end.z - d->start.z) + d->start.z;
            }
            if (m->frame > 180.0f) birds[i].state = 2;
            break;
        case 2:
            if (!hit) {
                void *cam = GetCourseScene3D();
                if (cam) {
                    Vec3f p, dir;
                    CObj_LoadProjMatrix(cam, &p);
                    Vec3_Subtract(&d->start, &p, &p);
                    dir.x = CObj_GetViewMatrix_Cached(cam)[2];
                    dir.y = CObj_GetViewMatrix_Cached(cam)[6];
                    dir.z = CObj_GetViewMatrix_Cached(cam)[10];
                    if (Vec3_Dot(&p, &dir) < 0.0f) {
                        birds[i].pos = d->start;
                        birds[i].rot = d->rot;
                        birds[i].state = 0;
                        birds[i].unused = 0.0f;
                        birds[i].frame = 0.0f;
                    }
                }
            }
            break;
        }
    }
}

void clDKOstrich::Draw() {
    Vec3f view;
    for (int i=0; i<2; ++i) {
        if (birds[i].state != 2 && fn_80137718(&birds[i].pos, &view, 30.0f)) {
            HSD_JObjReqAnimAll(birds[i].joint, birds[i].frame);
            HSD_JObjAnimAll(birds[i].joint);
            JObjSetTranslate(birds[i].joint, &birds[i].pos);
            JObjSetRotationY(birds[i].joint, birds[i].rot);
            Object_RenderJObjEx(model, birds[i].joint, 7);
        }
    }
}
