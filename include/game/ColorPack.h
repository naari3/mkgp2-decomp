#ifndef GAME_COLORPACK_H
#define GAME_COLORPACK_H

/* An RGBA colour packed into one word, red in the top byte, as the text
 * and sprite colour arguments take it. */
static inline unsigned int Color_PackRGBA(int r, int g, int b, int a)
{
    return ((r & 0xFF) << 24) | ((g & 0xFF) << 16) | ((b & 0xFF) << 8) | (a & 0xFF);
}

#endif /* GAME_COLORPACK_H */
