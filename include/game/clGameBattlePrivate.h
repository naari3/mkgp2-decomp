#ifndef GAME_CLGAMEBATTLE_PRIVATE_H
#define GAME_CLGAMEBATTLE_PRIVATE_H
#include "game/Rand.h"

#include "game/Debug.h"
#include "game/CalcSoundDirection.h"
#include "game/CoinSystem.h"
#include "game/SpriteHandle.h"

#include "game/types/HSD_LObj.h"
#include "game/HsdRefInline.h"
#include "game/types/clLineManager.h"
#include "game/types/clItemBoxManager.h"
#include "game/LapBanner.h"
#include "game/RaceContext.h"

extern "C" {
#include "game/types/teSingleton.h"
class clScreenEffect;
#include "game/PathCursor.h"
#include "game/types/operator_new.h"
void SceneFlow_SetPlayDemoActive(unsigned char flag);
#include "game/clGame.h"
void HSD_FObjForceLinearInterp(int);
}


#endif
