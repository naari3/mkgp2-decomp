#ifndef TEXT_DRAW_801F_H
#define TEXT_DRAW_801F_H
#include "game/FlowScene.h"
#include "game/types/TextManager.h"
struct GlyphDraw801F {
    unsigned short card,code;
    int normalResource,largeResource,altResource;
};
extern "C" {
extern GlyphDraw801F g_glyphTable[];
extern const float lbl_806DA738[2], lbl_806DA740[2], lbl_806DA748[2];
extern const float lbl_806DA750[2], lbl_806DA758[2], lbl_806DA760[2];
extern const float lbl_806DA768, lbl_806DA76C, lbl_806DA770;
void SpriteHandle_DrawOnce(ResCtrl *, int);
double sin(double);
double cos(double);
}
#endif
