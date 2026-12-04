#ifndef GAME_TYPES_ITEMUSESTATS_H
#define GAME_TYPES_ITEMUSESTATS_H

/* A kart's item-use counters (KartDriver::itemStats, 0x1C bytes; the
 * functions are in game/ItemUseStats.c): how many shells, bananas and items
 * of the other categories it holds, and the item it is about to use. The
 * kart creates it in KartItem.c. */
struct KartDriver;

typedef struct ItemUseStats {
    struct KartDriver *owner;
    int shell;
    int banana;
    int cat5_6_8;
    int cat7_9;
    unsigned char flag14;
    unsigned char flag15;
    unsigned char pad_16[2];
    int itemId;
#ifdef __cplusplus
    /* banana is left as allocated */
    ItemUseStats(KartDriver *p) { owner=p; shell=0; cat5_6_8=0; cat7_9=0; flag14=0; flag15=0; itemId=-1; }
#endif
} ItemUseStats;

#endif /* GAME_TYPES_ITEMUSESTATS_H */
