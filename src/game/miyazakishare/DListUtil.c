#include "game/types/GXColor.h"
#include "game/types/WGPipe.h"
#include "game/types/Vec3f.h"
#include "game/types/HSD_MObj.h"
#include "sysdolphin/baselib/jobj.h"
#include "sysdolphin/baselib/dobj.h"
#include "game/types/MObjView.h"
#include "game/types/MObjClassView.h"
#include "game/types/HSD_TObj.h"
#include "game/types/gx_data.h"
#include "game/types/VtxDesc.h"
#include "game/types/VtxAttrEntry.h"
#include "game/types/PObjView.h"
#include "game/DListBoundsPrivate.h"
#include "game/types/size_t.h"
#include <game/dlistutil_extract_private.h>
#include "game/DListGeometryPrivate.h"
#pragma cplusplus on
inline HSD_MObj *DObjGetMObj(HSD_DObj *dobj) {
    return dobj ? dobj->mobj : 0;
}
extern "C" const float lbl_806D927C;
extern "C" void PSMTXTrans(float m[3][4], float x, float y, float z);
extern "C" void PSMTXConcat(float a[3][4], float b[3][4], float ab[3][4]);
extern "C" HSD_TObj *HSD_MObjGetTObj(void *mobj);
extern "C" HSD_DObj *HSD_JObjGetDObj(HSD_JObj *jobj);
extern "C" void TObjTranslate(HSD_TObj *tobj, float x, float y);
extern "C" void DObjsTranslate(HSD_DObj *dobj, float x, float y);
#pragma cplusplus reset

