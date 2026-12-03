#ifndef GAME_TYPES_CARDPACKEDWORDS_H
#define GAME_TYPES_CARDPACKEDWORDS_H

/* Six unaligned words of the card image, starting at offset 0x1BA. */
struct CardPackedWords {
    unsigned int word1BA, word1BE, word1C2, word1C6, word1CA, word1CE;
};

#endif /* GAME_TYPES_CARDPACKEDWORDS_H */
