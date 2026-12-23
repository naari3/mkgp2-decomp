#ifndef GAME_KARTTIREFX_H
#define GAME_KARTTIREFX_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

void KartTireFX_ApplyAndRender(void *fx);
void KartTireFX_Dtor(void *fx, int flags);
void KartTireFX_SetVisibleAll4Wheels(void *tireFX, int value);

#ifdef __cplusplus
}
#endif

#endif /* GAME_KARTTIREFX_H */
