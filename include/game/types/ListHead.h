#ifndef GAME_TYPES_LISTHEAD_H
#define GAME_TYPES_LISTHEAD_H

struct LNode;

/* An MSL std::list as clCSSceneAttract sees it: the element count, then the
 * sentinel node {last, first}; end() is (LNode *)&last. No code uses it
 * now; clCSSceneAttract.cpp only includes it. */
typedef struct ListHead ListHead;
struct ListHead {
    /* 0x000 */ int count;
    /* 0x004 */ struct LNode *last;
    /* 0x008 */ struct LNode *first;
};

#endif /* GAME_TYPES_LISTHEAD_H */
