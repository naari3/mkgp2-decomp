#ifndef GAME_TYPES_SCENEDRAWNODE_H
#define GAME_TYPES_SCENEDRAWNODE_H

/* Merged from 2 per-TU views by tools/struct_merge.py: members are
 * the ones some TU accesses; the size is the largest any view declared. */
typedef struct SceneDrawNode SceneDrawNode;
struct SceneDrawNode {
    /* 0x000 */ struct SceneDrawNode *a;
    /* 0x004 */ struct SceneDrawNode *next;
    /* 0x008 */ unsigned short flags;
    /* 0x00A */ unsigned char pad_00A[0x2];
    /* 0x00C */ struct SceneDrawNode *prev;
    /* 0x010 */ struct SceneDrawNode *next_010;
};

#endif /* GAME_TYPES_SCENEDRAWNODE_H */