extern VtxAttrEntry g_dlistVtxAttrs[22];
extern unsigned int g_dlistVtxSize;
extern const char lbl_80376F9C[];
extern const char lbl_80376FB0[];
extern void DList_SetupVtxLayout(VtxDesc *verts);
extern void OSPanic(const char *file, int line, const char *msg, ...);
static inline unsigned char HasAttr__DList_Indices(int attr) {
    int i;
    if (g_dlistVtxSize == 0) {
        return 0;
    }
    for (i = 0; i < 22; i++) {
        if (g_dlistVtxAttrs[i].desc == 0 || g_dlistVtxAttrs[i].desc->attr == 0xff) {
            break;
        }
        if (attr == g_dlistVtxAttrs[i].desc->attr) {
            return 1;
        }
    }
    return 0;
}
static inline unsigned char SetIndex__DList_Indices(int attr, unsigned char *vtx, int idx) {
    int i;
    for (i = 0; i < 22; i++) {
        if (g_dlistVtxAttrs[i].desc == 0 || g_dlistVtxAttrs[i].desc->attr == 0xff) {
            break;
        }
        if (attr == g_dlistVtxAttrs[i].desc->attr) {
            if (g_dlistVtxAttrs[i].desc->type == 3) {
                GXDATA_SET_U16(vtx + g_dlistVtxAttrs[i].offset, idx);
                return 1;
            } else {
                *(unsigned char *)(vtx + g_dlistVtxAttrs[i].offset) = idx;
                return 1;
            }
        }
    }
    return 0;
}
static inline unsigned int CmdSize__DList_Indices(unsigned char *p) {
    switch (*p) {
    case 0x00:
        return 1;
    case 0x61:
        return 5;
    case 0x08:
        return 6;
    case 0x10:
        return ((unsigned int)(GXDATA_U16(p + 1) + 1) * 32 + 40) / 8;
    case 0x20:
        return 5;
    case 0x28:
        return 5;
    case 0x30:
        return 5;
    case 0x38:
        return 5;
    }
    switch (*p & 0xf8) {
    case 0x80:
    case 0x90:
    case 0x98:
    case 0xa0:
    case 0xa8:
    case 0xb0:
    case 0xb8:
        return 0;
    }
    OSPanic(lbl_80376F9C, 0x103, lbl_80376FB0);
    return 0;
}
static inline unsigned char GetIndex__DList_Indices(int attr, unsigned char *vtx, unsigned short *out) {
    int i;
    for (i = 0; i < 22; i++) {
        if (g_dlistVtxAttrs[i].desc == 0 || g_dlistVtxAttrs[i].desc->attr == 0xff) {
            break;
        }
        if (attr == g_dlistVtxAttrs[i].desc->attr) {
            if (g_dlistVtxAttrs[i].desc->type == 3) {
                *out = GXDATA_U16(vtx + g_dlistVtxAttrs[i].offset);
                return 1;
            } else {
                *out = *(unsigned char *)(vtx + g_dlistVtxAttrs[i].offset);
                return 1;
            }
        }
    }
    return 0;
}
static inline unsigned char ReadBoundsPosition__DList_Bounds(unsigned char *p, BoundsVec *out) {
    int i;
    for (i=0;i<22;++i) {
        if (!g_dlistVtxAttrs[i].desc || g_dlistVtxAttrs[i].desc->attr==255) break;
        if (g_dlistVtxAttrs[i].desc->attr==9) {
            VtxAttrEntry *entry=&g_dlistVtxAttrs[i];
            VtxDesc *d=entry->desc;
            unsigned int index;
            float *v;
            if (d->type==3) index=GXDATA_U16(p+entry->offset);
            else index=p[entry->offset];
            v=d->array;
            v+=index*(d->stride/4);
            out->x=GXDATA_F32(v);out->y=GXDATA_F32(v + 1);out->z=GXDATA_F32(v + 2);
            return 1;
        }
    }
    return 0;
}
static inline void ExtendBounds__DList_Bounds(BoundsVec *lo, BoundsVec *hi, BoundsVec *v) {
    if (0.0f==lo->x && 0.0f==lo->y && 0.0f==lo->z &&
        0.0f==hi->x && 0.0f==hi->y && 0.0f==hi->z) {
        lo->x=v->x; lo->y=v->y; lo->z=v->z;
        hi->x=v->x; hi->y=v->y; hi->z=v->z;
    } else {
        if (v->x<lo->x) lo->x=v->x;
        if (v->y<lo->y) lo->y=v->y;
        if (v->z<lo->z) lo->z=v->z;
        if (v->x>hi->x) hi->x=v->x;
        if (v->y>hi->y) hi->y=v->y;
        if (v->z>hi->z) hi->z=v->z;
    }
}
/* The tree links, which the partial sysdolphin header leaves out. */
typedef struct JObjLinks {
    char pad[8];
    struct JObjLinks *next, *parent, *child;
} JObjLinks;
typedef struct DObjLinks {
    void *parent;
    struct DObjLinks *next;
} DObjLinks;
static inline JObjLinks *GetChild__DList_Bounds(JObjLinks *p) { return p == 0 ? 0 : p->child; }
static inline JObjLinks *GetNext__DList_Bounds(JObjLinks *p) { return p == 0 ? 0 : p->next; }
static inline JObjLinks *GetParent__DList_Bounds(JObjLinks *p) { return p == 0 ? 0 : p->parent; }
static inline DObjLinks *DNext__DList_Bounds(DObjLinks *p) { return p ? p->next : 0; }
static inline unsigned char ReadQuadPosition__DList_WorldQuads(unsigned char *p, Vec *out, DListVtxEntry *entries) {
    int i;
    for (i = 0; i < 22; ++i) {
        if (!entries[i].desc || entries[i].desc->attr == 0xff) break;
        if (entries[i].desc->attr == 9) {
            unsigned int index;
            float *src;
            if (g_dlistVtxAttrs[i].desc->type == 3)
                index = GXDATA_U16(p + g_dlistVtxAttrs[i].offset);
            else
                index = *(unsigned char *)(p + g_dlistVtxAttrs[i].offset);
            src = g_dlistVtxAttrs[i].desc->array;
            src += index * (g_dlistVtxAttrs[i].desc->stride / 4);
            out->x = GXDATA_F32(src);
            out->y = GXDATA_F32(src + 1);
            out->z = GXDATA_F32(src + 2);
            return 1;
        }
    }
    return 0;
}
static inline DListQuad *QuadAtOffset__DList_WorldQuads(DListQuad *out, int offset) {
    return (DListQuad *)((unsigned char *)out + offset);
}
static inline void ShiftWindow__DList_WorldQuads(Vec *older, Vec *newer, Vec *head, unsigned char *p) {
    /* fakematch: the pointer-sized conversion lets MWCC fold the load into the stack frame. */
#ifdef __MWERKS__
    head->x = *(float *)(size_t)&head[1];
#else
    head->x = head[1].x;
#endif
    head->y = older->y;
    head->z = older->z;
    older->x = newer->x;
    older->y = newer->y;
    older->z = newer->z;
    ReadQuadPosition__DList_WorldQuads(p, head + 2, g_dlistVtxAttrs);
}
static inline MtxPtr DListQuadMatrix(HSD_JObj *jobj) {
    if (!jobj) __assert(lbl_806D9280, 0x47c, lbl_806D9288);
    if (jobj && DListMatrixDirty(jobj)) HSD_JObjSetupMatrixSub(jobj);
    return (MtxPtr)jobj->mtx;
}
static inline float (*FaceMatrix(HSD_JObj *jobj))[4] {
    if (!jobj) __assert(lbl_806D9280, 0x47c, lbl_806D9288);
    SetupMatrix__Faces(jobj);
    return (float (*)[4])jobj->mtx;
}
static inline float (*QuadMatrix(HSD_JObj *jobj))[4] {
    if (!jobj) __assert(lbl_806D9280, 0x47c, lbl_806D9288);
    SetupMatrix__Faces(jobj);
    return (float (*)[4])jobj->mtx;
}
static inline void QuadReadPosition__DList_WorldFaces(unsigned char *p, DListVec *out) {
    int i;
    for (i = 0; i < 22; ++i) {
        if (!g_dlistVtxAttrs[i].desc || g_dlistVtxAttrs[i].desc->attr == 255) break;
        if (g_dlistVtxAttrs[i].desc->attr == 9) {
            DListVtxDesc *desc;
            unsigned int index;
            float *v;
            if (g_dlistVtxAttrs[i].desc->type == 3) index = GXDATA_U16(p + g_dlistVtxAttrs[i].offset);
            else index = *(unsigned char *)(p + g_dlistVtxAttrs[i].offset);
            desc = g_dlistVtxAttrs[i].desc;
            v = desc->array;
            v += index * (desc->stride / 4);
            out->x = GXDATA_F32(v); out->y = GXDATA_F32(v + 1); out->z = GXDATA_F32(v + 2);
            break;
        }
    }
}
extern const char lbl_80376F60[];
extern void DebugPrintf(const char *, ...);
extern const float g_sinLut[];
extern const float lbl_806D9270;
extern const float lbl_806D9274;
extern const float lbl_806D9290;

