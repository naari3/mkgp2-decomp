#ifndef GAME_TYPES_HSD_JOBJ_H
#define GAME_TYPES_HSD_JOBJ_H

#include "game/types/Quat.h"
#include "game/types/Vec3.h"

struct Vec3;
struct HSD_DObj;
struct HSD_AObj;
struct HSD_RObj;

/* Merged from 38 per-TU views by tools/struct_merge.py: members are
 * the ones some TU accesses; the size is the largest any view declared. */
typedef struct HSD_JObj HSD_JObj;

/* The class record every joint points at (HSD_JObjInfo); +0x50 is the
 * callback HSD_AObjInterpretAnim runs for each animated joint. */
typedef struct HSD_JObjInfo {
    /* 0x000 */ unsigned char pad_000[0x50];
    /* 0x050 */ void (*animate)(void);
} HSD_JObjInfo;

struct HSD_JObj {
    /* 0x000 */ HSD_JObjInfo *class_info;
    /* 0x004 */ unsigned char pad_004[0x4];
    /* 0x008 */ struct HSD_JObj *next;
    /* 0x00C */ struct HSD_JObj *parent;
    /* 0x010 */ struct HSD_JObj *child;
    /* 0x014 */ unsigned int flags;
    /* 0x018 */ struct HSD_DObj *dobj;
    /* 0x01C */ Quat rotate;
    /* 0x02C */ Vec3 scale;
    /* 0x038 */ Vec3 translate;
    /* 0x044 */ float mtx[3][4];
    /* 0x074 */ struct Vec3 *scl;
    /* 0x078 */ void *envelopemtx;
    /* 0x07C */ struct HSD_AObj *aobj;
    /* 0x080 */ struct HSD_RObj *robj;
    /* 0x084 */ void *desc;
};

#endif /* GAME_TYPES_HSD_JOBJ_H */
