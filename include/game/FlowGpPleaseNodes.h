#ifndef GAME_FLOWGPPLEASENODES_H
#define GAME_FLOWGPPLEASENODES_H
/* Menu rows of clFlowGpPlease; their inline functions are this header's
 * .text under -sym on. */
#define FADETRACK_ZERO lbl_806D9E20
#define FADETRACK_ONE lbl_806D9E24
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

namespace nsMenuUtil {
/* Defined in game/clCSPartsTARanking.cpp (key function Update). */
class clMenuNode {
public:
    clMenuNode(CourseSprite *s, int d) : sprite(s), delay(d) {
        active = 0; flag = 0;
        tween[0].active = 0; tween[1].active = 0; tween[2].active = 0;
        tween[3].active = 0; tween[4].active = 0;
    }
    virtual ~clMenuNode() { Sprite_Destroy(sprite, 1); }
    virtual void Update();
    virtual void Draw();
    void Fade() {
        tween[0].SetAll(lbl_806D9E20, lbl_806D9E24, lbl_806D9E3C, lbl_806D9E20, lbl_806D9E20);
    }
    CourseSprite *sprite;
    int delay;
    FadeTrack tween[5];
    unsigned char active, flag;
    unsigned char pad86[2]; /* spelled out: other ABIs would put a derived member here */
};

/* Defined in game/clCSPartsTARanking.cpp. */
class clSpriteNode : public clMenuNode {
public:
    clSpriteNode(int id, float x, float size) : clMenuNode(0, 20) {
        text = id; layer = 7; flip = 0;
        tween[3].SetAll(x, x, lbl_806D9E24, lbl_806D9E20, x);
        tween[4].SetAll(size, size, lbl_806D9E24, lbl_806D9E20, size);
    }
    virtual ~clSpriteNode();
    virtual void Draw();
    short text;
    int layer;
    unsigned char flip;
};

class clFilterNode : public clMenuNode {
public:
    clFilterNode(int d, unsigned char r_, unsigned char g_, unsigned char b_, int layer_)
        : clMenuNode(0, d) {
        r = r_; g = g_; b = b_; layer = layer_;
    }
    virtual ~clFilterNode() {}
    virtual void Draw() {
        ResCtrl ctrl;
        ctrl.mode = 2;
        ctrl.SetSize(lbl_806D9E7C, lbl_806D9E80);
        ctrl.Show(lbl_806D9E30, lbl_806D9E34, lbl_806D9E24);
        unsigned int color = PackRGBA(r, g, b, (unsigned char)(lbl_806D9E78 * tween[0].value));
        ctrl.SetColor(color);
        SpriteHandle_DrawOnce(&ctrl, layer);
    }
    unsigned char r, g, b, pad8B;
    int layer;
};
}

#endif
