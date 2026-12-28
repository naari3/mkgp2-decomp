/*
 * A second, empty singleton next to PathFollower (PathData, PathData.cpp).
 *
 * One unit: the release/get pair is how every singleton unit here ends, and
 * the pointer at 0x806D18A8 sits alone in its own 8-byte .sbss slot, as the
 * single variable of a unit does (the main singleton's slot comes right
 * before it and belongs to the previous unit).
 */
#include "game/types/operator_new.h"
#include "game/PathFollowerAux.h"
PathDataAux *g_pathFollowerAuxAlloc;

PathDataAux *PathDataAux::Get(void) {
    if (g_pathFollowerAuxAlloc == 0) {
        g_pathFollowerAuxAlloc = new PathDataAux;
    }
    return g_pathFollowerAuxAlloc;
}

void PathDataAux::Release(void) {
    if (g_pathFollowerAuxAlloc != 0) {
        delete g_pathFollowerAuxAlloc;
    }
    g_pathFollowerAuxAlloc = 0;
}
