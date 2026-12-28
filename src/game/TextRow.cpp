/*
 * TextRow (0x802170F0..0x802174F4): a row of text sprites laid out side by
 * side, used by the card prompts of clCpop.cpp and by the menus that hold
 * one. A unit of its own: its functions read a float pool of their own
 * (.sdata2 0x806DAEC0..0x806DAED4, padded to 8), in which 0.0 and 1.0 are
 * pooled again although clCpop.cpp, linked right behind, has both. Built
 * like clCpop.cpp with -inline deferred, so the functions are generated in
 * the reverse of this order.
 */
#include "game/TextRenderer_Draw.h"
#include "game/FlowScene.h"
#include "game/types/TextManager.h"
#include "game/types/TextRow.h"

/* FlowScene.h declares these on TextManager; same object. */
static inline void SetText(TextManager *t, const char *s) { t->SetTexture(s); }

static inline void SetPos(TextManager *t, float x, float y) { t->SetPos(x, y); }

static inline void SetAlign(TextManager *t, int mode) { t->SetAlign(mode); }

#include "game/ColorPack.h"

static inline float Advance(TextManager *t, float gap) {
    float delta = gap - t->cursorX;
    return delta + t->advance;
}

TextRow::TextRow() {
    layer = 6;
    align = 0;
    font = 1;
    alpha = 0xFF;
    dirty = 0;
    x = y = 0.0f;
    sx = sy = 1.0f;
}

/* FlowScene.h declares the destructor out of line; here it is inlined. */

TextRow::~TextRow() {
    for (std::vector<TextManager *>::iterator it = sprites.begin(); it != sprites.end(); it++) {
        delete *it;
    }
}

void TextRow::Draw() {
    void *list = TextRenderer_GetInstance();
    for (std::vector<TextManager *>::iterator it = this->sprites.begin(); it != this->sprites.end(); it++) {
        TextRenderer_Draw(list, *it, this->layer);
    }
}

void TextRow::AddText(const char *text, unsigned char r, unsigned char g, unsigned char b, float spacing) {
    this->dirty = 1;
    TextManager *t = new TextManager;
    SetText(t, text);
    t->color = Color_PackRGBA(r, g, b, this->alpha);
    SetPos(t, this->x, this->y);
    t->SetScale(this->sx, this->sy);
    t->font = this->font;
    SetAlign(t, this->align);
    t->advance = spacing;
    this->sprites.push_back(t);
}

void TextRow::Layout() {
    float gap;
    float width = 0.0f;
    float x = this->x;
    std::vector<TextManager *>::iterator it;
    if (this->font == 0) {
        gap = 16.0f;
    } else {
        gap = 24.0f;
    }
    this->dirty = 0;
    for (it = this->sprites.begin(); it != this->sprites.end(); it++) {
        (*it)->font = this->font;
        SetAlign(*it, 2);
        (*it)->ApplyAlign();
        width += (*it)->cursorX;
    }
    if (this->align == 1) {
        x -= 0.5f * width;
    } else if (this->align == 2) {
        x -= width;
    }
    for (it = this->sprites.begin(); it != this->sprites.end(); it++) {
        SetAlign(*it, 0);
        SetPos(*it, x, this->y);
        x += Advance(*it, gap);
        (*it)->ApplyAlign();
    }
}

static inline unsigned int PackColorB(unsigned char r, unsigned char g, unsigned char b, unsigned char a) {
    return ((r & 0xFF) << 24) | ((g & 0xFF) << 16) | ((b & 0xFF) << 8) | (a & 0xFF);
}

void TextRow::SetAlpha(unsigned char alpha) {
    TextManager *sprite;
    this->alpha = alpha;
    for (std::vector<TextManager *>::iterator it = this->sprites.begin(); it != this->sprites.end(); it++) {
        unsigned char a;
        unsigned int color;
        sprite = *it;
        a = this->alpha;
        color = sprite->color;
        sprite->color = PackColorB(color >> 24, color >> 16, color >> 8, a);
    }
}
