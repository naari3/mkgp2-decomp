#include "game/types/bitfields.h"
#include "game/types/PlayerData.h"
/* clsound voice/listener unit, .text 0x801913B0..0x801933D0, merged from the
 * over-split per-function files (fn_801913B0 needs the listener pool that
 * ClSound_Calc3DParams owns: .data 0x80495F20..0x80495F48). */
#define lbl_80495F20 lbl_80495F20_hdr
#include "game/clsound_spatial_private.h"
#undef lbl_80495F20
static ClSoundVec lbl_80495F20 = {0.0f, 0.0f, 0.0f};
static ClSoundVec lbl_80495F2C = {0.0f, 0.0f, 0.0f};
typedef struct FogEye { ClSoundVec pos; float w; } FogEye;
static FogEye lbl_80495F38 = {{0.0f, 0.0f, 0.0f}, 0.0f};

/* ==== game/clsound/fn_801913B0.c (0x801913B0) ==== */
#pragma exceptions on
int fn_801913B0(int index, const ClSoundVec* position) {
    unsigned int sound_id;
    const ClSoundDef* definition;
    ClSoundVec delta;
    float near_distance, far_distance, distance;
    int volume, pan, surround;
    sound_id = ClSound_InitSoundSystem_bss_80678378[index].id & ~0x78000000;
    definition = &lbl_80379554[sound_id];
    near_distance = definition->near_distance;
    far_distance = definition->far_distance;
    Vec3_Subtract(position, &lbl_80495F38.pos, &delta);
    distance = Vec3_Magnitude(&delta);
    if (distance >= far_distance) { volume=0; surround=pan=64; }
    else {
        if (distance <= near_distance) volume=127;
        else volume=(int)(lbl_806D9514-lbl_806D9514*((distance-near_distance)/(far_distance-near_distance)));
        distance=Vec3_Dot(&delta, &lbl_80495F20);
        if (distance >= near_distance) pan=0;
        else if (distance <= -near_distance) pan=127;
        else pan=(int)(lbl_806D9518-lbl_806D951C*(distance/near_distance));
        distance=Vec3_Dot(&delta, &lbl_80495F2C);
        if (distance >= near_distance) surround=127;
        else if (distance <= -near_distance) surround=0;
        else surround=(int)(lbl_806D9518+lbl_806D951C*(distance/near_distance));
    }
    if ((unsigned char)volume != ClSound_InitSoundSystem_bss_80678378[index].volume) { ClSound_InitSoundSystem_bss_80678378[index].volume=volume; ClSound_InitSoundSystem_bss_80678378[index].flags |= 0x10; }
    if ((unsigned char)pan != ClSound_InitSoundSystem_bss_80678378[index].pan) { ClSound_InitSoundSystem_bss_80678378[index].pan=pan; ClSound_InitSoundSystem_bss_80678378[index].flags |= 0x20; }
    if ((unsigned char)surround != ClSound_InitSoundSystem_bss_80678378[index].surround) { ClSound_InitSoundSystem_bss_80678378[index].surround=surround; ClSound_InitSoundSystem_bss_80678378[index].flags |= 0x40; }
    return 1;
}

#pragma exceptions reset

/* ==== game/clsound/fn_801915DC.c (0x801915DC) ==== */
#define lbl_80379554 lbl_80379554_p1
#pragma exceptions off
typedef struct Entry {
    unsigned char pad[0x10];
    unsigned char val;
    unsigned char pad2[0xb];
} Entry;
extern Entry lbl_80379554[];

unsigned char fn_801915DC(int i) {
    return lbl_80379554[i].val;
}
#pragma exceptions reset
#undef lbl_80379554

/* ==== game/clsound/fn_801915F4.c (0x801915F4) ==== */
#pragma exceptions off
/* The slot of a playing sound id, or -1 (stopped or stopping slots skipped). */
static inline int FindSlot(unsigned int id) {
    int i;
    for (i = 0; i < 32; i++) {
        if (id == ClSound_InitSoundSystem_bss_80678378[i].id && !(ClSound_InitSoundSystem_bss_80678378[i].flags & 6)) {
            return i;
        }
    }
    return -1;
}

