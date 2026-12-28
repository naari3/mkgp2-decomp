#ifndef GAME_TYPES_CHARENTRY_H
#define GAME_TYPES_CHARENTRY_H

typedef struct CharEntry {
    unsigned short card;
    unsigned short code;
    int normalResource;  /* glyph sprite for font 0 (tpl2_sysFONT_16) */
    int largeResource;   /* glyph sprite for font 1 (tpl2_sysFONT_24) */
    int font64Resource;  /* glyph sprite of the 64-pixel font (tpl2_sysFONT_64), name entry */
} CharEntry;

#endif /* GAME_TYPES_CHARENTRY_H */
