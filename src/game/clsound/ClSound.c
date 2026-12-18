/* ---- ClSound.c ---- */
#include "game/types/ClStreamSlot.h"
#include "game/types/SoundEvent.h"
#include "game/clsound_spatial_private.h"
#include "game/clsound_s25_private.h"

/* The sound system's heap hooks (ASSUMED a file-scope constant: the target
 * places this initializer ahead of every float constant of the file). */
void SoundHeap_Free(void *ptr);
void *SoundHeap_Alloc(unsigned long size);
static const SND_HOOKS s_soundHooks = { SoundHeap_Alloc, SoundHeap_Free };

extern SoundEvent g_soundQueue[37];
extern unsigned char ClampU8(unsigned char v, unsigned char lo, unsigned char hi);

unsigned int g_aramBlockLengths[2];
unsigned char g_soundReverbOn;
void *g_sndSampleDir;
void *g_sndProjectData;
void *g_sndPoolData;
unsigned char g_soundAttractMode;
unsigned char ClSound_Initialized;
extern ClStreamSlot ClSound_ActiveStreams[4];
extern void DebugPrintf(const char *fmt, ...);

extern const char lbl_8037CF24[];
extern unsigned char ClStream_SetVolume(unsigned int handle, unsigned char vol);

int clStream_setVolume(unsigned int id, unsigned char vol) {
    int i;
    if (!ClSound_Initialized) {
        return 0;
    }
    for (i = 0; i < 4; i++) {
        if (ClSound_ActiveStreams[i].handle != -1 && id == ClSound_ActiveStreams[i].id) {
            if (!ClStream_SetVolume(ClSound_ActiveStreams[i].handle, vol)) {
                DebugPrintf(lbl_8037CF24, ClSound_ActiveStreams[i].handle, vol);
                return 0;
            }
            return 1;
        }
    }
    return 1;
}

int clStream_IsPlaying(unsigned int id) {
    int i;
    if (!ClSound_Initialized) {
        return 0;
    }
    for (i = 0; i < 4; i++) {
        if (ClSound_ActiveStreams[i].handle != -1 && id == ClSound_ActiveStreams[i].id) {
            return 1;
        }
    }
    return 0;
}

extern const char lbl_8037CF50[];
extern unsigned char ClStream_Stop(unsigned int handle);

int clStream_StopAll(void) {
    int i;
    if (!ClSound_Initialized) {
        return 1;
    }
    for (i = 0; i < 4; i++) {
        if (ClSound_ActiveStreams[i].handle != -1) {
            if (!ClStream_Stop(ClSound_ActiveStreams[i].handle)) {
                DebugPrintf(lbl_8037CF50, ClSound_ActiveStreams[i].handle);
                return 0;
            }
            ClSound_ActiveStreams[i].handle = -1;
        }
    }
    return 1;
}

int clStream_stop(unsigned int id) {
    int i;
    if (!ClSound_Initialized) {
        return 1;
    }
    for (i = 0; i < 4; i++) {
        if (ClSound_ActiveStreams[i].handle != -1 && id == ClSound_ActiveStreams[i].id) {
            if (!ClStream_Stop(ClSound_ActiveStreams[i].handle)) {
                DebugPrintf(lbl_8037CF50, ClSound_ActiveStreams[i].handle);
                return 0;
            }
            ClSound_ActiveStreams[i].handle = -1;
        }
    }
    return 1;
}

extern const char lbl_8037CF74[];
extern unsigned char ClStream_FadeOut(unsigned int handle, unsigned int arg);

int clStream_fade(unsigned int id, unsigned int arg) {
    int i;
    if (!ClSound_Initialized) {
        return 1;
    }
    for (i = 0; i < 4; i++) {
        if (ClSound_ActiveStreams[i].handle != -1 && id == ClSound_ActiveStreams[i].id) {
            if (!ClStream_FadeOut(ClSound_ActiveStreams[i].handle, arg)) {
                DebugPrintf(lbl_8037CF74, ClSound_ActiveStreams[i].handle);
                return 0;
            }
        }
    }
    return 1;
}

#pragma use_lmw_stmw on
typedef struct ClBgmFiles { const char* left; const char* right; } ClBgmFiles;
extern const unsigned char ClSound_rodata_80379100[];
extern void DebugPrintf(const char*, ...);
extern unsigned char ClStream_Stop(unsigned int);
extern unsigned char ClStream_IsActive(unsigned int);
extern unsigned int ClStream_PlayStereo(const char*, const char*, unsigned int);
extern unsigned int ClStream_PlayMono(const char*, unsigned int, unsigned int);
static inline unsigned char StopBgm(unsigned int id, const unsigned char* resources) {
    int i;
    if (!ClSound_Initialized) return 1;
    for (i=0;i<4;i++) {
        if (ClSound_ActiveStreams[i].handle != -1 && id==ClSound_ActiveStreams[i].id) {
            if (!ClStream_Stop(ClSound_ActiveStreams[i].handle)) {
                DebugPrintf((const char*)resources+0x3e50,ClSound_ActiveStreams[i].handle);
                return 0;
            }
            ClSound_ActiveStreams[i].handle=-1;
        }
    }
    return 1;
}
int ClSound_PlayBgmStream(unsigned int id, unsigned int arg) {
    const unsigned char* resources=ClSound_rodata_80379100;
    int i;
    const ClBgmFiles* files;
    if (!ClSound_Initialized) return 0;
    if (id>=21) return 0;
    if (!StopBgm(id,resources)) return 0;
    for (i=0;i<4;i++) {
        if (ClSound_ActiveStreams[i].handle != -1) {
            if (ClStream_IsActive(ClSound_ActiveStreams[i].handle)) continue;
            ClSound_ActiveStreams[i].handle=-1;
        }
        files=(const ClBgmFiles*)(resources+0x3d1c);
        if (files[id].right) {
            ClSound_ActiveStreams[i].handle=ClStream_PlayStereo(files[id].left,files[id].right,arg);
        } else {
            ClSound_ActiveStreams[i].handle=ClStream_PlayMono(files[id].left,arg,0);
        }
        ClSound_ActiveStreams[i].id=id;
        if (ClSound_ActiveStreams[i].handle != -1) return 1;
        DebugPrintf((const char*)resources+0x3e98,id);
        return 0;
    }
    DebugPrintf((const char*)resources+0x3ec4,id);
    return 0;
}

