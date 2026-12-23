/* clNormal3D and BananaField are C++ classes: declare them before the C part names them. */
#pragma cplusplus on
#include "game/miyazakishare/DListUtil.h"
#include "game/types/clNormal3D.h"
#include "game/types/Banana.h"
#include "game/types/BananaField.h"
#pragma cplusplus reset

/* BananaField_Render (0x80196AA0): draws idle bananas, then the bouncing/fading hit ones. */

extern void Object_SetJObjRotationX(void *obj, float v);
extern void Object_SetJObjRotationZ(void *obj, float v);
extern void Object_SetColorAlphaOnly(void *obj, float a, int idx);
extern void Object_SetJObjPositionXYZ(void *obj, float x, float y, float z);
extern void Object_RenderJObjTree(void *obj, int flags);

void BananaField_Render(BananaField *self) {
    Banana *b;
    float yofs;

    if (self->model == 0 || self->items == 0 || self->count == 0) {
        return;
    }
    Object_SetJObjRotationX(self->model, 0.0f);
    Object_SetJObjRotationZ(self->model, 0.0f);
    Object_SetColorAlphaOnly(self->model, 1.0f, 0);
    b = self->items;
    yofs = (-5.0f);
    for (; b < self->items + self->count; b++) {
        if (b->state == 0) {
            Object_SetJObjPositionXYZ(self->model, b->x, yofs + b->y, b->z);
            Object_RenderJObjTree(self->model, 7);
        }
    }
    for (b = self->items; b < self->items + self->count; b++) {
        if (b->state == 1) {
            Object_SetJObjPositionXYZ(self->model, b->x, 10.0f * LUT_Sin12Bit(4.5f * b->timer) + b->y, b->z);
            Object_SetJObjRotationX(self->model, 0.017453292f * (5.0f * b->timer) * LookupCos(b->angle));
            Object_SetJObjRotationZ(self->model, 0.017453292f * (5.0f * b->timer) * LookupSin(b->angle));
            Object_SetColorAlphaOnly(self->model, 1.0f - 0.05f * b->timer, 0);
            Object_RenderJObjTree(self->model, 7);
        }
    }
}

/* BananaField_CheckCollision (0x80196C5C): tests each idle banana against the kart
 * and starts its hit animation. */

#include "game/types/Vec.h"

extern int g_characterId;
extern int BananaField_TestHitBox(int chara, float (*mtx)[4], Vec *pos, float radius); /* the caller tests only the low byte (clrlwi.) */
extern double atan2(double, double);

void BananaField_CheckCollision(BananaField *self, char *kart) {
    Banana *b;
    Vec pos;

    if (self->model == 0 || self->items == 0 || self->count == 0) {
        return;
    }
    self->hit = 0;
    for (b = self->items; b < self->items + self->count; b++) {
        if (b->state == 0) {
            pos.x = b->x;
            pos.y = 5.0f + b->y;
            pos.z = b->z;
            if ((unsigned char)BananaField_TestHitBox(g_characterId, (float (*)[4])kart, &pos, 5.0f)) {
                self->hit = 1;
                b->state = 1;
                b->timer = 0.0f;
                b->angle = atan2(*(float *)(kart + 0xC) - b->x, *(float *)(kart + 0x2C) - b->z);
            }
        } else if (b->state == 1) {
            b->timer += 1.0f;
            if (b->timer > 20.0f) {
                b->state = 2;
            }
        }
    }
}

#pragma cplusplus on
extern "C" {
void *AllocArray(int size);
void Object_SetJObjScaleXYZ(void *, float, float, float);
void Object_SetJObjRotationY(void *, float);
void clNormal3D_SetAnimLoop(void *, float, int, float, float, float);
int Object_SetAnimFrame(void *, float);
void clNormal3D_Exec(void *);
unsigned char IsSpawnTableTerminator(void *);
unsigned char Terrain_GetGroundHeight(float *pos, float *height, int, int);
/* .rodata: per-character half extents of the kart box BananaField_TestHitBox
 * tests against, then the banana model. */
const Vec g_bananaKartHalfExtents[13] = {
    { 10.0f, 10.0f, 6.0f }, /* CHARA_MARIO */
    { 10.0f, 10.0f, 6.0f }, /* CHARA_LUIGI */
    { 11.0f, 10.0f, 7.0f }, /* CHARA_WARIO */
    { 10.0f, 10.0f, 6.0f }, /* CHARA_PEACH */
    { 12.0f, 10.0f, 7.0f }, /* CHARA_BOWSER */
    { 9.0f, 10.0f, 6.0f }, /* CHARA_TOAD */
    { 12.0f, 10.0f, 7.0f }, /* CHARA_DK */
    { 10.0f, 10.0f, 6.0f }, /* CHARA_YOSHI */
    { 10.0f, 10.0f, 6.0f }, /* CHARA_PACMAN */
    { 10.0f, 10.0f, 6.0f }, /* CHARA_MSPACMAN */
    { 9.0f, 10.0f, 6.0f }, /* CHARA_BLINKY */
    { 10.0f, 10.0f, 6.0f }, /* CHARA_WALUIGI */
    { 10.0f, 10.0f, 6.0f } /* CHARA_MAMETCH */
};
}

