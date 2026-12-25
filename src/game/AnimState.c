/* ---- AnimState_GetTotalWeight.c ---- */
/* AnimState accessors (0x800AE71C..0x800AE854): two empty stubs, the
 * per-axis product of the four layer scales, the product of the four layer
 * alphas, and the global-scale / timer setters. */

#include "game/AnimState.h"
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
            self->timerOn[i] = ANIMTIMER_RUN;
        }
    }
}

/* ---- AnimState.c ---- */
#include "game/AnimState_Step_private.h"
#include "game/types/Vec.h"
#include "game/types/AnimEntry.h"
#include "game/types/AnimState.h"
#include "game/types/AnimVec3.h"
#include "game/types/c_region.h"
#include "game/types/size_t.h"
#include "game/MathLib.h"

/* AnimState (0x800AE854..0x800AF088): keyframed parameter tracks.
 * Step, Init and all owned sections match (objdiff, 2026-11-09).
 * The counter initializer emits Init's templates before Step's. The entry
 * walker keeps its stream offset separate from the caller's track/scalar
 * counters, preserving the original zero sharing and counter initialization.
 */


static inline void AnimState_InitCounters(AnimCounter *posCount, AnimCounter *rotCount, AnimCounter *scaleCount)
{
    AnimCounter av = {{0}};
    AnimCounter bv = {{0}};
    AnimCounter cv = {{0}};
    *posCount = av;
    *rotCount = bv;
    *scaleCount = cv;
}

static inline void AnimState_Apply(AnimState *s, AnimEntry *e, char type,
                                   signed char key, float t, signed char *posCount,
                                   signed char *rotCount, signed char *scaleCount, signed char *valueCount)
{
    float v;
    if (t == 0.0f) {
        v = ((float *)e->data)[key];
    } else {
        v = ((float *)e->data)[key] + t * (((float *)e->data)[key + 1] - ((float *)e->data)[key]);
    }
    switch ((signed char)type) {
    case ANIMTRACK_POS_X:
        s->pos[posCount[0]++].x = v;
        break;
    case ANIMTRACK_POS_Y:
        s->pos[posCount[1]++].y = v;
        break;
    case ANIMTRACK_POS_Z:
        s->pos[posCount[2]++].z = v;
        break;
    case ANIMTRACK_ROT_X:
        s->rot[rotCount[0]++].x = BuildOrientationFromYaw(v);
        break;
    case ANIMTRACK_ROT_Y:
        s->rot[rotCount[1]++].y = BuildOrientationFromYaw(v);
        break;
    case ANIMTRACK_ROT_Z:
        s->rot[rotCount[2]++].z = BuildOrientationFromYaw(v);
        break;
    case ANIMTRACK_SCALE_X:
        s->scale[scaleCount[0]++].x = v;
        break;
    case ANIMTRACK_SCALE_Y:
        s->scale[scaleCount[1]++].y = v;
        break;
    case ANIMTRACK_SCALE_Z:
        s->scale[scaleCount[2]++].z = v;
        break;
    case ANIMTRACK_VALUE:
        s->d[(*valueCount)++] = v;
        break;
    }
}

