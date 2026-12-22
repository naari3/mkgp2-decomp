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

/* .rodata 0x80376F60..0x80377030 */
const char lbl_80376F60[60] = { 0 };
const char lbl_80376F9C[] = "miyazakishare.cpp";
const char lbl_80376FB0[] = "Unknown DLCommand \n";
const char lbl_80376FC4[] = "my class library";
const char lbl_80376FD8[88] =
    "adjustment color mobj\0\0\0"
    "GX_VA_POS\n\0\0"
    "  GX_DIRECT is not support \n\0\0\0\0"
    "  who is this \n\0\0\0\0";
#define GXFIFO (*(volatile WGPipe *)0xCC008000)
extern void Scene3D_GetCameraPos(void *scene, float *fov, float *aspect);
extern double tan(double);
extern void GXClearVtxDesc(void);
extern void GXSetVtxDesc(int attr, int type);
extern void GXSetVtxAttrFmt(int fmt, int attr, int cnt, int type, int frac);
extern void GXSetNumChans(int n);
extern void GXSetChanCtrl(int chan, int enable, int amb, int mat, int lights, int diff, int attn);
extern void GXSetChanMatColor(int chan, GXColor color);
extern void GXSetNumTexGens(int n);
extern void GXSetNumTevStages(int n);
extern void GXSetTevOrder(int stage, int coord, int map, int color);
extern void GXSetTevOp(int stage, int mode);
extern void GXSetZMode(int enable, int func, int update);
extern void GXSetBlendMode(int type, int src, int dst, int op);
extern void PSMTXScale(float m[3][4], float x, float y, float z);
extern void GXSetCurrentMtx(int id);
extern void GXLoadPosMtxImm(float m[3][4], int id);
extern void GXBegin(int prim, int fmt, int n);
extern void HSD_StateInvalidate(int mask);
extern void *HSD_CObjGetCurrent(void);
extern float (*HSD_CObjGetViewingMtxPtr(void *cobj))[4];
static inline void GXPosition3f32__DebugDraw(float x, float y, float z) {
    GXFIFO.f32 = x;
    GXFIFO.f32 = y;
    GXFIFO.f32 = z;
}
extern const float g_sinLut[];
extern void Vec3_Subtract(const Vec3f *a, const Vec3f *b, Vec3f *out);
extern void PSVECScale(const Vec3f *src, Vec3f *dst, float scale);
extern void PSVECAdd(const Vec3f *a, const Vec3f *b, Vec3f *out);

#pragma cplusplus on
extern "C" MObjClassView hsdMObj;
extern "C" MObjClassView g_adjustColorMObjClass;
extern "C" {
VtxAttrEntry g_dlistVtxAttrs[22];
unsigned int g_dlistVtxSize;
void *g_savedMObjDefaultClass;
}
extern "C" const char lbl_80376FC4[];
extern "C" const char lbl_80376FD8[];
extern "C" HSD_DObj *HSD_JObjGetDObj(HSD_JObj *jobj);
extern "C" int hsdObjIsDescendantOf(void *obj, void *info);
extern "C" void *HSD_MObjGetDefaultClass(void);
extern "C" void HSD_MObjSetDefaultClass(void *info);
extern "C" void hsdInitClassInfo(MObjClassView *, MObjClassView *, const char *, const char *, unsigned int, unsigned int);
extern "C" void *HSD_TExpCnst(void *val, int comp, int ctype, void **list);
extern "C" void *HSD_TExpTev(void **list);
extern "C" void HSD_TExpColorOp(void *tev, int a, int b, int c, int d);
extern "C" void HSD_TExpColorIn(void *tev, int a, void *b, int c, void *d, int e, void *f, int g, void *h);
extern "C" void HSD_TExpAlphaOp(void *tev, int a, int b, int c, int d);
extern "C" void HSD_TExpAlphaIn(void *tev, int a, void *b, int c, void *d, int e, void *f, int g, void *h);
extern "C" int AdjustColorMObj_Load(MObjView *mobj, void *desc);
extern "C" void *AdjustColorMObj_SetupTev(MObjView *mobj, void *arg, void **list);
/* The two DObj getters are ordinary functions, the first two of the file:
 * with -inline deferred they are the last two in .text (0x801869C8, 0x801869E0),
 * and the walkers below inline them until the depth runs out. */
