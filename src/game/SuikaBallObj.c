/* ---- SuikaBallObj_Render.c ---- */
/* SuikaBallObj_Render
 *
 * 0x801240B4 (size 0x30). Conditional tail-call wrapper around
 * Object_RenderJObjTree (Object_RenderJObjTree). Dereferences param_1 to get a JObj
 * pointer; if non-null, calls Object_RenderJObjTree(jobj, 7) and returns its
 * result. Otherwise returns 0 (the loaded null naturally lives in r3).
 *
 * Has extab/extabindex entry with the "Large Frame: Yes" flag, so emit via
 * #pragma exceptions on / reset.
 */

extern int Object_RenderJObjTree(void *jobj, int flag);

#pragma exceptions on
int SuikaBallObj_Render(void **param_1) {
    void *jobj = *param_1;
    if (jobj != 0) {
        return Object_RenderJObjTree(jobj, 7);
    }
    return (int)jobj;
}

/* ---- SuikaBallObj.c ---- */
#pragma push
#pragma exceptions on
#include "game/SuikaBallObjPhysicsPrivate.h"
#include "game/types/Vec3.h"

/* .rodata 0x80355900..0x80355978: the zero bounds Init copies and the two
 * probe sets UpdatePhysics starts from. */
const Vec3 SuikaBallObj_Init_rodata_80355900 = { 0.0f, 0.0f, 0.0f };
const Vec3 SuikaBallObj_Init_rodata_8035590C = { 0.0f, 0.0f, 0.0f };
const BallProbes SuikaBallObj_UpdatePhysics_rodata_80355918 = { { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } } };
const BallProbes SuikaBallObj_UpdatePhysics_rodata_80355948 = { { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } } };

