#ifndef GAME_TYPES_CLLINEMANAGER_H
#define GAME_TYPES_CLLINEMANAGER_H

/* clLineManager (RTTI, a teSingleton<clLineManager>): the course path
 * tables (*_line.bin per cup, length and direction). Defined in
 * clLineManager.cpp; teSingleton<clLineManager>::ms_instance is the instance (CourseData_GetOrCreate). */

#include "game/types/teSingleton.h"

class clLineManager : public teSingleton<clLineManager> {
public:
    void *keys;
    int *values;
    clLineManager(int, int, int);
    virtual ~clLineManager();
    void SetupLines();
    inline unsigned char LoadMemory(const void *, unsigned long, const char *);
};

#endif /* GAME_TYPES_CLLINEMANAGER_H */
