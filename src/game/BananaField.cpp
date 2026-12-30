/* BananaField (0x80196AA0..0x80197130): the bananas laid on the course in
 * the WC challenge, which is driven in reverse (clCGameWC; table 1 for its
 * ura version): it_a_01_banana.dat at each point of the spawn table,
 * drawing, the kart collision that knocks one away, and the constructor. */
#include "game/DegToRad.h"
#include "game/miyazakishare/DListUtil.h"
#include "game/GameIds.h"
#include "game/clNormal3D.h"
#include "game/types/Banana.h"
#include "game/types/BananaField.h"
#include "game/types/math_fns.h"
#include "game/types/Vec.h"
#include "game/clGame.h"
#include "game/types/operator_new.h"
#include "game/Terrain.h"
#include "game/types/SpawnRow.h"
#include <dolphin/mtx.h>
extern bool BananaField_TestHitBox(int chara, float (*mtx)[4], Vec *pos, float radius);

/* .rodata: per-character reach of the kart box BananaField_TestHitBox tests
 * against: x how far it reaches along the kart's +Z axis, y along -Z, z half
 * its width (X). Then the banana model. */
const Vec g_bananaKartHalfExtents[CHARA_COUNT] = {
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

/* Where the bananas lie in the WC challenge (0) and its ura version (1)
 * (.data); a row with flags 2 ends a table (SpawnRow::IsEnd). */
SpawnRow g_bananaSpawnsCourse0[20] = {
    { -46.62106f, 0.0f, -2422.17f, 1 },
    { 39.06827f, 0.0f, -2382.391f, 1 },
    { -4.229088f, 0.0f, -2535.397f, 1 },
    { 28.59892f, 0.0f, -2656.881f, 1 },
    { -67.62709f, 0.0f, -2282.911f, 1 },
    { -78.65156f, 0.0f, -2263.719f, 1 },
    { 11.86289f, 0.0f, -2284.306f, 1 },
    { -91.92374f, 0.0f, -1547.553f, 1 },
    { -78.2883f, 0.0f, -2135.666f, 1 },
    { -25.51591f, 0.0f, -2134.271f, 1 },
    { -163.3534f, 0.0f, -1848.975f, 1 },
    { -99.36007f, 0.0f, -1868.872f, 1 },
    { -117.2477f, 0.0f, -1683.208f, 1 },
    { -90.90722f, 0.0f, -2004.623f, 1 },
    { -176.5966f, 0.0f, -1999.797f, 1 },
    { -65.98882f, 0.0f, -2576.571f, 1 },
    { -38.54005f, 0.0f, -2652.055f, 1 },
    { -234.1125f, 0.0f, -1787.418f, 1 },
    { -151.7663f, 0.0f, -2120.235f, 1 },
    { 0.0f, 0.0f, 0.0f, 2 },
};
SpawnRow g_bananaSpawnsCourse1[39] = {
    { -2.016814f, 0.0f, -2278.063f, 1 },
    { 42.49937f, 0.0f, -2245.146f, 1 },
    { -38.54005f, 0.0f, -2302.083f, 1 },
    { -70.90288f, 0.0f, -2601.985f, 1 },
    { -139.6801f, 0.0f, -2159.39f, 1 },
    { -82.08266f, 0.0f, -2160.786f, 1 },
    { -77.3456f, 0.0f, -2102.457f, 1 },
    { -64.47495f, 0.0f, -1499.517f, 1 },
    { -160.6346f, 0.0f, -1998.422f, 1 },
    { -111.2933f, 0.0f, -2027.907f, 1 },
    { -183.9399f, 0.0f, -1800.939f, 1 },
    { -133.671f, 0.0f, -1769.37f, 1 },
    { -161.8519f, 0.0f, -1686.64f, 1 },
    { -69.41991f, 0.0f, -2545.69f, 1 },
    { 33.51297f, 0.0f, -2326.099f, 1 },
    { -186.0772f, 0.0f, -1742.813f, 1 },
    { -172.3528f, 0.0f, -2044.75f, 1 },
    { -224.7199f, 0.0f, -1939.432f, 1 },
    { -200.6142f, 0.0f, -1986.072f, 1 },
    { -49.3842f, 0.0f, -1303.285f, 1 },
    { -28.88561f, 0.0f, -1229.196f, 1 },
    { -96.60686f, 0.0f, -1344.809f, 1 },
    { -113.7622f, 0.0f, -1663.898f, 1 },
    { -62.2958f, 0.0f, -2501.085f, 1 },
    { -31.4161f, 0.0f, -2525.104f, 1 },
    { -55.22604f, 0.0f, -1576.844f, 1 },
    { -54.49401f, 0.0f, -1186.084f, 1 },
    { -139.0738f, 0.0f, -1378.916f, 1 },
    { -80.1516f, 0.0f, -2096.529f, 1 },
    { -132.924f, 0.0f, -2097.923f, 1 },
    { -115.6797f, 0.0f, -1557.846f, 1 },
    { 1.83135f, 0.0f, -2620.555f, 1 },
    { -78.38966f, 0.0f, -1268.701f, 1 },
    { 42.42979f, 0.0f, -2629.452f, 1 },
    { 70.03373f, 0.0f, -2420.134f, 1 },
    { 13.18811f, 0.0f, -2401.583f, 1 },
    { -18.99855f, 0.0f, -2365.236f, 1 },
    { 5.107139f, 0.0f, -2569.708f, 1 },
    { 0.0f, 0.0f, 0.0f, 2 },
};

/* .sdata */
SpawnRow *g_bananaSpawnTables[2] = { g_bananaSpawnsCourse0, g_bananaSpawnsCourse1 };

/* Whether pos, grown by radius, touches the kart's box: not more than radius
 * below its floor (Y), within z of g_bananaKartHalfExtents sideways (X) and
 * between -y and x along Z, each scaled by the matrix's axis length. The -Z
 * side alone leaves radius out. */
bool BananaField_TestHitBox(int chara, float (*mtx)[4], Vec *pos, float radius) {
    const Vec *ext = &g_bananaKartHalfExtents[chara];
    Vec rel;
    Vec axis;

    rel.x = pos->x - mtx[0][3];
    rel.y = pos->y - mtx[1][3];
    rel.z = pos->z - mtx[2][3];
    axis.x = mtx[0][1];
    axis.y = mtx[1][1];
    axis.z = mtx[2][1];
    if (PSVECDotProduct(&rel, &axis) < -radius) {
        return 0;
    }
    axis.x = mtx[0][0];
    axis.y = mtx[1][0];
    axis.z = mtx[2][0];
    float mag = PSVECMag(&axis);
    if (mag != 0.0f) {
        PSVECScale(&axis, &axis, 1.0f / mag);
    }
    float d = PSVECDotProduct(&rel, &axis);
    float lim = ext->z * mag + radius;
    if (d > lim) {
        return 0;
    }
    if (d < -lim) {
        return 0;
    }
    axis.x = mtx[0][2];
    axis.y = mtx[1][2];
    axis.z = mtx[2][2];
    mag = PSVECMag(&axis);
    if (mag != 0.0f) {
        PSVECScale(&axis, &axis, 1.0f / mag);
    }
    d = PSVECDotProduct(&rel, &axis);
    if (d > ext->x * mag + radius) {
        return 0;
    }
    return !(d < -(ext->y * mag));
}

/* Poses the banana model once (frame 153, turned half round, 2.5 times its
 * size) and places a banana at each point of spawn table course (0 the WC
 * challenge, 1 its ura version, from IsUraCourseFromSubMode),
 * dropped onto the ground where there is ground below it. */
BananaField::BananaField(int course) {

    model = 0;
    items = 0;
    count = 0;
    hit = 0;
    model = new clNormal3D("it_a_01_banana.dat", 1);
    model->SetJObjScaleXYZ(2.5f, 2.5f, 2.5f);
    model->SetJObjRotationY(DEG_TO_RAD(180.0f));
    model->SetAnimLoop();
    model->SetAnimFrame(153.0f);
    model->Exec();
    SpawnRow *spawn = g_bananaSpawnTables[course];
    count = 0;
    while (1) {
        if (spawn[count].IsEnd()) {
            break;
        }
        count++;
    }
    if (count <= 0) {
        count = 0;
        return;
    }
    items = new Banana[count];
    for (int i = 0; i < count; i++) {
        float height;
        items[i].state = BANANA_IDLE;
        items[i].pos.x = spawn[i].x;
        items[i].pos.y = spawn[i].y;
        items[i].pos.z = spawn[i].z;
        if (Terrain_GetGroundHeight(&items[i].pos, &height)) {
            items[i].pos.y = height;
        }
    }
}

/* Tests each idle banana against the kart and starts its hit animation. */
void BananaField::CheckCollision(float (*kart)[4], Vec *delta) {

    if (model == 0 || items == 0 || count == 0) {
        return;
    }
    hit = 0;
    for (Banana *b = items; b < items + count; b++) {
        if (b->state == BANANA_IDLE) {
            Vec pos;
            pos.x = b->pos.x;
            pos.y = 5.0f + b->pos.y;
            pos.z = b->pos.z;
            if (BananaField_TestHitBox(g_characterId, kart, &pos, 5.0f)) {
                hit = 1;
                b->state = BANANA_HIT;
                b->timer = 0.0f;
                b->angle = atan2f(kart[0][3] - b->pos.x, kart[2][3] - b->pos.z);
            }
        } else if (b->state == BANANA_HIT) {
            b->timer += 1.0f;
            if (b->timer > 20.0f) {
                b->state = BANANA_GONE;
            }
        }
    }
}

/* Draws idle bananas, then the bouncing/fading hit ones. */
void BananaField::Render() {
    if (model == 0 || items == 0 || count == 0) {
        return;
    }
    model->SetJObjRotationX(0.0f);
    model->SetJObjRotationZ(0.0f);
    model->SetColorAlphaOnly(1.0f);
    Banana *b = items;
    for (; b < items + count; b++) {
        if (b->state == BANANA_IDLE) {
            model->SetJObjPositionXYZ(b->pos.x, -5.0f + b->pos.y, b->pos.z);
            model->RenderJObjTree(7);
        }
    }
    for (b = items; b < items + count; b++) {
        if (b->state == BANANA_HIT) {
            model->SetJObjPositionXYZ(b->pos.x, 10.0f * LUT_Sin12Bit(4.5f * b->timer) + b->pos.y,
                                            b->pos.z);
            model->SetJObjRotationX(MTXDegToRad((5.0f * b->timer)) * LookupCos(b->angle));
            model->SetJObjRotationZ(MTXDegToRad((5.0f * b->timer)) * LookupSin(b->angle));
            model->SetColorAlphaOnly(1.0f - 0.05f * b->timer);
            model->RenderJObjTree(7);
        }
    }
}
