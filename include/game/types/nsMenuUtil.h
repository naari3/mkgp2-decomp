#ifndef GAME_TYPES_NSMENUUTIL_H
#define GAME_TYPES_NSMENUUTIL_H
/* nsMenuUtil menu rows as RankPanel_80144430.cpp sees them. The inline
 * ~clMenuNode and clSpriteNode::Draw are this header's .text under -sym on
 * (0x80145DB0, 0x80145E14). */
extern "C" void Sprite_Destroy(void *s, int flag);
extern "C" void SpriteHandle_DrawOnce(struct ResCtrl *ctrl, int layer);
#include "game/types/ResCtrl.h"
struct SpriteObj {
    char pad0[4];
    int mode;
    char pad8[4];
    float x, y, scaleX, scaleY, f1C, alpha;
};
#define FADETRACK_EXTERN_CTOR
#include "game/types/FadeTrack.h"
#define MENUNODE_SPRITE SpriteObj
#include "game/types/clMenuNode.h"
inline nsMenuUtil::clMenuNode::~clMenuNode() { Sprite_Destroy(sprite, 1); }
namespace nsMenuUtil {

/* one resource label */
class clSpriteNode : public clMenuNode {
public:
    clSpriteNode(float x, float y, short id, int layer_, int delay = 0, unsigned char flip_ = 0)
        : clMenuNode(0, delay), resId(id), layer(layer_), flip(flip_) {
        tracks[3].Set(x, x, 1.0f);
        tracks[4].Set(y, y, 1.0f);
    }
    virtual ~clSpriteNode();
    virtual void Draw()
    {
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
    short resId;
    char pad8A[2];
    int layer;
    unsigned char flip;
};
}
#endif
