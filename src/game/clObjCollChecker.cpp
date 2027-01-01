/* clObjCollChecker and CollisionObject, 0x80207E3C..0x80209330: the
 * sphere/box overlap tests, the pair test and the per-frame update of the
 * collision lists, and the collision object setters. */
#include "game/types/Vec3c.h"
#include <dolphin/mtx.h>
#include "game/types/CollisionObject.h"

/*
 * Collision manager: two lists of object chains, tested pairwise once per
 * frame, plus the object setup helpers.
 */

#include "game/types/clObjCollChecker.h"

#include "game/MathInline.h"

/* The C++ library's sqrt for a float: a call of sqrtf. The tests use it and
 * Col_Normalize uses sqrtf: the compiler hands out the spill slots by the depth
 * of the inline calls, which tells the two apart. */
static float Sqrt(float x) { return sqrtf(x); }

/* Makes v unit length (a zero vector stays zero). */
static void Col_Normalize(Vec *v) {
    float len = sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
    if (len != 0.0f) {
        float inv = 1.0f / len;
        v->x *= inv;
        v->y *= inv;
        v->z *= inv;
    }
}

/* ext becomes the half sizes with ext added; out is each of them times how far
 * dir points along that side of the box: the size of the box that way (a
 * point of the ellipsoid in it, not a corner), in the box's own axes. */
inline void CollisionObject::BoxSupport(Vec *ext, Vec *dir, Vec *out, Vec &row) {
    Mtx s;
    Mtx r;
    Mtx t;
    PSVECAdd(ext, &half, ext);
    PSMTXIdentity(s);
    s[0][0] = ext->x;
    s[1][1] = ext->y;
    s[2][2] = ext->z;
    PSMTXIdentity(r);
    PSMTXRotRad(t, 'z', -rot.z);
    PSMTXConcat(r, t, r);
    PSMTXRotRad(t, 'x', -rot.x);
    PSMTXConcat(r, t, r);
    PSMTXRotRad(t, 'y', -rot.y);
    PSMTXConcat(r, t, r);
    PSMTXConcat(s, r, s);
    SetVec(&row, s[0][0], s[0][1], s[0][2]);
    out->x = PSVECDotProduct(&row, dir);
    SetVec(&row, s[1][0], s[1][1], s[1][2]);
    out->y = PSVECDotProduct(&row, dir);
    SetVec(&row, s[2][0], s[2][1], s[2][2]);
    out->z = PSVECDotProduct(&row, dir);
}

/* An accessor the target has out of line too (8 bytes, after the unit's
 * other code): with type compared directly it goes (tried 12-28). */
static int Col_GetType(const CollisionObject *o) { return o->type; }

/* BoxSupport for a box (its half size grown by margin); the origin for other
 * shapes. */
inline void CollisionObject::Support(Vec *dir, Vec *out, float margin) {
    if (Col_GetType(this) != COLL_BOX) {
        out->x = 0.0f;
        out->y = 0.0f;
        out->z = 0.0f;
    } else {
        Vec ext;
        Vec row;
        SetVec(&ext, margin, margin, margin);
        BoxSupport(&ext, dir, out, row);
    }
}

/* The shape's surface point in direction dir: the sphere's radius along dir,
 * BoxSupport for the box, else the origin. */
inline void CollisionObject::GetSupport(Vec *dir, Vec *out) {
    switch (type) {
    case COLL_SPHERE:
        PSVECScale(dir, out, radius);
        break;
    case COLL_BOX:
        Support(dir, out);
        break;
    default:
        out->x = 0.0f;
        out->y = 0.0f;
        out->z = 0.0f;
        break;
    }
}

/* How deep two spheres overlap, -1 if they do not. */
inline float CollisionObject::SphereSphere(CollisionObject *other) {
    float dsq = PSVECSquareDistance(&pos, &other->pos);
    float rs = radius + other->radius;
    float d = Sqrt(rs * rs) - Sqrt(dsq);
    if (d < 0.0f) {
        return -1.0f;
    }
    return d;
}

/* Clears the last test's result. Parsed before Update, so its zero vector
 * is the first object of the unit's .rodata and Update's own is the second. */
inline void CollisionObject::ClearHit() {
    Vec zero = {0.0f, 0.0f, 0.0f};
    hit = 0;
    depth = 0.0f;
    normal = zero;
    contact = zero;
    other = 0;
}

/* Writes o's contact against other, pushing out from `from` toward `to`. For a
 * box the support is in its own axes, so contact is off when it is turned;
 * nothing reads contact. */
#define COL_RESOLVE(o, oth, from, to, dep)              \
    do {                                                \
        PSVECSubtract(from, to, &dir);                  \
        Col_Normalize(&dir);                            \
        o->GetSupport(&dir, &sup);                  \
        PSVECAdd(&sup, &(o)->pos, &sup);                \
        (o)->hit = 1;                                   \
        (o)->depth = dep;                               \
        (o)->normal = dir;                              \
        (o)->contact = sup;                             \
        (o)->other = oth;                               \
    } while (0)

