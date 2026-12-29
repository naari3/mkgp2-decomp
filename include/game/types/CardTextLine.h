#ifndef GAME_TYPES_CARDTEXTLINE_H
#define GAME_TYPES_CARDTEXTLINE_H

/* One line of text on a boot check screen: position, format, font and colour. */
typedef struct CardTextLine CardTextLine;
struct CardTextLine {
    /* 0x000 */ float x;
    /* 0x004 */ float y;
    /* 0x008 */ const char *format;
    /* 0x00C */ int font;
    /* 0x010 */ int r;
    /* 0x014 */ int g;
    /* 0x018 */ int b;
    /* 0x01C */ int a;
};

#endif /* GAME_TYPES_CARDTEXTLINE_H */
