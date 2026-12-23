#ifndef GAME_DRAWEFFECTHITFX_H
#define GAME_DRAWEFFECTHITFX_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct DrawEffect;
struct Vec;

#ifdef __cplusplus
extern "C" {
#endif

void Effect_Cluster16_Update(unsigned char *self);
void Effect_ExplosionPiece_Update(void);
void Effect_HitFlash_Update(void);
void Effect_KartOrbitSpark_Update(unsigned char *self);
void Effect_SparkSprayCompound_Update(struct DrawEffect *effect);
void Effect_SparkSpray_PlaceChildren(unsigned char *, struct Vec *, float, float);

#ifdef __cplusplus
}
#endif

#endif /* GAME_DRAWEFFECTHITFX_H */
