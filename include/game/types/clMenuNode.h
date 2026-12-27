#ifndef GAME_TYPES_CLMENUNODE_H
#define GAME_TYPES_CLMENUNODE_H

/*
 * nsMenuUtil::clMenuNode (RTTI): one row of a menu or ranking list, a sprite
 * with five FadeTrack channels (alpha, scale x, scale y, x, y) that start
 * after `delay` frames. 0x88 bytes. Update and Draw do nothing here; the
 * copies the linker keeps are game/clCSPartsTARanking.cpp's.
 *
 * The users see the sprite through their own views, so a unit may define
 * MENUNODE_SPRITE (default: Sprite from types/Sprite.h) before including.
 *
 * Every unit defines the inline destructor itself, where its -sym on .text
 * placement wants it (in the unit or in its own header), as
 *     inline nsMenuUtil::clMenuNode::~clMenuNode() { Sprite_Destroy(sprite, 1); }
 * or with `delete sprite;` (clFlowCard, csSceneCoinMilage).
 */
#include "game/types/FadeTrack.h"

#ifndef MENUNODE_SPRITE
#include "game/types/Sprite.h"
#define MENUNODE_SPRITE Sprite
#endif

namespace nsMenuUtil {
struct clMenuNode {
    clMenuNode(MENUNODE_SPRITE *s, int d) : sprite(s), delay(d) {
        active = 0;
        flush = 0;
        tracks[0].active = 0;
        tracks[1].active = 0;
        tracks[2].active = 0;
        tracks[3].active = 0;
        tracks[4].active = 0;
    }
    clMenuNode() : sprite(0), delay(0) {
        active = 0;
        flush = 0;
        tracks[0].active = 0;
        tracks[1].active = 0;
        tracks[2].active = 0;
        tracks[3].active = 0;
        tracks[4].active = 0;
    }
    virtual ~clMenuNode() { delete sprite; }
    virtual void Update() {}
    virtual void Draw() {}
    MENUNODE_SPRITE *sprite;
    int delay;              /* frames before the row appears */
    FadeTrack tracks[5];    /* alpha, scale x, scale y, x, y */
    unsigned char active;   /* the row has appeared */
    unsigned char flush;    /* flush the sprite layers after Draw */
    unsigned char pad86[2]; /* tail padding, named so a derived class cannot use it */
#ifdef MENUNODE_FRAME_DT
    /* The per-frame step and draw, for units that define MENUNODE_FRAME_DT
     * (their frame time label) and declare Sprite_AdvanceAnim,
     * SpriteAnim_Draw and SpriteHandle_DrawAllLayersThunk2. The other units
     * write the same loop out in their list code. */
    void Tick() {
        if (delay > 0) {
            delay--;
        } else {
            if (delay <= 0) {
                active = 1;
            }
            for (int i = 0; i < 5; i++) {
                tracks[i].Step();
            }
            Update();
            if (sprite != 0) {
                if (tracks[0].active == 1) {
                    sprite->alpha = tracks[0].value;
                }
                if (tracks[1].active == 1) {
                    sprite->scaleX = tracks[1].value;
                }
                if (tracks[2].active == 1) {
                    sprite->scaleY = tracks[2].value;
                }
                if (tracks[3].active == 1) {
                    sprite->x = tracks[3].value;
                }
                if (tracks[4].active == 1) {
                    sprite->y = tracks[4].value;
                }
                sprite->AdvanceAnim(MENUNODE_FRAME_DT);
            }
        }
    }
    void Render() {
        if (active) {
            if (sprite != 0) {
                sprite->Draw();
            }
            Draw();
            if (flush == 1) {
                SpriteHandle_DrawAllLayersThunk2();
            }
        }
    }
#endif
};
}

#ifndef MENUNODE_ZERO
#define MENUNODE_ZERO FADETRACK_ZERO
#endif
#ifndef MENUNODE_ONE
#define MENUNODE_ONE FADETRACK_ONE
#endif
#include "game/types/ResCtrl.h"
namespace nsMenuUtil {

class clSpriteNode : public clMenuNode {
public:
    clSpriteNode(float x, float y, short id, int layer_, int delay = 0, unsigned char flip_ = 0)
        : clMenuNode(0, delay), resId(id), layer(layer_), flip(flip_) {
        tracks[3].SetAll(x, x, MENUNODE_ONE, MENUNODE_ZERO, x);
        tracks[4].SetAll(y, y, MENUNODE_ONE, MENUNODE_ZERO, y);
    }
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
    virtual ~clFilterNode() {}
    inline virtual void Draw();
    unsigned char r, g, b;
    char pad8B;
    int layer;
};

}

static inline unsigned int PackRGBA(unsigned char r, unsigned char g, unsigned char b, unsigned char a) {
    return (r << 24) | (g << 16) | (b << 8) | a;
}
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
    rc.DrawOnce(layer);
}
inline void nsMenuUtil::clFilterNode::Draw() {
    ResCtrl ctrl;
    ctrl.mode = 2;
    ctrl.SetSize(640.0f, 480.0f);
    ctrl.Show(320.0f, 240.0f, 1.0f);
    unsigned int color = PackRGBA(r, g, b, (unsigned char)(255.0f * tracks[0].value));
    ctrl.SetColor(color);
    ctrl.DrawOnce(layer);
}

#endif /* GAME_TYPES_CLMENUNODE_H */
