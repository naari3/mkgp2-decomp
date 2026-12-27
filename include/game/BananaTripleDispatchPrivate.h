#ifndef GAME_BANANATRIPLEDISPATCH_PRIVATE_H
#define GAME_BANANATRIPLEDISPATCH_PRIVATE_H

#include "game/types/ItemObject.h"
#include "game/JointByName.h"
#include "game/MathLib.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/BananaWork.h"
extern unsigned char g_bananaTripleSpriteAnims[6];
extern char g_bananaTripleJointNames[][3][0x40];
extern const char g_bananaHitJointName[];
struct DrawEffect;
#include "game/DrawEffectSpawn.h"
#include "game/DrawEffectHitFx.h"
#include "game/SpriteSlot.h"
struct SpriteSlot;
extern int Item_AdvanceTetherToJoint13(float, float, float, ItemObject *, float *);
extern int Item_OrbitAnchorKart(ItemObject *, Vec *, unsigned int, float, float);
extern void Mtx_TransposeFromMtx44(void *dst, float src[4][4]);

#endif
