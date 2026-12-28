#ifndef GAME_CLLINEMANAGER_H
#define GAME_CLLINEMANAGER_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct clLineManager;
struct Waypoint;

extern "C" {

void *CourseData_GetOrCreate(int cup, int longRound, int reverse);


}

#endif /* GAME_CLLINEMANAGER_H */
