/*
 * 0x8018D968..0x8018E37C: clRBBubble, the bubbles rising from the vents of
 * the Rainbow course road (joint "RB_road_rb_bubble_joint"): every child
 * joint is an emitter, particles of three sizes rise and sway, and the vent
 * nearest to the camera carries the bubble sound.
 *
 * One TU (was objview/fn_8018D968.cpp, fn_8018DAD0.c, misc3d/fn_8018DFC4.c,
 * objview/fn_8018E000.c and fn_8018E108.cpp), compiled with -inline deferred:
 * the definitions are in reverse address order. It owns .rodata
 * 0x80377F70..0x80378078, .data 0x80495E50..0x80495E80 and .sdata
 * 0x806CFC18..0x806CFC30; the compiler emits the class names, RTTI, base list
 * and __vt__9clCGameKP.
 */
#include "game/types/clMapEffectParts.h"
#include "game/types/clNormal3D.h"
#include "game/types/HSD_TObj.h"
#include "game/types/HSD_DObj.h"

typedef float Mtx[3][4];

/* A C aggregate, as in the old C units: `nearest = origin` is then a word
 * copy (lwz/stw), not a float member copy. */
#pragma cplusplus off
#include "game/types/c_region.h"
C_REGION_BEGIN
typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;
C_REGION_END
#pragma cplusplus on
struct HSD_JObj;
struct HSD_MObj;
struct HSD_CObj;

/* The model joints as this unit reads them (HSD_JObj). */
struct BubbleJoint {
    char pad0[8];
    BubbleJoint *next;
    BubbleJoint *parent;
    BubbleJoint *child;
    unsigned int flags;
    char pad18[0x20];
    Vec3 pos;
};

struct GXChannel {
    GXChannel(HSD_JObj *jobj, HSD_DObj *dobj, unsigned int flags, int n);
    ~GXChannel();
    unsigned char pad[0x14];
};

extern "C" {
HSD_JObj *Archive_GetRootJObj(clNormal3D *model);
HSD_JObj *ResolveJointByName(clNormal3D *model, const char *name);
void HSD_JObjSetFlags(HSD_JObj *jobj, unsigned int flags);
HSD_DObj *HSD_JObjGetDObj(HSD_JObj *jobj);
void fn_80182644(HSD_MObj *mobj, unsigned int flags);
HSD_TObj *HSD_MObjGetTObj(HSD_MObj *mobj);
void HSD_DObjSetFlags(HSD_DObj *dobj, unsigned int flags);
void HSD_DObjClearFlags(HSD_DObj *dobj, unsigned int flags);
void Object_SetJObjPositionXYZ(clNormal3D *, float, float, float);
void Object_SetJObjScaleXYZ(clNormal3D *, float, float, float);
void Object_RenderJObjTree(clNormal3D *, int);
void PSMTXInverse(float (*src)[4], float (*dst)[4]);
void PSMTXMultVec(float (*m)[4], Vec3 *src, Vec3 *dst);
void TObjTranslate(HSD_TObj *tobj, float u, float v);
HSD_CObj *HSD_CObjGetCurrent(void);
Mtx *HSD_CObjGetInvViewingMtxPtr(HSD_CObj *cobj);
void PSMTXCopy(const Mtx src, Mtx dst);
unsigned char Cull_SphereVisible(Vec3 *pos, float radius);
void PSMTXScale(Mtx m, float x, float y, float z);
void PSMTXConcat(const Mtx a, const Mtx b, Mtx ab);
void Object_SetColorAlphaOnly(clNormal3D *model, float alpha, int idx);
void GXChannel_PushTransform(GXChannel *ch, Mtx m);
void *GetCourseScene3D(void);
void CObj_LoadProjMatrix(void *, Vec3 *);
void Vec3_Subtract(const Vec3 *, const Vec3 *, Vec3 *);
float PSVECSquareMag(const Vec3 *);
float LUT_Sin12Bit(float);
void __assert(char *, int, char *);
unsigned char SoundMgr_IsActive(int);
void SoundMgr_Stop(int);
void SoundMgr_PlaySE(int);
void SoundMgr_SetPos(int, const Vec3 *);
void *AllocArray(unsigned long);
void MemoryManager_Free(void *p);
void DebugPrintf(const char *fmt, ...);
extern const float lbl_806D93E8, lbl_806D93EC;
extern const float lbl_806D93F0, lbl_806D93F4, lbl_806D93F8;
extern const float lbl_806D940C, lbl_806D9410, lbl_806D9414, lbl_806D9418, lbl_806D941C;
extern float lbl_80495994[64], lbl_80495A94[48];
extern char lbl_806D93FC[7], lbl_806D9404[5];
}

