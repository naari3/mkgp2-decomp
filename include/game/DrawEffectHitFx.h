#ifndef GAME_DRAWEFFECTHITFX_H
#define GAME_DRAWEFFECTHITFX_H

struct DrawEffect;

extern "C" {

/* Draws the effect at a position with a scale and an opacity. */
void Effect_GlowTrail_Update(DrawEffect *);
void Effect_SmokePiece_Update(DrawEffect *);
void Effect_HitSplash_Update(DrawEffect *);
void Effect_KartOrbitSpark_Update(DrawEffect *);
void Effect_SparkSprayCompound_Update(DrawEffect *);

}

#endif /* GAME_DRAWEFFECTHITFX_H */
