#include "game/ItemEffectImpactArmPrivate.h"

// Scalar length arguments preserve the matrix-row evaluation boundary.
static inline float ArmLengthSquared(float x, float y, float z) {
    float yy=y*y;
    float xx=x*x;
    float zz=z*z;
    return zz+(xx+yy);
}
static inline void ArmNormalizeCopy(C7Vec* v, const C7Vec* src) {
    float squared=ArmLengthSquared(src->x,src->y,src->z);
    *v=*src;
    float length=Root(squared);
    if(length<=lbl_806D27F8) {v->z=lbl_806D27F8;v->y=lbl_806D27F8;v->x=lbl_806D27F8;}
    else {float inv=lbl_806D27FC/length;v->x*=inv;v->y*=inv;v->z*=inv;}
}

// Axis normalization uses zero consistently for the degenerate-vector checks.
static inline float ArmAxisRoot(float x) {
    volatile float y;
    if(x>0.0f) {
        double guess=__frsqrte(x);
        guess=0.5*guess*(3.0-x*(guess*guess));
        guess=0.5*guess*(3.0-x*(guess*guess));
        guess=0.5*guess*(3.0-x*(guess*guess));
        y=(float)(x*guess); return y;
    }
    return x;
}
static inline void ArmAxisNormalize(C7Vec* v) {
    float length=ArmAxisRoot(v->z*v->z+(v->x*v->x+v->y*v->y));
    if(length<=0.0f) { v->z=0.0f; v->y=0.0f; v->x=0.0f; }
    else { float inv=lbl_806D27FC/length; v->x*=inv; v->y*=inv; v->z*=inv; }
}

/* fakematch (register allocation): the copy of `src` and the cross product share one inline, the
 * copied components are locals declared z,y,x after the results, and the vectors arrive as PlainVec
 * pointers (a pointer of another type keeps tx/ty/tz from being forwarded into the stores).
 * natural: C7Vec axis = up; Cross(&axis, &v);  (a = b x a, as fn_8019E9C0 in carobject.cpp)
 * See docs/regalloc_patterns.md section 105. */
struct PlainVec { float x,y,z; };
static inline void ArmCrossCopy(PlainVec* out, const PlainVec* o, const PlainVec* src) {
    float tx, ty, tz;
    float z=src->z; float y=src->y; float x=src->x;
    out->x=x; out->y=y; out->z=z;
    tx=o->y*z-o->z*y; ty=o->z*x-o->x*z; tz=o->x*y-o->y*x;
    out->x=tx; out->y=ty; out->z=tz;
}
static inline void ArmSet(C7Vec* v,float x,float y,float z){v->x=x;v->y=y;v->z=z;}
// The axis components are locals of this inline (declared z,x,y): they are coloured before the
// matrix products and take f31/f30/f29 first.
static inline void ArmAxisAngle(ImpactArmQuat* q, const C7Vec* axis) {
    float az,ax,ay;
    az=axis->z; ay=axis->y; ax=axis->x;
    float sine=(float)sin(lbl_806D2828);
    q->x=ax*sine; q->y=ay*sine; q->z=az*sine;
}
// The cosine is a local of the same inline as the products, declared after yy and xx, so that it
// is coloured before them (w f29, xx f30, yy f31).
static inline void ArmHalfAngleMatrix(ImpactArmMatrix* m, ImpactArmQuat* q) {
    float yy,xx,w,zz,xy,xz,yz,wx,wy,wz;
    w=(float)cos(lbl_806D2828); q->w=w;
    xx=q->x*q->x;
    yy=q->y*q->y;
    zz=q->z*q->z;
    xy=q->x*q->y;
    xz=q->x*q->z;
    yz=q->y*q->z;
    wx=w*q->x;
    wy=w*q->y;
    wz=w*q->z;
    m->m[0][0]=lbl_806D27FC-lbl_806D281C*(yy+zz);
    m->m[1][0]=lbl_806D281C*(xy-wz);
    m->m[2][0]=lbl_806D281C*(xz+wy);
    m->m[0][1]=lbl_806D281C*(xy+wz);
    m->m[1][1]=lbl_806D27FC-lbl_806D281C*(xx+zz);
    m->m[2][1]=lbl_806D281C*(yz-wx);
    m->m[0][2]=lbl_806D281C*(xz-wy);
    m->m[1][2]=lbl_806D281C*(yz+wx);
    m->m[2][2]=lbl_806D27FC-lbl_806D281C*(xx+yy);
}
extern "C" void ItemEffectImpact_TryArmInit(ImpactArmState* __restrict self, C7Vec* __restrict velocity, ImpactArmMatrix* __restrict pose, int timer) {
    self->Reset();
    self->pos=*velocity;
    for(int i=0;i<16;i++) ((float*)&self->start)[i]=((float*)pose)[i];
    for(int i=0;i<16;i++) ((float*)&self->current)[i]=((float*)pose)[i];
    for(int i=0;i<4;i++) for(int j=0;j<4;j++) self->rotation.m[i][j]=lbl_806D27F8;
    self->rotation.m[3][3]=lbl_806D27FC; self->rotation.m[2][2]=lbl_806D27FC; self->rotation.m[1][1]=lbl_806D27FC; self->rotation.m[0][0]=lbl_806D27FC;
    self->timer=timer;
    C7Vec up;
    ArmNormalizeCopy(&up,(C7Vec*)&self->start.m[1][0]);
    #pragma fp_contract off
    const C7Vec* p=&self->pos;
    float dx=up.x*p->x, dy=up.y*p->y, dz=up.z*p->z;
    float dot=dz+(dx+dy);
    #pragma fp_contract reset
    up.x*=dot; up.y*=dot; up.z*=dot;
    self->pos.x-=up.x; self->pos.y-=up.y; self->pos.z-=up.z;
    C7Vec v=self->pos;
    Normalize(&v);
    C7Vec axis;
    ArmCrossCopy((PlainVec*)&axis,(PlainVec*)&v,(PlainVec*)&up);
    float length2=axis.z*axis.z+(axis.x*axis.x+axis.y*axis.y);
    if(length2>0.0f) { ArmAxisNormalize(&axis); self->axis=axis; }
    else ArmSet(&self->axis,self->start.m[0][0],self->start.m[0][1],self->start.m[0][2]);
    ImpactArmQuat q;
    q.w=lbl_806D27F8; q.z=lbl_806D27F8; q.y=lbl_806D27F8; q.x=lbl_806D27F8;
    ArmAxisAngle(&q,&self->axis);
    ArmHalfAngleMatrix(&self->rotation,&q);
    self->elapsed=lbl_806D27F8;
    self->flags=0;
    self->pos.x*=lbl_806D2824;
    self->pos.y*=lbl_806D2824;
    self->pos.z*=lbl_806D2824;
}
