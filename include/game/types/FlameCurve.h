#ifndef GAME_TYPES_FLAMECURVE_H
#define GAME_TYPES_FLAMECURVE_H

typedef struct FlameCurve {
    float keys[5];
    float values[5];
    void Segment(int i, float t, float *out);
    float Evaluate(float t);
} FlameCurve;

#endif /* GAME_TYPES_FLAMECURVE_H */
