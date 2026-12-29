#ifndef GAME_TYPES_SCALEKEY_H
#define GAME_TYPES_SCALEKEY_H

struct ScaleKey {
    float t[5];
    float v[5];
    void Eval(float x, float *out);
};

#endif /* GAME_TYPES_SCALEKEY_H */
