#ifndef GAME_TYPES_ITEMALIASENTRY_H
#define GAME_TYPES_ITEMALIASENTRY_H

/* One row of g_itemAliasTable: an item, the id it hits a kart as (the item
 * itself or its _HIT id), and its alias id (159 and up). */
typedef struct ItemAliasEntry {
    int source;
    int dest;
    int alias;
} ItemAliasEntry;

#endif /* GAME_TYPES_ITEMALIASENTRY_H */