extern unsigned char ClSound_Initialized;

int ClSound_SetPitch(unsigned int id, unsigned short vol) {
    int i;
    if (!ClSound_Initialized) {
        return 1;
    }
    i = FindSlot(id);
    if (i >= 0) {
        if (vol != ClSound_InitSoundSystem_bss_80678378[i].pitch) {
            ClSound_InitSoundSystem_bss_80678378[i].pitch = vol;
            ClSound_InitSoundSystem_bss_80678378[i].flags |= 0x80;
        }
        return 1;
    }
    return 1;
}
#pragma exceptions reset

/* ==== game/clsound/fn_801916FC.c (0x801916FC) ==== */
#pragma exceptions off
extern unsigned char ClSound_Initialized;

int ClSound_SetSurround(unsigned int id, unsigned char vol) {
    int i;
    if (!ClSound_Initialized) {
        return 1;
    }
    i = FindSlot(id);
    if (i >= 0) {
        if (vol != ClSound_InitSoundSystem_bss_80678378[i].surround) {
            ClSound_InitSoundSystem_bss_80678378[i].surround = vol;
            ClSound_InitSoundSystem_bss_80678378[i].flags |= 0x40;
        }
        return 1;
    }
    return 1;
}
#pragma exceptions reset

/* ==== game/clsound/fn_80191804.c (0x80191804) ==== */
#pragma exceptions off
extern unsigned char ClSound_Initialized;

int ClSound_SetPan(unsigned int id, unsigned char vol) {
    int i;
    if (!ClSound_Initialized) {
        return 1;
    }
    i = FindSlot(id);
    if (i >= 0) {
        if (vol != ClSound_InitSoundSystem_bss_80678378[i].pan) {
            ClSound_InitSoundSystem_bss_80678378[i].pan = vol;
            ClSound_InitSoundSystem_bss_80678378[i].flags |= 0x20;
        }
        return 1;
    }
    return 1;
}
#pragma exceptions reset

/* ==== game/clsound/fn_8019190C.c (0x8019190C) ==== */
#pragma exceptions off
extern unsigned char ClSound_Initialized;

int ClSound_SetVolume(unsigned int id, unsigned char vol) {
    int i;
    if (!ClSound_Initialized) {
        return 1;
    }
    i = FindSlot(id);
    if (i >= 0) {
        if (vol != ClSound_InitSoundSystem_bss_80678378[i].volume) {
            ClSound_InitSoundSystem_bss_80678378[i].volume = vol;
            ClSound_InitSoundSystem_bss_80678378[i].flags |= 0x10;
        }
        return 1;
    }
    return 1;
}
#pragma exceptions reset

/* ==== game/clsound/fn_80191A14.c (0x80191A14) ==== */
#pragma exceptions on
extern unsigned char ClSound_Initialized;
extern float Saturate_Double(float v, float lo, float hi);
extern const float lbl_806D9508;
extern const float lbl_806D950C;
extern const float lbl_806D9510;

static inline void SetVol(int i, unsigned char vol) {
    if (vol != ClSound_InitSoundSystem_bss_80678378[i].scale) {
        ClSound_InitSoundSystem_bss_80678378[i].scale = vol;
        ClSound_InitSoundSystem_bss_80678378[i].flags |= 0x10;
    }
}

int ClSound_SetVolumeScale(unsigned int id, float f) {
    int i;
    if (!ClSound_Initialized) {
        return 1;
    }
    i = FindSlot(id);
    if (i >= 0) {
        SetVol(i, lbl_806D9508 * Saturate_Double(f, lbl_806D950C, lbl_806D9510));
        return 1;
    }
    return 1;
}
#pragma exceptions reset

