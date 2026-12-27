#pragma push
#include "game/types/c_region.h"
C_REGION_BEGIN
/*
 * Penetrating ground-height query, 0x80035268..0x80035700.
 * Indexed cell and triangle traversal preserves the original array bases.
 */
C_REGION_END
#pragma cplusplus on

#include "game/types/TerrainTri.h"

#include "game/types/TerrainCell.h"

#include "game/types/TerrainGrid.h"

extern "C" {
extern CollisionGlobals g_collisionData;
/* 1e12f (lbl_806D239C), 2.0f (lbl_806D2380) and the sqrt step constants 0.5
 * and 3.0 (lbl_806D23A0/A8) stay reads of the named constants: 1e12f, 2.0f
 * and 0.5 written as literals change main.dol (tried 12-23), and 3.0 stays
 * beside its 0.5. The other constants are literals.
 * 12-26: the pool at 0x806D2380 is this file's own, in the order 2.0f, 0.0f,
 * 1.0f, 1e6f, 2^52, -1e5f, 1e12f, 0.5, 3.0. With every constant a literal the
 * file gives 1e6f, -1e5f, 1e12f, 0.0f, 1.0f, 2^52, 0.5, 3.0, 2.0f, also as one
 * C++ file with -inline deferred and the functions in either order. So the
 * original had a function in front of Terrain_GetGroundHeightWithPenetration
 * that uses 2.0f, 0.0f, 1.0f and a ScopedTimer with one exit, and that the
 * linker dropped; what it did is not known. */
extern const float lbl_806D2398;
extern const float lbl_806D239C;

}

#include "game/types/ScopedTimer.h"
#include "game/types/Vec.h"

static inline int Terrain_EdgeSide(TerrainTri *tri, int e, float x, float z)
{
    float a = -tri->edgeNormal[e][2] * (x - tri->verts[e].x);
    float b = tri->edgeNormal[e][0] * (z - tri->verts[e].z);

    return a + b > 0.0f;
}

static inline int Terrain_OutsideEdges(TerrainTri *tri, float x, float z)
{
    int outside;
    int edge;

    for (outside = 3, edge = 0; outside > 0; --outside, ++edge) {
        if (Terrain_EdgeSide(tri, edge, x, z)) {
            break;
        }
    }
    return outside;
}

static inline float Terrain_PlaneSide(TerrainTri *tri, float x, float y, float z)
{
    return tri->plane[2] * (z - tri->verts[0].z) + (tri->plane[0] * (x - tri->verts[0].x) + tri->plane[1] * (y - tri->verts[0].y));
}

/* fakematch: read the sentinel before X, then read Z before the grid.
 * Natural form: plain reads schedule both pairs in the opposite order (98.91%).
 * Capture X before writing through the potentially aliasing height.
 * Retried 2026-12-04 under GC/2.6 with plain reads in the orders
 * (store, x, z), (x, z, store) and (x, store, z): none gives the target's
 * K, x, store, z sequence.
 * 12-25: 192 forms with pointers advanced by hand and self-assigned locals:
 * none is closer. */
static inline float Terrain_InitHeight(const float *pos, float *height)
{
    const volatile float &sentinel = lbl_806D2398;
    float initial = sentinel;
    float x = pos[0];
    *height = initial;
    return x;
}

static inline TerrainGrid *Terrain_ReadGrid(const volatile float *pos, float &z)
{
    TerrainGrid *volatile &grid = g_collisionData.grid;
    z = pos[2];
    return grid;
}

