#ifndef GAME_TYPES_ITEMUSESTATS_H
#define GAME_TYPES_ITEMUSESTATS_H

/* A kart's item-use counters (KartDriver::itemStats, 0x1C bytes; the
 * methods end game/KartItem.cpp; their names are guesses from the C names
 * they are linked under, ItemUseStats_*): how many shells, bananas and items
 * of the other categories it holds, and the item it is about to use. The
 * kart creates it in KartItem.cpp. */
struct KartDriver;

typedef struct ItemUseStats {
    struct KartDriver *owner;
    int shell;
    int banana;
    int cat5_6_8;
    int cat7_9;
    unsigned char used;
    unsigned char equipped;
    unsigned char pad_16[2];
    int itemId;
#ifdef __cplusplus
    /* banana is left as allocated */
    ItemUseStats(KartDriver *p) { owner=p; shell=0; cat5_6_8=0; cat7_9=0; used=0; equipped=0; itemId=-1; }
    void Decrement(int category);
    void Increment(int category);
    int GetEquippedItemId();
    int GetUsedItemId();
    int GetCountBanana();
    int GetCountCat7_9();
    int GetCountShell();
    int GetCountCat5_6_8();
    void DecrementForItem(int itemId);
    void RegisterUse();

    inline void DecrementCategory(int category)
    {
        switch (category) {
        case 1:
            banana--;
            break;
        case 2:
        case 3:
        case 4:
        case 10:
        case 11:
            shell--;
            break;
        case 5:
        case 6:
        case 8:
            cat5_6_8--;
            break;
        case 7:
        case 9:
            cat7_9--;
            break;
        }
        if (shell < 0) {
            shell = 0;
        }
        if (banana < 0) {
            banana = 0;
        }
        if (cat5_6_8 < 0) {
            cat5_6_8 = 0;
        }
        if (cat7_9 < 0) {
            cat7_9 = 0;
        }
    }

    inline void IncrementCategory(int category)
    {
        switch (category) {
        case 1:
            banana++;
            break;
        case 2:
        case 3:
        case 4:
        case 10:
        case 11:
            shell++;
            break;
        case 5:
        case 6:
        case 8:
            cat5_6_8++;
            break;
        case 7:
        case 9:
            cat7_9++;
            break;
        }
    }
#endif
} ItemUseStats;

#endif /* GAME_TYPES_ITEMUSESTATS_H */
