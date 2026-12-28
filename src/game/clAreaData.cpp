/*
 * Trigger-zone lists (box and quad zones chained through `next`, vtable at
 * +4). The area classes own their compiler-emitted vtables and RTTI. The
 * game-mode wrapper clAttract is in clAttract.cpp; the mini-game
 * lookups that used to head this file are in clCGame.cpp, whose translation
 * unit ends right before this one.
 *
 * Built with GC/2.7: the zone ctors schedule src loads across the stores
 * to `this`, which GC/1.3.2 never does.
 */
#include "game/ZoneList.h"
#include "game/types/size_t.h"

#include "game/types/Vec.h"
#include "game/types/ZoneVolume.h"
#include "game/types/operator_new.h"

#include "game/types/mtx_fns.h"
#include "game/clCSSceneCreators.h"

struct clAreaData {
    clAreaData *next;
    clAreaData() { next = 0; }
    virtual ~clAreaData() {
        if (next) {
            delete next;
        }
    }
    virtual unsigned char Contains(Vec *pos) {
        return 0;
    }
    void Append(clAreaData *add);
};

struct clAreaDataSimple : clAreaData {
    unsigned int flags;
    float top;
    float bottom;
    Vec origin;
    Vec u;
    Vec v;
    float lenU;
    float lenV;
    float maxX, maxZ;
    float minX, minZ;
    virtual ~clAreaDataSimple() {}
    virtual unsigned char Contains(Vec *pos) {
        Vec d;
        float t;
        if (pos->x < minX || pos->x > maxX || pos->z < minZ || pos->z > maxZ) {
            return 0;
        }
        if ((flags & 1) && pos->y > top) {
            return 0;
        }
        if ((flags & 2) && pos->y < bottom) {
            return 0;
        }
        PSVECSubtract(pos, &origin, &d);
        t = PSVECDotProduct(&u, &d);
        if (t < 0.0f || t > lenU) {
            return 0;
        }
        t = PSVECDotProduct(&v, &d);
        if (t < 0.0f || t > lenV) {
            return 0;
        }
        return 1;
    }
    clAreaDataSimple(const ZoneSrc *src);
    void Extend(const Vec *p);
};

struct clAreaDataExact : clAreaData {
    unsigned int flags;
    float top;
    float bottom;
    Vec p[4];
    Vec n[4];
    float maxX, maxZ;
    float minX, minZ;
    virtual ~clAreaDataExact() {}
    virtual unsigned char Contains(Vec *pos) {
        Vec d;
        int i;
        if (pos->x < minX || pos->x > maxX || pos->z < minZ || pos->z > maxZ) {
            return 0;
        }
        if ((flags & 1) && pos->y > top) {
            return 0;
        }
        if ((flags & 2) && pos->y < bottom) {
            return 0;
        }
        for (i = 0; i < 4; i++) {
            PSVECSubtract(pos, &p[i], &d);
            if (PSVECDotProduct(&n[i], &d) < 0.0f) {
                return 0;
            }
        }
        return 1;
    }
    clAreaDataExact(const ZoneSrc *src);
};

extern "C" void ZoneList_Build(ZoneVolume *l, const ZoneSrc *src, int count);

ZoneVolume::ZoneVolume(const ZoneSrc *src, int count) {
    head = 0;
    ZoneList_Build(this, src, count);
}

ZoneVolume::~ZoneVolume() {
    delete head;
}

/* A quad zone: the four corners flattened to y 0 (in reverse order with
 * flag 8), each edge's normal in the plane, and the bounding box. */
clAreaDataExact::clAreaDataExact(const ZoneSrc *src) {
    flags = src->flags;
    top = src->top;
    bottom = src->bottom;
    if (flags & 8) {
        p[0] = src->p[3];
        p[1] = src->p[2];
        p[2] = src->p[1];
        p[3] = src->p[0];
    } else {
        for (int k = 0; k < 4; k++) {
            p[k] = src->p[k];
        }
    }
    for (int k = 0; k < 4; k++) {
        p[k].y = 0.0f;
    }
    for (int i = 0; i < 4; i++) {
        Vec d;
        int j = i + 1;
        if (j >= 4) {
            j -= 4;
        }
        PSVECSubtract(&p[j], &p[i], &d);
        n[i].x = -d.z;
        n[i].y = d.y;
        n[i].z = d.x;
        PSVECNormalize(&n[i], &n[i]);
        if (i == 0) {
            minX = maxX = p[i].x;
            minZ = maxZ = p[i].z;
        } else {
            if (p[i].x < minX) {
                minX = p[i].x;
            }
            if (p[i].x > maxX) {
                maxX = p[i].x;
            }
            if (p[i].z < minZ) {
                minZ = p[i].z;
            }
            if (p[i].z > maxZ) {
                maxZ = p[i].z;
            }
        }
    }
}

/* Grows the x/z bounds to take in p. */
inline void clAreaDataSimple::Extend(const Vec *p) {
    if (p->x < minX) {
        minX = p->x;
    }
    if (p->x > maxX) {
        maxX = p->x;
    }
    if (p->z < minZ) {
        minZ = p->z;
    }
    if (p->z > maxZ) {
        maxZ = p->z;
    }
}

/* A box zone: corner 0 and the two unit edges to corners 1 and 3 with
 * their lengths, and the bounding box of all four corners. */
clAreaDataSimple::clAreaDataSimple(const ZoneSrc *src) {
    flags = src->flags;
    top = src->top;
    bottom = src->bottom;
    origin = src->p[0];
    u.x = src->p[1].x - src->p[0].x;
    u.y = 0.0f;
    u.z = src->p[1].z - src->p[0].z;
    v.x = src->p[3].x - src->p[0].x;
    v.y = 0.0f;
    v.z = src->p[3].z - src->p[0].z;
    lenU = PSVECMag(&u);
    lenV = PSVECMag(&v);
    PSVECNormalize(&u, &u);
    PSVECNormalize(&v, &v);
    minX = maxX = src->p[0].x;
    minZ = maxZ = src->p[0].z;
    Extend(&src->p[1]);
    Extend(&src->p[2]);
    Extend(&src->p[3]);
}

void clAreaData::Append(clAreaData *add) {
    if (this->next) {
        this->next->Append(add);
    } else {
        this->next = add;
    }
}

/* Makes a zone for each of the count sources (a quad zone with flag 4,
 * else a box) and chains them onto the list. */
extern "C" void ZoneList_Build(ZoneVolume *l, const ZoneSrc *src, int count) {
    int i;
    for (i = 0; i < count; i++) {
        clAreaData *z;
        if (src[i].flags & 4) {
            z = new clAreaDataExact(&src[i]);
        } else {
            z = new clAreaDataSimple(&src[i]);
        }
        if (l->head == 0) {
            l->head = z;
        } else {
            l->head->Append(z);
        }
    }
}

unsigned char ZoneVolume::Contains(Vec *pos) {
    clAreaData *z;
    for (z = head; z; z = z->next) {
        if (z->Contains(pos)) {
            return 1;
        }
    }
    return 0;
}

void ZoneVolume::Draw() {}