extern "C" unsigned char Terrain_GetGroundHeightWithPenetration(Vec *pos, float *outHeight, Vec *outNormal,
                                                                unsigned int *outAttr, float penetration)
{
    ScopedTimer timer(0x10);
    TerrainGrid *grid;
    float x;
    int col;
    int row;
    TerrainTri *tri;
    TerrainTri *triangles;
    int count;
    int i;
    unsigned char found;
    unsigned char haveBest;
    float best;
    float bestHeight;
    float bestNormal[3];
    unsigned int bestAttr;

    if (g_collisionData.grid == 0) {
        return 0;
    }
    x = Terrain_InitHeight(&pos->x, outHeight);
    float z;
    grid = Terrain_ReadGrid(&pos->x, z);
    /* fakematch (volatile): reading offsetX through a volatile view gives the
     * target's FPR numbering. natural: col = (x + grid->offsetX) / ...
     * Tried 12-23 with every volatile of this function and its two helpers
     * removed: plain `x = pos->x; *outHeight = -1e+05f; z = pos->z;`
     * gives the target's load and store order and size (1176), with the
     * sentinel in f0 and x in f1 where the target has f1 and f0 (41 lines
     * follow from that). A const `pos`, a named local for the sentinel and
     * the store written first change nothing.
     * 12-24 (lane 1, colouring trace): the 41 lines come from z. As a
     * named local it gets the lowest FPR vreg and is coloured last, so it
     * takes f5 around offsetX's f2; the target's z f2 / offsetX f3 needs z
     * coloured before the offsetX load, i.e. a fresh value. With no
     * volatile anywhere, `float initial = K; float x = pos->x; *height =
     * initial;` in Terrain_InitHeight, `grid = g_collisionData.grid;` and
     * `row = (pos->z + grid->offsetZ) / ...` (as Terrain_GetGroundHeight
     * writes it) every register matches and only two pairs are scheduled
     * the other way: x before K, and the grid reload before z (4 lines,
     * size equal). Row before col gives 28. A text permuter seeded with
     * that form (12 minutes, 3 workers) found nothing better that is still
     * correct code. The sentinel as the literal -1e+05f instead of the extern
     * gives the same two pairs (measured 12-24).
     * 12-25 (fable thread): the same two pairs with every compiler from GC/1.3
     * to 2.7, with the sentinel as this file's own static const, and in 1280
     * combinations of small inlines for the store and for the cell indices.
     * Later that day: with the sentinel's local assigned twice (`k = k;`) its
     * load comes first, as in the target, and one difference is left, the grid
     * reload before the z load (2 lines); about 10900 forms of the two reads
     * (double assignments, references, pointers, helpers) keep it. */
    const volatile TerrainGrid *gridForOffset = grid;
    float offsetX = gridForOffset->offsetX;
    col = (x + offsetX) / grid->cellWidth;
    row = (z + grid->offsetZ) / grid->cellDepth;
    if (col < 0 || row < 0 || col >= grid->width || row >= grid->height) {
        return 0;
    }
    best = lbl_806D239C;
    found = 0;
    haveBest = 0;
    triangles = grid->cells[row * grid->width + col].tris;
    count = grid->cells[row * grid->width + col].triCount;
    for (i = 0; i < count; i++) {
        tri = &triangles[i];
        if (tri->minX <= x && tri->maxX >= x && tri->minZ <= pos->z && tri->maxZ >= pos->z) {
            float z = pos->z;
            if (Terrain_OutsideEdges(tri, x, z) == 0) {
                float y = pos->y + penetration;
                float d = Terrain_PlaneSide(tri, x, y, z);
                float b = tri->plane[1];
                float inv = b;
                float h;

                if (0.0f != b) {
                    inv = 1.0f / b;
                }
                h = inv * (tri->plane[3] + (tri->plane[2] * z + (tri->plane[0] * x + b * y)));

                y = y - h;
                if (d >= 0.0f && *outHeight <= y) {
                    *outHeight = y;
                    if (outNormal != 0) {
                        outNormal->x = tri->plane[0];
                        outNormal->y = tri->plane[1];
                        outNormal->z = tri->plane[2];
                    }
                    if (outAttr != 0) {
                        *outAttr = tri->attr;
                    }
                    found = 1;
                } else {
                    float a = __fabs(h);
                    if (best >= a) {
                        best = a;
                        bestNormal[0] = tri->plane[0];
                        bestHeight = y;
                        bestNormal[1] = tri->plane[1];
                        bestNormal[2] = tri->plane[2];
                        haveBest = 1;
                        bestAttr = tri->attr;
                    }
                }
            }
        }
    }
    if (!found && haveBest == 1) {
        *outHeight = bestHeight;
        if (outNormal != 0) {
            outNormal->x = bestNormal[0];
            outNormal->y = bestNormal[1];
            outNormal->z = bestNormal[2];
        }
        if (outAttr != 0) {
            *outAttr = bestAttr;
        }
        found = 1;
    }
    return found;
}
#pragma pop

