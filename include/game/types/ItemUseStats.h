#ifndef GAME_TYPES_ITEMUSESTATS_H
#define GAME_TYPES_ITEMUSESTATS_H

/* A kart's item-use counters (KartDriver::itemStats, 0x1C bytes; the
 * methods end game/KartItem.cpp): how many items of each group of
 * ItemCategory it has used, and the item it is about to use. The kart
 * creates it in KartItem.cpp; the mirror item display (clMrrItem) pops when
 * one of the counts goes up. */
#include "game/GameIds.h"

struct KartDriver;

typedef struct ItemUseStats {
    struct KartDriver *owner;
    int selfUse; /* ITEMCAT_POWERUP, _FOOD, _KART_GEAR, _BURST, _DASH */
    int hammer;  /* ITEMCAT_HAMMER */
    int thrown;  /* ITEMCAT_THROW, _PIE (and the unused 8) */
    int dropped; /* ITEMCAT_DROP, _CANNON */
    unsigned char used;
    unsigned char equipped;
    unsigned char pad_16[2];
    int itemId;
    /* hammer is left as allocated */
    ItemUseStats(KartDriver *p) { owner=p; selfUse=0; thrown=0; dropped=0; used=0; equipped=0; itemId=-1; }
    void Decrement(int category);
    void Increment(int category);
    int GetEquippedItemId();
    int GetUsedItemId();
    int GetCountHammer();
    int GetCountDropped();
    int GetCountSelfUse();
    int GetCountThrown();
    void DecrementForItem(int itemId);
    void RegisterUse();

    inline void DecrementCategory(int category)
    {
        switch (category) {
        case ITEMCAT_HAMMER:
            hammer--;
            break;
        case ITEMCAT_POWERUP:
        case ITEMCAT_FOOD:
        case ITEMCAT_KART_GEAR:
        case ITEMCAT_BURST:
        case ITEMCAT_DASH:
            selfUse--;
            break;
        case ITEMCAT_THROW:
        case ITEMCAT_PIE:
        case 8:
            thrown--;
            break;
        case ITEMCAT_DROP:
        case ITEMCAT_CANNON:
            dropped--;
            break;
        }
        if (selfUse < 0) {
            selfUse = 0;
        }
        if (hammer < 0) {
            hammer = 0;
        }
        if (thrown < 0) {
            thrown = 0;
        }
        if (dropped < 0) {
            dropped = 0;
        }
    }

    inline void IncrementCategory(int category)
    {
        switch (category) {
        case ITEMCAT_HAMMER:
            hammer++;
            break;
        case ITEMCAT_POWERUP:
        case ITEMCAT_FOOD:
        case ITEMCAT_KART_GEAR:
        case ITEMCAT_BURST:
        case ITEMCAT_DASH:
            selfUse++;
            break;
        case ITEMCAT_THROW:
        case ITEMCAT_PIE:
        case 8:
            thrown++;
            break;
        case ITEMCAT_DROP:
        case ITEMCAT_CANNON:
            dropped++;
            break;
        }
    }
} ItemUseStats;

#endif /* GAME_TYPES_ITEMUSESTATS_H */
