#pragma cplusplus on
#pragma push
#pragma use_lmw_stmw on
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
#pragma pop
#pragma cplusplus reset
#ifdef __MWERKS__
#pragma cplusplus reset
#endif

/* CoinSystem_UpdateAll (0x80139898): per-frame update of the course coins.
 * First every kart in a valid slot picks up the idle coins (state 2) it is
 * close enough to; then each coin runs its state machine:
 *   0 respawn wait, 1 rise, 2 idle spin, 3 collected (sparkle + count),
 *   4 gone, 5/8 drop delay, 6/9 drop flight, 7/10 homing to the kart. */

#include "game/types/Vec.h"

typedef float Mtx[3][4];

#include "game/types/RoundResult.h"

extern Coin *g_coinRows;
extern int g_coinRowCount;
extern int g_coinSparkDelay;
extern int g_coinSparkAngleIdx;
extern int g_coinSparkYIdx;
extern unsigned char lbl_806D1548[8];
extern unsigned char g_raceEnded;
extern int g_coinsCollectedBySlot[];
extern float g_randTable64[64];
extern float g_randTable48[48];

extern CoinKart *GetKartSlotKartVariant(int slot);
extern float *KartDriver_GetKartRootMtx(CoinKart *kart);
extern Vec *KartMovement_GetVelocityPtr(CoinKart *kart);
extern float KartMovement_GetVelocityMagnitude(CoinKart *kart);
extern float LUT_Sin12Bit(float deg);
extern float LUT_CosineDeg(float deg);
extern void VoiceSystem_CountCoinStreak(void);
extern unsigned char SoundMgr_IsActive(int se);
extern void SoundMgr_Stop(int se);
extern void SoundMgr_PlaySE(int se);
extern void *GetCourseScene3D(void);
extern void CObj_LoadProjMatrix(void *scene, Vec *v);
extern void CObj_ApplyScissor(void *scene, Vec *v);
extern void Vec3_Subtract(Vec *a, Vec *b, Vec *dst);
extern void Vec3_Normalize(Vec *src, Vec *dst);
extern void PSMTXRotRad(Mtx m, char axis, float rad);
extern void PSMTXMultVec(Mtx m, Vec *src, Vec *dst);
extern void PSVECScale(Vec *src, Vec *dst, float scale);
extern void PSVECAdd(const Vec *a, const Vec *b, Vec *dst);
extern float PSVECSquareMag(Vec *v);

#define COIN_HOMING_BIT 0x400000000000ULL

/* The getter keeps the flags pointer a late temp, so the sparkle pointer in
 * case 3 reuses its saved register. */
static inline CoinFlags *CoinKart_GetFlags(CoinKart *kart)
{
    return kart->flags;
}

