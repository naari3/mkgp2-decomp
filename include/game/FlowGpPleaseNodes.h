#ifndef GAME_FLOWGPPLEASENODES_H
#define GAME_FLOWGPPLEASENODES_H
/* Menu rows of clFlowGpPlease. */
#include "game/types/clMenuNode.h"
/* Fade a node in over its alpha track. */
static inline void FadeNodeIn(nsMenuUtil::clMenuNode *n) {
    n->tracks[0].SetAll(0.0f, 1.0f, 0.1f, 0.0f, 0.0f);
}
#endif
