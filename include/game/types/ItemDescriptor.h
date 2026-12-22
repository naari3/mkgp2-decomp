#ifndef GAME_TYPES_ITEMDESCRIPTOR_H
#define GAME_TYPES_ITEMDESCRIPTOR_H

/* Merged from 4 per-TU views by tools/struct_merge.py: members are
 * the ones some TU accesses; the size is the largest any view declared. */
typedef struct ItemDescriptor ItemDescriptor;
struct ItemDescriptor {
    /* 0x000 */ unsigned int spriteId;   /* the item's icon sprite */
    /* 0x004 */ unsigned int resourceId;
    /* 0x008 */ unsigned int tier;
    /* 0x00C */ unsigned int overlayIcon;  /* overlay icon index (anim 0x1E1D + n), -1 = none */
};

#endif /* GAME_TYPES_ITEMDESCRIPTOR_H */