CollisionObject::CollisionObject(int type, int ownerId) {
    next = 0;
    this->type = type;
    this->ownerId = ownerId;
    SetVec(&pos, 0.0f, 0.0f, 0.0f);
    radius = 0.0f;
    SetVec(&half, 0.0f, 0.0f, 0.0f);
    SetVec(&rot, 0.0f, 0.0f, 0.0f);
    ClearHit();
}

CollisionObject::~CollisionObject() {}

void CollisionObject::SetPosAndBounds(const Vec *pos, const Vec *rot, float hx, float hy, float hz) {
    type = COLL_BOX;
    SetVec(&half, hx, hy, hz);
    this->pos = *pos;
    SetVec(&this->rot, rot->x, rot->y, rot->z);
}

/* Makes the object a box of half size (hx, hy, hz) at pos, turned by rot. */
void CollisionObject::SetBox(const Vec *pos, const Vec *rot, float hx, float hy, float hz) {
    type = COLL_BOX;
    SetVec(&half, hx, hy, hz);
    float x = pos->x, y = pos->y, z = pos->z;
    SetVec(&this->pos, x, y, z);
    SetVec(&this->rot, rot->x, rot->y, rot->z);
}

clObjCollChecker::clObjCollChecker() {}

clObjCollChecker::~clObjCollChecker() {}

void clObjCollChecker::Add(CollisionObject *obj, int list) { lists[list].push_back(obj); }

/* Once a frame: clears every object's hit, then tests each pair of objects
 * added to the same list (objects in different lists never meet) and empties
 * the lists; they are added again every frame. */
void clObjCollChecker::Update() {
    std::vector<CollisionObject *> *v = lists;
    for (int i = 0; i < 2; i++, v++) {
        Vec zero = {0.0f, 0.0f, 0.0f};
        for (CollisionObject **p = v->begin(); p != v->end(); p++) {
            for (CollisionObject *o = *p; o; o = o->next) {
                o->hit = 0;
                o->depth = 0.0f;
                o->normal = zero;
                o->contact = zero;
                o->other = 0;
            }
        }
    }
    CollisionObject *a;
    CollisionObject *b;
    int i;
    CollisionObject **it;
    for (i = 0; i < 2; i++) {
        std::vector<CollisionObject *> &v = lists[i];
        it = v.begin();
        while (it != v.end()) {
            for (CollisionObject **jt = it + 1; jt != v.end(); jt++) {
                for (a = *it; a; a = a->next) {
                    for (b = *jt; b; b = b->next) {
                        TestPair(a, b);
                    }
                }
            }
            it = v.erase(it);
        }
    }
}

/* The debug draw: empty in this build. */
void clObjCollChecker::Render() {}

/* Resolves one pair: the overlap depth by their shapes, then each object not
 * already hit this frame records the other, the depth and the normal. */
void clObjCollChecker::TestPair(CollisionObject *a, CollisionObject *b) {
    if (a == 0 || b == 0) {
        return;
    }
    if (a == b) {
        return;
    }
    if (a->hit && b->hit) {
        return;
    }
    float depth = 0.0f;
    switch (a->type) {
    case COLL_SPHERE:
        if (b->type == COLL_SPHERE) {
            depth = a->SphereSphere(b);
        } else if (b->type == COLL_BOX) {
            depth = SphereBox(a, b);
        }
        break;
    case COLL_BOX:
        if (b->type == COLL_SPHERE) {
            depth = SphereBox(b, a);
        } else if (b->type == COLL_BOX) {
            depth = CalcPenetration(a, b);
        }
        break;
    }
    if (depth >= 0.0f) {
        Vec dir;
        Vec sup;
        Vec *pa = &a->pos;
        Vec *pb = &b->pos;
        if (!a->hit) {
            COL_RESOLVE(a, b, pa, pb, depth);
        }
        if (!b->hit) {
            COL_RESOLVE(b, a, pb, pa, depth);
        }
    }
}

/* The overlap of sphere and box along the line between their centres (the
 * box's extent that way plus the radius, minus the distance); -1 if apart. */
float clObjCollChecker::SphereBox(CollisionObject *sphere, CollisionObject *box) {
    float dist = Sqrt(PSVECSquareDistance(&sphere->pos, &box->pos));
    Vec dir;
    Vec sup;
    PSVECSubtract(&sphere->pos, &box->pos, &dir);
    Col_Normalize(&dir);
    box->Support(&dir, &sup, sphere->radius);
    float d = PSVECMag(&sup) - dist;
    if (d < 0.0f) {
        d = -1.0f;
    }
    return d;
}

/* The same for two boxes, from both extents along the centre line. */
float clObjCollChecker::CalcPenetration(CollisionObject *self, CollisionObject *other) {
    float dist = Sqrt(PSVECSquareDistance(&self->pos, &other->pos));
    Vec dir;
    Vec sup;
    PSVECSubtract(&other->pos, &self->pos, &dir);
    Col_Normalize(&dir);
    self->Support(&dir, &sup);
    float ra = PSVECMag(&sup);
    PSVECSubtract(&self->pos, &other->pos, &dir);
    Col_Normalize(&dir);
    other->Support(&dir, &sup);
    float sum = ra + PSVECMag(&sup);
    sum *= sum;
    float d = Sqrt(sum) - dist;
    if (d < 0.0f) {
        d = -1.0f;
    }
    return d;
}
