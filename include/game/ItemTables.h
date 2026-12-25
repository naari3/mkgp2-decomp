#ifndef GAME_ITEMTABLES_H
#define GAME_ITEMTABLES_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

void *ItemRes_LookupByKey_Thunk(int key);
int ItemUnlock_Get(int, int);
int Item_GetIconSprite(int item, int outAliasByte);
const char *Item_GetLocalizedAsset(int, int);
const char *Item_GetLocalizedName(int);
const char *Item_GetLocalizedVariantText(int item, int line);
int Item_GetOverlayIcon(int);
int Item_GetResourceId(int item);
int Item_GetTier(int);

#ifdef __cplusplus
}
#endif

#endif /* GAME_ITEMTABLES_H */
