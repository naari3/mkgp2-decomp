/* NokoNoko (the walking Koopa course objects): update, draw and init,
 * 0x80187D2C..0x801891C4. One TU: the pieces share one float pool.
 * NokoNoko_Init is C++ (new/delete with cleanup); its headers are read first
 * in C++ mode so the C part sees the same NokoNoko and clNormal3D tags. */
#pragma cplusplus on
#include "game/types/clNormal3D.h"
#include "game/types/NokoNoko.h"
#pragma cplusplus reset
#include "game/types/Vec.h"
#include "game/types/NokoKind.h"
#include "game/types/NokoNoko.h"
#include "game/types/Quad.h"
#include "game/types/SpawnRow.h"

/* NokoNoko's .rodata: the path the walkers follow, the three behaviour
 * tables (one row per step, state -1 ends a table) and the model files. */
const Vec NokoNoko_InitEntity_rodata_80377450[21] = {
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
const NokoKind NokoNoko_rodata_8037754C[3] = {
    { 3, 2, 600, 0.4f, 0.010471974f },
    { 3, 2, 600, 0.4f, -0.010471974f },
    { -1, 0, 0, 0.0f, 0.0f }
};
const NokoKind NokoNoko_rodata_80377588[3] = {
    { 2, 1, 300, 0.2f, 0.0f },
    { 1, 1, 120, 0.0f, 0.026179934f },
    { -1, 0, 0, 0.0f, 0.0f }
};
const NokoKind NokoNoko_rodata_803775C4[4] = {
    { 3, 2, 300, 0.4f, 0.0f },
    { 0, 0, 120, 0.0f, 0.0f },
    { 1, 1, 120, 0.0f, 0.026179934f },
    { -1, 0, 0, 0.0f, 0.0f }
};
const char lbl_80377614[] = "nokonoko_tamb.dat";
const char lbl_80377628[] = "nokonoko_work.dat";
const char lbl_8037763C[] = "nokonoko_run.dat";
const char lbl_80377650[] = "nokonoko_damage.dat";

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
    NokoNoko_rodata_8037754C, NokoNoko_rodata_80377588, NokoNoko_rodata_803775C4
};
const char *g_nokoNokoAnimFiles[5] = {
    lbl_80377614, lbl_80377628, lbl_8037763C, lbl_80377650, 0
};

/* .sdata */
float g_nokoNokoSpeedScale = 1.0f;

#pragma push
#pragma use_lmw_stmw on
/* NokoNoko_Update (0x80187D2C): walks / turns / falls one NokoNoko, makes it
 * turn back on contact with another NokoNoko, the player or a wall, and keeps
 * it on the ground. */

Vec g_nokonokoHitPos;
struct clNormal3D *g_nokonokoModels[4];
float g_nokonokoHitRadius;
unsigned char g_nokonokoEnable;
int g_nokonokoRandIndex;
NokoNoko *g_nokonokoHead;

/* Zero quads NokoNoko_Update copies into its probe segments (the tail of
 * the unit's .rodata). */
const Quad NokoNoko_Update_rodata_80377664 = { 0 };
const Quad NokoNoko_Update_rodata_80377694 = { 0 };
extern float LookupSin(float a);
extern float LookupCos(float a);
extern void PSVECAdd(Vec *a, Vec *b, Vec *out);
extern unsigned char Terrain_GetGroundHeight(Vec *pos, float *height, int a, int b);
extern unsigned char Terrain_RaycastWall(Vec *from, Vec *to, Vec *hit, Vec *normal);
extern float Vec3_Dot(Vec *a, Vec *b);
extern float Vec3_Magnitude(Vec *v);
extern void Vec3_Normalize(Vec *src, Vec *dst);
extern void Vec3_Subtract(const Vec *a, const Vec *b, Vec *out);

static inline void NokoNoko_SetModel(NokoNoko *n, int model) {
    if (n->model != model) {
        n->model2 = n->model;
        n->blend = 0.0f;
        n->frame2 = n->frame;
    }
}

static inline void NokoNoko_TurnBack(NokoNoko *n) {
    NokoNoko_SetModel(n, 1);
    n->kindIndex = -1;
    n->state = 1;
    n->model = 1;
    n->timer = 0x78;
    n->speed = 0.0f;
    n->radius = 0.026179934f;
}

