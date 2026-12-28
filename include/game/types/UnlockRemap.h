#ifndef GAME_TYPES_UNLOCKREMAP_H
#define GAME_TYPES_UNLOCKREMAP_H

/* One row of card2.cpp's kItemUnlockRemap: once PlayerData::extraFlags[flagIdx]
 * is set (the gold items, extraFlags 0-2), the unlock slot that holds item
 * baseId gives resultId instead: the green shell, banana and tarai become
 * their gold forms. */
typedef struct UnlockRemap {
    int baseId;
    int flagIdx;
    int resultId;
} UnlockRemap;

#endif /* GAME_TYPES_UNLOCKREMAP_H */
