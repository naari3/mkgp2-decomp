#ifndef GAME_ITEMSELECT_H
#define GAME_ITEMSELECT_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct ItemSelect;

#ifdef __cplusplus
extern "C" {
#endif

void ItemBox_ProcessPickup(void *sel, void *car, int a, unsigned int held, int b, float steer);
void ItemSelect_AddSlotItem(struct ItemSelect *sel, int item, int flag);
void ItemSelect_DrawUIHelperIfActive(void *sel);
int ItemSelect_GetSlotItemId(struct ItemSelect *sel, int slot);
void ItemSelect_Reset(void *sel, int flag);
int ItemSelect_StartRouletteSpin(void *, void *, int, int);

#ifdef __cplusplus
}
#endif

#endif /* GAME_ITEMSELECT_H */
