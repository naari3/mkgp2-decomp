

struct QuadVector {
    float x, y, z;

    QuadVector(float x, float y, float z) : x(x), y(y), z(z) {}

    enum Operation { Difference, Cross };

    QuadVector(const QuadVector &a, const QuadVector &b, Operation op) {
        if (op == Difference) {
            x = a.x - b.x;
            y = a.y - b.y;
            z = a.z - b.z;
        } else {
            float az = a.z;
            float ax = a.x;
            float bx = b.x;
            x = a.y * b.z - az * b.y;
            y = az * bx - ax * b.z;
            z = ax * b.y - a.y * bx;
        }
    }

    QuadVector operator-(const QuadVector &v) const {
        return QuadVector(*this, v, Difference);
    }
};

extern "C" void QuadFrame_FromCornerPtrs(QuadVector *a, QuadVector *b, QuadVector *c,
                                         QuadVector *d, float *out, float *height);

/* ASSUMED: a function the linker dropped. The file's pool starts with 0.0f
 * and 1.0f, but the code that survives uses 0.5f first (the midpoints) and
 * 1.0f only after the square root's constants. Something generated in front
 * used 0.0f and then 1.0f; its name and body are not known. */
extern "C" void QuadFrame_Unused(float *frame) {
    frame[1] = 0.0f;
    frame[0] = 1.0f;
}

/* The four corners packed as one array of 12 floats. */
extern "C" void QuadFrame_FromPackedCorners(float *corners, float *frame, float *height) {
    QuadFrame_FromCornerPtrs((QuadVector *)corners, (QuadVector *)(corners + 3), (QuadVector *)(corners + 6),
                             (QuadVector *)(corners + 9), frame, height);
}

#include "game/MathInline.h"

static inline QuadVector midpoint(const QuadVector *p, const QuadVector *q, float half) {
    const QuadVector &a = *p;
    const QuadVector &b = *q;
    return QuadVector(half * a.x + half * b.x,
                      half * a.y + half * b.y,
                      half * a.z + half * b.z);
}

static inline float length(const QuadVector &v) {
    float xx = v.x * v.x;
    float yy = v.y * v.y;
    float zz = v.z * v.z;
    float xy = xx + yy;
    return MathInline_sqrtf(zz + xy);
}

static inline QuadVector &normalize(QuadVector &v) {
    float len = length(v);
    if (len <= 0.0f) {
        v.z = 0.0f;
        v.y = 0.0f;
        v.x = 0.0f;
    } else {
        float scale = 1.0f / len;
        v.x *= scale;
        v.y *= scale;
        v.z *= scale;
    }
    return v;
}

/* A frame from four corners: a and b are the front pair, c and d the back
 * pair, with a and c on one side and b and d on the other. Writes the side
 * axis (from the a-c edge towards the b-d edge) to out[0..2], the forward
 * axis (back towards front) to out[6..8], and the corners' mean height. */
extern "C" void QuadFrame_FromCornerPtrs(QuadVector *a, QuadVector *b, QuadVector *c,
                                         QuadVector *d, float *out, float *height) {
    const QuadVector &ab = midpoint(a, b, 0.5f);
    const QuadVector &cd = midpoint(c, d, 0.5f);
    const QuadVector &ac = midpoint(a, c, 0.5f);
    const QuadVector &bd = midpoint(b, d, 0.5f);

    /* Bind the value temporaries to keep their storage alive through normalization. */
    const QuadVector &forwardDelta = ab - cd;
    QuadVector &forward = normalize(const_cast<QuadVector &>(forwardDelta));
    out[6] = forward.x;
    out[7] = forward.y;
    out[8] = forward.z;

    const QuadVector &right = bd - ac;
    QuadVector &side = normalize(const_cast<QuadVector &>(right));
    out[0] = side.x;
    out[1] = side.y;
    out[2] = side.z;
    forward = QuadVector(side, forward, QuadVector::Cross);
    normalize(forward);
    *height = (b->y + a->y + d->y + c->y) / 4.0f;
}
