#ifndef GAME_TYPES_FLOWSCENELIST_H
#define GAME_TYPES_FLOWSCENELIST_H

#include "game/types/clYTaskInterface.h"
#include "game/types/clYTaskManager.h"

/* The menus' task list: clYTaskManager<clMnTaskInterface>, the base of
 * clMnTaskManager (types/clMnTaskManager.h). */
typedef clYTaskManager<clMnTaskInterface> FlowSceneList;

#endif /* GAME_TYPES_FLOWSCENELIST_H */
