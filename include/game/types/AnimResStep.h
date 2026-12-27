#ifndef GAME_TYPES_ANIMRESSTEP_H
#define GAME_TYPES_ANIMRESSTEP_H

/* One step of a sprite animation table: from frame threshold on, show resId
 * (the steering wheel and pedal prompts, clMnBackTask.cpp). */
typedef struct AnimResStep {
    int threshold;
    int resId;
} AnimResStep;

#endif /* GAME_TYPES_ANIMRESSTEP_H */
