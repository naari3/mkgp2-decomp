#include "game/MathInline.h"
#include "libc/stddef.h"
#include "game/kartmove/collision_private.h"

#pragma fp_contract off
static inline float LengthSquared(const CollisionVec& v) {
    return v.z*v.z + (v.x*v.x + v.y*v.y);
}
#pragma fp_contract on
static inline void Normalize(CollisionVec& v) {
    float len = LengthSquared(v);
    len = MathInline_sqrtf(len);
    if (len <= 0.0f) {
        v.z = 0.0f; v.y = 0.0f; v.x = 0.0f;
    } else {
        float scale = lbl_806D96D4 / len;
        float x = v.x, y = v.y, z = v.z;
        x *= scale; y *= scale; z *= scale;
        v.x = x; v.y = y; v.z = z;
    }
}
static inline void ScaleCollisionVector(CollisionVec &v, float scale) {
    v.x *= scale;
    v.y *= scale;
    v.z *= scale;
}
static inline void SetJumpNormal(Vec3 &n, float x, float y, float z) {
    n.x = x;
    n.y = y;
    n.z = z;
}
struct CollisionMatrix {
    float m[16];
    void Identity() {
        m[15] = m[10] = m[5] = m[0] = lbl_806D96D0;
        m[4] = m[3] = m[2] = m[1] = lbl_806D96D0;
        m[9] = m[8] = m[7] = m[6] = lbl_806D96D0;
        m[14] = m[13] = m[12] = m[11] = lbl_806D96D0;
        m[0] = m[5] = m[10] = m[15] = lbl_806D96D4;
    }
    void Scale(float scale) {
        for (int row = 0; row < 3; ++row) {
            m[row*4] *= scale;
            m[row*4+1] *= scale;
            m[row*4+2] *= scale;
        }
    }
    void Transform(const Vec3& v, CollisionVec& out) const {
        float vx=v.x,vy=v.y,vz=v.z;
        out.x = m[12] + (vz*m[8] + (m[0]*vx + vy*m[4]));
        out.y = m[13] + (vz*m[9] + (m[1]*vx + vy*m[5]));
        out.z = m[14] + (vz*m[10] + (vx*m[2] + vy*m[6]));
    }
    void MultiplyRows(const CollisionMatrix& b, const float *&row) {
        float out[16];
        const float *column;
        float *output = out;
        const float *right = b.m;
        int n = 0;
        for (int i = 0; i < 4; i++) {
            column = right;
            for (int j = 0; j < 4; j++, column++) {
                float value = row[0] * column[0];
                value += row[1] * column[4];
                value += row[2] * column[8];
                value += row[3] * column[12];
                output[n + j] = value;
            }
            row += 4;
            n += 4;
        }
        for (int i = 0; i < 16; ++i) m[i] = out[i];
    }
    static void MultiplyKart(const CollisionMatrix& b, KartCollisionState *kart, float (&out)[16]) {
        const char *base;
        const float *column;
        float *output = out;
        const float *right = b.m;
        int n = 0;
        int i=0;
        base = reinterpret_cast<const char *>(kart);
        for (;i<4;i++) {
            const float *row = reinterpret_cast<const float *>(base + offsetof(KartCollisionState, matrix));
            column = right;
            for (int j = 0; j < 4; j++, column++) {
                float value = row[0] * column[0];
                value += row[1] * column[4];
                value += row[2] * column[8];
                value += row[3] * column[12];
                output[n + j] = value;
            }
            base += 4 * sizeof(float);
            n += 4;
        }
        for (int i = 0; i < 16; ++i) kart->matrix[i] = out[i];
    }
};
#pragma fp_contract off
static inline float PlainDot(const CollisionVec& a, const CollisionVec& b) {
    float x = a.x*b.x;
    float y = a.y*b.y;
    float z = a.z*b.z;
    return z + (x + y);
}
#pragma fp_contract on
static inline void RemoveNormal(Vec3& v, const Vec3& n) {
    float dot = v.z*n.z + (v.x*n.x + v.y*n.y);
    v.x -= n.x*dot; v.y -= n.y*dot; v.z -= n.z*dot;
}

