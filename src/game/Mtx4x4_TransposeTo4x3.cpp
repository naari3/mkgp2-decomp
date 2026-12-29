/* A row-major 4x4 matrix (translation in the bottom row) to a GameCube
 * 3x4 Mtx (translation in the last column), for car.cpp and CoinSystem.cpp.
 * MathLib's Mtx_TransposeFromMtx44 does the same with typed arguments. */
#include "game/types/mtx_fns.h"
#include "game/Mtx4x4_TransposeTo4x3.h"

void Mtx4x4_TransposeTo4x3(const void *matrix, void *out) {
    const float(*src)[4] = (const float(*)[4])matrix;
    float(*dst)[4] = (float(*)[4])out;

    PSMTXIdentity(dst);
    dst[0][0] = src[0][0];
    dst[0][1] = src[1][0];
    dst[0][2] = src[2][0];
    dst[0][3] = src[3][0];
    dst[1][0] = src[0][1];
    dst[1][1] = src[1][1];
    dst[1][2] = src[2][1];
    dst[1][3] = src[3][1];
    dst[2][0] = src[0][2];
    dst[2][1] = src[1][2];
    dst[2][2] = src[2][2];
    dst[2][3] = src[3][2];
}