#pragma cplusplus on
extern "C" void JObjTranslateDObjs(HSD_JObj *jobj, float x, float y);
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void JObjTree_TranslateTObjs(HSD_JObj *jobj, float x, float y);
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void DObjsTranslate(HSD_DObj *dobj, float x, float y);
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void TObjTranslate(HSD_TObj *tobj, float x, float y);
#pragma cplusplus reset

int DList_SetSequentialIndices(PObjView *pobj, int attr);

int DList_SetIndices(PObjView *pobj, int attr, unsigned short *indices, int count);

int DList_GetIndices(PObjView *pobj, int attr, unsigned short *indices, int count);

unsigned int DList_CountVertices(PObjView *pobj);

unsigned int DList_CountFaces(PObjView *pobj);

int DObj_GetBoundingSphere(HSD_JObj *j, HSD_DObj *d, BoundsVec *out, float *radius);

int DObj_ExtendBounds(HSD_JObj *j, HSD_DObj *d, BoundsVec *lo, BoundsVec *hi);

int JObjTree_GetBounds(JObjLinks *root, BoundsVec *min, BoundsVec *max);

int DList_GetPObjWorldQuads(HSD_JObj *jobj, DListPObj *pobj, DListQuad *out);

int DList_GetWorldQuads(HSD_JObj *jobj, DListPObj *pobj, DListQuadInfo *out, int capacity);

int DList_GetWorldFaces(HSD_JObj *jobj, DListPObj *pobj, DListFace *faces, int capacity);

int DList_GetWorldQuad(HSD_JObj *jobj, DListPObj *pobj, DListVec *a, DListVec *b, DListVec *c, DListVec *d);

void DList_SetupVtxLayout(VtxDesc *verts);

float LookupCos(float a);

float LookupSin(float a);

float LUT_CosineDeg(float x);

float LUT_Sin12Bit(float angle);

/* LUT_Sin12Bit
 *
 * 0x80186998 (size 0x30). 12-bit indexed lookup into a 4096-entry float
 * sine LUT. The input angle is scaled, truncated to int (fctiwz + stfd /
 * lwz idiom for single-precision casts under CW 1.3.2), masked to 12 bits,
 * and used to index the table.
 *
 * Has extab/extabindex entry (large-frame flag from the stack-allocated
 * fctiwz scratch slot), so wrap with #pragma exceptions on / reset to let
 * CW auto-emit the singleton extab + extabindex entries (one each).
 */
float LUT_Sin12Bit(float angle) {
    return g_sinLut[(int)(lbl_806D9270 * angle) & 0xFFF];
}

float LUT_CosineDeg(float x) {
    return g_sinLut[(int)(lbl_806D9270 * (lbl_806D9290 + x)) & 0xfff];
}

/* LookupSin (0x80186928)
 *
 * 12-bit sin lookup into the shared LUT g_sinLut. Built with GC/2.6,
 * which schedules the constant loads ahead of the `stwu`.
 */
float LookupSin(float a) {
    return g_sinLut[(int)(lbl_806D9270 * (lbl_806D9274 * a)) & 0xFFF];
}

/* LookupCos (0x801868EC)
 *
 * 12-bit cos lookup into the shared LUT g_sinLut. Built with GC/2.6,
 * which schedules the constant loads ahead of the `stwu`.
 */
float LookupCos(float a) {
    return g_sinLut[(int)(lbl_806D9270 * (lbl_806D9274 * a + lbl_806D9290)) & 0xFFF];
}

#pragma push
#pragma use_lmw_stmw on
void DList_SetupVtxLayout(VtxDesc *verts) {
    const char *messages = lbl_80376F60;
    int i;
    g_dlistVtxSize = 0;
    if (verts == 0) return;
    for (i = 0; i < 22; ++i, ++verts) {
        g_dlistVtxAttrs[i].desc = verts;
        g_dlistVtxAttrs[i].offset = g_dlistVtxSize;
        switch (verts->attr) {
        case 0: case 1: case 2: case 3: case 4:
        case 5: case 6: case 7: case 8:
            g_dlistVtxSize += 1;
            break;
        case 9:
            if (verts->type == 3) g_dlistVtxSize += 2;
            else if (verts->type == 2) g_dlistVtxSize += 1;
            else {
                DebugPrintf(messages + 0x90);
                DebugPrintf(messages + 0x9c);
                g_dlistVtxSize = 0;
                return;
            }
            break;
        case 10: case 25:
            if (verts->type == 3) g_dlistVtxSize += 2;
            else g_dlistVtxSize += 1;
            break;
        case 13: case 14: case 15: case 16:
        case 17: case 18: case 19: case 20:
            if (verts->type == 3) g_dlistVtxSize += 2;
            else g_dlistVtxSize += 1;
            break;
        case 11: case 12:
            if (verts->type == 3) g_dlistVtxSize += 2;
            else if (verts->type == 2) g_dlistVtxSize += 1;
            else {
                switch (verts->format) {
                case 0: case 3: g_dlistVtxSize += 2; break;
                case 1: case 4: g_dlistVtxSize += 3; break;
                case 2: case 5: g_dlistVtxSize += 4; break;
                }
            }
            break;
        case 255: return;
        default:
            DebugPrintf(messages + 0xbc);
            g_dlistVtxSize = 0;
            return;
        }
    }
}
#pragma pop