/* ==== game/clsound/fn_80191B5C.c (0x80191B5C) ==== */
#define Vec3_Subtract Vec3_Subtract_p7
#define lbl_80495F38 (*(Vec3 *)&lbl_80495F38)
#define fn_801913B0 fn_801913B0_ext1
extern int fn_801913B0(int slot, void *pos);
#pragma exceptions on
#pragma use_lmw_stmw on
typedef struct Vec3 { float x, y, z; } Vec3;
extern unsigned char ClSound_Initialized;

extern void Vec3_Subtract(Vec3 *a, Vec3 *b, Vec3 *out);
extern float PSVECSquareMag(Vec3 *v);


int ClSound_SetPosNearest(unsigned int id, Vec3 *pts, int n) {
    int slot;
    int best;
    int i;
    float bestD;
    float d;
    Vec3 diff;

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
            Vec3_Subtract(&pts[i], &lbl_80495F38, &diff);
            d = PSVECSquareMag(&diff);
            if (best < 0) {
                bestD = d;
                best = i;
            } else if (d < bestD) {
                best = i;
                bestD = d;
            }
        }
        return fn_801913B0(slot, &pts[best]);
    }
    return 1;
}
#pragma use_lmw_stmw reset
#pragma exceptions reset
#undef Vec3_Subtract
#undef lbl_80495F38
#undef fn_801913B0

/* ==== game/clsound/fn_80191CF4.c (0x80191CF4) ==== */
#define Vec3 Vec3_p8
#define fn_801913B0 fn_801913B0_ext2
extern int fn_801913B0(int slot, void *pos);
#pragma exceptions on
typedef struct Vec3 { float x, y, z; } Vec3;
extern unsigned char ClSound_Initialized;


int ClSound_SetPos(unsigned int id, Vec3 *pos) {
    int i;
    if (!ClSound_Initialized) {
        return 1;
    }
    if (pos == 0) {
        return 0;
    }
    i = FindSlot(id);
    if (i >= 0) {
        return fn_801913B0(i, pos);
    }
    return 1;
}
#pragma exceptions reset
#undef Vec3
#undef fn_801913B0

/* ==== game/clsound/fn_80191DF8.c (0x80191DF8) ==== */
#define Vec3 Vec3_p9
#define fn_801913B0 fn_801913B0_ext3
extern int fn_801913B0(int slot, void *pos);
#pragma exceptions on
typedef struct Vec3 { float x, y, z; } Vec3;
extern unsigned char ClSound_Initialized;
extern const Vec3 lbl_8037CEC4;


int ClSound_SetPosXYZ(unsigned int id, float x, float y, float z) {
    int i;
    Vec3 v;
    if (!ClSound_Initialized) {
        return 1;
    }
    v = lbl_8037CEC4;
    v.x = x;
    v.y = y;
    v.z = z;
    i = FindSlot(id);
    if (i >= 0) {
        return fn_801913B0(i, &v);
    }
    return 1;
}
#pragma exceptions reset
#undef Vec3
#undef fn_801913B0

/* ==== game/clsound/fn_80191F1C.c (0x80191F1C) ==== */
#pragma exceptions off
extern unsigned char ClSound_Initialized;

int fn_80191F1C(unsigned int id) {
    int i;
    if (!ClSound_Initialized) {
        return 0;
    }
    i = FindSlot(id);
    if (i >= 0 && ClSound_InitSoundSystem_bss_80678378[i].delay) {
        return 0;
    }
    return 1;
}
#pragma exceptions reset

/* ==== game/clsound/fn_80192010.c (0x80192010) ==== */
#pragma exceptions off

int ClSound_IsActive(unsigned int id) {
    if (FindSlot(id) >= 0) {
        return 1;
    }
    return 0;
}
#pragma exceptions reset

/* ==== game/clsound/fn_801920D4.c (0x801920D4) ==== */
#define ClSound_InitSoundSystem_bss_80677F40 lbl_80677F40_p12
#pragma exceptions on
typedef struct SndQueue {
    unsigned int id;
    int state;
    int timer;
} SndQueue;

