#ifndef GAME_CGAMECOIN_HPP
#define GAME_CGAMECOIN_HPP
/* The coin shots of the challenge games. The file name is the original's
 * (the print in the shot code passes it as __FILE__); what it held is
 * ASSUMED from the code: every member here is inline, so a unit that uses a
 * coin class gets the members it names in a .text section of this file,
 * behind its own functions, each generated right behind the function that
 * first names it (clCGameDK.cpp: -inline deferred, -sym on).
 *
 * The including unit declares the model functions, includes
 * types/ShotVec.h (and defines ShotVec::Zero) and types/clNormal3D.h
 * first. */
#include "game/types/clCGameCoinBase.h"

/* A unit whose float pool needs its own zero object defines this first. */
#ifndef CGAMECOIN_ZERO
#define CGAMECOIN_ZERO 0.0f
#endif

inline clCGameCoinBase::clCGameCoinBase(const char *modelFile, const char *trailFile) {
    xC = 0;
    x10 = 0;
    trailCount = 5;
    model = new clNormal3D(modelFile, 1);
    clNormal3D_SetFlags(model, 0x40000000, 0);
    trailModel = new clNormal3D(trailFile, 1);
    HSD_JObjSetFlags(Archive_GetRootJObj(trailModel), 0x200);
    for (int i = 0; i < 6; i++) {
        shots[i].active = 0;
        shots[i].timer = 0;
        shots[i].rot = CGAMECOIN_ZERO;
        shots[i].alpha = CGAMECOIN_ZERO;
        shots[i].x4 = 0;
        shots[i].pos.Zero();
        shots[i].vel.Zero();
        for (int j = 0; j < 20; j++) {
            shots[i].trail[j].age = -1;
        }
    }
    if (trailCount >= 20) {
        trailCount = 19;
    }
}

inline clCGameCoinBase::~clCGameCoinBase() {
    delete model;
    delete trailModel;
}

static inline bool Trail_Spawn(CoinShotTrail *t, float a, float b)
{
    if (t->age >= 0) {
        return false;
    }
    t->age = 0;
    t->pos.x = 5.0f * LUT_Sin12Bit(360.0f * a);
    t->pos.y = 10.0f * b;
    t->pos.z = 5.0f * LUT_CosineDeg(360.0f * a);
    return true;
}

/* The coins of the Donkey Kong challenge (clCGameDK.cpp); they use that
 * unit's ShotSet view, so only that unit compiles the class for now. */
#ifdef CGAMECOIN_DK
struct clCGameDKCoin : clCGameCoinBase {
    clCGameDKCoin(const char *modelFile, const char *trailFile) : clCGameCoinBase(modelFile, trailFile) {
        Object_SetJObjScaleXYZ(model, 1.1f, 1.1f, 1.1f);
    }
    virtual ~clCGameDKCoin() {}
    virtual void Update()
    {
        CoinShot *s;
        CoinShotTrail *trails;
        int i;
        int j;

        for (i = 0; i < 6; i++) {
            s = &shots[i];
            if (s->active) {
                trails = s->trail;
                s->pos.x += s->vel.x;
                s->pos.y += s->vel.y;
                s->pos.z += s->vel.z;
                s->vel.y -= 0.1f;
                float ground = 0.0f;
                if (Terrain_GetGroundHeightWithPenetration(&s->pos, &ground, 0, 0, 10.0f) == 1 && s->pos.y < ground) {
                    s->vel.y = 0.85f * -s->vel.y;
                }
                s->rot += 5.0f;
                if (s->rot > 360.0f) {
                    s->rot -= 360.0f;
                }
                s->alpha = 1.0f - s->timer / 90.0f;
                for (j = 0; j < trailCount; j++) {
                    if (trails[j].age >= 0) {
                        trails[j].pos.y -= 2.0f;
                        if (++trails[j].age > 10) {
                            trails[j].age = -1;
                        }
                    }
                }
                if ((s->timer & 3) == 0) {
                    for (j = 0; j < trailCount; j++) {
                        if (Trail_Spawn(&trails[j], g_randTable64[xC], g_randTable48[x10]) == 1) {
                            trails[j].pos.x += s->pos.x;
                            trails[j].pos.y += s->pos.y;
                            trails[j].pos.z += s->pos.z;
                            break;
                        }
                    }
                    if (++xC >= 0x40) {
                        xC = 0;
                    }
                    if (++x10 >= 0x30) {
                        x10 = 0;
                    }
                }
                if (++s->timer >= 0x5a) {
                    s->active = 0;
                }
            }
        }
    }
/* The shots still go through the ShotSet view: with shots[i] (or a CoinShot
 * pointer) the trail alpha's fsubs and lfs swap f0/f1 (99.91%). */
    virtual void Draw()
    {
        for (int i = 0; i < 6; i++) {
            if (((ShotSet *)this)->shots[i].active) {
                Object_SetJObjPositionVec(model, &((ShotSet *)this)->shots[i].pos);
                Object_SetJObjRotationY(model, 0.017453289f * ((ShotSet *)this)->shots[i].rot);
                Object_SetColorAlphaOnly(model, ((ShotSet *)this)->shots[i].alpha, 0);
                Object_RenderJObjEx(model, LinkedNode_GetField10_OrFallback(model, 0), 7);
                HSD_JObj *n = LinkedNode_GetField10_OrFallback(model, 0);
                Object_RenderJObjEx(model, n == 0 ? 0 : n->next, 7);
                for (int j = 0; j < trailCount; j++) {
                    float f = ((ShotSet *)this)->shots[i].trail[j].age / 10.0f;
                    float sc = 2.0f - f;
                    Object_SetJObjPositionVec(trailModel, &((ShotSet *)this)->shots[i].trail[j].pos);
                    Object_SetJObjScaleXYZ(trailModel, sc, sc, sc);
                    Object_SetColorAlphaOnly(trailModel, (1.0f - f) * ((ShotSet *)this)->shots[i].alpha, 0);
                    Object_RenderJObjTree(trailModel, 7);
                }
            }
        }
    }
};
#endif /* CGAMECOIN_DK */

