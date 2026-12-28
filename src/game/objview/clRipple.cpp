/*
 * 0x8018F1B0..0x8018FBF4: clRipple, the ripples on the water of the Mario
 * highway courses: pairs of joints whose vertex positions are blended back
 * and forth (a morph between two copies of the same mesh) while their
 * materials fade.
 *
 * Compiled with -inline deferred: the definitions are in reverse
 * address order. It owns .rodata 0x80378210..0x80378524, .data
 * 0x80495ED0..0x80495EF8, .sdata 0x806CFC58..0x806CFC78 and .sdata2
 * 0x806D9488..0x806D94C0; the compiler emits the class names, RTTI, base list
 * and vtable.
 */
#include "game/miyazakishare/DListUtil.h"
#include "game/GameIds.h"
#include "game/types/clMapEffectParts.h"
#include "game/types/clNormal3D.h"
#include "game/types/gx_data.h"
struct HSD_JObj;

#include "game/types/VtxDesc.h"
#include "game/types/HSD_DObj.h"
#include "game/types/HSD_PObj.h"
#include "game/types/Vec.h"

extern "C" {
#include "game/Debug.h"
/* HSD runtime prototypes: no shared game header declares these. */
void *HSD_MemAlloc(unsigned int size);
void HSD_Free(void *p);
#include "sysdolphin/baselib/jobj.h"
#include <dolphin/os/OSCache.h>
#include <dolphin/gx/GXGeometry.h>
#include "game/clNormal3D.h"
#include "game/clGame.h"
}

/* Two joints of the same mesh; their positions are blended into output. */
struct MorphNode {
    MorphNode *next;
    HSD_DObj *obj[2];
    VtxDesc *original[2];
    VtxDesc *copy[2];
    Vec *input[2];
    unsigned short *indices[2];
    Vec *output[2];
    int count;

