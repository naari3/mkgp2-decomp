#ifndef GAME_TYPES_TDRAWSLOT_H
#define GAME_TYPES_TDRAWSLOT_H

struct TDrawEntry;

/* One of the 32 transparent-draw slots (g_transparentDrawSlots,
 * SceneDrawList.cpp; TransparentDraw.cpp sorts them): the owner (-1 =
 * free), its rank in the sort, its distance, its state, and the entry it
 * draws. */
typedef struct TDrawSlot TDrawSlot;
struct TDrawSlot {
    /* 0x000 */ int owner;  /* also: id */
    /* 0x004 */ int rank;
    /* 0x008 */ float dist;
    /* 0x00C */ int state;  /* also: prio */
    /* 0x010 */ struct TDrawEntry *entry;
};

#endif /* GAME_TYPES_TDRAWSLOT_H */