extern struct clNormal3D *g_nokonokoModels[];
extern unsigned char Cull_SphereVisible(Vec *pos, float r);
extern void Object_SetField8_AndDirty(void *obj, float v);
extern void clNormal3D_Exec(void *obj);
extern void *Archive_GetRootJObj(void *obj);
extern void ObjectTree_BlendOrCopy_Timed(void *obj, void *src, void *dst, float t, void *base);
extern void Object_SetColorAlphaOnly(void *obj, float a, int idx);
extern void Object_SetJObjPositionVec(void *obj, Vec *pos);
extern void Object_SetJObjRotationY(void *obj, float v);
extern void Object_RenderJObjTree(void *obj, int flags);

/* ASSUMED: one NokoNoko is drawn by a static function that NokoNoko_Render
 * expands; its stand-alone copy is generated first and dropped by the
 * linker. That is why the pool starts with 15, 1 and 60 (the cull radius
 * and the fade of the knocked-out shell), not with NokoNoko_Update's 0. */
static void NokoNoko_Draw(NokoNoko *n) {
    if (n->model == -1) {
        return;
    }
    if (!Cull_SphereVisible(&n->pos, 15.0f)) {
        return;
    }
    Object_SetField8_AndDirty(g_nokonokoModels[n->model], n->frame);
    clNormal3D_Exec(g_nokonokoModels[n->model]);
    if (n->model2 != -1) {
        Object_SetField8_AndDirty(g_nokonokoModels[n->model2], n->frame2);
        clNormal3D_Exec(g_nokonokoModels[n->model2]);
        ObjectTree_BlendOrCopy_Timed(g_nokonokoModels[n->model], Archive_GetRootJObj(g_nokonokoModels[n->model2]), Archive_GetRootJObj(g_nokonokoModels[n->model]), n->blend, Archive_GetRootJObj(g_nokonokoModels[n->model]));
    }
    if (n->model == 3) {
        Object_SetColorAlphaOnly(g_nokonokoModels[n->model], 1.0f - n->frame / 60.0f, 0);
    }
    Object_SetJObjPositionVec(g_nokonokoModels[n->model], &n->pos);
    Object_SetJObjRotationY(g_nokonokoModels[n->model], n->yaw);
    Object_RenderJObjTree(g_nokonokoModels[n->model], 7);
}