#pragma push
#pragma use_lmw_stmw on
/* Return the first quad, accepting quads and four vertices of a strip. */
int DList_GetWorldQuad(HSD_JObj *jobj, DListPObj *pobj,
                  DListVec *a, DListVec *b, DListVec *c, DListVec *d) {
    DListVec v[4];
    unsigned int collected;
    unsigned char *display, *p, *end;
    unsigned int size, primitive, n, i;
    if (!jobj || !pobj) return 0;
    if (!a || !b || !c || !d) return 0;
    display = pobj->display;
    end = display + pobj->n_display * 32;
    p = display;
    collected = 0;
    DList_SetupVtxLayout(pobj->verts);
    if (g_dlistVtxSize == 0) return 0;
    while (p < end) {
        size = CmdSize__Faces(p);
        if (size) { p += size; continue; }
        n = GXDATA_U16(p + 1);
        primitive = *p & 0xf8;
        p += 3;
        if (n < 4) { p += g_dlistVtxSize * n; continue; }
        for (i = 0; i < n; ++i) {
            if (collected < 4) {
                QuadReadPosition__DList_WorldFaces(p, &v[collected]);
                ++collected;
            }
            p += g_dlistVtxSize;
        }
        if (collected == 4) {
            switch (primitive) {
            case 0x80:
                PSMTXMultVec(QuadMatrix(jobj), &v[0], a);
                PSMTXMultVec(QuadMatrix(jobj), &v[1], b);
                PSMTXMultVec(QuadMatrix(jobj), &v[2], c);
                PSMTXMultVec(QuadMatrix(jobj), &v[3], d);
                return 1;
            case 0x98:
                PSMTXMultVec(QuadMatrix(jobj), &v[0], a);
                PSMTXMultVec(QuadMatrix(jobj), &v[1], b);
                PSMTXMultVec(QuadMatrix(jobj), &v[2], d);
                PSMTXMultVec(QuadMatrix(jobj), &v[3], c);
                return 1;
            case 0x90: case 0xa0: case 0xa8: case 0xb0: case 0xb8: break;
            }
        }
        collected = 0;
    }
    return 0;
}
#pragma pop

#pragma push
#pragma use_lmw_stmw on
/* Extract world-space faces, reversing winding and alternating strip parity. */
int DList_GetWorldFaces(HSD_JObj *jobj, DListPObj *pobj, DListFace *faces, int capacity) {
    unsigned int size;
    DListVec v[4];
    DListFace *face;
    int primitive;
    int n;
    int collected;
    int needed;
    int parity;
    unsigned char *end;
    unsigned char *p;
    int count;
    unsigned char *display;
    int i;
    if (!jobj || !pobj) return 0;
    if (!faces || capacity <= 0) return 0;
    display = pobj->display;
    p = display;
    end = display + pobj->n_display * 32;
    count = 0;
    DList_SetupVtxLayout(pobj->verts);
    if (g_dlistVtxSize == 0) return 0;
    while (p < end) {
        size = CmdSize__Faces(p);
        if (size) { p += size; continue; }
        primitive = *p & 0xf8;
        n = GXDATA_U16(p + 1);
        p += 3;
        switch (primitive) {
        case 0x90: needed = 3; break;
        case 0x98: needed = 3; break;
        case 0x80: needed = 4; break;
        default: needed = 0; break;
        }
        if (n < needed || needed == 0) { p += g_dlistVtxSize * n; continue; }
        collected = 0;
        parity = 0;
        for (i = 0; i < n; ++i) {
            ReadPosition__Faces(p, &v[collected++]);
            if (collected >= needed) {
                face = &faces[count];
                switch (primitive) {
                case 0x90:
                    PSMTXMultVec(FaceMatrix(jobj), &v[0], &face->v[2]);
                    PSMTXMultVec(FaceMatrix(jobj), &v[1], &face->v[1]);
                    PSMTXMultVec(FaceMatrix(jobj), &v[2], &face->v[0]);
                    collected = 0;
                    face->count = 3;
                    break;
                case 0x98:
                    if (parity == 0) {
                        PSMTXMultVec(FaceMatrix(jobj), &v[0], &face->v[2]);
                        PSMTXMultVec(FaceMatrix(jobj), &v[1], &face->v[1]);
                        PSMTXMultVec(FaceMatrix(jobj), &v[2], &face->v[0]);
                        face->count = 3;
                        parity = 1;
                    } else {
                        PSMTXMultVec(FaceMatrix(jobj), &v[0], &face->v[1]);
                        PSMTXMultVec(FaceMatrix(jobj), &v[1], &face->v[2]);
                        PSMTXMultVec(FaceMatrix(jobj), &v[2], &face->v[0]);
                        face->count = 3;
                        parity = 0;
                    }
                    collected = 2;
                    v[0].x = v[1].x; v[0].y = v[1].y; v[0].z = v[1].z;
                    v[1].x = v[2].x; v[1].y = v[2].y; v[1].z = v[2].z;
                    break;
                case 0x80:
                    PSMTXMultVec(FaceMatrix(jobj), &v[0], &face->v[3]);
                    PSMTXMultVec(FaceMatrix(jobj), &v[1], &face->v[2]);
                    PSMTXMultVec(FaceMatrix(jobj), &v[2], &face->v[1]);
                    PSMTXMultVec(FaceMatrix(jobj), &v[3], &face->v[0]);
                    collected = 0;
                    face->count = 4;
                    break;
                }
                ++count;
                if (count >= capacity) return count;
            }
            p += g_dlistVtxSize;
        }
    }
    return count;
}
#pragma pop