#pragma use_lmw_stmw on
void SuikaBallObj_UpdatePhysics(SuikaBallPhysics *ball, Mtx kart, Vec *kart_velocity, float radius)
{
 Mtx kick_rotation;
 BallProbes old_points, new_points;
 Mtx rolling_rotation;
 Vec contact, normal, delta, work, center, right, forward;
 float ground;
 float old_x, old_y, old_z, distance;
 unsigned char wall_hit, on_ground;
 int i, j;
 ball->hit = 0;
 distance = radius + ball->radius;
 old_x = ball->position.x; old_y = ball->position.y; old_z = ball->position.z;
 if (kart && kart_velocity) {
  right.x=kart[0][0]; right.y=kart[1][0]; right.z=kart[2][0];
  forward.x=kart[0][2]; forward.y=kart[1][2]; forward.z=kart[2][2];
  center.x=kart[0][3]; center.y=kart[1][3]; center.z=kart[2][3];
  Vec3_Subtract(&ball->position,&center,&delta);
  if (Vec3_Magnitude(&delta)<distance) {
   float side_abs, side, speed;
   ball->hit=1;
   Vec3_Normalize(&delta,&delta);
   ball->position.x=delta.x*distance+center.x;
   ball->position.y=delta.y*distance+center.y;
   ball->position.z=delta.z*distance+center.z;
   Vec3_Normalize(&ball->velocity,&work);
   if (Vec3_Dot(&delta,&work)<0.0f) {
    PSVECScale(&delta,&work,-2.0f*Vec3_Dot(&delta,&ball->velocity));
    PSVECAdd(&work,&ball->velocity,&ball->velocity);
   }
   work.x=delta.x*radius; work.y=delta.y*radius; work.z=delta.z*radius;
   {
    float forward_dot = Vec3_Dot(&work,&forward);
    if (!forward_dot) goto collision_done;
    side=Vec3_Dot(&work,&right);
    if (side<0.0f) side_abs=-side; else side_abs=side;
    speed=Vec3_Magnitude(kart_velocity);
    if (side_abs<=ball->radius*ball->inner) {
     ball->velocity.x+=2.0f*(kart[0][2]*speed);
     ball->velocity.y+=2.0f*(kart[1][2]*speed)+1.0f;
     ball->velocity.z+=2.0f*(kart[2][2]*speed);
     ball->spin=0.0f;
    } else if (side_abs<=ball->radius*(ball->inner+ball->outer)) {
     float ratio=(side_abs-ball->radius*ball->inner)/(ball->radius*ball->outer);
     if(side<0.0f) ratio*=-1.0f;
     PSMTXRotRad(kick_rotation,'Y',0.017453292f*(45.0f*ratio));
     PSMTXConcat(kart,kick_rotation,kick_rotation);
     ball->velocity.x+=1.5f*(kick_rotation[0][2]*speed);
     ball->velocity.y+=1.5f*(kick_rotation[1][2]*speed)+1.0f;
     ball->velocity.z+=1.5f*(kick_rotation[2][2]*speed);
     ball->spin=0.0f;
    } else {
     ball->spin=speed;
     if(side>0.0f) ball->spin_axis.y=1.0f; else ball->spin_axis.y=-1.0f;
     ball->spin_axis.x=0.0f; ball->spin_axis.z=0.0f;
     ball->velocity.x=0.0f; ball->velocity.z=0.0f;
    }
   }
  }
 }
collision_done:
 {
  float speed=Vec3_Magnitude(&ball->velocity);
  if(speed>10.0f) {
   float scale=10.0f/speed;
   ball->velocity.x*=scale; ball->velocity.y*=scale; ball->velocity.z*=scale;
  }
 }
 PSVECAdd(&ball->position,&ball->velocity,&ball->position);
 old_points=SuikaBallObj_UpdatePhysics_rodata_80355918;
 old_points.v[0].x=old_x+ball->radius; old_points.v[0].y=old_y; old_points.v[0].z=old_z;
 old_points.v[1].x=old_x-ball->radius; old_points.v[1].y=old_y; old_points.v[1].z=old_z;
 old_points.v[2].x=old_x; old_points.v[2].y=old_y; old_points.v[2].z=old_z+ball->radius;
 old_points.v[3].x=old_x; old_points.v[3].y=old_y; old_points.v[3].z=old_z-ball->radius;
 new_points=SuikaBallObj_UpdatePhysics_rodata_80355948;
 new_points.v[0].x=ball->position.x+ball->radius; new_points.v[0].y=ball->position.y; new_points.v[0].z=ball->position.z;
 new_points.v[1].x=ball->position.x-ball->radius; new_points.v[1].y=ball->position.y; new_points.v[1].z=ball->position.z;
 new_points.v[2].x=ball->position.x; new_points.v[2].y=ball->position.y; new_points.v[2].z=ball->position.z+ball->radius;
 new_points.v[3].x=ball->position.x; new_points.v[3].y=ball->position.y; new_points.v[3].z=ball->position.z-ball->radius;
 wall_hit=0;
 for(i=0;i<4;i++) {
  if(Terrain_RaycastWall(&old_points.v[i],&new_points.v[i],&contact,&normal)==1) {
   Vec3_Subtract(&contact,&new_points.v[i],&delta); delta.y=0.0f;
   PSVECAdd(&ball->position,&delta,&ball->position);
   for(j=i;j<4;j++) PSVECAdd(&new_points.v[j],&delta,&new_points.v[j]);
   wall_hit=1;
  }
 }
 if(wall_hit) {
  Vec3_Normalize(&ball->velocity,&work);
  if(Vec3_Dot(&normal,&work)>0.0f) {
   PSVECScale(&normal,&work,-2.0f*Vec3_Dot(&normal,&ball->velocity));
   PSVECAdd(&work,&ball->velocity,&ball->velocity);
   ball->velocity.x*=ball->restitution; ball->velocity.z*=ball->restitution;
  }
 }
 on_ground=0;
 if(Terrain_GetGroundHeight(&ball->position,&ground,0,0)) {
  if(ball->position.y-ball->radius<ground) {
   ball->position.y=ground+ball->radius; ball->velocity.y*=-ball->restitution;
  }
  if(ball->position.y<1.0f+(ground+ball->radius) && ball->position.y>(ground+ball->radius)-1.0f) on_ground=1;
 }
 if(ball->object) {
  if(ball->spin!=0.0f) {
   PSMTXRotAxisRad(rolling_rotation,&ball->spin_axis,0.01f*(3.1415927f*ball->spin));
   PSMTXConcat(rolling_rotation,ball->matrix,ball->matrix);
  } else {
   float speed;
   work.x=ball->velocity.z; work.y=0.0f; work.z=-ball->velocity.x;
   speed=Vec3_Magnitude(&work);
   if(speed>0.0f) {
    PSMTXRotAxisRad(rolling_rotation,&work,0.01f*(3.1415927f*speed));
    PSMTXConcat(rolling_rotation,ball->matrix,ball->matrix);
   }
  }
  ball->matrix[0][3]=ball->position.x; ball->matrix[1][3]=ball->position.y; ball->matrix[2][3]=ball->position.z;
  Object_DriveAnimMatrix(ball->object);
 }
 if(ball->damp) {
  ball->velocity.x*=0.9f; ball->velocity.z*=0.9f;
 } else if(on_ground) {
  ball->velocity.x*=ball->ground_drag; ball->velocity.z*=ball->ground_drag;
 } else {
  ball->velocity.x*=ball->air_drag; ball->velocity.z*=ball->air_drag;
 }
 ball->velocity.y-=ball->gravity; ball->spin*=0.98f;
}

