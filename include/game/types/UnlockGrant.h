#ifndef GAME_TYPES_UNLOCKGRANT_H
#define GAME_TYPES_UNLOCKGRANT_H

/* One row of card2.cpp's kItemUnlockGrants: getting item id sets
 * PlayerData::unlockFlags[flagIdx] and extraFlags[extraIdx] (-1 for none).
 * card_unpack (PlayerDataCard.cpp) walks the same rows to rebuild the unlock
 * flags from the extra flags read off the card. */
typedef struct UnlockGrant {
    int id;
    int flagIdx;
    int extraIdx;
    int unused0; /* -1 in every row; nothing reads them */
    int unused1;
} UnlockGrant;

#endif /* GAME_TYPES_UNLOCKGRANT_H */
