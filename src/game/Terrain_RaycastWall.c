#include "game/types/c_region.h"
C_REGION_BEGIN
/*
 * Wall raycast between two positions, 0x80035AE4..0x80035ED4: special-face
 * mesh first, then the terrain grid stepper.
 * The input ranges are independent. The first triangle query belongs to
 * the stepper constructor so exception cleanup starts after it completes.
 */
C_REGION_END
#pragma cplusplus on
extern "C" {
}

#include "game/types/TerrainStepper.h"
#include "game/types/Vec3.h"
#include "libc/stddef.h"


struct SpecialFaceMesh;

extern "C" {
extern SpecialFaceMesh *g_specialFaceMesh;
extern const float lbl_806D2384;
extern const float lbl_806D2388;
extern const float lbl_806D238C;
unsigned char SpecialFaceMesh_RaycastThunk(SpecialFaceMesh *mesh, Vec3 *from, Vec3 *to, Vec3 *outPos, Vec3 *outNormal);
unsigned char Terrain_GetGroundHeightWithPenetration(Vec3 *pos, float *outHeight, Vec3 *outNormal,
                                                     unsigned int *outAttr, float penetration);
unsigned char Terrain_WallEdgeTest(TerrainStepper *st);
unsigned char Terrain_StepAndResolve(TerrainStepper *st);
}

#include "game/types/ScopedTimer.h"

static inline SpecialFaceMesh *SpecialFaceMesh_Get(void)
{
    SpecialFaceMesh *m = g_specialFaceMesh;
    if (m == 0) {
        return 0;
    }
    return m;
}

extern "C" unsigned char Terrain_RaycastWall(const Vec3 *from, const Vec3 *to, Vec3 *outPos, Vec3 *outNormal)
{
    ScopedTimer timer(0x10);
    SpecialFaceMesh *mesh = SpecialFaceMesh_Get();

    if (mesh != 0) {
        Vec3 a = *from;
        Vec3 b = *to;

        a.y += lbl_806D2388;
        b.y += lbl_806D2388;
        if (SpecialFaceMesh_RaycastThunk(mesh, &a, &b, outPos, outNormal) == 1) {
            Terrain_GetGroundHeightWithPenetration(outPos, &outPos->y, 0, 0, lbl_806D2384);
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
        Terrain_GetGroundHeightWithPenetration(outPos, &outPos->y, 0, 0, lbl_806D2384);
        return 1;
    }
}

