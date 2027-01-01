/* Frames from four corners. Built with -inline deferred: the functions are
 * generated from the last to the first, so the source runs against the
 * addresses. The copy of Vec3c's inline destructor is the first in link order;
 * every other unit's is dropped by the linker. */
#include "game/QuadFrame.h"
#include "game/types/Vec3c.h"
#include "dolphin/mtx.h"
#include "game/MathInline.h"

static void Midpoint(Vec3c *out, const Vec3c *a, const Vec3c *b);
static void DivideOrClear(Vec3c *v, float len);

/* A frame from four corners, the front pair and the back pair. Writes the
 * side axis (from the left edge towards the right one) to out[0..2], the forward
 * axis (back towards front) to out[6..8], and the corners' mean height. */
void QuadFrame_FromCornerPtrs(const Vec3c *frontLeft, const Vec3c *frontRight, const Vec3c *backLeft,
                              const Vec3c *backRight, float *out, float *height) {
    Vec3c frontMid, backMid, leftMid, rightMid;
    Midpoint(&frontMid, frontLeft, frontRight);
    Midpoint(&backMid, backLeft, backRight);
    Midpoint(&leftMid, frontLeft, backLeft);
    Midpoint(&rightMid, frontRight, backRight);

    Vec3c forward(frontMid.x - backMid.x, frontMid.y - backMid.y, frontMid.z - backMid.z);
    DivideOrClear(&forward, forward.Length());
    out[6] = forward.x;
    out[7] = forward.y;
    out[8] = forward.z;

    Vec3c side(rightMid.x - leftMid.x, rightMid.y - leftMid.y, rightMid.z - leftMid.z);
    DivideOrClear(&side, side.Length());
    out[0] = side.x;
    out[1] = side.y;
    out[2] = side.z;
    /* The up axis, side x forward, is made and normalised but never stored:
     * out[3..5] is left as it was. */
    CrossVec(&forward, &side, &forward);
    DivideOrClear(&forward, forward.Length());
    *height = (frontRight->y + frontLeft->y + backRight->y + backLeft->y) / 4.0f;
}

/* The four corners packed as one array of 12 floats. */
void QuadFrame_FromPackedCorners(float *corners, float *frame, float *height) {
    QuadFrame_FromCornerPtrs((Vec3c *)corners, (Vec3c *)(corners + 3), (Vec3c *)(corners + 6),
                             (Vec3c *)(corners + 9), frame, height);
}

static void Midpoint(Vec3c *out, const Vec3c *a, const Vec3c *b) {
    out->Set(0.5f * a->x + 0.5f * b->x, 0.5f * a->y + 0.5f * b->y, 0.5f * a->z + 0.5f * b->z);
}

/* v / len, or the zero vector when `len` is not positive. */
static void DivideOrClear(Vec3c *v, float len) {
    if (len <= 0.0f) {
        v->x = v->y = v->z = 0.0f;
    } else {
        v->Scale(1.0f / len);
    }
}
