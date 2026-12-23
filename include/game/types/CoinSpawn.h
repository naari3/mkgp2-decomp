#ifndef GAME_TYPES_COINSPAWN_H
#define GAME_TYPES_COINSPAWN_H

/* One coin placement of a coin table (CoinSystem_Init). */
typedef struct CoinSpawn {
    float x, y, z;
    unsigned int flags;
} CoinSpawn;

#endif /* GAME_TYPES_COINSPAWN_H */
