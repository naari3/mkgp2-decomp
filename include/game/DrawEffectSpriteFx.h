#ifndef GAME_DRAWEFFECTSPRITEFX_H
#define GAME_DRAWEFFECTSPRITEFX_H

#include "game/types/DrawEffect.h"
#include "game/types/ItemObject.h"

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

extern "C" {

struct KartDriver;
struct ItemObject;
void Item_OjamaScreen_BindKarts(ItemObject *self, KartDriver *thrower, KartDriver *victim);
void Item_OjamaScreen_Update(ItemObject *self);

void Item_UsaMimiEars_Update(ItemObject *self);
void Effect_ToonSmoke_SpawnAll(DrawEffect *parent);
void Effect_CharaPop_SpawnParts(DrawEffect *self);
void Item_BananaTrainOrbit_Update(ItemObject *self);
void Effect_DebrisArray_Update(DrawEffect *self);
void Item_BananaTrainScatter_Update(ItemObject *self);
void Effect_PompSplat_Spawn(DrawEffect *self);
void Effect_OjamaFrameBoard_Update(DrawEffect *self);
void Effect_RisingTextAndBurst_Spawn(DrawEffect *self);
void Effect_MagnetRing_FollowItem(DrawEffect *self, float itemMtx[3][4], float alpha);
void Effect_MagnetRing_Update(DrawEffect *self);
void Effect_PompInkDrip_Update(DrawEffect *self);
void Effect_FireMovie_Update(DrawEffect *self);
void Effect_FadeToBlackB_Update(DrawEffect *self);
void Effect_FadeToBlackA_Update(DrawEffect *self);

}

#endif /* GAME_DRAWEFFECTSPRITEFX_H */
