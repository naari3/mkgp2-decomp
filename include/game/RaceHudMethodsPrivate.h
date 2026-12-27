#ifndef GAME_RACEHUDMETHODSPRIVATE_H
#define GAME_RACEHUDMETHODSPRIVATE_H
#include "game/ItemDisplay.h"
#include "game/RaceHudSceneCtorPrivate.h"
extern "C" {
#include "game/types/FlashFx.h"
#include "game/SpriteHandle.h"
#include "game/KartPreview.h"
void CGameCoin_ProcessInput(InputState *s); /* the out-of-line copy of types/CoinInput.h's inline */
#include "game/MemoryManager_Alloc.h"
}
#endif
