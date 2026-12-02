#pragma cplusplus on

#include "game/types/clItemBox.h"

extern "C" double sin(double);

#pragma exceptions on
int clItemBox::Bobbing()
{
    float wave;

    phase += 0.01f;
    wave = (float)sin((float)(0.017453292519943295 * (360.0f * phase)));
    position.y = 3.0f + baseHeight;
    position.y += 0.6f * (3.0f * wave);
    if (phase >= 1.0f) {
        phase -= 1.0f;
    }
    rotation += 1.0f / 60.0f;
    return 1;
}
#pragma exceptions reset
