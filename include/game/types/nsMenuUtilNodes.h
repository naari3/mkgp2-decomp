#ifndef GAME_TYPES_NSMENUUTILNODES_H
#define GAME_TYPES_NSMENUUTILNODES_H
/*
 * nsMenuUtil rows built on clMenuNode (types/clMenuNode.h), which the
 * includer sets up first (MENUNODE_SPRITE, FADETRACK_*, and its inline
 * ~clMenuNode).
 *
 * clSpriteNode: one resource label. Its destructor is keyed in
 * game/clCSPartsTARanking.cpp, so only that unit emits the vtable and needs
 * the inline Draw, which types/nsMenuUtil.h defines after ~clMenuNode for
 * its -sym on .text. The callers pass layer 7 and delay 20 (flow menus) or
 * 30 (clFlowCard).
 * A unit that emitted a weak copy of the table (dropped at link; its class
 * name stays in the unit's strings: clFlowCard) defines
 * NSMENUUTIL_SPRITENODE_INLINE_DTOR and the inline destructor.
 *
 * MENUNODE_ZERO / MENUNODE_ONE: the constants the inline constructors start
 * their tracks with (default FADETRACK_ZERO / FADETRACK_ONE); clFlowBtPlease
 * reads its own .sdata2 labels there while its FadeTrack keeps the literals.
 */
#ifndef MENUNODE_ZERO
#define MENUNODE_ZERO FADETRACK_ZERO
#endif
#ifndef MENUNODE_ONE
#define MENUNODE_ONE FADETRACK_ONE
#endif
#include "game/types/ResCtrl.h"
#include "game/types/clMenuNode.h"
extern "C" unsigned char SpriteHandle_DrawOnce(struct ResCtrl *ctrl, int layer);

namespace nsMenuUtil {

class clSpriteNode : public clMenuNode {
public:
    clSpriteNode(float x, float y, short id, int layer_, int delay = 0, unsigned char flip_ = 0)
        : clMenuNode(0, delay), resId(id), layer(layer_), flip(flip_) {
        tracks[3].SetAll(x, x, MENUNODE_ONE, MENUNODE_ZERO, x);
        tracks[4].SetAll(y, y, MENUNODE_ONE, MENUNODE_ZERO, y);
    }
#ifdef NSMENUUTIL_SPRITENODE_INLINE_DTOR
    inline virtual ~clSpriteNode();
#else
    virtual ~clSpriteNode();
#endif
    inline virtual void Draw();
    short resId;
    char pad8A[2];
    int layer;
    unsigned char flip;
};

/* clFilterNode: a full-screen colour fill. The original defined its
 * destructor and Draw inline, so every unit that builds one emits weak
 * copies of them and of its table; clFlowGpPlease (FlowGpPleaseNodes.h) and
 * csSceneCoinMilage define them where their -sym on placement wants them,
 * with their own constants. clFlowBtPlease declares them inline without
 * the bodies (its weak table is zero-filled at link,
 * docs/notes/rtti_classes.md); NSMENUUTIL_FILTERNODE_EXTERN gives a unit
 * the out-of-line declarations instead. */
class clFilterNode : public clMenuNode {
public:
    clFilterNode(int frames = 0, unsigned char r_ = 0, unsigned char g_ = 0, unsigned char b_ = 0, int layer_ = 7)
        : clMenuNode(0, frames), r(r_), g(g_), b(b_), layer(layer_) {}
#ifdef NSMENUUTIL_FILTERNODE_EXTERN
    virtual ~clFilterNode();
    virtual void Draw();
#else
    inline virtual ~clFilterNode();
    inline virtual void Draw();
#endif
    unsigned char r, g, b;
    char pad8B;
    int layer;
};

}

#endif /* GAME_TYPES_NSMENUUTILNODES_H */
