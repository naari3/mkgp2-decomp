/*
 * 0x8018F1B0..0x8018FBF4: clRipple, the ripples on the water of the Mario
 * highway courses: pairs of joints whose vertex positions are blended back
 * and forth (a morph between two copies of the same mesh) while their
 * materials fade.
 *
 * One TU (was objview/fn_8018F1B0.c, fn_8018F1E0.c, fn_8018F4A4.c,
 * fn_8018F614.cpp, zprobe/fn_8018F7D4.c and objview/fn_8018F8A8.c),
 * compiled with -inline deferred: the definitions are in reverse address
 * order. It owns .rodata 0x80378210..0x80378524, .data
 * 0x80495ED0..0x80495EF8, .sdata 0x806CFC58..0x806CFC78 and .sdata2
 * 0x806D9488..0x806D94C0; the compiler emits the class names, RTTI, base
 * list and __vt__9clCGameKP.
 */
#include "game/types/clMapEffectParts.h"
#include "game/types/clNormal3D.h"
#include "game/types/gx_data.h"
#ifdef __MWERKS__
#include "libc/stdint.h"
#else
#include <stdint.h>
#endif

struct HSD_JObj;

/* The display object views this unit reads (HSD_DObj, HSD_VtxDescList). */
typedef struct MorphAttr { int attr,unused,type,format; unsigned short unknown,stride; void *data; } MorphAttr;
typedef struct MorphHandle { char pad[8]; MorphAttr *attrs; } MorphHandle;
typedef struct MorphDObj { char pad8[8]; void *material; MorphHandle *handle; } MorphDObj;
typedef struct MorphVec { float x,y,z; } MorphVec;

extern "C" {
void DebugPrintf(const char *fmt, ...);
void *HSD_MemAlloc(unsigned int size);
void HSD_Free(void *p);
void *memcpy(void *dst, const void *src, unsigned int n);
MorphDObj *HSD_JObjGetDObj(HSD_JObj *jobj);
int DList_CountVertices(MorphHandle *h);
unsigned char DList_GetIndices(MorphHandle *h, int attr, void *out, int count);
unsigned char DList_SetSequentialIndices(MorphHandle *h, int attr);
void DList_SetIndices(MorphHandle *h, int attr, void *indices, int count);
float LUT_Sin12Bit(float a);
void SetMObjFlag(void *material, int alpha);
void DCFlushRange(void *p, unsigned int n);
void GXInvalidateVtxCache(void);
void Object_RenderJObjTree(clNormal3D *model, int mask);
HSD_JObj *ResolveJointByName(clNormal3D *model, const char *name);
void MObjDefaultClass_Override(void);
void MObjDefaultClass_Restore(void);
extern int g_cupId;
extern int g_courseVariantIdx;
}

/* Two joints of the same mesh; their positions are blended into output. */
struct MorphNode {
    MorphNode *next;
    MorphDObj *obj[2];
    MorphAttr *original[2];
    MorphAttr *copy[2];
    MorphVec *input[2];
    unsigned short *indices[2];
    MorphVec *output[2];
    int count;

