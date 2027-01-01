#ifndef GAME_TYPES_ITEMUSESTATS_H
#define GAME_TYPES_ITEMUSESTATS_H

/* A kart's item-use counters (KartDriver::itemStats, 0x1C bytes; the
 * methods end game/KartItem.cpp): how many items of each group of
 * ItemCategory it has used, and the item it is about to use. The kart
 * creates it in KartItem.cpp; the mirror item display (clMrrItem) pops when
 * one of the counts goes up. */
#include "game/GameIds.h"

struct KartDriver;

struct ItemUseStats {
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
    ItemUseStats(KartDriver *kart) { owner=kart; selfUse=0; thrown=0; dropped=0; used=0; equipped=0; itemId=-1; }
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
    void Equip(int item);
    void Clear();
};

#endif /* GAME_TYPES_ITEMUSESTATS_H */
