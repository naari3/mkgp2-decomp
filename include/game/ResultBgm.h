#ifndef GAME_RESULTBGM_H
#define GAME_RESULTBGM_H

#include "game/clFlow.h"
#include "game/clsound/ClSound.h"
#include "game/GameIds.h"
#include "game/types/RoundResult.h"
#include "game/types/clGameOver.h"
#include "game/types/FlashFx.h"
#include "game/clGame.h"
#include "game/AIItemSlot.h"
#include "game/resultscene/resultscene_nm1.h"

/* The result screens' music: the system-select stream, started at its
 * configured volume, unless it is already playing. */
static inline void ResultBgm_Ensure() {
    if (!clSound::isStreamPlaying(BGM_SYS_SLT)) clSound::playBgm(BGM_SYS_SLT);
}

#endif