extern unsigned char ClSound_Initialized;
extern SndQueue ClSound_InitSoundSystem_bss_80677F40[37];

static inline void SndQueue_Stop(unsigned int id) {
    int i;
    for (i = 0; i < 37; i++) {
        if (ClSound_InitSoundSystem_bss_80677F40[i].id == 0xFFFFFFFF) break;
        if (id == ClSound_InitSoundSystem_bss_80677F40[i].id) {
            SndQueue *q;
            SndQueue *e;
            ClSound_InitSoundSystem_bss_80677F40[i].state = 3;
            ClSound_InitSoundSystem_bss_80677F40[i].timer = 0;
            q = ClSound_InitSoundSystem_bss_80677F40;
            e = &q[i];
            for (; i > 0; e--) {
                SndQueue t;
                int k;
                if (e[-1].state == 3) break;
                k = i - 1;
                t = *e;
                i--;
                e->id = q[k].id;
                e->state = q[k].state;
                e->timer = q[k].timer;
                q[k] = t;
            }
            break;
        }
    }
}

int fn_801920D4(void) {
    int i;
    if (!ClSound_Initialized) return 1;
    for (i = 0; i < 32; i++) {
        ClSoundVoice *s = &ClSound_InitSoundSystem_bss_80678378[i];
        if (s->id != 0xFFFFFFFF && !(s->flags & 6)) {
            SndQueue_Stop(s->id);
            s->flags = (s->flags & ~6) | 4;
        }
    }
    return 1;
}
#pragma exceptions reset
#undef ClSound_InitSoundSystem_bss_80677F40

/* ==== game/clsound/fn_80192208.c (0x80192208) ==== */
#pragma exceptions on
typedef struct SoundQueueEntry {
    unsigned int id;
    int state;
    int timer;
} SoundQueueEntry;

extern unsigned char ClSound_Initialized;
extern SoundQueueEntry ClSound_InitSoundSystem_bss_80677F40[37];

static inline void SoundQueue_Stop(unsigned int id) {
    int i;
    for (i = 0; i < 37; i++) {
        if (ClSound_InitSoundSystem_bss_80677F40[i].id == 0xFFFFFFFF) break;
        if (id == ClSound_InitSoundSystem_bss_80677F40[i].id) {
            SoundQueueEntry *q;
            SoundQueueEntry *e;
            ClSound_InitSoundSystem_bss_80677F40[i].state = 3;
            ClSound_InitSoundSystem_bss_80677F40[i].timer = 0;
            q = ClSound_InitSoundSystem_bss_80677F40;
            e = &q[i];
            for (; i > 0; e--) {
                SoundQueueEntry t;
                int k;
                if (e[-1].state == 3) break;
                k = i - 1;
                t = *e;
                i--;
                e->id = q[k].id;
                e->state = q[k].state;
                e->timer = q[k].timer;
                q[k] = t;
            }
            break;
        }
    }
}

int fn_80192208(unsigned int group) {
    int i;
    if (!ClSound_Initialized) return 1;
    for (i = 0; i < 32; i++) {
        ClSoundVoice *s = &ClSound_InitSoundSystem_bss_80678378[i];
        if (s->id != 0xFFFFFFFF && group == s->group && !(s->flags & 6)) {
            SoundQueue_Stop(s->id);
            s->flags = (s->flags & ~6) | 4;
        }
    }
    return 1;
}
#pragma exceptions reset

/* ==== game/clsound/fn_80192348.c (0x80192348) ==== */
#define ClSound_InitSoundSystem_bss_80677F40 lbl_80677F40_p14
#pragma exceptions on
typedef struct Voice {
    unsigned int handle;
    int state;
    int x8;
} Voice;

extern unsigned char ClSound_Initialized;
extern Voice ClSound_InitSoundSystem_bss_80677F40[37];