int AnimState_Step(AnimState *s)
{
    signed char i;
    signed char valueCount;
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
    signed char posCount[3] = {0};
    signed char rotCount[3] = {0};
    signed char scaleCount[3] = {0};

    e = s->entries;
    k = 0;
    i = 0;
    valueCount = 0;
    res = -1;
    while (e->type != ANIMTRACK_END) {
        if ((signed char)e->type == ANIMTRACK_KEYS) {
            switch (s->timerOn[i]) {
            case ANIMTIMER_OFF:
                t = 0.0f;
                key = 0;
                break;
            case ANIMTIMER_ENDED:
                t = 0.0f;
                key = s->keyCount[i] - 1;
                break;
            case ANIMTIMER_RUN:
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
                        s->timerOn[i] = ANIMTIMER_RESTART;
                    } else {
                        s->timerOn[i] = ANIMTIMER_ENDED;
                    }
                } else {
                    int first;
                    data = (int *)e->data;
                    first = data[key];
                    t = (s->timer[i] - (float)first) * (1.0f / (float)(data[key + 1] - first));
                }
                break;
            case ANIMTIMER_RESTART:
                s->timerOn[i] = ANIMTIMER_RUN;
                key = 0;
                t = s->timer[i] = 0.0f;
                break;
            }
            if (res == -1) {
                if (*(char *)&s->timerOn[i] == ANIMTIMER_RUN) {
                    res = 0;
                } else {
                    res = 1;
                }
            }
            i++;
        }
        if (i == 0) {
            switch ((signed char)e->type) {
            case ANIMTRACK_POS_X:
                posCount[0]++;
                break;
            case ANIMTRACK_POS_Y:
                posCount[1]++;
                break;
            case ANIMTRACK_POS_Z:
                posCount[2]++;
                break;
            case ANIMTRACK_ROT_X:
                rotCount[0]++;
                break;
            case ANIMTRACK_ROT_Y:
                rotCount[1]++;
                break;
            case ANIMTRACK_ROT_Z:
                rotCount[2]++;
                break;
            case ANIMTRACK_SCALE_X:
                scaleCount[0]++;
                break;
            case ANIMTRACK_SCALE_Y:
                scaleCount[1]++;
                break;
            case ANIMTRACK_SCALE_Z:
                scaleCount[2]++;
                break;
            case ANIMTRACK_VALUE:
                valueCount++;
                break;
            }
        } else if ((signed char)e->type != ANIMTRACK_VALUE4) {
            if ((signed char)e->type == ANIMTRACK_CURRENT) {
                s->current = ((int *)e->data)[key];
            } else {
                AnimState_Apply(s, e, e->type, key, t, posCount, rotCount, scaleCount, &valueCount);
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
                                         signed char *keyedCount, signed char *valueCount)
{
    AnimEntry *e;
    int k;
    AnimCounter scaleCount, rotCount, posCount;

    k = 0;
    AnimState_InitCounters(&posCount, &rotCount, &scaleCount);

    e = entries;
    while (e->type != ANIMTRACK_END) {
        switch ((signed char)e->type) {
        case ANIMTRACK_KEYS:
            for (s->keyCount[*keyedCount] = 0;
                 ((int *)e->data)[s->keyCount[*keyedCount]] != -1 && ((int *)e->data)[s->keyCount[*keyedCount]] != -2;
                 s->keyCount[*keyedCount]++) {
            }
            s->lastKey[*keyedCount] = ((int *)e->data)[s->keyCount[*keyedCount]];
            s->timerOn[*keyedCount] = ANIMTIMER_RUN;
            (*keyedCount)++;
            break;
        case ANIMTRACK_CURRENT:
            s->current = *(int *)e->data;
            break;
        case ANIMTRACK_POS_X:
            s->pos[posCount.v[0]++].x = *(float *)e->data;
            break;
        case ANIMTRACK_POS_Y:
            s->pos[posCount.v[1]++].y = *(float *)e->data;
            break;
        case ANIMTRACK_POS_Z:
            s->pos[posCount.v[2]++].z = *(float *)e->data;
            break;
        case ANIMTRACK_ROT_X:
            s->rot[rotCount.v[0]++].x = *(float *)e->data;
            break;
        case ANIMTRACK_ROT_Y:
            s->rot[rotCount.v[1]++].y = *(float *)e->data;
            break;
        case ANIMTRACK_ROT_Z:
            s->rot[rotCount.v[2]++].z = *(float *)e->data;
            break;
        case ANIMTRACK_SCALE_X:
            s->scale[scaleCount.v[0]++].x = *(float *)e->data;
            break;
        case ANIMTRACK_SCALE_Y:
            s->scale[scaleCount.v[1]++].y = *(float *)e->data;
            break;
        case ANIMTRACK_SCALE_Z:
            s->scale[scaleCount.v[2]++].z = *(float *)e->data;
            break;
        case ANIMTRACK_VALUE:
            s->d[(*valueCount)++] = *(float *)e->data;
            break;
        case ANIMTRACK_VALUE4:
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
        s->timerOn[i] = ANIMTIMER_OFF;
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
    AnimState_Init(self, (AnimEntry *)entries); /* the second argument goes straight through */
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
    AnimState_Init(self, (AnimEntry *)entries); /* the second argument goes straight through */
    return self;
}

C_REGION_BEGIN
/* AnimState pool management, 0x800AF240..0x800AF4F8. */
#include "game/MemoryManager_Alloc.h"
unsigned int g_animStatePool[32];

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
    int i;

    for (i = 0; i < 32; i++) {
        g_animStatePool[i] = 0;
    }
}
C_REGION_END
