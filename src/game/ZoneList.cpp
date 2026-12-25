/*
 * Trigger-zone lists (box and quad zones chained through `next`, vtable at
 * +4). The area classes own their compiler-emitted vtables and RTTI. The
 * game-mode wrapper clAttract is in ZoneList_Attract.cpp; the mini-game
 * lookups that used to head this file are in MiniGame.c, whose translation
 * unit ends right before this one.
 *
 * Built with GC/2.7: the zone ctors schedule src loads across the stores
 * to `this`, which GC/1.3.2 never does.
 */
#include "game/ZoneList.h"
#include "game/types/size_t.h"

#include "game/types/Vec3.h"
#include "game/types/ZoneVolume.h"

extern "C" {
extern float Vec3_Magnitude(const Vec3 *v); /* SDK PSVEC* (dolphin/mtx/vec.c), on this unit's Vec3; game/types/mtx_fns.h takes Vec * */
extern void Vec3_Normalize(const Vec3 *in, Vec3 *out); /* SDK PSVEC* (dolphin/mtx/vec.c), on this unit's Vec3; game/types/mtx_fns.h takes Vec * */
extern void Vec3_Subtract(const Vec3 *a, const Vec3 *b, Vec3 *out); /* SDK PSVEC* (dolphin/mtx/vec.c), on this unit's Vec3; game/types/mtx_fns.h takes Vec * */
#include "game/types/mtx_fns.h"
extern void *clCSSceneAttract_Create(void);
}

#include "game/types/operator_new.h"


void ZoneVolume::Draw() {
}

struct clAreaData {
    clAreaData *next;
    clAreaData() { next = 0; }
    virtual ~clAreaData() {
        if (next) {
            delete next;
        }
    }
    virtual unsigned char Contains(Vec3 *pos);
    void Append(clAreaData *add);
};

struct clAreaDataSimple : clAreaData {
    unsigned int flags;
    float top;
    float bottom;
    Vec3 origin;
    Vec3 u;
    Vec3 v;
    float lenU;
    float lenV;
    float maxX, maxZ;
    float minX, minZ;
    /* No key function: the inline virtuals and their declaration order
     * place the table after Exact and export the dtor before Contains. */
    virtual inline ~clAreaDataSimple();
    virtual inline unsigned char Contains(Vec3 *pos);
    clAreaDataSimple(const ZoneSrc *src);
};

struct clAreaDataExact : clAreaData {
    unsigned int flags;
    float top;
    float bottom;
    Vec3 p[4];
    Vec3 n[4];
    float maxX, maxZ;
    float minX, minZ;
    virtual unsigned char Contains(Vec3 *pos);
    clAreaDataExact(const ZoneSrc *src);
    virtual ~clAreaDataExact();
};

unsigned char ZoneVolume::Contains(Vec3 *pos) {
    clAreaData *z;
    for (z = head; z; z = z->next) {
        if (z->Contains(pos)) {
            return 1;
        }
    }
    return 0;
}

unsigned char clAreaData::Contains(Vec3 *pos) {
    return 0;
}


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

void clAreaData::Append(clAreaData *add) {
    if (this->next) {
        this->next->Append(add);
    } else {
        this->next = add;
    }
}

static inline void BoxZone_Extend(clAreaDataSimple *z, const Vec3 *p) {
    if (p->x < z->minX) {
        z->minX = p->x;
    }
    if (p->x > z->maxX) {
        z->maxX = p->x;
    }
    if (p->z < z->minZ) {
        z->minZ = p->z;
    }
    if (p->z > z->maxZ) {
        z->maxZ = p->z;
    }
}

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
    lenU = Vec3_Magnitude(&u);
    lenV = Vec3_Magnitude(&v);
    Vec3_Normalize(&u, &u);
    Vec3_Normalize(&v, &v);
    minX = maxX = src->p[0].x;
    minZ = maxZ = src->p[0].z;
    BoxZone_Extend(this, &src->p[1]);
    BoxZone_Extend(this, &src->p[2]);
    BoxZone_Extend(this, &src->p[3]);
}

/* __dt__10clAreaDataFv is clAreaData::~clAreaData (emitted here for the ctors' cleanup). */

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
        p[0] = src->p[0];
        p[1] = src->p[1];
        p[2] = src->p[2];
        p[3] = src->p[3];
    }
    p[0].y = 0.0f;
    p[1].y = 0.0f;
    p[2].y = 0.0f;
    p[3].y = 0.0f;
    for (int i = 0; i < 4; i++) {
        Vec3 d;
        int j = i + 1;
        if (j >= 4) {
            j -= 4;
        }
        Vec3_Subtract(&p[j], &p[i], &d);
        n[i].x = -d.z;
        n[i].y = d.y;
        n[i].z = d.x;
        Vec3_Normalize(&n[i], &n[i]);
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

ZoneVolume::~ZoneVolume() {
    delete head;
}

ZoneVolume::ZoneVolume(const ZoneSrc *src, int count) {
    head = 0;
    ZoneList_Build(this, src, count);
}

clAreaDataExact::~clAreaDataExact() {
}

unsigned char clAreaDataExact::Contains(Vec3 *pos) {
    Vec3 d;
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
        Vec3_Subtract(pos, &p[i], &d);
        if (Vec3_Dot(&n[i], &d) < 0.0f) {
            return 0;
        }
    }
    return 1;
}

unsigned char clAreaDataSimple::Contains(Vec3 *pos) {
    Vec3 d;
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
    Vec3_Subtract(pos, &origin, &d);
    t = Vec3_Dot(&u, &d);
    if (t < 0.0f || t > lenU) {
        return 0;
    }
    t = Vec3_Dot(&v, &d);
    if (t < 0.0f || t > lenV) {
        return 0;
    }
    return 1;
}

clAreaDataSimple::~clAreaDataSimple() {
}