void NokoNoko_Update(NokoNoko *self) {
    Quad from;
    Quad to;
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

    x0 = self->pos.x;
    y0 = self->pos.y;
    z0 = self->pos.z;
    if (self->state < 4) {
        self->yaw += self->radius;
        if (self->yaw < 0.0f) {
            self->yaw += 6.283184f;
        }
        f = self->yaw;
        if (f >= 6.283184f) {
            self->yaw = f - 6.283184f;
        }
        self->pos.x += g_nokoNokoSpeedScale * (self->speed * LookupSin(self->yaw));
        self->pos.y -= 1.0f;
        self->pos.z += g_nokoNokoSpeedScale * (self->speed * LookupCos(self->yaw));
        if (self->timer > 0) {
            self->timer--;
        }
        f = (self->frame += 1.0f);
        if (f >= 60.0f) {
            self->frame = 0.0f;
        }
        if (self->timer == 0 && self->kindTable >= 0) {
            self->kindIndex++;
            if (self->kindIndex < 0) {
                self->kindIndex = 0;
            }
            if (g_nokoNokoKindTables[self->kindTable][self->kindIndex].state == -1) {
                self->kindIndex = 0;
            }
            NokoNoko_SetModel(self, g_nokoNokoKindTables[self->kindTable][self->kindIndex].model);
            self->state = g_nokoNokoKindTables[self->kindTable][self->kindIndex].state;
            self->model = g_nokoNokoKindTables[self->kindTable][self->kindIndex].model;
            self->timer = g_nokoNokoKindTables[self->kindTable][self->kindIndex].timer;
            self->speed = g_nokoNokoKindTables[self->kindTable][self->kindIndex].speed;
            self->radius = g_nokoNokoKindTables[self->kindTable][self->kindIndex].radius;
        }
        if (self->speed > 0.0f) {
            for (n = g_nokonokoHead; n != 0; n = n->next) {
                if (n != self) {
                    Vec3_Subtract(&n->pos, &self->pos, &d);
                    if (Vec3_Magnitude(&d) < 20.0f) {
                        Vec3_Normalize(&d, &d);
                        fwd.x = LookupSin(self->yaw);
                        fwd.y = 0.0f;
                        fwd.z = LookupCos(self->yaw);
                        if (Vec3_Dot(&d, &fwd) > 0.4f) {
                            NokoNoko_TurnBack(self);
                        }
                    }
                }
            }
            if (g_nokonokoHitRadius > 0.0f && (self->state == 2 || self->state == 3)) {
                Vec3_Subtract(&g_nokonokoHitPos, &self->pos, &d);
                if (Vec3_Magnitude(&d) < 1.5f * (8.5f + g_nokonokoHitRadius)) {
                    Vec3_Normalize(&d, &d);
                    fwd.x = LookupSin(self->yaw);
                    fwd.y = 0.0f;
                    fwd.z = LookupCos(self->yaw);
                    if (Vec3_Dot(&d, &fwd) > 0.4f) {
                        NokoNoko_TurnBack(self);
                    }
                }
            }
        }
    } else if (self->state == 4) {
        self->pos.x -= 2.0f * LookupSin(self->yaw);
        self->pos.y += 1.5f - 0.05f * self->frame;
        self->pos.z -= 2.0f * LookupCos(self->yaw);
        f = (self->frame += 1.0f);
        if (f >= 60.0f) {
            self->state = 5;
            self->model = -1;
        }
    }
    from = NokoNoko_Update_rodata_80377664;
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
    to = NokoNoko_Update_rodata_80377694;
    to.v[0].x = 8.5f + self->pos.x;
    to.v[0].y = self->pos.y;
    to.v[0].z = self->pos.z;
    to.v[1].x = self->pos.x - 8.5f;
    to.v[1].y = self->pos.y;
    to.v[1].z = self->pos.z;
    to.v[2].x = self->pos.x;
    to.v[2].y = self->pos.y;
    to.v[2].z = 8.5f + self->pos.z;
    to.v[3].x = self->pos.x;
    to.v[3].y = self->pos.y;
    to.v[3].z = self->pos.z - 8.5f;
    hitWall = 0;
    for (i = 0; i < 4; i++) {
        if (Terrain_RaycastWall(&from.v[i], &to.v[i], &fwd, &normal)) {
            Vec3_Subtract(&fwd, &to.v[i], &d);
            d.y = 0.0f;
            PSVECAdd(&self->pos, &d, &self->pos);
            for (j = i; j < 4; j++) {
                PSVECAdd(&to.v[j], &d, &to.v[j]);
            }
            hitWall = 1;
        }
    }
    if (hitWall && self->state < 4) {
        NokoNoko_TurnBack(self);
    }
    if (Terrain_GetGroundHeight(&self->pos, &h, 0, 0) && self->pos.y < h) {
        self->pos.y = h;
    }
    if (self->model2 != -1) {
        self->blend += 0.1f;
        if (self->blend >= 1.0f) {
            self->model2 = -1;
            self->blend = 0.0f;
            self->frame2 = 0.0f;
        }
    }
}

/* NokoNoko_InitEntity (0x801884E8): places a NokoNoko at `pos`, picks its
 * kind from the shared random table and faces it along the nearest path
 * segment. */

extern float g_randTable64[];
extern float PSVECSquareMag(const Vec *v);
extern double atan2(double y, double x);

extern double atan2(double, double);
extern void SoundMgr_PlaySE(int id);
#ifdef __MWERKS__
extern void DrawEffect_SpawnWithDescriptor(int kind, Vec pos);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void DrawEffect_SpawnWithDescriptor(int, Vec *);
static inline void DrawEffect_SpawnWithDescriptor_ByValue(int kind, Vec pos) { DrawEffect_SpawnWithDescriptor(kind, &pos); }
#define DrawEffect_SpawnWithDescriptor DrawEffect_SpawnWithDescriptor_ByValue
#endif

