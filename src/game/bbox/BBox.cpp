/* Built with -inline noauto (configure.py): nothing here is auto-inlined in
 * the target, the small helpers are called. */

/* 0x80189808: add the octant `oct` child box of an octree node, unless it
 * already exists. */

#include "game/types/BBox.h"

extern "C" {
/* The eight corner directions of a box (.data). */
Vec3 g_bboxOctantDirs[8] = {
    { -1.0f, -1.0f, -1.0f },
    { 1.0f, -1.0f, -1.0f },
    { -1.0f, -1.0f, 1.0f },
    { 1.0f, -1.0f, 1.0f },
    { -1.0f, 1.0f, -1.0f },
    { 1.0f, 1.0f, -1.0f },
    { -1.0f, 1.0f, 1.0f },
    { 1.0f, 1.0f, 1.0f }
};

void BBox_EnsureChild(BBox *box, int oct) {
    BBox *c;
    BBox *nb;
    Vec3 lo;
    Vec3 hi;
    float hx, hy, hz;
    float cx, cy, cz;
    for (c = box->child; c != 0; c = c->next) {
        if ((c->oct & 0xf) == oct) return;
    }
    hx = 0.25f * (box->max.x - box->min.x);
    hy = 0.25f * (box->max.y - box->min.y);
    hz = 0.25f * (box->max.z - box->min.z);
    cx = hx * g_bboxOctantDirs[oct].x + box->center.x;
    cy = hy * g_bboxOctantDirs[oct].y + box->center.y;
    cz = hz * g_bboxOctantDirs[oct].z + box->center.z;
    lo.x = cx - hx;
    lo.y = cy - hy;
    lo.z = cz - hz;
    hi.x = cx + hx;
    hi.y = cy + hy;
    hi.z = cz + hz;
    nb = new BBox(&lo, &hi, box, oct);
    if (box->child == 0) {
        box->child = nb;
    } else {
        for (c = box->child; c->next != 0; c = c->next) {
        }
        c->next = nb;
    }
}
}

