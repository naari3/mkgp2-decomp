#ifndef GAME_KARTMOVE_CURVEEVAL_H
#define GAME_KARTMOVE_CURVEEVAL_H

/* Catmull-Rom interpolation of a keyed curve: value from key and, with the
 * two members swapped, key from value (inline functions; their size keeps
 * them out of line). */
typedef struct { float v; float k; } CurveKey;
typedef struct { float k; float v; } CurveKeyKV;

extern "C" {
static inline float CurveHeadKV(const CurveKeyKV *p, float u) {
    float u2 = u * u;
    float w0 = 0.5f * u2 + -1.5f * u + 1.0f;
    float w1 = -1.0f * u2 + 2.0f * u;
    float w2 = 0.5f * u2 + -0.5f * u;
    return p[0].v * w0 + p[1].v * w1 + p[2].v * w2;
}

static inline float CurveTailKV(const CurveKeyKV *p, float u) {
    float u2 = u * u;
    float w0 = 0.5f * u2 + -0.5f * u;
    float w1 = -1.0f * u2 + 1.0f;
    float w2 = 0.5f * u2 + 0.5f * u;
    return p[0].v * w0 + p[1].v * w1 + p[2].v * w2;
}

static inline float CurveMidKV(const CurveKeyKV *p, float u) {
    float u2 = u * u;
    float u3 = u * u2;
    float w0 = -0.5f * u3 + u2 + -0.5f * u;
    float w1 = 1.5f * u3 + -2.5f * u2 + 1.0f;
    float w2 = -1.5f * u3 + 2.0f * u2 + 0.5f * u;
    float w3 = 0.5f * u3 + -0.5f * u2;
    return p[0].v * w0 + p[1].v * w1 + p[2].v * w2 + p[3].v * w3;
}

inline int Curve_EvalCatmullRomInverse(CurveKeyKV *p, int n, float t, float *out) {
    int i;
    if (n < 4) return 0;
    if (t <= 0.0f) {
        *out = 0.0f;
        return 0;
    }
    if (p[1].k > t) {
        *out = CurveHeadKV(p, (t - p[0].k) / (p[1].k - p[0].k));
    } else if (p[n - 1].k < t) {
        *out = p[n - 1].v;
    } else if (p[n - 2].k < t) {
        float u = (t - p[n - 2].k) / (p[n - 1].k - p[n - 2].k);
        *out = CurveTailKV(&p[n - 3], u);
    } else {
        i = 1;
        do {
            if (p[i].k > t) goto found;
            i++;
        } while (i < n);
        *out = 0.0f;
        return 0;
    found:
        i--;
        *out = CurveMidKV(&p[i - 1], (t - p[i].k) / (p[i + 1].k - p[i].k));
    }
    return 1;
}

static inline float CurveHead(const CurveKey *p, float u) {
    float u2 = u * u;
    float w0 = 0.5f * u2 + -1.5f * u + 1.0f;
    float w1 = -1.0f * u2 + 2.0f * u;
    float w2 = 0.5f * u2 + -0.5f * u;
    return p[0].v * w0 + p[1].v * w1 + p[2].v * w2;
}

static inline float CurveTail(const CurveKey *p, float u) {
    float u2 = u * u;
    float w0 = 0.5f * u2 + -0.5f * u;
    float w1 = -1.0f * u2 + 1.0f;
    float w2 = 0.5f * u2 + 0.5f * u;
    return p[0].v * w0 + p[1].v * w1 + p[2].v * w2;
}

static inline float CurveMid(const CurveKey *p, float u) {
    float u2 = u * u;
    float u3 = u * u2;
    float w0 = -0.5f * u3 + u2 + -0.5f * u;
    float w1 = 1.5f * u3 + -2.5f * u2 + 1.0f;
    float w2 = -1.5f * u3 + 2.0f * u2 + 0.5f * u;
    float w3 = 0.5f * u3 + -0.5f * u2;
    return p[0].v * w0 + p[1].v * w1 + p[2].v * w2 + p[3].v * w3;
}

inline int Curve_EvalCatmullRom(CurveKey *p, int n, float t, float *out) {
    int i;
    if (n < 4) return 0;
    if (t <= 0.0f) {
        *out = 0.0f;
        return 0;
    }
    if (p[1].k > t) {
        *out = CurveHead(p, (t - p[0].k) / (p[1].k - p[0].k));
    } else if (p[n - 1].k < t) {
        *out = p[n - 1].v;
    } else if (p[n - 2].k < t) {
        float u = (t - p[n - 2].k) / (p[n - 1].k - p[n - 2].k);
        *out = CurveTail(&p[n - 3], u);
    } else {
        i = 1;
        do {
            if (p[i].k > t) goto found;
            i++;
        } while (i < n);
        *out = 0.0f;
        return 0;
    found:
        i--;
        *out = CurveMid(&p[i - 1], (t - p[i].k) / (p[i + 1].k - p[i].k));
    }
    return 1;
}
}

#endif /* GAME_KARTMOVE_CURVEEVAL_H */
