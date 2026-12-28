#ifndef GAME_DRAWEFFECTCALLBACKS_H
#define GAME_DRAWEFFECTCALLBACKS_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct Vec;

#ifdef __cplusplus
extern "C" {
#endif

void DrawEffect_ItemHitBurst_Spawn(Vec pos, Vec vel, signed char strength);
void DrawEffect_ItemHitFx_Spawn(Vec at, struct ItemObject *owner);
void DrawEffect_ItemHitOriented_Spawn(Vec pos, Vec vel, signed char strength);

#ifdef __cplusplus
}
#endif

#endif /* GAME_DRAWEFFECTCALLBACKS_H */
