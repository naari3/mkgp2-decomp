#ifndef GAME_SOUNDONCEINLINE_H
#define GAME_SOUNDONCEINLINE_H

#include "game/RaceSound.h"

/* Starting a sound that is not playing yet, and stopping one that is. */

static inline void SoundMgr_StopIfPlaying(int sound) {
    if (SoundMgr_IsActive(sound)) {
        SoundMgr_Stop(sound);
    }
}

static inline void SoundMgr_PlayIfStopped(int sound) {
    if (!SoundMgr_IsActive(sound)) {
        SoundMgr_PlaySE(sound);
    }
}

#endif
