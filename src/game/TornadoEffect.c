#include "game/types/c_region.h"
C_REGION_BEGIN
/* The kart's visual controller (TornadoEffect): wheel and tire effects, the
 * tornado model and its draw effect, .text 0x80056CB0..0x80058DE8.
 *
 * The file is built with -inline deferred: the whole file is read first and
 * the functions are generated from the last one to the first. They therefore
 * stand here in reverse address order, and the zero templates of the local
 * initializers (TornadoEffect_SpawnHitEffect, TornadoEffect_Tick,
 * TornadoEffect_InitDetails) come out in .rodata in source order, in front of
 * "tornado.dat". */
/* clNormal3D is a class: declared in C++ mode before the C views name it. */
#pragma cplusplus on
#include "game/types/clNormal3D.h"
#pragma cplusplus reset
#include "game/ItemEffectBusPrivate.h"
#include "game/types/KartDriver.h"
#include "game/types/Vec.h"

void DrawEffect_SetBytePairD4D5(void *, signed char, signed char);
void DrawEffect_SetByte10C(void *, int);
unsigned int Terrain_ApplyCup2FlagPatch(unsigned int);
int Terrain_FlagsToTypeId(unsigned int);
float Saturate_Double(float, float, float);
#ifdef __MWERKS__
void *DrawEffect_SpawnWithDescriptor(int, Vec);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
struct DrawEffect;
extern struct DrawEffect *DrawEffect_SpawnWithDescriptor(unsigned char type, const Vec *pos);
static inline struct DrawEffect *DrawEffect_SpawnWithDescriptor_ByValue(unsigned char type, Vec pos)
{
    return DrawEffect_SpawnWithDescriptor(type, &pos);
}
#define DrawEffect_SpawnWithDescriptor DrawEffect_SpawnWithDescriptor_ByValue
#endif
void Object_RenderJObjTree(void *, int);

C_REGION_END
#pragma cplusplus on
#include "game/types/TornadoEffect.h"
/* The empty destructor shared by the game's vector classes (the linked copy
 * is Vec3c_Dtor). It belongs into TEVec3 itself; the other files that
 * read the header (clCGameKP.cpp, auto_ONKARTHIT_block.c, EnemyKartParts.h,
 * DemoKartScene.h) do not build to the target with it there yet. */
inline TEVec3::~TEVec3() {}
typedef struct TornadoEffect TornadoEffect;

#pragma cplusplus off
/* The C functions initialize local aggregates from their arguments
 * (`Vec pos = { x, y, z };`), which Metrowerks C accepts only with the GCC
 * extensions. */
#pragma gcc_extensions on

C_REGION_BEGIN
typedef union { float m[4][4]; float f[16]; } TEMtx;

/* Callers stand in front of their callees in this file. */
#ifdef __MWERKS__
void TornadoEffect_ApplyItemVisual_Primary(); /* TE_ReapplyCompact passes two arguments */
#else
void TornadoEffect_ApplyItemVisual_Primary(TornadoEffect *e, int item, int eq);
#endif
void TornadoEffect_TriggerField140(TornadoEffect *e);
void TornadoEffect_ApplyItemVisual_Compact(TornadoEffect *e, int item, int flag);
void TornadoEffect_ApplyItemVisual_Secondary(TornadoEffect *e, int item, int flag);
void TornadoEffect_SetField128AndMaybeClear134(TornadoEffect *e, int v, unsigned char reset);
void TornadoEffect_ComposeRenderMatrix(const TornadoEffect *e, const TEMtx *src, TEMtx *out);
void TornadoEffect_SetColorY(TornadoEffect *e, float y);
float TornadoEffect_GetField114(TornadoEffect *e);
void TornadoEffect_SetField114(TornadoEffect *e, float v);
void TornadoEffect_TriggerWheelScaleAnim(TornadoEffect *e, float v);
void TornadoEffect_SetColorRGBLerp(TornadoEffect *e, float r, float g, float b, unsigned char now);
void TornadoEffect_SpawnHitEffect(TornadoEffect *e, float x, float y, float z);
void TornadoEffect_SetMatrixRow0_5c(TornadoEffect *e, float x, float y, float z);
void TornadoEffect_SetFieldAc(TornadoEffect *e, float v);
void TornadoEffect_SetMatrix1c(TornadoEffect *e, const float *m);
void TireEffect_ResetSpin(TornadoEffect *e, float a, float b);
void TornadoEffect_SetScalePairB0BC(TornadoEffect *e, float a, float b);
void TornadoEffect_SetFlagC0(TornadoEffect *e);
void TornadoEffect_ClearFlagC0AndSetC4(TornadoEffect *e, float v);
void TornadoEffect_SetField11c(TornadoEffect *e, float v);
void TornadoEffect_SetFlagB4(TornadoEffect *e, unsigned char on);
void TornadoEffect_SetColorPairC8CC(TornadoEffect *e, unsigned int a, unsigned int b);
void KartBody_SetWarpTransitFlag(TornadoEffect *e, unsigned char on);
void TornadoEffect_TriggerFlagD2WithTimer(TornadoEffect *e);
void TornadoEffect_Tick(TornadoEffect *e);
void TornadoEffect_SubmitRender(TornadoEffect *self);
void TornadoEffect_RenderCallback(void *e);

extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *kart);
extern void Object_GetJObjPositionVec(void *obj, Vec *out);
extern void clDrawMan_AddSorted(void *mgr, void (*fn)(), void *obj,
                                float x, float y, float z, float bias);
extern unsigned int TornadoEffect_bss_806D10A8;
extern void *g_drawManager;
extern void DrawEffect_SetByte104(void *fx, int on);
extern void DrawEffect_SetFloat108Avg(void *fx, float l, float r);
extern void DrawEffect_SetFloat110(void *fx, float v);
extern void KartDriver_SetUniformScale_4Wheels(void *kart, float s);
extern void KartItem_BroadcastParamToCarAndISE(void *kart, int param);
extern float Object_GetJObjRotationY(void *obj);
extern void Object_SetColorAlphaOnly(void *obj, float a, int idx);
extern void Object_SetJObjRotationY(void *obj, float ry);

static inline unsigned char TE_StateHasFlag(ItemEffectBus *st, ItemEffectMask mask)
{
    ItemEffectMask f = st->mask;
    f |= st->snapshot;
    if ((f & mask) == 0) {
        return 0;
    }
    return 1;
}

static inline unsigned char TE_StateHasFlagLo(ItemEffectBus *st, ItemEffectMask mask)
{
    if ((st->mask & mask) == 0) {
        return 0;
    }
    return 1;
}

extern double cos(double x);
extern double sin(double x);

static inline void TE_MtxIdentity(TEMtx *a)
{
    int i;
    int j;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            a->m[i][j] = 0.0f;
        }
    }
    a->m[0][0] = a->m[1][1] = a->m[2][2] = a->m[3][3] = 1.0f;
}

static inline void TE_MtxMul(TEMtx *a, const TEMtx *b, float *t)
{
    const float *row;
    const float *column;
    float *output;
    const float *right = b->f;
    int n;
    int i;
    int j;
    n = 0;
    i = 0;
    row = a->f;
    output = t;
    for (; i < 4; i++) {
        column = right;

        for (j = 0; j < 4; j++, column++) {
            float value = row[0] * column[0];
            value += row[1] * column[4];
            value += row[2] * column[8];
            value += row[3] * column[12];
            output[n + j] = value;
        }
        row += 4;
        n += 4;
    }
    for (i = 0; i < 16; ++i) {
        a->f[i] = t[i];
    }
}

static inline void TE_MtxMulNested(TEMtx *a, const TEMtx *b, float *t)
{
    TE_MtxMul(a, b, t);
}


static inline void TE_SetVisualState(TornadoEffect *e, int r, int flag)
{
    if (r == 0) {
        return;
    }
    if ((unsigned char)flag == 1) {
        e->visualStateFrames = 0;
    }
    e->visualState = r;
    if (e->visualState == 6) {
        e->drawSpecialEffect = 1;
    }
}

static inline void TE_SetVisualState2(TornadoEffect *e, int r, int flag)
{
    if (r == 0) {
        return;
    }
    if ((unsigned char)flag == 1) {
        e->secondaryVisualStateFrames = 0;
    }
    e->secondaryVisualState = r;
}

/* ApplyItemVisual_Compact's steps, as inlined at the end of Primary (the
 * self-call there passes no eq). */
static inline void TE_ReapplyCompact(TornadoEffect *e, int item, int flag)
{
    int prev = e->primaryItem;
    int eq = item == prev;
    unsigned char same = eq != 0;
    int r;
    int r2;

    if (prev != -1) {
#ifdef __MWERKS__
        TornadoEffect_ApplyItemVisual_Primary(e, prev);
#else
        TornadoEffect_ApplyItemVisual_Primary(e, prev, 0); /* eq is never read */
#endif
    }
    e->primaryItem = item;
    r = 0;
    r2 = 0;
    switch (item) {
    case 0x19:
        if (!same) {
            e->scaleMode = 2;
            e->targetScale.x = 1.5f;
            e->targetScale.y = 1.5f;
            e->targetScale.z = 1.5f;
        }
        break;
    case 0x1B:
        r = 4;
        break;
    case 0x0E:
    case 0x10:
    case 0x15:
    case 0x16:
    case 0x1E:
    case 0x1F:
    case 0x20:
    case 0x24:
    case 0x28:
        r = 2;
        break;
    case 0x0C:
    case 0x0D:
    case 0x0F:
    case 0x11:
    case 0x13:
    case 0x14:
    case 0x18:
    case 0x25:
    case 0x26:
    case 0x27:
        r = 5;
        break;
    case 0x1D:
        r2 = 9;
        TornadoEffect_bss_806D10A8++;
        break;
    case 0x1C:
    case 0x21:
        r2 = 10;
        TornadoEffect_bss_806D10A8++;
        break;
    }
    if (r != 0) {
        TE_SetVisualState(e, r, flag);
    }
    if (r2 != 0) {
        TE_SetVisualState2(e, r2, flag);
    }
}

