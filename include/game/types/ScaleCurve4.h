#ifndef GAME_TYPES_SCALECURVE4_H
#define GAME_TYPES_SCALECURVE4_H

/* Four (time, value) keys the pakkun flower's flight pacing interpolates. */
struct ScaleCurve4 {
    float t[4];
    float v[4];
    void Eval(float x, float *out);
};

#endif /* GAME_TYPES_SCALECURVE4_H */
