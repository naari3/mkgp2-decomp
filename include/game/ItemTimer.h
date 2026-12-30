#ifndef GAME_ITEMTIMER_H
#define GAME_ITEMTIMER_H

/* Counts a frame timer down to 0. The ticks of items and draw effects end by
 * ticking their work struct's timers through this.
 * Kept out of types/ItemObject.h: every inline in a widely included header
 * shifts the @N numbers of the TUs that include it, and their data keys
 * with them (tools/data_key_check.py --write). */
static inline void Timer_Tick(unsigned int *t)
{
    if (*t != 0) {
        (*t)--;
    }
}

/* Tick the four timers of a work struct (its `timers[4]`). */
static inline void Timers_Tick(unsigned int *timers)
{
    Timer_Tick(&timers[0]);
    Timer_Tick(&timers[1]);
    Timer_Tick(&timers[2]);
    Timer_Tick(&timers[3]);
}

/* Start a work struct's timers for a new step: `frames` until the item gives
 * up (timers[0]) and no wait before it is put back on the track (timers[1]). */
static inline void Timers_Start(unsigned int *timers, unsigned int frames)
{
    timers[0] = frames;
    timers[1] = 0;
}

#endif /* GAME_ITEMTIMER_H */
