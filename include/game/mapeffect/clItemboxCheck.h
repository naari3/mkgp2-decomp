#ifndef GAME_MAPEFFECT_CLITEMBOXCHECK_H
#define GAME_MAPEFFECT_CLITEMBOXCHECK_H

/* game/mapeffect/clItemboxCheck.cpp: the item box positions of a course,
 * built from its spawn table. The callers see the object as void *, and
 * clItemboxCheck_Get's result as a pointer to its point count (the first
 * member), so the defining file keeps its own typed declarations. */

#include "game/types/Vec.h"

#ifdef __cplusplus
extern "C" {
#endif

int clItemboxCheck_FindWithinRadiusXZ(void *zones, Vec *pos);
int *clItemboxCheck_Get(void);
void clItemboxCheck_Destroy(void);
void clItemboxCheck_Create(void *table);

#ifdef __cplusplus
}
#endif

#endif /* GAME_MAPEFFECT_CLITEMBOXCHECK_H */
