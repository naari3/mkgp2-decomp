#ifndef GAME_CLCOINDISP_H
#define GAME_CLCOINDISP_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

class clCoinDisp;

extern "C" {

clCoinDisp *clCoinDisp_Create(int layer);
void clCoinDisp_Load(void);

}

#endif /* GAME_CLCOINDISP_H */
