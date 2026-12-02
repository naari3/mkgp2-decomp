/* ItemObject_SpawnWithAlias (0x800D7D08): allocates an item object for an
 * item id, resolving alias ids to their source item first. Id 0x10E (or
 * 0x45 spawned with arg 0x10E) is forced to the plain 0x45 item. */

#include "game/ItemObjectPool.h"
#include "game/types/ItemAliasEntry.h"
#include "game/types/ItemClassRow.h"

extern ItemAliasEntry g_itemAliasTable[155];
extern ItemClassRow g_itemClassTable[];

static inline ItemObject *ItemObject_Create(void (*tick)(ItemObject *))
{
    return ItemPool_SetTick(ItemPool_Alloc(), tick);
}

static inline int ItemAlias_FindSource(int id, signed char *found)
{
    int i;

    for (i = 0; i < 155; i++) {
        if (id == g_itemAliasTable[i].flags) {
            if (found) {
                *found = 1;
            }
            return g_itemAliasTable[i].source;
        }
    }
    if (found) {
        *found = 0;
    }
    return id;
}

static inline ItemObject *ItemObject_CreateSpecial(int id, int arg)
{
    ItemObject *obj = 0;

    if (id == 0x10E || (id == 0x45 && arg == 0x10E)) {
        obj = ItemObject_Create(g_itemClassTable[0x45].tick);
        obj->kind = 0x45;
        obj->common.aliased = 1;
    }
    return obj;
}

static inline ItemObject *ItemObject_CreateAliased(int id, int arg)
{
    ItemObject *obj;
    signed char found;

    found = 0;
    id = ItemAlias_FindSource(id, &found);
    obj = ItemObject_Create(g_itemClassTable[id].tick);
    if (obj) {
        obj->released = 0;
        obj->kind = id;
        if (arg != 0 && arg != 0xFF) {
            obj->common.aliased = 1;
        } else {
            obj->common.aliased = found;
        }
        obj->common.aliasKind = arg;
    }
    return obj;
}

ItemObject *ItemObject_SpawnWithAlias(int id, int arg)
{
    ItemObject *obj = ItemObject_CreateSpecial(id, arg);
    if (obj) {
        return obj;
    }
    return ItemObject_CreateAliased(id, arg);
}
