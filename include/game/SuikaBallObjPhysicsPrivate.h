#ifndef GAME_SUIKABALLOBJ_PHYSICS_PRIVATE_H
#define GAME_SUIKABALLOBJ_PHYSICS_PRIVATE_H

/* Declarations SuikaBallObj_UpdatePhysics (0x801240E4) uses; the ball is a
 * SuikaBallObj (game/types/SuikaBallObj.h).
 * Vec/Mtx mirror dolphin/mtx.h; that header currently requires unavailable
 * standard headers through dolphin/types.h in this TU flag recipe. */
#include "game/types/Vec.h"
typedef float Mtx[3][4];
extern void PSMTXRotRad(Mtx, char, float);
extern void PSMTXRotAxisRad(Mtx, const Vec *, float);
extern void PSMTXConcat(const Mtx, const Mtx, Mtx);
extern void PSVECScale(const Vec *, Vec *, float);
extern void PSVECAdd(const Vec *, const Vec *, Vec *);
#include "game/types/BallProbes.h"
extern void Vec3_Subtract(const Vec *, const Vec *, Vec *);
extern float Vec3_Magnitude(const Vec *);
extern float Vec3_Dot(const Vec *, const Vec *);
extern void Vec3_Normalize(const Vec *, Vec *);
#include "game/Terrain.h"
#include "game/clNormal3D.h"

#endif
