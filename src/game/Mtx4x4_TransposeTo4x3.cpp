/* A row-major 4x4 matrix (translation in the bottom row) to a GameCube
 * 3x4 Mtx (translation in the last column), for car.cpp and CoinSystem.cpp.
 * MathLib's Mtx_TransposeFromMtx44 does the same with typed arguments. */
#include <dolphin/mtx.h>
#include "game/Mtx4x4_TransposeTo4x3.h"

void Mtx4x4_TransposeTo4x3(const void *matrix, void *out) {
    const float(*src)[4] = (const float(*)[4])matrix;
    float(*dst)[4] = (float(*)[4])out;

    PSMTXIdentity(dst);
    for (int i = 0; i < 3; i++) {
        dst[i][0] = src[0][i];
        dst[i][1] = src[1][i];
        dst[i][2] = src[2][i];
        dst[i][3] = src[3][i];
    }
}
