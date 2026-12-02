#pragma cplusplus on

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

static inline unsigned char DebrisBurst_Update(DebrisBurst *set)
{
    unsigned char alive;
    int count;
    int i;

    if (set->active == 0) {
        return 0;
    }
    count = 0;
    for (i = 0; i < 15; i++) {
        BoxParticle &particle = set->particles[i];
        particle.age -= (1.0f / 60.0f);
        if (particle.age < 0.0f) {
            alive = 0;
        } else {
            particle.acceleration -= 0.11f;
            if (particle.acceleration < -0.75f) {
                particle.acceleration = -0.75f;
            }
            alive = 1;
            particle.vy += particle.acceleration;
            particle.x += particle.vx;
            particle.y += particle.vy;
            particle.z += particle.vz;
            particle.vx *= 0.999f;
            particle.vy *= 0.999f;
            particle.vz *= 0.999f;
            particle.rotation += 0.10471976f;
            particle.spin += 0.10471976f;
        }
        if (alive == 1) {
            count++;
        }
    }
    if (count <= 0) {
        set->active = 0;
        return 0;
    }
    return 1;
}

int clItemBox::Debris()
{
    int finished = DebrisBurst_Update(debris) ? 0 : 1;
    return 2 + finished;
}
