#ifndef GAME_TYPES_CLMENUNODE_H
#define GAME_TYPES_CLMENUNODE_H

#include "game/types/FadeTrack.h"
#include "game/sprite/Sprite.h"
#include "game/types/ResCtrl.h"
#include "game/types/TextManager.h"
#include "game/ColorPack.h"
#include "game/TextRenderer_Draw.h"
#include "game/SpriteHandle.h"

/*
 * The rows of a menu or ranking list, nsMenuUtil:: (RTTI names). Every
 * inline member is in this one header: under -sym on they share its .text,
 * and the order the compiler makes them in is the target's in all six units
 * that use them (docs/thread_tips.md, "One header for a class family"). The
 * linker keeps the first copy of each: game/clCSPartsTARanking.cpp's
 * clMenuNode and clSpriteNode, game/clFlowGpPlease.cpp's clFilterNode.
 */

namespace nsMenuUtil {

/* One row: a sprite with five FadeTrack channels (alpha, scale x, scale y,
 * x, y) that start after `delay` frames. 0x88 bytes. */
struct clMenuNode {
    clMenuNode(Sprite *s, int d) : sprite(s), delay(d) {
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
    Sprite *sprite;
    int delay;              /* frames before the row appears */
    FadeTrack tracks[5];    /* alpha, scale x, scale y, x, y */
    unsigned char active;   /* the row has appeared */
    unsigned char flush;    /* flush the sprite layers after Draw */
    /* The end of the 0x88 bytes. Named so that a host compiler does not put
     * a derived class's first member (clSpriteNode::resId, clFilterNode::r)
     * into it, as the Itanium C++ ABI does with a base's tail padding. */
    unsigned char pad86[2];
    /* The per-frame step and draw. */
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
                sprite->AdvanceAnim(0.0165f);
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
};

/* One resource label. No destructor is written: the compiler's own is weak
 * and stands in clCSPartsTARanking.cpp's main .text. The callers pass layer 7
 * and delay 20 (flow menus) or 30 (clFlowCard). */
class clSpriteNode : public clMenuNode {
public:
    clSpriteNode(float x, float y, short id, int layer_, int delay = 0, unsigned char additive_ = 0)
        : clMenuNode(0, delay), resId(id), layer(layer_), additive(additive_) {
        tracks[3].SetAll(x, x, 1.0f, 0.0f, x);
        tracks[4].SetAll(y, y, 1.0f, 0.0f, y);
    }
    virtual void Draw() {
        ResCtrl rc;
        rc.resId = resId;
        rc.Show(tracks[3].Get(), tracks[4].Get());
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
        if (additive) {
            /* GXEnum.h names; the header is not included here, its types
             * clash with MSL's in clCSPartsTARanking.cpp. */
            rc.blendMode = 1; /* GX_BM_BLEND */
            rc.blendSrc = 4;  /* GX_BL_SRCALPHA */
            rc.blendDst = 1;  /* GX_BL_ONE */
        }
        rc.DrawOnce(layer);
    }
    short resId;
    int layer;
    unsigned char additive; /* blend additively (GX_BL_ONE) */
};

/* One line of text. Callers pass delay 20 (clFlowBtPlease,
 * clCSSceneAccoladeTA) or 0 (clFlowCard). */
class clStringNode : public clMenuNode {
public:
    /* A line of two-byte (Shift-JIS) characters, and a plain string. */
    clStringNode(float x, float y, const unsigned short *str, int delay = 0) : clMenuNode(0, delay), text() {
        tracks[3].SetAll(x, x, 1.0f, 0.0f, x);
        tracks[4].SetAll(y, y, 1.0f, 0.0f, y);
        text.font = 1;
        text.SetAlign(1);
        text.SetTextW(str);
        text.ApplyAlign();
        red = 255;
        green = 255;
        blue = 255;
        scale = 1.0f;
        layer = 7;
    }
    clStringNode(float x, float y, const char *str, int delay = 0) : clMenuNode(0, delay), text() {
        tracks[3].SetAll(x, x, 1.0f, 0.0f, x);
        tracks[4].SetAll(y, y, 1.0f, 0.0f, y);
        text.font = 1;
        text.SetAlign(1);
        text.SetText(str);
        text.ApplyAlign();
        red = 255;
        green = 255;
        blue = 255;
        scale = 1.0f;
        layer = 7;
    }
    void SetSpacing(int spacing) {
        text.advance = spacing;
        text.ApplyAlign();
    }
    /* In every other unit the destructor is the compiler's; clFlowCard, whose
     * copy the linker keeps, defines it (flowcard/string_node.hpp). */
#ifdef TEXTMANAGER_STRINGNODE_DTOR
    inline virtual ~clStringNode();
#endif
    virtual void Draw() {
        text.SetPos(tracks[3].value, tracks[4].value);
        if (tracks[0].active == 1) {
            text.color = Color_PackRGBA(red, green, blue, (int)(255.0f * tracks[0].value));
        }
        float sx = 1.0f;
        float sy = sx;
        if (tracks[1].active == 1) {
            sx = tracks[1].value;
        }
        if (tracks[2].active == 1) {
            sy = tracks[2].value;
        }
        text.SetScale(sx * scale, sy * scale);
        TextRenderer::GetInstance()->Draw(&text, layer);
    }
    TextManager text;
    int layer;
    unsigned char red, green, blue;
    char pad2BF;
    float scale;
};

/* A full-screen colour fill. */
class clFilterNode : public clMenuNode {
public:
    clFilterNode(int frames = 0, unsigned char r_ = 0, unsigned char g_ = 0, unsigned char b_ = 0, int layer_ = 7)
        : clMenuNode(0, frames), r(r_), g(g_), b(b_), layer(layer_) {}
    virtual ~clFilterNode() {}
    virtual void Draw() {
        ResCtrl ctrl;
        ctrl.mode = RESCTRL_TEV_COLOR;
        ctrl.SetSize(640.0f, 480.0f);
        ctrl.Show(320.0f, 240.0f);
        unsigned char a = (unsigned char)(255.0f * tracks[0].value);
        ctrl.SetColor((r << 24) | (g << 16) | (b << 8) | a);
        ctrl.DrawOnce(layer);
    }
    unsigned char r, g, b;
    char pad8B;
    int layer;
};

}

#endif /* GAME_TYPES_CLMENUNODE_H */
