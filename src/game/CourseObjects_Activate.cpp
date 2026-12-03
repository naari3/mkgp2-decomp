/*
 * 0x80138CE4..0x80139898: course object activation and the per-frame update/draw.
 *
 * Split from CourseObjects_801375D8.cpp: the target has two separate 0.0f pool
 * entries (lbl_806D73E0 used only before 0x80138CE4, lbl_806D73E8 only from here
 * on), and MWCC pools every 0.0f literal of one TU into a single constant, so
 * this was an original TU boundary.
 */

#include "game/types/Vec3f.h"
#include "game/types/HSD_JObj.h"
#include "game/types/clNormal3D.h"
#include "game/types/Coin.h"


extern "C" {
extern Coin *g_coinRows;
extern int g_coinRowCount;
extern const float lbl_806D73E8;
extern const float lbl_806D73EC;
extern clNormal3D *g_itemCoinModel;
extern clNormal3D *g_marioCoinModel;
extern clNormal3D *g_coinSparkleModel;
extern const float lbl_806D7404;

HSD_DObj *HSD_JObjGetDObj(HSD_JObj *jobj);
HSD_JObj *Archive_GetRootJObj(void *model);
HSD_JObj *LinkedNode_GetField10_OrFallback(void *model, int idx);
void Mtx4x4_TransposeTo4x3(const void *src, void *dst);
void Object_SetColorAlphaOnly(void *model, float alpha, int idx);
void PSVECAdd(const Vec *a, const Vec *b, Vec *ab);
double cos(double);
double sin(double);
unsigned char Cull_SphereVisibleEx(const Vec *p, Vec *out, float r);
void CourseObjects_Activate(void);
void CoinRows_CollectAll(void);
void CoinRows_Draw(void);
void CoinRows_DrawTimed(void);
}

#include "game/types/ScopedTimer.h"

#include "game/types/GXChannel.h"

extern "C" int GXChannel_PushTransform(GXChannel *ch, float (*m)[4]);

static inline HSD_JObj *JObjNext(HSD_JObj *j)
{
    return j == 0 ? 0 : j->next;
}

/* 4x4 matrix helpers, compiled as C. */
#pragma cplusplus off
#include "game/types/c_region.h"
C_REGION_BEGIN

#include "game/types/Matrix44.h"

static inline void Mtx44Identity(struct Matrix44 *m)
{
    int i;
    for (i = 0; i < 16; ++i) m->v[i] = 0.0f;
    m->v[0] = m->v[5] = m->v[10] = m->v[15] = lbl_806D73EC;
}

static inline void Mtx44Concat(struct Matrix44 *out, const struct Matrix44 *a, const struct Matrix44 *b)
{
    float tmp[16];
    float *m;
    int k, i, j;
    if (out == a || out == b) m = tmp;
    else m = out->v;
    k = 0;
    for (i = 0; i < 4; ++i) {
        for (j = 0; j < 4; ++j) {
            float sum = a->v[k] * b->v[j];
            sum += a->v[k + 1] * b->v[4 + j];
            sum += a->v[k + 2] * b->v[8 + j];
            sum += a->v[k + 3] * b->v[12 + j];
            m[k + j] = sum;
        }
        k += 4;
    }
    if (out == a || out == b) {
        for (i = 0; i < 16; ++i) out->v[i] = tmp[i];
    }
}

static inline float Cosine(float angle) { return (float)cos(angle); }
static inline float Sine(float angle) { return (float)sin(angle); }

static inline void Mtx44RotateY(struct Matrix44 *out, const struct Matrix44 *in, float angle)
{
    struct Matrix44 rot;
    float c, s;
    Mtx44Identity(&rot);
    c = Cosine(angle);
    s = Sine(angle);
    rot.v[0] = c; rot.v[8] = s; rot.v[10] = c; rot.v[2] = -s;
    Mtx44Concat(&rot, &rot, in);
    *out = rot;
}

static inline void Mtx44SetTranslation(struct Matrix44 *m, float x, float y, float z)
{
    m->v[12] = x; m->v[13] = y; m->v[14] = z;
}

C_REGION_END
#pragma cplusplus reset

extern "C" void CourseObjects_Activate(void)
{
    for (Coin *o = g_coinRows; o < g_coinRows + g_coinRowCount; o++) {
        if (o->state == 0) {
            o->state = 1;
            o->scale = lbl_806D73E8;
            o->timer = lbl_806D73E8;
            o->cur.x = o->pos.x;
            o->cur.y = o->pos.y;
            o->cur.z = o->pos.z;
            o->spin = lbl_806D73E8;
        }
    }
}