extern void Object_SetJObjPositionXYZ(void *obj, float x, float y, float z);
extern void Object_SetJObjScaleXYZ(void *obj, float x, float y, float z);
extern void *DrawEffect_SetU32CC(void *eff, int v); /* +0xCC: the owning driver */

/* 0x80058DDC size:0xC */
void TornadoEffect_TriggerField140(TornadoEffect *e) {
    e->shadowAreaFrames = 2;
}

#pragma use_lmw_stmw on
void TornadoEffect_ApplyItemVisual_Compact(TornadoEffect *e, int item, int flag)
{
    int prev = e->primaryItem;
    int eq = item == prev;
    unsigned char same = eq != 0;
    int r;
    int r2;

    if (prev != -1) {
        TornadoEffect_ApplyItemVisual_Primary(e, prev, eq);
    }
    e->primaryItem = item;
    r = 0;
    r2 = 0;
    switch (item) {
    case 0x19:
        if (!same) {
            e->scaleMode = 2;
            e->targetScale.x = 1.5f;
            e->targetScale.y = 1.5f;
            e->targetScale.z = 1.5f;
        }
        break;
    case 0x1B:
        r = 4;
        break;
    case 0x0E:
    case 0x10:
    case 0x15:
    case 0x16:
    case 0x1E:
    case 0x1F:
    case 0x20:
    case 0x24:
    case 0x28:
        r = 2;
        break;
    case 0x0C:
    case 0x0D:
    case 0x0F:
    case 0x11:
    case 0x13:
    case 0x14:
    case 0x18:
    case 0x25:
    case 0x26:
    case 0x27:
        r = 5;
        break;
    case 0x1D:
        r2 = 9;
        TornadoEffect_bss_806D10A8++;
        break;
    case 0x1C:
    case 0x21:
        r2 = 10;
        TornadoEffect_bss_806D10A8++;
        break;
    }
    if (r != 0) {
        TE_SetVisualState(e, r, flag);
    }
    if (r2 != 0) {
        TE_SetVisualState2(e, r2, flag);
    }
}
#pragma use_lmw_stmw reset

#pragma use_lmw_stmw on
void TornadoEffect_ApplyItemVisual_Secondary(TornadoEffect *e, int item, int flag)
{
    int prev = e->secondaryItem;
    int eq = item == prev;
    unsigned char same = eq != 0;
    int r;
    if (prev != -1) {
        TornadoEffect_ApplyItemVisual_Primary(e, prev, eq);
    }
    e->secondaryItem = item;
    r = 0;
    switch (item) {
    case 0x36:
    case 0x11E:
    case 0x11F:
    case 0x121:
        r = 6;
        break;
    case 0x120:
        break;
    }
    if (r == 0) {
        switch (item) {
        case 0x5C:
            if (e->mode == 0 && !same) {
                e->wheelScaleMode = 2;
                e->wheelScaleStep = 0.1f;
            }
            r = 6;
            break;
        case 0x5D:
            if (!same) {
                e->wheelScale = 1.2f;
            }
            r = 6;
            break;
        case 0x51:
        case 0x67:
        case 0x117:
        case 0x119:
        case 0x11D:
            r = 6;
            break;
        case 0x53:
            r = 5;
            break;
        case 0x2B:
        case 0x2D:
        case 0x36:
        case 0x46:
        case 0x47:
        case 0x4A:
        case 0x4B:
        case 0x5B:
            r = 6;
            break;
        case 0x8:
        case 0x116:
        case 0x118:
        case 0x11C:
            r = 1;
            break;
        case 0x92:
            if (!same) {
                e->scaleMode = 2;
                e->targetScale.x = 0.75f;
                e->targetScale.y = 0.75f;
                e->targetScale.z = 0.75f;
            }
            break;
        case 0x4F:
            Object_SetJObjPositionXYZ(e->model, e->modelMatrix[12], e->modelMatrix[13], e->modelMatrix[14]);
            if (e->tireEffectsEnabled == 1) {
                Object_SetColorAlphaOnly(e->model, 0.3f, 0);
            } else {
                Object_SetColorAlphaOnly(e->model, 0.7f, 0);
            }
            e->renderFrames = 0x3C;
            break;
        case 0x6B:
            if (!same) {
                e->scaleMode = 2;
                e->targetScale.x = 0.2f;
                e->targetScale.y = 0.2f;
                e->targetScale.z = 0.2f;
            }
            break;
        case 0x50:
            break;
        case 0x95:
            break;
        }
    }
    if (r != 0) {
        TE_SetVisualState(e, r, flag);
    } else if (!same) {
        e->itemCooldown = 0x1E;
    }
}
#pragma use_lmw_stmw reset

/* Undoes the visual state of an item; then re-applies whichever item is
 * still active. */
