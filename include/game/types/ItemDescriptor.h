#ifndef GAME_TYPES_ITEMDESCRIPTOR_H
#define GAME_TYPES_ITEMDESCRIPTOR_H

/* One row of g_itemDescriptors (ItemAliasSprite.cpp), indexed by item
 * id: icon sprite, resource, tier and overlay icon. */
typedef struct ItemDescriptor ItemDescriptor;
struct ItemDescriptor {
    /* 0x000 */ unsigned int spriteId;   /* the item's icon sprite */
    /* 0x004 */ unsigned int resourceId;
    /* 0x008 */ unsigned int tier;
    /* 0x00C */ unsigned int overlayIcon;  /* overlay icon index (anim 0x1E1D + n), -1 = none */
};

#endif /* GAME_TYPES_ITEMDESCRIPTOR_H */
