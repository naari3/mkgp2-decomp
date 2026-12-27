#ifndef GAME_LAPDISPCONTROLS_H
#define GAME_LAPDISPCONTROLS_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct clLapDisp;

#ifdef __cplusplus
extern "C" {
#endif

clLapDisp *clLapDisp_Create(int mode, int layer);

#ifdef __cplusplus
}
#endif

#endif /* GAME_LAPDISPCONTROLS_H */