void TornadoEffect_ApplyItemVisual_Primary(TornadoEffect *e, int item, int eq)
{
    int r = 0;
    int r2 = 0;
    int prev;

    switch (item) {
    case 0x36:
    case 0x11E:
    case 0x11F:
    case 0x121:
        r = 6;
        break;
    case 0x120:
        break;
    }
    if (r == 0) {
        switch (item) {
        case 0x51:
        case 0x67:
        case 0x117:
        case 0x119:
        case 0x11D:
            r = 6;
            break;
        case 0x19:
        case 0x92:
            e->scaleMode = 2;
            e->targetScale.x = 1.0f;
            e->targetScale.y = 1.0f;
            e->targetScale.z = 1.0f;
            break;
        case 0x98:
            e->scaleMode = 3;
            e->targetScale.x = 1.0f;
            e->targetScale.y = 1.0f;
            e->targetScale.z = 1.0f;
            break;
        case 0x0E:
        case 0x10:
        case 0x15:
        case 0x16:
        case 0x1E:
        case 0x1F:
        case 0x20:
        case 0x24:
        case 0x28:
            r = 2;
            break;
        case 0x0C:
        case 0x0D:
        case 0x0F:
        case 0x11:
        case 0x13:
        case 0x14:
        case 0x18:
        case 0x25:
        case 0x26:
        case 0x27:
            r = 5;
            break;
        case 0x1B:
            r = 4;
            break;
        case 0x2B:
        case 0x2D:
        case 0x36:
        case 0x46:
        case 0x47:
        case 0x4A:
        case 0x4B:
        case 0x5B:
        case 0x5C:
        case 0x5D:
            r = 6;
            break;
        case 0x53:
            r = 5;
            break;
        case 0x08:
        case 0x116:
        case 0x118:
        case 0x11C:
            r = 1;
            break;
        case 0x1D:
            r2 = 9;
            break;
        case 0x1C:
        case 0x21:
            r2 = 10;
            break;
        case 0x6B:
            e->scaleMode = 2;
            e->targetScale.x = 1.0f;
            e->targetScale.y = 1.0f;
            e->targetScale.z = 1.0f;
            break;
        }
    }
    if (r != 0) {
        if (r == 6) {
            if (e->mode == 0) {
                e->wheelScaleMode = 0;
            }
            e->wheelScaleMode = 1;
            e->targetWheelScale = 1.0f;
            if (e->targetWheelScale > e->wheelScale) {
                e->wheelScaleStep = 0.1f;
            } else {
                e->wheelScaleStep = (-0.1f);
            }
            e->drawSpecialEffect = 0;
        }
        e->visualState = 0;
    }
    if (r2 != 0) {
        e->secondaryVisualState = 0;
    }
    if (item == e->primaryItem) {
        e->primaryItem = -1;
    } else {
        e->secondaryItem = -1;
    }
    prev = e->primaryItem;
    if (prev != -1) {
        TE_ReapplyCompact(e, prev, 1);
    } else if (e->secondaryItem != -1) {
        TornadoEffect_ApplyItemVisual_Secondary(e, e->secondaryItem, 1);
    }
}

/* 0x80058510 size:0x24 */
void TornadoEffect_SetField128AndMaybeClear134(TornadoEffect *e, int v, unsigned char reset) {
    if (v == 0) {
        return;
    }
    if (reset == 1) {
        e->secondaryVisualStateFrames = 0;
    }
    e->secondaryVisualState = v;
}

/* fakematch (hand): three things here are shaped for the register allocator
 * (docs/regalloc_patterns.md section 130).
 * - The body is an always-inline function, so `ap` and `rp` are compiler
 *   temporaries: only then does the row pointer of the matrix product merge
 *   with them (r30 and r19 are walked directly). natural: the body written
 *   straight into TornadoEffect_ComposeRenderMatrix with plain `&a` / `&r`.
 * - TE_MtxMulNested puts the second product one inline level deeper, which
 *   numbers its temporaries after those of the third product (rp in r19).
 *   natural: TE_MtxMul(rp, &a, t2).
 * - The kart position is read into a z/y/x struct through a pointer local, so
 *   the three floats stay on the stack at 0x10/0xC/0x8. natural: a Vec3 copy.
 * The raised inline limits are not put back: with -inline deferred the body is
 * inlined when the file has been read to its end, and limits popped behind
 * this function leave TE_Body out of line.
 * GC/2.6 gives the const effect parameter its own alias set, allowing the
 * three scale loads to run between the identity stores. */
