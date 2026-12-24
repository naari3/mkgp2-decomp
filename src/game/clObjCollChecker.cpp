#define CLOBJCOLLCHECKER_OWNER
#include "game/clObjCollChecker.h"
#include "game/Collision.h"
#include "game/CollisionObjectPrivate.h"

/* Sphere/box overlap tests (0x80207E3C..0x80208E30). */

extern "C" {

float CollisionTest_CalcPenetration(clObjCollChecker *self, CollisionObject *a, CollisionObject *b);
float Col_SphereBox(clObjCollChecker *self, CollisionObject *a, CollisionObject *b);
void CollisionMgr_Render(void);
}

static inline float Col_sqrtf(float x) {
    volatile float y;
    if (x > 0.0f) {
        double guess = __frsqrte(x);
        guess = 0.5 * guess * (3.0 - x * (guess * guess));
        guess = 0.5 * guess * (3.0 - x * (guess * guess));
        guess = 0.5 * guess * (3.0 - x * (guess * guess));
        y = (float)(x * guess);
        return y;
    }
    return x;
}

static inline void Col_Normalize(Vec *v) {
    float len = v->x * v->x + v->y * v->y + v->z * v->z;
    if (len > 0.0f) {
        volatile float y;
        double guess = __frsqrte(len);
        guess = 0.5 * guess * (3.0 - len * (guess * guess));
        guess = 0.5 * guess * (3.0 - len * (guess * guess));
        guess = 0.5 * guess * (3.0 - len * (guess * guess));
        y = (float)(len * guess);
        len = y;
    }
    if (0.0f != len) {
        float inv = 1.0f / len;
        v->x *= inv;
        v->y *= inv;
        v->z *= inv;
    }
}

/* Box support offset along dir, with ext added to the half extents. */
static inline void Col_BoxSupport(CollisionObject *o, Vec *ext, Vec *dir, Vec *out, Vec &row) {
    Mtx s;
    Mtx r;
    Mtx t;
    PSVECAdd(ext, &o->half, ext);
    PSMTXIdentity(s);
    s[0][0] = ext->x;
    s[1][1] = ext->y;
    s[2][2] = ext->z;
    PSMTXIdentity(r);
    PSMTXRotRad(t, 'z', -o->rot.z);
    PSMTXConcat(r, t, r);
    PSMTXRotRad(t, 'x', -o->rot.x);
    PSMTXConcat(r, t, r);
    PSMTXRotRad(t, 'y', -o->rot.y);
    PSMTXConcat(r, t, r);
    PSMTXConcat(s, r, s);
    row.x = s[0][0];
    row.y = s[0][1];
    row.z = s[0][2];
    out->x = Vec3_Dot(&row, dir);
    row.x = s[1][0];
    row.y = s[1][1];
    row.z = s[1][2];
    out->y = Vec3_Dot(&row, dir);
    row.x = s[2][0];
    row.y = s[2][1];
    row.z = s[2][2];
    out->z = Vec3_Dot(&row, dir);
}

static inline int Col_GetType(const CollisionObject *o) { return o->type; }

static inline void Col_Support(CollisionObject *o, Vec *dir, Vec *out) {
    Vec ext;
    Vec row;
    if (Col_GetType(o) != 1) {
        out->x = 0.0f;
        out->y = 0.0f;
        out->z = 0.0f;
    } else {
        ext.x = 0.0f;
        ext.y = 0.0f;
        ext.z = 0.0f;
        Col_BoxSupport(o, &ext, dir, out, row);
    }
}

float CollisionTest_CalcPenetration(clObjCollChecker *self, CollisionObject *a, CollisionObject *b) {
    float dist = Col_sqrtf(PSVECSquareDistance(&a->pos, &b->pos));
    Vec dir;
    Vec sup;
    Vec3_Subtract(&b->pos, &a->pos, &dir);
    Col_Normalize(&dir);
    Col_Support(a, &dir, &sup);
    float ra = Vec3_Magnitude(&sup);
    Vec3_Subtract(&a->pos, &b->pos, &dir);
    Col_Normalize(&dir);
    Col_Support(b, &dir, &sup);
    float sum = ra + Vec3_Magnitude(&sup);
    sum = sum * sum;
    float d = Col_sqrtf(sum) - dist;
    if (d < 0.0f) {
        d = -1.0f;
    }
    return d;
}

