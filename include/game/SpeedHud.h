#ifndef GAME_SPEEDHUD_H
#define GAME_SPEEDHUD_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct clTimDisp;

extern "C" {

clTimDisp *clTimDisp_Create(int layer);

}

#endif /* GAME_SPEEDHUD_H */
