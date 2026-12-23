#ifndef GAME_ITEMTIMER_H
#define GAME_ITEMTIMER_H

/* Count a per-item frame timer down to 0. Item ticks end by ticking their
 * work struct's timers through this.
 * Kept out of types/ItemObject.h: every inline in a widely included header
 * shifts the @N extab names of the TUs that include it (tools/extab_renumber.py). */
static inline void ItemObject_TickTimer(unsigned int *t)
{
    if (*t != 0) {
        (*t)--;
    }
}

#endif /* GAME_ITEMTIMER_H */
