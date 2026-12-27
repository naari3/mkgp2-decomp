#ifndef GAME_TYPES_MTX_FNS_H
#define GAME_TYPES_MTX_FNS_H

/* The SDK's matrix and vector functions (src/dolphin/mtx) as the game units
 * call them, with the same Vec as <dolphin/mtx.h> (same struct, same guard).
 * This header cannot simply include <dolphin/mtx.h> yet: that brings
 * dolphin/types.h, whose u32 (unsigned long), s32 (int) and __va_list clash
 * with units that still define their own (tried 2026-12-27: clGameMain,
 * extlib, KartItem, cLNormal3DWrap, PathFollower, DisplayContext,
 * clCSScenePlayDemo, clEnemyThinkBox, clEnemyRunInterface, clObjCollChecker,
 * clCGameDemoDN, DbgMenu, SpriteHandle failed). Units without such copies
 * may include <dolphin/mtx.h> directly. */
#include "game/types/Vec.h"

#ifdef __cplusplus
extern "C" {
#endif

void PSMTXIdentity(float m[3][4]);
void PSMTXCopy(const float src[3][4], float dst[3][4]);
void PSMTXConcat(const float a[3][4], const float b[3][4], float ab[3][4]);
unsigned long PSMTXInverse(const float src[3][4], float inv[3][4]);
void PSMTXTranspose(const float src[3][4], float xPose[3][4]);
void PSMTXRotRad(float m[3][4], char axis, float rad);
void PSMTXRotAxisRad(float m[3][4], const Vec *axis, float rad);
void PSMTXTrans(float m[3][4], float xT, float yT, float zT);
void PSMTXScale(float m[3][4], float xS, float yS, float zS);
void PSMTXMultVec(const float m[3][4], const Vec *src, Vec *dst);
void PSMTXMultVecSR(const float m[3][4], const Vec *src, Vec *dst);

void C_MTXLookAt(float m[3][4], const Vec *camPos, const Vec *camUp, const Vec *target);
void C_MTXOrtho(float m[4][4], float t, float b, float l, float r, float n, float f);

void PSVECAdd(const Vec *a, const Vec *b, Vec *ab);
void PSVECScale(const Vec *src, Vec *dst, float scale);
float PSVECSquareMag(const Vec *v);
void PSVECCrossProduct(const Vec *a, const Vec *b, Vec *axb);
float PSVECSquareDistance(const Vec *a, const Vec *b);

/* Four of them go by other names in this program's symbols
 * (PSVECSubtract, PSVECNormalize, PSVECMag, PSVECDotProduct). */
void PSVECSubtract(const Vec *a, const Vec *b, Vec *a_b);
void PSVECNormalize(const Vec *src, Vec *unit);
float PSVECMag(const Vec *v);
float PSVECDotProduct(const Vec *a, const Vec *b);

#ifdef __cplusplus
}
#endif

#endif /* GAME_TYPES_MTX_FNS_H */
