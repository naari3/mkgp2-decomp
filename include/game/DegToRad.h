#ifndef GAME_DEGTORAD_H
#define GAME_DEGTORAD_H

/* The game's pi has seven digits. Angles are written in degrees and converted
 * with it, so they differ in the last digits from the SDK's MTXDegToRad
 * (dolphin/mtx.h), which part of the files use. */
#define GAME_PI 3.141592f
#define DEG_TO_RAD(deg) ((deg) * (GAME_PI / 180.0f))

/* The kart and camera units calculate the angle in double precision. */
#define DEG_TO_RAD_D(deg) (3.14159265358979323846 / 180.0 * (deg))
#define RAD_TO_DEG_D(rad) (180.0 / 3.14159265358979323846 * (rad))

/* As in dolphin/mtx.h, for the files that do not include it. */
#define MTXDegToRad(d) (d * 0.01745329252f)
#define MTXRadToDeg(r) (r * 57.29577951f)

/* Degrees to radians, with the game's single-precision pi / 180. */
static inline float DegToRad(float deg)
{
    return deg * 0.017453292f;
}

#endif /* GAME_DEGTORAD_H */
