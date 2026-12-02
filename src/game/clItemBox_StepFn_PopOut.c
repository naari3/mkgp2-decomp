#pragma cplusplus on

#include "game/types/clItemBox.h"

extern "C" double sin(double);

#pragma exceptions on
int clItemBox::PopOut()
{
    timer += 1.0f / 60.0f;
    /* The animation converts degrees to float radians before calling sin. */
    position.y = 3.0f * (float)sin((float)(0.017453292519943295 *
                                          (90.0f * timer))) + baseHeight;
    scale = timer;
    rotation += 0.0125f;
    if (timer >= 1.0f) {
        scale = 1.0f;
        return 1;
    }
    return 0;
}
#pragma exceptions reset