extern void Object_DtorWithGXSync(void *obj, int flag);
extern void MemoryManager_TimedFree(void *p);

void *SuikaBallObj_Dtor(void **self, short flag)
{
    if (self != 0) {
        if (*self != 0) {
            Object_DtorWithGXSync(*self, 1);
        }
        *self = 0;
        if (flag > 0) {
            MemoryManager_TimedFree(self);
        }
    }
    return self;
}

#pragma cplusplus on
/* SuikaBallObj_Init (0x80124984): loads the suika ball model and sizes it
 * from its bounding box. The bounds are copied as words like the target. */
#include "game/types/size_t.h"
void *operator new(size_t size);
#include "game/types/Vec3.h"
struct W3 { int a, b, c; };
#include "game/types/clNormal3D.h"
extern "C" {

#include "game/types/SuikaBallObj.h"

extern void *Archive_GetRootJObj(void *obj);
extern unsigned char JObjTree_GetBounds(void *jobj, Vec3 *min, Vec3 *max);
extern void PSMTXIdentity(float m[3][4]);
extern void Object_BindMatrixSource(void *obj, float m[3][4], int flag);

extern const Vec3 SuikaBallObj_Init_rodata_80355900;
extern const Vec3 SuikaBallObj_Init_rodata_8035590C;
}

extern "C" SuikaBallObj *SuikaBallObj_Init(SuikaBallObj *self, void *res)
{
    Vec3 min;
    Vec3 max;

    self->obj = 0;
    self->f38[0] = 0.0f;
    self->f38[1] = 0.0f;
    self->f38[2] = 0.0f;
    self->f38[3] = 0.0f;
    self->f38[4] = 0.0f;
    self->f38[5] = 0.0f;
    self->f38[7] = 0.0f;
    self->f38[8] = 0.0f;
    self->f38[9] = 0.0f;
    self->scale = 5.0f;
    self->f38[6] = 0.0f;
    self->b60 = 0;
    self->b61 = 0;
    self->f64[0] = 0.3f;
    self->f64[1] = 0.4f;
    self->f64[2] = 0.8f;
    self->f64[3] = 0.1f;
    self->f64[4] = 0.98f;
    self->f64[5] = 0.96f;
    clNormal3D *p = new clNormal3D((const char *)res, 0);
    self->obj = p;
    if (p != 0) {
        *(W3 *)&min = *(const W3 *)&SuikaBallObj_Init_rodata_80355900;
        *(W3 *)&max = *(const W3 *)&SuikaBallObj_Init_rodata_8035590C;
        if (JObjTree_GetBounds(Archive_GetRootJObj(self->obj), &min, &max)) {
            self->scale = 0.5f * (max.x - min.x);
        }
        PSMTXIdentity(self->mtx);
        Object_BindMatrixSource(self->obj, self->mtx, 0);
    }
    return self;
}
#pragma pop
