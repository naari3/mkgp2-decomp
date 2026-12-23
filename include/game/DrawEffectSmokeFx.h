#ifndef GAME_DRAWEFFECTSMOKEFX_H
#define GAME_DRAWEFFECTSMOKEFX_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct DrawEffect;
struct Vec;

#ifdef __cplusplus
extern "C" {
#endif

void DrawEffect_KartWheel_TripleChildSpawn(struct DrawEffect *self);
void DrawEffect_KartWheel_TripleChildUpdate(struct DrawEffect *child, struct Vec *pos, float scale, float alpha);

#ifdef __cplusplus
}
#endif

#endif /* GAME_DRAWEFFECTSMOKEFX_H */
