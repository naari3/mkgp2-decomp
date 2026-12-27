#ifndef GAME_HUDFLOWPRIVATE_H
#define GAME_HUDFLOWPRIVATE_H
#include "game/ItemDisplay.h"

#include "game/clsound/ClSound.h"
#include "game/GameIds.h"
#include "game/types/clSceneInterface.h"
#include "game/types/RoundResult.h"
#include "game/types/clGameOver.h"
extern "C" {
#include "game/clGame.h"
extern unsigned char g_continueChosen;
#include "game/types/FlashFx.h"

#include "game/clCSSceneCreators.h"
#include "game/AIItemSlot.h"
/* resultscene_nm1.cpp returns an int; its callers here take the result as a
 * byte, as the target compares it. */
unsigned char has_title_changed();
#include "game/MemoryManager_Alloc.h"
}
/* The result screens' music: the system-select stream, started at its
 * configured volume, unless it is already playing. */
static inline void ResultBgm_Play() {
    ClSound_PlayBgmStream(BGM_SYS_SLT, 0);
    clStream_setVolume(BGM_SYS_SLT, ClSound_GetBgmVolume());
}
static inline void ResultBgm_Ensure() {
    if (!clStream_IsPlaying(BGM_SYS_SLT)) ResultBgm_Play();
}

#endif

