#ifndef GAME_TYPES_DOBJ_H
#define GAME_TYPES_DOBJ_H

struct PObj;

/* Merged from 2 per-TU views by tools/struct_merge.py: members are
 * the ones some TU accesses; the size is the largest any view declared. */
typedef struct DObj DObj;
struct DObj {
    /* 0x000 */ unsigned char pad_000[0x4];
    /* 0x004 */ struct DObj *next;
    /* 0x008 */ void *mobj;
    /* 0x00C */ struct PObj *pobj;  /* a VtxHandle in clSea's view */
};

#endif /* GAME_TYPES_DOBJ_H */
