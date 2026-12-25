#ifndef GAME_DRAWEFFECTSMOKEFX_H
#define GAME_DRAWEFFECTSMOKEFX_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct DrawEffect;
struct Vec;

#ifdef __cplusplus
extern "C" {
#endif

void DrawEffect_KartWheel_TripleChildSpawn(struct DrawEffect *);
void DrawEffect_KartWheel_TripleChildUpdate(struct DrawEffect *child, struct Vec *pos, float scale, float alpha);

#ifdef __cplusplus
}
#endif

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

void EffectVfx82_FieldItemDropPuff_Tick(struct DrawEffect *);

#ifdef __cplusplus
}
#endif

#endif /* GAME_DRAWEFFECTSMOKEFX_H */