extern "C" HSD_MObj *DObjGetMObj(HSD_DObj *dobj) {
    return dobj ? dobj->mobj : 0;
}
extern "C" HSD_DObj *DObjGetNext(HSD_DObj *dobj) {
    return dobj ? dobj->next : 0;
}
typedef struct FlagObj {
    void *parent;
    unsigned int flags;
} FlagObj;
#pragma cplusplus reset

void DebugDraw_ScreenFill(void *scene, unsigned char r, unsigned char g, unsigned char b, unsigned char a, unsigned char additive, float depth);

void DebugDraw_Quad(Vec3f *p0, Vec3f *p1, Vec3f *p2, Vec3f *p3, unsigned char r, unsigned char g, unsigned char b, unsigned char a, unsigned char zalways);

void DebugDraw_Line(Vec3f *p0, Vec3f *p1, unsigned char r, unsigned char g, unsigned char b, unsigned char a, unsigned char zalways);

void DebugDraw_Point(Vec3f *p0, unsigned char r, unsigned char g, unsigned char b, unsigned char a, unsigned char zalways);

void Curve_QuadBezier(const Vec3f *p0, const Vec3f *p1, const Vec3f *p2, Vec3f *out, float t);

void Curve_SinArcPoint(const Vec3f *a, const Vec3f *b, const Vec3f *c, Vec3f *out, float t);

#pragma cplusplus on
extern "C" void MObj_SetRenderModeFlags(FlagObj *obj, unsigned int flags);

extern "C" int MObjDefaultClass_Override(void);

extern "C" void MObjDefaultClass_Restore(void);

extern "C" void SetMObjFlag(HSD_MObj *mobj, unsigned char v);

extern "C" void SetJObjDObjsFlag(HSD_JObj *jobj, unsigned char v);

extern "C" void JObjTree_SetAdjustColorAlpha(HSD_JObj *jobj, unsigned char v);

extern "C" void AdjustColorMObj_InitClass(void);

extern "C" int AdjustColorMObj_Load(MObjView *mobj, void *desc);

extern "C" void *AdjustColorMObj_SetupTev(MObjView *mobj, void *arg, void **list);
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void PSMTXTrans(float m[3][4], float x, float y, float z);
extern "C" void PSMTXConcat(float a[3][4], float b[3][4], float ab[3][4]);
extern "C" HSD_TObj *HSD_MObjGetTObj(void *mobj);
extern "C" HSD_DObj *HSD_JObjGetDObj(HSD_JObj *jobj);
extern "C" void TObjTranslate(HSD_TObj *tobj, float x, float y);
extern "C" void DObjsTranslate(HSD_DObj *dobj, float x, float y);
#pragma cplusplus reset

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
    if (!jobj) __assert("jobj.h", 0x47c, "jobj");
    if (jobj && DListMatrixDirty(jobj)) HSD_JObjSetupMatrixSub(jobj);
    return (MtxPtr)jobj->mtx;
}
static inline float (*FaceMatrix(HSD_JObj *jobj))[4] {
    if (!jobj) __assert("jobj.h", 0x47c, "jobj");
    SetupMatrix__Faces(jobj);
    return (float (*)[4])jobj->mtx;
}
static inline float (*QuadMatrix(HSD_JObj *jobj))[4] {
    if (!jobj) __assert("jobj.h", 0x47c, "jobj");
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

#pragma cplusplus on
extern "C" void JObjTranslateDObjs(HSD_JObj *jobj, float x, float y);

extern "C" void JObjTree_TranslateTObjs(HSD_JObj *jobj, float x, float y);

extern "C" void DObjsTranslate(HSD_DObj *dobj, float x, float y);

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
    return g_sinLut[(int)(11.377778f * angle) & 0xFFF];
}

float LUT_CosineDeg(float x) {
    return g_sinLut[(int)(11.377778f * (90.0f + x)) & 0xfff];
}

/* LookupSin (0x80186928)
 *
 * 12-bit sin lookup into the shared LUT g_sinLut. Built with GC/2.6,
 * which schedules the constant loads ahead of the `stwu`.
 */