void CoinSystem_UpdateAll(void)
{
    float s;
    Vec d0;
    float range;
    Vec d7;
    Vec dir;
    CoinFlags *flags;
    Vec eye;
    Vec at;
    int i;
    Coin *c;
    Vec d10;
    float k;
    CoinKart *kart;
    /* a and b are reused across the loops and switch cases (range, phase,
     * homing target x/y); the saved FPRs only match with this sharing. */
    float a;
    float b;
    Mtx m;
    Coin *p;

    if (g_coinRowCount == 0) {
        return;
    }

    for (i = 0; i < 8; i++) {
        kart = GetKartSlotKartVariant(i);
        if (kart == 0 || kart->slot < 0 || kart->slot > 3) {
            continue;
        }
        for (p = g_coinRows; p < g_coinRows + g_coinRowCount; p++) {
            if (kart->coins >= 99) {
                break;
            }
            if (p->state != 2) {
                continue;
            }
            d0.x = KartDriver_GetKartRootMtx(kart)[3] - p->cur.x;
            d0.y = KartDriver_GetKartRootMtx(kart)[7] - p->cur.y;
            d0.z = KartDriver_GetKartRootMtx(kart)[11] - p->cur.z;
            a = 576.0f;
            flags = CoinKart_GetFlags(kart);
            if (flags->bits & COIN_HOMING_BIT) {
                a = 57600.0f;
            }
            if (PSVECSquareMag(&d0) < a) {
                p->state = 3;
                if (flags->bits & COIN_HOMING_BIT) {
                    p->state = 7;
                }
                p->owner = kart;
                p->count = -1;
                p->timer = 0.0f;
                p->scale = 0.0f;
            }
        }
    }

    if (g_coinSparkDelay != 0) {
        g_coinSparkDelay--;
    }

    for (c = g_coinRows; c < g_coinRows + g_coinRowCount; c++) {
        switch (c->state) {
        case 0:
            if (c->timer > 0.0f) {
                c->timer -= 1.0f;
            } else if (g_coinSparkDelay == 0) {
                c->state = 1;
                c->timer = 0.0f;
                c->cur.x = c->pos.x;
                c->cur.y = c->pos.y;
                c->cur.z = c->pos.z;
                c->spin = 0.0f;
                c->scale = 0.0f;
                g_coinSparkDelay = 5;
            }
            break;
        case 1:
            a = c->timer / 30.0f;
            c->cur.x = c->pos.x;
            c->cur.y = 5.0f * a + c->pos.y;
            c->cur.z = c->pos.z;
            c->scale = a;
            if ((c->timer += 1.0f) >= 30.0f) {
                c->state = 2;
                c->timer = 0.0f;
                c->scale = 1.0f;
            }
            break;
        case 2:
            b = c->timer / 240.0f;
            c->spin += 0.2f * LUT_Sin12Bit(360.0f * b);
            if (c->spin < 6.283184f) {
                c->spin += 6.283184f;
            }
            if (c->spin >= 6.283184f) {
                c->spin -= 6.283184f;
            }
            c->cur.y = 5.0f * LUT_Sin12Bit(720.0f * b) + (5.5f + c->pos.y);
            if ((c->timer += 1.0f) >= 240.0f) {
                c->timer = 0.0f;
            }
            break;
        case 3:
            if (0.0f == c->timer) {
                if (c->mode == 2) {
                    g_coinsCollectedBySlot[c->owner->slot]++;
                    if (c->owner->human == 1 && !g_raceEnded) {
                        RoundResult_GetInstance()->coins++;
                    }
                }
                c->count = c->owner->coins;
                c->owner->coins++;
                VoiceSystem_CountCoinStreak();
                if (lbl_806D1548[0] == 1) {
                    lbl_806D1548[0] = 0;
                    c->mode = 2;
                }
                if (c->owner->human == 1) {
                    if (c->mode == 2) {
                        if (SoundMgr_IsActive(0x71) == 1) {
                            SoundMgr_Stop(0x71);
                        }
                        SoundMgr_PlaySE(0x71);
                    } else {
                        if (SoundMgr_IsActive(0xAB) == 1) {
                            SoundMgr_Stop(0xAB);
                        }
                        SoundMgr_PlaySE(0xAB);
                    }
                }
            }
            b = c->timer / 20.0f;
            c->cur.x = KartDriver_GetKartRootMtx(c->owner)[3];
            c->cur.y = 20.0f * b + (10.0f + KartDriver_GetKartRootMtx(c->owner)[7]);
            c->cur.z = KartDriver_GetKartRootMtx(c->owner)[11];
            c->scale = 1.0f - b;
            for (i = 0; i < 5; i++) {
                if (c->sparks[i].life >= 0.0f) {
                    c->sparks[i].offset.y -= 2.0f;
                    if ((c->sparks[i].life += 1.0f) > 10.0f) {
                        c->sparks[i].life = -1.0f;
                    }
                }
            }
            if (((int)c->timer & 3) == 0) {
                for (i = 0; i < 5; i++) {
                    if (c->sparks[i].life < 0.0f) {
                        c->sparks[i].life = 0.0f;
                        c->sparks[i].offset.x = 5.0f * LUT_Sin12Bit(360.0f * g_randTable64[g_coinSparkAngleIdx]);
                        c->sparks[i].offset.y = 10.0f * g_randTable48[g_coinSparkYIdx];
                        c->sparks[i].offset.z = 5.0f * LUT_CosineDeg(360.0f * g_randTable64[g_coinSparkAngleIdx]);
                        if (++g_coinSparkAngleIdx >= 64) {
                            g_coinSparkAngleIdx = 0;
                        }
                        if (++g_coinSparkYIdx >= 48) {
                            g_coinSparkYIdx = 0;
                        }
                        break;
                    }
                }
            }
            if ((c->timer += 1.0f) >= 20.0f) {
                c->state = 4;
                c->timer = 0.0f;
                c->scale = 0.0f;
            }
            break;
        case 7:
            {
            float tz;
            if (0.0f == c->timer) {
                c->scale = 1.0f;
                c->timer = 0.1f;
                c->rot = 0.0f;
            }
            c->spin += 0.26179934f;
            if (c->spin < 6.283184f) {
                c->spin += 6.283184f;
            }
            if (c->spin >= 6.283184f) {
                c->spin -= 6.283184f;
            }
            a = KartDriver_GetKartRootMtx(c->owner)[3] + 60.0f * KartMovement_GetVelocityPtr(c->owner)->x;
            b = KartDriver_GetKartRootMtx(c->owner)[7] + 60.0f * KartMovement_GetVelocityPtr(c->owner)->y;
            tz = KartDriver_GetKartRootMtx(c->owner)[11] + 60.0f * KartMovement_GetVelocityPtr(c->owner)->z;
            k = 1.0f - c->timer / 60.0f;
            c->cur.x = a - k * (a - c->cur.x);
            c->cur.y = b - k * (b - c->cur.y);
            c->cur.z = tz - k * (tz - c->cur.z);
            d7.x = KartDriver_GetKartRootMtx(c->owner)[3] - c->cur.x;
            d7.y = KartDriver_GetKartRootMtx(c->owner)[7] - c->cur.y;
            d7.z = KartDriver_GetKartRootMtx(c->owner)[11] - c->cur.z;
            range = PSVECSquareMag(&d7);
            c->timer += 1.2f - k;
            if (c->timer < 30.0f) {
                c->cur.y += 1.5f;
            }
            c->scale -= 0.012f;
            if (range < 576.0f) {
                c->state = 3;
                c->timer = 0.0f;
                c->scale = 1.0f;
                c->rot = 0.0f;
            }
            }
            break;
        case 5:
        case 8:
            if (c->timer > 0.0f) {
                c->timer -= 1.0f;
            } else {
                c->timer = 0.0f;
                c->rot = 1.570796f * g_randTable48[g_coinSparkYIdx] - 0.785398f;
                c->scale = 0.0f;
                c->state = (c->state == 8) ? 9 : 6;
                if (++g_coinSparkYIdx >= 48) {
                    g_coinSparkYIdx = 0;
                }
            }
            break;
        case 6:
        case 9:
            {
            float t;
            t = c->timer / 20.0f;
            c->cur.x = KartDriver_GetKartRootMtx(c->owner)[3];
            c->cur.y = KartDriver_GetKartRootMtx(c->owner)[7];
            c->cur.z = KartDriver_GetKartRootMtx(c->owner)[11];
            if (GetCourseScene3D() != 0) {
                CObj_LoadProjMatrix(GetCourseScene3D(), &eye);
                CObj_ApplyScissor(GetCourseScene3D(), &at);
                Vec3_Subtract(&eye, &at, &dir);
                Vec3_Normalize(&dir, &dir);
            } else {
                dir.x = KartDriver_GetKartRootMtx(c->owner)[2];
                dir.y = KartDriver_GetKartRootMtx(c->owner)[6];
                dir.z = KartDriver_GetKartRootMtx(c->owner)[10];
            }
            PSMTXRotRad(m, 'Y', 3.141592f + c->rot);
            PSMTXMultVec(m, &dir, &dir);
            PSVECScale(&dir, &dir, t * (50.0f * KartMovement_GetVelocityMagnitude(c->owner)));
            PSVECAdd(&c->cur, &dir, &c->cur);
            s = LUT_Sin12Bit(180.0f * t);
            dir.x = KartDriver_GetKartRootMtx(c->owner)[1];
            dir.y = KartDriver_GetKartRootMtx(c->owner)[5];
            dir.z = KartDriver_GetKartRootMtx(c->owner)[9];
            PSVECScale(&dir, &dir, 15.0f * s + 10.0f);
            PSVECAdd(&c->cur, &dir, &c->cur);
            c->spin += 0.5235987f;
            if (c->spin >= 6.283184f) {
                c->spin -= 6.283184f;
            }
            if ((c->timer += 1.0f) < 10.0f) {
                c->scale = 1.0f;
            } else {
                c->scale = s;
            }
            if (c->timer >= 20.0f) {
                c->state = 0;
                c->timer = 300.0f;
                c->owner = 0;
                c->scale = 0.0f;
            }
            }
            break;
        case 10:
            {
            float tz;
            if (0.0f == c->timer) {
                c->scale = 1.0f;
                c->timer = 0.1f;
                c->rot = 0.0f;
            }
            c->spin += 0.2f * LUT_Sin12Bit(360.0f * (c->timer / 40.0f));
            if (c->spin < 6.283184f) {
                c->spin += 6.283184f;
            }
            if (c->spin >= 6.283184f) {
                c->spin -= 6.283184f;
            }
            b = KartDriver_GetKartRootMtx(c->owner)[3] + 30.0f * KartMovement_GetVelocityPtr(c->owner)->x;
            a = KartDriver_GetKartRootMtx(c->owner)[7] + 30.0f * KartMovement_GetVelocityPtr(c->owner)->y;
            tz = KartDriver_GetKartRootMtx(c->owner)[11] + 30.0f * KartMovement_GetVelocityPtr(c->owner)->z;
            k = 1.0f - c->timer / 30.0f;
            c->cur.x = b - k * (b - c->cur.x);
            c->cur.y = a - k * (a - c->cur.y);
            c->cur.z = tz - k * (tz - c->cur.z);
            d10.x = KartDriver_GetKartRootMtx(c->owner)[3] - c->cur.x;
            d10.y = KartDriver_GetKartRootMtx(c->owner)[7] - c->cur.y;
            d10.z = KartDriver_GetKartRootMtx(c->owner)[11] - c->cur.z;
            range = PSVECSquareMag(&d10);
            c->timer += 1.2f - k;
            c->scale -= 0.012f;
            if (range < 225.0f) {
                c->state = 3;
                c->timer = 0.0f;
                c->scale = 1.0f;
                c->rot = 0.0f;
            }
            }
            break;
        }
    }
}

