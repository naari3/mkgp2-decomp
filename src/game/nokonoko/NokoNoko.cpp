/* NokoNoko (the walking Koopa course objects): update, draw and init,
 * 0x80187D2C..0x801891C4. One TU: the pieces share one float pool.
 * NokoNoko_Init is C++ (new/delete with cleanup); its headers are read first
 * in C++ mode so the C part sees the same NokoNoko and clNormal3D tags. */
#include "game/os_time.h"
#include "game/mapeffect/WeatherSystem.h"
#include "game/miyazakishare/DListUtil.h"
#include "game/types/clNormal3D.h"
#include "game/types/NokoNoko.h"
extern "C" {
#include "game/types/Vec.h"
#include "game/types/NokoKind.h"
#include "game/types/NokoNoko.h"
#include "game/types/Quad.h"
#include "game/types/SpawnRow.h"

/* NokoNoko's .rodata: the path the walkers follow, the three behaviour
 * tables (one row per step, state -1 ends a table) and the model files. */
const Vec kNokoNokoPath[21] = {
    { 0.0f, 0.0f, 0.0f },
    { 1.493047f, 0.0f, -242.65889f },
    { 4.056378f, 0.0f, -601.4776f },
    { -22.345526f, 0.0f, -921.381f },
    { -16.991966f, 0.0f, -1435.6628f },
    { 134.62973f, 0.0f, -1832.4192f },
    { 465.47156f, 0.0f, -1970.9429f },
    { 748.8264f, 0.0f, -1788.9553f },
    { 819.2118f, 0.0f, -1387.4492f },
    { 827.81134f, 0.0f, -903.74207f },
    { 845.88794f, 0.0f, -511.83994f },
    { 853.3076f, 0.0f, -134.58167f },
    { 856.0699f, 0.0f, 226.98029f },
    { 859.05963f, 0.0f, 648.0602f },
    { 872.08936f, 0.0f, 984.2251f },
    { 830.0011f, 0.0f, 1372.6128f },
    { 597.60583f, 0.0f, 1715.3751f },
    { 214.77362f, 0.0f, 1748.6566f },
    { -4.925331f, 0.0f, 1416.0548f },
    { -16.69406f, 0.0f, 1000.6227f },
    { -6.274629f, 0.0f, 512.3508f }
};
/* Rows: state, model, frames, speed, turn per frame. */
const NokoKind kNokoKindsCircle[3] = {
    { 3, 2, 600, 0.4f, 0.010471974f },
    { 3, 2, 600, 0.4f, -0.010471974f },
    { -1, 0, 0, 0.0f, 0.0f }
};
const NokoKind kNokoKindsWalkTurn[3] = {
    { 2, 1, 300, 0.2f, 0.0f },
    { 1, 1, 120, 0.0f, 0.026179934f },
    { -1, 0, 0, 0.0f, 0.0f }
};
const NokoKind kNokoKindsRunPauseTurn[4] = {
    { 3, 2, 300, 0.4f, 0.0f },
    { 0, 0, 120, 0.0f, 0.0f },
    { 1, 1, 120, 0.0f, 0.026179934f },
    { -1, 0, 0, 0.0f, 0.0f }
};

/* .data */
SpawnRow g_nokoNokoSpawnTable[16] = {
    { -9.913177f, 0.0f, 1027.423f, 1 },
    { -6.332718f, 0.0f, -660.8345f, 1 },
    { -2.063799f, 0.0f, -892.5297f, 1 },
    { 853.63f, 0.0f, 1147.386f, 1 },
    { -4.590913f, 0.0f, 738.0172f, 1 },
    { 852.908f, 0.0f, -911.6636f, 1 },
    { 862.3956f, 0.0f, -609.6684f, 1 },
    { 857.0541f, 0.0f, 583.4113f, 1 },
    { -7.55184f, 0.0f, -1359.082f, 1 },
    { -1.52098f, 0.0f, -382.6711f, 1 },
    { 840.804f, 0.0f, -1180.145f, 1 },
    { 856.4055f, 0.0f, 294.809f, 1 },
    { 855.5702f, 0.0f, 895.7411f, 1 },
    { -7.107473f, 0.0f, -1138.65f, 1 },
    { 1.812272f, 0.0f, 454.6984f, 1 },
    { 0.0f, 0.0f, 0.0f, 2 }
};
const NokoKind *g_nokoNokoKindTables[3] = {
    kNokoKindsCircle, kNokoKindsWalkTurn, kNokoKindsRunPauseTurn
};
const char *g_nokoNokoAnimFiles[5] = {
    "nokonoko_tamb.dat", "nokonoko_work.dat", "nokonoko_run.dat", "nokonoko_damage.dat", 0
};

/* .sdata */
float g_nokoNokoSpeedScale = 1.0f;

/* NokoNoko::Update (0x80187D2C): walks / turns / falls one NokoNoko, makes it
 * turn back on contact with another NokoNoko, the player or a wall, and keeps
 * it on the ground. */

/* in reverse: the unit was C here, which emits zero data last-defined first */
NokoNoko *g_nokonokoHead;
int g_nokonokoRandIndex;
unsigned char g_nokonokoEnable;
float g_nokonokoHitRadius;
struct clNormal3D *g_nokonokoModels[4];
Vec g_nokonokoHitPos;

extern void PSVECAdd(Vec *a, Vec *b, Vec *out);
extern unsigned char Terrain_GetGroundHeight(Vec *pos, float *height, int a, int b);
extern unsigned char Terrain_RaycastWall(Vec *from, Vec *to, Vec *hit, Vec *normal);
extern float Vec3_Dot(Vec *a, Vec *b);
extern float Vec3_Magnitude(Vec *v);
extern void Vec3_Normalize(Vec *src, Vec *dst);
extern void Vec3_Subtract(const Vec *a, const Vec *b, Vec *out);

inline void NokoNoko::SetModel(int model) {
    if (this->model != model) {
        this->model2 = this->model;
        this->blend = 0.0f;
        this->frame2 = this->frame;
    }
}

inline void NokoNoko::TurnBack() {
    SetModel(1);
    this->kindIndex = -1;
    this->state = 1;
    this->model = 1;
    this->timer = 0x78;
    this->speed = 0.0f;
    this->radius = 0.026179934f;
}

extern struct clNormal3D *g_nokonokoModels[];
extern unsigned char Cull_SphereVisible(Vec *pos, float r);
extern void clNormal3D_Exec(struct clNormal3D *obj);
struct HSD_JObj;
extern struct HSD_JObj *Archive_GetRootJObj(struct clNormal3D *obj);
extern void ObjectTree_BlendOrCopy_Timed(struct clNormal3D *obj, struct HSD_JObj *src, struct HSD_JObj *dst, float t, struct HSD_JObj *base);
extern void Object_SetColorAlphaOnly(struct clNormal3D *obj, float a, int idx);
extern void Object_SetJObjPositionVec(struct clNormal3D *obj, Vec *pos);
extern void Object_SetJObjRotationY(struct clNormal3D *obj, float v);
extern void Object_RenderJObjTree(struct clNormal3D *obj, int flags);

/* ASSUMED: one NokoNoko is drawn by a static function that NokoNoko_Render
 * expands; its stand-alone copy is generated first and dropped by the
 * linker. That is why the pool starts with 15, 1 and 60 (the cull radius
 * and the fade of the knocked-out shell), not with Update's 0. */
void NokoNoko::Draw() {
    if (this->model == -1) {
        return;
    }
    if (!Cull_SphereVisible(&this->pos, 15.0f)) {
        return;
    }
    g_nokonokoModels[this->model]->SetAnimFrame(this->frame);
    clNormal3D_Exec(g_nokonokoModels[this->model]);
    if (this->model2 != -1) {
        g_nokonokoModels[this->model2]->SetAnimFrame(this->frame2);
        clNormal3D_Exec(g_nokonokoModels[this->model2]);
        ObjectTree_BlendOrCopy_Timed(g_nokonokoModels[this->model], Archive_GetRootJObj(g_nokonokoModels[this->model2]), Archive_GetRootJObj(g_nokonokoModels[this->model]), this->blend, Archive_GetRootJObj(g_nokonokoModels[this->model]));
    }
    if (this->model == 3) {
        Object_SetColorAlphaOnly(g_nokonokoModels[this->model], 1.0f - this->frame / 60.0f, 0);
    }
    Object_SetJObjPositionVec(g_nokonokoModels[this->model], &this->pos);
    Object_SetJObjRotationY(g_nokonokoModels[this->model], this->yaw);
    Object_RenderJObjTree(g_nokonokoModels[this->model], 7);
}

void NokoNoko::Update() {
    Vec d;
    Vec fwd;
    Vec normal;
    float h;
    float f;
    float x0, y0, z0;
    NokoNoko *n;
    int i;
    int j;
    unsigned char hitWall;

    x0 = this->pos.x;
    y0 = this->pos.y;
    z0 = this->pos.z;
    if (this->state < 4) {
        this->yaw += this->radius;
        if (this->yaw < 0.0f) {
            this->yaw += 6.283184f;
        }
        f = this->yaw;
        if (f >= 6.283184f) {
            this->yaw = f - 6.283184f;
        }
        this->pos.x += g_nokoNokoSpeedScale * (this->speed * LookupSin(this->yaw));
        this->pos.y -= 1.0f;
        this->pos.z += g_nokoNokoSpeedScale * (this->speed * LookupCos(this->yaw));
        if (this->timer > 0) {
            this->timer--;
        }
        f = (this->frame += 1.0f);
        if (f >= 60.0f) {
            this->frame = 0.0f;
        }
        if (this->timer == 0 && this->kindTable >= 0) {
            this->kindIndex++;
            if (this->kindIndex < 0) {
                this->kindIndex = 0;
            }
            if (g_nokoNokoKindTables[this->kindTable][this->kindIndex].state == -1) {
                this->kindIndex = 0;
            }
            SetModel(g_nokoNokoKindTables[this->kindTable][this->kindIndex].model);
            this->state = g_nokoNokoKindTables[this->kindTable][this->kindIndex].state;
            this->model = g_nokoNokoKindTables[this->kindTable][this->kindIndex].model;
            this->timer = g_nokoNokoKindTables[this->kindTable][this->kindIndex].timer;
            this->speed = g_nokoNokoKindTables[this->kindTable][this->kindIndex].speed;
            this->radius = g_nokoNokoKindTables[this->kindTable][this->kindIndex].radius;
        }
        if (this->speed > 0.0f) {
            for (n = g_nokonokoHead; n != 0; n = n->next) {
                if (n != this) {
                    Vec3_Subtract(&n->pos, &this->pos, &d);
                    if (Vec3_Magnitude(&d) < 20.0f) {
                        Vec3_Normalize(&d, &d);
                        fwd.x = LookupSin(this->yaw);
                        fwd.y = 0.0f;
                        fwd.z = LookupCos(this->yaw);
                        if (Vec3_Dot(&d, &fwd) > 0.4f) {
                            TurnBack();
                        }
                    }
                }
            }
            if (g_nokonokoHitRadius > 0.0f && (this->state == 2 || this->state == 3)) {
                Vec3_Subtract(&g_nokonokoHitPos, &this->pos, &d);
                if (Vec3_Magnitude(&d) < 1.5f * (8.5f + g_nokonokoHitRadius)) {
                    Vec3_Normalize(&d, &d);
                    fwd.x = LookupSin(this->yaw);
                    fwd.y = 0.0f;
                    fwd.z = LookupCos(this->yaw);
                    if (Vec3_Dot(&d, &fwd) > 0.4f) {
                        TurnBack();
                    }
                }
            }
        }
    } else if (this->state == 4) {
        this->pos.x -= 2.0f * LookupSin(this->yaw);
        this->pos.y += 1.5f - 0.05f * this->frame;
        this->pos.z -= 2.0f * LookupCos(this->yaw);
        f = (this->frame += 1.0f);
        if (f >= 60.0f) {
            this->state = 5;
            this->model = -1;
        }
    }
    {
    Quad from = { 0 };
    from.v[0].x = 8.5f + x0;
    from.v[0].y = y0;
    from.v[0].z = z0;
    from.v[1].x = x0 - 8.5f;
    from.v[1].y = y0;
    from.v[1].z = z0;
    from.v[2].x = x0;
    from.v[2].y = y0;
    from.v[2].z = 8.5f + z0;
    from.v[3].x = x0;
    from.v[3].y = y0;
    from.v[3].z = z0 - 8.5f;
    {
    Quad to = { 0 };
    to.v[0].x = 8.5f + this->pos.x;
    to.v[0].y = this->pos.y;
    to.v[0].z = this->pos.z;
    to.v[1].x = this->pos.x - 8.5f;
    to.v[1].y = this->pos.y;
    to.v[1].z = this->pos.z;
    to.v[2].x = this->pos.x;
    to.v[2].y = this->pos.y;
    to.v[2].z = 8.5f + this->pos.z;
    to.v[3].x = this->pos.x;
    to.v[3].y = this->pos.y;
    to.v[3].z = this->pos.z - 8.5f;
    hitWall = 0;
    for (i = 0; i < 4; i++) {
        if (Terrain_RaycastWall(&from.v[i], &to.v[i], &fwd, &normal)) {
            Vec3_Subtract(&fwd, &to.v[i], &d);
            d.y = 0.0f;
            PSVECAdd(&this->pos, &d, &this->pos);
            for (j = i; j < 4; j++) {
                PSVECAdd(&to.v[j], &d, &to.v[j]);
            }
            hitWall = 1;
        }
    }
    }
    }
    if (hitWall && this->state < 4) {
        TurnBack();
    }
    if (Terrain_GetGroundHeight(&this->pos, &h, 0, 0) && this->pos.y < h) {
        this->pos.y = h;
    }
    if (this->model2 != -1) {
        this->blend += 0.1f;
        if (this->blend >= 1.0f) {
            this->model2 = -1;
            this->blend = 0.0f;
            this->frame2 = 0.0f;
        }
    }
}

/* The constructor (0x801884E8): places a NokoNoko at `pos`, picks its
 * kind from the shared random table and faces it along the nearest path
 * segment. */

extern float g_randTable64[];
extern float PSVECSquareMag(const Vec *v);
extern double atan2(double y, double x);

extern double atan2(double, double);
#ifdef __MWERKS__
extern void DrawEffect_SpawnWithDescriptor(int kind, Vec pos);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void DrawEffect_SpawnWithDescriptor(int, Vec *);
static inline void DrawEffect_SpawnWithDescriptor_ByValue(int kind, Vec pos) { DrawEffect_SpawnWithDescriptor(kind, &pos); }
#define DrawEffect_SpawnWithDescriptor DrawEffect_SpawnWithDescriptor_ByValue
#endif

/* ASSUMED: a function the linker dropped. the constructor's 3 follows
 * the 10 that NokoNoko::TryHit lifts the hit effect by, so code with that 10
 * was generated in front of InitEntity. Its name and body are not known;
 * this one spawns the same effect. */
void NokoNoko::SpawnHitEffect() {
    Vec d;

    d.x = this->pos.x;
    d.y = this->pos.y;
    d.z = this->pos.z;
    d.y += 10.0f;
    DrawEffect_SpawnWithDescriptor(2, d);
}

NokoNoko::NokoNoko(Vec *pos) {
    Vec d;
    Vec rel;
    Vec nearest;
    float h;
    unsigned int i;
    unsigned int best;
    unsigned int next;
    float bestDist;
    float dist;
    float t;

    this->next = 0;
    this->pos.x = pos->x;
    this->pos.y = pos->y;
    this->pos.z = pos->z;
    this->model2 = -1;
    this->blend = 0.0f;
    this->frame2 = 0.0f;
    if (g_nokonokoRandIndex >= 0x40) {
        g_nokonokoRandIndex = 0;
    }
    {
        float r = g_randTable64[g_nokonokoRandIndex++];
        this->kindTable = 3.0f * r;
    }
    this->kindIndex = 0;
    this->state = g_nokoNokoKindTables[this->kindTable][this->kindIndex].state;
    this->model = g_nokoNokoKindTables[this->kindTable][this->kindIndex].model;
    this->timer = g_nokoNokoKindTables[this->kindTable][this->kindIndex].timer;
    this->speed = g_nokoNokoKindTables[this->kindTable][this->kindIndex].speed;
    this->radius = g_nokoNokoKindTables[this->kindTable][this->kindIndex].radius;
    this->frame = 0.0f;
    for (i = 0; i < 21; i++) {
        Vec3_Subtract(kNokoNokoPath, &this->pos, &d);
        dist = PSVECSquareMag(&d);
        if ((int)i == 0 || dist < bestDist) {
            best = i;
            bestDist = dist;
        }
    }
    nearest.x = kNokoNokoPath[best].x;
    nearest.y = kNokoNokoPath[best].y;
    nearest.z = kNokoNokoPath[best].z;
    next = best + 1;
    if (next == 21) {
        next = 0;
    }
    Vec3_Subtract(&kNokoNokoPath[next], &kNokoNokoPath[best], &d);
    Vec3_Normalize(&d, &d);
    Vec3_Subtract(&this->pos, &nearest, &rel);
    t = Vec3_Dot(&rel, &d);
    nearest.x = d.x * t + nearest.x;
    nearest.y = d.y * t + nearest.y;
    nearest.z = d.z * t + nearest.z;
    rel.x = nearest.x - this->pos.x;
    rel.y = 0.0f;
    rel.z = nearest.z - this->pos.z;
    Vec3_Normalize(&rel, &rel);
    this->yaw = atan2(rel.x, rel.z);
    if (Terrain_GetGroundHeight(&this->pos, &h, 0, 0)) {
        this->pos.y = h;
    }
}

/* NokoNoko_FindNearest (0x801887BC): nearest live NokoNoko (state < 4) to a point. */

int NokoNoko_FindNearest(const Vec *pos, Vec *out) {
    NokoNoko *best;
    NokoNoko *n;
    float bestDist;
    float d;
    Vec diff;

    if (pos == 0 || out == 0) {
        return 0;
    }
    best = 0;
    for (n = g_nokonokoHead; n != 0; n = n->next) {
        if (n->state < 4) {
            Vec3_Subtract(pos, &n->pos, &diff);
            if (best == 0) {
                best = n;
                bestDist = PSVECSquareMag(&diff);
            } else {
                d = PSVECSquareMag(&diff);
                if (d < bestDist) {
                    best = n;
                    bestDist = d;
                }
            }
        }
    }
    if (best != 0) {
        out->x = best->pos.x;
        out->y = best->pos.y;
        out->z = best->pos.z;
        return 1;
    }
    return 0;
}

/* NokoNoko_CheckHitAndKill (0x801888B8): knocks out every NokoNoko inside the given
 * sphere; returns 1 if any was hit. */

inline unsigned char NokoNoko::TryHit(Vec *pos, float r, Vec *out) {
    Vec d;

    if (this->state >= 4) {
        return 0;
    }
    d.x = pos->x - this->pos.x;
    d.y = pos->y - (8.5f + this->pos.y);
    d.z = pos->z - this->pos.z;
    if (Vec3_Magnitude(&d) < r) {
        Vec3_Normalize(&d, &d);
        this->pos.x = pos->x - d.x * r;
        this->pos.y = pos->y - d.y * r;
        this->pos.z = pos->z - d.z * r;
        this->yaw = atan2(d.x, d.z);
        SoundMgr_PlaySE(0xCB);
        d.x = this->pos.x;
        d.y = this->pos.y;
        d.z = this->pos.z;
        d.y += 10.0f;
        DrawEffect_SpawnWithDescriptor(2, d);
        this->state = 4;
        this->model = 3;
        this->frame = 0.0f;
        this->speed = 0.0f;
        this->radius = 0.0f;
        this->model2 = this->model;
        this->blend = 0.0f;
        this->frame2 = this->frame;
        if (out != 0) {
            out->x = d.x;
            out->y = d.y;
            out->z = d.z;
        }
        return 1;
    }
    return 0;
}

int NokoNoko_CheckHitAndKill(Vec *pos, Vec *out, float radius) {
    int hit;
    NokoNoko *n;
    float r;

    if (g_nokonokoEnable == 0 || pos == 0 || radius <= 0.0f) {
#ifdef __MWERKS__
        return; /* sic: original returns whatever is in r3 */
#else /* C++ needs a value: r3 still holds pos here (matching_rules 54) */
        return (int)(unsigned long)pos;
#endif
    }
    hit = 0;
    g_nokonokoHitPos.x = pos->x;
    g_nokonokoHitPos.y = pos->y;
    g_nokonokoHitPos.z = pos->z;
    r = 8.5f + radius;
    g_nokonokoHitRadius = radius;
    for (n = g_nokonokoHead; n != 0; n = n->next) {
        if (n->TryHit(pos, r, out) == 1) {
            hit = 1;
        }
    }
    return hit;
}

int NokoNoko_CountDefeated(void) {
    int count;
    NokoNoko *p;

    if (g_nokonokoEnable == 0) {
        return 0;
    }
    count = 0;
    for (p = g_nokonokoHead; p != 0; p = p->next) {
        if (p->state >= 4) {
            count = count + 1;
        }
    }
    return count;
}

/* NokoNoko_Render (0x80188B24): draws every visible NokoNoko, blending the secondary animation. */

void NokoNoko_Render(void) {
    NokoNoko *n;

    if (g_nokonokoEnable == 0) {
        return;
    }
    for (n = g_nokonokoHead; n != 0; n = n->next) {
        n->Draw();
    }
}


void NokoNoko_StopAllAlive(void) {
    NokoNoko *p;

    if (g_nokonokoEnable == 0) {
        return;
    }
    p = g_nokonokoHead;
    for (; p != 0; p = p->next) {
        if (p->state < 4) {
            p->state = 0;
            p->model = 0;
            p->timer = -1;
            p->speed = 0.0f;
            p->radius = 0.0f;
        }
    }
}

void NokoNoko_UpdateAll(void) {
    NokoNoko *p;

    if (g_nokonokoEnable == 0) {
        return;
    }
    for (p = g_nokonokoHead; p != 0; p = p->next) {
        p->Update();
    }
}

extern struct clNormal3D *g_nokonokoModels[4];
extern unsigned int OSGetTick(void);
extern void MemoryManager_TimedFree(void *p);
extern void Object_DtorWithGXSync(void *obj, int flag);

void NokoNoko_Shutdown(void) {
    int i;
    unsigned int t;
    if (g_nokonokoEnable) {
        while (g_nokonokoHead != 0) {
            NokoNoko *n = g_nokonokoHead;
            g_nokonokoHead = n->next;
            if (n != 0) {
                MemoryManager_TimedFree(n);
            }
        }
        for (i = 0; i < 4; i++) {
            if (g_nokonokoModels[i] != 0) {
                Object_DtorWithGXSync(g_nokonokoModels[i], 1);
            }
        }
    }
    g_nokonokoModels[0] = 0;
    g_nokonokoHead = 0;
    g_nokonokoModels[1] = 0;
    g_nokonokoModels[2] = 0;
    g_nokonokoModels[3] = 0;
    t = OSTicksToSeconds(OSGetTick());
    g_nokonokoEnable = 0;
    g_nokonokoHitPos.x = 0.0f;
    g_nokonokoHitPos.y = 0.0f;
    g_nokonokoHitPos.z = 0.0f;
    g_nokonokoHitRadius = 0.0f;
    g_nokonokoRandIndex = (int)t % 64;
}

/* ---- NokoNoko_Init ---- */
} /* extern "C" */
/* Observed allocation sizes; external constructors own unobserved fields.
 * Automatic new-expression cleanup replaces the old manual exception tables. */
