/* AnimState (0x800AE724..0x800AF4F8): keyframed parameter tracks, their pool
 * of 32, and the accessors.
 *
 * Built with -inline deferred,auto: the functions stand in the reverse of
 * their address order. AnimState::Init has over 30 statements and stays a call;
 * the constructor is expanded in AnimStatePool_Alloc. */
#include "game/types/operator_new.h"
#include "game/AnimState.h"
#include "game/types/Vec.h"
#include "game/types/AnimState.h"
#include "game/AnimState_Step_private.h"
#include "game/types/AnimEntry.h"
#include "game/MathLib.h"
#include "game/MemoryManager_Alloc.h"

extern "C" {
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

AnimState *AnimStatePool_Alloc(void *data) {
    for (int i = 0; i < 32; ++i) {
        if (g_animStatePool[i] == 0) {
            g_animStatePool[i] = new AnimState(data);
            return g_animStatePool[i];
        }
    }
    return 0;
}

void AnimStatePool_Free(void *state) {
    int i;
    for (i = 0; i < 32; ++i) {
        if (g_animStatePool[i] == state) {
            MemoryManager_TimedFree(g_animStatePool[i]);
            g_animStatePool[i] = 0;
            break;
        }
    }
}

AnimState::AnimState(void *entries) {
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
    Init((AnimEntry *)entries);
}

void AnimState::Reset(void *entries) {
    int i;

    this->current = -1;
    for (i = 0; i < 4; i++) {
        this->pos[i].x = 0.0f;
        this->pos[i].y = 0.0f;
        this->pos[i].z = 0.0f;
        this->rot[i].x = 0.0f;
        this->rot[i].y = 0.0f;
        this->rot[i].z = 0.0f;
        this->scale[i].x = 1.0f;
        this->scale[i].y = 1.0f;
        this->scale[i].z = 1.0f;
        this->d[i] = 1.0f;
    }
    this->weight = 1.0f;
    Init((AnimEntry *)entries); /* the second argument goes straight through */
}

void AnimState::Init(AnimEntry *newEntries) {
    int i;

    entries = newEntries;
    value4 = 0;
    for (i = 0; i < 8; i++) {
        timer[i] = 0.0f;
        keyCount[i] = 0;
        lastKey[i] = 0;
        timerOn[i] = ANIMTIMER_OFF;
    }
    if (newEntries != 0) {
        AnimEntry *e = newEntries;
        signed char n = 0;
        signed char j = 0;
        int k = 0;
        AnimCounter posCount = { { 0 } };
        AnimCounter rotCount = { { 0 } };
        AnimCounter scaleCount = { { 0 } };
        while (e->type != ANIMTRACK_END) {
            switch ((signed char)e->type) {
            case ANIMTRACK_KEYS:
                for (keyCount[n] = 0;
                     ((int *)e->data)[keyCount[n]] != -1 && ((int *)e->data)[keyCount[n]] != -2;
                     keyCount[n]++) {
                }
                lastKey[n] = ((int *)e->data)[keyCount[n]];
                timerOn[n] = ANIMTIMER_RUN;
                n++;
                break;
            case ANIMTRACK_CURRENT:
                current = *(int *)e->data;
                break;
            case ANIMTRACK_POS_X:
                pos[posCount.v[0]++].x = *(float *)e->data;
                break;
            case ANIMTRACK_POS_Y:
                pos[posCount.v[1]++].y = *(float *)e->data;
                break;
            case ANIMTRACK_POS_Z:
                pos[posCount.v[2]++].z = *(float *)e->data;
                break;
            case ANIMTRACK_ROT_X:
                rot[rotCount.v[0]++].x = *(float *)e->data;
                break;
            case ANIMTRACK_ROT_Y:
                rot[rotCount.v[1]++].y = *(float *)e->data;
                break;
            case ANIMTRACK_ROT_Z:
                rot[rotCount.v[2]++].z = *(float *)e->data;
                break;
            case ANIMTRACK_SCALE_X:
                scale[scaleCount.v[0]++].x = *(float *)e->data;
                break;
            case ANIMTRACK_SCALE_Y:
                scale[scaleCount.v[1]++].y = *(float *)e->data;
                break;
            case ANIMTRACK_SCALE_Z:
                scale[scaleCount.v[2]++].z = *(float *)e->data;
                break;
            case ANIMTRACK_VALUE:
                d[j++] = *(float *)e->data;
                break;
            case ANIMTRACK_VALUE4:
                value4 = (int)e->data;
                break;
            }
            e = &newEntries[++k];
        }
    }
}

static inline void AnimState_Apply(AnimState *s, AnimEntry *e, char type, signed char key, float t,
                                   signed char *posCount, signed char *rotCount, signed char *scaleCount,
                                   signed char *valueCount) {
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

int AnimState::Step() {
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

    if (this->entries == 0) {
        return 0;
    }
    {
        signed char posCount[3] = { 0 };
        signed char rotCount[3] = { 0 };
        signed char scaleCount[3] = { 0 };

        e = this->entries;
        k = 0;
        i = 0;
        valueCount = 0;
        res = -1;
        while (e->type != ANIMTRACK_END) {
            if ((signed char)e->type == ANIMTRACK_KEYS) {
                switch (this->timerOn[i]) {
                case ANIMTIMER_OFF:
                    t = 0.0f;
                    key = 0;
                    break;
                case ANIMTIMER_ENDED:
                    t = 0.0f;
                    key = this->keyCount[i] - 1;
                    break;
                case ANIMTIMER_RUN:
                    this->timer[i] += this->weight;
                    n = this->keyCount[i];
                    for (m = 0; m < n; m++) {
                        if ((float)((int *)e->data)[m] <= this->timer[i]) {
                            key = m;
                        }
                    }
                    if (n - 1 <= key) {
                        t = 0.0f;
                        if (this->lastKey[i] == -2) {
                            this->timerOn[i] = ANIMTIMER_RESTART;
                        } else {
                            this->timerOn[i] = ANIMTIMER_ENDED;
                        }
                    } else {
                        int first;
                        data = (int *)e->data;
                        first = data[key];
                        t = (this->timer[i] - (float)first) * (1.0f / (float)(data[key + 1] - first));
                    }
                    break;
                case ANIMTIMER_RESTART:
                    this->timerOn[i] = ANIMTIMER_RUN;
                    key = 0;
                    t = this->timer[i] = 0.0f;
                    break;
                }
                if (res == -1) {
                    if (*(char *)&this->timerOn[i] == ANIMTIMER_RUN) {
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
                    this->current = ((int *)e->data)[key];
                } else {
                    AnimState_Apply(this, e, e->type, key, t, posCount, rotCount, scaleCount, &valueCount);
                }
            }
            k++;
            /* Keep address arithmetic in the stream'this 32-bit address domain. */
            e = (AnimEntry *)((unsigned int)this->entries + k * sizeof(AnimEntry));
        }
    }
    return res != 0;
}

void AnimState::SetEnabledTimers(float t) {
    int i;

    for (i = 0; i < 8; i++) {
        if (timerOn[i]) {
            timer[i] = t;
            timerOn[i] = ANIMTIMER_RUN;
        }
    }
}

void AnimState::SetGlobalScale(float scale) {
    weight = scale;
}

float AnimState::GetTotalScaleX() {
    return scale[3].x * (scale[2].x * (scale[0].x * scale[1].x));
}

float AnimState::GetTotalScaleY() {
    return scale[3].y * (scale[2].y * (scale[0].y * scale[1].y));
}

float AnimState::GetTotalScaleZ() {
    return scale[3].z * (scale[2].z * (scale[0].z * scale[1].z));
}

float AnimState::GetTotalWeight() {
    return d[3] * (d[2] * (d[0] * d[1]));
}
