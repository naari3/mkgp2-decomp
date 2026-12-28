/* SuikaBallObj: the watermelon ball model and its rolling physics.
 * .text 0x801240B4..0x80124AE8. The unit is compiled with -inline deferred,
 * so the image has the functions in the reverse of this order (Render
 * first, the constructor last), while .rodata 0x80355900..0x80355978 keeps
 * the order of the source: the constructor's two zero bounds, then the two
 * zero probe sets of UpdatePhysics. All four are the images of local
 * aggregate initialisers. */
#include "game/types/SuikaBallObj.h"
#include "game/clNormal3D.h"
#include "game/types/size_t.h"
#include "game/types/operator_new.h"
#include "game/types/clNormal3D.h"
#include "game/types/Vec.h"
#include "game/MapSwitchBoundsPrivate.h"
#include "game/types/mtx_fns.h"
#include "game/MtxTranslationInline.h"
#include "game/types/MtxTypes.h"
#include "game/types/BallProbes.h"
#include "game/Terrain.h"

/* Declarations SuikaBallObj::UpdatePhysics (0x801240E4) uses; the ball is a
 * SuikaBallObj (game/types/SuikaBallObj.h).
 * Vec/Mtx mirror dolphin/mtx.h; that header currently requires unavailable
 * standard headers through dolphin/types.h in this TU flag recipe. */

struct HSD_JObj;

/* The constructor (0x80124984) loads the suika ball model and sizes it from
 * its bounding box. */
SuikaBallObj::SuikaBallObj(const char *file) {
    obj = 0;
    SetPos(0.0f, 0.0f, 0.0f);
    velocity.x = 0.0f;
    velocity.y = 0.0f;
    velocity.z = 0.0f;
    spinAxis.x = 0.0f;
    spinAxis.y = 0.0f;
    spinAxis.z = 0.0f;
    radius = 5.0f;
    spin = 0.0f;
    hit = 0;
    goal = 0;
    inner = 0.3f;
    outer = 0.4f;
    restitution = 0.8f;
    gravity = 0.1f;
    airDrag = 0.98f;
    groundDrag = 0.96f;
    clNormal3D *p = new clNormal3D(file, 0);
    obj = p;
    if (p != 0) {
        Vec min = { 0.0f, 0.0f, 0.0f };
        Vec max = { 0.0f, 0.0f, 0.0f };
        if (JObjTree_GetBounds(obj->GetRootJObj(), &min, &max)) {
            radius = 0.5f * (max.x - min.x);
        }
        PSMTXIdentity(mtx);
        obj->BindMatrixSource(mtx, 0);
    }
}