#pragma push
#pragma use_lmw_stmw on
int DList_GetWorldQuads(HSD_JObj *jobj, DListPObj *pobj, DListQuadInfo *out, int capacity) {
    Vec pos[4];
    unsigned char *end;
    DListQuadInfo *quad;
    int primitive;
    int used;
    int n;
    unsigned char *p;
    int count;
    int j;
    unsigned int size;
    unsigned char *start;

    if (!jobj || !pobj) return 0;
    if (!out || capacity <= 0) return 0;
    {
        start = pobj->display;
        p = start;
        end = start + pobj->n_display * 32;
        used = 0;
        count = 0;
        DList_SetupVtxLayout(pobj->verts);
        if (!g_dlistVtxSize) return 0;
        while (p < end) {
            size = DListCmdSize(p);
            if (size) { p += size; continue; }
            n = GXDATA_U16(p + 1);
            primitive = *p & 0xf8;
            p += 3;
            if (n < 4 || (primitive != 0x80 && primitive != 0x98)) {
                p += g_dlistVtxSize * n;
                continue;
            }
            for (j = 0; j < n; ++j) {
                DListGetPosition(p, &pos[used++]);
                if (used >= 4) {
                    if (primitive == 0x98) {
                        MtxPtr matrix = DListQuadMatrix(jobj);
                        quad = &out[count];
                        PSMTXMultVec(matrix, &pos[0], &quad->vertex[0]);
                        PSMTXMultVec(DListQuadMatrix(jobj), &pos[1], &quad->vertex[1]);
                        PSMTXMultVec(DListQuadMatrix(jobj), &pos[2], &quad->vertex[3]);
                        PSMTXMultVec(DListQuadMatrix(jobj), &pos[3], &quad->vertex[2]);
                        quad->flags = 0;
                        quad->value1 = lbl_806D927C;
                        quad->value2 = lbl_806D927C;
                        ++count;
                        used = 0;
                        if (count >= capacity) return count;
                    } else if (primitive == 0x80) {
                        MtxPtr matrix = DListQuadMatrix(jobj);
                        quad = &out[count];
                        PSMTXMultVec(matrix, &pos[0], &quad->vertex[0]);
                        PSMTXMultVec(DListQuadMatrix(jobj), &pos[1], &quad->vertex[1]);
                        PSMTXMultVec(DListQuadMatrix(jobj), &pos[2], &quad->vertex[2]);
                        PSMTXMultVec(DListQuadMatrix(jobj), &pos[3], &quad->vertex[3]);
                        quad->flags = 0;
                        quad->value1 = lbl_806D927C;
                        quad->value2 = lbl_806D927C;
                        ++count;
                        used = 0;
                        if (count >= capacity) return count;
                    }
                }
                p += g_dlistVtxSize;
            }
            used = 0;
        }
        return count;
    }
}
#pragma pop

