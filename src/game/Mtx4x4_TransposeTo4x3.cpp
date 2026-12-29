/* A row-major 4x4 matrix (translation in the bottom row) to a GameCube
 * 3x4 Mtx (translation in the last column), for car.cpp and CoinSystem.cpp.
 * MathLib's Mtx_TransposeFromMtx44 does the same with typed arguments. */
#include <dolphin/mtx.h>
#include "game/Mtx4x4_TransposeTo4x3.h"

void Mtx4x4_TransposeTo4x3(const void *matrix, void *out) {
    const float(*src)[4] = (const float(*)[4])matrix;
    float(*dst)[4] = (float(*)[4])out;

    PSMTXIdentity(dst);
    for (int i = 0; i < 4; i++) {
        dst[0][i] = src[i][0];
    }
    for (int i = 0; i < 4; i++) {
        dst[1][i] = src[i][1];
    }
    for (int i = 0; i < 4; i++) {
        dst[2][i] = src[i][2];
    }
}
