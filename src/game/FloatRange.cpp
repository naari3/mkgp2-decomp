/* 0x80173F5C..0x80173FA4: clamping a float and wrapping it into a range.
 * A file of its own: HomingMarker.cpp, whose functions stand just in front,
 * calls ClampFloat instead of having it inline. */
#include "game/FloatRange.h"

float ClampFloat(float v, float lo, float hi) {
    if (v > hi) {
        return hi;
    }
    if (v < lo) {
        return lo;
    }
    return v;
}

float WrapFloat(float v, float lo, float hi) {
    float range = hi - lo;

    for (;;) {
        if (v > hi) {
            v -= range;
        } else if (v < lo) {
            v += range;
        } else {
            return v;
        }
    }
}