#pragma push
C_REGION_BEGIN
/*
 * Ground-height query, 0x80035700..0x80035AE4.
 * Indexed cell and triangle traversal preserves the original array bases.
 */
C_REGION_END
#pragma cplusplus on

extern "C" unsigned char Terrain_GetGroundHeight(Vec *pos, float *outHeight, Vec *outNormal, unsigned int *outAttr)
{
    ScopedTimer timer(0x10);
    TerrainGrid *grid = g_collisionData.grid;
    int col;
    int row;
    TerrainTri *tri;
    TerrainTri *triangles;
    int count;
    int i;

    if (grid == 0) {
        return 0;
    }
    col = (pos->x + grid->offsetX) / grid->cellWidth;
    row = (pos->z + grid->offsetZ) / grid->cellDepth;
    if (col < 0 || row < 0 || col >= grid->width || row >= grid->height) {
        return 0;
    }
    triangles = grid->cells[row * grid->width + col].tris;
    count = grid->cells[row * grid->width + col].triCount;
    for (i = 0; i < count; i++) {
        tri = &triangles[i];
        if (tri->minX <= pos->x && tri->maxX >= pos->x && tri->minZ <= pos->z && tri->maxZ >= pos->z) {
            if (Terrain_OutsideEdges(tri, pos->x, pos->z) == 0) {
                float y;
                float b = tri->plane[1];
                float inv = b;
                float h;

                if (0.0f != b) {
                    inv = 1.0f / b;
                }
                y = pos->y;
                h = inv * (tri->plane[3] + (tri->plane[2] * pos->z + (tri->plane[0] * pos->x + b * y)));
                *outHeight = y - h;
                if (outNormal != 0) {
                    outNormal->x = tri->plane[0];
                    outNormal->y = tri->plane[1];
                    outNormal->z = tri->plane[2];
                }
                if (outAttr != 0) {
                    *outAttr = tri->attr;
                }
                return 1;
            }
        }
    }
    return 0;
}
#pragma pop

#pragma push
C_REGION_BEGIN
/*
 * Wall raycast between two positions, 0x80035AE4..0x80035ED4: special-face
 * mesh first, then the terrain grid stepper.
 * The input ranges are independent. The first triangle query belongs to
 * the stepper constructor so exception cleanup starts after it completes.
 */
C_REGION_END
#pragma cplusplus on

#include "game/types/TerrainStepper.h"
#include "libc/stddef.h"

struct clPlaneHitManager;

extern "C" {
extern struct clPlaneHitManager *g_specialFaceMesh;
unsigned char clPlaneHitManager_RaycastThunk(struct clPlaneHitManager *mesh, Vec *from, Vec *to, Vec *outPos, Vec *outNormal);
unsigned char Terrain_WallEdgeTest(TerrainStepper *st);
unsigned char Terrain_StepAndResolve(TerrainStepper *st);
}

static inline struct clPlaneHitManager *clPlaneHitManager_Get(void)
{
    struct clPlaneHitManager *m = g_specialFaceMesh;
    if (m == 0) {
        return 0;
    }
    return m;
}

extern "C" unsigned char Terrain_RaycastWall(const Vec *from, const Vec *to, Vec *outPos, Vec *outNormal)
{
    ScopedTimer timer(0x10);
    struct clPlaneHitManager *mesh = clPlaneHitManager_Get();

    if (mesh != 0) {
        Vec a = *from;
        Vec b = *to;

        a.y += 1.0f;
        b.y += 1.0f;
        if (clPlaneHitManager_RaycastThunk(mesh, &a, &b, outPos, outNormal) == 1) {
            Terrain_GetGroundHeightWithPenetration(outPos, &outPos->y, 0, 0, 0.0f);
            return 1;
        }
    }
    {
        TerrainStepper st(from->x, from->y, from->z);
        st.Advance(to->x, to->y, to->z);
        if (st.samples[st.index].onTriangle == 1) {
            return 0;
        }
        if (!Terrain_WallEdgeTest(&st)) {
            return 0;
        }
        if (!Terrain_StepAndResolve(&st)) {
            return 0;
        }
        *outPos = st.pos;
        *outNormal = st.normal;
        Terrain_GetGroundHeightWithPenetration(outPos, &outPos->y, 0, 0, 0.0f);
        return 1;
    }
}
#pragma pop