#pragma inline_max_size(100000)
#pragma inline_max_total_size(100000)
#pragma always_inline on
static inline void TE_Body(const TornadoEffect *e, const TEMtx *src, TEMtx *out)
{
    float t2[16];
    float t3[16];
    TEMtx r;
    float t1[16];
    TEMtx a;
    TEMtx *rp;
    TEMtx *ap;
    ItemEffectBus *st;
    float ang;
    int k;

    TE_MtxIdentity(out);
    out->m[0][0] *= 1.2f * e->scale.x;
    out->m[1][1] *= 1.2f * e->scale.y;
    out->m[2][2] *= 1.2f * e->scale.z;
    TE_MtxMul(out, src, t1);

    ap = &a;
    st = e->driver->itemBus;
    TE_MtxIdentity(&a);
    ang = 0.017453292519943295 * Saturate_Double(e->lean, -10.0f, 10.0f);
    rp = &r;
    TE_MtxIdentity(&r);
    {
        float c = cos(ang);
        float s = sin(ang);
        r.m[0][0] = c;
        r.m[0][1] = s;
        r.m[1][1] = c;
        r.m[1][0] = -s;
    }
    TE_MtxMulNested(rp, &a, t2);

    a = r;
    TE_MtxMul(ap, out, t3);
    for (k = 0; k < 16; k++) {
        out->f[k] = ap->f[k];
    }

    if (TE_StateHasFlagLo(st, 0x10) == 1 || TE_StateHasFlagLo(st, 0x8) == 1) {
        float k = e->wheelScale;
        if (TE_StateHasFlagLo(e->driver->itemBus, 0x10) == 1) {
            k *= 1.0f + (1.0f - (float)__fabs((float)sin(e->spinAngle)));
        }
        out->m[3][1] += e->wheelHeight * (k - 1.0f);
    }
    {
        struct TEVec3r { float z, y, x; } p;
        struct TEVec3r *pp = &p;
        pp->x = st->position[0];
        pp->y = st->position[1];
        pp->z = st->position[2];
        out->m[3][0] += pp->x;
        out->m[3][1] += pp->y;
        out->m[3][2] += pp->z;
    }
}

#pragma use_lmw_stmw on
void TornadoEffect_ComposeRenderMatrix(const TornadoEffect *e, const TEMtx *src, TEMtx *out)
{
    TE_Body(e, src, out);
}
#pragma use_lmw_stmw reset

/* 0x80057A4C size:0x40 */
void TornadoEffect_SetColorRGBLerp(TornadoEffect *e, float r, float g, float b, unsigned char now) {
    if (now == 1) {
        e->scale.x = r;
        e->scale.y = g;
        e->scale.z = b;
        e->targetScale.x = r;
        e->targetScale.y = g;
        e->targetScale.z = b;
    } else {
        e->scaleMode = 3;
        e->targetScale.x = r;
        e->targetScale.y = g;
        e->targetScale.z = b;
    }
}

/* 0x80057A18 size:0x34 */
void TornadoEffect_TriggerWheelScaleAnim(TornadoEffect *e, float v) {
    e->wheelScaleMode = 1;
    e->targetWheelScale = v;
    if (e->targetWheelScale > e->wheelScale) {
        e->wheelScaleStep = 0.1f;
    } else {
        e->wheelScaleStep = (-0.1f);
    }
}

/* 0x80057A08 size:0x10 */
void TornadoEffect_SetField114(TornadoEffect *e, float v) {
    e->previousSpinAngle = e->spinAngle;
    e->spinAngle = v;
}

/* 0x80057A00 size:0x8 */
float TornadoEffect_GetField114(TornadoEffect *e) {
    return e->spinAngle;
}

/* 0x800579D8 size:0x28 */
void TornadoEffect_SetColorY(TornadoEffect *e, float y) {
    e->scaleMode = 1;
    e->targetScale.x = 1.0f;
    e->targetScale.y = y;
    e->targetScale.z = 1.0f;
    e->scale.x = 1.0f;
    e->scale.y = y;
    e->scale.z = 1.0f;
}

/* 0x80057960 size:0x78 */
void TornadoEffect_SpawnHitEffect(TornadoEffect *e, float x, float y, float z) {
    if (e->x14) {
        Vec pos = { x, y, z };
        DrawEffect_SpawnWithDescriptor(0, pos);
    }
}

/* 0x800578DC size:0x84: copies a 4x4 matrix to e+0x1C. The pointer-to-const
 * source gets its own alias set (GC/2.6), so each load runs one ahead of the
 * previous store. */
void TornadoEffect_SetMatrix1c(TornadoEffect *e, const float *m) {
    e->modelMatrix[0] = m[0];
    e->modelMatrix[1] = m[1];
    e->modelMatrix[2] = m[2];
    e->modelMatrix[3] = m[3];
    e->modelMatrix[4] = m[4];
    e->modelMatrix[5] = m[5];
    e->modelMatrix[6] = m[6];
    e->modelMatrix[7] = m[7];
    e->modelMatrix[8] = m[8];
    e->modelMatrix[9] = m[9];
    e->modelMatrix[10] = m[10];
    e->modelMatrix[11] = m[11];
    e->modelMatrix[12] = m[12];
    e->modelMatrix[13] = m[13];
    e->modelMatrix[14] = m[14];
    e->modelMatrix[15] = m[15];
}

/* 0x800578D4 size:0x8 */
void TornadoEffect_SetFieldAc(TornadoEffect *e, float v) {
    e->steer = v;
}

/* 0x800578C4 size:0x10 */
void TornadoEffect_SetMatrixRow0_5c(TornadoEffect *e, float x, float y, float z) {
    e->matrixRow.x = x;
    e->matrixRow.y = y;
    e->matrixRow.z = z;
}

