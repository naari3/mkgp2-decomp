#ifndef GAME_TYPES_DBGMENUENTRY_H
#define GAME_TYPES_DBGMENUENTRY_H

/* One row of the debug scene menu (g_dbgSceneEntries): the scene's
 * constructor and its label (DbgMenu.cpp). */
struct clHidaka_base;
typedef struct clHidaka_base *(*DbgSceneCtor)(void);

typedef struct DbgMenuEntry {
    /* 0x000 */ DbgSceneCtor ctor;
    /* 0x004 */ const char *name;
} DbgMenuEntry;

#endif /* GAME_TYPES_DBGMENUENTRY_H */