/* The fireworks of the Mario challenge (clCGameMR.cpp). Its members name
 * float objects of that unit's pool (a float-pool stand-in, docs/open_work.md),
 * so only that unit compiles the class for now. */
#ifdef CGAMECOIN_MR
struct clCGameMRCoin : clCGameCoinBase {
    clCGameMRCoin(const char *modelFile, const char *trailFile) : clCGameCoinBase(modelFile, trailFile) {}
    virtual ~clCGameMRCoin() {}
    virtual void Update()
    {
        CoinShotTrail *tr;
        int i;
        for (i = 0; i < 6; i++) {
            CoinShot *s = &shots[i];
            if (s->active) {
                tr = s->trail;
                s->pos.x += s->vel.x;
                s->pos.y += s->vel.y;
                s->pos.z += s->vel.z;
                s->vel.y -= 0.1f;
                float h = 0.0f;
                if (Terrain_GetGroundHeightWithPenetration(&s->pos, &h, 0, 0, 10.0f) == 1 && s->pos.y < h) {
                    s->vel.y = 0.8f * -s->vel.y;
                }
                s->rot += 5.0f;
                if (s->rot > 360.0f) {
                    s->rot -= 360.0f;
                }
                s->alpha = 1.0f - s->timer / 70.0f;
                int j;
                for (j = 0; j < trailCount; j++) {
                    CoinShotTrail *t = &tr[j];
                    if (t->age >= 0) {
                        t->pos.y -= 2.0f;
                        if (++t->age > 10) {
                            t->age = -1;
                        }
                    }
                }
                if ((s->timer & 3) == 0) {
                    for (j = 0; j < trailCount; j++) {
                        if (Trail_Spawn(&tr[j], g_randTable64[xC], g_randTable48[x10]) == true) {
                            tr[j].pos.x += s->pos.x;
                            tr[j].pos.y += s->pos.y;
                            tr[j].pos.z += s->pos.z;
                            break;
                        }
                    }
                    if (++xC >= 0x40) {
                        xC = 0;
                    }
                    if (++x10 >= 0x30) {
                        x10 = 0;
                    }
                }
                if (++s->timer >= 0x46) {
                    s->active = 0;
                }
            }
        }
    }
/* The shots still go through the ShotSet view: with shots[i] (or a CoinShot
 * pointer) the trail alpha's fsubs and lfs swap f0/f1 (99.91%). */
    virtual void Draw()
    {
        for (int i = 0; i < 6; i++) {
            if (((ShotSet *)this)->shots[i].active) {
                Object_SetJObjPositionVec(model, &((ShotSet *)this)->shots[i].pos);
                Object_SetJObjRotationY(model, lbl_806D7298 * ((ShotSet *)this)->shots[i].rot);
                Object_SetColorAlphaOnly(model, ((ShotSet *)this)->shots[i].alpha, 0);
                Object_RenderJObjEx(model, LinkedNode_GetField10_OrFallback(model, 0), 7);
                HSD_JObj *n = LinkedNode_GetField10_OrFallback(model, 0);
                Object_RenderJObjEx(model, n == 0 ? 0 : n->next, 7);
                for (int j = 0; j < trailCount; j++) {
                    float f = ((ShotSet *)this)->shots[i].trail[j].age / lbl_806D729C;
                    float sc = lbl_806D72A0 - f;
                    Object_SetJObjPositionVec(trailModel, &((ShotSet *)this)->shots[i].trail[j].pos);
                    Object_SetJObjScaleXYZ(trailModel, sc, sc, sc);
                    Object_SetColorAlphaOnly(trailModel, (lbl_806D72A4 - f) * ((ShotSet *)this)->shots[i].alpha, 0);
                    Object_RenderJObjTree(trailModel, 7);
                }
            }
        }
    }
};
#endif /* CGAMECOIN_MR */

