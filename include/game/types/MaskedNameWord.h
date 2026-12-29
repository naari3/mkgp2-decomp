#ifndef GAME_TYPES_MASKEDNAMEWORD_H
#define GAME_TYPES_MASKEDNAMEWORD_H

/* First and last letter of a banned word whose other letters somebody may
 * hide with signs (the card name filter, clGame.cpp). */
typedef struct MaskedNameWord MaskedNameWord;
struct MaskedNameWord {
    /* 0x000 */ const char *first;
    /* 0x004 */ const char *last;
};

#endif /* GAME_TYPES_MASKEDNAMEWORD_H */