#include "game/types/BackupData.h"
extern BackupData g_backupData;
/* Volumes, 0x80 = full (.sdata). */
unsigned char g_soundSystemVolume = 0x80;
unsigned char g_soundGameVolume = 0x80;
unsigned char g_soundAttractVolume = 0x80;
extern unsigned char g_soundReverbOn;
extern const char lbl_8037CFF4[];
extern int OSDisableInterrupts(void);
extern void OSRestoreInterrupts(int);
extern unsigned int sndFXCheck(unsigned int);
extern unsigned char sndFXKeyOff(unsigned int);
extern unsigned int sndFXStartEx(unsigned short, unsigned int, unsigned char, unsigned char);
extern void sndFXCtrl(unsigned int, unsigned char, unsigned int);
extern void sndFXCtrl14(unsigned int, unsigned char, unsigned short);
extern int Clamp_Int(int,int,int);

static inline void ResetVoice(ClSoundVoice* voice) {
    voice->id=-1;
    voice->group=255;
    voice->category=255;
    voice->flags=0;
}
static inline void RemoveQueued(unsigned int id) {
    int i;
    for (i=0;i<37;i++) {
        if (g_soundQueue[i].id == -1) break;
        if (id == g_soundQueue[i].id) {
            SoundEvent *q;
            SoundEvent *e;
            g_soundQueue[i].state=3;
            g_soundQueue[i].countdown=0;
            q=g_soundQueue;
            e=&q[i];
            for (;i>0;e--) {
                SoundEvent tmp;
                int k;
                if (e[-1].state == 3) break;
                k=i-1;
                tmp=*e;
                i--;
                e->id=q[k].id;
                e->state=q[k].state;
                e->countdown=q[k].countdown;
                q[k]=tmp;
            }
            break;
        }
    }
}
void ClSound_UpdateVoices(void) {
    int interrupts;
    int i;
    ClSoundVoice* voice;
    unsigned int id;
    interrupts=OSDisableInterrupts();
    for (i=0;i<32;i++) {
        voice=&g_soundVoices[i];
        if (voice->id == -1) continue;
        id=voice->id & ~0x78000000;
        if ((voice->flags & 6)==2) {
            if (voice->handle == -1 || sndFXCheck(voice->handle)==-1) {
                ResetVoice(voice);
                continue;
            }
            { unsigned int step=(voice->flags >> 11)&7;
            if (voice->volume > step) {
                voice->volume -= step;
                voice->flags |= 0x10;
            } else {
                voice->volume=0;
                voice->flags |= 0x10;
                voice->flags=(voice->flags & ~6)|4;
            }
            }
        } else if ((voice->flags & 6)==4) {
            if (voice->handle == -1 || sndFXCheck(voice->handle)==-1) {
                ResetVoice(voice);
                continue;
            }
            if (voice->volume) {
                voice->volume=0;
                voice->flags |= 0x10;
            } else {
                if (sndFXKeyOff(voice->handle)) ResetVoice(voice);
                continue;
            }
        } else {
            if (voice->delay) voice->delay--;
            if (voice->handle == -1) {
                if (voice->id != 1 && voice->id != 2) {
                    if (voice->category == 0 || voice->category == 1) {
                        float gain = 0.0078125f;
                        voice->handle=sndFXStartEx(g_soundDefs[id].effect,(int)((float)g_soundDefs[id].volume*((float)g_backupData.b2F*gain)),255,0);
                    } else {
                        voice->handle=sndFXStartEx(g_soundDefs[id].effect,g_soundDefs[id].volume,255,0);
                    }
                } else {
                    voice->handle=sndFXStartEx(g_soundDefs[id].effect,g_soundDefs[id].volume,255,0);
                }
                if (voice->handle == -1) {
                    DebugPrintf(lbl_8037CFF4,g_soundDefs[id].effect);
                    continue;
                }
            } else if (sndFXCheck(voice->handle)==-1) {
                voice->handle=-1;
                if ((g_soundDefs[id].attributes&1) && !(voice->flags&0x400)) {
                    voice->flags |= ((g_soundDefs[id].attributes&2)?0:0x200)|0x410;
                    if (voice->pan != 64) voice->flags |= 0x20;
                    if (voice->surround != 64) voice->flags |= 0x40;
                    if (voice->pitch != 0x2000) voice->flags |= 0x80;
                    if (voice->speed != 0x2000) voice->flags |= 0x100;
                    continue;
                }
                RemoveQueued(voice->id);
                ResetVoice(voice);
                continue;
            }
        }
        if (voice->flags & 0x3f0) {
            if (voice->flags & 0x10) {
                unsigned int volume;
                unsigned char scaled=(g_soundSystemVolume*(voice->volume*voice->scale)) >> 14;
                if (g_soundDefs[id].mode==0) volume=(unsigned char)Clamp_Int(scaled,0,127);
                else volume=(unsigned char)Clamp_Int(scaled,0,127);
                if (voice->id != 1 && voice->id != 2 && (voice->category==0 || voice->category==1)) {
                    float gain, level, setting, product;
                    gain = 0.0078125f;
                    level = (float)(unsigned char)volume;
                    setting = (float)g_backupData.b2F;
                    product = level * setting;
                    volume = (int)(product * gain);
                }
                sndFXCtrl(voice->handle,7,volume);
                voice->flags &= ~0x10;
            }
            if (voice->flags & 0x20) { sndFXCtrl(voice->handle,10,voice->pan); voice->flags &= ~0x20; }
            if (voice->flags & 0x40) { sndFXCtrl(voice->handle,0x83,voice->surround); voice->flags &= ~0x40; }
            if (voice->flags & 0x80) { sndFXCtrl14(voice->handle,0x80,voice->pitch); voice->flags &= ~0x80; }
            if (voice->flags & 0x100) { sndFXCtrl14(voice->handle,0x84,voice->speed); voice->flags &= ~0x100; }
            if (voice->flags & 0x200) {
                if (g_soundReverbOn) sndFXCtrl(voice->handle,0x5b,127);
                else sndFXCtrl(voice->handle,0x5b,0);
                voice->flags &= ~0x200;
            }
        }
    }
    OSRestoreInterrupts(interrupts);
}

