#ifndef GAME_TYPES_BITPACKENTRY_H
#define GAME_TYPES_BITPACKENTRY_H

/* One field of a bitpack schema (src/util/bitpack.c): the card layouts
 * g_cardFieldLayout, g_cardVersionBitFields and g_cardHeaderFields. */
typedef struct BitpackEntry BitpackEntry;
struct BitpackEntry {
    /* 0x000 */ const char *name;  /* looked up with strcmp */
    /* 0x004 */ int width;         /* bits per slot */
    /* 0x008 */ int slots;
    /* 0x00C */ int offset;        /* first bit; bitpack_init fills it */
};

#endif /* GAME_TYPES_BITPACKENTRY_H */
