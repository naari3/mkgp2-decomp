#ifndef GAME_TYPES_MSGPOPUPSTATE_H
#define GAME_TYPES_MSGPOPUPSTATE_H

/* Merged from 1 per-TU views by tools/struct_merge.py: members are
 * the ones some TU accesses; the size is the largest any view declared.
 * The members are s32 (long), not int: the popup manager reads one into an
 * int, and copy propagation treats the two types differently. */
#include <dolphin/types.h>

typedef struct MsgPopupState MsgPopupState;
struct MsgPopupState {
    /* 0x000 */ s32 cur;
    /* 0x004 */ s32 pending;
};

#endif /* GAME_TYPES_MSGPOPUPSTATE_H */
