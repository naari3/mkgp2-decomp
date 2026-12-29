#ifndef GAME_DRAWEFFECTHITFX_H
#define GAME_DRAWEFFECTHITFX_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct DrawEffect;
struct Vec;

extern "C" {

/* Draws the effect at a position with a scale and an opacity. */
void Effect_GlowTrail_Update(DrawEffect *);
void Effect_SmokePiece_Update(DrawEffect *);
void Effect_HitSplash_Update(DrawEffect *);
void Effect_KartOrbitSpark_Update(DrawEffect *);
void Effect_SparkSprayCompound_Update(DrawEffect *);

}

#endif /* GAME_DRAWEFFECTHITFX_H */
