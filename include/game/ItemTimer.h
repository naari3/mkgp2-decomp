#ifndef GAME_ITEMTIMER_H
#define GAME_ITEMTIMER_H

/* Count a per-item frame timer down to 0. Item ticks end by ticking their
 * work struct's timers through this.
 * Kept out of types/ItemObject.h: every inline in a widely included header
 * shifts the @N numbers of the TUs that include it, and their data keys
 * with them (tools/data_key_check.py --write). */
static inline void ItemObject_TickTimer(unsigned int *t)
{
    if (*t != 0) {
        (*t)--;
    }
}

/* Tick the four timers of a work struct (its `timers[4]`). */
static inline void ItemObject_TickTimers(unsigned int *timers)
{
    ItemObject_TickTimer(&timers[0]);
    ItemObject_TickTimer(&timers[1]);
    ItemObject_TickTimer(&timers[2]);
    ItemObject_TickTimer(&timers[3]);
}

#endif /* GAME_ITEMTIMER_H */
