#ifndef GAME_TYPES_FLOWDISPATCHER_H
#define GAME_TYPES_FLOWDISPATCHER_H

/*
 * FlowDispatcher (0x38 bytes): runs the flow table, one clJobRunner at a
 * time, with the sequence menu as the fallback scene.
 *
 *   FlowDispatcher_Create   the constructor is inline there
 *   FlowDispatcher::MainLoop            each frame: the debug overlay, Draw and Update
 *                           of the current runner, the PCB link and the
 *                           service button; it ends on Update's -3, the
 *                           service button (test mode) or a link or
 *                           steering board error (an error screen until
 *                           the test button)
 *   FlowDispatcher::TransitionTo       deletes the current runner and builds the next:
 *                           -4 the sequence menu, -1 the next row of the
 *                           table, otherwise that row
 *   FlowDispatcher::DrawDebugOverlay   draws debug overlay page `overlay` (1-13:
 *                           frame times, profiler bars, memory, sound,
 *                           PCB, kart physics, build stamp)
 *
 * A runner's Update returns -2 to stay, -3 to end the application, or a
 * row index (or -1 / -4) to switch to.
 */
#include "game/types/FlowEntry.h"
#include "game/clJobRunner.h"

typedef struct FlowDispatcher FlowDispatcher;
/* FlowDispatcher::overlay, the debug overlay page. */
enum DebugOverlay {
    OVERLAY_NONE,
    OVERLAY_TIMES,
    OVERLAY_SYSTEMS,
    OVERLAY_KARTS,
    OVERLAY_EFFECTS,
    OVERLAY_ITEMS,
    OVERLAY_MAP,
    OVERLAY_HEAP,
    OVERLAY_PROGRAMMERS,
    OVERLAY_ALL_BARS,
    OVERLAY_SOUND,
    OVERLAY_PCB,
    OVERLAY_PHYSICS,
    OVERLAY_BUILD
};

struct FlowDispatcher {
    const FlowEntry *entries;     /* 0x00 */
    int currentIndex;       /* 0x04 -4: the sequence menu */
    clJobRunner *current;    /* 0x08 */
    int count;              /* 0x0C rows in entries */
    clJobRunner *menu;       /* 0x10 the sequence menu (clMenu, game/clMenu.cpp) */
    int overlay;            /* 0x14 debug overlay page, 0 = none; buttons 0x40 / 0x80 step it when debugDisplay is on */
    float average[3];       /* 0x18 page 1: JOB, DRAW, RENDER times over the last 60 frames */
    float total[3];         /* 0x24 their sums for the current 60 frames */
    int frames;             /* 0x30 frames summed in total */
    int cleanupTag;         /* 0x34 raised by each transition (SceneFlow_SetCleanupTag) */
    inline FlowDispatcher(const FlowEntry *table, int start);
    ~FlowDispatcher();

    void TransitionTo(int index);

    void DrawDebugOverlay();
    void DrawFrameTimes();

    void MainLoop();
};

FlowDispatcher *FlowDispatcher_Create(const FlowEntry *table, int start);
extern "C" {
}

#endif /* GAME_TYPES_FLOWDISPATCHER_H */
