#ifndef GAME_TYPES_TEXTROW_H
#define GAME_TYPES_TEXTROW_H

extern "C++" {
#include <vector>
}

/* Declare TextManager before including (each user already does). */

struct TextRow {
    std::vector<TextManager *> sprites;
    int layer;
    int align;
    int font;  /* copied to each TextManager::font */
    unsigned char alpha;
    float x;
    float y;
    float sx;
    float sy;
    unsigned char dirty;
    TextRow();
    ~TextRow();

    void Draw();
    void AddText(const char *text, unsigned char r, unsigned char g, unsigned char b, float spacing);
    void Layout();
    void SetAlpha(unsigned char alpha);
};

#endif /* GAME_TYPES_TEXTROW_H */