extern "C" void CoinRows_CollectAll(void)
{
    for (Coin *o = g_coinRows; o < g_coinRows + g_coinRowCount; o++) {
        if (o->state == 0 || o->state == 1) {
            o->state = 2;
            o->scale = lbl_806D73EC;
            o->timer = lbl_806D73E8;
            o->cur.x = o->pos.x;
            o->cur.y = o->pos.y;
            o->cur.z = o->pos.z;
            o->spin = lbl_806D73E8;
        }
    }
}

extern "C" void CoinRows_Draw(void)
{
    Coin *o;
    int i;

    if (g_coinRowCount == 0) {
        return;
    }
    for (o = g_coinRows; o < g_coinRows + g_coinRowCount; o++) {
        Vec v;
        o->visible = 0;
        if (o->state == 0 || o->state == 4) {
            continue;
        }
        if (o->scale <= lbl_806D73E8) {
            continue;
        }
        if (!Cull_SphereVisibleEx(&o->cur, &v, 24.0f)) {
            continue;
        }
        if (v.z > -2000.0f) {
            Matrix44 m;
            o->visible = 1;
            Mtx44Identity(&m);
            Mtx44RotateY(&m, &m, o->spin);
            Mtx44SetTranslation(&m, o->cur.x, o->cur.y, o->cur.z);
            Mtx4x4_TransposeTo4x3(&m, o->mtx);
        }
    }
    {
        GXChannel ch(LinkedNode_GetField10_OrFallback(g_itemCoinModel, 0),
            HSD_JObjGetDObj(LinkedNode_GetField10_OrFallback(g_itemCoinModel, 0)), 0x40000000, 1);
        for (o = g_coinRows; o < g_coinRows + g_coinRowCount; o++) {
            if (o->visible && o->mode == 1) {
                Object_SetColorAlphaOnly(g_itemCoinModel, o->scale, 0);
                GXChannel_PushTransform(&ch, o->mtx);
            }
        }
    }
    {
        GXChannel ch(LinkedNode_GetField10_OrFallback(g_marioCoinModel, 0),
            HSD_JObjGetDObj(LinkedNode_GetField10_OrFallback(g_marioCoinModel, 0)), 0x40000000, 1);
        for (o = g_coinRows; o < g_coinRows + g_coinRowCount; o++) {
            if (o->visible && o->mode == 2) {
                Object_SetColorAlphaOnly(g_marioCoinModel, o->scale, 0);
                GXChannel_PushTransform(&ch, o->mtx);
            }
        }
    }
    {
        HSD_JObj *jobj = JObjNext(LinkedNode_GetField10_OrFallback(g_marioCoinModel, 0));
        GXChannel ch(jobj, HSD_JObjGetDObj(JObjNext(LinkedNode_GetField10_OrFallback(g_marioCoinModel, 0))), 0x40000000, 1);
        for (o = g_coinRows; o < g_coinRows + g_coinRowCount; o++) {
            if (o->visible && o->mode == 2) {
                Object_SetColorAlphaOnly(g_marioCoinModel, o->scale, 0);
                GXChannel_PushTransform(&ch, o->mtx);
            }
        }
    }
    {
        GXChannel ch(Archive_GetRootJObj(g_coinSparkleModel), HSD_JObjGetDObj(Archive_GetRootJObj(g_coinSparkleModel)), 0x40000000, 1);
        for (o = g_coinRows; o < g_coinRows + g_coinRowCount; o++) {
            if (o->visible == 1 && o->state == 3) {
                for (i = 0; i < 5; i++) {
                    CoinSpark *t = &o->sparks[i];
                    if (t->life >= 0.0f) {
                        Vec pos;
                        Matrix44 m;
                        Matrix44 sc;
                        float mtx[3][4];
                        float f = t->life / 10.0f;
                        PSVECAdd(&o->cur, &t->offset, &pos);
                        float scale = 1.5f - 0.8f * f;
                        float fade = lbl_806D73EC - f;
                        float alpha = fade * o->scale;
                        Mtx44Identity(&sc);
                        sc.v[0] = scale;
                        sc.v[5] = scale;
                        sc.v[10] = scale;
                        Mtx44Identity(&m);
                        Mtx44Concat(&m, &m, &sc);
                        Mtx44SetTranslation(&m, pos.x, pos.y, pos.z);
                        Mtx4x4_TransposeTo4x3(&m, mtx);
                        Object_SetColorAlphaOnly(g_coinSparkleModel, alpha, 0);
                        GXChannel_PushTransform(&ch, mtx);
                    }
                }
            }
        }
    }
}

extern "C" void CoinRows_DrawTimed(void)
{
    ScopedTimer t(0x25);
    CoinRows_Draw();
}
