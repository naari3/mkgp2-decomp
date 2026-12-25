#ifndef GAME_TERRAIN_FLAGSTOTYPEID_H
#define GAME_TERRAIN_FLAGSTOTYPEID_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

unsigned int Terrain_ApplyCup2FlagPatch(unsigned int flags);
float Terrain_GetTractionFactor(unsigned int flags);
float Terrain_GetSlipFactor(unsigned int flags);
char *Terrain_FlagsToDebugString(unsigned int flags);

#ifdef __cplusplus
}
#endif

#endif /* GAME_TERRAIN_FLAGSTOTYPEID_H */
