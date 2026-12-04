/* ---- AnimState_GetTotalWeight.c ---- */
/* AnimState accessors (0x800AE71C..0x800AE854): two empty stubs, the
 * per-axis product of the four layer scales, the product of the four layer
 * alphas, and the global-scale / timer setters. */

#include "game/types/AnimVec3.h"

#include "game/types/AnimState.h"

float AnimState_GetTotalWeight(AnimState *self)
{
    return self->d[3] * (self->d[2] * (self->d[0] * self->d[1]));
}

float AnimState_GetTotalScaleZ(AnimState *self)
{
    return self->scale[3].z * (self->scale[2].z * (self->scale[0].z * self->scale[1].z));
}

float AnimState_GetTotalScaleY(AnimState *self)
{
    return self->scale[3].y * (self->scale[2].y * (self->scale[0].y * self->scale[1].y));
}

float AnimState_GetTotalScaleX(AnimState *self)
{
    return self->scale[3].x * (self->scale[2].x * (self->scale[0].x * self->scale[1].x));
}

void AnimState_SetGlobalScale(AnimState *self, float scale)
{
    self->weight = scale;
}

void AnimState_SetEnabledTimers(AnimState *self, float t)
{
    int i;

    for (i = 0; i < 8; i++) {
        if (self->timerOn[i]) {
            self->timer[i] = t;
            self->timerOn[i] = 1;
        }
    }
}

/* ---- AnimState.c ---- */
#pragma push
#pragma exceptions on
#pragma use_lmw_stmw on
#pragma auto_inline off
#include "game/AnimState_Step_private.h"
#include "game/types/Vec.h"
#include "game/types/AnimEntry.h"
#include "game/types/AnimState.h"
#include "game/types/AnimVec3.h"
#include "game/types/c_region.h"
#include "game/types/size_t.h"

/* AnimState (0x800AE854..0x800AF088): keyframed parameter tracks.
 * Step, Init and all owned sections match (objdiff, 2026-11-09).
 * The counter initializer emits Init's templates before Step's. The entry
 * walker keeps its stream offset separate from the caller's track/scalar
 * counters, preserving the original zero sharing and counter initialization.
 */

extern float BuildOrientationFromYaw(float yaw);

static inline void AnimState_InitCounters(AnimCounter *a, AnimCounter *b, AnimCounter *c)
{
    AnimCounter av = {{0}};
    AnimCounter bv = {{0}};
    AnimCounter cv = {{0}};
    *a = av;
    *b = bv;
    *c = cv;
}

static inline void AnimState_Apply(AnimState *s, AnimEntry *e, char type,
                                   signed char key, float t, signed char *a,
                                   signed char *b, signed char *c, signed char *j)
{
    float v;
    if (t == 0.0f) {
        v = ((float *)e->data)[key];
    } else {
        v = ((float *)e->data)[key] + t * (((float *)e->data)[key + 1] - ((float *)e->data)[key]);
    }
    switch ((signed char)type) {
    case 2:
        s->pos[a[0]++].x = v;
        break;
    case 3:
        s->pos[a[1]++].y = v;
        break;
    case 4:
        s->pos[a[2]++].z = v;
        break;
    case 5:
        s->rot[b[0]++].x = BuildOrientationFromYaw(v);
        break;
    case 6:
        s->rot[b[1]++].y = BuildOrientationFromYaw(v);
        break;
    case 7:
        s->rot[b[2]++].z = BuildOrientationFromYaw(v);
        break;
    case 8:
        s->scale[c[0]++].x = v;
        break;
    case 9:
        s->scale[c[1]++].y = v;
        break;
    case 10:
        s->scale[c[2]++].z = v;
        break;
    case 11:
        s->d[(*j)++] = v;
        break;
    }
}

