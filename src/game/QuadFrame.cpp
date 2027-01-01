/* Frames from four corners. Built with -inline deferred: the functions are
 * generated from the last to the first, so the source runs against the
 * addresses. The copy of Vec3c's inline destructor is the first in link order;
 * every other unit's is dropped by the linker. */
#include "game/QuadFrame.h"
#include "game/types/Vec3c.h"
#include "dolphin/mtx.h"
#include "game/MathInline.h"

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
    float Length() const;
    QuadVector &Normalize();
};

void QuadFrame_FromCornerPtrs(QuadVector *frontLeft, QuadVector *frontRight, QuadVector *backLeft,
                                         QuadVector *backRight, float *out, float *height);

/* ASSUMED: a function the linker dropped, behind the ones that survive.
 * Nothing left in the file asks for the out-of-line ~Vec3c it holds, and the
 * destructor's exception table comes last, so what asked for it was generated
 * last: a function with a Vec3c alive over a call. Its name and body are not
 * known. */
void QuadFrame_UnusedVector(float *frame) {
    Vec3c side;
    PSVECCrossProduct((Vec *)&frame[3], (Vec *)&frame[6], &side);
    *(Vec *)frame = side;
}

static QuadVector midpoint(const QuadVector *p, const QuadVector *q, float half) {
    const QuadVector &a = *p;
    const QuadVector &b = *q;
    return QuadVector(half * a.x + half * b.x, half * a.y + half * b.y, half * a.z + half * b.z);
}

inline float QuadVector::Length() const {
    float xx = x * x;
    float yy = y * y;
    float zz = z * z;
    float xy = xx + yy;
    return sqrtf(zz + xy);
}

/* Unit length, or the zero vector when the length is not positive. */
inline QuadVector &QuadVector::Normalize() {
    float len = Length();
    if (len <= 0.0f) {
        z = 0.0f;
        y = 0.0f;
        x = 0.0f;
    } else {
        float scale = 1.0f / len;
        x *= scale;
        y *= scale;
        z *= scale;
    }
    return *this;
}

/* A frame from four corners, the front pair and the back pair. Writes the
 * side axis (from the left edge towards the right one) to out[0..2], the forward
 * axis (back towards front) to out[6..8], and the corners' mean height. */
void QuadFrame_FromCornerPtrs(QuadVector *frontLeft, QuadVector *frontRight, QuadVector *backLeft,
                                         QuadVector *backRight, float *out, float *height) {
    const QuadVector &frontMid = midpoint(frontLeft, frontRight, 0.5f);
    const QuadVector &backMid = midpoint(backLeft, backRight, 0.5f);
    const QuadVector &leftMid = midpoint(frontLeft, backLeft, 0.5f);
    const QuadVector &rightMid = midpoint(frontRight, backRight, 0.5f);

    /* The temporaries are bound to references so that their storage lives
     * on through Normalize. */
    const QuadVector &forwardDelta = frontMid - backMid;
    QuadVector &forward = (const_cast<QuadVector &>(forwardDelta)).Normalize();
    out[6] = forward.x;
    out[7] = forward.y;
    out[8] = forward.z;

    const QuadVector &right = rightMid - leftMid;
    QuadVector &side = (const_cast<QuadVector &>(right)).Normalize();
    out[0] = side.x;
    out[1] = side.y;
    out[2] = side.z;
    /* The up axis, side x forward, is made and normalised but never stored:
     * out[3..5] is left as it was. */
    forward = QuadVector(side, forward, QuadVector::Cross);
    forward.Normalize();
    *height = (frontRight->y + frontLeft->y + backRight->y + backLeft->y) / 4.0f;
}

/* The four corners packed as one array of 12 floats. */
void QuadFrame_FromPackedCorners(float *corners, float *frame, float *height) {
    QuadFrame_FromCornerPtrs((QuadVector *)corners, (QuadVector *)(corners + 3), (QuadVector *)(corners + 6),
                             (QuadVector *)(corners + 9), frame, height);
}

/* ASSUMED: another dropped function. The file's pool starts with 0.0f
 * and 1.0f, but the code that survives uses 0.5f first (the midpoints) and
 * 1.0f only after the square root's constants. Something generated in front
 * used 0.0f and then 1.0f; its name and body are not known. */
void QuadFrame_Unused(float *frame) {
    frame[1] = 0.0f;
    frame[0] = 1.0f;
}
