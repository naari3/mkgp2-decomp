#ifndef GAME_ITEMTABLES_H
#define GAME_ITEMTABLES_H

const char *ItemRes_GetModelPathByKey(int key);
int ItemUnlock_Get(int row, int column);
int Item_GetIconSprite(int itemDestId, unsigned char *outAliasByte = 0);
const char *Item_GetShortDescription(int id, int variant);
const char *Item_GetLocalizedName(int id);
const char *Item_GetDescription(int id, int variant);
unsigned int Item_GetOverlayIcon(unsigned int itemDestId);
int Item_GetResourceId(int itemDestId);
int Item_GetTier(int itemDestId);

#endif /* GAME_ITEMTABLES_H */
