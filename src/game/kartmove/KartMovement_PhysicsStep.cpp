#include "game/kartmove/carobject_private.h"

extern const float lbl_806D96D0, lbl_806D96D4, lbl_806D9704;
extern const float lbl_806D973C, lbl_806D9740, lbl_806D974C;
extern const float lbl_806D9750, lbl_806D9754, lbl_806D9758, lbl_806D975C;
extern const float lbl_806D9760, lbl_806D9764, lbl_806D9768, lbl_806D976C;
extern const float lbl_806D9770, lbl_806D9774, lbl_806D9778, lbl_806D977C;
extern const float lbl_806D9780, lbl_806D9784, lbl_806D9788, lbl_806D978C;
extern const float lbl_806D9790, lbl_806D9794, lbl_806D9798, lbl_806D979C;
extern const float lbl_806D97A8;
extern const double lbl_806D96F0, lbl_806D96F8, lbl_806D97A0;

extern "C" {
float Car_Vec3Normalize(Vec3 *);
float Car_Vec3Length(Vec3 *);
float Car_Vec3CrossInPlace(Vec3 *, Vec3 *);
void Car_Mtx44PreRotateY(Matrix44 *, float);
void Car_Mtx44TransformPoint(Matrix44 *, Vec3 *, Vec3 *);
void KartMovement_AddHorizontalImpulse(MovementInit *, Vec3 *);
float Saturate_Double(float, float, float);
float LUT_Cosine(float);
double asin(double);
void SpeedCurve_UpdateSpeedCap(void *, float);
float KartMovement_CalcSpeedWithCoinBonus(MovementInit *, unsigned char);
void KartMovement_ApplyYaw(MovementInit *);
void KartMovement_CollisionUpdate(MovementInit *);
void KartMovement_UpdateGroundContact(MovementInit *);
void KartMovement_UpdateSuspension(MovementInit *);
void KartMovement_OrientFromCorners(MovementInit *);
unsigned char Terrain_GetGroundHeight(Vec3 *, float *, void *, void *);
}

static inline float Param(MovementInit *k, int offset) {
    return *(float *)(k->config + offset);
}
static inline float HalfPlusBase(float value) {
    return value * lbl_806D9704 + lbl_806D9768;
}
static inline float YawScale(float gain, float offset, float turnMagnitude) {
    return gain * (offset + turnMagnitude);
}
static inline float MinimumResponse(MovementInit *k) {
    return *(float *)(k->config + 0x2c) * k->mueScale;
}
static inline void Scale(Vec3 &v, float s) { v.x *= s; v.y *= s; v.z *= s; }
static inline void Add(Vec3 &v, const Vec3 &b) { v.x += b.x; v.y += b.y; v.z += b.z; }
static inline void Sub(Vec3 &v, const Vec3 &b) { v.x -= b.x; v.y -= b.y; v.z -= b.z; }
static inline void Copy(Vec3 &v, const Vec3 &b) { v.x = b.x; v.y = b.y; v.z = b.z; }
static inline float Dot(const Vec3 &a, const Vec3 &b) {
    float x = a.x*b.x;
    float y = a.y*b.y;
    float z = a.z*b.z;
    return z + (x+y);
}
static inline float Abs(float v) { return __fabs(v); }
static inline void Clear(Vec3 &v) { v.x = lbl_806D96D0; v.y = lbl_806D96D0; v.z = lbl_806D96D0; }

static inline float SteeringMagnitude(float value) {
    double magnitude = __fabs(value);
    return (float)magnitude;
}

static inline int QuantizeSteering(float value) {
    return (int)(lbl_806D9750 * value);
}

static inline void ProjectScale(Vec3 &v, float scale) {
    for (int i = 0; i < 3; ++i) (&v.x)[i] *= scale;
}
static inline void ProjectAdd(Vec3 &v, const Vec3 &b) {
    for (int i = 0; i < 3; ++i) (&v.x)[i] += (&b.x)[i];
}

static inline float ProjectionDot(float zProduct, const Vec3 &delta, const Vec3 &normal) {
    float xProduct = delta.x * normal.x;
    float yProduct = delta.y * normal.y;
    return zProduct + (xProduct + yProduct);
}

