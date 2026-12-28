#ifndef GAME_CLRECDISP_H
#define GAME_CLRECDISP_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

class clRecDisp;

extern "C" {

clRecDisp *clRecDisp_Create(int mode, int layer);

}

#endif /* GAME_CLRECDISP_H */
