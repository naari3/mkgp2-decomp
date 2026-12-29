#ifndef GAME_TYPES_SPRITENODE_H
#define GAME_TYPES_SPRITENODE_H

/* A link of SpriteHandle's lists: the handle's index and its neighbours. */
typedef struct SpriteNode SpriteNode;
struct SpriteNode {
    /* 0x000 */ int index;
    /* 0x004 */ struct SpriteNode *prev;
    /* 0x008 */ struct SpriteNode *next;
};

#endif /* GAME_TYPES_SPRITENODE_H */