/* ASSUMED: a function the linker dropped. NokoNoko_InitEntity's 3 follows
 * the 10 that NokoNoko_TryHit lifts the hit effect by, so code with that 10
 * was generated in front of InitEntity. Its name and body are not known;
 * this one spawns the same effect. */
void NokoNoko_SpawnHitEffect(NokoNoko *n) {
    Vec d;

    d.x = n->pos.x;
    d.y = n->pos.y;
    d.z = n->pos.z;
    d.y += 10.0f;
    DrawEffect_SpawnWithDescriptor(2, d);
}

NokoNoko *NokoNoko_InitEntity(NokoNoko *self, Vec *pos) {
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

    self->next = 0;
    self->pos.x = pos->x;
    self->pos.y = pos->y;
    self->pos.z = pos->z;
    self->model2 = -1;
    self->blend = 0.0f;
    self->frame2 = 0.0f;
    if (g_nokonokoRandIndex >= 0x40) {
        g_nokonokoRandIndex = 0;
    }
    {
        float r = g_randTable64[g_nokonokoRandIndex++];
        self->kindTable = 3.0f * r;
    }
    self->kindIndex = 0;
    self->state = g_nokoNokoKindTables[self->kindTable][self->kindIndex].state;
    self->model = g_nokoNokoKindTables[self->kindTable][self->kindIndex].model;
    self->timer = g_nokoNokoKindTables[self->kindTable][self->kindIndex].timer;
    self->speed = g_nokoNokoKindTables[self->kindTable][self->kindIndex].speed;
    self->radius = g_nokoNokoKindTables[self->kindTable][self->kindIndex].radius;
    self->frame = 0.0f;
    for (i = 0; i < 21; i++) {
        Vec3_Subtract(NokoNoko_InitEntity_rodata_80377450, &self->pos, &d);
        dist = PSVECSquareMag(&d);
        if ((int)i == 0 || dist < bestDist) {
            best = i;
            bestDist = dist;
        }
    }
    nearest.x = NokoNoko_InitEntity_rodata_80377450[best].x;
    nearest.y = NokoNoko_InitEntity_rodata_80377450[best].y;
    nearest.z = NokoNoko_InitEntity_rodata_80377450[best].z;
    next = best + 1;
    if (next == 21) {
        next = 0;
    }
    Vec3_Subtract(&NokoNoko_InitEntity_rodata_80377450[next], &NokoNoko_InitEntity_rodata_80377450[best], &d);
    Vec3_Normalize(&d, &d);
    Vec3_Subtract(&self->pos, &nearest, &rel);
    t = Vec3_Dot(&rel, &d);
    nearest.x = d.x * t + nearest.x;
    nearest.y = d.y * t + nearest.y;
    nearest.z = d.z * t + nearest.z;
    rel.x = nearest.x - self->pos.x;
    rel.y = 0.0f;
    rel.z = nearest.z - self->pos.z;
    Vec3_Normalize(&rel, &rel);
    self->yaw = atan2(rel.x, rel.z);
    if (Terrain_GetGroundHeight(&self->pos, &h, 0, 0)) {
        self->pos.y = h;
    }
    return self;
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

static inline unsigned char NokoNoko_TryHit(NokoNoko *n, Vec *pos, float r, Vec *out) {
    Vec d;

    if (n->state >= 4) {
        return 0;
    }
    d.x = pos->x - n->pos.x;
    d.y = pos->y - (8.5f + n->pos.y);
    d.z = pos->z - n->pos.z;
    if (Vec3_Magnitude(&d) < r) {
        Vec3_Normalize(&d, &d);
        n->pos.x = pos->x - d.x * r;
        n->pos.y = pos->y - d.y * r;
        n->pos.z = pos->z - d.z * r;
        n->yaw = atan2(d.x, d.z);
        SoundMgr_PlaySE(0xCB);
        d.x = n->pos.x;
        d.y = n->pos.y;
        d.z = n->pos.z;
        d.y += 10.0f;
        DrawEffect_SpawnWithDescriptor(2, d);
        n->state = 4;
        n->model = 3;
        n->frame = 0.0f;
        n->speed = 0.0f;
        n->radius = 0.0f;
        n->model2 = n->model;
        n->blend = 0.0f;
        n->frame2 = n->frame;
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
        return; /* sic: original returns whatever is in r3 */
    }
    hit = 0;
    g_nokonokoHitPos.x = pos->x;
    g_nokonokoHitPos.y = pos->y;
    g_nokonokoHitPos.z = pos->z;
    r = 8.5f + radius;
    g_nokonokoHitRadius = radius;
    for (n = g_nokonokoHead; n != 0; n = n->next) {
        if (NokoNoko_TryHit(n, pos, r, out) == 1) {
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
        NokoNoko_Draw(n);
    }
}

extern void NokoNoko_Update(NokoNoko *p);

void NokoNoko_StopAllAlive(void) {
    NokoNoko *p;
    float fVar1;

    if (g_nokonokoEnable == 0) {
        return;
    }
    p = g_nokonokoHead;
    fVar1 = 0.0f;
    for (; p != 0; p = p->next) {
        if (p->state < 4) {
            p->state = 0;
            p->model = 0;
            p->timer = -1;
            p->speed = fVar1;
            p->radius = fVar1;
        }
    }
}

void NokoNoko_UpdateAll(void) {
    NokoNoko *p;

    if (g_nokonokoEnable == 0) {
        return;
    }
    for (p = g_nokonokoHead; p != 0; p = p->next) {
        NokoNoko_Update(p);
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
    t = OSGetTick() / (*(unsigned int *)0x800000F8 / 4);
    g_nokonokoEnable = 0;
    g_nokonokoHitPos.x = 0.0f;
    g_nokonokoHitPos.y = 0.0f;
    g_nokonokoHitPos.z = 0.0f;
    g_nokonokoHitRadius = 0.0f;
    g_nokonokoRandIndex = (int)t % 64;
}

/* ---- NokoNoko_Init ---- */
#pragma cplusplus on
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
int clNormal3D_SetScale(clNormal3D *, float, unsigned int, float, float, float);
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
    if (g_nokonokoEnable) {
        while (g_nokonokoHead) {
            NokoNoko *p = g_nokonokoHead;
            g_nokonokoHead = p->next;
            delete p;
        }
        DestroyNormals();
    }
    g_nokonokoHead = 0;
    g_nokonokoModels[0] = 0;
    g_nokonokoModels[1] = 0;
    g_nokonokoModels[2] = 0;
    g_nokonokoModels[3] = 0;
    unsigned int tick = OSGetTick();
    int seconds = (int)(tick / (*(volatile unsigned int *)0x800000F8 >> 2));
    g_nokonokoEnable = 0;
    g_nokonokoHitPos.x = 0.0f;
    g_nokonokoHitPos.y = 0.0f;
    g_nokonokoHitPos.z = 0.0f;
    g_nokonokoHitRadius = 0.0f;
    g_nokonokoRandIndex = seconds % 64;
    g_nokonokoModels[0] = new clNormal3D(g_nokoNokoAnimFiles[0], 0);
    clNormal3D_SetScale(g_nokonokoModels[0], 0.0f, 0, 1.0f, 0.0f, 0.0f);
    Object_SetJObjScaleXYZ(g_nokonokoModels[0], 1.7f, 1.7f, 1.7f);
    g_nokonokoModels[1] = new clNormal3D(g_nokoNokoAnimFiles[1], 0);
    clNormal3D_SetScale(g_nokonokoModels[1], 0.0f, 0, 1.0f, 0.0f, 0.0f);
    Object_SetJObjScaleXYZ(g_nokonokoModels[1], 1.7f, 1.7f, 1.7f);
    g_nokonokoModels[2] = new clNormal3D(g_nokoNokoAnimFiles[2], 0);
    clNormal3D_SetScale(g_nokonokoModels[2], 0.0f, 0, 1.0f, 0.0f, 0.0f);
    Object_SetJObjScaleXYZ(g_nokonokoModels[2], 1.7f, 1.7f, 1.7f);
    g_nokonokoModels[3] = new clNormal3D(g_nokoNokoAnimFiles[3], 1);
    clNormal3D_SetScale(g_nokonokoModels[3], 0.0f, 0, 1.0f, 0.0f, 0.0f);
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

