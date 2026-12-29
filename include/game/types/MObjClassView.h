#ifndef GAME_TYPES_MOBJCLASSVIEW_H
#define GAME_TYPES_MOBJCLASSVIEW_H

#include "game/types/MObjView.h"

/* Merged from 4 per-TU views by tools/struct_merge.py: members are
 * the ones some TU accesses; the size is the largest any view declared. */
typedef struct MObjClassView MObjClassView;
struct MObjClassView {
    /* 0x000 */ void (*info_init)(void);
    /* 0x004 */ unsigned char base[0x3C];
    /* 0x040 */ int (*load) (MObjView *mobj, void *desc);
    /* 0x044 */ void *(*setupTev) (MObjView *mobj, void *tobjTop, void **list);  /* make_texp in HSD_MObjInfo */
    /* 0x048 */ unsigned char tail[0xC];
};

#endif /* GAME_TYPES_MOBJCLASSVIEW_H */