#pragma push
#pragma use_lmw_stmw on
int DList_GetPObjWorldQuads(HSD_JObj *jobj, DListPObj *pobj, DListQuad *out) {
    /* Scalarizing the strip index gives it a lifetime distinct from the quad index. */
    struct { int index; } strip;
    Vec pos[4];
    DListQuad *dest;
    int quadIndex;
    int n;
    unsigned char *p;
    int count;
    int offset;
    MtxPtr matrix;
    Vec *newer;
    Vec *older;
    Vec *dst;
    unsigned char *end;
    void *base;
    unsigned int size;
    int primitive;
    int half;

    if (!jobj || !pobj) return 0;
    if (!out) return 0;
    DListGetMatrix(jobj);
    matrix = jobj->mtx;
    base = pobj->display;
    p = (unsigned char *)base;
    end = (unsigned char *)base + pobj->n_display * 32;
    count = 0;
    offset = 0;
    DList_SetupVtxLayout(pobj->verts);
    if (!g_dlistVtxSize) return 0;
    newer = &pos[2];
    older = &pos[1];
    while (p < end) {
        size = DListCmdSize(p);
        if (size) { p += size; continue; }
        primitive = *p & 0xf8;
        n = GXDATA_U16(p + 1);
        p += 3;
        if (primitive != 0x80 && primitive != 0x98) {
            p += g_dlistVtxSize * n;
            continue;
        }
        half = 0;
        if (primitive == 0x98) {
            dst = pos;
            for (strip.index = 0; strip.index < n; ++strip.index) {
                if (strip.index < 3) {
                    ReadQuadPosition__DList_WorldQuads(p, dst, g_dlistVtxAttrs);
                } else {
                    ShiftWindow__DList_WorldQuads(older, newer, pos, p);
                }
                if (strip.index >= 2) {
                    if (!half) {
                        PSMTXMultVec(matrix, &pos[0], &QuadAtOffset__DList_WorldQuads(out, offset)->vertex[0]);
                        PSMTXMultVec(matrix, &pos[1], &QuadAtOffset__DList_WorldQuads(out, offset)->vertex[1]);
                        PSMTXMultVec(matrix, &pos[2], &QuadAtOffset__DList_WorldQuads(out, offset)->vertex[3]);
                        half = 1;
                    } else {
                        PSMTXMultVec(matrix, &pos[2], &QuadAtOffset__DList_WorldQuads(out, offset)->vertex[2]);
                        ++count;
                        half = 0;
                        offset += sizeof(DListQuad);
                        if (count >= 6) return 1;
                    }
                }
                p += g_dlistVtxSize;
                /* The stream index keeps advancing after the strip's three initial positions. */
                dst = (Vec *)((size_t)dst + sizeof(*dst));
            }
        } else {
            dest = QuadAtOffset__DList_WorldQuads(out, offset);
            /* Reuse the display-list base after its initial range has ended. */
            base = g_dlistVtxAttrs;
            for (quadIndex = 0; quadIndex < n; ++quadIndex) {
                half = quadIndex & 3;
                ReadQuadPosition__DList_WorldQuads(p, &pos[half], (DListVtxEntry *)base);
                if (half == 3) {
                    PSMTXMultVec(matrix, &pos[0], &dest->vertex[0]);
                    PSMTXMultVec(matrix, &pos[1], &dest->vertex[1]);
                    PSMTXMultVec(matrix, &pos[2], &dest->vertex[2]);
                    PSMTXMultVec(matrix, &pos[3], &dest->vertex[3]);
                    ++count;
                    dest++;
                    offset += sizeof(DListQuad);
                    if (count >= 6) return 1;
                }
                p += g_dlistVtxSize;
            }
        }
    }
    return 0;
}
#pragma pop

#pragma push
#pragma use_lmw_stmw on
int JObjTree_GetBounds(JObjLinks *root, BoundsVec *min, BoundsVec *max) {
    JObjLinks *jobj;
    DObjLinks *dobj;
    int depth;
    JObjLinks *next;
    if (!root) return 0;
    jobj = root;
    depth = 0;
    while (jobj) {
        if (!(HSD_JObjGetFlags((HSD_JObj *)jobj) & 0x10)) {
            for (dobj=(DObjLinks *)HSD_JObjGetDObj((HSD_JObj *)jobj); dobj; dobj=DNext__DList_Bounds(dobj))
                DObj_ExtendBounds((HSD_JObj *)jobj,(HSD_DObj *)dobj,min,max);
            if (!(HSD_JObjGetFlags((HSD_JObj *)jobj) & 0x1000)) {
                next=GetChild__DList_Bounds(jobj);
                if (next) { ++depth; goto advance; }
            }
        }
        if (depth > 0) {
            next=GetNext__DList_Bounds(jobj);
            if (next) goto advance;
        }
        do {
            next=GetParent__DList_Bounds(jobj);
            --depth;
            if (!next) break;
            jobj=next;
            next=GetNext__DList_Bounds(jobj);
        } while (!next);
        if (depth <= 0) break;
advance:
        jobj=next;
    }
    return 1;
}
#pragma pop

#pragma push
#pragma use_lmw_stmw on
int DObj_ExtendBounds(HSD_JObj *j, HSD_DObj *d, BoundsVec *lo, BoundsVec *hi) {
    const char *messages=lbl_80376F60;
    BoundsVec v;
    HSD_PObj *pobj;
    unsigned int n;
    unsigned char *p, *end;
    unsigned int size, i;
    if (!d || !lo || !hi) return 0;
    v=*(const BoundsVec *)messages;
    pobj=d ? d->pobj : 0;
    if (!pobj) return 0;
    for (; pobj; pobj=pobj->next) {
        p=pobj->display;
        end=p+pobj->n_display*32;
        DList_SetupVtxLayout(pobj->verts);
        if (!g_dlistVtxSize) return 0;
        while (p<end) {
            size=CmdSize__Bounds(p,messages);
            if (size) { p+=size; continue; }
            n=GXDATA_U16(p+1);
            p+=3;
            for (i=0;i<n;++i) {
                if (ReadBoundsPosition__DList_Bounds(p,&v)) {
                    if (j) {
                        SetupMatrix__Bounds(j);
                        PSMTXMultVec((void *)j->mtx[0],&v,&v);
                    }
                    Extend__Bounds(lo,hi,&v);
                }
                p+=g_dlistVtxSize;
            }
        }
    }
    return 1;
}
#pragma pop

