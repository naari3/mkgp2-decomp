#ifndef GAME_TYPES_SELSLOT_H
#define GAME_TYPES_SELSLOT_H

/* No code uses it; clCSPartsWindowArrow.cpp and clCSPartsYNWindow.cpp only
 * include it. */
typedef struct SelSlot {
    char pad0[0x24];
    float t;
} SelSlot;

#endif /* GAME_TYPES_SELSLOT_H */