/* 0x8005785C size:0x68 */
void TireEffect_ResetSpin(TornadoEffect *e, float a, float b) {
    e->initialTireStrength = Saturate_Double(a, 0.0f, 1.0f);
    e->tireRate = Saturate_Double(b, 0.0f, 1.0f);
    e->tireStrength = e->initialTireStrength;
}

/* 0x800577FC size:0x60 */
void TornadoEffect_SetScalePairB0BC(TornadoEffect *e, float a, float b) {
    e->initialTireStrength = Saturate_Double(a, 0.0f, 1.0f);
    e->tireRate = Saturate_Double(b, 0.0f, 1.0f);
}

/* 0x800577C8 size:0x34 */
void TornadoEffect_SetFlagC0(TornadoEffect *e) {
    e->suppressTireEffect = 1;
    DrawEffect_SetBytePairD4D5(e->effect, 0, 0);
}

/* 0x800577B0 size:0x18 */
void TornadoEffect_SetFlagB4(TornadoEffect *e, unsigned char on) {
    e->fullTireStrength = on;
    if (!on) {
        e->targetLean = 0.0f;
    }
}

/* 0x800577A8 size:0x8 */
void TornadoEffect_SetField11c(TornadoEffect *e, float v) {
    e->targetLean = v;
}

/* 0x8005778C size:0x1C */
void TornadoEffect_ClearFlagC0AndSetC4(TornadoEffect *e, float v) {
    if (e->suppressTireEffect == 1) {
        e->pendingTireStrength = v;
    }
    e->suppressTireEffect = 0;
}

/* 0x80057738 size:0x54 */
void TornadoEffect_SetColorPairC8CC(TornadoEffect *e, unsigned int a, unsigned int b) {
    e->leftTerrainType = Terrain_FlagsToTypeId(Terrain_ApplyCup2FlagPatch(a));
    e->rightTerrainType = Terrain_FlagsToTypeId(Terrain_ApplyCup2FlagPatch(b));
}

/* 0x8005771C size:0x1C */
void KartBody_SetWarpTransitFlag(TornadoEffect *e, unsigned char on) {
    e->warpTransit = on;
    if (e->warpTransit == 1) {
        e->warpFrames = -1;
    }
}

/* 0x800576D8 size:0x44 */
void TornadoEffect_TriggerFlagD2WithTimer(TornadoEffect *e) {
    DrawEffect_SetByte10C(e->effect, 0);
    e->warpTransit = 1;
    e->warpFrames = 15;
}

