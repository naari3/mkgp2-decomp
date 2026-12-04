#ifndef GAME_TYPES_NSMENUUTIL_H
#define GAME_TYPES_NSMENUUTIL_H
/* nsMenuUtil menu rows as clCSPartsTARanking.cpp sees them. The inline
 * ~clMenuNode is this header's .text under -sym on (0x80145DB0), and
 * clSpriteNode::Draw (types/nsMenuUtilNodes.h) follows it (0x80145E14). */
extern "C" void Sprite_Destroy(void *s, int flag);
extern "C" void SpriteHandle_DrawOnce(struct ResCtrl *ctrl, int layer);
#include "game/types/ResCtrl.h"
#define FADETRACK_EXTERN_CTOR
#include "game/types/FadeTrack.h"
#include "game/types/clMenuNode.h"
inline nsMenuUtil::clMenuNode::~clMenuNode() { Sprite_Destroy(sprite, 1); }
#include "game/types/nsMenuUtilNodes.h"
inline void nsMenuUtil::clSpriteNode::Draw() {
    ResCtrl rc;
    rc.resId = resId;
    rc.Show(tracks[3].Get(), tracks[4].Get(), 1.0f);
    if (tracks[0].active == 1) {
        rc.SetColor(0xFFFFFF00 | ((int)(255.0f * tracks[0].Get()) & 0xFF));
    }
    float sx = 1.0f;
    float sy = 1.0f;
    if (tracks[1].active == 1) {
        sx = tracks[1].Get();
    }
    if (tracks[2].active == 1) {
        sy = tracks[2].Get();
    }
    rc.scaleX = sx;
    rc.scaleY = sy;
    if (flip) {
        rc.blendMode = 1;
        rc.blendSrc = 4;
        rc.blendDst = 1;
    }
    SpriteHandle_DrawOnce(&rc, layer);
}
#endif
