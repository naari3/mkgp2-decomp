#ifndef GAME_CLAMP_H
#define GAME_CLAMP_H

/* Saturate_Double, Saturate_Int, Clamp_Int (0x80038778..0x800387D8): defined
 * in a header in the original. StrPcbDevice.cpp is built with -sym on, so they
 * go to this header's .text after that file's functions; the whole game
 * calls these copies. No exception table entries. The file includes this
 * header after its own functions, so automatic inlining has not seen them
 * there and the callers keep their calls. */
#pragma push
#pragma exceptions off

float Saturate_Double(float v, float lo, float hi) {
    if (v > hi) return hi;
    if (v < lo) return lo;
    return v;
}

int Saturate_Int(int v, int lo, int hi) {
    if (v > hi) return hi;
    if (v < lo) return lo;
    return v;
}

int Clamp_Int(int v, int lo, int hi) {
    if (v > hi) return hi;
    if (v < lo) return lo;
    return v;
}

#pragma pop

#endif /* GAME_CLAMP_H */