static inline void ReleaseVoice(unsigned int h) {
    Voice *e;
    int i;
    for (i = 0; i < 37; i++) {
        if (ClSound_InitSoundSystem_bss_80677F40[i].handle == -1) break;
        if (h == ClSound_InitSoundSystem_bss_80677F40[i].handle) {
            Voice *q;
            ClSound_InitSoundSystem_bss_80677F40[i].state = 3;
            ClSound_InitSoundSystem_bss_80677F40[i].x8 = 0;
            q = ClSound_InitSoundSystem_bss_80677F40;
            e = &q[i];
            for (; i > 0; e--) {
                Voice t;
                int k;
                if (e[-1].state == 3) break;
                k = i - 1;
                t = *e;
                i--;
                e->handle = q[k].handle;
                e->state = q[k].state;
                e->x8 = q[k].x8;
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
        ReleaseVoice(ClSound_InitSoundSystem_bss_80678378[i].id);
        ClSound_InitSoundSystem_bss_80678378[i].flags = (ClSound_InitSoundSystem_bss_80678378[i].flags & ~6) | 4;
    }
    return 1;
}
#pragma exceptions reset
#undef ClSound_InitSoundSystem_bss_80677F40

/* ==== game/clsound/fn_80192514.c (0x80192514) ==== */
#define SndQueue SndQueue_p15
#define SndQueue_Stop SndQueue_Stop_p15
#define ClSound_InitSoundSystem_bss_80677F40 lbl_80677F40_p15
#pragma exceptions on
typedef struct SndQueue {
    unsigned int id;
    int state;
    int timer;
} SndQueue;

extern unsigned char ClSound_Initialized;
extern SndQueue ClSound_InitSoundSystem_bss_80677F40[37];

static inline void SndQueue_Stop(unsigned int id) {
    int i;
    for (i = 0; i < 37; i++) {
        if (ClSound_InitSoundSystem_bss_80677F40[i].id == 0xFFFFFFFF) break;
        if (id == ClSound_InitSoundSystem_bss_80677F40[i].id) {
            SndQueue *q;
            SndQueue *e;
            ClSound_InitSoundSystem_bss_80677F40[i].state = 3;
            ClSound_InitSoundSystem_bss_80677F40[i].timer = 0;
            q = ClSound_InitSoundSystem_bss_80677F40;
            e = &q[i];
            for (; i > 0; e--) {
                SndQueue t;
                int k;
                if (e[-1].state == 3) break;
                k = i - 1;
                t = *e;
                i--;
                e->id = q[k].id;
                e->state = q[k].state;
                e->timer = q[k].timer;
                q[k] = t;
            }
            break;
        }
    }
}

extern unsigned char fn_80194158(int a, int b, int c);

int fn_80192514(unsigned int group, int a) {
    int i;
    unsigned int v;
    if (!ClSound_Initialized) return 1;
    v = fn_80194158(a, 1, 7) << 11;
    for (i = 0; i < 32; i++) {
        ClSoundVoice *s = &ClSound_InitSoundSystem_bss_80678378[i];
        if (s->id != 0xFFFFFFFF && group == s->group && !(s->flags & 6)) {
            SndQueue_Stop(s->id);
            s->flags = v | ((s->flags & ~6) | 2);
        }
    }
    return 1;
}
#pragma exceptions reset
#undef SndQueue
#undef SndQueue_Stop
#undef ClSound_InitSoundSystem_bss_80677F40

/* ==== game/clsound/fn_80192688.c (0x80192688) ==== */
#define fn_80194158 fn_80194158_p16
#define ClSound_InitSoundSystem_bss_80677F40 lbl_80677F40_p16
#pragma exceptions on
typedef struct SndPrio {
    unsigned int id;
    int state;
    int x;
} SndPrio;

extern unsigned char ClSound_Initialized;
extern SndPrio ClSound_InitSoundSystem_bss_80677F40[37];
extern unsigned char fn_80194158(unsigned char v, unsigned char lo, unsigned char hi);

static inline void TouchPrio(unsigned int id) {
    SndPrio *e;
    int i;
    for (i = 0; i < 37; i++) {
        if (ClSound_InitSoundSystem_bss_80677F40[i].id == -1) break;
        if (id == ClSound_InitSoundSystem_bss_80677F40[i].id) {
            SndPrio *q;
            ClSound_InitSoundSystem_bss_80677F40[i].state = 3;
            ClSound_InitSoundSystem_bss_80677F40[i].x = 0;
            q = ClSound_InitSoundSystem_bss_80677F40;
            e = &q[i];
            for (; i > 0; e--) {
                SndPrio t;
                int k;
                if (e[-1].state == 3) break;
                k = i - 1;
                t = *e;
                i--;
                e->id = q[k].id;
                e->state = q[k].state;
                e->x = q[k].x;
                q[k] = t;
            }
            break;
        }
    }
}

int fn_80192688(unsigned int id, unsigned char v) {
    int slot;
    unsigned char c;
    if (!ClSound_Initialized) {
        return 1;
    }
    slot = FindSlot(id);
    c = fn_80194158(v, 1, 7);
    if (slot >= 0) {
        TouchPrio(ClSound_InitSoundSystem_bss_80678378[slot].id);
        ClSound_InitSoundSystem_bss_80678378[slot].flags = (c << 11) | ((ClSound_InitSoundSystem_bss_80678378[slot].flags & ~6) | 2);
    }
    return 1;
}
#pragma exceptions reset
#undef fn_80194158
#undef ClSound_InitSoundSystem_bss_80677F40

/* ==== game/SoundMgr_Play.c (0x80192884) ==== */
#pragma exceptions on

extern SoundQueueEntry ClSound_InitSoundSystem_bss_80677F40[37];

#define SP_DEFS lbl_80379554
#define SP_QUEUE ClSound_InitSoundSystem_bss_80677F40
#define SP_SLOTS ClSound_InitSoundSystem_bss_80678378

/* fakematch (permuter): keeping the queue cursor in the caller gives the
 * two inlined queue searches their original register assignments.
 * natural: give each helper its own cursor over the sound queue. */
static inline void StopExistingVoice(unsigned int id, SoundQueueEntry **cursor) {
    SoundQueueEntry *e;
    SoundQueueEntry *prev;
    int i;
    for (i = 0; i < 37; i++) {
        if (SP_QUEUE[i].id == 0xFFFFFFFF) break;
        if (id == SP_QUEUE[i].id) {
            SP_QUEUE[i].state = 3;
            SP_QUEUE[i].timer = 0;
            *cursor = SP_QUEUE;
            e = &(*cursor)[i];
            for (; i > 0; e--) {
                SoundQueueEntry t;
                int k;
                if (e[-1].state == 3) break;
                k = i - 1;
                prev = &(*cursor)[k];
                t = *e;
                i--;
                e->id = prev->id;
                e->state = prev->state;
                e->timer = prev->timer;
                *prev = t;
            }
            break;
        }
    }
}

static inline int SoundQueue_Find(SoundQueueEntry *q, unsigned int id) {
    unsigned int itemId;
    SoundQueueEntry *entry;
    int i;
    for (entry = q, i = 0; i < 37; ++entry, i++) {
        itemId = entry->id;
        if (itemId == 0xFFFFFFFF) return -1;
        if (id == itemId) return i;
    }
    return -1;
}

static inline void SoundQueue_RemoveAt(int found) {
    SoundQueueEntry *dst;
    SoundQueueEntry *src;
    int i = found;
    dst = &SP_QUEUE[i];
    for (; i < 36; i++) {
        src = &SP_QUEUE[i + 1];
        dst->id = src->id;
        dst->state = src->state;
        dst->timer = src->timer;
        dst++;
    }
    SP_QUEUE[36].id = 0xFFFFFFFF;
}

static inline void SoundQueue_Push(SoundQueueEntry **cursor, const unsigned int *voiceId) {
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
            SP_QUEUE[i].timer = 10;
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
    SoundQueueEntry *queue;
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
#pragma exceptions reset

/* ==== game/clsound/fn_80192F04.c (0x80192F04) ==== */
#pragma exceptions on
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
    near_distance = lbl_80379554[id].near_distance;
    far_distance = lbl_80379554[id].far_distance;
    Vec3_Subtract(position, &lbl_80495F38.pos, &delta);
    distance = Vec3_Magnitude(&delta);
    if (distance >= far_distance) {
        if (volume) *volume = 0;
        if (pan) *pan = 64;
        if (surround) *surround = 64;
    } else {
        if (volume) {
            if (distance <= near_distance) *volume = 127;
            else *volume = (int)(lbl_806D9514 - lbl_806D9514 * ((distance-near_distance)/(far_distance-near_distance)));
        }
        if (pan) {
            distance = Vec3_Dot(&delta, &lbl_80495F20);
            if (distance >= near_distance) *pan = 0;
            else if (distance <= -near_distance) *pan = 127;
            else *pan = (int)(lbl_806D9518 - lbl_806D951C*(distance/near_distance));
        }
        if (surround) {
            distance = Vec3_Dot(&delta, &lbl_80495F2C);
            if (distance >= near_distance) *surround = 127;
            else if (distance <= -near_distance) *surround = 0;
            else *surround = (int)(lbl_806D9518 + lbl_806D951C*(distance/near_distance));
        }
    }
    return 1;
}

extern unsigned char lbl_806D16C0;

#pragma exceptions off
void fn_80193134(unsigned char v) {
    int i;
    if (lbl_806D16C0 == v) {
        return;
    }
    lbl_806D16C0 = v;
    for (i = 0; i < 32; i++) {
        if (ClSound_InitSoundSystem_bss_80678378[i].id != -1) {
            ClSound_InitSoundSystem_bss_80678378[i].flags |= (lbl_80379554[ClSound_InitSoundSystem_bss_80678378[i].id & ~0x78000000].attributes & 2) ? 0 : 0x200;
        }
    }
}
#pragma exceptions reset

/* WeatherSystem_PickVariant: forced id -1 consults the card flag and the
 * player data, 0..4 pick clear/cloudy/overcast/rain/thunder. */
extern unsigned char Sci2Card_GetByteFlag1224(void);
extern PlayerData g_playerData;

#pragma exceptions on
unsigned char WeatherSystem_PickVariant(int forcedId) {
    if (forcedId < 0) {
        if ((Sci2Card_GetByteFlag1224() & 0xFF) == 0) {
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
#pragma exceptions reset

#pragma exceptions off
int fn_801932F8(void) {
    return 90;
}
#pragma exceptions reset

extern void *GetCourseScene3D(void);
extern float *CObj_GetViewMatrix_Cached(void *cobj);
extern void CObj_LoadProjMatrix(void *cobj, ClSoundVec *pos);
void Fog_UpdateFromCourseScene3D(void) {
    if (GetCourseScene3D()) {
        float *m = CObj_GetViewMatrix_Cached(GetCourseScene3D());
        lbl_80495F20.x = m[0];
        lbl_80495F20.y = m[4];
        lbl_80495F20.z = m[8];
        lbl_80495F2C.x = m[2];
        lbl_80495F2C.y = m[6];
        lbl_80495F2C.z = m[10];
        CObj_LoadProjMatrix(GetCourseScene3D(), &lbl_80495F38.pos);
        lbl_80495F38.pos.x += 50.0f * lbl_80495F2C.x;
        lbl_80495F38.pos.y += 50.0f * lbl_80495F2C.y;
        lbl_80495F38.pos.z += 50.0f * lbl_80495F2C.z;
    }
}
#pragma exceptions reset

