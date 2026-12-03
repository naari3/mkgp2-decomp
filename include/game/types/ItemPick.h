#ifndef GAME_TYPES_ITEMPICK_H
#define GAME_TYPES_ITEMPICK_H

struct KartDriver;

/* Merged from 3 per-TU views by tools/struct_merge.py: members are
 * the ones some TU accesses; the size is the largest any view declared. */
typedef struct ItemPick ItemPick;
struct ItemPick {
    /* 0x000 */ struct KartDriver *kart;
    /* 0x004 */ float scale;
    /* 0x008 */ int index;
};

#endif /* GAME_TYPES_ITEMPICK_H */
