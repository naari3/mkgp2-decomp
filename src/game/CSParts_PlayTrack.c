/* ---- CSParts_PlayTrack1.c ---- */
/* The yes/no window's arrow (clCSPartsYNWindow): its animation at 0x18. */
#include "game/types/CSPartsArrow.h"

extern void CSAnim_PlayTrack(int, int);

void CSParts_PlayTrack1(CSPartsArrow *self) {
    CSAnim_PlayTrack(self->anim, 1);
}

/* ---- CSParts_PlayTrack0.c ---- */
/* The yes/no window's arrow (clCSPartsYNWindow): its animation at 0x18. */
#include "game/types/CSPartsArrow.h"

extern void CSAnim_PlayTrack(int, int);

void CSParts_PlayTrack0(CSPartsArrow *self) {
    CSAnim_PlayTrack(self->anim, 0);
}
