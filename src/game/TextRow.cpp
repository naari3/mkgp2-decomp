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
static inline void SetText(TextManager *t, const char *s) {
    TexMgr_SetTexture((TextManager *)t, s);
}

static inline void SetPos(TextManager *t, float x, float y) {
    TexMgr_SetPos((TextManager *)t, x, y);
}

static inline void SetAlign(TextManager *t, int mode) {
    TexMgr_SetAlign((TextManager *)t, mode);
}

static inline unsigned int PackColor(int r, int g, int b, int a) {
    return ((r & 0xFF) << 24) | ((g & 0xFF) << 16) | ((b & 0xFF) << 8) | (a & 0xFF);
}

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
inline TextManager::~TextManager() {}

TextRow::~TextRow() {
    for (std::vector<TextManager *>::iterator it = sprites.begin(); it != sprites.end(); it++) {
        delete *it;
    }
}



extern "C" void TextRow_Draw(TextRow *row) {
    void *list = TextRenderer_GetInstance();
    for (std::vector<TextManager *>::iterator it = row->sprites.begin(); it != row->sprites.end(); it++) {
        TextRenderer_Draw(list, *it, row->layer);
    }
}

extern "C" void TextRow_AddText(TextRow *row, const char *text, unsigned char r, unsigned char g, unsigned char b, float spacing) {
    row->dirty = 1;
    TextManager *t = new TextManager;
    SetText(t, text);
    t->color = PackColor(r, g, b, row->alpha);
    SetPos(t, row->x, row->y);
    TexMgr_SetScale(t, row->sx, row->sy);
    t->font = row->font;
    SetAlign(t, row->align);
    t->advance = spacing;
    row->sprites.push_back(t);
}

extern "C" void TextRow_Layout(TextRow *row) {
    float gap;
    float width = 0.0f;
    float x = row->x;
    std::vector<TextManager *>::iterator it;
    if (row->font == 0) {
        gap = 16.0f;
    } else {
        gap = 24.0f;
    }
    row->dirty = 0;
    for (it = row->sprites.begin(); it != row->sprites.end(); it++) {
        (*it)->font = row->font;
        SetAlign(*it, 2);
        TexMgr_ApplyAlign(*it);
        width += (*it)->cursorX;
    }
    if (row->align == 1) {
        x -= 0.5f * width;
    } else if (row->align == 2) {
        x -= width;
    }
    for (it = row->sprites.begin(); it != row->sprites.end(); it++) {
        SetAlign(*it, 0);
        SetPos(*it, x, row->y);
        x += Advance(*it, gap);
        TexMgr_ApplyAlign(*it);
    }
}

static inline unsigned int PackColorB(unsigned char r, unsigned char g, unsigned char b, unsigned char a) {
    return ((r & 0xFF) << 24) | ((g & 0xFF) << 16) | ((b & 0xFF) << 8) | (a & 0xFF);
}

extern "C" void TextRow_SetAlpha(TextRow *row, unsigned char alpha) {
    TextManager *sprite;
    row->alpha = alpha;
    for (std::vector<TextManager *>::iterator it = row->sprites.begin(); it != row->sprites.end(); it++) {
        unsigned char a;
        unsigned int color;
        sprite = *it;
        a = row->alpha;
        color = sprite->color;
        sprite->color = PackColorB(color >> 24, color >> 16, color >> 8, a);
    }
}
