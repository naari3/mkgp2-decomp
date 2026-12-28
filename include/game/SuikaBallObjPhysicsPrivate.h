#ifndef GAME_SUIKABALLOBJ_PHYSICS_PRIVATE_H
#define GAME_SUIKABALLOBJ_PHYSICS_PRIVATE_H

/* Declarations SuikaBallObj::UpdatePhysics (0x801240E4) uses; the ball is a
 * SuikaBallObj (game/types/SuikaBallObj.h).
 * Vec/Mtx mirror dolphin/mtx.h; that header currently requires unavailable
 * standard headers through dolphin/types.h in this TU flag recipe. */
#include "game/types/Vec.h"
#include "game/types/MtxTypes.h"
#include "game/types/mtx_fns.h"
#include "game/types/BallProbes.h"
#include "game/Terrain.h"
#include "game/clNormal3D.h"

#endif
