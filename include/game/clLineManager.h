#ifndef GAME_CLLINEMANAGER_H
#define GAME_CLLINEMANAGER_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct clLineManager;
struct Waypoint;

#ifdef __cplusplus
extern "C" {
#endif

void *CourseData_GetOrCreate(int cup, int longRound, int reverse);
struct Waypoint *CourseData_GetPath(struct clLineManager *courseData, int idx);
int CourseData_ResolveByKey(struct clLineManager *courseData, const struct Waypoint *path);

#ifdef __cplusplus
}
#endif

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

void *CourseData_GetDefaultPathKey(struct clLineManager *p);

#ifdef __cplusplus
}
#endif

#endif /* GAME_CLLINEMANAGER_H */