    void Clear() {
        obj[0]=0; original[0]=0; copy[0]=0; input[0]=0; output[0]=0; indices[0]=0;
        obj[1]=0; original[1]=0; copy[1]=0; input[1]=0; output[1]=0; indices[1]=0;
        count=0;
    }
    MorphNode(HSD_JObj *a, HSD_JObj *b) {
        MorphNode *n=this;
        MorphNode *cur;
        MorphHandle **h;
        int *sz;
        int i,j,attr,bytes;
        n->next=0;
    n->Clear();
    {
        int sizes[2] = { -1, -1 };
        MorphHandle *handles[2] = { 0, 0 };
        n->obj[0]=HSD_JObjGetDObj(a);
        n->obj[1]=HSD_JObjGetDObj(b);
        handles[0]=n->obj[0] ? n->obj[0]->handle : 0;
        handles[1]=n->obj[1] ? n->obj[1]->handle : 0;
        if (!handles[0] || !handles[1]) goto fail;
        n->count=DList_CountVertices(handles[0]);
        if (n->count<=0) goto fail;
        if (n->count!=DList_CountVertices(handles[1])) goto fail;
        h=handles;
        sz=sizes;
        /* fakematch (permuter): OR has the same scheduling rank as the
         * two stack addresses. Identical operands encode a register move.
         * natural: cur=n; */
        cur=(MorphNode *)((uintptr_t)n | (uintptr_t)(void *)n);
        for (i=0;i<2;i++,h++,cur=(MorphNode *)((char *)cur+4),sz++) {
            cur->original[0]=(*h)->attrs;
            for (j=0;(attr=cur->original[0][j].attr)!=255;j++) {
                MorphAttr *d=&cur->original[0][j];
                if (attr==9) {
                    if (d->type!=1) goto fail;
                    if (d->format!=4) goto fail;
                    *sz=j;
                    cur->input[0]=(MorphVec *)cur->original[0][j].data;
                }
            }
            if (j<=0 || *sz<0) goto fail;
            bytes=(j+1)*24;
            cur->copy[0]=(MorphAttr *)HSD_MemAlloc(bytes);
            if (!cur->copy[0]) goto fail;
            memcpy(cur->copy[0],cur->original[0],bytes);
            cur->indices[0]=(unsigned short *)HSD_MemAlloc(n->count*2);
            if (!cur->indices[0]) goto fail;
            if (!DList_GetIndices(*h,9,cur->indices[0],n->count)) goto fail;
            cur->output[0]=(MorphVec *)HSD_MemAlloc(n->count*12);
            if (!cur->output[0]) goto fail;
            if (!DList_GetIndices(*h,9,cur->indices[0],n->count)) goto fail;
        }
        if (!DList_SetSequentialIndices(handles[0],9)) goto fail;
        if (!DList_SetSequentialIndices(handles[1],9)) goto fail;
        handles[0]->attrs=n->copy[0];
        n->copy[0][sizes[0]].data=n->output[0];
        handles[1]->attrs=n->copy[1];
        n->copy[1][sizes[1]].data=n->output[1];
        return;
    fail:
        for (i=0;i<2;i++) {
            if (n->copy[i]) HSD_Free(n->copy[i]);
            if (n->indices[i]) HSD_Free(n->indices[i]);
            if (n->output[i]) HSD_Free(n->output[i]);
        }
        n->Clear();
        return;
    }
}
    ~MorphNode() {
        int i;
        for (i = 0; i < 2; i++) {
            if (obj[i] != 0) {
                MorphHandle *t = obj[i] ? obj[i]->handle : 0;
                DList_SetIndices(t, 9, indices[i], count);
                t->attrs = original[i];
            }
            if (copy[i] != 0) HSD_Free(copy[i]);
            if (indices[i] != 0) HSD_Free(indices[i]);
            if (output[i] != 0) HSD_Free(output[i]);
        }
        Clear();
    }
    void Append(MorphNode *item) {
        if (next != 0) {
            next->Append(item);
        } else {
            next = item;
        }
    }
};

struct Pair {
    const char *a, *b;
};

class clRipple : public clMapEffectParts {
public:
    clNormal3D *model;
    float phase;
    MorphNode *head;

    clRipple();
    virtual ~clRipple();
    virtual void Update();
    virtual void Draw();
};

static const char *sDayModel = "ripple.dat";
static const Pair sDayPairs[3] = {
    { "ef_MR_ripple_ripple_a1_joint", "ef_MR_ripple_ripple_a2_joint" },
    { "ef_MR_ripple_ripple_b1_joint", "ef_MR_ripple_ripple_b2_joint" },
    { "ef_MR_ripple_ripple_c1_joint", "ef_MR_ripple_ripple_c2_joint" },
};
static const char *sTwilightModel = "ripple_tw.dat";
static const Pair sTwilightPairs[3] = {
    { "ef_MR_ripple_tw_ripple_a1_joint", "ef_MR_ripple_tw_ripple_a2_joint" },
    { "ef_MR_ripple_tw_ripple_b1_joint", "ef_MR_ripple_tw_ripple_b2_joint" },
    { "ef_MR_ripple_tw_ripple_c1_joint", "ef_MR_ripple_tw_ripple_c2_joint" },
};
static const char *sNightModel = "ripple_ni.dat";
static const Pair sNightPairs[3] = {
    { "ef_MR_ripple_ni_ripple_a1_joint", "ef_MR_ripple_ni_ripple_a2_joint" },
    { "ef_MR_ripple_ni_ripple_b1_joint", "ef_MR_ripple_ni_ripple_b2_joint" },
    { "ef_MR_ripple_ni_ripple_c1_joint", "ef_MR_ripple_ni_ripple_c2_joint" },
};

