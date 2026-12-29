#ifndef GAME_SWAP_H
#define GAME_SWAP_H

/* Exchanges two numbers. */
static inline void Swap(float &a, float &b)
{
    float t = a;
    a = b;
    b = t;
}

#endif /* GAME_SWAP_H */
