#ifndef GAME_TYPES_KARTMODELFILES_H
#define GAME_TYPES_KARTMODELFILES_H

/* One row of the kart model table GetKartModelNameEntry returns: the
 * full, mid and low detail files ("cart_mario.dat", "cart_mario_mid.dat",
 * "cart_mario_low.dat"). KartDriver::InitFull loads the last two as its
 * lodMid/lodFar models. */
typedef struct KartModelFiles {
    const char *full;
    const char *mid;
    const char *low;
} KartModelFiles;

#endif /* GAME_TYPES_KARTMODELFILES_H */
