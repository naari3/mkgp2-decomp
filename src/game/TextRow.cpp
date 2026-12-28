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
#include "game/ColorPack.h"

/* FlowScene.h declares these on TextManager; same object. */
inline void TextManager::SetText(const char *s) { SetTexture(s); }


static inline void SetAlign(TextManager *t, int mode) { t->SetAlign(mode); }

inline float TextManager::Advance(float gap) {
    float delta = gap - cursorX;
    return delta + advance;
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
    t->SetText(text);
    t->color = Color_PackRGBA(r, g, b, this->alpha);
    t->SetPos(this->x, this->y);
    t->SetScale(this->sx, this->sy);
    t->font = this->font;
    SetAlign(t, this->align);
    t->advance = spacing;
    this->sprites.push_back(t);
}

/* Lays the pieces out side by side from (x, y), left, centred (align 1) or
 * right (align 2) as a whole; pieces are spaced by Advance(16 or 24 by font). */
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
        (*it)->SetPos(x, this->y);
        x += (*it)->Advance(gap);
        (*it)->ApplyAlign();
    }
}

static inline unsigned int PackColorB(unsigned char r, unsigned char g, unsigned char b, unsigned char a) {
    return Color_PackRGBA(r, g, b, a);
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