#pragma cplusplus on
#pragma push
#pragma use_lmw_stmw on
/*
 * 0x8013A534..0x8013A5BC: timed coin system update.
 */

#include "game/types/ModelPair.h"

/* TOP-END */

extern "C" {
void CoinSystem_UpdateAll(void);
extern const float lbl_806D7404;
void CoinSystem_TimedUpdate(void);

}

extern "C" void CoinSystem_TimedUpdate(void)
{
    ScopedTimer t(0x25);
    CoinSystem_UpdateAll();
}
#pragma pop
#pragma cplusplus reset
#ifdef __MWERKS__
#pragma cplusplus reset
#endif

#pragma push
#pragma exceptions off
/* CoinSystem_RemoveCoins (0x8013A5BC): take up to `n` coins away from
 * `owner`. Coins in state 4 that belong to the owner are counted; every coin
 * of the owner then loses that many from its counter, and coins whose counter
 * drops below zero are released (state 5) with staggered timers following the
 * already released ones. Stores the number of coins the owner still holds in
 * owner+0x2CC and returns the number removed. */

int CoinSystem_RemoveCoins(CoinKart *owner, int n)
{
    int removed;
    int held;
    float t;
    Coin *c;

    if (g_coinRowCount == 0) {
        return 0;
    }
    if (owner == 0 || n <= 0) {
        return 0;
    }
    removed = 0;
    held = 0;
    t = 0.0f;
    for (c = g_coinRows; c < g_coinRows + g_coinRowCount; c++) {
        if (c->owner == owner) {
            if (c->state == 4) {
                removed++;
            } else if (c->state == 5 && c->timer >= t) {
                t = 5.0f + c->timer;
            }
        }
    }
    if (removed > n) {
        removed = n;
    }
    for (c = g_coinRows; c < g_coinRows + g_coinRowCount; c++) {
        if (c->owner == owner && c->count >= 0) {
            c->count -= removed;
            if (c->count < 0) {
                c->mode = 1;
                c->state = 5;
                c->timer = t;
                c->scale = 0.0f;
                t += 5.0f;
            } else {
                held++;
            }
        }
    }
    owner->coins = held;
    return removed;
}
#pragma pop

