#ifndef GAME_ITEMTABLES_H
#define GAME_ITEMTABLES_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

extern "C" {

char *ItemRes_GetModelPathByKey(int key);
int ItemUnlock_Get(int row, int column);
int Item_GetIconSprite(int itemDestId, unsigned char *outAliasByte = 0);
const char *Item_GetShortDescription(int item, int variant);
const char *Item_GetLocalizedName(int item);
const char *Item_GetDescription(int item, int line);
unsigned int Item_GetOverlayIcon(unsigned int itemDestId);
int Item_GetResourceId(int itemDestId);
int Item_GetTier(int itemDestId);

}

#endif /* GAME_ITEMTABLES_H */