/*
 * Course collision grid lookup, 0x80035ED4..0x80036154.
 * Indexed triangle traversal preserves the array base and the target count
 * register. The three-edge countdown loop preserves the target zero reload
 * and floating-point temporaries.
 */

extern CollisionGlobals g_collisionData;

unsigned char Terrain_FindTriangleAtPosition(TerrainStepper *stepper, float x, float y, float z)
{
    int col = (x + g_collisionData.grid->offsetX) / g_collisionData.grid->cellWidth;
    int row = (z + g_collisionData.grid->offsetZ) / g_collisionData.grid->cellDepth;
    TerrainTri *tri;
    TerrainTri *triangles;
    int count;
    int i;

    stepper->samples[stepper->index].cell = 0;
    stepper->samples[stepper->index].triangle = 0;
    if (col < 0 || row < 0 || col >= g_collisionData.grid->width || row >= g_collisionData.grid->height) {
        return 0;
    }
    stepper->samples[stepper->index].cell = &g_collisionData.grid->cells[row * g_collisionData.grid->width + col];
    triangles = g_collisionData.grid->cells[row * g_collisionData.grid->width + col].tris;
    count = g_collisionData.grid->cells[row * g_collisionData.grid->width + col].triCount;
    for (i = 0; i < count; i++) {
        tri = &triangles[i];
        if (tri->minX <= x && tri->maxX >= x && tri->minZ <= z && tri->maxZ >= z) {
            if (Terrain_OutsideEdges(tri, x, z) == 0) {
                float b = tri->plane[1];
                float inv = b;

                if (0.0f != b) {
                    inv = 1.0f / b;
                }
                {
                    float h = inv * (tri->plane[3] + (tri->plane[2] * z + (tri->plane[0] * x + b * y)));

                    stepper->samples[stepper->index].x = x;
                    stepper->samples[stepper->index].y = y - h;
                }
                stepper->samples[stepper->index].z = z;
                stepper->samples[stepper->index].triangle = tri;
                return 1;
            }
        }
    }
    stepper->samples[stepper->index].triangle = 0;
    return 0;
}

/* 2D (XZ) segment intersection, 0x80036154..0x80036278. */

unsigned char Math_SegmentIntersection2D(TerrainStepper *self, float ax, float az, float bx, float bz, float cx, float cz, float dx,
                               float dz, float *out)
{
    float abx = bx - ax;
    float abz = bz - az;
    float cdx = dx - cx;
    float cdz = dz - cz;
    float den;
    float ex;
    float ez;
    float t;
    float u;

    if (ax == bx && az == bz) {
        return 0;
    }
    if (cx == dx && cz == dz) {
        return 0;
    }
    den = abx * cdz - cdx * abz;
    if (0.0f == den) {
        return 0;
    }
    ex = ax - cx;
    ez = az - cz;
    t = abx * ez - abz * ex;
    u = cdx * ez - cdz * ex;
    if ((den > 0.0f && 0.0f <= u && u <= den) ||
        (den < 0.0f && den <= u && u <= 0.0f)) {
        if ((den > 0.0f && 0.0f <= t && t <= den) ||
            (den < 0.0f && den <= t && t <= 0.0f)) {
            u /= den;
            out[0] = ax + abx * u;
            out[2] = az + abz * u;
            return 1;
        }
    }
    return 0;
}

/* Wall list vs. XZ segment test, 0x80036278..0x800364C8. */

#include "game/types/TerrainSegment.h"
extern const double lbl_806D23A0;
extern const double lbl_806D23A8;

extern unsigned char Math_SegmentIntersection2D(TerrainStepper *self, float ax, float az, float bx, float bz, float cx,
                                                float cz, float dx, float dz, float *out);

