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
#define GXFIFO (*(volatile WGPipe *)0xCC008000)
extern GXColor lbl_806DCF54;
extern const float lbl_806D9260;
extern const float lbl_806D9264;
extern const float lbl_806D9268;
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
extern GXColor lbl_806DCF50;
extern void *HSD_CObjGetCurrent(void);
extern float (*HSD_CObjGetViewingMtxPtr(void *cobj))[4];
static inline void GXPosition3f32__DebugDraw(float x, float y, float z) {
    GXFIFO.f32 = x;
    GXFIFO.f32 = y;
    GXFIFO.f32 = z;
}
extern GXColor lbl_806DCF4C;
extern GXColor lbl_806DCF48;
extern const float g_sinLut[];
extern void Vec3_Subtract(const Vec3f *a, const Vec3f *b, Vec3f *out);
extern void PSVECScale(const Vec3f *src, Vec3f *dst, float scale);
extern void PSVECAdd(const Vec3f *a, const Vec3f *b, Vec3f *out);

#pragma cplusplus on
extern "C" MObjClassView hsdMObj;
extern "C" MObjClassView g_adjustColorMObjClass;
extern "C" void *g_savedMObjDefaultClass;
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
inline HSD_DObj *DObjGetNext(HSD_DObj *dobj) {
    return dobj ? dobj->next : 0;
}
inline HSD_MObj *DObjGetMObj(HSD_DObj *dobj) {
    return dobj ? dobj->mobj : 0;
}
typedef struct FlagObj {
    void *parent;
    unsigned int flags;
} FlagObj;
#pragma cplusplus reset

void DebugDraw_ScreenFill(void *scene, unsigned char r, float depth, unsigned char g, unsigned char b, unsigned char a, unsigned char additive);

void DebugDraw_Quad(Vec3f *p0, Vec3f *p1, Vec3f *p2, Vec3f *p3, unsigned char r, unsigned char g, unsigned char b, unsigned char a, unsigned char zalways);

void DebugDraw_Line(Vec3f *p0, Vec3f *p1, unsigned char r, unsigned char g, unsigned char b, unsigned char a, unsigned char zalways);

void DebugDraw_Point(Vec3f *p0, unsigned char r, unsigned char g, unsigned char b, unsigned char a, unsigned char zalways);

void Curve_QuadBezier(const Vec3f *p0, const Vec3f *p1, const Vec3f *p2, Vec3f *out, float t);

void Curve_SinArcPoint(const Vec3f *a, const Vec3f *b, const Vec3f *c, Vec3f *out, float t);

#pragma cplusplus on
extern "C" void MObj_SetRenderModeFlags(FlagObj *obj, unsigned int flags);
#pragma cplusplus reset

#pragma cplusplus on
extern "C" int MObjDefaultClass_Override(void);
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void MObjDefaultClass_Restore(void);
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void SetMObjFlag(HSD_MObj *mobj, unsigned char v);
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void SetJObjDObjsFlag(HSD_JObj *jobj, unsigned char v);
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void JObjTree_SetAdjustColorAlpha(HSD_JObj *jobj, unsigned char v);
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void AdjustColorMObj_InitClass(void);
#pragma cplusplus reset

#pragma cplusplus on
extern "C" int AdjustColorMObj_Load(MObjView *mobj, void *desc);
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void *AdjustColorMObj_SetupTev(MObjView *mobj, void *arg, void **list);
#pragma cplusplus reset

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

#pragma cplusplus on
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
#pragma cplusplus reset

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
    GXColor color;
    void *cobj;

    if (p0 == 0) {
        return;
    }
    color = lbl_806DCF48;
    color.r = r;
    color.g = g;
    color.b = b;
    color.a = a;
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

void DebugDraw_Line(Vec3f *p0, Vec3f *p1, unsigned char r, unsigned char g, unsigned char b,
                  unsigned char a, unsigned char zalways) {
    GXColor color;
    void *cobj;

    if (p0 == 0 || p1 == 0) {
        return;
    }
    color = lbl_806DCF4C;
    color.r = r;
    color.g = g;
    color.b = b;
    color.a = a;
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

#pragma push
#pragma use_lmw_stmw on
void DebugDraw_Quad(Vec3f *p0, Vec3f *p1, Vec3f *p2, Vec3f *p3, unsigned char r, unsigned char g,
                 unsigned char b, unsigned char a, unsigned char zalways) {
    GXColor color;
    void *cobj;

    if (p0 == 0 || p1 == 0 || p2 == 0 || p3 == 0) {
        return;
    }
    color = lbl_806DCF50;
    color.r = r;
    color.g = g;
    color.b = b;
    color.a = a;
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
#pragma pop

void DebugDraw_ScreenFill(void *scene, unsigned char r, float depth, unsigned char g, unsigned char b, unsigned char a, unsigned char additive) {
    float mtx[3][4];
    float fov;
    float aspect;
    GXColor color;
    float w;
    float h;

    if (scene == 0) {
        return;
    }
    color = lbl_806DCF54;
    color.r = r;
    color.g = g;
    color.b = b;
    color.a = a;
    Scene3D_GetCameraPos(scene, &fov, &aspect);
    h = depth * (float)tan(lbl_806D9260 * (lbl_806D9264 * fov));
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
    PSMTXScale(mtx, lbl_806D9268, lbl_806D9268, lbl_806D9268);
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