#include "game/types/bitfields.h"
#include "game/types/PlayerData.h"
/* clsound voice/listener unit, .text 0x801913B0..0x801933D0, merged from the
 * over-split per-function files (ClSound_Update3DVoice needs the listener pool that
 * ClSound_Calc3DParams owns: .data 0x80495F20..0x80495F48). */
extern float Saturate_Double(float v, float lo, float hi);

/* A 0..1 volume scale as a 0..128 volume. Its constants stand in front of the
 * 3D voice ones in the pool, so it is defined here, ahead of them. */
static unsigned char VolumeFromScale(float f) {
    return 128.0f * Saturate_Double(f, 0.0f, 1.0f);
}

/* the listener: camera right and forward axes, and the eye pushed 50 units forward */
static ClSoundVec s_listenerRight = {0.0f, 0.0f, 0.0f};
static ClSoundVec s_listenerForward = {0.0f, 0.0f, 0.0f};
typedef struct ListenerPos { ClSoundVec pos; float w; } ListenerPos;
static ListenerPos s_listenerPos = {{0.0f, 0.0f, 0.0f}, 0.0f};

int ClSound_Update3DVoice(int index, const ClSoundVec* position) {
    unsigned int sound_id;
    const ClSoundDef* definition;
    ClSoundVec delta;
    float near_distance, far_distance, distance;
    int volume, pan, surround;
    sound_id = g_soundVoices[index].id & ~0x78000000;
    definition = &g_soundDefs[sound_id];
    near_distance = definition->near_distance;
    far_distance = definition->far_distance;
    Vec3_Subtract(position, &s_listenerPos.pos, &delta);
    distance = Vec3_Magnitude(&delta);
    if (distance >= far_distance) { volume=0; surround=pan=64; }
    else {
        if (distance <= near_distance) volume=127;
        else volume=(int)(127.0f-127.0f*((distance-near_distance)/(far_distance-near_distance)));
        distance=Vec3_Dot(&delta, &s_listenerRight);
        if (distance >= near_distance) pan=0;
        else if (distance <= -near_distance) pan=127;
        else pan=(int)(64.0f-63.0f*(distance/near_distance));
        distance=Vec3_Dot(&delta, &s_listenerForward);
        if (distance >= near_distance) surround=127;
        else if (distance <= -near_distance) surround=0;
        else surround=(int)(64.0f+63.0f*(distance/near_distance));
    }
    if ((unsigned char)volume != g_soundVoices[index].volume) { g_soundVoices[index].volume=volume; g_soundVoices[index].flags |= 0x10; }
    if ((unsigned char)pan != g_soundVoices[index].pan) { g_soundVoices[index].pan=pan; g_soundVoices[index].flags |= 0x20; }
    if ((unsigned char)surround != g_soundVoices[index].surround) { g_soundVoices[index].surround=surround; g_soundVoices[index].flags |= 0x40; }
    return 1;
}

unsigned char ClSound_GetDefaultVolume(int i) {
    return g_soundDefs[i].volume;
}

/* The slot of a playing sound id, or -1 (stopped or stopping slots skipped). */
static inline int FindSlot(unsigned int id) {
    int i;
    for (i = 0; i < 32; i++) {
        if (id == g_soundVoices[i].id && !(g_soundVoices[i].flags & 6)) {
            return i;
        }
    }
    return -1;
}

int ClSound_SetPitch(unsigned int id, unsigned short vol) {
    int i;
    if (!ClSound_Initialized) {
        return 1;
    }
    i = FindSlot(id);
    if (i >= 0) {
        if (vol != g_soundVoices[i].pitch) {
            g_soundVoices[i].pitch = vol;
            g_soundVoices[i].flags |= 0x80;
        }
        return 1;
    }
    return 1;
}

int ClSound_SetSurround(unsigned int id, unsigned char vol) {
    int i;
    if (!ClSound_Initialized) {
        return 1;
    }
    i = FindSlot(id);
    if (i >= 0) {
        if (vol != g_soundVoices[i].surround) {
            g_soundVoices[i].surround = vol;
            g_soundVoices[i].flags |= 0x40;
        }
        return 1;
    }
    return 1;
}

int ClSound_SetPan(unsigned int id, unsigned char vol) {
    int i;
    if (!ClSound_Initialized) {
        return 1;
    }
    i = FindSlot(id);
    if (i >= 0) {
        if (vol != g_soundVoices[i].pan) {
            g_soundVoices[i].pan = vol;
            g_soundVoices[i].flags |= 0x20;
        }
        return 1;
    }
    return 1;
}

int ClSound_SetVolume(unsigned int id, unsigned char vol) {
    int i;
    if (!ClSound_Initialized) {
        return 1;
    }
    i = FindSlot(id);
    if (i >= 0) {
        if (vol != g_soundVoices[i].volume) {
            g_soundVoices[i].volume = vol;
            g_soundVoices[i].flags |= 0x10;
        }
        return 1;
    }
    return 1;
}

static inline void SetVol(int i, unsigned char vol) {
    if (vol != g_soundVoices[i].scale) {
        g_soundVoices[i].scale = vol;
        g_soundVoices[i].flags |= 0x10;
    }
}

int ClSound_SetVolumeScale(unsigned int id, float f) {
    int i;
    if (!ClSound_Initialized) {
        return 1;
    }
    i = FindSlot(id);
    if (i >= 0) {
        SetVol(i, VolumeFromScale(f));
        return 1;
    }
    return 1;
}

extern float PSVECSquareMag(ClSoundVec *v);

