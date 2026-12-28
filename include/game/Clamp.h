#ifndef GAME_CLAMP_H
#define GAME_CLAMP_H

/* Function templates: every file that uses one instantiates it at its own end,
 * after the functions that call it (so the calls are never expanded inline),
 * and the linker keeps the first copy, StrPcbDevice.cpp's
 * (0x80038778..0x800387D8). The copies stand in the reverse order of the
 * definitions here. */

extern "C++" { /* some files include ClSound.h inside extern "C" */

template <class T>
T Clamp(T v, T lo, T hi) {
    if (v > hi) return hi;
    if (v < lo) return lo;
    return v;
}

template <class T>
T Saturate(T v, T lo, T hi) {
    if (v > hi) return hi;
    if (v < lo) return lo;
    return v;
}

}

#endif /* GAME_CLAMP_H */
