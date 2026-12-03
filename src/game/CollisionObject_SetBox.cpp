#include "game/CollisionObjectPrivate.h"

static inline void SetVector(Vec *dst, float x, float y, float z) {
    dst->x = x;
    dst->y = y;
    dst->z = z;
}

extern "C" void CollisionObject_SetBox(CollisionObject *o, const Vec *pos, const Vec *rot, float hx, float hy, float hz) {
    o->type = 1;
    o->half.x = hx;
    o->half.y = hy;
    o->half.z = hz;
    float x = pos->x, y = pos->y, z = pos->z;
    o->pos.x = x;
    o->pos.y = y;
    o->pos.z = z;
    SetVector(&o->rot, rot->x, rot->y, rot->z);
}

extern "C" void CollisionObject_SetPosAndBounds(CollisionObject *o, const Vec *pos, const Vec *rot, float hx, float hy, float hz) {
    o->type = 1;
    o->half.x = hx;
    o->half.y = hy;
    o->half.z = hz;
    o->pos = *pos;
    SetVector(&o->rot, rot->x, rot->y, rot->z);
}
