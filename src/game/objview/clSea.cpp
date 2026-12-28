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
 * and vtable.
 */
#include "game/miyazakishare/DListUtil.h"
#include "game/GameIds.h"
#include "game/types/clMapEffectParts.h"
#include "game/types/clNormal3D.h"
#include "game/types/UV.h"
#include "game/types/gx_data.h"

struct HSD_JObj;

#include "game/types/VtxDesc.h"
#include "game/types/HSD_DObj.h"
#include "game/types/HSD_PObj.h"

extern "C" {
#include "sysdolphin/baselib/jobj.h"
/* baselib/memory.h renumbers this unit's compiler labels; its two
 * allocator functions are declared here instead */
void *HSD_MemAlloc(unsigned int size);
void HSD_Free(void *p);
/* SDK, C library and runtime prototypes: this unit cannot include the dolphin
 * or MSL headers (they clash with the game's Vec/Mtx types or are not on its
 * include path), and no shared game header declares these. */
void *memcpy(void *dst, const void *src, unsigned int n);
#include "sysdolphin/baselib/mobj.h"
/* SDK and C library prototypes; see the note above */
void DCFlushRange(void *p, unsigned int n);
#include "game/clNormal3D.h"
#include "game/Debug.h"
#include "game/clGame.h"
}

/* Texture-coordinate wave on one joint of the sea model. */
struct WaveTex {
    float speedU, speedV;
    float scaleU, scaleV;
    float ampU, ampV;
    float freqU, freqV;
    HSD_DObj *node;
    HSD_PObj *handle;
    VtxDesc *copy, *original;
    int attrIndex, count;
    unsigned short *indices;
    UV *output, *input;
    float phaseU, phaseV;

    WaveTex(HSD_JObj *joint);
    ~WaveTex() {
        if (handle != 0) {
            DList_SetIndices(handle, 13, indices, count);
            handle->verts = original;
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
        ampU = 0.0005f;
        ampV = 0.0005f;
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

#include "game/types/clSea.h"

static const char *sDayModel = "sea_day.dat";
static const char *sDayJoint = "MR_highway_kaimen_joint";
static const char *sTwilightModel = "sea_twilight.dat";
static const char *sTwilightJoint = "kaimen_tw_dp_kaimen_tw_joint";
static const char *sNightModel = "sea_night.dat";
static const char *sNightJoint = "MR_highway_kaimen_ni_joint";

/* Definitions in reverse address order: -inline deferred emits them backwards. */

/* Needs the joint's first polygon object to have texture coordinates 0
 * (attribute 13) as two floats (count 1 = GX_TEX_ST, format 4 = GX_F32).
 * Keeps each vertex's original UV index, renumbers the display list's
 * UV indices 0, 1, 2 and so on, and points a copy of the attribute list
 * at a UV array of its own (one entry per vertex) for UpdateUV to write.
 * Anything missing leaves it empty (Reset). */
WaveTex::WaveTex(HSD_JObj *joint) {
    int i, bytes, attr;
    Reset();
    node = HSD_JObjGetDObj(joint);
    handle = node ? node->pobj : 0;
    if (!handle) {
        goto fail;
    }
    original = handle->verts;
    for (i = 0; (attr = original[i].attr) != 255; i++) {
        VtxDesc *a = &original[i];
        if (attr == 13) {
            if (a->count != 1) {
                goto fail;
            }
            if (a->format != 4) {
                goto fail;
            }
            attrIndex = i;
            input = (UV *)original[i].array;
        }
    }
    if (i <= 0 || attrIndex < 0) {
        goto fail;
    }
    bytes = (i + 1) * 24;
    copy = (VtxDesc *)HSD_MemAlloc(bytes);
    if (!copy) {
        goto fail;
    }
    memcpy(copy, original, bytes);
    count = DList_CountVertices(handle);
    if (count <= 0) {
        goto fail;
    }
    indices = (unsigned short *)HSD_MemAlloc(count * 2);
    if (!indices) {
        goto fail;
    }
    output = (UV *)HSD_MemAlloc(count * original[attrIndex].stride);
    if (!output) {
        goto fail;
    }
    if (!DList_GetIndices(handle, 13, indices, count)) {
        goto fail;
    }
    if (!DList_SetSequentialIndices(handle, 13)) {
        goto fail;
    }
    handle->verts = copy;
    copy[attrIndex].array = (float *)output;
    return;
fail:
    if (copy) {
        HSD_Free(copy);
    }
    if (indices) {
        HSD_Free(indices);
    }
    if (output) {
        HSD_Free(output);
    }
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
    case CUP_MR:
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
    case CUP_MR_CHALLENGE:
        name = sDayModel;
        joint = sDayJoint;
        break;
    }
    if (name == 0 || joint == 0) {
        return;
    }
    model = new clNormal3D(name, 0);
    JObjTree_SetMObjBufferPreset(model->GetRootJObj(), 1);
    wave = new WaveTex(model->ResolveJointByName(joint));
    wave->speedU = 1.0f;
    wave->speedV = 1.2f;
    wave->scaleU = 0.0001f;
    wave->scaleV = 0.0001f;
    wave->ampU = 0.001f;
    wave->ampV = 0.001f;
    wave->freqU = 32.0f;
    wave->freqV = 32.0f;
}

clSea::~clSea() {
    if (wave != 0) {
        delete wave;
    }
    if (model != 0) {
        delete model;
    }
    DebugPrintf(" DeleteMapEffect : clSea\n");
}

void clSea::Update() {
    WaveTex *w = wave;
    if (w && w->node) {
        w->phaseU += w->speedU;
        if (w->phaseU >= 360.0f) {
            w->phaseU -= 360.0f;
        }
        w->phaseV += w->speedV;
        if (w->phaseV >= 360.0f) {
            w->phaseV -= 360.0f;
        }
        TObjTranslate((HSD_MObjGetTObj(w->node ? w->node->mobj : 0)), w->scaleU, w->scaleV);
        w->UpdateUV();
        DCFlushRange(w->output, w->count * 8);
    }
}

void clSea::Draw() {
    if (model != 0) {
        model->RenderJObjTree(7);
    }
}
