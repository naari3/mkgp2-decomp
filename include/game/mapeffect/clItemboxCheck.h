#ifndef GAME_MAPEFFECT_CLITEMBOXCHECK_H
#define GAME_MAPEFFECT_CLITEMBOXCHECK_H

/* game/mapeffect/clItemboxCheck.cpp: the item box positions of a course,
 * reduced to at most 20 distinct XZ points, built from its spawn table, and
 * the singleton that holds it. */

#include "game/types/SpawnRow.h"

struct Vec;

/* The item box positions of a course as at most 20 distinct XZ points
 * (mapeffect/clItemboxCheck.cpp). */
struct clItemboxCheck {
    int count;
    Vec *pts;

    clItemboxCheck(const SpawnRow *spawn);
    ~clItemboxCheck();
    /* The first point within 500 units of pos on the XZ plane, or -1. */
    int FindWithinRadiusXZ(const Vec *pos);
};

extern "C" {
clItemboxCheck *clItemboxCheck_Get(void);
void clItemboxCheck_Destroy(void);
void clItemboxCheck_Create(const void *table); /* the item box table, SpawnRow rows */
}

#endif /* GAME_MAPEFFECT_CLITEMBOXCHECK_H */
