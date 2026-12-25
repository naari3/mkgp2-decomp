/* ---- SoundMgr_SE.c ---- */
/* ---- SoundMgr_StopSE_OrSpecial.c ---- */
/* Stop an SE id (tagged with its channel in bits 27..30); id 0xBF stops the
 * special channel instead. Id 0 is "no sound". */
extern int SoundMgr_Stop(unsigned int id);
extern void WeatherSystem_CountDuckLoopBF(int on);

void SoundMgr_StopSE_OrSpecial(unsigned int id, int channel)
{
    if (id != 0) {
        if (id == 0xbf) {
            WeatherSystem_CountDuckLoopBF(0);
        } else {
            if (channel > 0) {
                id |= (channel & 0xf) << 27;
            }
            SoundMgr_Stop(id);
        }
    }
}

/* ---- SoundMgr_PlaySE_WithChannel.c ---- */
/* Play an SE id, tagging it with a channel number in bits 27..30. Ids 0 and
 * 0xBF are "no sound". */
#include "game/SoundMgr_SE.h"
#include "game/types/Vec.h"
extern int SoundMgr_SetPos(unsigned int id, const void *pos); /* mapeffect/WeatherSystem.cpp has no header; the callers' scalar types differ from the definitions' (docs/open_work.md) */

void SoundMgr_PlaySE_WithChannel(unsigned int id, Vec pos, int channel)
{
    if (id != 0 && id != 0xbf) {
        if (channel > 0) {
            id |= (channel & 0xf) << 27;
        }
        SoundMgr_SetPos(id, &pos);
    }
}

/* ---- SoundMgr_PlaySE_Positional.c ---- */
/* SoundMgr_PlaySE_Positional @ 0x800DFD28: start a sound effect and set its
 * volume and pan from a world position.
 *
 * The position is moved into camera space with the active camera's 4x4
 * matrix; the distance gives the volume (full at 0, silent at 800 units) and
 * the camera-space x/z give the two pan values (64 = centre), each clamped
 * to 0..127.  SE 0xBF is special-cased; ch > 0 tags the id with a channel.
 */

typedef unsigned int u32;
#include "game/types/Vec.h"
#include "game/MathLib.h"

#include "game/types/CameraView.h"

#include "game/DrawEffectPool.h"

extern void SoundMgr_PlaySE(u32 se); /* mapeffect/WeatherSystem.cpp has no header; the callers' scalar types differ from the definitions' (docs/open_work.md) */
static inline void Mtx44_TransformVec3_ByValue(Vec *out, float m[4][4], Vec in) { Mtx44_TransformVec3(out, m, &in); }
#define Mtx44_TransformVec3 Mtx44_TransformVec3_ByValue
extern int SoundMgr_SetVolume(unsigned int id, int volume); /* mapeffect/WeatherSystem.cpp has no header; the callers' scalar types differ from the definitions' (docs/open_work.md) */
extern void SoundMgr_SetPan(u32 se, int pan); /* mapeffect/WeatherSystem.cpp has no header; the callers' scalar types differ from the definitions' (docs/open_work.md) */
extern void SoundMgr_SetSurround(u32 se, int pan); /* mapeffect/WeatherSystem.cpp has no header; the callers' scalar types differ from the definitions' (docs/open_work.md) */

void SoundMgr_PlaySE_Positional(u32 se, Vec pos, int ch)
{
    Vec local;
    float volume;
    float pan_x;
    float pan_z;

    if (se == 0) {
        return;
    }
    if (se == 0xBF) {
        WeatherSystem_CountDuckLoopBF(1);
        return;
    }
    if (ch > 0) {
        se |= (ch & 0xF) << 27;
    }
    SoundMgr_PlaySE(se);

    Mtx44_TransformVec3(&local, g_drawEffectCamera.view, pos);

    volume = 127.0f - 127.0f * ((Vec3_Magnitude_Wrapper(&local) - 400.0f) / 400.0f);
    if (volume < 0.0f) {
        volume = 0.0f;
    }
    if (127.0f < volume) {
        volume = 127.0f;
    }

    pan_x = 0.5f * -local.x + 64.0f;
    if (pan_x < 0.0f) {
        pan_x = 0.0f;
    }
    if (127.0f < pan_x) {
        pan_x = 127.0f;
    }

    pan_z = 0.5f * local.z + 64.0f;
    if (pan_z < 0.0f) {
        pan_z = 0.0f;
    }
    if (127.0f < pan_z) {
        pan_z = 127.0f;
    }

    SoundMgr_SetVolume(se, (int)volume);
    SoundMgr_SetPan(se, (int)pan_x);
    SoundMgr_SetSurround(se, (int)pan_z);
}

#ifndef __MWERKS__
/* MWCC passes a struct argument as the address of a copy the caller makes.
 * Many callers were written from the disassembly and do exactly that by hand:
 * they declare the position as a pointer and pass the address of their own
 * copy. Under MWCC that is the same call. Elsewhere those units are pointed
 * at this entry (`#define SoundMgr_PlaySE_Positional
 * SoundMgr_PlaySE_Positional_ByAddress` in front of their prototype). */
void SoundMgr_PlaySE_Positional_ByAddress(u32 se, const Vec *pos, int ch)
{
    SoundMgr_PlaySE_Positional(se, *pos, ch);
}

/* The same for SoundMgr_PlaySE_WithChannel. */
void SoundMgr_PlaySE_WithChannel_ByAddress(u32 id, const Vec *pos, int ch)
{
    SoundMgr_PlaySE_WithChannel(id, *pos, ch);
}
#endif

/* ---- SoundMgr_CountActiveSEInstances.c ---- */
/* Index of the first of the 8 channels on which the SE id is not playing,
 * or -1 if it plays on all of them (or id is 0). */
extern unsigned char SoundMgr_IsActive(unsigned int id);

int SoundMgr_CountActiveSEInstances(unsigned int id)
{
    int i;

    if (id == 0) {
        return -1;
    }
    for (i = 0; i < 8; i++) {
        if (!SoundMgr_IsActive(id | ((i << 27) & 0x78000000))) {
            return i;
        }
    }
    return -1;
}