extern "C" void KartMovement_CollisionUpdate(KartCollisionState* k) {
    CollisionVec previous(k->prevPos.x, k->prevPos.y, k->prevPos.z);
    Vec3 point, normal;
    CollisionVec *cp;
    int retries = 0;
    if (Terrain_RaycastWall(&previous, &k->pos, &point, &normal) == 1) {
        k->pos.x = point.x;
        k->pos.z = point.z;
    }
    CollisionVec forward(k->matrix[8], k->matrix[9], k->matrix[10]);
    Normalize(forward);
    CollisionVec up(k->matrix[4], k->matrix[5], k->matrix[6]);
    Normalize(up);
    float len = MathInline_sqrtf(LengthSquared(up));
    ScaleCollisionVector(up, lbl_806D9718 * (lbl_806D96D4 - len));
    unsigned char collided;
    CollisionVec hitPoint, hitNormal, contact;
    cp = &contact;
    do {
        collided = 0;
        for (int corner = 0; corner < 4; ++corner) {
            CollisionMatrix transform;
            for (int j = 0; j < 16; ++j) transform.m[j] = k->matrix[j];
            transform.Scale(k->scale);
            const Vec3* local = &k->params->probes[corner];
            transform.Transform(*local, *cp);
            if (Terrain_RaycastWall(&k->pos, cp, &hitPoint, &hitNormal) != 1) continue;
            k->wallPoint.x = hitPoint.x; k->wallPoint.y = hitPoint.y; k->wallPoint.z = hitPoint.z;
            hitPoint.x -= cp->x; hitPoint.y -= cp->y; hitPoint.z -= cp->z;
            hitPoint.y = lbl_806D96D0;
            k->pos.x += hitPoint.x; k->pos.y += hitPoint.y; k->pos.z += hitPoint.z;
            k->matrix[12] = k->pos.x; k->matrix[14] = k->pos.z;
            if (corner < 2) {
                Saturate_Double(PlainDot(forward, hitNormal), lbl_806D9704, lbl_806D96D4);
                float yawChange = lbl_806D971C * k->steering;
                float c, s;
                double angle = lbl_806D96F0 * yawChange;
                k->yaw += yawChange;
                CollisionMatrix identity, rotation;
                float kartProduct[16];
                const float *rotationRow=rotation.m;
                identity.Identity(); rotation.Identity();
                c = (float)cos((float)angle);
                s = (float)sin((float)angle);
                rotation.m[0] = c; rotation.m[8] = s; rotation.m[10] = c; rotation.m[2] = -s;
                rotation.MultiplyRows(identity,rotationRow);
                identity = rotation;
                CollisionMatrix::MultiplyKart(identity,k,kartProduct);
                k->matrix[12] = k->pos.x; k->matrix[13] = k->pos.y; k->matrix[14] = k->pos.z;
                float vx = k->velocity.x, vy = k->velocity.y, vz = k->velocity.z;
                /* fakematch: an unused intrinsic result is kept by the frontend and
                 * deleted at register allocation. Until then its fdivs occupies the
                 * FPU, so every matrix coefficient and the 1.0f argument below are
                 * loaded before the first multiply, and the block is scheduled again
                 * afterwards (docs/regalloc_patterns.md section 112).
                 * natural: unknown; some unused value computed from the old velocity. */
#ifdef __MWERKS__
                float slope = __fabsf(vx / vz);
#endif
                k->velocity.x = identity.m[12] + (vz*identity.m[8] + (identity.m[0]*vx + vy*identity.m[4]));
                k->velocity.y = identity.m[13] + (vz*identity.m[9] + (identity.m[1]*vx + vy*identity.m[5]));
                k->velocity.z = identity.m[14] + (vz*identity.m[10] + (vx*identity.m[2] + vy*identity.m[6]));
                float groundHeight;
                if (Terrain_GetGroundHeightWithPenetration(&contact, &groundHeight, 0, 0, lbl_806D96D4) == 1) {
                    float height = groundHeight - cp->y;
                    if (height > lbl_806D9720 && height < lbl_806D9718 && k->groundSpeed > lbl_806D9724) {
                        float speed = lbl_806D9728*k->speed;
                        float maxSpeed = k->speedTable[k->speedClass].maxSpeed;
                        if (speed > maxSpeed) speed = maxSpeed;
                        k->speed = speed;
                        int count = 0;
                        if (k->grounded[0] == 1) count = 1;
                        if (k->grounded[1] == 1) ++count;
                        if (k->grounded[2] == 1) ++count;
                        if (k->grounded[3] == 1) ++count;
                        if (count > 1 && !(k->jumpTimer > lbl_806D96D0)) {
                            k->jumpTimer = lbl_806D9700 * (lbl_806D96D4-k->matrix[5]) + lbl_806D972C;
                            SetJumpNormal(k->jumpNormal,k->matrix[4],k->matrix[5],k->matrix[6]);
                            RemoveNormal(k->velocity, k->jumpNormal);
                            k->acceleration.z = k->acceleration.y = k->acceleration.x = lbl_806D96D0;
                            k->jumpOrigin = k->pos;
                            k->jumping = 1;
                        }
                    }
                }
                k->frontHit = 1;
                CollisionVec n;
                // fakematch: sample Z before X and Y, as in the original collision-normal copy.
                float nz = *static_cast<const volatile float *>(&hitNormal.z);
                float ny=hitNormal.y;
                float nx=hitNormal.x;
                n.y=ny; n.x=nx; n.z=nz;
                if (k->hitTimer == 0) {
                    float damping=k->wallDamping;
                    k->velocity.x *= damping; k->velocity.y *= damping; k->velocity.z *= damping;
                    k->velocity.x += hitNormal.x; k->velocity.y += hitNormal.y; k->velocity.z += hitNormal.z;
                }
                n.x *= lbl_806D9730; n.y *= lbl_806D9730; n.z *= lbl_806D9730;
                float dot = k->velocity.z*n.z + (k->velocity.x*n.x + k->velocity.y*n.y);
                k->velocity.x -= n.x*dot; k->velocity.y -= n.y*dot; k->velocity.z -= n.z*dot;
                k->hitTimer = 15;
                if (k->speed > lbl_806D9734) {
                    float speed = lbl_806D9738*k->speed;
                    float maxSpeed = k->speedTable[k->speedClass].maxSpeed;
                    if (speed > maxSpeed) speed = maxSpeed;
                    k->speed = speed;
                }
            } else {
                k->rearHit = 1;
            }
            k->hit = 1;
            collided = 1;
            ++retries;
            k->angularVelocity.z = k->angularVelocity.y = k->angularVelocity.x = lbl_806D96D0;
            break;
        }
    } while (collided && retries < 16);
}
