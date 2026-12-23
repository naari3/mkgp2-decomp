#ifndef GAME_TYPES_CLMENU_H
#define GAME_TYPES_CLMENU_H

#include "game/types/clJobRunner.h"

/* One row of the debug sequence menu: the same table the flow dispatcher
 * runs (FlowEntry), seen with the flag that hides a row. */
typedef struct MenuEntry {
    /* 0x0 */ struct FlowObject *(*create)(void);
    /* 0x4 */ const char *name;
    /* 0x8 */ unsigned char pad8;
    /* 0x9 */ unsigned char hidden;
} MenuEntry;

/* The sequence menu (SeqMenuScene.c): FlowDispatcher builds one over its
 * flow table and shows it for start index -4. */
struct clMenu : clJobRunner {
    virtual int Update();
    virtual void Draw();
    virtual ~clMenu();
    clMenu(MenuEntry *);
    MenuEntry *entries;
    int count;
    int cursor;
    int blink;
};

#endif /* GAME_TYPES_CLMENU_H */
