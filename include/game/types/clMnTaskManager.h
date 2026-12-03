#ifndef GAME_TYPES_CLMNTASKMANAGER_H
#define GAME_TYPES_CLMNTASKMANAGER_H

/* clMnTaskManager (RTTI): the menus' task list, a FlowSceneList child.
 * CLMNTASKMANAGER_EXTERNAL_VTABLE: the units that see the key function
 * first (the vtable is emitted elsewhere). */
#include "game/types/FlowSceneList.h"

struct clMnTaskManager : FlowSceneList {
    clMnTaskManager() {}
#ifdef CLMNTASKMANAGER_EXTERNAL_VTABLE
    virtual void _key2();
#endif
    virtual void Update();
    virtual void Draw();
#ifndef CLMNTASKMANAGER_EXTERNAL_VTABLE
    virtual void _key2();
#endif
    void Sort();
    void Kill(unsigned int id);
    ListIter Remove(ListIter it) { return entries.Erase(it); }
};

#endif /* GAME_TYPES_CLMNTASKMANAGER_H */