struct SpawnEntry {
    float pos[3];
    int extra;
};

/* Where the bananas lie on the two courses that have them (.data); a row
 * with extra 2 ends a table. */
SpawnEntry g_bananaSpawnsCourse0[20] = {
    { { -46.62106f, 0.0f, -2422.17f }, 1 },
    { { 39.06827f, 0.0f, -2382.391f }, 1 },
    { { -4.229088f, 0.0f, -2535.397f }, 1 },
    { { 28.59892f, 0.0f, -2656.881f }, 1 },
    { { -67.62709f, 0.0f, -2282.911f }, 1 },
    { { -78.65156f, 0.0f, -2263.719f }, 1 },
    { { 11.86289f, 0.0f, -2284.306f }, 1 },
    { { -91.92374f, 0.0f, -1547.553f }, 1 },
    { { -78.2883f, 0.0f, -2135.666f }, 1 },
    { { -25.51591f, 0.0f, -2134.271f }, 1 },
    { { -163.3534f, 0.0f, -1848.975f }, 1 },
    { { -99.36007f, 0.0f, -1868.872f }, 1 },
    { { -117.2477f, 0.0f, -1683.208f }, 1 },
    { { -90.90722f, 0.0f, -2004.623f }, 1 },
    { { -176.5966f, 0.0f, -1999.797f }, 1 },
    { { -65.98882f, 0.0f, -2576.571f }, 1 },
    { { -38.54005f, 0.0f, -2652.055f }, 1 },
    { { -234.1125f, 0.0f, -1787.418f }, 1 },
    { { -151.7663f, 0.0f, -2120.235f }, 1 },
    { { 0.0f, 0.0f, 0.0f }, 2 },
};
SpawnEntry g_bananaSpawnsCourse1[39] = {
    { { -2.016814f, 0.0f, -2278.063f }, 1 },
    { { 42.49937f, 0.0f, -2245.146f }, 1 },
    { { -38.54005f, 0.0f, -2302.083f }, 1 },
    { { -70.90288f, 0.0f, -2601.985f }, 1 },
    { { -139.6801f, 0.0f, -2159.39f }, 1 },
    { { -82.08266f, 0.0f, -2160.786f }, 1 },
    { { -77.3456f, 0.0f, -2102.457f }, 1 },
    { { -64.47495f, 0.0f, -1499.517f }, 1 },
    { { -160.6346f, 0.0f, -1998.422f }, 1 },
    { { -111.2933f, 0.0f, -2027.907f }, 1 },
    { { -183.9399f, 0.0f, -1800.939f }, 1 },
    { { -133.671f, 0.0f, -1769.37f }, 1 },
    { { -161.8519f, 0.0f, -1686.64f }, 1 },
    { { -69.41991f, 0.0f, -2545.69f }, 1 },
    { { 33.51297f, 0.0f, -2326.099f }, 1 },
    { { -186.0772f, 0.0f, -1742.813f }, 1 },
    { { -172.3528f, 0.0f, -2044.75f }, 1 },
    { { -224.7199f, 0.0f, -1939.432f }, 1 },
    { { -200.6142f, 0.0f, -1986.072f }, 1 },
    { { -49.3842f, 0.0f, -1303.285f }, 1 },
    { { -28.88561f, 0.0f, -1229.196f }, 1 },
    { { -96.60686f, 0.0f, -1344.809f }, 1 },
    { { -113.7622f, 0.0f, -1663.898f }, 1 },
    { { -62.2958f, 0.0f, -2501.085f }, 1 },
    { { -31.4161f, 0.0f, -2525.104f }, 1 },
    { { -55.22604f, 0.0f, -1576.844f }, 1 },
    { { -54.49401f, 0.0f, -1186.084f }, 1 },
    { { -139.0738f, 0.0f, -1378.916f }, 1 },
    { { -80.1516f, 0.0f, -2096.529f }, 1 },
    { { -132.924f, 0.0f, -2097.923f }, 1 },
    { { -115.6797f, 0.0f, -1557.846f }, 1 },
    { { 1.83135f, 0.0f, -2620.555f }, 1 },
    { { -78.38966f, 0.0f, -1268.701f }, 1 },
    { { 42.42979f, 0.0f, -2629.452f }, 1 },
    { { 70.03373f, 0.0f, -2420.134f }, 1 },
    { { 13.18811f, 0.0f, -2401.583f }, 1 },
    { { -18.99855f, 0.0f, -2365.236f }, 1 },
    { { 5.107139f, 0.0f, -2569.708f }, 1 },
    { { 0.0f, 0.0f, 0.0f }, 2 },
};

