/* Terrain_WallEdgeTest, 0x80036710..0x80036988.
 * The edge cursor advances through the triangle's object representation.
 * The starting edge and its successor use the same vertex array. */

#include "libc/stddef.h"
#include "game/types/TerrainVertex.h"
#include "game/types/TerrainTriangle.h"
#include "game/types/TerrainSegment.h"
#include "game/types/TerrainSample.h"
#include "game/types/TerrainStepper.h"

extern const float lbl_806D2384;
extern const float lbl_806D2388;
extern const double lbl_806D23A0;
extern const double lbl_806D23A8;

/* The zero segment every test starts from (the original read-only data object).
 * Not const: a const source lets the first word load run ahead of the index load. */
static TerrainSegment emptyWallSegment = { 0.0f, 0.0f, 0.0f, 0.0f };

extern unsigned char Math_SegmentIntersection2D(void *self, float ax, float az, float bx, float bz, float cx,
                                                float cz, float dx, float dz, float *out);
extern unsigned char Terrain_WallSegmentTest(TerrainStepper *stepper, void *walls, TerrainSegment *seg);

#pragma exceptions on
unsigned char Terrain_WallEdgeTest(TerrainStepper *stepper)
{
    int other;
    TerrainSegment seg;
    int e;
    unsigned int edges;
    TerrainTriangle *tri;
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
                        const TerrainVertex *current = (const TerrainVertex *)(vertexCursor + offsetof(TerrainTriangle, verts));

                        if (Math_SegmentIntersection2D(stepper, seg.ax, seg.az,
                                                       seg.bx, seg.bz,
                                                       current->x, current->z, tri->verts[next].x, tri->verts[next].z,
                                                       &stepper->x) == 1) {
                            float len;
                            float inv;

                            stepper->normal[0] = -(tri->verts[next].z - tri->verts[e].z);
                            stepper->normal[1] = lbl_806D2384;
                            stepper->normal[2] = tri->verts[next].x - tri->verts[e].x;
                            len = stepper->normal[0] * stepper->normal[0] +
                                  stepper->normal[1] * stepper->normal[1] +
                                  stepper->normal[2] * stepper->normal[2];
                            if (len > lbl_806D2384) {
                                double guess = __frsqrte(len);
                                volatile float y;

                                guess = lbl_806D23A0 * guess * (lbl_806D23A8 - len * (guess * guess));
                                guess = lbl_806D23A0 * guess * (lbl_806D23A8 - len * (guess * guess));
                                guess = lbl_806D23A0 * guess * (lbl_806D23A8 - len * (guess * guess));
                                y = (float)(len * guess);
                                len = y;
                            }
                            inv = lbl_806D2388 / len;
                            stepper->normal[0] *= inv;
                            stepper->normal[1] *= inv;
                            stepper->normal[2] *= inv;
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
        if (Terrain_WallSegmentTest(stepper, sample->walls, &seg) == 1) {
            return 1;
        }
    }
    return 0;
}
#pragma exceptions reset
