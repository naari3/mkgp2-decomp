#ifndef GAME_TYPES_ITEMOBJECTMANAGER_H
#define GAME_TYPES_ITEMOBJECTMANAGER_H

#include "game/types/ItemObject.h"

struct clNormal3D;

struct ItemObjectManager {
    ItemObject slots[256];
    struct clNormal3D *shadowObj;
    int frame;

    void RenderImpl();
    void TickActiveItems();
};

#endif /* GAME_TYPES_ITEMOBJECTMANAGER_H */
