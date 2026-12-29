#ifndef GAME_CLITEMBOXMANAGER_H
#define GAME_CLITEMBOXMANAGER_H

/* The clItemBoxManager class and clItemBoxManager.cpp's C-linkage
 * functions, as defined there. */

#include "game/types/teSingleton.h"

/* clItemBoxManager (clItemBoxManager.cpp), the teSingleton that owns the
 * course's item boxes; teSingleton<clItemBoxManager>::ms_instance is its instance (teSingleton's
 * ms_instance). C++ only. */

#include <list>

class clItemBoxResponder;
struct clItemBox;

/* The item boxes of a course and the karts that can pick them up. */
class clItemBoxManager : public teSingleton<clItemBoxManager> {
public:
    clItemBoxManager(const struct SpawnRow *table);
    virtual ~clItemBoxManager();
    std::list<clItemBoxResponder *> responders;
    std::list<clItemBox *> boxes;
    unsigned char active;

    void Draw_Inner();
    void Update_Inner();

public:
    void Update();
    void Draw();
    void RegisterResponder(clItemBoxResponder *responder);
    void UnregisterResponder(clItemBoxResponder *responder);
};

class clItemBoxManager;

extern "C" {

struct clItemBoxManager *clItemBoxManager_GetOrCreate(const struct SpawnRow *table);

}

#endif /* GAME_CLITEMBOXMANAGER_H */
