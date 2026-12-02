/* SoundMgr_Play (0x80192884): start a sound definition in a free voice slot,
 * restarting a voice that already plays the id and stopping same-group voices
 * for exclusive definitions, then queue the id. */
typedef struct SndDef {
    unsigned int effect;
    unsigned char group, mode, pad6[2];
    float nearDistance, farDistance;
    unsigned char volume, pad11;
    unsigned short pitch;
    unsigned char delay, category, pad16[2];
    unsigned int attributes;
} SndDef;

typedef struct SndSlot {
    unsigned int flags;
    unsigned int id;
    unsigned char group, pad9[3];
    unsigned int handle;
    unsigned char scale, volume, pan, surround;
    unsigned short pitch, speed;
    unsigned char category, delay, pad1a[2];
} SndSlot;

typedef struct SndQueue {
    unsigned int id;
    int state;
    int timer;
} SndQueue;

extern unsigned char ClSound_Initialized;
extern SndDef lbl_80379554[];
extern SndSlot g_soundVoices[32];
extern SndQueue g_soundQueue[37];

static inline void SndQueue_Stop(unsigned int id) {
    int i;
    for (i = 0; i < 37; i++) {
        if (g_soundQueue[i].id == 0xFFFFFFFF) break;
        if (id == g_soundQueue[i].id) {
            SndQueue *q;
            SndQueue *e;
            g_soundQueue[i].state = 3;
            g_soundQueue[i].timer = 0;
            q = g_soundQueue;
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

static inline int FindPlaying(SndSlot *slots, unsigned int id) {
    int i;
    for (i = 0; i < 32; i++) {
        if (id == slots[i].id && !(slots[i].flags & 6)) return i;
    }
    return -1;
}

static inline int FindQueued(unsigned int id) {
    int i;
    for (i = 0; i < 37; i++) {
        if (g_soundQueue[i].id == 0xFFFFFFFF) return -1;
        if (id == g_soundQueue[i].id) return i;
    }
    return -1;
}

static inline void QueuePush(unsigned int *pid) {
    unsigned int id = *pid;
    int i = FindQueued(id);
    if (i >= 0) {
        SndQueue *q = g_soundQueue;
        SndQueue *d = &q[i];
        for (; i < 36; i++, d++) { int k = i + 1; d->id = q[k].id; d->state = q[k].state; d->timer = q[k].timer; }
        g_soundQueue[36].id = 0xFFFFFFFF;
    }
    for (i = 0; i < 37; i++) {
        if (g_soundQueue[i].id == 0xFFFFFFFF) {
            g_soundQueue[i].id = id;
            g_soundQueue[i].state = 1;
            g_soundQueue[i].timer = 10;
            break;
        }
    }
}

static inline void SlotSetup(SndSlot *s, unsigned int id, SndDef *def) {
    s->id = id;
    s->group = def->group;
    s->category = def->category;
    s->handle = -1;
    s->scale = 0x80;
    s->volume = 0x7F;
    s->pan = 0x40;
    s->surround = 0x40;
    s->pitch = def->pitch;
    s->speed = 0x2000;
    s->delay = def->delay;
}

#pragma exceptions on
int SoundMgr_Play(unsigned int id) {
    unsigned int index;
    SndSlot *s;
    int i;
    SndSlot *slots;
    unsigned int variant;
    if (!ClSound_Initialized) return 0;
    index = id & ~0x78000000;
    variant = id & 0x78000000;
    if (index >= 490) return 0;
    slots = g_soundVoices;
    i = FindPlaying(slots, id);
    if (i >= 0) {
        if (g_soundVoices[i].delay != 0) return 1;
        SndQueue_Stop(g_soundVoices[i].id);
        g_soundVoices[i].flags = (g_soundVoices[i].flags & ~6) | 4;
    }
    if (lbl_80379554[index].mode == 2) {
        unsigned char *group = &lbl_80379554[index].group;
        s = slots;
        for (i = 0; i < 32; i++, s++) {
            if (s->id != 0xFFFFFFFF && s->group == *group &&
                variant == (s->id & 0x78000000) && !(s->flags & 6)) {
                SndQueue_Stop(s->id);
                s->flags = (s->flags & ~6) | 4;
            }
        }
    }
    for (i = 0; i < 32; i++) {
        if (slots->flags == 0) break;
        slots++;
    }
    if (i >= 32) return 0;
    {
        SndDef *def = &lbl_80379554[index];
        g_soundVoices[i].flags = ((def->attributes & 2) ? 0 : 0x200) | 0x11;
        SlotSetup(&g_soundVoices[i], id, def);
        if (g_soundVoices[i].pitch != 0x2000) g_soundVoices[i].flags |= 0x80;
        QueuePush(&g_soundVoices[i].id);
    }
    return 1;
}
#pragma exceptions reset
