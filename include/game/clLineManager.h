#ifndef GAME_CLLINEMANAGER_H
#define GAME_CLLINEMANAGER_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct clLineManager;
struct Waypoint;

extern "C" {

void *CourseData_GetOrCreate(int first, int second, int third);

}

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
    void LoadFileTable(int course, int variant, int alternate, const char *pool);
    void LoadFileData(const char *file, unsigned long &size);
    unsigned char LoadMemoryTable(int course, int variant, int alternate, const char *pool);
};

#endif /* GAME_CLLINEMANAGER_H */