extern "C" {
/* Written in the reverse of their .sbss order: C++ places them backwards. */
int g_bboxEntryCount;
int g_bboxNodeCount;
extern void MemoryManager_TimedFree(void *p);

void BBox_FreeEntries(BBox *o) {
    ShadowEntry *l = o->head;
    while (l != 0) {
        ShadowEntry *next = l->next;
        if (l != 0) {
            g_bboxEntryCount--;
            MemoryManager_TimedFree(l);
        }
        l = next;
    }
    o->head = 0;
}

/* Octree shadow entries: reconstructed from the target and adjacent box methods. */
extern Vec3 g_bboxOctantDirs[8];
extern void *Alloc(unsigned int);
extern void BBox_EnsureChild(BBox *, int);
static inline ShadowEntry *NewEntry(FlagObject *jobj, FlagObject *dobj, Vec3 *pos, float radius) {
    ShadowEntry *l = (ShadowEntry *)Alloc(sizeof(ShadowEntry));
    if (l) {
        g_bboxEntryCount++;
        l->next = 0;
        l->dobj = dobj;
        l->pos.x = pos->x;
        l->pos.y = pos->y;
        l->pos.z = pos->z;
        l->radius = radius;
        l->jobj = jobj;
    }
    return l;
}
static inline int FindOctant(BBox *box, Vec3 *pos, float radius) {
    float cx, hz, hy, hx;
    hx = 0.25f * (box->max.x - box->min.x);
    hy = 0.25f * (box->max.y - box->min.y);
    hz = 0.25f * (box->max.z - box->min.z);
    for (box->cursor = 0; box->cursor < 8; box->cursor++) {
        int oct = box->cursor;
        float cy, cz;
        cx = hx * g_bboxOctantDirs[oct].x + box->center.x;
        cy = hy * g_bboxOctantDirs[oct].y + box->center.y;
        cz = hz * g_bboxOctantDirs[oct].z + box->center.z;
        if (pos->x - radius > cx - hx && pos->y - radius > cy - hy && pos->z - radius > cz - hz && pos->x + radius < cx + hx && pos->y + radius < cy + hy && pos->z + radius < cz + hz) return oct;
    }
    return -1;
}
void BBox_Insert(BBox *box, FlagObject *jobj, FlagObject *dobj, Vec3 *pos, float radius) {
    int oct = FindOctant(box, pos, radius);
    if (oct >= 0) {
        BBox *c;
        BBox_EnsureChild(box, oct);
        for (c = box->child; c; c = c->next) {
            if ((c->oct & 0xf) == oct) {
                BBox_Insert(c, jobj, dobj, pos, radius);
                return;
            }
        }
    }
    if (!box->head) box->head = NewEntry(jobj, dobj, pos, radius);
    else {
        ShadowEntry *l = box->head;
        while (l->next) l = l->next;
        l->next = NewEntry(jobj, dobj, pos, radius);
    }
}

/* Octree shadow entries: reconstructed from the target and adjacent box methods. */
static inline void ClearBounds(BBox *box) {
    box->min.x = 0.0f;
    box->min.y = 0.0f;
    box->min.z = 0.0f;
    box->max.x = 0.0f;
    box->max.y = 0.0f;
    box->max.z = 0.0f;
    box->radius = 0.0f;
}
static inline void ClearEntries(BBox *box) {
    ShadowEntry *l = box->head;
    while (l) {
        ShadowEntry *next = l->next;
        if (l) {
            g_bboxEntryCount--;
            MemoryManager_TimedFree(l);
        }
        l = next;
    }
    box->head = 0;
}
static inline void DeleteInner(BBox *box) {
    if (box) {
        if (box->next) {
            delete box->next;
            box->next = 0;
        }
        if (box->child) {
            delete box->child;
            box->child = 0;
        }
        BBox_FreeEntries(box);
        ClearBounds(box);
        g_bboxNodeCount--;
        MemoryManager_TimedFree(box);
    }
}
static inline void DeleteOuter(BBox *box) {
    if (box) {
        if (box->next) {
            DeleteInner(box->next);
            box->next = 0;
        }
        if (box->child) {
            DeleteInner(box->child);
            box->child = 0;
        }
        ClearEntries(box);
        ClearBounds(box);
        g_bboxNodeCount--;
        MemoryManager_TimedFree(box);
    }
}
void BBox_Clear(BBox *box) {
    if (box->next) {
        DeleteOuter(box->next);
        box->next = 0;
    }
    if (box->child) {
        DeleteOuter(box->child);
        box->child = 0;
    }
    ClearEntries(box);
    ClearBounds(box);
}

#include "game/types/Vec3.h"

extern void BBox_Clear(BBox *box);
extern void Vec3_Subtract(Vec3 *a, Vec3 *b, Vec3 *out);
extern float Vec3_Magnitude(Vec3 *v);

void BBox_SetBounds(BBox *box, Vec3 *min, Vec3 *max) {
    Vec3 d;
    BBox_Clear(box);
    box->min.x = min->x;
    box->min.y = min->y;
    box->min.z = min->z;
    box->max.x = max->x;
    box->max.y = max->y;
    box->max.z = max->z;
    box->center.x = 0.5f * (box->max.x + box->min.x);
    box->center.y = 0.5f * (box->max.y + box->min.y);
    box->center.z = 0.5f * (box->max.z + box->min.z);
    Vec3_Subtract(&box->max, &box->center, &d);
    box->radius = Vec3_Magnitude(&d);
}

static inline void Base_Dtor(BBox *n) {
    n->min.x = 0.0f;
    n->min.y = 0.0f;
    n->min.z = 0.0f;
    n->max.x = 0.0f;
    n->max.y = 0.0f;
    n->max.z = 0.0f;
    n->radius = 0.0f;
    g_bboxNodeCount--;
}

static inline void Inner_Delete(BBox *c) {
    if (c != 0) {
        if (c->next != 0) {
            delete c->next;
            c->next = 0;
        }
        if (c->child != 0) {
            delete c->child;
            c->child = 0;
        }
        BBox_FreeEntries(c);
        Base_Dtor(c);
        MemoryManager_TimedFree(c);
    }
}

}

/* The destructor frees the octants below, then the node's own entries. */
BBox::~BBox() {
    ShadowEntry *l;
    ShadowEntry *n2;
    if (next != 0) {
        Inner_Delete(next);
        next = 0;
    }
    if (child != 0) {
        Inner_Delete(child);
        child = 0;
    }
    l = head;
    while (l != 0) {
        n2 = l->next;
        if (l != 0) {
            g_bboxEntryCount--;
            MemoryManager_TimedFree(l);
        }
        l = n2;
    }
    head = 0;
    Base_Dtor(this);
}

extern "C" {

extern void BBox_SetBounds(BBox *box, Vec3 *min, Vec3 *max);
}

BBox::BBox(Vec3 *min_, Vec3 *max_, BBox *parent_, int oct_) {
    g_bboxNodeCount++;
    min.x = 0.0f;
    min.y = 0.0f;
    min.z = 0.0f;
    max.x = 0.0f;
    max.y = 0.0f;
    max.z = 0.0f;
    oct = oct_;
    parent = parent_;
    next = 0;
    child = 0;
    head = 0;
    BBox_SetBounds(this, min_, max_);
}

BBox::BBox() {
    g_bboxNodeCount++;
    min.x = 0.0f;
    min.y = 0.0f;
    min.z = 0.0f;
    max.x = 0.0f;
    max.y = 0.0f;
    max.z = 0.0f;
    oct = 0;
    parent = 0;
    next = 0;
    child = 0;
    head = 0;
}
