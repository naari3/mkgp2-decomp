#ifndef GAME_TYPES_HSD_DOBJ_H
#define GAME_TYPES_HSD_DOBJ_H

struct HSD_MObj;
struct HSD_PObj;

/* sysdolphin's display object; members and offsets as in doldecomp/melee's
 * baselib/dobj.h (libs/melee). */
typedef struct HSD_DObj HSD_DObj;
struct HSD_DObj {
    /* 0x000 */ void *parent; /* HSD_Class: the class record */
    /* 0x004 */ struct HSD_DObj *next;
    /* 0x008 */ struct HSD_MObj *mobj;
    /* 0x00C */ struct HSD_PObj *pobj;
    /* 0x010 */ void *aobj; /* HSD_AObj */
    /* 0x014 */ unsigned int flags;
};

#endif /* GAME_TYPES_HSD_DOBJ_H */
