#ifndef GAME_DRAWEFFECTSPRITEFX_H
#define GAME_DRAWEFFECTSPRITEFX_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

struct KartDriver;
void EffectActor_BindKartTargetPair(void *o, struct KartDriver *a, struct KartDriver *b);
void KartPair3ArmUpdate(void);

#ifdef __cplusplus
}
#endif

#endif /* GAME_DRAWEFFECTSPRITEFX_H */
