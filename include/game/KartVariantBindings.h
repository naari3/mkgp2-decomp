#ifndef GAME_KARTVARIANTBINDINGS_H
#define GAME_KARTVARIANTBINDINGS_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct KartDriver;

extern "C" {

int KartSlot_GetHitFaceVariant(struct KartDriver *kart);

}

#endif /* GAME_KARTVARIANTBINDINGS_H */