#include "game/types/SpawnRow.h"
extern "C" {
extern struct clNormal3D *g_nokonokoModels[];
extern Vec g_nokonokoHitPos;
extern const char *g_nokoNokoAnimFiles[];
extern SpawnRow g_nokoNokoSpawnTable[];
extern float g_nokoNokoSpeedScale, g_nokonokoHitRadius;
unsigned int OSGetTick(void);
unsigned char IsSpawnTableTerminator(const SpawnRow *);
int clNormal3D_SetAnimLoop(clNormal3D *, float, unsigned int, float, float, float);
void Object_SetJObjScaleXYZ(clNormal3D *, float, float, float);
}
static inline void DestroyNormals() {
    clNormal3D **cursor = g_nokonokoModels;
    int i = 0;
    for (; i < 4; ++i, ++cursor) {
        if (*cursor) delete *cursor;
    }
}
extern "C" void NokoNoko_Init(float value) {
    int i;
    if (g_nokonokoEnable) {
        while (g_nokonokoHead) {
            NokoNoko *p = g_nokonokoHead;
            g_nokonokoHead = p->next;
            delete p;
        }
        DestroyNormals();
    }
    g_nokonokoHead = 0;
    for (i = 0; i < 4; i++) {
        g_nokonokoModels[i] = 0;
    }
    unsigned int tick = OSGetTick();
    int seconds = (int)(tick / (*(volatile unsigned int *)0x800000F8 >> 2));
    g_nokonokoEnable = 0;
    g_nokonokoHitPos.x = 0.0f;
    g_nokonokoHitPos.y = 0.0f;
    g_nokonokoHitPos.z = 0.0f;
    g_nokonokoHitRadius = 0.0f;
    g_nokonokoRandIndex = seconds % 64;
    g_nokonokoModels[0] = new clNormal3D(g_nokoNokoAnimFiles[0], 0);
    clNormal3D_SetAnimLoop(g_nokonokoModels[0], 0.0f, 0, 1.0f, 0.0f, 0.0f);
    Object_SetJObjScaleXYZ(g_nokonokoModels[0], 1.7f, 1.7f, 1.7f);
    g_nokonokoModels[1] = new clNormal3D(g_nokoNokoAnimFiles[1], 0);
    clNormal3D_SetAnimLoop(g_nokonokoModels[1], 0.0f, 0, 1.0f, 0.0f, 0.0f);
    Object_SetJObjScaleXYZ(g_nokonokoModels[1], 1.7f, 1.7f, 1.7f);
    g_nokonokoModels[2] = new clNormal3D(g_nokoNokoAnimFiles[2], 0);
    clNormal3D_SetAnimLoop(g_nokonokoModels[2], 0.0f, 0, 1.0f, 0.0f, 0.0f);
    Object_SetJObjScaleXYZ(g_nokonokoModels[2], 1.7f, 1.7f, 1.7f);
    g_nokonokoModels[3] = new clNormal3D(g_nokoNokoAnimFiles[3], 1);
    clNormal3D_SetAnimLoop(g_nokonokoModels[3], 0.0f, 0, 1.0f, 0.0f, 0.0f);
    Object_SetJObjScaleXYZ(g_nokonokoModels[3], 1.7f, 1.7f, 1.7f);
    NokoNoko *tail = 0;
    for (SpawnRow *row = g_nokoNokoSpawnTable; !IsSpawnTableTerminator(row); ++row) {
        Vec pos;
        pos.x = row->x;
        pos.y = row->y;
        pos.z = row->z;
        NokoNoko *node = new NokoNoko(&pos);
        if (node) {
            if (tail) tail->next = node;
            else g_nokonokoHead = node;
            tail = node;
        }
    }
    g_nokoNokoSpeedScale = value;
    g_nokonokoHitPos.x = 0.0f;
    g_nokonokoHitPos.y = 0.0f;
    g_nokonokoHitPos.z = 0.0f;
    g_nokonokoHitRadius = 0.0f;
    g_nokonokoEnable = 1;
}