static inline void ProjectOntoGround(InitVec &delta, MovementInit *k,
                                     float x, float y, float z, float normalY, float normalZ) {
    delta.Set(x, y, z);
    delta.x = x - k->supportPoint.x;
    delta.y = y - k->supportPoint.y;
    delta.z = z - k->supportPoint.z;

    /* fakematch (permuter): MWCC takes a second normal-Z sample for the dot
     * product and assigns the product before it loads the copy's X component.
     * natural: copy the normal and scale it by -Dot(delta, normal). */
    float zProduct;
    InitVec projected((zProduct = delta.z * *(const volatile float *)&k->supportNormal.z,
                       k->supportNormal.x), normalY, normalZ);
    ProjectScale(projected, -ProjectionDot(zProduct, delta, k->supportNormal));
    ProjectAdd(projected, k->pos);
    Copy(k->supportPoint, projected);
}

static inline void ApplyLift(MovementInit *k, float lift) {
    InitVec normal(k->supportNormal.x, k->supportNormal.y, k->supportNormal.z);
    Scale(normal, lbl_806D9740 * lift);
    Add(k->supportPoint, normal);
    float height;
    if (Terrain_GetGroundHeight(&k->supportPoint, &height, 0, 0) == 1 && height > k->supportPoint.y) {
        k->supportPoint.y = height;
    }
}

static inline void ApplyDisplacement(MovementInit *k, Vec3 &displacement, float scale) {
    k->prev.Set(k->pos.x, k->pos.y, k->pos.z);
    Scale(displacement, scale);
    Add(k->pos, displacement);
}