/* .sdata */
SpawnEntry *g_bananaSpawnTables[2] = { g_bananaSpawnsCourse0, g_bananaSpawnsCourse1 };

BananaField::BananaField(int course) {
    SpawnEntry *spawn;
    int i;
    float height;

    model = 0;
    items = 0;
    count = 0;
    hit = 0;
    model = new clNormal3D("it_a_01_banana.dat", 1);
    Object_SetJObjScaleXYZ(model, 2.5f, 2.5f, 2.5f);
    Object_SetJObjRotationY(model, 3.141592f);
    clNormal3D_SetAnimLoop(model, 0.0f, 0, 1.0f, 0.0f, 0.0f);
    Object_SetAnimFrame(model, 153.0f);
    clNormal3D_Exec(model);
    spawn = g_bananaSpawnTables[course];
    count = 0;
    while (1) {
        if (IsSpawnTableTerminator(&spawn[count])) {
            break;
        }
        count++;
    }
    if (count <= 0) {
        count = 0;
        return;
    }
    items = (Banana *)AllocArray(count * sizeof(Banana));
    for (i = 0; i < count; i++) {
        items[i].state = 0;
        items[i].x = spawn[i].pos[0];
        items[i].y = spawn[i].pos[1];
        items[i].z = spawn[i].pos[2];
        if (Terrain_GetGroundHeight(&items[i].x, &height, 0, 0)) {
            items[i].y = height;
        }
    }
}
#ifdef __MWERKS__
#pragma cplusplus reset
#endif

/* BananaField_TestHitBox (0x80196F60): oriented-box test of a point against the kart
 * matrix, using the per-character half extents in g_bananaKartHalfExtents. */

extern float Vec3_Dot(const Vec *a, const Vec *b);
extern float Vec3_Magnitude(const Vec *v);
extern void PSVECScale(const Vec *src, Vec *dst, float s);

int BananaField_TestHitBox(int chara, float (*mtx)[4], Vec *pos, float radius) {
    const Vec *ext = &g_bananaKartHalfExtents[chara];
    Vec rel;
    Vec axis;
    float mag;
    float d;
    float lim;

    rel.x = pos->x - mtx[0][3];
    rel.y = pos->y - mtx[1][3];
    rel.z = pos->z - mtx[2][3];
    axis.x = mtx[0][1];
    axis.y = mtx[1][1];
    axis.z = mtx[2][1];
    if (Vec3_Dot(&rel, &axis) < -radius) {
        return 0;
    }
    axis.x = mtx[0][0];
    axis.y = mtx[1][0];
    axis.z = mtx[2][0];
    mag = Vec3_Magnitude(&axis);
    if (0.0f != mag) {
        PSVECScale(&axis, &axis, 1.0f / mag);
    }
    d = Vec3_Dot(&rel, &axis);
    lim = ext->z * mag + radius;
    if (d > lim) {
        return 0;
    }
    if (d < -lim) {
        return 0;
    }
    axis.x = mtx[0][2];
    axis.y = mtx[1][2];
    axis.z = mtx[2][2];
    mag = Vec3_Magnitude(&axis);
    if (0.0f != mag) {
        PSVECScale(&axis, &axis, 1.0f / mag);
    }
    d = Vec3_Dot(&rel, &axis);
    if (d > ext->x * mag + radius) {
        return 0;
    }
    return !(d < -(ext->y * mag));
}