unsigned char Terrain_WallSegmentTest(TerrainStepper *hit, TerrainCell *list, TerrainSegment *seg)
{
    float loZ;
    float loX;
    float hiX;
    float hiZ;
    int i;

    if (list == 0) {
        return 0;
    }
    if (list->wallCount <= 0) {
        return 0;
    }
    if (seg->az > seg->bz) {
        loZ = seg->bz;
        hiZ = seg->az;
    } else {
        loZ = seg->az;
        hiZ = seg->bz;
    }
    if (seg->ax > seg->bx) {
        loX = seg->bx;
        hiX = seg->ax;
    } else {
        loX = seg->ax;
        hiX = seg->bx;
    }
    for (i = 0; i < list->wallCount; i++) {
        TerrainWall *wall = &list->walls[i];

        if (loZ <= wall->maxZ && hiZ >= wall->minZ && loX <= wall->maxX && hiX >= wall->minX) {
            if (Math_SegmentIntersection2D(hit, seg->ax, seg->az, seg->bx, seg->bz, wall->x0, wall->z0, wall->x1,
                                           wall->z1, &hit->pos.x) == 1) {
                float len;
                float inv;

                hit->normal.x = -(wall->z1 - wall->z0);
                hit->normal.y = 0.0f;
                hit->normal.z = wall->x1 - wall->x0;
                len = hit->normal.x * hit->normal.x + hit->normal.y * hit->normal.y +
                      hit->normal.z * hit->normal.z;
                if (len > 0.0f) {
                    double guess = __frsqrte(len);
                    volatile float y;

                    guess = lbl_806D23A0 * guess * (lbl_806D23A8 - len * (guess * guess));
                    guess = lbl_806D23A0 * guess * (lbl_806D23A8 - len * (guess * guess));
                    guess = lbl_806D23A0 * guess * (lbl_806D23A8 - len * (guess * guess));
                    y = (float)(len * guess);
                    len = y;
                }
                inv = 1.0f / len;
                hit->normal.x *= inv;
                hit->normal.y *= inv;
                hit->normal.z *= inv;
                return 1;
            }
        }
    }
    return 0;
}

/* The course's collision data. An aggregate initialised with zeros, which
 * is why it lies in .sdata (0x806CED58) and not in .sbss. */
CollisionGlobals g_collisionData = { 0, 0 };

void Collision_SetGlobalData(void *grid, void *arg) { /* arg: every caller passes 0, nothing reads it */
    g_collisionData.grid = (TerrainGrid *)grid;
    g_collisionData.arg = arg;
}

/* Two-sample position stepping against the course terrain, 0x800364D8..0x80036710. */

#include "game/types/TerrainVertex.h"

#include "game/types/TerrainSample.h"

extern const float lbl_806D2380;

extern const TerrainSegment Terrain_WallEdgeTest_rodata_802E9828;

extern unsigned char Terrain_WallSegmentTest(TerrainStepper *stepper, TerrainCell *cell, TerrainSegment *seg);

static inline float Terrain_sqrtf(float x)
{
    volatile float y;

    if (x > 0.0f) {
        double guess = __frsqrte(x);
        guess = lbl_806D23A0 * guess * (lbl_806D23A8 - x * (guess * guess));
        guess = lbl_806D23A0 * guess * (lbl_806D23A8 - x * (guess * guess));
        guess = lbl_806D23A0 * guess * (lbl_806D23A8 - x * (guess * guess));
        y = (float)(x * guess);
        return y;
    }
    return x;
}

static inline int Terrain_OtherIndex(int index)
{
    return (index + 1) & 1;
}

unsigned char Terrain_StepAndResolve(TerrainStepper *stepper)
{
    int prev = (stepper->index + 1) & 1;
    TerrainSample *from = &stepper->samples[prev];
    TerrainSample *to = &stepper->samples[stepper->index];
    float dx = from->x - to->x;
    float dz = from->z - to->z;
    float lenSq = dx * dx + dz * dz;
    float inv;
    unsigned char hit;

    if (lenSq <= 0.0f) {
        stepper->pos.x = 0.0f;
        stepper->pos.z = 0.0f;
        stepper->delta[0] = 0.0f;
        stepper->delta[1] = 0.0f;
        stepper->delta[2] = 0.0f;
        return 0;
    }
    inv = 1.0f / Terrain_sqrtf(lenSq);
    dx *= inv;
    dz *= inv;
    stepper->pos.x += lbl_806D2380 * dx;
    stepper->pos.z += lbl_806D2380 * dz;
    stepper->delta[0] = stepper->pos.x - stepper->samples[stepper->index].x;
    stepper->delta[1] = 0.0f;
    stepper->delta[2] = stepper->pos.z - stepper->samples[stepper->index].z;
    stepper->samples[stepper->index].x = stepper->pos.x;
    stepper->samples[stepper->index].z = stepper->pos.z;
    hit = Terrain_FindTriangleAtPosition(stepper, stepper->samples[stepper->index].x,
                                         stepper->samples[stepper->index].y, stepper->samples[stepper->index].z);
    if (!hit) {
        stepper->samples[stepper->index].x = from->x;
        stepper->samples[stepper->index].y = stepper->samples[prev].y;
        stepper->samples[stepper->index].z = from->z;
        stepper->delta[0] = 0.0f;
        stepper->delta[1] = 0.0f;
        stepper->delta[2] = 0.0f;
        hit = Terrain_FindTriangleAtPosition(stepper, stepper->samples[stepper->index].x,
                                             stepper->samples[stepper->index].y,
                                             stepper->samples[stepper->index].z);
    }
    stepper->samples[stepper->index].onTriangle = hit;
    return hit;
}