/* The destructor (0x8012491C) frees the model. */
SuikaBallObj::~SuikaBallObj() {
    if (obj != 0) {
        delete obj;
    }
    obj = 0;
}
extern "C" {
/* One frame of the watermelon ball. A kart (when given) that touches it
 * pushes it out and bounces it; hit near the kart's centre line the ball
 * is kicked along the kart's heading (twice its speed), a little off it at
 * up to 45 degrees (1.5 times), and further out it only spins. Then: at
 * most speed 10, moved, stopped at walls (four probes around it, bounced),
 * kept on the ground (bounced), rolled, and slowed by goal, ground or air
 * drag; gravity. */
void SuikaBallObj::UpdatePhysics(float (*kart)[4], Vec *kart_velocity, float radius) {
    Mtx kick_rotation;
    Vec contact, normal, delta, work, center, right, forward;
    float ground;
    float old_x, old_y, old_z, distance;
    unsigned char wall_hit, on_ground;
    int i, j;
    hit = 0;
    distance = radius + this->radius;
    old_x = pos.x;
    old_y = pos.y;
    old_z = pos.z;
    if (kart && kart_velocity) {
        Mtx_GetAxisX(&right, kart);
        Mtx_GetAxisZ(&forward, kart);
        Mtx_GetTranslation(&center, kart);
        PSVECSubtract(&pos, &center, &delta);
        if (PSVECMag(&delta) < distance) {
            float side_abs, side, speed;
            hit = 1;
            PSVECNormalize(&delta, &delta);
            pos.x = delta.x * distance + center.x;
            pos.y = delta.y * distance + center.y;
            pos.z = delta.z * distance + center.z;
            PSVECNormalize(&velocity, &work);
            if (PSVECDotProduct(&delta, &work) < 0.0f) {
                PSVECScale(&delta, &work, -2.0f * PSVECDotProduct(&delta, &velocity));
                PSVECAdd(&work, &velocity, &velocity);
            }
            work.x = delta.x * radius;
            work.y = delta.y * radius;
            work.z = delta.z * radius;
            {
                float forward_dot = PSVECDotProduct(&work, &forward);
                if (forward_dot) {
                    side = PSVECDotProduct(&work, &right);
                    if (side < 0.0f) {
                        side_abs = -side;
                    } else {
                        side_abs = side;
                    }
                    speed = PSVECMag(kart_velocity);
                    if (side_abs <= this->radius * inner) {
                        velocity.x += 2.0f * (kart[0][2] * speed);
                        velocity.y += 2.0f * (kart[1][2] * speed) + 1.0f;
                        velocity.z += 2.0f * (kart[2][2] * speed);
                        spin = 0.0f;
                    } else if (side_abs <= this->radius * (inner + outer)) {
                        float ratio = (side_abs - this->radius * inner) / (this->radius * outer);
                        if (side < 0.0f) {
                            ratio *= -1.0f;
                        }
                        PSMTXRotRad(kick_rotation, 'Y', 0.017453292f * (45.0f * ratio));
                        PSMTXConcat(kart, kick_rotation, kick_rotation);
                        velocity.x += 1.5f * (kick_rotation[0][2] * speed);
                        velocity.y += 1.5f * (kick_rotation[1][2] * speed) + 1.0f;
                        velocity.z += 1.5f * (kick_rotation[2][2] * speed);
                        spin = 0.0f;
                    } else {
                        spin = speed;
                        if (side > 0.0f) {
                            spinAxis.y = 1.0f;
                        } else {
                            spinAxis.y = -1.0f;
                        }
                        spinAxis.x = 0.0f;
                        spinAxis.z = 0.0f;
                        velocity.x = 0.0f;
                        velocity.z = 0.0f;
                    }
                }
            }
        }
    }
    {
        float speed = PSVECMag(&velocity);
        if (speed > 10.0f) {
            float scale = 10.0f / speed;
            velocity.x *= scale;
            velocity.y *= scale;
            velocity.z *= scale;
        }
    }
    PSVECAdd(&pos, &velocity, &pos);
    BallProbes old_points = {{{0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}}};
    old_points.v[0].x = old_x + this->radius;
    old_points.v[0].y = old_y;
    old_points.v[0].z = old_z;
    old_points.v[1].x = old_x - this->radius;
    old_points.v[1].y = old_y;
    old_points.v[1].z = old_z;
    old_points.v[2].x = old_x;
    old_points.v[2].y = old_y;
    old_points.v[2].z = old_z + this->radius;
    old_points.v[3].x = old_x;
    old_points.v[3].y = old_y;
    old_points.v[3].z = old_z - this->radius;
    BallProbes new_points = {{{0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}}};
    Mtx rolling_rotation;
    new_points.v[0].x = pos.x + this->radius;
    new_points.v[0].y = pos.y;
    new_points.v[0].z = pos.z;
    new_points.v[1].x = pos.x - this->radius;
    new_points.v[1].y = pos.y;
    new_points.v[1].z = pos.z;
    new_points.v[2].x = pos.x;
    new_points.v[2].y = pos.y;
    new_points.v[2].z = pos.z + this->radius;
    new_points.v[3].x = pos.x;
    new_points.v[3].y = pos.y;
    new_points.v[3].z = pos.z - this->radius;
    wall_hit = 0;
    for (i = 0; i < 4; i++) {
        if (Terrain_RaycastWall(&old_points.v[i], &new_points.v[i], &contact, &normal) == 1) {
            PSVECSubtract(&contact, &new_points.v[i], &delta);
            delta.y = 0.0f;
            PSVECAdd(&pos, &delta, &pos);
            for (j = i; j < 4; j++) {
                PSVECAdd(&new_points.v[j], &delta, &new_points.v[j]);
            }
            wall_hit = 1;
        }
    }
    if (wall_hit) {
        PSVECNormalize(&velocity, &work);
        if (PSVECDotProduct(&normal, &work) > 0.0f) {
            PSVECScale(&normal, &work, -2.0f * PSVECDotProduct(&normal, &velocity));
            PSVECAdd(&work, &velocity, &velocity);
            velocity.x *= restitution;
            velocity.z *= restitution;
        }
    }
    on_ground = 0;
    if (Terrain_GetGroundHeight(&pos, &ground, 0, 0)) {
        if (pos.y - this->radius < ground) {
            pos.y = ground + this->radius;
            velocity.y *= -restitution;
        }
        if (pos.y < 1.0f + (ground + this->radius) && pos.y > (ground + this->radius) - 1.0f) {
            on_ground = 1;
        }
    }
    if (obj) {
        if (spin != 0.0f) {
            PSMTXRotAxisRad(rolling_rotation, &spinAxis, 0.01f * (3.1415927f * spin));
            PSMTXConcat(rolling_rotation, mtx, mtx);
        } else {
            float speed;
            work.x = velocity.z;
            work.y = 0.0f;
            work.z = -velocity.x;
            speed = PSVECMag(&work);
            if (speed > 0.0f) {
                PSMTXRotAxisRad(rolling_rotation, &work, 0.01f * (3.1415927f * speed));
                PSMTXConcat(rolling_rotation, mtx, mtx);
            }
        }
        mtx[0][3] = pos.x;
        mtx[1][3] = pos.y;
        mtx[2][3] = pos.z;
        obj->DriveAnimMatrix();
    }
    if (goal) {
        velocity.x *= 0.9f;
        velocity.z *= 0.9f;
    } else if (on_ground) {
        velocity.x *= groundDrag;
        velocity.z *= groundDrag;
    } else {
        velocity.x *= airDrag;
        velocity.z *= airDrag;
    }
    velocity.y -= gravity;
    spin *= 0.98f;
}

/* 0x801240B4: draws the model if it was loaded. */
int SuikaBallObj::Render() {
    clNormal3D *jobj = obj;
    if (jobj != 0) {
        return jobj->RenderJObjTree(7);
    }
    return (int)jobj;
}
}
