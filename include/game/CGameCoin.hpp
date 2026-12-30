#ifndef GAME_CGAMECOIN_HPP
#define GAME_CGAMECOIN_HPP
/* The coin shots of the challenge games. The file name is the original's
 * (the print in the shot code passes it as __FILE__); what it held is
 * ASSUMED from the code: every member here is inline, so a unit that uses a
 * coin class gets the members it names in a .text section of this file,
 * behind its own functions, each generated right behind the function that
 * first names it (clCGameDK.cpp: -inline deferred, -sym on). The classes
 * stand in the order of the line numbers their prints pass (498, 728, 902).
 *
 * The including unit includes game/clNormal3D.h first. */
#include "game/SoundIds.h"
#include "sysdolphin/baselib/jobj.h"
#include "game/clNormal3D.h"
#include "game/Debug.h"
#include "game/DegToRad.h"
#include "game/LUT_Trig.h"
#include "game/SoundOnceInline.h"
#include "game/SpriteGroupCreate.h"
#include "game/Terrain.h"
#include "game/types/clCGameCoinBase.h"
#include "game/types/HSD_RenderMode.h"
#include "game/types/math_fns.h"

inline clCGameCoinBase::clCGameCoinBase(const char *modelFile, const char *trailFile, int trails) {
    rnd64 = 0;
    rnd48 = 0;
    trailCount = trails;
    model = new clNormal3D(modelFile, 1);
    model->SetFlags(RENDER_XLU, 0);
    trailModel = new clNormal3D(trailFile, 1);
    HSD_JObjSetFlags(trailModel->GetRootJObj(), 0x200);
    for (int i = 0; i < 6; i++) {
        shots[i].active = 0;
        shots[i].timer = 0;
        shots[i].rot = 0.0f;
        shots[i].alpha = 0.0f;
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

/* The first shot that is not in the air, or shot 0. */
inline int clCGameCoinBase::FindFreeShot() {
    int idx = 0;
    for (int i = 0; i < 6; i++) {
        if (shots[i].active == 0) {
            idx = i;
            break;
        }
    }
    return idx;
}

/* Starts the trail point, if it is free, on a circle around the shot. */
inline bool CoinShotTrail::Spawn(float turn, float height) {
    if (age >= 0) {
        return false;
    }
    age = 0;
    pos.x = 5.0f * LUT_SinDeg(360.0f * turn);
    pos.y = 10.0f * height;
    pos.z = 5.0f * LUT_CosDeg(360.0f * turn);
    return true;
}

/* The coins of the Koopa challenge (clCGameKP.cpp), seven trail points
 * each. */
struct clCGameKPCoin : clCGameCoinBase {
    clCGameKPCoin(const char *modelFile, const char *trailFile) : clCGameCoinBase(modelFile, trailFile, 7) {}
    virtual ~clCGameKPCoin() {}
    virtual void Update() {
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
                        if (trail[j].Spawn(g_randTable64[rnd64], g_randTable48[rnd48]) == 1) {
                            trail[j].pos.x += shots[i].pos.x;
                            trail[j].pos.y += shots[i].pos.y;
                            trail[j].pos.z += shots[i].pos.z;
                            break;
                        }
                    }
                    StepRand64(rnd64);
                    StepRand48(rnd48);
                }
                if (++shots[i].timer >= 100) {
                    shots[i].active = 0;
                }
            }
        }
    }
    virtual void Draw() {
        int i;
        int j;
        HSD_JObj *node;
        float t;
        float scale;

        for (i = 0; i < 6; i++) {
            if (shots[i].active != 0) {
                model->SetJObjPositionVec(&shots[i].pos);
                model->SetJObjRotationY(DEG_TO_RAD(shots[i].rot));
                model->SetJObjScaleXYZ(1.2f, 1.2f, 1.2f);
                model->SetColorAlphaOnly(shots[i].alpha, 0);
                model->RenderJObjEx(model->GetFirstChildJObj(0), 7);
                node = model->GetFirstChildJObj(0);
                model->RenderJObjEx(node == 0 ? 0 : node->next, 7);
                for (j = 0; j < trailCount; j++) {
                    t = shots[i].trail[j].age / 10.0f;
                    scale = 2.0f - t;
                    trailModel->SetJObjPositionVec(&shots[i].trail[j].pos);
                    trailModel->SetJObjScaleXYZ(scale, scale, scale);
                    trailModel->SetColorAlphaOnly((1.0f - t) * shots[i].alpha, 0);
                    trailModel->RenderJObjTree(7);
                }
            }
        }
    }

    /* Throws a coin of kind (enum CoinShotKind) from pos in direction angle, when card play is on. */
    void Spawn(int kind, const Vec &pos, float angle) {
        if (!IsCardPlayAvailable()) {
            return;
        }
        DebugPrintf("Start to KPCoin. Coin kind is %d.  %s - %d\n", kind, "CGameCoin.hpp", 0x1F2);
        SoundMgr_Restart(SE_COIN);
        int idx = FindFreeShot();
        shots[idx].active = 1;
        shots[idx].timer = 0;
        shots[idx].alpha = 0.0f;
        shots[idx].rot = 0.0f;
        shots[idx].pos.x = pos.x;
        shots[idx].pos.y = pos.y;
        shots[idx].pos.z = pos.z;
        shots[idx].vel.x = 3.0f * LUTTrig_SinDeg(angle);
        shots[idx].vel.y = 3.0f;
        shots[idx].vel.z = 3.0f * LUTTrig_CosDeg(angle);
        switch (kind) {
        case COINSHOT_SLOW:
            shots[idx].vel.x *= 0.9f;
            shots[idx].vel.z *= 0.9f;
            break;
        case COINSHOT_FLAT:
            shots[idx].vel.x *= 1.45f;
            shots[idx].vel.z *= 1.45f;
            shots[idx].vel.y *= 0.73f;
            break;
        case COINSHOT_HIGH:
            shots[idx].vel.x *= 0.9f;
            shots[idx].vel.z *= 0.9f;
            shots[idx].vel.y *= 1.4f;
            trailCount = 10;
            break;
        }
    }
};

