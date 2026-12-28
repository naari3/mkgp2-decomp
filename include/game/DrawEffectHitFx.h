#ifndef GAME_DRAWEFFECTHITFX_H
#define GAME_DRAWEFFECTHITFX_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct DrawEffect;
struct Vec;

#ifdef __cplusplus
extern "C" {
#endif

/* Draws the effect at a position with a scale and an opacity. */
void DrawEffect_ApplyScaleAndIntensity(struct DrawEffect *effect, Vec position, float scale, float intensity);
void Effect_Cluster16_Update(struct DrawEffect *);
void Effect_ExplosionPiece_Update(struct DrawEffect *);
void Effect_HitFlash_Update(struct DrawEffect *);
void Effect_KartOrbitSpark_Update(struct DrawEffect *);
void Effect_SparkSprayCompound_Update(struct DrawEffect *);
void Effect_SparkSpray_PlaceChildren(struct DrawEffect *effect, Vec position, float scale, float alpha);

void VfxEffect_InitVariantAndResetPos(struct DrawEffect *self, unsigned char variant, float x, float y, float z); /* DrawEffectHitFx.c takes the variant as unsigned char; this unit passes an int */
#ifdef __cplusplus
}
#endif

#endif /* GAME_DRAWEFFECTHITFX_H */
