#ifndef GAME_ITEMALIASINLINE_H
#define GAME_ITEMALIASINLINE_H

/* Looking an item id up in the alias table (g_itemAliasTable, 155 rows).
 * In its own header so that only its users carry the inline. */

#include "game/types/ItemAliasEntry.h"

extern ItemAliasEntry g_itemAliasTable[];

/* The source item of alias `id`, with *found (when given) set to whether
 * `id` is an alias; `id` itself when it is not. */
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

#endif /* GAME_ITEMALIASINLINE_H */
