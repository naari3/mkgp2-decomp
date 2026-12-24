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

#define MENUNODE_SPRITE Sprite
#include "game/types/clMenuNode.h"
inline nsMenuUtil::clMenuNode::~clMenuNode() { Sprite_Destroy(sprite, 1); }
/* Fade a node in over its alpha track. */
static inline void FadeNodeIn(nsMenuUtil::clMenuNode *n) {
    n->tracks[0].SetAll(0.0f, 1.0f, 0.1f, 0.0f, 0.0f);
}
#include "game/types/nsMenuUtilNodes.h"
unsigned char FilterAlpha(float value);
inline nsMenuUtil::clFilterNode::~clFilterNode() {}
inline void nsMenuUtil::clFilterNode::Draw() {
    ResCtrl ctrl;
    ctrl.mode = 2;
    ctrl.SetSize(640.0f, 480.0f);
    ctrl.Show(320.0f, 240.0f, 1.0f);
    unsigned int color = PackRGBA(r, g, b, FilterAlpha(tracks[0].value));
    ctrl.SetColor(color);
    SpriteHandle_DrawOnce(&ctrl, layer);
}

/* An ordinary function behind clFilterNode::Draw: it is generated ahead of
 * Draw, so its 255 is numbered before Draw's 640 and 480 as in the target.
 * Draw's call is inlined and the linker drops this copy. ASSUMED name. */
unsigned char FilterAlpha(float value) { return (unsigned char)(255.0f * value); }

#endif
