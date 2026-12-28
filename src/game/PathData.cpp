/*
 * The course path data singleton @ 0x801DC510..0x801DC630: the empty path
 * debug draw, the path lookup for the current round, and the release and
 * lazy getter of the singleton (an operator new(1) handle) that the lookup takes
 * as its owner.
 */
#include "game/types/clLineManager.h"
#include "game/clGame.h"
#include "game/clLineManager.h"
#include "game/GameIds.h"
#include "game/PathCursor.h"
/* The path given for a round outside the course table: one point. */
int kDummyOnePointPath[8] = {
    1, 0, 0, 0, -1, 0, 0, 0
};
/* clLineManager::GetPath (clLineManager.cpp) takes two arguments; this caller
 * passes the reverse flag as a third one, so it keeps its own prototype. */
#include "game/types/operator_new.h"
#include "game/PathData.h"
PathData *g_pathFollowerGlobalAlloc;

/* AISystem::RenderAll calls this after clEnemyThink::Render for each kart, with
 * 0. Empty in this build (a path debug draw). */
void PathData::Render(int arg) {}

static inline struct clLineManager *GetCourseData(void) {
    return teSingleton<clLineManager>::ms_instance == 0 ? 0 : teSingleton<clLineManager>::ms_instance;
}

void *PathData::GetByContext(int variant) {
    int cup = g_cupId;
    int longRound = g_longRoundFlag;
    int reverse = g_reverseRoundFlag;

    if (cup < CUP_MR || cup >= CUP_MR_CHALLENGE) {
        return kDummyOnePointPath;
    }
    if (longRound < 0 || longRound >= 2) {
        return kDummyOnePointPath;
    }
    if (reverse < 0 || reverse >= 2) {
        return kDummyOnePointPath;
    }
    if (variant < 0) {
        variant = 0;
    } else if (variant >= 6) {
        variant = 5;
    }
    return GetCourseData()->GetPath(variant);
}

static inline void FreeIfSet(void *p) {
    if (p != 0) {
        delete p;
    }
}

void PathData::Release(void) {
    void *p = g_pathFollowerGlobalAlloc;
    if (p != 0) {
        FreeIfSet(p);
    }
    g_pathFollowerGlobalAlloc = 0;
}

PathData *PathData::Get(void) {
    if (g_pathFollowerGlobalAlloc == 0) {
        g_pathFollowerGlobalAlloc = new PathData;
    }
    return g_pathFollowerGlobalAlloc;
}