int ClSound_SetPosNearest(unsigned int id, ClSoundVec *pts, int n) {
    int slot;
    int best;
    int i;
    float bestD;
    float d;
    ClSoundVec diff;

    if (!ClSound_Initialized) {
        return 1;
    }
    if (pts == 0) {
        return 0;
    }
    if (n <= 0) {
        return 0;
    }
    slot = FindSlot(id);
    if (slot >= 0) {
        best = -1;
        for (i = 0; i < n; i++) {
            Vec3_Subtract(&pts[i], &s_listenerPos.pos, &diff);
            d = PSVECSquareMag(&diff);
            if (best < 0) {
                bestD = d;
                best = i;
            } else if (d < bestD) {
                best = i;
                bestD = d;
            }
        }
        return ClSound_Update3DVoice(slot, &pts[best]);
    }
    return 1;
}

int ClSound_SetPos(unsigned int id, ClSoundVec *pos) {
    int i;
    if (!ClSound_Initialized) {
        return 1;
    }
    if (pos == 0) {
        return 0;
    }
    i = FindSlot(id);
    if (i >= 0) {
        return ClSound_Update3DVoice(i, pos);
    }
    return 1;
}

extern const ClSoundVec lbl_8037CEC4;

int ClSound_SetPosXYZ(unsigned int id, float x, float y, float z) {
    int i;
    ClSoundVec v;
    if (!ClSound_Initialized) {
        return 1;
    }
    v = lbl_8037CEC4;
    v.x = x;
    v.y = y;
    v.z = z;
    i = FindSlot(id);
    if (i >= 0) {
        return ClSound_Update3DVoice(i, &v);
    }
    return 1;
}

/* False while the sound still waits out its start delay. */
int ClSound_IsReady(unsigned int id) {
    int i;
    if (!ClSound_Initialized) {
        return 0;
    }
    i = FindSlot(id);
    if (i >= 0 && g_soundVoices[i].delay) {
        return 0;
    }
    return 1;
}

int ClSound_IsActive(unsigned int id) {
    if (FindSlot(id) >= 0) {
        return 1;
    }
    return 0;
}

static inline void SoundQueue_Stop(unsigned int id) {
    int i;
    for (i = 0; i < 37; i++) {
        if (g_soundQueue[i].id == 0xFFFFFFFF) break;
        if (id == g_soundQueue[i].id) {
            SoundEvent *q;
            SoundEvent *e;
            g_soundQueue[i].state = 3;
            g_soundQueue[i].countdown = 0;
            q = g_soundQueue;
            e = &q[i];
            for (; i > 0; e--) {
                SoundEvent t;
                int k;
                if (e[-1].state == 3) break;
                k = i - 1;
                t = *e;
                i--;
                e->id = q[k].id;
                e->state = q[k].state;
                e->countdown = q[k].countdown;
                q[k] = t;
            }
            break;
        }
    }
}

int ClSound_StopAll(void) {
    int i;
    if (!ClSound_Initialized) return 1;
    for (i = 0; i < 32; i++) {
        ClSoundVoice *s = &g_soundVoices[i];
        if (s->id != 0xFFFFFFFF && !(s->flags & 6)) {
            SoundQueue_Stop(s->id);
            s->flags = (s->flags & ~6) | 4;
        }
    }
    return 1;
}

int ClSound_StopGroup(unsigned int group) {
    int i;
    if (!ClSound_Initialized) return 1;
    for (i = 0; i < 32; i++) {
        ClSoundVoice *s = &g_soundVoices[i];
        if (s->id != 0xFFFFFFFF && group == s->group && !(s->flags & 6)) {
            SoundQueue_Stop(s->id);
            s->flags = (s->flags & ~6) | 4;
        }
    }
    return 1;
}

/* Same queue removal as SoundQueue_Stop; this copy declares the cursor
   before the loop, which changes register allocation in its callers. */
static inline void SoundQueue_Release(unsigned int h) {
    SoundEvent *e;
    int i;
    for (i = 0; i < 37; i++) {
        if (g_soundQueue[i].id == -1) break;
        if (h == g_soundQueue[i].id) {
            SoundEvent *q;
            g_soundQueue[i].state = 3;
            g_soundQueue[i].countdown = 0;
            q = g_soundQueue;
            e = &q[i];
            for (; i > 0; e--) {
                SoundEvent t;
                int k;
                if (e[-1].state == 3) break;
                k = i - 1;
                t = *e;
                i--;
                e->id = q[k].id;
                e->state = q[k].state;
                e->countdown = q[k].countdown;
                q[k] = t;
            }
            break;
        }
    }
}

int ClSound_Stop(unsigned int id) {
    int i;
    if (!ClSound_Initialized) {
        return 1;
    }
    i = FindSlot(id);
    if (i >= 0) {
        SoundQueue_Release(g_soundVoices[i].id);
        g_soundVoices[i].flags = (g_soundVoices[i].flags & ~6) | 4;
    }
    return 1;
}

int ClSound_FadeOutGroup(unsigned int group, unsigned char a) {
    int i;
    unsigned int v;
    if (!ClSound_Initialized) return 1;
    v = ClampU8(a, 1, 7) << 11;
    for (i = 0; i < 32; i++) {
        ClSoundVoice *s = &g_soundVoices[i];
        if (s->id != 0xFFFFFFFF && group == s->group && !(s->flags & 6)) {
            SoundQueue_Stop(s->id);
            s->flags = v | ((s->flags & ~6) | 2);
        }
    }
    return 1;
}

int ClSound_FadeOut(unsigned int id, unsigned char v) {
    int slot;
    unsigned char c;
    if (!ClSound_Initialized) {
        return 1;
    }
    slot = FindSlot(id);
    c = ClampU8(v, 1, 7);
    if (slot >= 0) {
        SoundQueue_Release(g_soundVoices[slot].id);
        g_soundVoices[slot].flags = (c << 11) | ((g_soundVoices[slot].flags & ~6) | 2);
    }
    return 1;
}

#define SP_DEFS g_soundDefs
#define SP_QUEUE g_soundQueue
#define SP_SLOTS g_soundVoices

