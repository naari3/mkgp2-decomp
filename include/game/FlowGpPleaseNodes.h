#ifndef GAME_FLOWGPPLEASENODES_H
#define GAME_FLOWGPPLEASENODES_H
/* Menu rows of clFlowGpPlease; their inline functions are this header's
 * .text under -sym on. */
#define FADETRACK_ZERO 0.0f
#define FADETRACK_ONE 1.0f
#include "game/types/FadeTrack.h"


/* Every virtual of clSpriteNode is inline, so the unit emits a weak copy of
 * its table. The linker drops it, but it fixes the order of the class names
 * and of the constants (docs/notes/rtti_classes.md, "clFlowGpPlease"). */
#include "game/types/nsMenuUtil.h"
/* Fade a node in over its alpha track. */
static inline void FadeNodeIn(nsMenuUtil::clMenuNode *n) {
    n->tracks[0].SetAll(0.0f, 1.0f, 0.1f, 0.0f, 0.0f);
}
#endif
