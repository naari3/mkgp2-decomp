#include "game/KartPhysicsCollisionForcePrivate.h"
#include "game/types/Vec.h"

static inline void set_vector(volatile Vec &dest, float x, float y, float z) {
    dest.x = x;
    dest.y = y;
    dest.z = z;
}

extern "C" {
void PSVECScale(const Vec *src, Vec *dst, float scale);
extern const float lbl_806DA4B4, lbl_806DA4B8;
extern float lbl_806D1940;
extern float lbl_806D1944;
}

static inline float vector_length(const PhysicsPlainVec &v) {
    float value = (v.x * v.x + v.y * v.y) + v.z * v.z;
    volatile float result;

    if (value > 0.0f) {
        double estimate = __frsqrte(value);
        estimate = 0.5 * estimate * (3.0 - value * (estimate * estimate));
        estimate = 0.5 * estimate * (3.0 - value * (estimate * estimate));
        estimate = 0.5 * estimate * (3.0 - value * (estimate * estimate));
        result = value * estimate;
        return result;
    }

    return value;
}

/* fakematch: ordered loads preserve the component registers through damping.
 * natural: subtract the push vector from the position component by component. */
static inline void subtract_vector(PhysicsPlainVec &dest, const Vec &src) {
    float x = static_cast<const volatile PhysicsPlainVec &>(dest).x;
    dest.x = x - src.x;
    dest.y -= src.y;
    dest.z -= src.z;
}

static inline void set_scaled(volatile Vec &dest, float ax, float ay, float az, float factor) {
    dest.x = ax * factor;
    dest.y = ay * factor;
    dest.z = az * factor;
}

static inline void apply_push(CollisionForceState *self, Vec &push) {
    float dx;
    float dy;
    float dz;
    float scale;
    int timer;
    const volatile PhysicsPlainVec &source = self->push;
    float rawZ = source.z;
    float rawY = source.y;
    float rawX = self->push.x;
    volatile Vec &snapshot = push;
    snapshot.y = rawY;
    snapshot.x = rawX;
    snapshot.z = rawZ;

    if (self->airborne == 0) {
        /* Original damping is one ULP below 0.6f. */
        scale = 0.599999964f;
        dx = rawX * scale;
        dy = rawY * scale;
        dz = rawZ * scale;
        set_vector(push, dx, dy, dz);

        timer = self->landingTimer;
        if (timer > 0) {
            scale = (float)(20 - timer) / 20.0f;
            set_scaled(push, dx, dy, dz, scale);
        }
    }

    subtract_vector(self->position, push);
}

#pragma exceptions on
extern "C" void KartPhysics_ApplyCollisionForce(CollisionForceState *self) {
    float gain;
    float turn;
    float dx;
    PhysicsCollisionVec offset;
    Vec callVec;
    Vec push;
    float len;
    float limit;
    float scale;
    float dy;
    float angleDelta;
    float dz;

    len = vector_length(self->impact);
    limit = lbl_806D1940;
    if (limit < len) {
        scale = limit / len;
        self->impact.x *= scale;
        self->impact.y *= scale;
        self->impact.z *= scale;
    }

    if (self->applyForce != 0) {
        self->position.x -= self->impact.x;
        self->position.y -= self->impact.y;
        self->position.z -= self->impact.z;
    }

    scale = 0.92f;
    self->impact.x *= scale;
    self->impact.y *= scale;
    self->impact.z *= scale;

    dx = self->position.x - self->previous.x;
    dy = self->position.y - self->previous.y;
    dz = self->position.z - self->previous.z;
    double magnitude = __fabs(self->yaw - self->collisionYaw);
    angleDelta = (float)magnitude;
    offset.set(dx, dy, dz);

    if (0.0f < angleDelta) {
        /* fakematch: fetch both coefficients before filling the SDK vector.
         * natural: scale the offset by (1.1f + angleDelta) squared times 0.009f. */
        turn = static_cast<const volatile float &>(lbl_806DA4B4);
        gain = static_cast<const volatile float &>(lbl_806DA4B8);
        turn += angleDelta;
        turn *= turn;
        set_vector(callVec, dx, dy, dz);
        PSVECScale(&callVec, &callVec, turn * gain);
        self->push.x += callVec.x;
        self->push.y += callVec.y;
        self->push.z += callVec.z;
    }

    len = vector_length(self->push);
    limit = lbl_806D1944;
    if (limit < len) {
        scale = limit / len;
        self->push.x *= scale;
        self->push.y *= scale;
        self->push.z *= scale;
    }

    if (self->applyForce != 0) {
        apply_push(self, push);
    }

    scale = 0.88f;
    self->push.x *= scale;
    self->push.y *= scale;
    self->push.z *= scale;
}

#pragma exceptions reset
