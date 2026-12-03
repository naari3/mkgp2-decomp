/*
 * 0x8018FBF4..0x8019032C: clSea, the moving sea surface of the Mario
 * highway courses (kaimen = sea surface). The model's sea joint gets a
 * WaveTex: a copy of its texture-coordinate attribute list whose UVs are
 * rewritten every frame from two sine waves, plus a scrolling texture.
 *
 * One TU, compiled with -inline deferred: the definitions are in reverse
 * address order. It owns .rodata 0x80378528..0x803785F8, .data
 * 0x80495EF8..0x80495F20, .sdata 0x806CFC78..0x806CFCA0 and .sdata2
 * 0x806D94C0..0x806D94F0; the compiler emits the class name, RTTI, base list
 * and __vt__9clCGameKP.
 */
#include "game/types/clMapEffectParts.h"
#include "game/types/clNormal3D.h"
#include "game/types/UV.h"
#include "game/types/gx_data.h"

struct HSD_JObj;

/* A display object's vertex attribute list (HSD_VtxDescList). */
struct VtxAttr {
    int attr;
    int unused;
    int type;
    int format;
    unsigned short unknown, stride;
    void *data;
};
struct VtxHandle {
    char pad[8];
    VtxAttr *attrs;
};
struct DObj {
    char pad[8];
    void *mobj;
    VtxHandle *handle;
};

extern "C" {
DObj *HSD_JObjGetDObj(HSD_JObj *jobj);
void *HSD_MemAlloc(unsigned int size);
void HSD_Free(void *p);
void *memcpy(void *dst, const void *src, unsigned int n);
int DList_CountVertices(VtxHandle *h);
unsigned char DList_GetIndices(VtxHandle *h, int attr, void *out, int count);
unsigned char DList_SetSequentialIndices(VtxHandle *h, int attr);
void DList_SetIndices(VtxHandle *h, int attr, void *indices, int count);
void *HSD_MObjGetTObj(void *mobj);
void TObjTranslate(void *tobj, float u, float v);
float LUT_CosineDeg(float a);
float LUT_Sin12Bit(float a);
void DCFlushRange(void *p, unsigned int n);
void Object_RenderJObjTree(clNormal3D *model, int mask);
HSD_JObj *Archive_GetRootJObj(clNormal3D *model);
HSD_JObj *ResolveJointByName(clNormal3D *model, const char *name);
void JObjTree_SetMObjBufferPreset(HSD_JObj *jobj, int flag);
void DebugPrintf(const char *fmt, ...);
extern int g_cupId;
extern int g_courseVariantIdx;
}

/* Texture-coordinate wave on one joint of the sea model. */
struct WaveTex {
    float speedU, speedV;
    float scaleU, scaleV;
    float ampU, ampV;
    float freqU, freqV;
    DObj *node;
    VtxHandle *handle;
    VtxAttr *copy, *original;
    int attrIndex, count;
    unsigned short *indices;
    UV *output, *input;
    float phaseU, phaseV;

    WaveTex(HSD_JObj *joint);
    ~WaveTex() {
        if (handle != 0) {
            DList_SetIndices(handle, 13, indices, count);
            handle->attrs = original;
        }
        if (copy != 0) HSD_Free(copy);
        if (indices != 0) HSD_Free(indices);
        if (output != 0) HSD_Free(output);
    }
    void Reset() {
        node = 0;
        handle = 0;
        copy = 0;
        original = 0;
        attrIndex = -1;
        count = 0;
        indices = 0;
        output = 0;
        input = 0;
        phaseU = 0.0f;
        phaseV = 0.0f;
        speedU = 3.0f;
        speedV = 3.0f;
        scaleU = 5e-6f;
        scaleV = 5e-6f;
        ampU = 5e-4f;
        ampV = 5e-4f;
        freqU = 32.0f;
        freqV = 32.0f;
    }
    void UpdateUV() {
        UV *src;
        UV *dst;
        int i;
        float fu, fv;
        fu = 360.0f * freqU;
        fv = 360.0f * freqV;
        for (i = 0; i < count; i++) {
            dst = &output[i];
            src = &input[indices[i]];
            GXDATA_SET_F32(&dst->u, ampU * LUT_CosineDeg(GXDATA_F32(&src->u) * fu + phaseV) + GXDATA_F32(&src->u));
            GXDATA_SET_F32(&dst->v, ampV * LUT_Sin12Bit(GXDATA_F32(&src->v) * fv + phaseV) + GXDATA_F32(&src->v));
        }
    }
};