/* fakematch (permuter): keeping the queue cursor in the caller gives the
 * two inlined queue searches their original register assignments.
 * natural: give each helper its own cursor over the sound queue. */
static inline void StopExistingVoice(unsigned int id, SoundEvent **cursor) {
    SoundEvent *e;
    SoundEvent *prev;
    int i;
    for (i = 0; i < 37; i++) {
        if (SP_QUEUE[i].id == 0xFFFFFFFF) break;
        if (id == SP_QUEUE[i].id) {
            SP_QUEUE[i].state = 3;
            SP_QUEUE[i].countdown = 0;
            *cursor = SP_QUEUE;
            e = &(*cursor)[i];
            for (; i > 0; e--) {
                SoundEvent t;
                int k;
                if (e[-1].state == 3) break;
                k = i - 1;
                prev = &(*cursor)[k];
                t = *e;
                i--;
                e->id = prev->id;
                e->state = prev->state;
                e->countdown = prev->countdown;
                *prev = t;
            }
            break;
        }
    }
}

static inline int SoundQueue_Find(SoundEvent *q, unsigned int id) {
    unsigned int itemId;
    SoundEvent *entry;
    int i;
    for (entry = q, i = 0; i < 37; ++entry, i++) {
        itemId = entry->id;
        if (itemId == 0xFFFFFFFF) return -1;
        if (id == itemId) return i;
    }
    return -1;
}

static inline void SoundQueue_RemoveAt(int found) {
    SoundEvent *dst;
    SoundEvent *src;
    int i = found;
    dst = &SP_QUEUE[i];
    for (; i < 36; i++) {
        src = &SP_QUEUE[i + 1];
        dst->id = src->id;
        dst->state = src->state;
        dst->countdown = src->countdown;
        dst++;
    }
    SP_QUEUE[36].id = 0xFFFFFFFF;
}

static inline void SoundQueue_Push(SoundEvent **cursor, const unsigned int *voiceId) {
    unsigned int id = *voiceId;
    int i;

    i = SoundQueue_Find(*cursor, id);
    if (i >= 0) {
        SoundQueue_RemoveAt(i);
    }
    for (i = 0; i < 37; (*cursor)++, i++) {
        if ((*cursor)->id == 0xFFFFFFFF) {
            SP_QUEUE[i].id = id;
            SP_QUEUE[i].state = 1;
            SP_QUEUE[i].countdown = 10;
            break;
        }
    }
}

static inline int SoundSlot_Find(ClSoundVoice *s, unsigned int id) {
    int i;

    for (i = 0; i < 32; i++) {
        if (id == s[i].id && (s[i].flags & 6) == 0) {
            return i;
        }
    }
    return -1;
}

typedef struct SoundBankScan {
    ClSoundVoice *base;
    int groupIndex;
} SoundBankScan;

static inline int FindFreeSoundVoice(unsigned int index, unsigned int category, SoundBankScan *bank) {
    const unsigned char *group;
    ClSoundVoice *voice;
    int i;
    ClSoundVoice *slots = bank->base;
    if (SP_DEFS[index].mode == 2) {
        group = &SP_DEFS[index].group;
        voice = slots;
        for (bank->groupIndex = 0; bank->groupIndex < 32; bank->groupIndex++, voice++) {
            if (voice->id != 0xFFFFFFFF && voice->group == *group &&
                category == (voice->id & 0x78000000) && (voice->flags & 6) == 0) {
                SoundQueue_Stop(voice->id);
                voice->flags = (voice->flags & ~6) | 4;
            }
        }
    }
    for (i = 0; i < 32; slots++, i++) {
        if (slots->flags == 0) {
            break;
        }
    }
    return i;
}

int SoundMgr_Play(unsigned int id) {
    int i;
    SoundBankScan bank;
    SoundEvent *queue;
    unsigned int index;
    int slot;
    unsigned int category;

    if (ClSound_Initialized == 0) {
        return 0;
    }
    index = id & 0x87FFFFFF;
    category = id & 0x78000000;
    if (index >= 0x1EA) {
        return 0;
    }
    bank.base = SP_SLOTS;
    slot = SoundSlot_Find(bank.base, id);
    if (slot >= 0) {
        if (SP_SLOTS[slot].delay != 0) {
            return 1;
        }
        StopExistingVoice(SP_SLOTS[slot].id, &queue);
        SP_SLOTS[slot].flags = (SP_SLOTS[slot].flags & ~6) | 4;
    }
    i = FindFreeSoundVoice(index, category, &bank);
    if (i >= 32) {
        return 0;
    }
    SP_SLOTS[i].flags = (((SP_DEFS[index].attributes >> 1) & 1) ? 0 : 0x200) | 0x11;
    SP_SLOTS[i].id = id;
    SP_SLOTS[i].group = SP_DEFS[index].group;
    SP_SLOTS[i].category = SP_DEFS[index].category;
    SP_SLOTS[i].handle = -1;
    SP_SLOTS[i].scale = 0x80;
    SP_SLOTS[i].volume = 0x7F;
    SP_SLOTS[i].pan = 0x40;
    SP_SLOTS[i].surround = 0x40;
    SP_SLOTS[i].pitch = SP_DEFS[index].pitch;
    SP_SLOTS[i].speed = 0x2000;
    SP_SLOTS[i].delay = SP_DEFS[index].reserved14;
    if (SP_SLOTS[i].pitch != 0x2000) {
        SP_SLOTS[i].flags |= 0x80;
    }
    queue = SP_QUEUE;
    SoundQueue_Push(&queue, &SP_SLOTS[i].id);
    return 1;
}
#undef SP_DEFS
#undef SP_QUEUE
#undef SP_SLOTS

/* 0x80192F04..0x801933D0: listener-relative volume/pan, the per-voice attribute
 * refresh, the weather variant picker and the fog/listener basis update. The
 * unit owns the listener vectors (.data 0x80495F20..0x80495F48). */

