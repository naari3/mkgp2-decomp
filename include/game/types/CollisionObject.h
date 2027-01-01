#ifndef GAME_TYPES_COLLISIONOBJECT_H
#define GAME_TYPES_COLLISIONOBJECT_H

/* A collision shape of the manager of clObjCollChecker.cpp. C++ only. */

#include "game/types/Vec.h"

/* CollisionObject::type. car.cpp's probes are made with -1: no shape. */
enum CollisionShape {
    COLL_NONE = -1,
    COLL_SPHERE = 0, /* a sphere of the given radius */
    COLL_BOX = 1     /* a rotated box of the given half sizes */
};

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
    void BoxSupport(Vec *ext, Vec *dir, Vec *out, Vec &row);
    void Support(Vec *dir, Vec *out, float margin = 0.0f);
    void GetSupport(Vec *dir, Vec *out);
    float SphereSphere(CollisionObject *other);
    void ClearHit();
};

#endif
