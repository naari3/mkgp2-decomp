#ifndef GAME_TERRAIN_FLAGSTOTYPEID_H
#define GAME_TERRAIN_FLAGSTOTYPEID_H

extern "C" {

unsigned int Terrain_ApplyCup2FlagPatch(unsigned int flags);
int Terrain_FlagsToTypeId(unsigned int flags); /* a TERRAIN_* id */
float Terrain_GetTractionFactor(unsigned int flags);
float Terrain_GetSlipFactor(unsigned int flags);
char *Terrain_FlagsToDebugString(unsigned int flags);

}

#endif /* GAME_TERRAIN_FLAGSTOTYPEID_H */