int ClSound_Calc3DParams(unsigned int id, const ClSoundVec* position, unsigned char* volume, unsigned char* pan, unsigned char* surround) {
    ClSoundVec delta;
    float near_distance, far_distance, distance;
    if (!ClSound_Initialized) return 0;
    if (!position) return 0;
    id &= ~0x78000000;
    if (id >= 490) return 0;
    near_distance = g_soundDefs[id].near_distance;
    far_distance = g_soundDefs[id].far_distance;
    Vec3_Subtract(position, &s_listenerPos.pos, &delta);
    distance = Vec3_Magnitude(&delta);
    if (distance >= far_distance) {
        if (volume) *volume = 0;
        if (pan) *pan = 64;
        if (surround) *surround = 64;
    } else {
        if (volume) {
            if (distance <= near_distance) *volume = 127;
            else *volume = (int)(127.0f - 127.0f * ((distance-near_distance)/(far_distance-near_distance)));
        }
        if (pan) {
            distance = Vec3_Dot(&delta, &s_listenerRight);
            if (distance >= near_distance) *pan = 0;
            else if (distance <= -near_distance) *pan = 127;
            else *pan = (int)(64.0f - 63.0f*(distance/near_distance));
        }
        if (surround) {
            distance = Vec3_Dot(&delta, &s_listenerForward);
            if (distance >= near_distance) *surround = 127;
            else if (distance <= -near_distance) *surround = 0;
            else *surround = (int)(64.0f + 63.0f*(distance/near_distance));
        }
    }
    return 1;
}


void ClSound_SetReverb(unsigned char v) {
    int i;
    if (g_soundReverbOn == v) {
        return;
    }
    g_soundReverbOn = v;
    for (i = 0; i < 32; i++) {
        if (g_soundVoices[i].id != -1) {
            g_soundVoices[i].flags |= (g_soundDefs[g_soundVoices[i].id & ~0x78000000].attributes & 2) ? 0 : 0x200;
        }
    }
}

/* WeatherSystem_PickVariant: forced id -1 consults the card flag and the
 * player data, 0..4 pick clear/cloudy/overcast/rain/thunder. */
extern unsigned char Sci2Card_IsCardInReader(void);
extern PlayerData g_playerData;

unsigned char WeatherSystem_PickVariant(int forcedId) {
    if (forcedId < 0) {
        if ((Sci2Card_IsCardInReader() & 0xFF) == 0) {
            return 0x5F;
        }
        forcedId = g_playerData.volume;
    }
    switch (forcedId) {
    case 0:
        return 0x00;
    case 1:
        return 0x50;
    case 3:
        return 0x73;
    case 4:
        return 0x7F;
    case 2:
    default:
        return 0x5F;
    }
}

int ClSound_GetBgmVolume(void) {
    return 90;
}

extern void *GetCourseScene3D(void);
extern float *CObj_GetViewMatrix_Cached(void *cobj);
extern void CObj_GetEyePosition(void *cobj, ClSoundVec *pos);
void Fog_UpdateFromCourseScene3D(void) {
    if (GetCourseScene3D()) {
        float *m = CObj_GetViewMatrix_Cached(GetCourseScene3D());
        s_listenerRight.x = m[0];
        s_listenerRight.y = m[4];
        s_listenerRight.z = m[8];
        s_listenerForward.x = m[2];
        s_listenerForward.y = m[6];
        s_listenerForward.z = m[10];
        CObj_GetEyePosition(GetCourseScene3D(), &s_listenerPos.pos);
        s_listenerPos.pos.x += 50.0f * s_listenerForward.x;
        s_listenerPos.pos.y += 50.0f * s_listenerForward.y;
        s_listenerPos.pos.z += 50.0f * s_listenerForward.z;
    }
}

extern void ClStream_SetAttractMode(unsigned char v);

void ClSound_SetAttractMode(unsigned char v) {
    if (g_soundAttractMode != v) {
        g_soundAttractMode = v;
        ClStream_SetAttractMode(v);
    }
}

extern unsigned char g_soundAttractVolume;
extern const char lbl_8037D014[];
extern void ClStream_SetAttractVolume(unsigned char v);

void clSound_setAttractVolume(unsigned char v) {
    if (v > 0x80) {
        v = 0x80;
    }
    if (g_soundAttractVolume != v) {
        g_soundAttractVolume = v;
        ClStream_SetAttractVolume(v);
    }
    DebugPrintf(lbl_8037D014, g_soundAttractVolume);
}

extern unsigned char g_soundGameVolume;
extern void ClStream_SetGameVolume(unsigned char v);

void ClSound_SetGameVolume(unsigned char v) {
    if (v > 0x80) {
        v = 0x80;
    }
    if (g_soundGameVolume != v) {
        g_soundGameVolume = v;
        ClStream_SetGameVolume(v);
    }
}

extern unsigned char g_soundSystemVolume;
extern const char lbl_8037D038[];

void clSound_setSystemVolume(unsigned char v) {
    if (v > 0x80) {
        v = 0x80;
    }
    if (g_soundSystemVolume != v) {
        g_soundSystemVolume = v;
    }
    DebugPrintf(lbl_8037D038, g_soundSystemVolume);
}