int AnimState_Step(AnimState *s)
{
    signed char i;
    signed char j;
    signed char key;
    signed char res;
    int k;
    AnimEntry *e;
    signed char n;
    int m;
    float t;
    int *data;

    if (s->entries == 0) {
        return 0;
    }
    {
    signed char a[3] = {0};
    signed char b[3] = {0};
    signed char c[3] = {0};

    e = s->entries;
    k = 0;
    i = 0;
    j = 0;
    res = -1;
    while (e->type != 13) {
        if ((signed char)e->type == 0) {
            switch (s->timerOn[i]) {
            case 0:
                t = 0.0f;
                key = 0;
                break;
            case 2:
                t = 0.0f;
                key = s->keyCount[i] - 1;
                break;
            case 1:
                s->timer[i] += s->weight;
                n = s->keyCount[i];
                for (m = 0; m < n; m++) {
                    if ((float)((int *)e->data)[m] <= s->timer[i]) {
                        key = m;
                    }
                }
                if (n - 1 <= key) {
                    t = 0.0f;
                    if (s->lastKey[i] == -2) {
                        s->timerOn[i] = 3;
                    } else {
                        s->timerOn[i] = 2;
                    }
                } else {
                    int first;
                    data = (int *)e->data;
                    first = data[key];
                    t = (s->timer[i] - (float)first) * (1.0f / (float)(data[key + 1] - first));
                }
                break;
            case 3:
                s->timerOn[i] = 1;
                key = 0;
                t = s->timer[i] = 0.0f;
                break;
            }
            if (res == -1) {
                if (*(char *)&s->timerOn[i] == 1) {
                    res = 0;
                } else {
                    res = 1;
                }
            }
            i++;
        }
        if (i == 0) {
            switch ((signed char)e->type) {
            case 2:
                a[0]++;
                break;
            case 3:
                a[1]++;
                break;
            case 4:
                a[2]++;
                break;
            case 5:
                b[0]++;
                break;
            case 6:
                b[1]++;
                break;
            case 7:
                b[2]++;
                break;
            case 8:
                c[0]++;
                break;
            case 9:
                c[1]++;
                break;
            case 10:
                c[2]++;
                break;
            case 11:
                j++;
                break;
            }
        } else if ((signed char)e->type != 12) {
            if ((signed char)e->type == 1) {
                s->current = ((int *)e->data)[key];
            } else {
                AnimState_Apply(s, e, e->type, key, t, a, b, c, &j);
            }
        }
        k++;
        /* Keep address arithmetic in the stream's 32-bit address domain. */
        e = (AnimEntry *)((unsigned int)s->entries + k * sizeof(AnimEntry));
    }
    }
    return res != 0;
}

static inline void AnimState_InitEntries(AnimState *s, AnimEntry *entries,
                                         signed char *n, signed char *j)
{
    AnimEntry *e;
    int k;
    AnimCounter c, b, a;

    k = 0;
    AnimState_InitCounters(&a, &b, &c);

    e = entries;
    while (e->type != 13) {
        switch ((signed char)e->type) {
        case 0:
            for (s->keyCount[*n] = 0;
                 ((int *)e->data)[s->keyCount[*n]] != -1 && ((int *)e->data)[s->keyCount[*n]] != -2;
                 s->keyCount[*n]++) {
            }
            s->lastKey[*n] = ((int *)e->data)[s->keyCount[*n]];
            s->timerOn[*n] = 1;
            (*n)++;
            break;
        case 1:
            s->current = *(int *)e->data;
            break;
        case 2:
            s->pos[a.v[0]++].x = *(float *)e->data;
            break;
        case 3:
            s->pos[a.v[1]++].y = *(float *)e->data;
            break;
        case 4:
            s->pos[a.v[2]++].z = *(float *)e->data;
            break;
        case 5:
            s->rot[b.v[0]++].x = *(float *)e->data;
            break;
        case 6:
            s->rot[b.v[1]++].y = *(float *)e->data;
            break;
        case 7:
            s->rot[b.v[2]++].z = *(float *)e->data;
            break;
        case 8:
            s->scale[c.v[0]++].x = *(float *)e->data;
            break;
        case 9:
            s->scale[c.v[1]++].y = *(float *)e->data;
            break;
        case 10:
            s->scale[c.v[2]++].z = *(float *)e->data;
            break;
        case 11:
            s->d[(*j)++] = *(float *)e->data;
            break;
        case 12:
            s->value4 = (int)e->data;
            break;
        }
        k += sizeof(AnimEntry);
        e = (AnimEntry *)((unsigned int)entries + k);
    }
}

void AnimState_Init(AnimState *s, AnimEntry *entries)
{
    int i;

    s->entries = entries;
    s->value4 = 0;
    for (i = 0; i < 8; i++) {
        s->timer[i] = 0.0f;
        s->keyCount[i] = 0;
        s->lastKey[i] = 0;
        s->timerOn[i] = 0;
    }
    if (entries != 0) {
        signed char n = 0;
        signed char j = 0;
        AnimState_InitEntries(s, entries, &n, &j);
    }
}

void AnimState_Reset(AnimState *self, void *entries)
{
    int i;

    self->current = -1;
    for (i = 0; i < 4; i++) {
        self->pos[i].x = 0.0f;
        self->pos[i].y = 0.0f;
        self->pos[i].z = 0.0f;
        self->rot[i].x = 0.0f;
        self->rot[i].y = 0.0f;
        self->rot[i].z = 0.0f;
        self->scale[i].x = 1.0f;
        self->scale[i].y = 1.0f;
        self->scale[i].z = 1.0f;
        self->d[i] = 1.0f;
    }
    self->weight = 1.0f;
    AnimState_Init(self, entries); /* the second argument goes straight through */
}