extern "C" void KartMovement_PhysicsStep(MovementInit *k, float steering, float throttle, float brake, unsigned char active) {
    float force;
    float yawTurn;
    float turn;
    float grip = lbl_806D96D4;
    int wheelsOff = 0;
    Scale((Vec3 &)k->v1ac, k->field1bc);
    k->field2dc = 0;
    if (k->hitTimer > 0) --k->hitTimer;
    if (k->flags[0] == 0) wheelsOff = 1;
    if (k->flags[1] == 0) ++wheelsOff;
    if (k->flags[2] == 0) ++wheelsOff;
    if (k->flags[3] == 0) ++wheelsOff;
    if (wheelsOff == 4) k->airborne = 1;
    else {
        if (k->airborne == 1) k->landed = 1;
        else k->landed = 0;
        k->airborne = 0;
    }
    float quantized = (float)QuantizeSteering(steering) / 32.0f;
    float absolute = SteeringMagnitude(quantized);
    if (absolute < 0.1f) turn = lbl_806D96D0;
    else {
        float v = absolute - 0.1f;
        if (quantized < lbl_806D96D0) v = -v;
        turn = lbl_806D9758 * v;
    }
    yawTurn = -turn;
    k->steerTurn = yawTurn;
    if (k->reverseSteer == 1) k->steerTurn = -k->steerTurn;
    Scale(k->impulse, lbl_806D975C);
    if (wheelsOff != 4 && k->liftVelocity.y <= lbl_806D96D0) {
        InitVec velocity = k->velocity;
        Car_Vec3Normalize(&velocity);
        InitVec forward(k->orientation.m[2][0], k->orientation.m[2][1], k->orientation.m[2][2]);
        Car_Vec3Normalize(&forward);
        float blend = lbl_806D9704 * (1.0f + Dot(velocity, forward));
        Scale(k->velocity, blend * Param(k, 0x50) + (1.0f-blend)*Param(k, 0x54));
    }
    k->prevYaw = k->yaw;
    Matrix44 matrix;
    for (int i = 0; i < 16; ++i) ((float *)&matrix)[i] = ((float *)&k->orientation)[i];
    Car_Mtx44PreRotateY(&matrix, (float)(lbl_806D96F0 * (lbl_806D9760 * k->steerTurn)));
    matrix.m[3][0] = lbl_806D96D0; matrix.m[3][1] = lbl_806D96D0; matrix.m[3][2] = lbl_806D96D0;
    k->heading.x = lbl_806D96D0; k->heading.y = lbl_806D96D0;
    k->heading.z = lbl_806D96D4;
    Car_Mtx44TransformPoint(&matrix, &k->heading, &k->heading);
    k->throttle = lbl_806D96D0;
    if (brake > lbl_806D96D0) {
        grip = lbl_806D96D4 - brake;
        if (throttle <= lbl_806D96D0) grip *= lbl_806D9704;
    }
    if (throttle > 0.0f) k->throttle = throttle;
    Copy(k->desiredVelocity, k->heading);
    if (wheelsOff != 4 && k->liftVelocity.y <= lbl_806D96D0) {
        float speed = k->speedScale * (k->reverse == 0 ? k->driveSpeed : -k->driveSpeed);
        Scale(k->desiredVelocity, speed);
        float resistance = lbl_806D9764 * (lbl_806D96D4-grip);
        float normal = k->groundNormal.z*k->desiredVelocity.z + (k->groundNormal.x*k->desiredVelocity.x + k->groundNormal.y*k->desiredVelocity.y);
        k->desiredVelocity.x -= k->groundNormal.x * normal;
        k->desiredVelocity.y -= k->groundNormal.y * normal;
        k->desiredVelocity.z -= k->groundNormal.z * normal;
        k->velocity.x -= k->velocity.x * resistance;
        k->velocity.y -= k->velocity.y * resistance;
        k->velocity.z -= k->velocity.z * resistance;
    } else Scale(k->desiredVelocity, Car_Vec3Length(&k->velocity));
    if (!active) Clear(k->desiredVelocity);
    Copy(k->velocityDelta, k->desiredVelocity);
    Scale(k->velocityDelta, k->spdScale);
    Sub(k->velocityDelta, k->velocity);
    if (wheelsOff != 4 && k->liftVelocity.y <= lbl_806D96D0) KartMovement_AddHorizontalImpulse(k, &k->velocityDelta);
    force = Car_Vec3Length(&k->velocityDelta);
    float previousSpeed = Car_Vec3Length(&k->previousVelocity);
    float drag = Param(k, 0x18);
    float response = k->response;
    previousSpeed = drag * previousSpeed;
    force += response * previousSpeed;
    float targetSpeed = Car_Vec3Length(&k->desiredVelocity);
    if (Car_Vec3Length(&k->velocity) > targetSpeed) force *= lbl_806D9768;
    float limit = k->gripScale * (k->gripLimit + k->boostGrip);
    float targetResponse, targetDamping;
    if (force > limit) {
        targetResponse = limit / force;
        targetResponse *= k->responseScale;
        Scale(k->previousVelocity, targetResponse);
        float lower = MinimumResponse(k);
        if (targetResponse <= lower) targetResponse = lower;
        targetDamping = Param(k, 8);
    } else {
        targetDamping = Param(k, 4);
        Scale(k->previousVelocity, lbl_806D96D0);
        targetResponse = lbl_806D96D4;
    }
    {
        InitVec velocity(k->velocity.x, k->velocity.y, k->velocity.z);
        velocity.y = lbl_806D96D0;
        Car_Vec3Normalize(&velocity);
        InitVec desired(k->desiredVelocity.x, k->desiredVelocity.y, k->desiredVelocity.z);
        desired.y = lbl_806D96D0;
        Car_Vec3Normalize(&desired);
        float alignment = Dot(desired, velocity);
        if (alignment > lbl_806D96D0)
        {
            float correction = alignment*Param(k, 0x80);
            targetResponse = Saturate_Double(targetResponse + correction, MinimumResponse(k), lbl_806D96D4);
        }
        if (k->response > targetResponse) {
            k->response -= Param(k, 0x34);
            if (k->response < targetResponse) k->response = targetResponse;
        } else {
            k->response += Param(k, 0x30);
            if (k->response > targetResponse) k->response = targetResponse;
        }
        if (k->damping > targetDamping) {
            k->damping -= Param(k, 0x38);
            if (k->damping < targetDamping) k->damping = targetDamping;
        } else {
            k->damping += Param(k, 0x38);
            if (k->damping > targetDamping) k->damping = targetDamping;
        }
        Scale(k->velocityDelta, k->response);
        Add(k->velocity, k->velocityDelta);
    }
    if (wheelsOff != 4 && k->liftVelocity.y <= lbl_806D96D0) {
        float current = Car_Vec3Length(&k->velocity);
        float desiredSpeed = Car_Vec3Length(&k->desiredVelocity);
        k->atTargetSpeed = 1;
        if (current < desiredSpeed) k->atTargetSpeed = 0;
        if (k->field2fc == 1 && current < k->boostSpeed + (desiredSpeed+Param(k, 0x84))) {
            InitVec velocity(k->velocity.x, k->velocity.y, k->velocity.z);
            InitVec desired(k->desiredVelocity.x, k->desiredVelocity.y, k->desiredVelocity.z);
            {
                InitVec extra(desired.x, desired.y, desired.z);
                Car_Vec3Normalize(&extra);
                Scale(extra, *(float *)(k->config + 0x84) + k->boostSpeed);
                Add(desired, extra);
                Scale(desired, lbl_806D9704+k->boostAccel);
                Add(velocity, desired);
            }
            Car_Vec3Normalize(&velocity);
            Scale(velocity, lbl_806D9704*(current/desiredSpeed));
            Add(k->velocity, velocity);
        }
    }
    brake = Saturate_Double(k->spdScale * LUT_Cosine(lbl_806D974C*(k->currentSpeed/lbl_806D9770)+lbl_806D976C)+lbl_806D96D4, lbl_806D9768, lbl_806D96D4);
    if (k->field2fc == 1 || k->field2fd == 1) brake *= lbl_806D9774*Param(k, 0x18);
    else {
        Saturate_Double(lbl_806D9768+k->response, lbl_806D96D0, lbl_806D96D4);
        float response = k->response;
        float drag = Param(k, 0x18);
        brake *= lbl_806D9778 * (lbl_806D96D4 - response) + lbl_806D977C * (drag * response);
    }
    {
        InitVec velocity(k->velocity.x, k->velocity.y, k->velocity.z);
        Scale(velocity, 1.0f / 60.0f);
        float angle = SteeringMagnitude(lbl_806D9760*k->steerTurn);
        float speed = Car_Vec3Length(&velocity);
        if (angle > lbl_806D96D0 && speed > lbl_806D96D0) {
            float delta = (float)(lbl_806D96F8*(float)asin(speed/(brake/LUT_Cosine((float)(lbl_806D96F0*angle)))));
            if (k->airborne == 1 || k->liftVelocity.y > lbl_806D96D0) delta = lbl_806D96D0;
            if (k->liftVelocity.y > lbl_806D96D0) delta += Abs(lbl_806D9784*yawTurn);
            k->prevYaw = k->yaw;
            if (k->steerTurn > lbl_806D96D0) { k->yaw += delta; k->yawDelta = delta; }
            else { k->yaw -= delta; k->yawDelta = -delta; }
        }
    }
    if (k->liftVelocity.y > lbl_806D96D0) {
        k->liftVelocity.y += lbl_806D9788;
        if (k->liftVelocity.y < lbl_806D96D0) k->liftVelocity.y = lbl_806D96D0;
        k->fallVelocity.y = lbl_806D96D0;
    } else {
        if (wheelsOff != 4) k->jumping = 0;
        if (k->jumping == 1 && k->supportPoint.y >= k->orientation.m[3][1]) k->jumping = 0;
    }
    if (wheelsOff != 0 && k->liftVelocity.y <= lbl_806D96D0) {
        k->fallVelocity.y += lbl_806D978C;
        float magnitude = Abs(k->fallVelocity.y);
        if (magnitude > k->maxFallSpeed) k->fallVelocity.y *= k->maxFallSpeed / magnitude;
    }
    {
        float dx = k->velocity.x;
        float dz = k->velocity.z;
        float dy = k->liftVelocity.y+(k->velocity.y+k->fallVelocity.y);
        float dxOut = (1.0f / 60.0f) * ((1.0f / 120.0f) * dx + dx);
        float dzOut = (1.0f / 60.0f) * ((1.0f / 120.0f) * dz + dz);
        float dyOut = (1.0f / 60.0f) * ((1.0f / 120.0f) * dy + dy);
        InitVec displacement(dxOut, dyOut, dzOut);
        ApplyDisplacement(k, displacement, lbl_806D973C+k->coinBonus);
        Add(k->pos, k->positionOffset);
        Add(k->pos, (Vec3 &)k->v1ac);
    }
    Copy(k->previousVelocity, k->velocity);
    Scale(k->previousVelocity, Param(k, 0x60));
    if (k->airborne == 0) {
        InitVec velocity(k->velocity.x, k->velocity.y, k->velocity.z);
        velocity.y = lbl_806D96D0;
        Car_Vec3Normalize(&velocity);
        InitVec desired(k->desiredVelocity.x, k->desiredVelocity.y, k->desiredVelocity.z);
        desired.y = lbl_806D96D0;
        Car_Vec3Normalize(&desired);
        float angle = Car_Vec3CrossInPlace(&velocity, &desired);
        angle = Saturate_Double(angle, lbl_806D9794, lbl_806D96D4);
        angle = (float)(lbl_806D96F8*(float)asin(angle));
        angle = Saturate_Double(angle, -Param(k, 0x6c), Param(k, 0x6c));
        float yawCorrection = angle;
        if (Abs(angle) > Param(k, 0x64)) {
            k->field2dc = 1;
            if (k->field2fc == 1 || k->field2fd == 1) {
                float basis = angle;
                basis *= Param(k, 0x70);
                yawCorrection -= lbl_806D9704 * angle;
                yawCorrection *= yawTurn * Param(k, 0x74);
                k->yaw -= basis + yawCorrection;
            } else {
                float offset = *(const float *)(k->config + 0x78);
                float gain = *(const float *)(k->config + 0x7c);
                float turnMagnitude = Abs(turn);
                yawCorrection *= YawScale(gain, offset, turnMagnitude);
                k->yaw -= yawCorrection;
            }
        } else if (lbl_806D96D0 == k->steerTurn) {
            yawCorrection *= Param(k, 0x68);
            k->yaw += yawCorrection;
        }
    }
    {
    InitVec scaled(k->velocity.x, k->velocity.y, k->velocity.z);
    Scale(scaled, 1.0f / 60.0f);
    if (active == 1) { k->field18 = lbl_806D9798*(lbl_806D96D4-grip); k->field1c = lbl_806D96D4; }
    else { k->field18 = lbl_806D96D0; k->field1c = lbl_806D979C; }
    {
        InitVec velocity = k->velocity;
        velocity.y = lbl_806D96D0;
        Car_Vec3Normalize(&velocity);
        InitVec forward(k->orientation.m[2][0], k->orientation.m[2][1], k->orientation.m[2][2]);
        forward.y = lbl_806D96D0;
        Car_Vec3Normalize(&forward);
        float speed = Car_Vec3Length(&k->velocity);
        float factor = Saturate_Double(HalfPlusBase(lbl_806D96D4 + Dot(velocity, forward)), lbl_806D9704, lbl_806D96D4);
        SpeedCurve_UpdateSpeedCap(&k->speedClass, (float)(lbl_806D97A0*(speed*factor)));
    }
    }
    k->currentSpeed = KartMovement_CalcSpeedWithCoinBonus(k, 0);
    {
        InitVec forward(k->orientation.m[2][0], k->orientation.m[2][1], k->orientation.m[2][2]);
        float sign = Dot(k->velocity, forward) > lbl_806D96D0 ? lbl_806D96D4 : lbl_806D9794;
        float invX = lbl_806D96D4/Param(k, 0x88);
        float invY = lbl_806D96D4/Param(k, 0x8c);
        k->wheelSpin += sign*(lbl_806D9780*(invX*Car_Vec3Length(&k->velocity)));
        float rotation = k->speedScale*(invY*(k->reverse == 0 ? k->driveSpeed : -k->driveSpeed));
        float minimum = invY*Car_Vec3Length(&k->velocity);
        if (Abs(rotation) < Abs(minimum)) rotation = minimum;
        if (active == 1) k->driveWheelSpin += lbl_806D9780*rotation;
    }
    KartMovement_ApplyYaw(k);
    k->hit = 0; k->frontHit = 0; k->rearHit = 0;
    KartMovement_CollisionUpdate(k);
    KartMovement_UpdateGroundContact(k);
    Clear(k->impulse);
    KartMovement_UpdateSuspension(k);
    KartMovement_OrientFromCorners(k);
    unsigned char collision = k->hit;
    k->hit = 0;
    KartMovement_CollisionUpdate(k);
    k->hit = collision;
    for (int i = 0; i < 16; ++i) ((float *)&k->previous)[i] = ((float *)&k->orientation)[i];
    float offset = lbl_806D96D0;
    offset *= lbl_806D97A8;
    k->previous.m[3][1] = k->previous.m[3][1] - offset;
    {
        InitVec delta;
        ProjectOntoGround(delta, k, k->pos.x, k->pos.y, k->pos.z, k->supportNormal.y, k->supportNormal.z);
    }
    float lift = Car_Vec3Length(&k->liftVelocity);
    if (lift > lbl_806D96D0) {
        ApplyLift(k, lift);
    }
    for (int i = 0; i < 16; ++i) ((float *)&k->matrixD8)[i] = ((float *)&k->orientation)[i];
    Clear(k->positionOffset);
}