/* --- owned .rodata 0x8037D058..0x8037D178 (tools/own_data.py) --- */
const char lbl_8037D058[288] = { 73, 68, 58, 37, 48, 51, 100, 40, 37, 100, 41, 0, 42, 42, 42, 42, 42, 42, 42, 42, 32, 73, 110, 105, 116, 105, 97, 108, 105, 122, 101, 32, 83, 111, 117, 110, 100, 83, 121, 115, 116, 101, 109, 32, 42, 42, 42, 42, 42, 42, 42, 42, 10, 0, 0, 0, 66, 97, 115, 101, 32, 65, 82, 65, 77, 65, 100, 100, 114, 101, 115, 115, 32, 58, 32, 48, 120, 37, 88, 10, 0, 0, 0, 0, 115, 111, 117, 110, 100, 100, 97, 116, 97, 46, 112, 111, 111, 108, 0, 0, 69, 82, 82, 79, 82, 58, 32, 85, 110, 97, 98, 108, 101, 32, 116, 111, 32, 111, 112, 101, 110, 32, 39, 37, 115, 39, 10, 0, 69, 82, 82, 79, 82, 58, 32, 90, 101, 114, 111, 32, 108, 101, 110, 103, 116, 104, 32, 102, 105, 108, 101, 32, 39, 37, 115, 39, 10, 0, 0, 0, 69, 82, 82, 79, 82, 58, 32, 85, 110, 97, 98, 108, 101, 32, 116, 111, 32, 97, 108, 108, 111, 99, 97, 116, 101, 32, 98, 117, 102, 102, 101, 114, 10, 0, 0, 0, 69, 82, 82, 79, 82, 58, 32, 70, 97, 105, 108, 101, 100, 32, 116, 111, 32, 114, 101, 97, 100, 32, 100, 97, 116, 97, 32, 102, 114, 111, 109, 32, 39, 37, 115, 39, 10, 0, 0, 0, 115, 111, 117, 110, 100, 100, 97, 116, 97, 46, 112, 114, 111, 106, 0, 0, 115, 111, 117, 110, 100, 100, 97, 116, 97, 46, 115, 100, 105, 114, 0, 0, 115, 111, 117, 110, 100, 100, 97, 116, 97, 46, 115, 97, 109, 112, 0, 0, 0, 0, 0, 0 };
extern int sprintf(char *, const char *, ...);
extern void DeadCounter_Set_ced48(int);
extern void OverlayText(int, int, int, const char *, ...);
static inline void DrawSoundEvents(void) {
    SoundEvent *event;
    int row;
    int i;
    char text[64];
    row = 0;
    event = g_soundQueue;
    for (i = row; i < 37; i++, event++) {
        if (event->id == 0xffffffff) break;
        /* id with the bank field (bits 27..30) masked out, and the bank */
        sprintf(text, lbl_8037D058, event->id & ~0x78000000, (event->id & 0x78000000) >> 27);
        switch (event->state) {
        case 1:
            DeadCounter_Set_ced48(4);
            OverlayText(1, 1, row + 2, text);
            break;
        case 2:
            DeadCounter_Set_ced48(7);
            OverlayText(1, 1, row + 2, text);
            break;
        default:
            DeadCounter_Set_ced48(0);
            OverlayText(1, 1, row + 2, text);
            break;
        }
        row++;
        if (row >= 29) break;
    }
    DeadCounter_Set_ced48(7);
}

void ClSound_DrawDebugEvents(void) {
    if (ClSound_Initialized) DrawSoundEvents();
}

extern void ClSound_UpdateVoices(void);
extern void ClStream_UpdateAll(void);

static inline void UpdateSoundEvents(void) {
    SoundEvent *next;
    int i, j;

    i = 0;
    while (i < 37) {
        if (g_soundQueue[i].id == 0xffffffff) break;
        if (g_soundQueue[i].state == 1) {
            if (g_soundQueue[i].countdown != 0) g_soundQueue[i].countdown--;
            else g_soundQueue[i].state = 2;
        }
        if (g_soundQueue[i].state == 3) {
            if (g_soundQueue[i].countdown != 0) g_soundQueue[i].countdown--;
            else {
                for (j = i; j < 36; j++) {
                    next = &g_soundQueue[j + 1];
                    g_soundQueue[j].id = next->id;
                    g_soundQueue[j].state = next->state;
                    g_soundQueue[j].countdown = next->countdown;
                }
                continue;
            }
        }
        i++;
    }
}

static inline void UpdateActiveStreams(void) {
    int k;

    for (k = 0; k < 4; k++) {
        if (ClSound_ActiveStreams[k].handle != 0xffffffff && !ClStream_IsActive(ClSound_ActiveStreams[k].handle))
            ClSound_ActiveStreams[k].handle = 0xffffffff;
    }
}

void ClSound_Update(void) {
    if (ClSound_Initialized) {
        UpdateSoundEvents();
        ClSound_UpdateVoices();
        UpdateActiveStreams();
        ClStream_UpdateAll();
    }
}

extern int __OSCurrHeap;
extern void ClStream_Shutdown(void);
extern void sndQuit(void);
extern void ARReset(void);
extern void AIReset(void);
extern void OSFreeToHeap(int heap, void *ptr);

void ClSound_Shutdown(void) {
    int i;
    if (ClSound_Initialized) {
        ClStream_Shutdown();
        sndQuit();
        ARReset();
        AIReset();
        if (g_sndPoolData) {
            OSFreeToHeap(__OSCurrHeap, g_sndPoolData);
        }
        if (g_sndProjectData) {
            OSFreeToHeap(__OSCurrHeap, g_sndProjectData);
        }
        if (g_sndSampleDir) {
            OSFreeToHeap(__OSCurrHeap, g_sndSampleDir);
        }
        g_sndPoolData = 0;
        g_sndProjectData = 0;
        g_sndSampleDir = 0;
        for (i = 0; i < 32; i++) {
            g_soundVoices[i].id = -1;
            g_soundVoices[i].group = 0xff;
            g_soundVoices[i].category = 0xff;
            g_soundVoices[i].flags = 0;
        }
        ClSound_Initialized = 0;
        for (i = 0; i < 4; i++) {
            ClSound_ActiveStreams[i].id = -1;
        }
    }
}


/* Separate objects let MWCC retain the shared BSS base and subobject addresses. */
SoundEvent g_soundQueue[37];
static SND_AUX_REVERBHI ClSound_ReverbHI;
static SND_AUX_CHORUS ClSound_Chorus;
ClSoundVoice g_soundVoices[32];
ClStreamSlot ClSound_ActiveStreams[4];
extern unsigned char ClSound_Initialized, g_soundGameVolume, g_soundAttractVolume, g_soundAttractMode;
extern void *g_sndPoolData, *g_sndProjectData, *g_sndSampleDir;
extern void DebugPrintf(const char *, ...);
extern void *OSAllocFromHeap(int, unsigned long);
extern void OSFreeToHeap(int, void *);
extern unsigned int ARInit(unsigned int *, unsigned int);
extern void ARQInit(void);
extern void AIInit(void *);
extern int DVDLoad_WaitIfSamePage(unsigned int);
extern void DVDLoad_RecordOpStart(unsigned int);
extern void *memset(void *, int, unsigned long);
extern void ClStream_Init(void);
extern void ClStream_SetGameVolume(unsigned char);
extern void ClStream_SetAttractVolume(unsigned char);
extern void ClStream_SetAttractMode(unsigned char);