static inline float Clamp(float f) {
    return f<0.0f ? 0.0f : (f>1.0f ? 1.0f : f);
}
static inline void BlendVector(MorphVec *dst, const MorphVec *b, const MorphVec *a, float blend) {
    int component;
    float *out=(float *)dst;
    const float *to=(const float *)a;
    const float *from=(const float *)b;
    for (component=0;component<3;component++) {
        GXDATA_SET_F32(&out[component],blend*(GXDATA_F32(&to[component])-GXDATA_F32(&from[component]))+GXDATA_F32(&from[component]));
    }
}
static inline void MorphBlend(MorphNode *n, int side, float blend) {
    int i;
    for (i=0;i<n->count;i++) {
        MorphVec *a=&n->input[0][n->indices[0][i]];
        MorphVec *b=&n->input[1][n->indices[1][i]];
        MorphVec *dst=&n->output[side][i];
        BlendVector(dst,b,a,blend);
    }
}
static inline void MorphSides(MorphNode *n, float angles[2]) {
    int side;
    for (side=0;side<2;side++) {
        float blend,alpha;
        void *material;
        blend=0.5f*(1.0f+LUT_Sin12Bit(angles[side]));
        if (angles[side]<90.0f || angles[side]>=270.0f) {
            alpha=2.0f*blend;
        } else {
            float t=(angles[side]-90.0f)/180.0f;
            blend=1.0f-0.20000000298023224f*(1.0f-blend);
            alpha=1.0f-1.5f*t;
        }
        blend=Clamp(blend);
        alpha=Clamp(alpha);
        material=n->obj[side] ? n->obj[side]->material : 0;
        if (material) SetMObjFlag(material,(int)(255.0f*alpha));
        MorphBlend(n,side,blend);
    }
}

/* Definitions in reverse address order: -inline deferred emits them backwards. */

clRipple::clRipple() {
    const char *cursor;
    HSD_JObj *b;
    HSD_JObj *a;
    const Pair *pairs;
    const char *name;
    int count;
    DebugPrintf(" CreateMapEffect : clRipple\n");
    model=0; head=0; phase=0.0f;
    name=0; pairs=0; count=0;
    switch (g_cupId) {
    case 1:
        switch (g_courseVariantIdx) {
        case 0: name=sDayModel; pairs=sDayPairs; count=3; break;
        case 1: name=sTwilightModel; pairs=sTwilightPairs; count=3; break;
        case 2: name=sNightModel; pairs=sNightPairs; count=3; break;
        }
        break;
    case 9: name=sDayModel; pairs=sDayPairs; count=3; break;
    }
    if (!name || !pairs) return;
    MObjDefaultClass_Override();
    model=new clNormal3D(name,0);
    MObjDefaultClass_Restore();
    cursor=(const char *)pairs;
    for (int i=0;i<count;cursor+=8,i++) {
        a=ResolveJointByName(model,((const Pair *)cursor)->a);
        b=ResolveJointByName(model,((const Pair *)cursor)->b);
        if (a && b) {
            MorphNode *n=new MorphNode(a,b);
            if (head) head->Append(n);
            else head=n;
        }
    }
}

clRipple::~clRipple() {
    MorphNode *n;
    MorphNode *cur;
    n = head;
    while (n != 0) {
        cur = n;
        n = n->next;
        delete cur;
    }
    if (model != 0) delete model;
    model = 0;
    head = 0;
    DebugPrintf(" DeleteMapEffect : clRipple\n");
}

void clRipple::Update() {
    MorphNode *n;
    if (model) {
        phase += 0.6666666865348816f;
        if (phase>=360.0f) phase-=360.0f;
        for (n=head;n;n=n->next) {
            float p=phase;
            if (n->obj[0] && n->obj[1]) {
                float angles[2];
                angles[0]=p;
                angles[1]=180.0f+p;
                if (angles[1]>=360.0f) angles[1]-=360.0f;
                MorphSides(n,angles);
                DCFlushRange(n->output[0],n->count*12);
                DCFlushRange(n->output[1],n->count*12);
            }
        }
        GXInvalidateVtxCache();
    }
}

void clRipple::Draw() {
    if (model != 0) {
        Object_RenderJObjTree(model, 7);
    }
}
