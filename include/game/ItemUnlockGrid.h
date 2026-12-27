#ifndef GAME_ITEMUNLOCKGRID_H
#define GAME_ITEMUNLOCKGRID_H

/* The C functions of ItemAliasSprite.cpp: the item unlock grid and the item
 * resource paths. Apart from ItemAliasSprite.h, which is C++ only (it pulls
 * FlowScene.h and <memory>), so that C units and units built without the
 * MSL C++ headers can call them. */

#ifdef __cplusplus
extern "C" {
#endif

int ItemUnlockGrid_FindRow(int id);   /* row of a player-resolved item ID; 0x24 has none */
int ItemUnlock_FindColumn(int id);
unsigned char ItemUnlock_Contains(int id); /* 1 when some grid cell holds the item */
const char *ItemRes_GetDatPathByKey(int key);
int Item_GetCategory(int idx); /* the item class's category, 0 outside 0..0x115 */

#ifdef __cplusplus
}
#endif

#endif