static inline void LoadSoundFile(const char *strings, unsigned int offset, void **output) {
    DVDFileInfo file;
    unsigned long size; /* u32 */
    int result;
    void *data = 0;
    unsigned int end;
    if (!DVDOpen(strings + offset, &file)) {
        DebugPrintf(strings + 0x3fbc, strings + offset);
    } else if (file.length == 0) {
        DebugPrintf(strings + 0x3fd8, strings + offset);
    } else {
        size = (file.length + 31) & ~31;
        data = OSAllocFromHeap(__OSCurrHeap, size);
        if (!data) {
            DebugPrintf(strings + 0x3ff8);
        } else {
            memset(data, 0xe0, size);
            end = file.startAddr + file.length - 1;
            DVDLoad_WaitIfSamePage(file.startAddr);
            result = DVDReadPrio(&file, data, size, 0, 2);
            DVDLoad_RecordOpStart(end);
            if (result <= 0) {
                DebugPrintf(strings + 0x401c, strings + offset);
                OSFreeToHeap(__OSCurrHeap, data);
                data = 0;
            } else DVDClose(&file);
        }
    }
    *output = data;
}
static inline void PrepareEffects(SND_AUX_REVERBHI *reverb, SND_AUX_CHORUS *chorus) {
        reverb->tempDisableFX = 0;
        reverb->time = 5.0f;
        reverb->preDelay = 0.1f;
        reverb->damping = 0.6f;
        reverb->coloration = 0.9f;
        reverb->crosstalk = 0.0f;
        reverb->mix = 0.5f;
        chorus->baseDelay = 15;
        chorus->variation = 0;
        chorus->period = 500;
        sndAuxCallbackPrepareReverbHI(reverb);
        sndAuxCallbackPrepareChorus(chorus);
}
static inline void ResetEvents(SoundEvent *events) {
    int i;
    for (i = 0; i < 37; i++) events[i].id = -1;
}
static inline void ResetStreams(ClStreamSlot *streams) {
    int i;
    for (i = 0; i < 4; i++) streams[i].id = -1;
}
void ClSound_InitSoundSystem(void) {
    const char *strings = (const char *)ClSound_rodata_80379100;
    void *samples;
    int i;
    unsigned int aramSize;
    if (!ClSound_Initialized) {
        DebugPrintf(strings + 0x3f64);
        ResetEvents(g_soundQueue);
        samples = 0;
        {
            SND_HOOKS hooks = s_soundHooks;
            aramSize = ARInit(g_aramBlockLengths, 2);
            DebugPrintf(strings + 0x3f90, aramSize);
            ARQInit();
            AIInit(0);
            sndSetHooks(&hooks);
            sndInit(64, 0, 64, 1, 0, 0xc00000);
            LoadSoundFile(strings, 0x3fac, &g_sndPoolData);
            if (!g_sndPoolData) goto fail;
            LoadSoundFile(strings, 0x4044, &g_sndProjectData);
            if (!g_sndProjectData) goto fail;
            LoadSoundFile(strings, 0x4054, &g_sndSampleDir);
            if (!g_sndSampleDir) goto fail;
            LoadSoundFile(strings, 0x4064, &samples);
            if (!samples) goto fail;
            for (i = 0; i < 22; i++) {
                int group = ((const int *)(strings + 0x3fc))[i];
                if (group >= 0) sndPushGroup(g_sndProjectData, (unsigned short)group, samples, g_sndSampleDir, g_sndPoolData);
            }
            OSFreeToHeap(__OSCurrHeap, samples);
            PrepareEffects(&ClSound_ReverbHI, &ClSound_Chorus);
            sndSetAuxProcessingCallbacks(0, sndAuxCallbackReverbHI, &ClSound_ReverbHI, 255, 0, sndAuxCallbackChorus, &ClSound_Chorus, 255, 0);
            sndVolume(127, 0, 255);
            for (i = 0; i < 32; i++) {
                g_soundVoices[i].id = -1;
                g_soundVoices[i].group = 255;
                g_soundVoices[i].category = 255;
                g_soundVoices[i].flags = 0;
            }
            ResetStreams(ClSound_ActiveStreams);
            ClStream_Init();
            ClStream_SetGameVolume(g_soundGameVolume);
            ClStream_SetAttractVolume(g_soundAttractVolume);
            ClStream_SetAttractMode(g_soundAttractMode);
            ClSound_Initialized = 1;
            return;
    fail:
            if (g_sndPoolData) OSFreeToHeap(__OSCurrHeap, g_sndPoolData);
            if (g_sndProjectData) OSFreeToHeap(__OSCurrHeap, g_sndProjectData);
            if (g_sndSampleDir) OSFreeToHeap(__OSCurrHeap, g_sndSampleDir);
            if (samples) OSFreeToHeap(__OSCurrHeap, samples);
            g_sndPoolData = 0;
            g_sndProjectData = 0;
            g_sndSampleDir = 0;
            ClSound_Initialized = 0;
        }
    }
}

/* ---- SoundHeap.c ---- */
/* The sound system's heap hooks: allocate from and free to the current OS heap. */
void SoundHeap_Free(void *ptr) {
    OSFreeToHeap(__OSCurrHeap, ptr);
}

void *SoundHeap_Alloc(unsigned long size) {
    return OSAllocFromHeap(__OSCurrHeap, size);
}

unsigned char ClampU8(unsigned char v, unsigned char lo, unsigned char hi) {
    if (v > hi) {
        return hi;
    }
    if (v < lo) {
        return lo;
    }
    return v;
}
