#ifndef GAME_DRAWEFFECTSPRITEFX_H
#define GAME_DRAWEFFECTSPRITEFX_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

struct KartDriver;
struct ItemObject;
void EffectActor_BindKartTargetPair(struct ItemObject *o, struct KartDriver *kart, struct KartDriver *target);
void KartPair3ArmUpdate(struct ItemObject *self);

#ifdef __cplusplus
}
#endif

#endif /* GAME_DRAWEFFECTSPRITEFX_H */
