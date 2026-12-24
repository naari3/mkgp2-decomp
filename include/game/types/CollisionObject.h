#ifndef GAME_TYPES_COLLISIONOBJECT_H
#define GAME_TYPES_COLLISIONOBJECT_H

/* A collision shape of the manager in game/Collision.h. C++ only. */

#include "game/types/Vec.h"

/* Type 0 objects are spheres of the given radius, type 1 objects are rotated boxes. */
struct CollisionObject {
    unsigned char hit;
    CollisionObject *other;
    float depth;
    Vec normal;
    Vec contact;
    CollisionObject *next;
    int type;
    int ownerId;
    float radius;
    Vec half;
    Vec rot;
    Vec pos;
    CollisionObject(int type, int ownerId);
    ~CollisionObject();
    void SetBox(const Vec *pos, const Vec *rot, float hx, float hy, float hz);
    void SetPosAndBounds(const Vec *pos, const Vec *rot, float hx, float hy, float hz);
};

#endif
