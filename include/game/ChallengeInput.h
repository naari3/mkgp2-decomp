#ifndef GAME_CHALLENGEINPUT_H
#define GAME_CHALLENGEINPUT_H

/* The challenge games' test for a player who is not driving: neither the
 * accelerator nor the brake pressed past a tenth. */
static inline bool Input_IsIdle(float accel, float brake)
{
    return accel < 0.1f && brake < 0.1f;
}

#endif /* GAME_CHALLENGEINPUT_H */