/* The coins of the Koopa challenge (clCGameKP.cpp), seven trail points
 * each. As for MR, only that unit compiles the class for now. */
#ifdef CGAMECOIN_KP
inline clCGameCoinBase::clCGameCoinBase(const char *modelFile, const char *trailFile, int trails) {
    xC = 0;
    x10 = 0;
    trailCount = trails;
    model = new clNormal3D(modelFile, 1);
    clNormal3D_SetFlags(model, 0x40000000, 0);
    trailModel = new clNormal3D(trailFile, 1);
    HSD_JObjSetFlags(Archive_GetRootJObj(trailModel), 0x200);
    for (int i = 0; i < 6; i++) {
        shots[i].active = 0;
        shots[i].timer = 0;
        shots[i].rot = CGAMECOIN_ZERO;
        shots[i].alpha = CGAMECOIN_ZERO;
        shots[i].x4 = 0;
        shots[i].pos.Zero();
        shots[i].vel.Zero();
        for (int j = 0; j < 20; j++) {
            shots[i].trail[j].age = -1;
        }
    }
    if (trailCount >= 20) {
        trailCount = 19;
    }
}

static inline unsigned char CoinTrail_Spawn(CoinShotTrail *tr, float angle, float height) {
    if (tr->age >= 0) {
        return 0;
    }
    tr->age = 0;
    angle = 360.0f * angle;
    tr->pos.x = 5.0f * LUT_Sin12Bit(angle);
    tr->pos.y = 10.0f * height;
    tr->pos.z = 5.0f * LUT_CosineDeg(angle);
    return 1;
}

struct clCGameKPCoin : clCGameCoinBase {
    clCGameKPCoin(const char *modelFile, const char *trailFile) : clCGameCoinBase(modelFile, trailFile, 7) {}
    virtual ~clCGameKPCoin() {}
    virtual void Update() { /* 0x80130D2C size:0x2B0 */
        CoinShotTrail *trail;
        int i;
        int j;

        for (i = 0; i < 6; i++) {
            if (shots[i].active != 0) {
                trail = shots[i].trail;
                shots[i].pos.x += shots[i].vel.x;
                shots[i].pos.y += shots[i].vel.y;
                shots[i].pos.z += shots[i].vel.z;
                shots[i].vel.y -= 0.1f;
                shots[i].rot += 5.0f;
                if (shots[i].rot > 360.0f) {
                    shots[i].rot -= 360.0f;
                }
                shots[i].alpha = 1.0f - shots[i].timer / 100.0f;
                for (j = 0; j < trailCount; j++) {
                    if (trail[j].age >= 0) {
                        trail[j].pos.y -= 2.0f;
                        if (++trail[j].age > 10) {
                            trail[j].age = -1;
                        }
                    }
                }
                if ((shots[i].timer & 3) == 0) {
                    for (j = 0; j < trailCount; j++) {
                        if (CoinTrail_Spawn(&trail[j], g_randTable64[xC], g_randTable48[x10]) == 1) {
                            trail[j].pos.x += shots[i].pos.x;
                            trail[j].pos.y += shots[i].pos.y;
                            trail[j].pos.z += shots[i].pos.z;
                            break;
                        }
                    }
                    if (++xC >= 64) {
                        xC = 0;
                    }
                    if (++x10 >= 48) {
                        x10 = 0;
                    }
                }
                if (++shots[i].timer >= 100) {
                    shots[i].active = 0;
                }
            }
        }
    }
    virtual void Draw() { /* 0x80130B5C size:0x1D0 */
        int i;
        int j;
        void *node;
        float t;
        float scale;

        for (i = 0; i < 6; i++) {
            if (shots[i].active != 0) {
                Object_SetJObjPositionVec(model, &shots[i].pos);
                Object_SetJObjRotationY(model, 0.017453289f * shots[i].rot);
                Object_SetJObjScaleXYZ(model, 1.2f, 1.2f, 1.2f);
                Object_SetColorAlphaOnly(model, shots[i].alpha, 0);
                Object_RenderJObjEx(model, LinkedNode_GetField10_OrFallback(model, 0), 7);
                node = LinkedNode_GetField10_OrFallback(model, 0);
                Object_RenderJObjEx(model, node == 0 ? 0 : ((HSD_JObj *)node)->next, 7);
                for (j = 0; j < trailCount; j++) {
                    t = shots[i].trail[j].age / 10.0f;
                    scale = 2.0f - t;
                    Object_SetJObjPositionVec(trailModel, &shots[i].trail[j].pos);
                    Object_SetJObjScaleXYZ(trailModel, scale, scale, scale);
                    Object_SetColorAlphaOnly(trailModel, (1.0f - t) * shots[i].alpha, 0);
                    Object_RenderJObjTree(trailModel, 7);
                }
            }
        }
    }
};
#endif /* CGAMECOIN_KP */

#endif /* GAME_CGAMECOIN_HPP */