class clSea : public clMapEffectParts {
public:
    clNormal3D *model;
    WaveTex *wave;

    clSea();
    virtual ~clSea();
    virtual void Update();
    virtual void Draw();
};

static const char *sDayModel = "sea_day.dat";
static const char *sDayJoint = "MR_highway_kaimen_joint";
static const char *sTwilightModel = "sea_twilight.dat";
static const char *sTwilightJoint = "kaimen_tw_dp_kaimen_tw_joint";
static const char *sNightModel = "sea_night.dat";
static const char *sNightJoint = "MR_highway_kaimen_ni_joint";

/* Definitions in reverse address order: -inline deferred emits them backwards. */

WaveTex::WaveTex(HSD_JObj *joint) {
    int i, bytes, attr;
    Reset();
    node = HSD_JObjGetDObj(joint);
    handle = node ? node->handle : 0;
    if (!handle) goto fail;
    original = handle->attrs;
    for (i = 0; (attr = original[i].attr) != 255; i++) {
        VtxAttr *a = &original[i];
        if (attr == 13) {
            if (a->type != 1) goto fail;
            if (a->format != 4) goto fail;
            attrIndex = i;
            input = (UV *)original[i].data;
        }
    }
    if (i <= 0 || attrIndex < 0) goto fail;
    bytes = (i + 1) * 24;
    copy = (VtxAttr *)HSD_MemAlloc(bytes);
    if (!copy) goto fail;
    memcpy(copy, original, bytes);
    count = DList_CountVertices(handle);
    if (count <= 0) goto fail;
    indices = (unsigned short *)HSD_MemAlloc(count * 2);
    if (!indices) goto fail;
    output = (UV *)HSD_MemAlloc(count * original[attrIndex].stride);
    if (!output) goto fail;
    if (!DList_GetIndices(handle, 13, indices, count)) goto fail;
    if (!DList_SetSequentialIndices(handle, 13)) goto fail;
    handle->attrs = copy;
    copy[attrIndex].data = output;
    return;
fail:
    if (copy) HSD_Free(copy);
    if (indices) HSD_Free(indices);
    if (output) HSD_Free(output);
    Reset();
}

clSea::clSea() {
    const char *name;
    const char *joint;
    DebugPrintf(" CreateMapEffect : clSea\n");
    model = 0;
    wave = 0;
    name = 0;
    joint = 0;
    switch (g_cupId) {
    case 1:
        switch (g_courseVariantIdx) {
        case 0:
            name = sDayModel;
            joint = sDayJoint;
            break;
        case 1:
            name = sTwilightModel;
            joint = sTwilightJoint;
            break;
        case 2:
            name = sNightModel;
            joint = sNightJoint;
            break;
        }
        break;
    case 9:
        name = sDayModel;
        joint = sDayJoint;
        break;
    }
    if (name == 0 || joint == 0) return;
    model = new clNormal3D(name, 0);
    JObjTree_SetMObjBufferPreset(Archive_GetRootJObj(model), 1);
    wave = new WaveTex(ResolveJointByName(model, joint));
    wave->speedU = 1.0f;
    wave->speedV = 1.2f;
    wave->scaleU = 1e-4f;
    wave->scaleV = 1e-4f;
    wave->ampU = 1e-3f;
    wave->ampV = 1e-3f;
    wave->freqU = 32.0f;
    wave->freqV = 32.0f;
}

clSea::~clSea() {
    if (wave != 0) delete wave;
    if (model != 0) delete model;
    DebugPrintf(" DeleteMapEffect : clSea\n");
}

void clSea::Update() {
    WaveTex *w = wave;
    if (w && w->node) {
        w->phaseU += w->speedU;
        if (w->phaseU >= 360.0f) w->phaseU -= 360.0f;
        w->phaseV += w->speedV;
        if (w->phaseV >= 360.0f) w->phaseV -= 360.0f;
        TObjTranslate(HSD_MObjGetTObj(w->node ? w->node->mobj : 0), w->scaleU, w->scaleV);
        w->UpdateUV();
        DCFlushRange(w->output, w->count * 8);
    }
}

void clSea::Draw() {
    if (model != 0) {
        Object_RenderJObjTree(model, 7);
    }
}
