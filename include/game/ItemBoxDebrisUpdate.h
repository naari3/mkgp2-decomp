#ifndef GAME_ITEMBOXDEBRISUPDATE_H
#define GAME_ITEMBOXDEBRISUPDATE_H

#include "game/DegToRad.h"
#include "game/types/DebrisBurst.h"

static inline unsigned char DebrisParticle_Tick(DebrisParticle *p)
{
    p->age -= (1.0f / 60.0f);
    if (p->age < 0.0f) {
        return 0;
    }
    p->acceleration -= 0.11f;
    if (p->acceleration < -0.75f) {
        p->acceleration = -0.75f;
    }
    p->vy += p->acceleration;
    p->x += p->vx;
    p->y += p->vy;
    p->z += p->vz;
    p->vx *= 0.999f;
    p->vy *= 0.999f;
    p->vz *= 0.999f;
    p->rotation += MTXDegToRad(6.0f);
    p->spin += MTXDegToRad(6.0f);
    return 1;
}

static inline unsigned char DebrisBurst_Tick(DebrisBurst *self)
{
    int alive;
    int i;

    if (self->active == 0) {
        return 0;
    }
    alive = 0;
    for (i = 0; i < DEBRIS_PIECES; i++) {
        if (DebrisParticle_Tick(&self->particles[i]) == 1) {
            alive++;
        }
    }
    if (alive <= 0) {
        self->active = 0;
        return 0;
    }
    return 1;
}

#endif /* GAME_ITEMBOXDEBRISUPDATE_H */