/* The fireworks of the Mario challenge (clCGameMR.cpp). */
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
                        if (tr[j].Spawn(g_randTable64[rnd64], g_randTable48[rnd48]) == true) {
                            tr[j].pos.x += s->pos.x;
                            tr[j].pos.y += s->pos.y;
                            tr[j].pos.z += s->pos.z;
                            break;
                        }
                    }
                    StepRand64(rnd64);
                    StepRand48(rnd48);
                }
                if (++s->timer >= 70) {
                    s->active = 0;
                }
            }
        }
    }
    virtual void Draw()
    {
        for (int i = 0; i < 6; i++) {
            if (shots[i].active) {
                model->SetJObjPositionVec(&shots[i].pos);
                model->SetJObjRotationY(DEG_TO_RAD(shots[i].rot));
                model->SetColorAlphaOnly(shots[i].alpha, 0);
                model->RenderJObjEx(model->GetFirstChildJObj(0), 7);
                HSD_JObj *n = model->GetFirstChildJObj(0);
                model->RenderJObjEx(n == 0 ? 0 : n->next, 7);
                for (int j = 0; j < trailCount; j++) {
                    float f = shots[i].trail[j].age / 10.0f;
                    float sc = 2.0f - f;
                    trailModel->SetJObjPositionVec(&shots[i].trail[j].pos);
                    trailModel->SetJObjScaleXYZ(sc, sc, sc);
                    trailModel->SetColorAlphaOnly((1.0f - f) * shots[i].alpha, 0);
                    trailModel->RenderJObjTree(7);
                }
            }
        }
    }

    /* Throws a coin from pos, `spread` off the direction to (kx, kz), when card
     * play is on. */
    void Launch(Vec *pos, float kx, float kz, float spread) {
        if (IsCardPlayAvailable()) {
            DebugPrintf("Start to MRCoin.  %s - %d\n", "CGameCoin.hpp", 0x2d8);
            SoundMgr_Restart(SE_COIN);
            int i = 0;
            for (int k = 0; k < 6; k++) {
                if (shots[k].active == 0) {
                    i = k;
                    break;
                }
            }
            float heading = atan2f(kx - pos->x, kz - pos->z);
            float angle = heading + spread;
            shots[i].active = 1;
            shots[i].timer = 0;
            shots[i].alpha = 0.0f;
            shots[i].rot = 0.0f;
            shots[i].pos.x = pos->x;
            shots[i].pos.y = pos->y;
            shots[i].pos.z = pos->z;
            shots[i].vel.x = 0.7f * LUTTrig_SinRad(angle);
            shots[i].vel.z = 0.7f * LUTTrig_CosRad(angle);
            shots[i].vel.y = 0.7f * 2.6f;
        }
    }
};

/* The coins of the Donkey Kong challenge (clCGameDK.cpp). */
struct clCGameDKCoin : clCGameCoinBase {
    clCGameDKCoin(const char *modelFile, const char *trailFile) : clCGameCoinBase(modelFile, trailFile) {
        model->SetJObjScaleXYZ(1.1f, 1.1f, 1.1f);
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
                        if (trails[j].Spawn(g_randTable64[rnd64], g_randTable48[rnd48]) == 1) {
                            trails[j].pos.x += s->pos.x;
                            trails[j].pos.y += s->pos.y;
                            trails[j].pos.z += s->pos.z;
                            break;
                        }
                    }
                    StepRand64(rnd64);
                    StepRand48(rnd48);
                }
                if (++s->timer >= 90) {
                    s->active = 0;
                }
            }
        }
    }
    virtual void Draw()
    {
        for (int i = 0; i < 6; i++) {
            if (shots[i].active) {
                model->SetJObjPositionVec(&shots[i].pos);
                model->SetJObjRotationY(DEG_TO_RAD(shots[i].rot));
                model->SetColorAlphaOnly(shots[i].alpha, 0);
                model->RenderJObjEx(model->GetFirstChildJObj(0), 7);
                HSD_JObj *n = model->GetFirstChildJObj(0);
                model->RenderJObjEx(n == 0 ? 0 : n->next, 7);
                for (int j = 0; j < trailCount; j++) {
                    float f = shots[i].trail[j].age / 10.0f;
                    float sc = 2.0f - f;
                    trailModel->SetJObjPositionVec(&shots[i].trail[j].pos);
                    trailModel->SetJObjScaleXYZ(sc, sc, sc);
                    trailModel->SetColorAlphaOnly((1.0f - f) * shots[i].alpha, 0);
                    trailModel->RenderJObjTree(7);
                }
            }
        }
    }

    /* Throws a coin from pos with velocity dir, when card play is on. */
    void FireShot(Vec *pos, Vec *dir) {
        if (IsCardPlayAvailable()) {
            DebugPrintf("Start to DKCoin.  %s - %d\n", "CGameCoin.hpp", 0x386);
            SoundMgr_Restart(SE_COIN);
            int i = FindFreeShot();
            shots[i].active = 1;
            shots[i].timer = 0;
            shots[i].alpha = 0.0f;
            shots[i].rot = 0.0f;
            shots[i].pos.x = pos->x;
            shots[i].pos.y = pos->y;
            shots[i].pos.z = pos->z;
            shots[i].vel.x = dir->x;
            shots[i].vel.z = dir->z;
            shots[i].vel.y = dir->y;
        }
    }
};

#endif /* GAME_CGAMECOIN_HPP */