float LookupSin(float a) {
    return g_sinLut[(int)(11.377778f * (57.29578f * a)) & 0xFFF];
}

/* LookupCos (0x801868EC)
 *
 * 12-bit cos lookup into the shared LUT g_sinLut. Built with GC/2.6,
 * which schedules the constant loads ahead of the `stwu`.
 */
float LookupCos(float a) {
    return g_sinLut[(int)(11.377778f * (57.29578f * a + 90.0f)) & 0xFFF];
}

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
                        quad->value1 = 0.0f;
                        quad->value2 = 0.0f;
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
                        quad->value1 = 0.0f;
                        quad->value2 = 0.0f;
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
    center.x=0.5f*(hi.x+lo.x);
    center.y=0.5f*(hi.y+lo.y);
    center.z=0.5f*(hi.z+lo.z);
    if (j) {
        if (j->flags & 0xe00) switch (j->flags & 0xe00) {
        case 0x200: center.x=0.0f; center.y=0.0f; center.z=0.0f; break;
        case 0x400: center.x=0.0f; center.z=0.0f; break;
        case 0x600: center.y=0.0f; center.z=0.0f; break;
        case 0x800: center.x=0.0f; center.y=0.0f; break;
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
        PSMTXTrans(m, x, y, 0.0f);
        PSMTXConcat(m, tobj->mtx, tobj->mtx);
    }
}

#pragma pop

/* ---- MObjBuffer (0x80182684..0x80182A5C) ---- */
#pragma push
#pragma use_lmw_stmw on
#pragma cplusplus on
/* JObj material-buffer setters: JObjTree_SetMObjBuffers walks a JObj tree recursively,
 * JObj_SetMObjBuffers sets every DObj's MObj buffer with MObj_SetBuffer. The calls are
 * auto-inlined into each other; -inline deferred lets a function inline callees
 * defined after it and emits the functions in reverse source order.
 *
 * ASSUMED: the three functions carry one compiled-out assertion each. Nothing of
 * an assertion is left in a release build, but the inliner counts the empty
 * `((void)0);` statement, and that weight is what makes JObjTree_SetMObjBuffers
 * expand itself three levels deep where its sister walkers
 * (JObjTree_SetAdjustColorAlpha, JObjTree_TranslateTObjs) go five deep. Three
 * such statements anywhere in the chain give the target; which conditions were
 * asserted is not recoverable. */
#define MOBJBUF_ASSERT(cond) ((void)0)
extern "C" {
HSD_DObj *HSD_JObjGetDObj(HSD_JObj *jobj);
void *hsdAllocMemPiece(unsigned int size);
void *memcpy(void *dst, const void *src, unsigned long n);
}
extern unsigned char lbl_80495988[];
extern "C" void MObj_SetBuffer(HSD_MObj *mobj, void *src);
extern "C" void JObjTree_SetMObjBuffers(HSD_JObj *jobj, void *src);
extern "C" void JObj_SetMObjBuffers(HSD_JObj *jobj, void *src);
static inline void *GetSrc(int mode) {
    switch (mode) {
    case 1:
        return lbl_80495988;
    default:
        return 0;
    }
}
extern "C" void JObj_SetMObjBuffers(HSD_JObj *jobj, void *src) {
    HSD_DObj *dobj;
    if (jobj != 0 && src != 0) {
        MOBJBUF_ASSERT(jobj);
        for (dobj = HSD_JObjGetDObj(jobj); dobj != 0; dobj = DObjGetNext(dobj)) {
            MObj_SetBuffer(DObjGetMObj(dobj), src);
        }
    }
}
extern "C" void JObjTree_SetMObjBufferPreset(HSD_JObj *jobj, int mode) {
    JObjTree_SetMObjBuffers(jobj, GetSrc(mode));
}
extern "C" void JObjTree_SetMObjBuffers(HSD_JObj *jobj, void *src) {
    HSD_JObj *child;
    if (jobj != 0 && src != 0) {
        MOBJBUF_ASSERT(jobj);
        JObj_SetMObjBuffers(jobj, src);
        if (!(jobj->flags & 0x1000)) {
            for (child = jobj->child; child != 0; child = child->next) {
                JObjTree_SetMObjBuffers(child, src);
            }
        }
    }
}
extern "C" void MObj_SetBuffer(HSD_MObj *mobj, void *src) {
    if (mobj != 0 && src != 0) {
        if (mobj->buf == 0) {
            mobj->buf = hsdAllocMemPiece(0xc);
            if (mobj->buf == 0) {
                return;
            }
        }
        MOBJBUF_ASSERT(mobj->buf);
        memcpy(mobj->buf, src, 0xc);
    }
}
#pragma cplusplus reset
#pragma pop

