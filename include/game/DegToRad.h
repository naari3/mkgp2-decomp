#ifndef GAME_DEGTORAD_H
#define GAME_DEGTORAD_H

/* Degrees to radians, with the game's single-precision pi / 180. */
static inline float DegToRad(float deg)
{
    return deg * 0.017453292f;
}

#endif /* GAME_DEGTORAD_H */
