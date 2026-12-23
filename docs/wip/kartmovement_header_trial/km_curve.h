extern "C" {
static inline float CurveHeadKV(const CurveKeyKV &a, const CurveKeyKV &b, const CurveKeyKV &c, float u) {
    float u2 = u * u;
    return a.v * (0.5f * u2 + -1.5f * u + 1.0f) + b.v * (-1.0f * u2 + 2.0f * u) + c.v * (0.5f * u2 + -0.5f * u);
}

static inline float CurveTailKV(const CurveKeyKV &a, const CurveKeyKV &b, const CurveKeyKV &c, float u) {
    float u2 = u * u;
    return a.v * (0.5f * u2 + -0.5f * u) + b.v * (-1.0f * u2 + 1.0f) + c.v * (0.5f * u2 + 0.5f * u);
}

static inline float CurveMidKV(const CurveKeyKV &a, const CurveKeyKV &b, const CurveKeyKV &c, const CurveKeyKV &d, float u) {
    float u2 = u * u;
    float u3 = u * u2;
    return a.v * (-0.5f * u3 + u2 + -0.5f * u) + b.v * (1.5f * u3 + -2.5f * u2 + 1.0f) + c.v * (-1.5f * u3 + 2.0f * u2 + 0.5f * u) + d.v * (0.5f * u3 + -0.5f * u2);
}

inline int Curve_EvalCatmullRomInverse(CurveKeyKV *p, int n, float t, float *out) {
    int i;
    if (n < 4) return 0;
    if (t <= 0.0f) {
        *out = 0.0f;
        return 0;
    }
    if (p[1].k > t) {
        float u = (t - p[0].k) / (p[1].k - p[0].k);
        *out = CurveHeadKV(p[0], p[1], p[2], u);
    } else if (p[n - 1].k < t) {
        *out = p[n - 1].v;
    } else if (p[n - 2].k < t) {
        float u = (t - p[n - 2].k) / (p[n - 1].k - p[n - 2].k);
        *out = CurveTailKV(p[n - 3], p[n - 2], p[n - 1], u);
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
        *out = CurveMidKV(p[i - 1], p[i], p[i + 1], p[i + 2], (t - p[i].k) / (p[i + 1].k - p[i].k));
    }
    return 1;
}

static inline float CurveHead(const CurveKey &a, const CurveKey &b, const CurveKey &c, float u) {
    float u2 = u * u;
    return a.v * (0.5f * u2 + -1.5f * u + 1.0f) + b.v * (-1.0f * u2 + 2.0f * u) + c.v * (0.5f * u2 + -0.5f * u);
}

static inline float CurveTail(const CurveKey &a, const CurveKey &b, const CurveKey &c, float u) {
    float u2 = u * u;
    return a.v * (0.5f * u2 + -0.5f * u) + b.v * (-1.0f * u2 + 1.0f) + c.v * (0.5f * u2 + 0.5f * u);
}

static inline float CurveMid(const CurveKey &a, const CurveKey &b, const CurveKey &c, const CurveKey &d, float u) {
    float u2 = u * u;
    float u3 = u * u2;
    return a.v * (-0.5f * u3 + u2 + -0.5f * u) + b.v * (1.5f * u3 + -2.5f * u2 + 1.0f) + c.v * (-1.5f * u3 + 2.0f * u2 + 0.5f * u) + d.v * (0.5f * u3 + -0.5f * u2);
}

inline int Curve_EvalCatmullRom(CurveKey *p, int n, float t, float *out) {
    int i;
    if (n < 4) return 0;
    if (t <= 0.0f) {
        *out = 0.0f;
        return 0;
    }
    if (p[1].k > t) {
        float u = (t - p[0].k) / (p[1].k - p[0].k);
        *out = CurveHead(p[0], p[1], p[2], u);
    } else if (p[n - 1].k < t) {
        *out = p[n - 1].v;
    } else if (p[n - 2].k < t) {
        float u = (t - p[n - 2].k) / (p[n - 1].k - p[n - 2].k);
        *out = CurveTail(p[n - 3], p[n - 2], p[n - 1], u);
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
        *out = CurveMid(p[i - 1], p[i], p[i + 1], p[i + 2], (t - p[i].k) / (p[i + 1].k - p[i].k));
    }
    return 1;
}

}
