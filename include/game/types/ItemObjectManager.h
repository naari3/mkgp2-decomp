#ifndef GAME_TYPES_ITEMOBJECTMANAGER_H
#define GAME_TYPES_ITEMOBJECTMANAGER_H

#include "game/types/ItemObject.h"

struct clNormal3D;

/* Items alive at once: the slot table of g_itemObjectManager. */
enum { ITEM_OBJECT_SLOTS = 256 };

struct ItemObjectManager {
    ItemObject slots[ITEM_OBJECT_SLOTS];
    struct clNormal3D *shadowObj;
    int frame;

    void RenderImpl();
    void TickActiveItems();
    void TickItem(ItemObject *self);
    void PlaceCenter(ItemObject *self);
    void ReleaseAll();
    void DrawShadow(ItemObject *slot, float scale, float alpha, float fwd, float lat);
};

#endif /* GAME_TYPES_ITEMOBJECTMANAGER_H */
