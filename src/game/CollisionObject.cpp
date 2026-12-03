#include "game/CollisionObjectPrivate.h"

CollisionObject::~CollisionObject() {}

CollisionObject::CollisionObject(int type, int field2C) {
    next = 0;
    this->type = type;
    this->field2C = field2C;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    radius = 0.0f;
    half.x = 0.0f;
    half.y = 0.0f;
    half.z = 0.0f;
    rot.x = 0.0f;
    rot.y = 0.0f;
    rot.z = 0.0f;
    Vec zero = lbl_803C2808;
    hit = 0;
    depth = 0.0f;
    normal = zero;
    contact = zero;
    other = 0;
}

static inline CollisionObject **PtrCopy(CollisionObject **first, CollisionObject **last, CollisionObject **out) {
    while (first < last) {
        *out++ = *first++;
    }
    return out;
}

PtrVec::PtrVec() {
    cap = 0;
    count = 0;
    data = 0;
}

CollisionObject **PtrVec::erase(CollisionObject **pos) {
    CollisionObject **e = end();
    if (e - pos - 1 != 0) {
        PtrCopy(pos + 1, e, pos);
    }
    count--;
    return pos;
}
