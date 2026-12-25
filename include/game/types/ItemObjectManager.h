#ifndef GAME_TYPES_ITEMOBJECTMANAGER_H
#define GAME_TYPES_ITEMOBJECTMANAGER_H

#include "game/types/ItemObject.h"

struct clNormal3D;

typedef struct ItemObjectManager {
    ItemObject slots[256];
    struct clNormal3D *shadowObj;
    int frame;

#ifdef __cplusplus
    void RenderImpl();
    void TickActiveItems();
#endif
} ItemObjectManager;

#endif /* GAME_TYPES_ITEMOBJECTMANAGER_H */
