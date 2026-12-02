/* SoundMgr_Play (0x80192884): start a sound request by id. */


typedef struct SoundDefInfo {
    u8 group;
    u8 type;
    u8 pad2[0x12 - 0x6];
    u16 x12;
    u8 x14;
    u8 x15;
    u8 pad16[2];
    u32 x18;
} SoundDefInfo;

typedef struct SoundDef {
    u32 x0;
    SoundDefInfo info;
} SoundDef;

typedef struct SoundInfo {
    u32 id;
    u8 group;
    u8 pad9[3];
    int xC;
    u8 x10;
    u8 x11;
    u8 x12;
    u8 x13;
    u16 x14;
    u16 x16;
    u8 x18;
    u8 x19;
    u8 pad1A[2];
} SoundInfo;

typedef struct SoundSlot {
    u32 flags;
    SoundInfo info;
} SoundSlot;

typedef struct SoundQueue {
    u32 id;
    int state;
    int timer;
} SoundQueue;

extern u8 ClSound_Initialized;
extern SoundDef lbl_80379554[];
extern SoundQueue g_soundQueue[];
extern SoundSlot g_soundVoices[];

static inline void SoundQueue_Stop(u32 id) {
    int i;
    for (i = 0; i < 37; i++) {
        if (g_soundQueue[i].id == 0xFFFFFFFF) break;
        if (id == g_soundQueue[i].id) {
            SoundQueue *q;
            SoundQueue *e;
            g_soundQueue[i].state = 3;
            g_soundQueue[i].timer = 0;
            q = g_soundQueue;
            e = &q[i];
            for (; i > 0; e--) {
                SoundQueue t;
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

static inline int SoundQueue_Find(SoundQueue *q, u32 id) {
    int i;
    for (i = 0; i < 37; i++) {
        if (q[i].id == 0xFFFFFFFF) return -1;
        if (id == q[i].id) return i;
    }
    return -1;
}

static inline void SoundQueue_Push(SoundQueue *q, SoundInfo *info) {
    u32 id = info->id;
    int i;

    i = SoundQueue_Find(q, id);
    if (i >= 0) {
        SoundQueue *p = &q[i];
        for (; i < 36; i++) {
            SoundQueue *n = &g_soundQueue[i + 1];
            p->id = n->id;
            p->state = n->state;
            p->timer = n->timer;
            p++;
        }
        g_soundQueue[36].id = 0xFFFFFFFF;
    }
    for (i = 0; i < 37; i++, q++) {
        if (q->id == 0xFFFFFFFF) {
            g_soundQueue[i].id = id;
            g_soundQueue[i].state = 1;
            g_soundQueue[i].timer = 10;
            break;
        }
    }
}

static inline int SoundSlot_Find(SoundSlot *s, u32 id) {
    int i;

    for (i = 0; i < 32; i++) {
        if (id == s[i].info.id && (s[i].flags & 6) == 0) {
            return i;
        }
    }
    return -1;
}

int SoundMgr_Play(u32 id);

/* --- extab (manual emit, .extab_user -> extab via objcopy) --- */
#pragma section R ".extab_user"
__declspec(section ".extab_user") static const unsigned char extab_SoundMgr_Play[8] = {
    0x20, 0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
};

/* --- extabindex (manual emit, .extabindex_user -> extabindex via objcopy) --- */
#pragma section R ".extabindex_user"
__declspec(section ".extabindex_user") static const struct { void *fn; unsigned int fn_size; void *extab; } extabindex_SoundMgr_Play = {
    (void *)&SoundMgr_Play, 0x00000680, (void *)extab_SoundMgr_Play
};

int SoundMgr_Play(u32 id) {
    SoundSlot *s;
    SoundDefInfo *info;
    int i;
    SoundSlot *slots;
    int j;
    u32 index;
    int slot;
    SoundDef *def;
    u32 category;

    if (ClSound_Initialized == 0) {
        return 0;
    }
    index = id & 0x87FFFFFF;
    category = id & 0x78000000;
    if (index >= 0x1EA) {
        return 0;
    }
    slots = g_soundVoices;
    slot = SoundSlot_Find(slots, id);
    if (slot >= 0) {
        if (g_soundVoices[slot].info.x19 != 0) {
            return 1;
        }
        SoundQueue_Stop(g_soundVoices[slot].info.id);
        g_soundVoices[slot].flags = (g_soundVoices[slot].flags & ~6) | 4;
    }
    if (lbl_80379554[index].info.type == 2) {
        info = &lbl_80379554[index].info;
        s = slots;
        for (j = 0; j < 32; j++, s++) {
            if (s->info.id != 0xFFFFFFFF && s->info.group == info->group &&
                category == (s->info.id & 0x78000000) && (s->flags & 6) == 0) {
                SoundQueue_Stop(s->info.id);
                s->flags = (s->flags & ~6) | 4;
            }
        }
    }
    for (i = 0; i < 32; i++, slots++) {
        if (slots->flags == 0) {
            break;
        }
    }
    if (i >= 32) {
        return 0;
    }
    g_soundVoices[i].flags = (((lbl_80379554[index].info.x18 >> 1) & 1) ? 0 : 0x200) | 0x11;
    g_soundVoices[i].info.id = id;
    g_soundVoices[i].info.group = lbl_80379554[index].info.group;
    g_soundVoices[i].info.x18 = lbl_80379554[index].info.x15;
    g_soundVoices[i].info.xC = -1;
    g_soundVoices[i].info.x10 = 0x80;
    g_soundVoices[i].info.x11 = 0x7F;
    g_soundVoices[i].info.x12 = 0x40;
    g_soundVoices[i].info.x13 = 0x40;
    g_soundVoices[i].info.x14 = lbl_80379554[index].info.x12;
    g_soundVoices[i].info.x16 = 0x2000;
    g_soundVoices[i].info.x19 = lbl_80379554[index].info.x14;
    if (g_soundVoices[i].info.x14 != 0x2000) {
        g_soundVoices[i].flags |= 0x80;
    }
    SoundQueue_Push(g_soundQueue, &g_soundVoices[i].info);
    return 1;
}