void TornadoEffect_Tick(TornadoEffect *e)
{
    float old;
    ItemEffectBus *st;
    float l;
    float r;

    st = e->driver->itemBus;
    if (e->shadowAreaFrames > 0) {
        e->shadowAreaFrames--;
    }
    if (TE_StateHasFlag(st, 0x0800000000000000ULL) == 1) {
        KartItem_BroadcastParamToCarAndISE(e->driver, st->field4C);
    } else {
        KartItem_BroadcastParamToCarAndISE(e->driver, -1);
    }
    if (e->itemCooldown > 0) {
        e->itemCooldown--;
    }
    if (e->visualState != 0) {
        e->visualStateFrames++;
    }
    if (e->secondaryVisualState != 0) {
        e->secondaryVisualStateFrames++;
    }
    if (e->renderFrames > 0) {
        e->renderFrames--;
        Object_SetJObjRotationY(e->model, Object_GetJObjRotationY(e->model) - 3.0f);
        Object_SetColorAlphaOnly(e->model, Saturate_Double(2.0f * ((float)e->renderFrames / 60.0f), 0.0f,
                                                 e->tireEffectsEnabled == 1 ? 0.3f : 0.7f), 0);
    }

    old = e->wheelScale;
    switch (e->wheelScaleMode) {
    case 0:
        if (old > 1.0f) {
            e->wheelScale = old - 0.1f;
            if (e->wheelScale < 1.0f) {
                e->wheelScale = 1.0f;
            }
        } else {
            { float step = 0.1f; e->wheelScale = old + step; }
            if (e->wheelScale > 1.0f) {
                e->wheelScale = 1.0f;
            }
        }
        break;
    case 1:
        if (old > e->targetWheelScale) {
            e->wheelScale = old - 0.1f;
            if (e->wheelScale < e->targetWheelScale) {
                e->wheelScale = e->targetWheelScale;
            }
        } else {
            { float step = 0.1f; e->wheelScale = old + step; }
            if (e->wheelScale > e->targetWheelScale) {
                e->wheelScale = e->targetWheelScale;
            }
        }
        break;
    case 2: {
        float d = e->wheelScaleStep;
        float v = old + d;
        if (v > 1.25f || v < 0.75f) {
            e->wheelScaleStep = -d;
        }
        e->wheelScale = Saturate_Double(v, 0.75f, 1.25f);
        break;
    }
    }
    if (e->wheelScale > old) {
        if (e->scaleChange <= 0) {
            e->scaleChange = 1;
            e->wheelScaleChange = 1;
        }
    } else if (e->wheelScale < old) {
        if (e->scaleChange >= 0) {
            e->scaleChange = -1;
            e->wheelScaleChange = -1;
        }
    } else {
        e->scaleChange = 0;
        e->wheelScaleChange = 0;
    }
    KartDriver_SetUniformScale_4Wheels(e->driver, e->wheelScale);

    {
        float inc;
        float max;
        if (e->tireRate < 0.7f) {
            inc = 0.1f;
        } else {
            inc = (-0.1f);
        }
        max = 0.49f;
        if (e->fullTireStrength == 1) {
            max = 1.0f;
        }
        e->tireStrength = Saturate_Double(e->tireStrength + inc, 0.0f, max);
    }
    {
        float steer = e->steer;
        float a;
        l = e->tireStrength;
        r = l;
        { double d = __fabs(steer); a = d; }
        if (a > 0.2f) {
            float k = 0.5f * (1.0f - a) + 0.5f;
            if (steer < 0.0f) {
                l = l * k;
            } else {
                r = l * k;
            }
        }
    }
    if (e->tireEffectsEnabled == 0 || e->suppressTireEffect == 1 || e->warpTransit == 1) {
        l = 0.0f;
        r = l;
    }
    DrawEffect_SetFloat108Avg(e->effect, l, r);

    if (e->warpTransit == 1) {
        DrawEffect_SetByte10C(e->effect, 1);
        if (e->warpFrames > 0) {
            e->warpFrames--;
            if (e->warpFrames == 0) {
                DrawEffect_SetByte10C(e->effect, 0);
                e->warpTransit = 0;
            }
        }
    } else {
        DrawEffect_SetByte10C(e->effect, 0);
        e->warpFrames = 0;
    }

    if (e->suppressTireEffect == 1) {
        DrawEffect_SetBytePairD4D5(e->effect, 0, 0);
    } else {
        if (e->tireEffectsEnabled == 1) {
            DrawEffect_SetBytePairD4D5(e->effect, e->leftTerrainType, e->rightTerrainType);
        } else {
            DrawEffect_SetBytePairD4D5(e->effect, 0, 0);
        }
        if (e->pendingTireStrength > 0.0f && e->tireEffectsEnabled == 1) {
            DrawEffect_SetFloat110(e->effect, e->pendingTireStrength);
        }
        e->pendingTireStrength = 0.0f;
    }

    {
        float add = 0.0f;
        st = e->driver->itemBus;
        if (TE_StateHasFlagLo(st, 0x20) == 1) {
            if (st->actionMode == 1) {
                add = (-10.0f);
            } else {
                add = 10.0f;
            }
        }
        e->lean = e->lean + Saturate_Double(e->targetLean + add - e->lean, (-1.5f), 1.5f);
        st->timer48 = 0.017453292519943295 * e->lean;
    }
    if (e->drawSpecialEffect == 1) {
        DrawEffect_SetByte104(e->effect, 1);
    } else {
        DrawEffect_SetByte104(e->effect, 0);
    }

    if (e->scaleMode == 0) {
        return;
    }
    switch (e->scaleMode) {
    case 1:
        e->scale.y += 0.016666668f;
        if (e->scale.y > 1.0f) {
            e->scale.y = 1.0f;
            e->scaleMode = 0;
        }
        break;
    case 2: {
        float t = e->targetScale.y;
        float c = e->scale.y;
        if (c < t) {
            c += 0.026f;
            if (c > t) {
                e->scaleMode = 0;
                c = t;
            }
        } else if (c > t) {
            c -= 0.028f;
            if (c < t) {
                e->scaleMode = 0;
                c = t;
            }
        }
        e->scale.x = c;
        e->scale.y = c;
        e->scale.z = c;
        break;
    }
    case 3: {
        float *tgt[3] = { &e->targetScale.x, &e->targetScale.y, &e->targetScale.z };
        float *cur[3] = { &e->scale.x, &e->scale.y, &e->scale.z };
        int done;
        int i;
        float **tp;
        float **cp;
        done = 0;
        tp = tgt;
        cp = cur;
        for (i = 0; i < 3; i++) {
            float t = **tp;
            float c = **cp;
            if (c < t) {
                c += 0.1f;
                if (c > t) {
                    c = t;
                    done++;
                }
            } else if (c > t) {
                c -= 0.1f;
                if (c < t) {
                    c = t;
                    done++;
                }
            }
            **cp = c;
            tp++;
            cp++;
        }
        if (done >= 3) {
            e->scaleMode = 0;
        }
        break;
    }
    }
}

/* TornadoEffect_SubmitRender @ 0x80056F40: queue TornadoEffect_RenderCallback
 * at the effect's joint position unless the kart is in the final-lap coin jump. */
void TornadoEffect_SubmitRender(TornadoEffect *self) {
    Vec pos;

    if (FinalLapCoinJump_CheckActiveForObject(self->driver) == 0 &&
        self->renderFrames > 0) {
        Object_GetJObjPositionVec(self->model, &pos);
        clDrawMan_AddSorted(g_drawManager == 0 ? 0 : g_drawManager,
                            (void (*)())TornadoEffect_RenderCallback, self->model,
                            pos.x, pos.y, pos.z, 30.0f);
    }
}

