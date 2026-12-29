#ifndef GAME_SOUNDONCEINLINE_H
#define GAME_SOUNDONCEINLINE_H

#include "game/RaceSound.h"

/* Starting a sound that is not playing yet, stopping one that is, and
 * starting one again from its beginning. */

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

static inline void SoundMgr_Restart(int sound) {
    if (SoundMgr_IsActive(sound) == 1) {
        SoundMgr_Stop(sound);
    }
    SoundMgr_PlaySE(sound);
}

#endif