/* ---- DebugDrawMObj (0x80181790..0x80182684) ---- */
#pragma cplusplus on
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

#pragma push
#pragma use_lmw_stmw on

/* The AdjustColorMObj material class (an HSD_MObj subclass with a constant
 * colour of its own) and the helpers that install it and set its alpha over
 * a joint tree.
 *
 * Built with -inline deferred, which lets a function inline callees defined
 * after it and emits the functions in reverse source order: the file reads
 * from MObj_SetRenderModeFlags down to AdjustColorMObj_SetupTev (0x8018201C). */
/* Sets render-mode flags on a material, first clearing the diffuse (0x3)
 * or alpha (0x6000) mode group a new flag replaces. */
extern "C" void MObj_SetRenderModeFlags(FlagObj *obj, unsigned int flags) {
    if (obj == 0) {
        return;
    }
    if (flags & 3) {
        obj->flags &= ~3;
    }
    if (flags & 0x6000) {
        obj->flags &= ~0x6000;
    }
    obj->flags |= flags;
}

extern "C" int MObjDefaultClass_Override(void) {
    if (g_savedMObjDefaultClass != 0) {
        return 0;
    }
    g_savedMObjDefaultClass = HSD_MObjGetDefaultClass();
    HSD_MObjSetDefaultClass(&g_adjustColorMObjClass);
    return 1;
}

extern "C" void MObjDefaultClass_Restore(void) {
    if (g_savedMObjDefaultClass != 0) {
        HSD_MObjSetDefaultClass(g_savedMObjDefaultClass);
        g_savedMObjDefaultClass = 0;
    }
}

extern "C" void SetMObjFlag(HSD_MObj *mobj, unsigned char v) {
    if (hsdObjIsDescendantOf(mobj, &g_adjustColorMObjClass)) {
        mobj->x23 = v;
    }
}

extern "C" void SetJObjDObjsFlag(HSD_JObj *jobj, unsigned char v) {
    HSD_DObj *dobj;
    for (dobj = HSD_JObjGetDObj(jobj); dobj != 0; dobj = DObjGetNext(dobj)) {
        SetMObjFlag(DObjGetMObj(dobj), v);
    }
}

extern "C" void JObjTree_SetAdjustColorAlpha(HSD_JObj *jobj, unsigned char v) {
    if (jobj == 0) {
        return;
    }
    SetJObjDObjsFlag(jobj, v);
    if (!(jobj->flags & 0x1000)) {
        for (jobj = jobj->child; jobj != 0; jobj = jobj->next) {
            JObjTree_SetAdjustColorAlpha(jobj, v);
        }
    }
}

extern "C" void AdjustColorMObj_InitClass(void) {
    hsdInitClassInfo(&g_adjustColorMObjClass, &hsdMObj, lbl_80376FC4, lbl_80376FD8, 0x54, 0x24);
    g_adjustColorMObjClass.load = AdjustColorMObj_Load;
    g_adjustColorMObjClass.setupTev = AdjustColorMObj_SetupTev;
}

extern "C" int AdjustColorMObj_Load(MObjView *mobj, void *desc) {
    int r = hsdMObj.load(mobj, desc);
    if (r != 0) {
        return r;
    }
    mobj->ext.color[0] = 0;
    mobj->ext.color[1] = 0;
    mobj->ext.color[2] = 0;
    mobj->ext.color[3] = 0xFF;
    return 0;
}

