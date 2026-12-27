#ifndef GAME_FLOWGPPLEASENODES_H
#define GAME_FLOWGPPLEASENODES_H
/* Menu rows of clFlowGpPlease; their inline functions are this header's
 * .text under -sym on. */
#define FADETRACK_ZERO 0.0f
#define FADETRACK_ONE 1.0f
#define FADETRACK_EXTERN_CTOR
#include "game/types/FadeTrack.h"
/* Defined here so that under -sym on it is this header's first function. */
inline FadeTrack::FadeTrack() {
    speed = FADETRACK_ZERO;
    t = FADETRACK_ZERO;
}

static inline unsigned int PackRGBA(unsigned char r, unsigned char g, unsigned char b, unsigned char a) {
    return (r << 24) | (g << 16) | (b << 8) | a;
}

/* clSpriteNode's destructor is inline here, so the unit emits a weak copy of
 * its table. The linker drops it, but it fixes the order of the class names
 * and of the constants (docs/notes/rtti_classes.md, "clFlowGpPlease"). */
#define NSMENUUTIL_SPRITENODE_INLINE_DTOR
#include "game/types/nsMenuUtil.h"
/* Fade a node in over its alpha track. */
static inline void FadeNodeIn(nsMenuUtil::clMenuNode *n) {
    n->tracks[0].SetAll(0.0f, 1.0f, 0.1f, 0.0f, 0.0f);
}
inline nsMenuUtil::clFilterNode::~clFilterNode() {}
inline void nsMenuUtil::clFilterNode::Draw() {
    ResCtrl ctrl;
    ctrl.mode = 2;
    ctrl.SetSize(640.0f, 480.0f);
    ctrl.Show(320.0f, 240.0f, 1.0f);
    unsigned int color = PackRGBA(r, g, b, (unsigned char)(255.0f * tracks[0].value));
    ctrl.SetColor(color);
    ctrl.DrawOnce(layer);
}

#endif