/* Bubble resources, particle parameters, and shared nearest-position origin. */
static const char sSmallModel[18] = "bubbles_small.dat";
static const char sMiddleModel[19] = "bubbles_middle.dat";
static const char sLargeModel[18] = "bubbles_large.dat";
static const float scale[3] = {5.0f, 5.0f, 5.0f};
static const float speed[3] = {1.6f, 1.3f, 1.0f};
static const float frequency[3] = {20.0f, 14.0f, 10.0f};
static const float amplitude[3] = {2.0f, 1.5f, 1.0f};
static const float fadeStart[3] = {60.0f, 90.0f, 120.0f};
static const float fadeEnd[3] = {90.0f, 120.0f, 150.0f};
static const char sJointNameText[24] = "RB_road_rb_bubble_joint";
static const Vec3 origin = {0.0f, 0.0f, 0.0f};

static const char *sBubbleModels[3] = { sSmallModel, sMiddleModel, sLargeModel };
static const char *sJointName = sJointNameText;

struct Emitter {
    BubbleJoint *joint;
    unsigned char delay, burst;
    char pad[2];
};

struct Particle {
    unsigned char type;
    char pad[3];
    Vec3 pos;
    float age, scale, speed, frequency, amplitude, offset, alpha;
};

class clRBBubble : public clMapEffectParts {
public:
    Emitter *emitters;
    int count;
    clNormal3D **models;
    Particle *parts;
    int rand64, rand48;

    clRBBubble(clNormal3D *course);
    virtual ~clRBBubble();
    virtual void Update();
    virtual void Draw();
    virtual void Enable(bool on);
};

static inline BubbleJoint *child(BubbleJoint *p) { if (p == 0) return 0; return p->child; }
static inline BubbleJoint *next(BubbleJoint *p) { if (p == 0) return 0; return p->next; }

/* Definitions in reverse address order: -inline deferred emits them backwards. */

clRBBubble::clRBBubble(clNormal3D *root) {
    DebugPrintf(" CreateMapEffect : clRBBubble\n");
    emitters = 0; count = 0; models = 0; parts = 0; rand64 = 0; rand48 = 0;
    if (root == 0) return;
    BubbleJoint *joint = (BubbleJoint *)ResolveJointByName(root, sJointName);
    if (joint == 0) return;
    BubbleJoint *j;
    for (j = child(joint); j; j = next(j)) count++;
    if (count == 0) return;
    emitters = (Emitter *)AllocArray(count * sizeof(Emitter));
    int i;
    for (i = 0, j = child(joint); j && i < count; j = next(j), i++) {
        emitters[i].joint = j; emitters[i].delay = 0; emitters[i].burst = 0;
    }
    models = (clNormal3D **)AllocArray(3 * sizeof(clNormal3D *));
    for (i = 0; i < 3; i++) models[i] = new clNormal3D(sBubbleModels[i], 1);
    parts = (Particle *)AllocArray(60 * sizeof(Particle));
    for (i = 0; i < 60; i++) parts[i].type = 3;
}

clRBBubble::~clRBBubble() {
    int i;
    if (SoundMgr_IsActive(0x38)) SoundMgr_Stop(0x38);
    if (emitters != 0) MemoryManager_Free(emitters);
    if (models != 0) {
        for (i = 0; i < 3; i++) {
            if (models[i] != 0) delete models[i];
        }
        MemoryManager_Free(models);
    }
    if (parts != 0) MemoryManager_Free(parts);
    DebugPrintf(" DeleteMapEffect : clRBBubble\n");
}

void clRBBubble::Enable(bool on) {
    if (!on && SoundMgr_IsActive(0x38)) {
        SoundMgr_Stop(0x38);
    }
}