extern "C" void *AdjustColorMObj_SetupTev(MObjView *mobj, void *arg, void **list) {
    void *t = hsdMObj.setupTev(mobj, arg, list);
    void *c1 = HSD_TExpCnst(&mobj->ext.color[0], 1, 0, list);
    void *c2 = HSD_TExpCnst(&mobj->ext.color[3], 6, 0, list);
    void *tev = HSD_TExpTev(list);
    HSD_TExpColorOp(tev, 0, 0, 0, 1);
    HSD_TExpColorIn(tev, 1, t, 7, 0, 5, c2, 1, c1);
    HSD_TExpAlphaOp(tev, 1, 0, 0, 1);
    HSD_TExpAlphaIn(tev, 5, t, 7, 0, 5, c2, 5, t);
    return tev;
}

#pragma pop

void Curve_SinArcPoint(const Vec3f *a, const Vec3f *b, const Vec3f *c, Vec3f *out, float t) {
    Vec3f dir;
    Vec3f side;
    Vec3f mid;
    Vec3_Subtract(c, a, &dir);
    PSVECScale(&dir, &mid, 0.5f);
    PSVECAdd(a, &mid, &mid);
    Vec3_Subtract(b, &mid, &side);
    PSVECScale(&dir, &dir, t);
    PSVECScale(&side, &side, g_sinLut[(int)(11.377778f * (57.29578f * (3.1415927f * t))) & 0xFFF]);
    PSVECAdd(a, &dir, out);
    PSVECAdd(out, &side, out);
}

void Curve_QuadBezier(const Vec3f *p0, const Vec3f *p1, const Vec3f *p2, Vec3f *out, float t) {
    float u = 1.0f - t;
    float uu = u * u;
    float b1 = 2.0f * t * u;
    float tt = t * t;
    out->x = p0->x * uu + p1->x * b1 + p2->x * tt;
    out->y = p0->y * uu + p1->y * b1 + p2->y * tt;
    out->z = p0->z * uu + p1->z * b1 + p2->z * tt;
}

void DebugDraw_Point(Vec3f *p0, unsigned char r, unsigned char g, unsigned char b,
                  unsigned char a, unsigned char zalways) {
    void *cobj;

    if (p0 == 0) {
        return;
    }
    {
        GXColor color = { r, g, b, a };
        GXClearVtxDesc();
        GXSetVtxDesc(9, 1);
        GXSetVtxAttrFmt(0, 9, 1, 4, 0);
        GXSetNumChans(1);
        GXSetChanCtrl(4, 0, 0, 0, 0, 0, 2);
        GXSetChanMatColor(4, color);
        GXSetNumTexGens(0);
        GXSetNumTevStages(1);
        GXSetTevOrder(0, 0xff, 0xff, 4);
        GXSetTevOp(0, 4);
        if (zalways) {
            GXSetZMode(1, 7, 1);
        } else {
            GXSetZMode(1, 3, 1);
        }
        GXSetBlendMode(1, 4, 5, 0);
        cobj = HSD_CObjGetCurrent();
        if (cobj == 0) {
            return;
        }
        GXSetCurrentMtx(0);
        GXLoadPosMtxImm(HSD_CObjGetViewingMtxPtr(cobj), 0);
        GXBegin(0xb8, 0, 1);
        GXPosition3f32__DebugDraw(p0->x, p0->y, p0->z);
        HSD_StateInvalidate(0x7e);
    }
}

void DebugDraw_Line(Vec3f *p0, Vec3f *p1, unsigned char r, unsigned char g, unsigned char b,
                  unsigned char a, unsigned char zalways) {
    void *cobj;

    if (p0 == 0 || p1 == 0) {
        return;
    }
    {
        GXColor color = { r, g, b, a };
        GXClearVtxDesc();
        GXSetVtxDesc(9, 1);
        GXSetVtxAttrFmt(0, 9, 1, 4, 0);
        GXSetNumChans(1);
        GXSetChanCtrl(4, 0, 0, 0, 0, 0, 2);
        GXSetChanMatColor(4, color);
        GXSetNumTexGens(0);
        GXSetNumTevStages(1);
        GXSetTevOrder(0, 0xff, 0xff, 4);
        GXSetTevOp(0, 4);
        if (zalways) {
            GXSetZMode(1, 7, 1);
        } else {
            GXSetZMode(1, 3, 1);
        }
        GXSetBlendMode(1, 4, 5, 0);
        cobj = HSD_CObjGetCurrent();
        if (cobj == 0) {
            return;
        }
        GXSetCurrentMtx(0);
        GXLoadPosMtxImm(HSD_CObjGetViewingMtxPtr(cobj), 0);
        GXBegin(0xa8, 0, 2);
        GXPosition3f32__DebugDraw(p0->x, p0->y, p0->z);
        GXPosition3f32__DebugDraw(p1->x, p1->y, p1->z);
        HSD_StateInvalidate(0x7e);
    }
}