AnimState *AnimState_New(AnimState *self, void *entries)
{
    int i;

    self->current = -1;
    for (i = 0; i < 4; i++) {
        self->pos[i].x = 0.0f;
        self->pos[i].y = 0.0f;
        self->pos[i].z = 0.0f;
        self->rot[i].x = 0.0f;
        self->rot[i].y = 0.0f;
        self->rot[i].z = 0.0f;
        self->scale[i].x = 1.0f;
        self->scale[i].y = 1.0f;
        self->scale[i].z = 1.0f;
        self->d[i] = 1.0f;
    }
    self->weight = 1.0f;
    AnimState_Init(self, entries); /* the second argument goes straight through */
    return self;
}

C_REGION_BEGIN
/* AnimState pool management, 0x800AF240..0x800AF4F8. */
extern void MemoryManager_TimedFree(void*);
extern unsigned int g_animStatePool[];

C_REGION_END
#pragma cplusplus on
void* operator new(size_t);
void operator delete(void*) throw();

struct PoolAnimState {
    unsigned char opaque00[0x28];
    float speed;
    unsigned char opaque2C[0x18];
    int key44;
    float position[4][3];
    float rotation[4][3];
    float scale[4][3];
    float weight[4];

    PoolAnimState(void* data) {
        key44 = -1;
        for (int i = 0; i < 4; ++i) {
            position[i][0] = 0.0f;
            position[i][1] = 0.0f;
            position[i][2] = 0.0f;
            rotation[i][0] = 0.0f;
            rotation[i][1] = 0.0f;
            rotation[i][2] = 0.0f;
            scale[i][0] = 1.0f;
            scale[i][1] = 1.0f;
            scale[i][2] = 1.0f;
            weight[i] = 1.0f;
        }
        speed = 1.0f;
        AnimState_Init((AnimState *)this, (AnimEntry *)data);
    }
};

#pragma cplusplus off
C_REGION_BEGIN
void AnimStatePool_Free(void* state) {
    int i;
    for (i = 0; i < 32; ++i) {
        if ((void*)g_animStatePool[i] == state) {
            MemoryManager_TimedFree((void*)g_animStatePool[i]);
            g_animStatePool[i] = 0;
            break;
        }
    }
}

C_REGION_END
#pragma cplusplus on
extern "C" void* AnimStatePool_Alloc(void* data) {
    for (int i = 0; i < 32; ++i) {
        if (g_animStatePool[i] == 0) {
            g_animStatePool[i] = (unsigned int)new PoolAnimState(data);
            return (void*)g_animStatePool[i];
        }
    }
    return 0;
}

extern "C" void AnimStatePool_FreeAll(void) {
    for (int i = 0; i < 32; ++i) {
        if (g_animStatePool[i] != 0) {
            MemoryManager_TimedFree((void*)g_animStatePool[i]);
            g_animStatePool[i] = 0;
        }
    }
}
#pragma cplusplus off
C_REGION_BEGIN

void AnimStatePool_ZeroInit(void) {
    g_animStatePool[0] = 0;
    g_animStatePool[1] = 0;
    g_animStatePool[2] = 0;
    g_animStatePool[3] = 0;
    g_animStatePool[4] = 0;
    g_animStatePool[5] = 0;
    g_animStatePool[6] = 0;
    g_animStatePool[7] = 0;
    g_animStatePool[8] = 0;
    g_animStatePool[9] = 0;
    g_animStatePool[10] = 0;
    g_animStatePool[11] = 0;
    g_animStatePool[12] = 0;
    g_animStatePool[13] = 0;
    g_animStatePool[14] = 0;
    g_animStatePool[15] = 0;
    g_animStatePool[16] = 0;
    g_animStatePool[17] = 0;
    g_animStatePool[18] = 0;
    g_animStatePool[19] = 0;
    g_animStatePool[20] = 0;
    g_animStatePool[21] = 0;
    g_animStatePool[22] = 0;
    g_animStatePool[23] = 0;
    g_animStatePool[24] = 0;
    g_animStatePool[25] = 0;
    g_animStatePool[26] = 0;
    g_animStatePool[27] = 0;
    g_animStatePool[28] = 0;
    g_animStatePool[29] = 0;
    g_animStatePool[30] = 0;
    g_animStatePool[31] = 0;
}
C_REGION_END
#pragma pop
