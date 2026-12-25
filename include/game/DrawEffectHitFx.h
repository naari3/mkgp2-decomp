#ifndef GAME_DRAWEFFECTHITFX_H
#define GAME_DRAWEFFECTHITFX_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct DrawEffect;
struct Vec;

#ifdef __cplusplus
extern "C" {
#endif

void Effect_Cluster16_Update(struct DrawEffect *);
void Effect_ExplosionPiece_Update(struct DrawEffect *);
void Effect_HitFlash_Update(struct DrawEffect *);
void Effect_KartOrbitSpark_Update(struct DrawEffect *);
void Effect_SparkSprayCompound_Update(struct DrawEffect *);
void Effect_SparkSpray_PlaceChildren(struct DrawEffect *effect, const struct Vec *position, float scale, float alpha);

#ifdef __cplusplus
}
#endif

#endif /* GAME_DRAWEFFECTHITFX_H */
