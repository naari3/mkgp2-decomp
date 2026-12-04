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
extern "C" void SpriteHandle_DrawOnce(struct ResCtrl *ctrl, int layer);

namespace nsMenuUtil {

class clSpriteNode : public clMenuNode {
public:
    clSpriteNode(float x, float y, short id, int layer_, int delay = 0, unsigned char flip_ = 0)
        : clMenuNode(0, delay), resId(id), layer(layer_), flip(flip_) {
        tracks[3].SetAll(x, x, MENUNODE_ONE, MENUNODE_ZERO, x);
        tracks[4].SetAll(y, y, MENUNODE_ONE, MENUNODE_ZERO, y);
    }
    virtual ~clSpriteNode();
    inline virtual void Draw();
    short resId;
    char pad8A[2];
    int layer;
    unsigned char flip;
};

}

#endif /* GAME_TYPES_NSMENUUTILNODES_H */
