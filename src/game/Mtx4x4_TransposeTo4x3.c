/* dolphin/mtx.h needs MSL's <stdarg.h>, which is not on the game units' include path */
extern void PSMTXIdentity(float (*mtx)[4]);

void Mtx4x4_TransposeTo4x3(const float (*src)[4], float (*dst)[4]) {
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
