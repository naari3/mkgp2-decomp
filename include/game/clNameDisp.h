#ifndef GAME_CLNAMEDISP_H
#define GAME_CLNAMEDISP_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

class clNameDisp;
class clNoDisp;

#ifdef __cplusplus
extern "C" {
#endif

clNameDisp *clNameDisp_Create(int layer);
clNoDisp *clNoDisp_Create(int layer);

#ifdef __cplusplus
}
#endif

#endif /* GAME_CLNAMEDISP_H */
