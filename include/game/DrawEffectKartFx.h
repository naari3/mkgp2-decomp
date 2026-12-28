#ifndef GAME_DRAWEFFECTKARTFX_H
#define GAME_DRAWEFFECTKARTFX_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

void DrawEffect_ReleaseCallbackResources(DrawEffect *self);
void DrawEffect_SetAverageTireStrength(DrawEffect *self, float left, float right);
struct DrawEffect;
void DrawEffect_SetDrawSpecialEffect(struct DrawEffect *self, unsigned char value);
void DrawEffect_SetPendingTireStrength(DrawEffect *self, float value);
void DrawEffect_SetTerrainTypes(struct DrawEffect *self, signed char left, signed char right);
void DrawEffect_SetWarpTransit(struct DrawEffect *self, unsigned char value);
void KartFx_MasterTick(DrawEffect *self);

struct DrawEffect *DrawEffect_SetTarget(struct DrawEffect *self, int value); /* +0xCC: the owning driver */
#ifdef __cplusplus
}
#endif

#endif /* GAME_DRAWEFFECTKARTFX_H */
