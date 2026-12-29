#ifndef GAME_SOUNDMGR_SE_H
#define GAME_SOUNDMGR_SE_H

/* Declarations of this unit's functions that other units call, with the
 * definitions' types: the position goes by value (MWCC passes the address
 * of a copy the caller makes). */

#include "game/types/Vec.h"

extern "C" {

int SoundMgr_FindFreeSEChannel(unsigned int id);
void SoundMgr_PlaySE_Positional(unsigned int se, Vec pos, int ch = 0);
void SoundMgr_SetPos_WithChannel(unsigned int id, Vec pos, int channel); /* moves a playing sound */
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

/* An effect's looping sound follows `pos` on its channel. */
template <class Channel>
inline void SoundMgr_MoveSE(int se, const Vec &pos, Channel &ch) {
    SoundMgr_SetPos_WithChannel(se, pos, ch);
}

/* Keeps a looping sound at `pos`: starts it on a free channel, then moves
 * it there every frame. SoundMgr_MoveSE has to be a function of its own:
 * the copies of `pos` for the two calls lie in this order only then. */
template <class Channel>
inline void SoundMgr_LoopSE(int se, const Vec &pos, Channel &ch) {
    if (ch < 0) {
        ch = SoundMgr_FindFreeSEChannel(se);
        if (ch >= 0) {
            SoundMgr_PlaySE_Positional(se, pos, ch);
        }
    } else {
        SoundMgr_MoveSE(se, pos, ch);
    }
}

#endif /* GAME_SOUNDMGR_SE_H */
