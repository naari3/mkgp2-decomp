#ifndef GAME_ITEMGROUNDPROBE_H
#define GAME_ITEMGROUNDPROBE_H

#include "game/types/Vec.h"
#include "game/Terrain.h"

#ifdef __cplusplus
extern "C" {
#endif
extern unsigned int Terrain_ApplyCup2FlagPatch(unsigned int flags);
extern int Terrain_FlagsToTypeId(unsigned int flags);
#ifdef __cplusplus
}
#endif

static inline signed char ItemGround_QueryType(Vec *pos, float *height, Vec *normal)
{
    unsigned int flags;
#ifdef __MWERKS__
    /* sic: the address of the parameter, so the three floats of the normal
     * land on the stack and the caller's Vec is never filled. */
    Vec *out = (Vec *)&normal;
#else
    Vec unused;
    Vec *out = &unused;
    (void)normal;
#endif

    if (!Terrain_GetGroundHeightWithPenetration(pos, height, out, &flags, 10.0f)) {
        return 0;
    }
    flags = Terrain_ApplyCup2FlagPatch(flags);
    return (signed char)Terrain_FlagsToTypeId(flags);
}

#endif /* GAME_ITEMGROUNDPROBE_H */
