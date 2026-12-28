#ifndef GAME_TYPES_PACEKEY_H
#define GAME_TYPES_PACEKEY_H

/* Four (time, value) keys the pakkun flower's flight pacing interpolates. */
typedef struct PaceKey {
    float t[4];
    float v[4];
    void Eval(float x, float *out);
} PaceKey;

#endif /* GAME_TYPES_PACEKEY_H */
