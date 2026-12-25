#ifndef GAME_DRAWEFFECTCALLBACKS_H
#define GAME_DRAWEFFECTCALLBACKS_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct Vec;

#ifdef __cplusplus
extern "C" {
#endif

#ifdef __MWERKS__
void DrawEffect_ItemHitBurst_Spawn(Vec pos, Vec vel, int kind);
#else
/* The definition takes the structs by address; see docs/notes/port_abi.md. */
void DrawEffect_ItemHitBurst_Spawn(Vec *pos, Vec *vel, signed char strength);
#endif
void DrawEffect_ItemHitOriented_Spawn(struct Vec *, struct Vec *, int);

#ifdef __cplusplus
}
#endif

#endif /* GAME_DRAWEFFECTCALLBACKS_H */