#pragma push
#pragma use_lmw_stmw on
void DebugDraw_Quad(Vec3f *p0, Vec3f *p1, Vec3f *p2, Vec3f *p3, unsigned char r, unsigned char g,
                 unsigned char b, unsigned char a, unsigned char zalways) {
    void *cobj;

    if (p0 == 0 || p1 == 0 || p2 == 0 || p3 == 0) {
        return;
    }
    {
        GXColor color = { r, g, b, a };
        GXClearVtxDesc();
        GXSetVtxDesc(9, 1);
        GXSetVtxAttrFmt(0, 9, 1, 4, 0);
        GXSetNumChans(1);
        GXSetChanCtrl(4, 0, 0, 0, 0, 0, 2);
        GXSetChanMatColor(4, color);
        GXSetNumTexGens(0);
        GXSetNumTevStages(1);
        GXSetTevOrder(0, 0xff, 0xff, 4);
        GXSetTevOp(0, 4);
        if (zalways) {
            GXSetZMode(1, 7, 1);
        } else {
            GXSetZMode(1, 3, 1);
        }
        GXSetBlendMode(1, 4, 5, 0);
        cobj = HSD_CObjGetCurrent();
        if (cobj == 0) {
            return;
        }
        GXSetCurrentMtx(0);
        GXLoadPosMtxImm(HSD_CObjGetViewingMtxPtr(cobj), 0);
        GXBegin(0x80, 0, 4);
        GXPosition3f32__DebugDraw(p0->x, p0->y, p0->z);
        GXPosition3f32__DebugDraw(p1->x, p1->y, p1->z);
        GXPosition3f32__DebugDraw(p2->x, p2->y, p2->z);
        GXPosition3f32__DebugDraw(p3->x, p3->y, p3->z);
        HSD_StateInvalidate(0x7e);
    }
}
#pragma pop

void DebugDraw_ScreenFill(void *scene, unsigned char r, unsigned char g, unsigned char b, unsigned char a, unsigned char additive, float depth) {
    float mtx[3][4];
    float fov;
    float aspect;
    float w;
    float h;

    if (scene == 0) {
        return;
    }
    {
        GXColor color = { r, g, b, a };
        Scene3D_GetCameraPos(scene, &fov, &aspect);
        h = depth * (float)tan(0.017453292f * (0.5f * fov));
        w = h * aspect;
        GXClearVtxDesc();
        GXSetVtxDesc(9, 1);
        GXSetVtxAttrFmt(0, 9, 1, 4, 0);
        GXSetNumChans(1);
        GXSetChanCtrl(4, 0, 0, 0, 0, 0, 2);
        GXSetChanMatColor(4, color);
        GXSetNumTexGens(0);
        GXSetNumTevStages(1);
        GXSetTevOrder(0, 0xff, 0xff, 4);
        GXSetTevOp(0, 4);
        GXSetZMode(0, 7, 0);
        if (additive) {
            GXSetBlendMode(1, 4, 1, 0);
        } else {
            GXSetBlendMode(1, 4, 5, 0);
        }
        PSMTXScale(mtx, 1.0f, 1.0f, 1.0f);
        GXSetCurrentMtx(0);
        GXLoadPosMtxImm(mtx, 0);
        GXBegin(0x80, 0, 4);
        {
            float nd = -depth;
            float nw = -w;
            float nh = -h;
            GXFIFO.f32 = nw;
            GXFIFO.f32 = h;
            GXFIFO.f32 = nd;
            GXFIFO.f32 = w;
            GXFIFO.f32 = h;
            GXFIFO.f32 = nd;
            GXFIFO.f32 = w;
            GXFIFO.f32 = nh;
            GXFIFO.f32 = nd;
            GXFIFO.f32 = nw;
            GXFIFO.f32 = nh;
            GXFIFO.f32 = nd;
        }
        HSD_StateInvalidate(0x7e);
    }
}
