/* AnimState (0x800AE724..0x800AF4F8): keyframed parameter tracks, their pool
 * of 32, and the accessors.
 *
 * Built with -inline deferred,auto: the functions stand in the reverse of
 * their address order. AnimState_Init has over 30 statements and stays a call;
 * the constructor is expanded in AnimStatePool_Alloc. */
#include "game/types/operator_new.h"
#include "game/AnimState.h"
#include "game/types/AnimVec3.h"
#include "game/types/AnimState.h"
#include "game/AnimState_Step_private.h"
#include "game/types/Vec.h"
#include "game/types/AnimEntry.h"
#include "game/MathLib.h"
#include "game/MemoryManager_Alloc.h"

extern "C" {
void AnimState_Init(AnimState *s, AnimEntry *entries);
AnimState *g_animStatePool[32];
}

void AnimStatePool_ZeroInit(void) {
    int i;

    for (i = 0; i < 32; i++) {
        g_animStatePool[i] = 0;
    }
}

void AnimStatePool_FreeAll(void) {
    for (int i = 0; i < 32; ++i) {
        if (g_animStatePool[i] != 0) {
            MemoryManager_TimedFree(g_animStatePool[i]);
            g_animStatePool[i] = 0;
        }
    }
}

void* AnimStatePool_Alloc(void* data) {
    for (int i = 0; i < 32; ++i) {
        if (g_animStatePool[i] == 0) {
            g_animStatePool[i] = new AnimState(data);
            return g_animStatePool[i];
        }
    }
    return 0;
}

void AnimStatePool_Free(void* state) {
    int i;
    for (i = 0; i < 32; ++i) {
        if (g_animStatePool[i] == state) {
            MemoryManager_TimedFree(g_animStatePool[i]);
            g_animStatePool[i] = 0;
            break;
        }
    }
}

AnimState::AnimState(void *entries)
{
    current = -1;
    for (int i = 0; i < 4; i++) {
        pos[i].x = 0.0f;
        pos[i].y = 0.0f;
        pos[i].z = 0.0f;
        rot[i].x = 0.0f;
        rot[i].y = 0.0f;
        rot[i].z = 0.0f;
        scale[i].x = 1.0f;
        scale[i].y = 1.0f;
        scale[i].z = 1.0f;
        d[i] = 1.0f;
    }
    weight = 1.0f;
    AnimState_Init(this, (AnimEntry *)entries);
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
        AnimEntry *e = entries;
        signed char n = 0;
        signed char j = 0;
        int k = 0;
        AnimCounter posCount = {{0}};
        AnimCounter rotCount = {{0}};
        AnimCounter scaleCount = {{0}};
        while (e->type != ANIMTRACK_END) {
            switch ((signed char)e->type) {
            case ANIMTRACK_KEYS:
                for (s->keyCount[n] = 0;
                     ((int *)e->data)[s->keyCount[n]] != -1 && ((int *)e->data)[s->keyCount[n]] != -2;
                     s->keyCount[n]++) {
                }
                s->lastKey[n] = ((int *)e->data)[s->keyCount[n]];
                s->timerOn[n] = ANIMTIMER_RUN;
                n++;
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
                s->d[j++] = *(float *)e->data;
                break;
            case ANIMTRACK_VALUE4:
                s->value4 = (int)e->data;
                break;
            }
            e = &entries[++k];
        }
    }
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

void AnimState_SetGlobalScale(AnimState *self, float scale)
{
    self->weight = scale;
}

float AnimState_GetTotalScaleX(AnimState *self)
{
    return self->scale[3].x * (self->scale[2].x * (self->scale[0].x * self->scale[1].x));
}

float AnimState_GetTotalScaleY(AnimState *self)
{
    return self->scale[3].y * (self->scale[2].y * (self->scale[0].y * self->scale[1].y));
}

float AnimState_GetTotalScaleZ(AnimState *self)
{
    return self->scale[3].z * (self->scale[2].z * (self->scale[0].z * self->scale[1].z));
}

float AnimState_GetTotalWeight(AnimState *self)
{
    return self->d[3] * (self->d[2] * (self->d[0] * self->d[1]));
}
