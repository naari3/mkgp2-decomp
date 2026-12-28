#ifndef GAME_TYPES_SCALEKEY_H
#define GAME_TYPES_SCALEKEY_H

typedef struct ScaleKey {
    float t[5];
    float v[5];
    void Eval(float x, float *out);
} ScaleKey;

#endif /* GAME_TYPES_SCALEKEY_H */
