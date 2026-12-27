#ifndef GAME_CLMRRDISP2_H
#define GAME_CLMRRDISP2_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

class clMrrDisp2;

#ifdef __cplusplus
extern "C" {
#endif

clMrrDisp2 *clMrrDisp2_Create(int layer);
void clMrrDisp2_Load(void);

#ifdef __cplusplus
}
#endif

#endif /* GAME_CLMRRDISP2_H */
