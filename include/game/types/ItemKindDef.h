#ifndef GAME_TYPES_ITEMKINDDEF_H
#define GAME_TYPES_ITEMKINDDEF_H

/* One row of the item hit kind table (stride 0x18): the kind id, then five
 * values nothing reads by name yet. Defined in Item.c, searched by
 * the registry at the head of that file. */
typedef struct ItemKindDef {
    int kind;      /* 0x0 */
    int params[5]; /* 0x4 */
} ItemKindDef;

#ifdef __cplusplus
extern "C" {
#endif
extern const ItemKindDef g_itemHitKinds[24];
#ifdef __cplusplus
}
#endif

#endif /* GAME_TYPES_ITEMKINDDEF_H */
