#ifndef GAME_TYPES_CHARENTRY_H
#define GAME_TYPES_CHARENTRY_H

typedef struct CharEntry {
    unsigned short card;
    unsigned short code;
    int normalResource;  /* glyph sprite for font 0 */
    int largeResource;   /* glyph sprite for font 1 */
    int altResource;
} CharEntry;

#endif /* GAME_TYPES_CHARENTRY_H */
