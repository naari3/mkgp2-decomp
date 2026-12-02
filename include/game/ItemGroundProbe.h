#ifndef GAME_ITEMGROUNDPROBE_H
#define GAME_ITEMGROUNDPROBE_H

#include "game/types/Vec.h"

#ifdef __cplusplus
extern "C" {
#endif
extern unsigned int Terrain_ApplyCup2FlagPatch(unsigned int flags);
extern int Terrain_FlagsToTypeId(unsigned int flags);
extern unsigned char Terrain_GetGroundHeightWithPenetration(float *pos, float *height,
                                                           float *normal, unsigned int *flags,
                                                           float depth);
#ifdef __cplusplus
}
#endif

static inline signed char ItemGround_QueryType(Vec *pos, float *height, int hit)
{
    unsigned int flags;
#ifdef __MWERKS__
    /* The original passes its four-byte argument as the three-float normal output. */
    float *normal = (float *)&hit;
#else
    float normal[3];
    (void)hit;
#endif

    if (!Terrain_GetGroundHeightWithPenetration((float *)pos, height, normal, &flags, 10.0f)) {
        return 0;
    }
    flags = Terrain_ApplyCup2FlagPatch(flags);
    return (signed char)Terrain_FlagsToTypeId(flags);
}

#endif /* GAME_ITEMGROUNDPROBE_H */
