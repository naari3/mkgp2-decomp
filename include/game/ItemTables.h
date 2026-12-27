#ifndef GAME_ITEMTABLES_H
#define GAME_ITEMTABLES_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

char *ItemRes_LookupByKey_Thunk(int key);
int ItemUnlock_Get(int, int);
int Item_GetIconSprite(int itemDestId, unsigned char *outAliasByte);
const char *Item_GetShortDescription(int, int);
const char *Item_GetLocalizedName(int);
const char *Item_GetDescription(int item, int line);
unsigned int Item_GetOverlayIcon(unsigned int itemDestId);
int Item_GetResourceId(int itemDestId);
int Item_GetTier(int);

#ifdef __cplusplus
}
#endif

#endif /* GAME_ITEMTABLES_H */
