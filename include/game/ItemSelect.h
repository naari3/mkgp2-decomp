#ifndef GAME_ITEMSELECT_H
#define GAME_ITEMSELECT_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct ItemSelect;

#ifdef __cplusplus
extern "C" {
#endif

void ItemBox_ProcessPickup(void *sel, void *car, int a, unsigned int held, int b, float steer);

void ItemSelect_DrawUIHelperIfActive(void *sel);




#ifdef __cplusplus
}
#endif

#endif /* GAME_ITEMSELECT_H */