static inline Particle *FreeParticle(clRBBubble *o) {
    int i;
    for(i=0;i<60;i++) if(o->parts[i].type==3) return &o->parts[i];
    return 0;
}
static inline void UpdateParticles(clRBBubble *o) {
    Particle *p;
    int i;
    for(i=0;i<60;i++) {
        float start;
        p=&o->parts[i];
        if(p->type==3) continue;
        p->pos.y+=p->speed;
        p->offset=p->amplitude*LUT_Sin12Bit(p->age*p->frequency);
        start=fadeStart[p->type];
        if(p->age<start) p->alpha=lbl_806D941C;
        else p->alpha=lbl_806D941C-(p->age-start)/(fadeEnd[p->type]-start);
        { float age=p->age+lbl_806D941C;
        p->age=age;
        if(age>=fadeEnd[p->type]) p->type=3; }
    }
}
static inline BubbleJoint *GetJoint(Emitter *e) {
    BubbleJoint *joint=e->joint;
    if(!joint) __assert(lbl_806D93FC,0x3e4,lbl_806D9404);
    return joint;
}
/* The joint is read through two inline levels: its temp is then created
 * after UpdateParticles' locals (inlines expand level by level), so it is
 * coloured just before the final loop's offset IV and frees r26 for it. */
static inline void CopyPos(Vec3 *pos, BubbleJoint *joint) {
    pos->x=joint->pos.x; pos->y=joint->pos.y; pos->z=joint->pos.z;
}
void clRBBubble::Update() {
    clRBBubble *o = this;
    void *camera;
    Vec3 eye, pos, delta, nearest;
    float zero, best, dist, r;
    int i;
    Emitter *e;
    Particle *p;
    if (!o->count) return;
    camera=GetCourseScene3D();
    if (!camera) return;
    CObj_LoadProjMatrix(camera,&eye);
    nearest=origin;
    best=lbl_806D93F8;
    zero=lbl_806D93F0;
    for(i=0;i<o->count;i++) {
        e=&o->emitters[i];
        CopyPos(&pos, GetJoint(e));
        Vec3_Subtract(&pos,&eye,&delta);
        dist=PSVECSquareMag(&delta);
        if(best<zero || dist<best) { best=dist; nearest.x=pos.x; nearest.y=pos.y; nearest.z=pos.z; }
        if(e->delay) { e->delay--; continue; }
        if (!(dist<lbl_806D940C)) continue;
        p=FreeParticle(o);
        if(!p) continue;
        if(++o->rand64>=64) o->rand64=0;
        r=lbl_806D9410*lbl_80495994[o->rand64]-lbl_806D9414;
        p->pos.x=pos.x; p->pos.y=pos.y; p->pos.z=pos.z;
        if(++o->rand48>=48) o->rand48=0;
        p->type=(int)(lbl_806D9418*lbl_80495A94[o->rand48]);
        p->age=lbl_806D93F0;
        p->scale=r*scale[p->type]+scale[p->type];
        p->speed=r*speed[p->type]+speed[p->type];
        p->frequency=frequency[p->type]-r*frequency[p->type];
        p->amplitude=amplitude[p->type]-r*amplitude[p->type];
        p->offset=lbl_806D93F0;
        p->alpha=lbl_806D941C;
        e->burst++;
        if(e->burst>=15) { e->burst=0; e->delay=60; }
        else e->delay=10;
    }
    if(!SoundMgr_IsActive(0x38)) SoundMgr_PlaySE(0x38);
    SoundMgr_SetPos(0x38,&nearest);
    UpdateParticles(o);
}

void clRBBubble::Draw() {
    clRBBubble *o = this;
    HSD_CObj *cobj;
    Mtx inv;
    Mtx m;
    Mtx sc;
    int i;
    int j;
    Particle *p;

    if (o->count == 0) return;
    cobj = HSD_CObjGetCurrent();
    if (cobj == 0) return;
    PSMTXCopy(*HSD_CObjGetInvViewingMtxPtr(cobj), inv);
    inv[0][3] = lbl_806D93F0;
    inv[1][3] = lbl_806D93F0;
    inv[2][3] = lbl_806D93F0;
    for (i = 0; i < 3; i++) {
        GXChannel ch(Archive_GetRootJObj(o->models[i]), HSD_JObjGetDObj(Archive_GetRootJObj(o->models[i])), 0x40000000, 1);
        for (j = 0; j < 60; j++) {
            p = &o->parts[j];
            if (p->type == i && Cull_SphereVisible(&p->pos, lbl_806D93F4)) {
                PSMTXScale(sc, p->scale, p->scale, p->scale);
                PSMTXConcat(sc, inv, m);
                m[0][3] = p->offset * inv[0][0] + p->pos.x;
                m[1][3] = p->pos.y;
                m[2][3] = p->offset * inv[2][0] + p->pos.z;
                Object_SetColorAlphaOnly(o->models[i], p->alpha, 0);
                GXChannel_PushTransform(&ch, m);
            }
        }
    }
}