/* 0x80056F1C size:0x24 */
void TornadoEffect_RenderCallback(void *e) {
    Object_RenderJObjTree(e, 7);
}
C_REGION_END
#pragma cplusplus on

extern "C" void TornadoEffect_InitDetails(TornadoEffect *self, KartDriver *arg, float x, float y, float z);

#pragma exceptions on
/* TornadoEffect_Ctor @ 0x80056EC0 (size 0x5C). The three TEVec3 members have
 * an empty destructor (the shared Vec3c_Dtor), which gives the exception
 * table its destroy-member actions. */
TornadoEffect::TornadoEffect(unsigned char a, KartDriver *b, float x, float y, int c, unsigned char d, float z)
{
    mode = a;
    characterId = c;
    tireEffectsEnabled = d;
    driver = b;
    effect = 0;
    x14 = 0;
    wheelHeight = 1.0296825f;
    model = 0;
    TornadoEffect_InitDetails(this, b, x, y, z);
}

/* TornadoEffect_InitDetails @ 0x80056CB0 (size 0x210). The spawn position
 * comes in f1..f3, passed straight through from the constructor. */
extern "C" void TornadoEffect_InitDetails(TornadoEffect *self, KartDriver *arg, float x, float y, float z)
{
    Vec pos = { x, y, z };
    self->effect = DrawEffect_SpawnWithDescriptor(1, pos);
    DrawEffect_SetU32CC(self->effect, (int)arg);
    self->matrixRow.x = 0.0f;
    self->matrixRow.y = 0.0f;
    self->matrixRow.z = 0.0f;
    self->localMatrix[0] = 0.0f;
    self->localMatrix[1] = 0.0f;
    self->localMatrix[2] = 0.0f;
    self->localMatrix[3] = 0.0f;
    self->localMatrix[4] = 0.0f;
    self->localMatrix[5] = 0.0f;
    self->localMatrix[6] = 0.0f;
    self->localMatrix[7] = 0.0f;
    self->localMatrix[8] = 0.0f;
    self->localMatrix[9] = 0.0f;
    self->localMatrix[10] = 0.0f;
    self->localMatrix[11] = 0.0f;
    self->localMatrix[12] = 0.0f;
    self->localMatrix[13] = 0.0f;
    self->localMatrix[14] = 0.0f;
    self->localMatrix[15] = 0.0f;
    self->localMatrix[15] = 1.0f;
    self->localMatrix[10] = 1.0f;
    self->localMatrix[5] = 1.0f;
    self->localMatrix[0] = 1.0f;
    self->steer = 0.0f;
    self->initialTireStrength = 0.0f;
    self->fullTireStrength = 0;
    self->tireStrength = 0.0f;
    self->tireRate = 0.0f;
    self->suppressTireEffect = 0;
    self->pendingTireStrength = 0.0f;
    self->leftTerrainType = 0;
    self->rightTerrainType = 0;
    self->flagD0 = 0;
    self->flagD1 = 0;
    self->warpTransit = 0;
    self->warpFrames = 0;
    self->scaleMode = 0;
    self->scale.x = 1.0f;
    self->scale.y = 1.0f;
    self->scale.z = 1.0f;
    self->targetScale.x = 1.0f;
    self->targetScale.y = 1.0f;
    self->targetScale.z = 1.0f;
    self->flagF8 = 0;
    self->valueFC = 0.0f;
    self->wheelScaleMode = 0;
    self->wheelScale = 1.0f;
    self->wheelScaleStep = 0.1f;
    self->previousSpinAngle = 0.0f;
    self->spinAngle = 0.0f;
    self->renderFrames = -1;
    self->targetLean = 0.0f;
    self->lean = 0.0f;
    self->visualState = 0;
    self->secondaryVisualState = 0;
    self->drawSpecialEffect = 0;
    self->visualStateFrames = 0;
    self->secondaryVisualStateFrames = 0;
    self->itemCooldown = 0;
    self->shadowAreaFrames = 0;
    self->scaleChange = 0;
    self->wheelScaleChange = 0;
    self->primaryItem = -1;
    self->secondaryItem = -1;
    self->model = new clNormal3D("tornado.dat", 1);
    if (self->tireEffectsEnabled == 1) {
        Object_SetColorAlphaOnly(self->model, 0.3f, 0);
    } else {
        Object_SetColorAlphaOnly(self->model, 0.7f, 0);
    }
    Object_SetJObjScaleXYZ(self->model, 1.0f, 3.0f, 1.0f);
}
#pragma exceptions reset
#pragma cplusplus reset

/* .sbss 0x806D10A8..0x806D10B0, last definition first (C unit). The draw
 * manager pointer stands in this file's data, 4 bytes behind the counter. */
void *g_drawManager;
unsigned int TornadoEffect_bss_806D10A8;
