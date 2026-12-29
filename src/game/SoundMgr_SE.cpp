/* Stop an SE id (tagged with its channel in bits 27..30); id 0xBF stops the
 * special channel instead. Id 0 is "no sound". */
#include "game/RaceSound.h"
#include "game/SoundIds.h"
#include "game/SoundMgr_SE.h"
#include "game/types/Vec.h"
#include "game/MathLib.h"
#include "game/DrawEffectPool.h"

/* Index of the first of the 8 channels on which the SE id is not playing,
 * or -1 if it plays on all of them (or id is 0). */
int SoundMgr_FindFreeSEChannel(unsigned int id) {
    if (id == 0) {
        return -1;
    }
    for (int i = 0; i < 8; i++) {
        if (!SoundMgr_IsActive(id | ((i << 27) & SE_CHANNEL_MASK))) {
            return i;
        }
    }
    return -1;
}

/* Start a sound effect and set its volume and pan from a world position.
 *
 * The position is moved into camera space with the active camera's 4x4
 * matrix; the distance gives the volume (full up to 400 units, silent at 800)
 * and the camera-space x/z give the pan and the surround (64 = centre), each
 * clamped to 0..127. SE_CONGA_LOOP is special-cased; ch > 0 tags the id with
 * a channel. */
void SoundMgr_PlaySE_Positional(unsigned int se, Vec pos, int ch) {
    Vec local;

    if (se == 0) {
        return;
    }
    if (se == 0xBF) {
        RaceSound_CountDuckLoopBF(1);
        return;
    }
    if (ch > 0) {
        se |= SE_CHANNEL(ch);
    }
    SoundMgr_PlaySE(se);

    Mtx44_TransformVec3(&local, g_drawEffectCamera.view, pos);

    float volume = 127.0f - 127.0f * ((Vec3_Magnitude(&local) - 400.0f) / 400.0f);
    if (volume < 0.0f) {
        volume = 0.0f;
    }
    if (127.0f < volume) {
        volume = 127.0f;
    }

    float pan_x = 0.5f * -local.x + 64.0f;
    if (pan_x < 0.0f) {
        pan_x = 0.0f;
    }
    if (127.0f < pan_x) {
        pan_x = 127.0f;
    }

    float pan_z = 0.5f * local.z + 64.0f;
    if (pan_z < 0.0f) {
        pan_z = 0.0f;
    }
    if (127.0f < pan_z) {
        pan_z = 127.0f;
    }

    SoundMgr_SetVolume(se, volume);
    SoundMgr_SetPan(se, pan_x);
    SoundMgr_SetSurround(se, pan_z);
}

/* Moves a playing SE id, tagged with a channel number in bits 27..30, to
 * `pos`. Ids 0 and 0xBF are "no sound". */
void SoundMgr_SetPos_WithChannel(unsigned int id, Vec pos, int channel) {
    if (id != 0 && id != 0xbf) {
        if (channel > 0) {
            id |= SE_CHANNEL(channel);
        }
        SoundMgr_SetPos(id, &pos);
    }
}

/* Stops a sound on a channel; the conga loop is stopped through the race
 * sound instead (RaceSound_CountDuckLoopBF). */
void SoundMgr_StopSE_OrSpecial(unsigned int id, int channel) {
    if (id != 0) {
        if (id == SE_CONGA_LOOP) {
            RaceSound_CountDuckLoopBF(0);
        } else {
            if (channel > 0) {
                id |= SE_CHANNEL(channel);
            }
            SoundMgr_Stop(id);
        }
    }
}
