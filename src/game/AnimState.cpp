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
#include "game/types/operator_new.h"

extern "C" {
enum { ANIM_STATE_SLOTS = 32 };
AnimState *g_animStatePool[ANIM_STATE_SLOTS];
}

void AnimStatePool_ZeroInit() {
    int i;

    for (i = 0; i < ANIM_STATE_SLOTS; i++) {
        g_animStatePool[i] = 0;
    }
}

void AnimStatePool_FreeAll() {
    for (int i = 0; i < ANIM_STATE_SLOTS; ++i) {
        if (g_animStatePool[i] != 0) {
            delete g_animStatePool[i];
            g_animStatePool[i] = 0;
        }
    }
}

AnimState *AnimStatePool_Alloc(AnimEntry *entries) {
    for (int i = 0; i < ANIM_STATE_SLOTS; ++i) {
        if (g_animStatePool[i] == 0) {
            g_animStatePool[i] = new AnimState(entries);
            return g_animStatePool[i];
        }
    }
    return 0;
}

void AnimStatePool_Free(void *state) {
    int i;
    for (i = 0; i < ANIM_STATE_SLOTS; ++i) {
        if (g_animStatePool[i] == state) {
            delete g_animStatePool[i];
            g_animStatePool[i] = 0;
            break;
        }
    }
}

/* Rest values (no offsets, scale 1, values 1, speed 1), then Init. */
AnimState::AnimState(AnimEntry *entries) {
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
        value[i] = 1.0f;
    }
    speed = 1.0f;
    Init((AnimEntry *)entries);
}

/* As the constructor, for a state that is reused. */
void AnimState::Reset(AnimEntry *entries) {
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
        this->value[i] = 1.0f;
    }
    this->speed = 1.0f;
    Init((AnimEntry *)entries);
}

/* Reads the track list up to ANIMTRACK_END: each ANIMTRACK_KEYS entry
 * starts a timer over its key frames (ending in -1, or -2 to loop), and the
 * entries after it give the start values of position, rotation, scale and
 * the plain values. */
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
                     e->ints[keyCount[n]] != -1 && e->ints[keyCount[n]] != -2;
                     keyCount[n]++) {
                }
                lastKey[n] = e->ints[keyCount[n]];
                timerOn[n] = ANIMTIMER_RUN;
                n++;
                break;
            case ANIMTRACK_CURRENT:
                current = *e->ints;
                break;
            case ANIMTRACK_POS_X:
                pos[posCount.v[0]++].x = *e->floats;
                break;
            case ANIMTRACK_POS_Y:
                pos[posCount.v[1]++].y = *e->floats;
                break;
            case ANIMTRACK_POS_Z:
                pos[posCount.v[2]++].z = *e->floats;
                break;
            case ANIMTRACK_ROT_X:
                rot[rotCount.v[0]++].x = *e->floats;
                break;
            case ANIMTRACK_ROT_Y:
                rot[rotCount.v[1]++].y = *e->floats;
                break;
            case ANIMTRACK_ROT_Z:
                rot[rotCount.v[2]++].z = *e->floats;
                break;
            case ANIMTRACK_SCALE_X:
                scale[scaleCount.v[0]++].x = *e->floats;
                break;
            case ANIMTRACK_SCALE_Y:
                scale[scaleCount.v[1]++].y = *e->floats;
                break;
            case ANIMTRACK_SCALE_Z:
                scale[scaleCount.v[2]++].z = *e->floats;
                break;
            case ANIMTRACK_VALUE:
                value[j++] = *e->floats;
                break;
            case ANIMTRACK_VALUE4:
                value4 = (int)e->data;
                break;
            }
            e = &newEntries[++k];
        }
    }
}

inline void AnimState::Apply(AnimEntry *e, char type, signed char key, float t,
                                   signed char *posCount, signed char *rotCount, signed char *scaleCount,
                                   signed char *valueCount) {
    float v;
    if (t == 0.0f) {
        v = e->floats[key];
    } else {
        v = e->floats[key] + t * (e->floats[key + 1] - e->floats[key]);
    }
    switch ((signed char)type) {
    case ANIMTRACK_POS_X:
        pos[posCount[0]++].x = v;
        break;
    case ANIMTRACK_POS_Y:
        pos[posCount[1]++].y = v;
        break;
    case ANIMTRACK_POS_Z:
        pos[posCount[2]++].z = v;
        break;
    case ANIMTRACK_ROT_X:
        rot[rotCount[0]++].x = BuildOrientationFromYaw(v);
        break;
    case ANIMTRACK_ROT_Y:
        rot[rotCount[1]++].y = BuildOrientationFromYaw(v);
        break;
    case ANIMTRACK_ROT_Z:
        rot[rotCount[2]++].z = BuildOrientationFromYaw(v);
        break;
    case ANIMTRACK_SCALE_X:
        scale[scaleCount[0]++].x = v;
        break;
    case ANIMTRACK_SCALE_Y:
        scale[scaleCount[1]++].y = v;
        break;
    case ANIMTRACK_SCALE_Z:
        scale[scaleCount[2]++].z = v;
        break;
    case ANIMTRACK_VALUE:
        value[(*valueCount)++] = v;
        break;
    }
}

/* Advances every key timer by speed and sets each track that follows it
 * from its keys at the new time (looping timers start again); 1 once the
 * first timer is no longer running, 0 while it runs. */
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
    const int *data;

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
                    this->timer[i] += this->speed;
                    n = this->keyCount[i];
                    for (m = 0; m < n; m++) {
                        if ((float)e->ints[m] <= this->timer[i]) {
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
                        data = e->ints;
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
                    if (this->timerOn[i] == ANIMTIMER_RUN) {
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
                    this->current = e->ints[key];
                } else {
                    Apply(e, e->type, key, t, posCount, rotCount, scaleCount, &valueCount);
                }
            }
            k++;
            /* Keep address arithmetic in the stream's 32-bit address domain. */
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

void AnimState::SetSpeed(float speed) {
    this->speed = speed;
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

float AnimState::GetTotalValue() {
    return value[3] * (value[2] * (value[0] * value[1]));
}