float Col_SphereBox(clObjCollChecker *self, CollisionObject *a, CollisionObject *b) {
    float dist = Col_sqrtf(PSVECSquareDistance(&a->pos, &b->pos));
    Vec dir;
    Vec sup;
    Vec3_Subtract(&a->pos, &b->pos, &dir);
    Col_Normalize(&dir);
    float r = a->radius;
    if (b->type != 1) {
        sup.x = 0.0f;
        sup.y = 0.0f;
        sup.z = 0.0f;
    } else {
        Vec row;
        Vec ext;
        ext.x = r;
        ext.y = r;
        ext.z = r;
        Col_BoxSupport(b, &ext, &dir, &sup, row);
    }
    float d = Vec3_Magnitude(&sup) - dist;
    if (d < 0.0f) {
        d = -1.0f;
    }
    return d;
}

/* Sphere/box overlap tests (0x80207E3C..0x80208E30). */

/* Box support offset along dir, with ext added to the half extents. */

static inline void Col_GetSupport(CollisionObject *o, Vec *dir, Vec *out) {
    switch (o->type) {
    case 0:
        PSVECScale(dir, out, o->radius);
        break;
    case 1:
        Col_Support(o, dir, out);
        break;
    default:
        out->x = 0.0f;
        out->y = 0.0f;
        out->z = 0.0f;
        break;
    }
}

/* Writes o's contact against other, pushing out from `from` toward `to`. */
static inline float Col_SphereSphere(CollisionObject *a, CollisionObject *b) {
    float dsq = PSVECSquareDistance(&a->pos, &b->pos);
    float rs = a->radius + b->radius;
    float d = Col_sqrtf(rs * rs) - Col_sqrtf(dsq);
    if (d < 0.0f) {
        return -1.0f;
    }
    return d;
}

#define COL_RESOLVE(o, oth, from, to, dep)              \
    do {                                                \
        Vec3_Subtract(from, to, &dir);                  \
        Col_Normalize(&dir);                            \
        Col_GetSupport(o, &dir, &sup);                  \
        PSVECAdd(&sup, &(o)->pos, &sup);                \
        (o)->hit = 1;                                   \
        (o)->depth = dep;                               \
        (o)->normal = dir;                              \
        (o)->contact = sup;                             \
        (o)->other = oth;                               \
    } while (0)

void CollisionTest_TestPair(clObjCollChecker *self, CollisionObject *a, CollisionObject *b) {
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
    case 0:
        if (b->type == 0) {
            depth = Col_SphereSphere(a, b);
        } else if (b->type == 1) {
            depth = Col_SphereBox(self, a, b);
        }
        break;
    case 1:
        if (b->type == 0) {
            depth = Col_SphereBox(self, b, a);
        } else if (b->type == 1) {
            depth = CollisionTest_CalcPenetration(self, a, b);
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

extern "C" void CollisionMgr_Render(void) {}

/* Clears the last test's result. Parsed before Update, so its zero vector
 * is the first object of the unit's .rodata and Update's own is the second. */
static inline void ClearHit(CollisionObject *o) {
    Vec zero = {0.0f, 0.0f, 0.0f};
    o->hit = 0;
    o->depth = 0.0f;
    o->normal = zero;
    o->contact = zero;
    o->other = 0;
}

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
    CollisionObject **jt;
    for (i = 0; i < 2; i++) {
        std::vector<CollisionObject *> &v = lists[i];
        it = v.begin();
        while (it != v.end()) {
            for (jt = it + 1; jt != v.end(); jt++) {
                for (a = *it; a; a = a->next) {
                    for (b = *jt; b; b = b->next) {
                        CollisionTest_TestPair(this, a, b);
                    }
                }
            }
            it = v.erase(it);
        }
    }
}

void clObjCollChecker::Add(CollisionObject *obj, int list) {
    lists[list].push_back(obj);
}

clObjCollChecker::~clObjCollChecker() {}

clObjCollChecker::clObjCollChecker() {}

static inline void SetVector(Vec *dst, float x, float y, float z) {
    dst->x = x;
    dst->y = y;
    dst->z = z;
}

void CollisionObject::SetBox(const Vec *pos, const Vec *rot, float hx, float hy, float hz) {
    this->type = 1;
    this->half.x = hx;
    this->half.y = hy;
    this->half.z = hz;
    float x = pos->x, y = pos->y, z = pos->z;
    this->pos.x = x;
    this->pos.y = y;
    this->pos.z = z;
    SetVector(&this->rot, rot->x, rot->y, rot->z);
}

void CollisionObject::SetPosAndBounds(const Vec *pos, const Vec *rot, float hx, float hy, float hz) {
    this->type = 1;
    this->half.x = hx;
    this->half.y = hy;
    this->half.z = hz;
    this->pos = *pos;
    SetVector(&this->rot, rot->x, rot->y, rot->z);
}

CollisionObject::~CollisionObject() {}

CollisionObject::CollisionObject(int type, int ownerId) {
    next = 0;
    this->type = type;
    this->ownerId = ownerId;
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
    ClearHit(this);
}