#pragma push
#pragma use_lmw_stmw on
int DObj_GetBoundingSphere(HSD_JObj *j, HSD_DObj *d, BoundsVec *out, float *radius) {
    const char *messages=lbl_80376F60;
    BoundsVec v=*(const BoundsVec *)(messages+0x0c);
    BoundsVec lo=*(const BoundsVec *)(messages+0x18);
    BoundsVec hi=*(const BoundsVec *)(messages+0x24);
    BoundsVec center=*(const BoundsVec *)(messages+0x30);
    HSD_PObj *pobj;
    unsigned char *p, *end;
    unsigned int size,n,i;
    float sq, r;
    pobj=d ? d->pobj : 0;
    if (!pobj) return 0;
    for (;pobj;pobj=pobj->next) {
        p=pobj->display;
        end=p+pobj->n_display*32;
        DList_SetupVtxLayout(pobj->verts);
        if (!g_dlistVtxSize) return 0;
        while (p<end) {
            size=CmdSize__Bounds(p,messages);
            if (size) { p+=size; continue; }
            n=GXDATA_U16(p+1);
            p+=3;
            for (i=0;i<n;++i) {
                if (ReadBoundsPosition__DList_Bounds(p,&v)) ExtendBounds__DList_Bounds(&lo,&hi,&v);
                p+=g_dlistVtxSize;
            }
        }
    }
    center.x=lbl_806D9264*(hi.x+lo.x);
    center.y=lbl_806D9264*(hi.y+lo.y);
    center.z=lbl_806D9264*(hi.z+lo.z);
    if (j) {
        if (j->flags & 0xe00) switch (j->flags & 0xe00) {
        case 0x200: center.x=lbl_806D927C; center.y=lbl_806D927C; center.z=lbl_806D927C; break;
        case 0x400: center.x=lbl_806D927C; center.z=lbl_806D927C; break;
        case 0x600: center.y=lbl_806D927C; center.z=lbl_806D927C; break;
        case 0x800: center.x=lbl_806D927C; center.y=lbl_806D927C; break;
        }
        SetupMatrix__Bounds(j); PSMTXMultVec((void *)j->mtx[0],&center,&center);
        SetupMatrix__Bounds(j); PSMTXMultVec((void *)j->mtx[0],&lo,&lo);
        SetupMatrix__Bounds(j); PSMTXMultVec((void *)j->mtx[0],&hi,&hi);
    }
    Vec3_Subtract(&lo,&center,&lo);
    Vec3_Subtract(&hi,&center,&hi);
    sq=PSVECSquareMag(&lo);
    if (PSVECSquareMag(&hi)>sq) r=Vec3_Magnitude(&hi);
    else r=Vec3_Magnitude(&lo);
    if (out) { out->x=center.x;out->y=center.y;out->z=center.z; }
    if (radius) *radius=r;
    return 1;
}
#pragma pop

unsigned int DList_CountFaces(PObjView *pobj) {
    unsigned int count;
    unsigned char *p;
    unsigned char *start;
    unsigned char *end;
    unsigned int size;
    unsigned int n;
    int prim;

    if (pobj == 0) {
        return 0;
    }
    DList_SetupVtxLayout(pobj->verts);
    if (g_dlistVtxSize == 0) {
        return 0;
    }
    count = 0;
    start = pobj->display;
    p = start;
    end = start + pobj->n_display * 32;
    while (p < end) {
        size = CmdSize__DList_Indices(p);
        if (size != 0) {
            p += size;
            continue;
        }
        n = GXDATA_U16(p + 1);
        prim = *p & 0xf8;
        p += g_dlistVtxSize * n + 3;
        switch (prim) {
        case 0x80:
            count += n / 4;
            break;
        case 0x90:
            count += n / 3;
            break;
        case 0x98:
            count += n - 2;
            break;
        case 0xa0:
        case 0xa8:
        case 0xb0:
        case 0xb8:
            break;
        }
    }
    return count;
}

unsigned int DList_CountVertices(PObjView *pobj) {
    unsigned int count;
    unsigned char *p;
    unsigned char *end;
    unsigned int size;
    unsigned int n;

    if (pobj == 0) {
        return 0;
    }
    DList_SetupVtxLayout(pobj->verts);
    if (g_dlistVtxSize == 0) {
        return 0;
    }
    count = 0;
    p = pobj->display;
    end = p + pobj->n_display * 32;
    while (p < end) {
        size = CmdSize__DList_Indices(p);
        if (size != 0) {
            p += size;
            continue;
        }
        n = GXDATA_U16(p + 1);
        count += n;
        p += g_dlistVtxSize * n + 3;
    }
    return count;
}

