#pragma cplusplus on

#include "game/ItemBoxDebrisUpdate.h"
#include "game/types/clItemBox.h"

extern "C" const float lbl_806D29A8;

BoxParticle::BoxParticle() : age(lbl_806D29A8)
{
}

int clItemBox::Idle()
{
    timer += (1.0f / 180.0f);
    if (timer < 1.0f) {
        timer = 1.0f;
        return 3;
    }
    rotation = lbl_806D29A8;
    phase = lbl_806D29A8;
    timer = lbl_806D29A8;
    scale = lbl_806D29A8;
    state = 0;
    return 0;
}

int clItemBox::Debris()
{
    int finished = DebrisBurst_Tick(debris) ? 0 : 1;
    return 2 + finished;
}
