#ifndef GAME_ANIMSTATE_H
#define GAME_ANIMSTATE_H
#include "game/types/Vec.h"

/* The animation-state functions (AnimState.cpp), as defined there. */

struct AnimState;

extern "C" {

AnimState *AnimStatePool_Alloc(struct AnimEntry *entries);
void AnimStatePool_Free(struct AnimState *state);
void AnimStatePool_FreeAll();
void AnimStatePool_ZeroInit();

}

struct AnimEntry;

/* AnimState::timerOn[i], how AnimState::Step runs key track i. */
enum AnimTimerState {
    ANIMTIMER_OFF = 0,    /* held at the first key */
    ANIMTIMER_RUN = 1,
    ANIMTIMER_ENDED = 2,  /* held at the last key */
    ANIMTIMER_RESTART = 3 /* a looping track (ended by -2) starts over */
};

typedef struct AnimState AnimState;
struct AnimState {
    /* 0x000 */ AnimEntry *entries;
    /* 0x004 */ int value4;  /* ANIMTRACK_VALUE4; never read */
    /* 0x008 */ float timer[8];
    /* 0x028 */ float speed;  /* added to each running timer per Step (SetSpeed) */
    /* 0x02C */ signed char keyCount[8];
    /* 0x034 */ signed char lastKey[8];
    /* 0x03C */ signed char timerOn[8];  /* AnimTimerState of each key track */
    /* 0x044 */ int current;
    /* 0x048 */ Vec pos[4];
    /* 0x078 */ Vec rot[4];
    /* 0x0A8 */ Vec scale[4];
    /* 0x0D8 */ float value[4];  /* ANIMTRACK_VALUE tracks; GetTotalValue multiplies them */

    AnimState(struct AnimEntry *entries);
    void Reset(struct AnimEntry *entries);
    void Init(AnimEntry *newEntries);
    bool Step();
    void SetEnabledTimers(float t);
    void SetSpeed(float speed);
    float GetTotalScaleX();
    float GetTotalScaleY();
    float GetTotalScaleZ();
    float GetTotalValue();
    void Apply(AnimEntry *e, char type, signed char key, float t, signed char *posCount, signed char *rotCount, signed char *scaleCount, signed char *valueCount);
};

#endif /* GAME_ANIMSTATE_H */
