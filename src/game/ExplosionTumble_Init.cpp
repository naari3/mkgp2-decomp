#include "game/C7ItemCtorPrivate.h"

extern "C" {
extern const float lbl_806D27F8, lbl_806D27FC, lbl_806D2818, lbl_806D281C;
extern const double lbl_806D2808, lbl_806D2810;
extern double sin(double);
extern double cos(double);
}
struct C7Matrix { float m[4][4]; };
struct C7Tumble {
    virtual void Reset();
    void* owner;
    C7Vec pos;
    C7Matrix start, current, rotation;
    C7Vec axis;
};
struct C7Quat { float x,y,z,w; ~C7Quat() {} };
static inline float PositiveRoot(float squared) {
    double guess = __frsqrte(squared);
    guess = 0.5 * guess * (3.0 - squared * (guess * guess));
    guess = 0.5 * guess * (3.0 - squared * (guess * guess));
    guess = 0.5 * guess * (3.0 - squared * (guess * guess));
    volatile float result = (float)(squared * guess);
    return result;
}
static inline void Root(float &squared) {
    if (squared > 0.0f) squared = PositiveRoot(squared);
}
static inline void Normalize(C7Vec* v) {
    float length=v->z*v->z+(v->x*v->x+v->y*v->y);
    Root(length);
    if(length<=0.0f) { v->z=0.0f; v->y=0.0f; v->x=0.0f; }
    else { float inv=1.0f/length; v->x*=inv; v->y*=inv; v->z*=inv; }
}
static inline float LengthSquared(float x, float y, float z) {
    // Preserve the rounded component products before summing X + Y, then Z.
    float yy=y*y;
    float xx=x*x;
    float zz=z*z;
    return zz+(xx+yy);
}
static inline void NormalizeCopy(C7Vec* v, const C7Vec* src) {
    float z=src->z;
    float y=src->y;
    *v=*src;
    float length=LengthSquared(src->x,y,z);
    Root(length);
    if(length<=0.0f) {v->z=0.0f;v->y=0.0f;v->x=0.0f;}
    else {float inv=1.0f/length;v->x*=inv;v->y*=inv;v->z*=inv;}
}
static inline float RowRoot(float squared) {
    if (squared > 0.0f) return PositiveRoot(squared);
    return squared;
}
static inline void NormalizeRow(C7Vec *v, const float (&row)[4]) {
    float z = row[2];
    float y = row[1];
    v->x = row[0];
    v->y = y;
    v->z = z;
    float length = RowRoot(LengthSquared(row[0], y, z));
    if (length <= 0.0f) {
        v->z = 0.0f;
        v->y = 0.0f;
        v->x = 0.0f;
    } else {
        float inverse = 1.0f / length;
        v->x *= inverse;
        v->y *= inverse;
        v->z *= inverse;
    }
}
static inline float Dot(const C7Vec* a, const C7Vec* b) {
    float x=a->x*b->x, y=a->y*b->y, z=a->z*b->z;
    return z+(x+y);
}
static inline void Scale(C7Vec* a, float scale) {
    a->x*=scale; a->y*=scale; a->z*=scale;
}
static inline void Subtract(C7Vec* a, const C7Vec* b) {
    a->x-=b->x; a->y-=b->y; a->z-=b->z;
}
static inline float HalfCos() { return (float)cos(lbl_806D2818); }
static inline void AxisAngle(C7Quat* q, float x, float y, float z) {
    float sine=(float)sin(lbl_806D2818);
    q->x=x*sine; q->y=y*sine; q->z=z*sine;
}
static inline void QuaternionMatrix(C7Matrix* m, const C7Quat* q) {
    // Round the component products before combining matrix entries.
    float xx=q->x*q->x;
    float yy=q->y*q->y;
    float zz=q->z*q->z;
    float xy=q->x*q->y;
    float xz=q->x*q->z;
    float yz=q->y*q->z;
    float wx=q->w*q->x;
    float wy=q->w*q->y;
    float wz=q->w*q->z;
    float two=2.0f, one=1.0f;
    m->m[0][0]=one-two*(yy+zz);
    m->m[1][0]=two*(xy-wz);
    m->m[2][0]=two*(xz+wy);
    m->m[0][1]=two*(xy+wz);
    m->m[1][1]=one-two*(xx+zz);
    m->m[2][1]=two*(yz-wx);
    m->m[0][2]=two*(xz-wy);
    m->m[1][2]=two*(yz+wx);
    m->m[2][2]=one-two*(xx+yy);
}
static inline void SetVector(C7Vec *out, float x, float y, float z) {
    out->x = x;
    out->y = y;
    out->z = z;
}
struct TumbleVecData { float x, y, z; };
/* out = a x b, with out first set to b. The copies of b are locals declared
 * after the results, so they are coloured first (x, y, z = f5, f6, f7) and
 * the results after them (docs/regalloc_patterns.md, "Cross product through
 * a base pointer"). */
static inline void CrossCopy(const TumbleVecData *a, const TumbleVecData *b, TumbleVecData *out) {
    float tx, ty, tz;
    float z = b->z;
    float y = b->y;
    float x = b->x;
    out->x = x;
    out->y = y;
    out->z = z;
    tx = a->y * z - a->z * y;
    ty = a->z * x - a->x * z;
    tz = a->x * y - a->y * x;
    out->x = tx;
    out->y = ty;
    out->z = tz;
}
extern "C" void ExplosionTumble_Init(C7Tumble* __restrict self, C7Vec* __restrict position, C7Vec* __restrict velocity, C7Matrix* __restrict pose) {
    self->Reset();
    self->pos=*position;
    for(int i=0;i<16;i++) ((float*)&self->start)[i]=((float*)pose)[i];
    for(int i=0;i<16;i++) ((float*)&self->current)[i]=((float*)pose)[i];
    for(int i=0;i<4;i++) for(int j=0;j<4;j++) self->rotation.m[i][j]=0.0f;
    self->rotation.m[3][3]=1.0f; self->rotation.m[2][2]=1.0f; self->rotation.m[1][1]=1.0f; self->rotation.m[0][0]=1.0f;
    C7Vec v;
    NormalizeCopy(&v,velocity);
    C7Vec up;
    NormalizeRow(&up, self->start.m[1]);
    {const C7Vec* p=&v; float x=up.x*p->x, y=up.y*p->y, z=up.z*p->z; float dot=z+(x+y); Scale(&up,dot);}
    Subtract(&v,&up);
    Normalize(&v);
    C7Vec axis;
    /* fakematch (pointer casts): the helper has to see the vectors through a
     * pointer of another type, or its results are forwarded into the stores
     * and the block is scheduled and coloured differently.
     * natural: C7Vec derives from a plain {x, y, z} struct and the helper takes
     * the base type, so `CrossCopy(&up, &v, &axis)` converts implicitly (checked:
     * same code). The shared header keeps the flat C7Vec while the sibling
     * ItemEffectImpact_TryArmInit draft depends on it. */
    CrossCopy((const TumbleVecData*)&up, (const TumbleVecData*)&v, (TumbleVecData*)&axis);
    float length2=axis.z*axis.z+(axis.x*axis.x+axis.y*axis.y);
    if(length2>0.0f) { Normalize(&axis); self->axis=axis; }
    else SetVector(&self->axis, self->start.m[0][0], self->start.m[0][1], self->start.m[0][2]);
    C7Quat q;
    q.w=0.0f; q.z=0.0f; q.y=0.0f; q.x=0.0f;
    AxisAngle(&q,self->axis.x,self->axis.y,self->axis.z);
    q.w=HalfCos();
    QuaternionMatrix(&self->rotation,&q);
}
