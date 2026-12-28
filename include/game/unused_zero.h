#ifndef GAME_UNUSED_ZERO_H
#define GAME_UNUSED_ZERO_H

/* Three zero floats that about 25 units carry in .rodata, most of them right
 * behind their copy of sSpeedCurves (game/speed_curves.h). No code reads them.
 * ASSUMED: a static const of a shared header, like the table; which header it
 * was and its name are lost. Include it where the unit has it. */
static const float sUnusedZero[3] = { 0.0f, 0.0f, 0.0f };

#endif /* GAME_UNUSED_ZERO_H */