#pragma push
#pragma use_lmw_stmw on
int DList_GetIndices(PObjView *pobj, int attr, unsigned short *indices, int count) {
    unsigned int idx;
    unsigned char *p;
    unsigned char *end;
    unsigned int size;
    unsigned int n;
    unsigned int j;

    if (pobj == 0 || indices == 0 || count <= 0) {
        return 0;
    }
    DList_SetupVtxLayout(pobj->verts);
    if (g_dlistVtxSize == 0) {
        return 0;
    }
    if (!HasAttr__DList_Indices(attr)) {
        return 0;
    }
    idx = 0;
    p = pobj->display;
    end = p + pobj->n_display * 32;
    while (p < end) {
        size = CmdSize__DList_Indices(p);
        if (size != 0) {
            p += size;
            continue;
        }
        n = GXDATA_U16(p + 1);
        p += 3;
        for (j = 0; j < n; j++) {
            if (idx >= count) {
                return 0;
            }
            if (GetIndex__DList_Indices(attr, p, indices)) {
                indices++;
                idx++;
            } else {
                return 0;
            }
            p += g_dlistVtxSize;
        }
    }
    return 1;
}
#pragma pop

#pragma push
#pragma use_lmw_stmw on
int DList_SetIndices(PObjView *pobj, int attr, unsigned short *indices, int count) {
    unsigned int idx;
    unsigned char *p;
    unsigned char *end;
    unsigned int size;
    unsigned int n;
    unsigned int j;

    if (pobj == 0 || indices == 0 || count <= 0) {
        return 0;
    }
    DList_SetupVtxLayout(pobj->verts);
    if (g_dlistVtxSize == 0) {
        return 0;
    }
    if (!HasAttr__DList_Indices(attr)) {
        return 0;
    }
    idx = 0;
    p = pobj->display;
    end = p + pobj->n_display * 32;
    while (p < end) {
        size = CmdSize__DList_Indices(p);
        if (size != 0) {
            p += size;
            continue;
        }
        n = GXDATA_U16(p + 1);
        p += 3;
        for (j = 0; j < n; j++) {
            if (idx >= count) {
                return 0;
            }
            if (SetIndex__DList_Indices(attr, p, *indices)) {
                indices++;
                idx++;
            } else {
                return 0;
            }
            p += g_dlistVtxSize;
        }
    }
    return 1;
}
#pragma pop

int DList_SetSequentialIndices(PObjView *pobj, int attr) {
    int idx;
    unsigned char *p;
    unsigned char *end;
    unsigned int size;
    unsigned int n;
    unsigned int j;

    if (pobj == 0) {
        return 0;
    }
    DList_SetupVtxLayout(pobj->verts);
    if (g_dlistVtxSize == 0) {
        return 0;
    }
    if (!HasAttr__DList_Indices(attr)) {
        return 0;
    }
    idx = 0;
    p = pobj->display;
    end = p + pobj->n_display * 32;
    while (p < end) {
        size = CmdSize__DList_Indices(p);
        if (size != 0) {
            p += size;
            continue;
        }
        n = GXDATA_U16(p + 1);
        p += 3;
        for (j = 0; j < n; j++) {
            if (SetIndex__DList_Indices(attr, p, idx)) {
                idx++;
            } else {
                return 0;
            }
            p += g_dlistVtxSize;
        }
    }
    return 1;
}

#pragma cplusplus on
#pragma push
#pragma use_lmw_stmw on

/* Shift the texture matrices of one texture object, of a display-object
 * list, and of a whole joint tree.
 *
 * Built with -inline deferred, which lets a function inline callees defined
 * after it and emits the functions in reverse source order: the file reads
 * from JObjTranslateDObjs (0x80182E18) down to TObjTranslate (0x80182A5C). */
extern "C" void JObjTranslateDObjs(HSD_JObj *jobj, float x, float y) {
    if (jobj != 0) {
        DObjsTranslate(HSD_JObjGetDObj(jobj), x, y);
    }
}

extern "C" void JObjTree_TranslateTObjs(HSD_JObj *jobj, float x, float y) {
    if (jobj == 0) {
        return;
    }
    JObjTranslateDObjs(jobj, x, y);
    if (!(jobj->flags & 0x1000)) {
        for (jobj = jobj->child; jobj != 0; jobj = jobj->next) {
            JObjTree_TranslateTObjs(jobj, x, y);
        }
    }
}

extern "C" void DObjsTranslate(HSD_DObj *dobj, float x, float y) {
    for (; dobj != 0; dobj = dobj->next) {
        TObjTranslate(HSD_MObjGetTObj(DObjGetMObj(dobj)), x, y);
    }
}

extern "C" void TObjTranslate(HSD_TObj *tobj, float x, float y) {
    float m[3][4];
    if (tobj != 0) {
        PSMTXTrans(m, x, y, lbl_806D927C);
        PSMTXConcat(m, tobj->mtx, tobj->mtx);
    }
}

#pragma pop
#pragma cplusplus reset
