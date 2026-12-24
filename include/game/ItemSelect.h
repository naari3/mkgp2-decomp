#ifndef GAME_ITEMSELECT_H
#define GAME_ITEMSELECT_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct ItemSelect;

#ifdef __cplusplus
extern "C" {
#endif

void ItemBox_ProcessPickup(struct ItemSelect *self, struct clCarObject *car, int unused, unsigned int buttons, int frame, float value);

void ItemSelect_DrawUIHelperIfActive(struct ItemSelect *self);




#ifdef __cplusplus
}
#endif

#endif /* GAME_ITEMSELECT_H */
