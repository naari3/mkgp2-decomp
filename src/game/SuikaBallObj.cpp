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
#include "game/SuikaBallObjPhysicsPrivate.h"
#include "game/types/Vec.h"
#include "game/MapSwitchBoundsPrivate.h"
#include "game/types/mtx_fns.h"
#include "game/MtxTranslationInline.h"
struct HSD_JObj;

/* The constructor (0x80124984) loads the suika ball model and sizes it from
 * its bounding box. */
SuikaBallObj::SuikaBallObj(const char *file) {
    obj = 0;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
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
 * pushes it out and bounces it; struck with the middle of its front the
 * ball is kicked straight ahead (twice the kart's speed), off-centre at up
 * to 45 degrees (1.5 times), and grazed with a side it only spins. Then: at
 * most speed 10, moved, stopped at walls (four probes around it, bounced),
 * kept on the ground (bounced), rolled, and slowed by goal, ground or air
 * drag; gravity. */
void SuikaBallObj_UpdatePhysics(SuikaBallObj *ball, float (*kart)[4], Vec *kart_velocity, float radius) {
    Mtx kick_rotation;
    Vec contact, normal, delta, work, center, right, forward;
    float ground;
    float old_x, old_y, old_z, distance;
    unsigned char wall_hit, on_ground;
    int i, j;
    ball->hit = 0;
    distance = radius + ball->radius;
    old_x = ball->pos.x;
    old_y = ball->pos.y;
    old_z = ball->pos.z;
    if (kart && kart_velocity) {
        Mtx_GetAxisX(&right, kart);
        Mtx_GetAxisZ(&forward, kart);
        Mtx_GetTranslation(&center, kart);
        PSVECSubtract(&ball->pos, &center, &delta);
        if (PSVECMag(&delta) < distance) {
            float side_abs, side, speed;
            ball->hit = 1;
            PSVECNormalize(&delta, &delta);
            ball->pos.x = delta.x * distance + center.x;
            ball->pos.y = delta.y * distance + center.y;
            ball->pos.z = delta.z * distance + center.z;
            PSVECNormalize(&ball->velocity, &work);
            if (PSVECDotProduct(&delta, &work) < 0.0f) {
                PSVECScale(&delta, &work, -2.0f * PSVECDotProduct(&delta, &ball->velocity));
                PSVECAdd(&work, &ball->velocity, &ball->velocity);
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
                    if (side_abs <= ball->radius * ball->inner) {
                        ball->velocity.x += 2.0f * (kart[0][2] * speed);
                        ball->velocity.y += 2.0f * (kart[1][2] * speed) + 1.0f;
                        ball->velocity.z += 2.0f * (kart[2][2] * speed);
                        ball->spin = 0.0f;
                    } else if (side_abs <= ball->radius * (ball->inner + ball->outer)) {
                        float ratio = (side_abs - ball->radius * ball->inner) / (ball->radius * ball->outer);
                        if (side < 0.0f) {
                            ratio *= -1.0f;
                        }
                        PSMTXRotRad(kick_rotation, 'Y', 0.017453292f * (45.0f * ratio));
                        PSMTXConcat(kart, kick_rotation, kick_rotation);
                        ball->velocity.x += 1.5f * (kick_rotation[0][2] * speed);
                        ball->velocity.y += 1.5f * (kick_rotation[1][2] * speed) + 1.0f;
                        ball->velocity.z += 1.5f * (kick_rotation[2][2] * speed);
                        ball->spin = 0.0f;
                    } else {
                        ball->spin = speed;
                        if (side > 0.0f) {
                            ball->spinAxis.y = 1.0f;
                        } else {
                            ball->spinAxis.y = -1.0f;
                        }
                        ball->spinAxis.x = 0.0f;
                        ball->spinAxis.z = 0.0f;
                        ball->velocity.x = 0.0f;
                        ball->velocity.z = 0.0f;
                    }
                }
            }
        }
    }
    {
        float speed = PSVECMag(&ball->velocity);
        if (speed > 10.0f) {
            float scale = 10.0f / speed;
            ball->velocity.x *= scale;
            ball->velocity.y *= scale;
            ball->velocity.z *= scale;
        }
    }
    PSVECAdd(&ball->pos, &ball->velocity, &ball->pos);
    BallProbes old_points = {{{0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}}};
    old_points.v[0].x = old_x + ball->radius;
    old_points.v[0].y = old_y;
    old_points.v[0].z = old_z;
    old_points.v[1].x = old_x - ball->radius;
    old_points.v[1].y = old_y;
    old_points.v[1].z = old_z;
    old_points.v[2].x = old_x;
    old_points.v[2].y = old_y;
    old_points.v[2].z = old_z + ball->radius;
    old_points.v[3].x = old_x;
    old_points.v[3].y = old_y;
    old_points.v[3].z = old_z - ball->radius;
    BallProbes new_points = {{{0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}}};
    Mtx rolling_rotation;
    new_points.v[0].x = ball->pos.x + ball->radius;
    new_points.v[0].y = ball->pos.y;
    new_points.v[0].z = ball->pos.z;
    new_points.v[1].x = ball->pos.x - ball->radius;
    new_points.v[1].y = ball->pos.y;
    new_points.v[1].z = ball->pos.z;
    new_points.v[2].x = ball->pos.x;
    new_points.v[2].y = ball->pos.y;
    new_points.v[2].z = ball->pos.z + ball->radius;
    new_points.v[3].x = ball->pos.x;
    new_points.v[3].y = ball->pos.y;
    new_points.v[3].z = ball->pos.z - ball->radius;
    wall_hit = 0;
    for (i = 0; i < 4; i++) {
        if (Terrain_RaycastWall(&old_points.v[i], &new_points.v[i], &contact, &normal) == 1) {
            PSVECSubtract(&contact, &new_points.v[i], &delta);
            delta.y = 0.0f;
            PSVECAdd(&ball->pos, &delta, &ball->pos);
            for (j = i; j < 4; j++) {
                PSVECAdd(&new_points.v[j], &delta, &new_points.v[j]);
            }
            wall_hit = 1;
        }
    }
    if (wall_hit) {
        PSVECNormalize(&ball->velocity, &work);
        if (PSVECDotProduct(&normal, &work) > 0.0f) {
            PSVECScale(&normal, &work, -2.0f * PSVECDotProduct(&normal, &ball->velocity));
            PSVECAdd(&work, &ball->velocity, &ball->velocity);
            ball->velocity.x *= ball->restitution;
            ball->velocity.z *= ball->restitution;
        }
    }
    on_ground = 0;
    if (Terrain_GetGroundHeight(&ball->pos, &ground, 0, 0)) {
        if (ball->pos.y - ball->radius < ground) {
            ball->pos.y = ground + ball->radius;
            ball->velocity.y *= -ball->restitution;
        }
        if (ball->pos.y < 1.0f + (ground + ball->radius) && ball->pos.y > (ground + ball->radius) - 1.0f) {
            on_ground = 1;
        }
    }
    if (ball->obj) {
        if (ball->spin != 0.0f) {
            PSMTXRotAxisRad(rolling_rotation, &ball->spinAxis, 0.01f * (3.1415927f * ball->spin));
            PSMTXConcat(rolling_rotation, ball->mtx, ball->mtx);
        } else {
            float speed;
            work.x = ball->velocity.z;
            work.y = 0.0f;
            work.z = -ball->velocity.x;
            speed = PSVECMag(&work);
            if (speed > 0.0f) {
                PSMTXRotAxisRad(rolling_rotation, &work, 0.01f * (3.1415927f * speed));
                PSMTXConcat(rolling_rotation, ball->mtx, ball->mtx);
            }
        }
        ball->mtx[0][3] = ball->pos.x;
        ball->mtx[1][3] = ball->pos.y;
        ball->mtx[2][3] = ball->pos.z;
        ball->obj->DriveAnimMatrix();
    }
    if (ball->goal) {
        ball->velocity.x *= 0.9f;
        ball->velocity.z *= 0.9f;
    } else if (on_ground) {
        ball->velocity.x *= ball->groundDrag;
        ball->velocity.z *= ball->groundDrag;
    } else {
        ball->velocity.x *= ball->airDrag;
        ball->velocity.z *= ball->airDrag;
    }
    ball->velocity.y -= ball->gravity;
    ball->spin *= 0.98f;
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