    void Clear() {
        for (int i = 0; i < 2; i++) {
            obj[i] = 0;
            original[i] = 0;
            copy[i] = 0;
            input[i] = 0;
            output[i] = 0;
            indices[i] = 0;
        }
        count = 0;
    }
    MorphNode(HSD_JObj *a, HSD_JObj *b) {
        next = 0;
        Clear();
        int sizes[2] = { -1, -1 };
        HSD_PObj *handles[2] = { 0, 0 };
        obj[0] = HSD_JObjGetDObj(a);
        obj[1] = HSD_JObjGetDObj(b);
        handles[0] = obj[0] ? obj[0]->pobj : 0;
        handles[1] = obj[1] ? obj[1]->pobj : 0;
        if (!handles[0] || !handles[1]) goto fail;
        count = DList_CountVertices(handles[0]);
        if (count <= 0) goto fail;
        if (count != DList_CountVertices(handles[1])) goto fail;
        for (int i = 0; i < 2; i++) {
            int j, attr, bytes;
            original[i] = handles[i]->verts;
            for (j = 0; (attr = original[i][j].attr) != 255; j++) {
                VtxDesc *d = &original[i][j];
                if (attr == 9) {
                    if (d->count != 1) goto fail;
                    if (d->format != 4) goto fail;
                    sizes[i] = j;
                    input[i] = (Vec *)original[i][j].array;
                }
            }
            if (j <= 0 || sizes[i] < 0) goto fail;
            bytes = (j + 1) * sizeof(VtxDesc);
            copy[i] = (VtxDesc *)HSD_MemAlloc(bytes);
            if (!copy[i]) goto fail;
            memcpy(copy[i], original[i], bytes);
            indices[i] = (unsigned short *)HSD_MemAlloc(count * sizeof(unsigned short));
            if (!indices[i]) goto fail;
            if (!DList_GetIndices(handles[i], 9, indices[i], count)) goto fail;
            output[i] = (Vec *)HSD_MemAlloc(count * sizeof(Vec));
            if (!output[i]) goto fail;
            if (!DList_GetIndices(handles[i], 9, indices[i], count)) goto fail;
        }
        if (!DList_SetSequentialIndices(handles[0], 9)) goto fail;
        if (!DList_SetSequentialIndices(handles[1], 9)) goto fail;
        for (int i = 0; i < 2; i++) {
            handles[i]->verts = copy[i];
            copy[i][sizes[i]].array = (float *)output[i];
        }
        return;
    fail:
        for (int i = 0; i < 2; i++) {
            if (copy[i]) HSD_Free(copy[i]);
            if (indices[i]) HSD_Free(indices[i]);
            if (output[i]) HSD_Free(output[i]);
        }
        Clear();
    }
    ~MorphNode() {
        int i;
        for (i = 0; i < 2; i++) {
            if (obj[i] != 0) {
                HSD_PObj *t = obj[i] ? obj[i]->pobj : 0;
                DList_SetIndices(t, 9, indices[i], count);
                t->verts = original[i];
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
    void Blend(int side, float blend);
    void Sides(float angles[2]);
};

struct RippleJointPair {
    const char *a, *b;
};

#include "game/types/clRipple.h"

static const char *sDayModel = "ripple.dat";
static const RippleJointPair sDayPairs[3] = {
    { "ef_MR_ripple_ripple_a1_joint", "ef_MR_ripple_ripple_a2_joint" },
    { "ef_MR_ripple_ripple_b1_joint", "ef_MR_ripple_ripple_b2_joint" },
    { "ef_MR_ripple_ripple_c1_joint", "ef_MR_ripple_ripple_c2_joint" },
};
static const char *sTwilightModel = "ripple_tw.dat";
static const RippleJointPair sTwilightPairs[3] = {
    { "ef_MR_ripple_tw_ripple_a1_joint", "ef_MR_ripple_tw_ripple_a2_joint" },
    { "ef_MR_ripple_tw_ripple_b1_joint", "ef_MR_ripple_tw_ripple_b2_joint" },
    { "ef_MR_ripple_tw_ripple_c1_joint", "ef_MR_ripple_tw_ripple_c2_joint" },
};
static const char *sNightModel = "ripple_ni.dat";
static const RippleJointPair sNightPairs[3] = {
    { "ef_MR_ripple_ni_ripple_a1_joint", "ef_MR_ripple_ni_ripple_a2_joint" },
    { "ef_MR_ripple_ni_ripple_b1_joint", "ef_MR_ripple_ni_ripple_b2_joint" },
    { "ef_MR_ripple_ni_ripple_c1_joint", "ef_MR_ripple_ni_ripple_c2_joint" },
};

static inline float Clamp(float f) {
    return f < 0.0f ? 0.0f : (f > 1.0f ? 1.0f : f);
}
static inline void BlendVector(Vec *dst, const Vec *b, const Vec *a, float blend) {
    int component;
    float *out = (float *)dst;
    const float *to = (const float *)a;
    const float *from = (const float *)b;
    for (component = 0; component < 3; component++) {
        GXDATA_SET_F32(&out[component], blend * (GXDATA_F32(&to[component]) - GXDATA_F32(&from[component])) +
                                            GXDATA_F32(&from[component]));
    }
}
/* Side side's vertices, blend of the way from the first shape's to the
 * second's. */
inline void MorphNode::Blend(int side, float blend) {
    int i;
    for (i = 0; i < count; i++) {
        Vec *a = &input[0][indices[0][i]];
        Vec *b = &input[1][indices[1][i]];
        Vec *dst = &output[side][i];
        BlendVector(dst, b, a, blend);
    }
}
/* Each side's blend and alpha from its angle: below 90 and from 270
 * degrees the shape follows the sine and fades in twice as fast; from 90
 * to 270 it stays within a fifth of the second shape while it fades out. */
inline void MorphNode::Sides(float angles[2]) {
    int side;
    for (side = 0; side < 2; side++) {
        float blend, alpha;
        void *material;
        blend = 0.5f * (1.0f + LUT_Sin12Bit(angles[side]));
        if (angles[side] < 90.0f || angles[side] >= 270.0f) {
            alpha = 2.0f * blend;
        } else {
            float t = (angles[side] - 90.0f) / 180.0f;
            blend = 1.0f - 0.20000000298023224f * (1.0f - blend);
            alpha = 1.0f - 1.5f * t;
        }
        blend = Clamp(blend);
        alpha = Clamp(alpha);
        material = obj[side] ? obj[side]->mobj : 0;
        if (material) {
            MObj_SetAdjustColorAlpha((HSD_MObj *)material, 255.0f * alpha);
        }
        Blend(side, blend);
    }
}

/* Definitions in reverse address order: -inline deferred emits them backwards. */

/* Loads the ripple model of the Mario stage's time of day (day, twilight or
 * night; the challenge game uses the day one) and links a MorphNode for every
 * joint pair the model has. Other stages get no model. */
clRipple::clRipple() {
    const char *cursor;
    HSD_JObj *b;
    HSD_JObj *a;
    const RippleJointPair *pairs;
    const char *name;
    int count;
    DebugPrintf(" CreateMapEffect : clRipple\n");
    model = 0;
    head = 0;
    phase = 0.0f;
    name = 0;
    pairs = 0;
    count = 0;
    switch (g_cupId) {
    case CUP_MR:
        switch (g_courseVariantIdx) {
        case 0:
            name = sDayModel;
            pairs = sDayPairs;
            count = 3;
            break;
        case 1:
            name = sTwilightModel;
            pairs = sTwilightPairs;
            count = 3;
            break;
        case 2:
            name = sNightModel;
            pairs = sNightPairs;
            count = 3;
            break;
        }
        break;
    case CUP_MR_CHALLENGE:
        name = sDayModel;
        pairs = sDayPairs;
        count = 3;
        break;
    }
    if (!name || !pairs) {
        return;
    }
    MObjDefaultClass_Override();
    model = new clNormal3D(name, 0);
    MObjDefaultClass_Restore();
    cursor = (const char *)pairs;
    for (int i = 0; i < count; cursor += 8, i++) {
        a = model->ResolveJointByName(((const RippleJointPair *)cursor)->a);
        b = model->ResolveJointByName(((const RippleJointPair *)cursor)->b);
        if (a && b) {
            MorphNode *n = new MorphNode(a, b);
            if (head) {
                head->Append(n);
            } else {
                head = n;
            }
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
    if (model != 0) {
        delete model;
    }
    model = 0;
    head = 0;
    DebugPrintf(" DeleteMapEffect : clRipple\n");
}

/* Turns the phase 2/3 degree a frame (a 540-frame cycle). The two halves
 * of each pair run half a turn apart: each blends its mesh between the two
 * copies by the sine of its angle and fades in while the sine rises, then
 * stays near the second copy and fades out while it falls (Sides). */
void clRipple::Update() {
    MorphNode *n;
    if (model) {
        phase += 0.6666666865348816f;
        if (phase >= 360.0f) {
            phase -= 360.0f;
        }
        for (n = head; n; n = n->next) {
            float p = phase;
            if (n->obj[0] && n->obj[1]) {
                float angles[2];
                angles[0] = p;
                angles[1] = 180.0f + p;
                if (angles[1] >= 360.0f) {
                    angles[1] -= 360.0f;
                }
                n->Sides(angles);
                DCFlushRange(n->output[0], n->count * 12);
                DCFlushRange(n->output[1], n->count * 12);
            }
        }
        GXInvalidateVtxCache();
    }
}

void clRipple::Draw() {
    if (model != 0) {
        model->RenderJObjTree(7);
    }
}
