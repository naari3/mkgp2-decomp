#ifndef GAME_SOUNDMGR_SE_H
#define GAME_SOUNDMGR_SE_H

/* Declarations of this unit's functions that other units call, with the
 * definitions' types: the position goes by value (MWCC passes the address
 * of a copy the caller makes). */

#include "game/types/Vec.h"

extern "C" {

int SoundMgr_FindFreeSEChannel(unsigned int id);
void SoundMgr_PlaySE_Positional(unsigned int se, Vec pos, int ch = 0);
void SoundMgr_PlaySE_WithChannel(unsigned int id, Vec pos, int channel);
void SoundMgr_StopSE_OrSpecial(unsigned int id, int channel);

}

/* Stops an effect's looping sound and forgets its channel. */
template <class Channel>
inline void SoundMgr_EndSE(unsigned int se, Channel &ch) {
    if (ch >= 0) {
        SoundMgr_StopSE_OrSpecial(se, ch);
        ch = -1;
    }
}

 #endif /* GAME_SOUNDMGR_SE_H */
