#ifndef GAME_TYPES_FLOWDISPATCHER_H
#define GAME_TYPES_FLOWDISPATCHER_H

/*
 * FlowDispatcher (0x38 bytes): runs the flow table, one FlowObject at a
 * time, with the sequence menu as the fallback scene.
 *
 *   FlowDispatcher_Create   game/FlowDispatcher_ScopedTimer.c (ctor inline there)
 *   ~FlowDispatcher         linked as FlowDispatcher_Dtor
 *   Flow_TransitionTo, DebugOverlay_Dispatch, MainGameLoop
 */
#include "game/types/FlowEntry.h"
#include "game/types/FlowObject.h"

typedef struct FlowDispatcher FlowDispatcher;
struct FlowDispatcher {
    const FlowEntry *entries;     /* 0x00 */
    int currentIndex;       /* 0x04 -4: the sequence menu */
    FlowObject *current;    /* 0x08 */
    int count;              /* 0x0C rows in entries */
    FlowObject *menu;       /* 0x10 the sequence menu (clMenu, game/SeqMenuScene.c) */
    int overlay;            /* 0x14 */
    float average[3];       /* 0x18 */
    float total[3];         /* 0x24 */
    int frames;             /* 0x30 */
    int cleanupTag;         /* 0x34 */
    inline FlowDispatcher(const FlowEntry *table, int start);
    ~FlowDispatcher();
};

#endif /* GAME_TYPES_FLOWDISPATCHER_H */
