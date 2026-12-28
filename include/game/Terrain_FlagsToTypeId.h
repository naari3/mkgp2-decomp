#ifndef GAME_TERRAIN_FLAGSTOTYPEID_H
#define GAME_TERRAIN_FLAGSTOTYPEID_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


extern "C" {

unsigned int Terrain_ApplyCup2FlagPatch(unsigned int flags);
float Terrain_GetTractionFactor(unsigned int flags);
float Terrain_GetSlipFactor(unsigned int flags);
char *Terrain_FlagsToDebugString(unsigned int flags);

}

#endif /* GAME_TERRAIN_FLAGSTOTYPEID_H */