#pragma cplusplus on
#pragma push
#pragma use_lmw_stmw on
/*
 * 0x8013A6F8..0x8013A778: coin system shutdown.
 */

/* TOP-END */

extern "C" {
void MemoryManager_Free(void *p);
extern clNormal3D *g_itemCoinModel;
extern clNormal3D *g_marioCoinModel;
extern clNormal3D *g_coinSparkleModel;
extern int g_coinRowCount;
void CoinSystem_Shutdown(void);

}

extern "C" void CoinSystem_Shutdown(void)
{
    if (g_itemCoinModel) delete g_itemCoinModel;
    if (g_marioCoinModel) delete g_marioCoinModel;
    if (g_coinSparkleModel) delete g_coinSparkleModel;
    if (g_coinRows) MemoryManager_Free(g_coinRows);
    g_itemCoinModel = 0;
    g_marioCoinModel = 0;
    g_coinSparkleModel = 0;
    g_coinRows = 0;
    g_coinRowCount = 0;
}
#pragma pop
#pragma cplusplus reset
#ifdef __MWERKS__
#pragma cplusplus reset
#endif

#pragma push
#pragma use_lmw_stmw on
C_REGION_BEGIN
#include "game/types/size_t.h"
#include "game/singleton.h"
/* --- owned .rodata 0x8035C240..0x8035C678 (tools/own_data.py) --- */
extern const char CoinSystem_Init_rodata_8035C240[1080] = { 63, -128, 0, 0, 63, 51, 51, 51, 63, 102, 102, 102, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -123, 85, 86, 68, 122, 0, 0, 66, -123, 85, 86, 68, -6, 0, 0, 66, -123, 85, 86, 69, 59, -128, 0, 66, -123, 85, 86, 69, 122, 0, 0, 66, -123, 85, 86, 69, -100, 64, 0, 66, -123, 85, 86, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -123, 85, 86, 68, 122, 0, 0, 66, -123, 85, 86, 68, -6, 0, 0, 66, -123, 85, 86, 69, 59, -128, 0, 66, -123, 85, 86, 69, 122, 0, 0, 66, -123, 85, 86, 69, -100, 64, 0, 66, -123, 85, 86, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -123, 85, 86, 68, 122, 0, 0, 66, -123, 85, 86, 68, -6, 0, 0, 66, -123, 85, 86, 69, 59, -128, 0, 66, -123, 85, 86, 69, 122, 0, 0, 66, -123, 85, 86, 69, -100, 64, 0, 66, -123, 85, 86, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -123, 85, 86, 68, 122, 0, 0, 66, -123, 85, 86, 68, -6, 0, 0, 66, -123, 85, 86, 69, 59, -128, 0, 66, -123, 85, 86, 69, 122, 0, 0, 66, -123, 85, 86, 69, -100, 64, 0, 66, -123, 85, 86, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -123, 85, 86, 68, 122, 0, 0, 66, -123, 85, 86, 68, -6, 0, 0, 66, -123, 85, 86, 69, 59, -128, 0, 66, -123, 85, 86, 69, 122, 0, 0, 66, -123, 85, 86, 69, -100, 64, 0, 66, -123, 85, 86, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -123, 85, 86, 68, 122, 0, 0, 66, -123, 85, 86, 68, -6, 0, 0, 66, -123, 85, 86, 69, 59, -128, 0, 66, -123, 85, 86, 69, 122, 0, 0, 66, -123, 85, 86, 69, -100, 64, 0, 66, -123, 85, 86, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -123, 85, 86, 68, 122, 0, 0, 66, -123, 85, 86, 68, -6, 0, 0, 66, -123, 85, 86, 69, 59, -128, 0, 66, -123, 85, 86, 69, 122, 0, 0, 66, -123, 85, 86, 69, -100, 64, 0, 66, -123, 85, 86, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -123, 85, 86, 68, 122, 0, 0, 66, -123, 85, 86, 68, -6, 0, 0, 66, -123, 85, 86, 69, 59, -128, 0, 66, -123, 85, 86, 69, 122, 0, 0, 66, -123, 85, 86, 69, -100, 64, 0, 66, -123, 85, 86, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -123, 85, 86, 68, 122, 0, 0, 66, -123, 85, 86, 68, -6, 0, 0, 66, -123, 85, 86, 69, 59, -128, 0, 66, -123, 85, 86, 69, 122, 0, 0, 66, -123, 85, 86, 69, -100, 64, 0, 66, -123, 85, 86, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -123, 85, 86, 68, 122, 0, 0, 66, -123, 85, 86, 68, -6, 0, 0, 66, -123, 85, 86, 69, 59, -128, 0, 66, -123, 85, 86, 69, 122, 0, 0, 66, -123, 85, 86, 69, -100, 64, 0, 66, -123, 85, 86, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -123, 85, 86, 68, 122, 0, 0, 66, -123, 85, 86, 68, -6, 0, 0, 66, -123, 85, 86, 69, 59, -128, 0, 66, -123, 85, 86, 69, 122, 0, 0, 66, -123, 85, 86, 69, -100, 64, 0, 66, -123, 85, 86, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -123, 85, 86, 68, 122, 0, 0, 66, -123, 85, 86, 68, -6, 0, 0, 66, -123, 85, 86, 69, 59, -128, 0, 66, -123, 85, 86, 69, 122, 0, 0, 66, -123, 85, 86, 69, -100, 64, 0, 66, -123, 85, 86, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -90, -86, -85, 68, 122, 0, 0, 66, -90, -86, -85, 68, -6, 0, 0, 66, -90, -86, -85, 69, 59, -128, 0, 66, -90, -86, -85, 69, 122, 0, 0, 66, -90, -86, -85, 69, -100, 64, 0, 66, -90, -86, -85, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -90, -86, -85, 68, 122, 0, 0, 66, -90, -86, -85, 68, -6, 0, 0, 66, -90, -86, -85, 69, 59, -128, 0, 66, -90, -86, -85, 69, 122, 0, 0, 66, -90, -86, -85, 69, -100, 64, 0, 66, -90, -86, -85, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -90, -86, -85, 68, 122, 0, 0, 66, -90, -86, -85, 68, -6, 0, 0, 66, -90, -86, -85, 69, 59, -128, 0, 66, -90, -86, -85, 69, 122, 0, 0, 66, -90, -86, -85, 69, -100, 64, 0, 66, -90, -86, -85, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -90, -86, -85, 68, 122, 0, 0, 66, -90, -86, -85, 68, -6, 0, 0, 66, -90, -86, -85, 69, 59, -128, 0, 66, -90, -86, -85, 69, 122, 0, 0, 66, -90, -86, -85, 69, -100, 64, 0, 66, -90, -86, -85, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -90, -86, -85, 68, 122, 0, 0, 66, -90, -86, -85, 68, -6, 0, 0, 66, -90, -86, -85, 69, 59, -128, 0, 66, -90, -86, -85, 69, 122, 0, 0, 66, -90, -86, -85, 69, -100, 64, 0, 66, -90, -86, -85, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -90, -86, -85, 68, 122, 0, 0, 66, -90, -86, -85, 68, -6, 0, 0, 66, -90, -86, -85, 69, 59, -128, 0, 66, -90, -86, -85, 69, 122, 0, 0, 66, -90, -86, -85, 69, -100, 64, 0, 66, -90, -86, -85, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 105, 116, 101, 109, 95, 99, 111, 105, 110, 46, 100, 97, 116, 0, 0, 0, 109, 97, 114, 105, 111, 95, 99, 111, 105, 110, 46, 100, 97, 116, 0, 0, 107, 95, 107, 105, 114, 97, 49, 51, 46, 100, 97, 116, 0, 0, 0, 0 };
/* CoinSystem_Init (0x8013A778): C++ with compiler-emitted exception data
 * (-Cpp_exceptions on). The three clNormal3D models are `new`ed, so the
 * extab carries the operator delete cleanups.
 * The row fill walks rows by byte offset alongside the spawn cursor; the
 * cursor is seeded before the for statement, and its declaration order
 * (i, offset, cursor) and increment order fix the register assignment.
 */
