#ifndef GAME_TYPES_CLMENUNODE_H
#define GAME_TYPES_CLMENUNODE_H

/*
 * nsMenuUtil::clMenuNode (RTTI): one row of a menu or ranking list, a sprite
 * with five FadeTrack channels (alpha, scale x, scale y, x, y) that start
 * after `delay` frames. 0x88 bytes. Update and Draw are keyed in
 * game/clCSPartsTARanking.cpp.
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
    inline virtual ~clMenuNode();
#ifdef MENUNODE_WEAK_TABLE
    /* For a unit whose own copy of the table was dropped at link
     * (clFlowBtPlease): all three virtuals inline, so the table is weak. */
    inline virtual void Update();
    inline virtual void Draw();
#else
    virtual void Update();
    virtual void Draw();
#endif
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
                Sprite_AdvanceAnim(sprite, MENUNODE_FRAME_DT);
            }
        }
    }
    void Render() {
        if (active) {
            if (sprite != 0) {
                SpriteAnim_Draw(sprite);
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

#endif /* GAME_TYPES_CLMENUNODE_H */
