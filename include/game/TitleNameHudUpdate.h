#ifndef GAME_TITLENAMEHUDUPDATE_H
#define GAME_TITLENAMEHUDUPDATE_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct clTitleDisp2;

extern "C" {

clTitleDisp2 *clTitleDisp2_Create(int layer);
void clTitleDisp2_Load(void);

}

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


extern "C" {

void clTitleDisp2_Unload(void);

}

#endif /* GAME_TITLENAMEHUDUPDATE_H */