/* TU-local observed ownership and coin-row layouts. */
C_REGION_END
#pragma cplusplus on
void *operator new(size_t);
void operator delete(void *);
#include "game/types/CoinSpawn.h"
extern "C" {
extern clNormal3D *g_itemCoinModel, *g_marioCoinModel, *g_coinSparkleModel;
extern Coin *g_coinRows;
extern int g_coinRowCount, g_coinSparkDelay, g_coinSparkAngleIdx, g_coinSparkYIdx;
extern void *g_rankLog;
extern int g_coinsCollectedBySlot[4];
extern const float lbl_806D73E8, lbl_806D7440;
unsigned char IsCardValid(void);
CoinSpawn *GetCoinSpawnTable(void);
unsigned char IsSpawnTableTerminator(const CoinSpawn *);
void MemoryManager_Free(void *);
void *AllocArray(unsigned long);
void clNormal3D_SetFlags(clNormal3D *, unsigned int, void *);
void HSD_JObjSetFlags(void *, unsigned int);
void RankLog_UpdateTechnicalFlag(void *, int);
unsigned char Terrain_GetGroundHeight(float *, float *, float *, unsigned int *);
}
static inline void CoinCleanup()
{
    if (g_itemCoinModel) delete g_itemCoinModel;
    if (g_marioCoinModel) delete g_marioCoinModel;
    if (g_coinSparkleModel) delete g_coinSparkleModel;
    if (g_coinRows) MemoryManager_Free(g_coinRows);
    g_itemCoinModel = 0; g_marioCoinModel = 0; g_coinSparkleModel = 0;
    g_coinRows = 0; g_coinRowCount = 0;
}
static inline void *CoinRankLog()
{
    return SINGLETON_INSTANCE(g_rankLog);
}
static inline void CoinFill(CoinSpawn *table, int mode)
{
        int i;
        int offset;
        CoinSpawn *cursor;
        cursor = table;
        for (i = 0, offset = i; i < g_coinRowCount;
             ++cursor, offset += sizeof(Coin), ++i) {
            float height;
            ((Coin *)((unsigned char *)g_coinRows + offset))->pos.x = cursor->x;
            ((Coin *)((unsigned char *)g_coinRows + offset))->pos.y = cursor->y;
            ((Coin *)((unsigned char *)g_coinRows + offset))->pos.z = cursor->z;
            ((Coin *)((unsigned char *)g_coinRows + offset))->mode = mode;
            ((Coin *)((unsigned char *)g_coinRows + offset))->state = 0;
            ((Coin *)((unsigned char *)g_coinRows + offset))->owner = 0;
            ((Coin *)((unsigned char *)g_coinRows + offset))->field6C = 0;
            ((Coin *)((unsigned char *)g_coinRows + offset))->count = -1;
            ((Coin *)((unsigned char *)g_coinRows + offset))->timer = lbl_806D73E8;
            ((Coin *)((unsigned char *)g_coinRows + offset))->scale = lbl_806D73E8;
            if ((cursor->flags & 1) && Terrain_GetGroundHeight(
                &((Coin *)((unsigned char *)g_coinRows + offset))->pos.x, &height, 0, 0)) {
                ((Coin *)((unsigned char *)g_coinRows + offset))->pos.y = height;
            }
            ((Coin *)((unsigned char *)g_coinRows + offset))->sparks[0].life = lbl_806D7440;
            ((Coin *)((unsigned char *)g_coinRows + offset))->sparks[1].life = lbl_806D7440;
            ((Coin *)((unsigned char *)g_coinRows + offset))->sparks[2].life = lbl_806D7440;
            ((Coin *)((unsigned char *)g_coinRows + offset))->sparks[3].life = lbl_806D7440;
            ((Coin *)((unsigned char *)g_coinRows + offset))->sparks[4].life = lbl_806D7440;
        }
}
extern "C" int CoinSystem_Init(CoinSpawn *table, int mode)
{
    const char *assets = CoinSystem_Init_rodata_8035C240;
    if (g_coinRowCount != 0) CoinCleanup();
    if (mode == 0) goto fail;
    if (!IsCardValid()) mode = 1;
    lbl_806D1548[0] = 0;
    g_coinsCollectedBySlot[0] = 0; g_coinsCollectedBySlot[1] = 0;
    g_coinsCollectedBySlot[2] = 0; g_coinsCollectedBySlot[3] = 0;
    g_itemCoinModel = new clNormal3D(assets + 0x408, 1);
    g_marioCoinModel = new clNormal3D(assets + 0x418, 1);
    g_coinSparkleModel = new clNormal3D(assets + 0x428, 1);
    if (!g_itemCoinModel || !g_marioCoinModel || !g_coinSparkleModel) goto fail;
    clNormal3D_SetFlags(g_itemCoinModel, 0x40000000, 0);
    clNormal3D_SetFlags(g_marioCoinModel, 0x40000000, 0);
    HSD_JObjSetFlags(Archive_GetRootJObj(g_coinSparkleModel), 0x200);
    if (!table) table = GetCoinSpawnTable();
    if (!table) goto fail;
    {
        CoinSpawn *cursor = table;
        g_coinRowCount = 0;
        while (!IsSpawnTableTerminator(cursor)) {
            ++g_coinRowCount;
            ++cursor;
        }
    }
    if (g_coinRowCount == 0) goto fail;
    {
        void *log = CoinRankLog();
        if (log) RankLog_UpdateTechnicalFlag(log, g_coinRowCount);
    }
    g_coinRows = (Coin *)AllocArray(g_coinRowCount * sizeof(Coin));
    if (!g_coinRows) goto fail;
    CoinFill(table, mode);
    g_coinSparkDelay = 0; g_coinSparkAngleIdx = 0; g_coinSparkYIdx = 0;
    {
        RoundResult *progress = RoundResult_GetInstance();
        progress->coinGoal = 0;
        progress->coins = 0;
        int count = g_coinRowCount;
        RoundResult_GetInstance()->coinGoal = count;
    }
    return 1;
fail:
    CoinCleanup();
    return 0;
}
#pragma pop
#ifdef __MWERKS__
#pragma cplusplus reset
#endif

