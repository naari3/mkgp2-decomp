#ifndef GAME_TYPES_CLLINEMANAGER_H
#define GAME_TYPES_CLLINEMANAGER_H

/* clLineManager (RTTI, a teSingleton<clLineManager>): the course path
 * tables (*_line.bin per cup, length and direction). Defined in
 * clLineManager.cpp; teSingleton<clLineManager>::ms_instance is the instance (CourseData_GetOrCreate). */

#include "game/types/teSingleton.h"

struct Waypoint;

class clLineManager : public teSingleton<clLineManager> {
public:
    Waypoint **keys; /* the file: a list of paths, offsets until SetupLines, ended by 0 */
    int *values;     /* number of waypoints of each */
    clLineManager(int, int, int);
    virtual ~clLineManager();
    void SetupLines();
    inline unsigned char LoadMemory(const void *, unsigned long, const char *);

public:
    Waypoint *GetPath(int idx);
    Waypoint *GetDefaultPathKey();
    int ResolveByKey(const Waypoint *path);
};

#endif /* GAME_TYPES_CLLINEMANAGER_H */