/* Terrain_WallEdgeTest, 0x80036710..0x80036988.
 * The edge cursor advances through the triangle's object representation.
 * The starting edge and its successor use the same vertex array. */

/* The zero segment every test starts from (the original read-only data object).
 * Not const: a const source lets the first word load run ahead of the index load. */
static TerrainSegment emptyWallSegment = { 0.0f, 0.0f, 0.0f, 0.0f };

unsigned char Terrain_WallEdgeTest(TerrainStepper *stepper)
{
    int other;
    TerrainSegment seg;
    int e;
    unsigned int edges;
    TerrainTri *tri;
    unsigned char *vertexCursor;
    int k;
    TerrainSample *sample;
    unsigned char hit;

    other = (stepper->index + 1) & 1;
    seg = emptyWallSegment;
    seg.ax = stepper->samples[other].x;
    seg.az = stepper->samples[other].z;
    seg.bx = stepper->samples[stepper->index].x;
    seg.bz = stepper->samples[stepper->index].z;
    for (k = 0; k < 2; k++) {
        sample = &stepper->samples[(1 + k + stepper->index) & 1];
        tri = sample->triangle;
        if (tri == 0) {
            hit = 0;
        } else {
            edges = tri->wallEdges;
            if (edges == 0) {
                hit = 0;
            } else {
                for (e = 0, vertexCursor = (unsigned char *)tri; e < 3; e++, vertexCursor += sizeof(TerrainVertex)) {
                    if ((edges >> e) & 1) {
                        int next = (e + 1) % 3;
                        const TerrainVertex *current = (const TerrainVertex *)(vertexCursor + offsetof(TerrainTri, verts));

                        if (Math_SegmentIntersection2D(stepper, seg.ax, seg.az,
                                                       seg.bx, seg.bz,
                                                       current->x, current->z, tri->verts[next].x, tri->verts[next].z,
                                                       &stepper->pos.x) == 1) {
                            float len;
                            float inv;

                            stepper->normal.x = -(tri->verts[next].z - tri->verts[e].z);
                            stepper->normal.y = 0.0f;
                            stepper->normal.z = tri->verts[next].x - tri->verts[e].x;
                            len = stepper->normal.x * stepper->normal.x +
                                  stepper->normal.y * stepper->normal.y +
                                  stepper->normal.z * stepper->normal.z;
                            if (len > 0.0f) {
                                double guess = __frsqrte(len);
                                volatile float y;

                                guess = lbl_806D23A0 * guess * (lbl_806D23A8 - len * (guess * guess));
                                guess = lbl_806D23A0 * guess * (lbl_806D23A8 - len * (guess * guess));
                                guess = lbl_806D23A0 * guess * (lbl_806D23A8 - len * (guess * guess));
                                y = (float)(len * guess);
                                len = y;
                            }
                            inv = 1.0f / len;
                            stepper->normal.x *= inv;
                            stepper->normal.y *= inv;
                            stepper->normal.z *= inv;
                            hit = 1;
                            goto tested;
                        }
                    }
                }
                hit = 0;
            }
        }
tested:
        if (hit == 1) {
            return 1;
        }
        if (Terrain_WallSegmentTest(stepper, sample->cell, &seg) == 1) {
            return 1;
        }
    }
    return 0;
}

