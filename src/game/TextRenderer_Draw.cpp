#include "game/TextDraw801F.h"

extern "C" void TextRenderer_Draw(void *, TextManager *manager, int layer) {
    struct {
        const TextDraw801F *text;
        int layer;
    } draw;
    float sine, cosine;
    float specialAdvance, normalAdvance, lineAdvance;
    float cursorX, cursorY;
    float extraAdvance;
    float px, py;
    int i;

    draw.text = (const TextDraw801F *)manager;
    draw.layer = layer;
    if (!isJapanese()) {
        specialAdvance = lbl_806DA738[0];
        normalAdvance = lbl_806DA740[0];
        lineAdvance = lbl_806DA740[1];
        if (draw.text->font == 1) {
            float width = lbl_806DA748[0];
            normalAdvance = width;
            lineAdvance = lbl_806DA748[1];
            specialAdvance = lbl_806DA768 * width;
        }
    } else {
        specialAdvance = lbl_806DA750[0];
        normalAdvance = lbl_806DA758[0];
        lineAdvance = lbl_806DA758[1];
        if (draw.text->font == 1) {
            float width = lbl_806DA760[0];
            normalAdvance = width;
            lineAdvance = lbl_806DA760[1];
            specialAdvance = lbl_806DA768 * width;
        }
    }
    cursorX = draw.text->cursorX;
    cursorY = lbl_806DA76C;
    i = 0;
    sine = (float)sin(draw.text->angle);
    cosine = (float)cos(draw.text->angle);
    extraAdvance = lbl_806DA76C;

    /* fakematch (MWCC): keep the sentinel read separate from the glyph read.
     * natural: draw.text->glyphs[i] != 0xFFFF */
    while ((const volatile unsigned short &)draw.text->glyphs[i] != 0xFFFF && i < 256) {
        float y = cursorY * draw.text->scaleY;
        float x = cursorX * draw.text->scaleX;
        extraAdvance += draw.text->advance;
        px = extraAdvance + (draw.text->x + (cosine * x - sine * y));
        py = draw.text->y + (sine * x + cosine * y);
        const unsigned short &glyph = draw.text->glyphs[i];
        if (glyph == 0x28E) {
            cursorX += specialAdvance;
        } else if (glyph == 0) {
            cursorX += normalAdvance;
        } else if (glyph == 0xC000) {
            cursorY += lineAdvance;
            cursorX = draw.text->cursorX;
        } else if (glyph < 0x2E3) {
            ResCtrl ctrl;
            int resource = lbl_804E5590[glyph].normalResource;
            if (draw.text->font == 1) resource = lbl_804E5590[glyph].largeResource;
            ctrl.resId = resource;
            ctrl.SetColor(draw.text->color);
            ctrl.SetScaleXY(draw.text->scaleX, draw.text->scaleY);
            ctrl.rotation = draw.text->angle;
            ctrl.textMode = draw.text->mode;
            if (!(draw.text->mode > -1 && draw.text->mode < 2)) ctrl.textMode = 0;
            if (draw.text->mode == 1) {
                ctrl.Show(px, py, draw.text->z);
            } else {
                ctrl.Show(px, py, lbl_806DA770);
            }
            SpriteHandle_DrawOnce(&ctrl, draw.layer);
            if (glyph < 0x28E) {
                cursorX += normalAdvance;
            } else if (draw.text->font == 1) {
                cursorX += normalAdvance;
            } else {
                cursorX += specialAdvance;
            }
        } else {
            cursorX += normalAdvance;
        }
        ++i;
    }
}

#ifdef __MWERKS__
/* fakematch (MWCC): the weak ResCtrl destructor gets no exception table here.
 * natural: leave exception handling enabled for the drawing function. */
#pragma exceptions off
#endif
