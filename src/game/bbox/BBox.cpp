/* BBox.cpp, 0x80189808..0x8018A32C: the octree node of the shadow set.
 *
 * Built with -inline deferred: the functions stand in the reverse of their
 * address order. */

#include "game/types/BBox.h"
#include "game/types/Vec.h"

extern "C" {
#include "game/types/operator_new.h"

/* The eight corner directions of a box (.data). */
Vec g_bboxOctantDirs[8] = {
    { -1.0f, -1.0f, -1.0f },
    { 1.0f, -1.0f, -1.0f },
    { -1.0f, -1.0f, 1.0f },
    { 1.0f, -1.0f, 1.0f },
    { -1.0f, 1.0f, -1.0f },
    { 1.0f, 1.0f, -1.0f },
    { -1.0f, 1.0f, 1.0f },
    { 1.0f, 1.0f, 1.0f }
};

int g_bboxEntryCount;
int g_bboxNodeCount;

#include "game/types/mtx_fns.h"
}

/* The octant of `box` that holds the sphere, or -1 when it touches several. */
static inline int FindOctant(BBox *box, Vec *pos, float radius) {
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
        if (pos->x - radius > cx - hx && pos->y - radius > cy - hy && pos->z - radius > cz - hz &&
            pos->x + radius < cx + hx && pos->y + radius < cy + hy && pos->z + radius < cz + hz) {
            return oct;
        }
    }
    return -1;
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

BBox::BBox(Vec *min_, Vec *max_, BBox *parent_, int oct_) {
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
    SetBounds(min_, max_);
}

/* Clear deletes the next box and the child, whose destructor calls Clear
 * again: the compiler expands that recursion once. */
BBox::~BBox() {
    Clear();
    g_bboxNodeCount--;
}

void BBox::SetBounds(Vec *min, Vec *max) {
    Vec d;
    Clear();
    this->min.x = min->x;
    this->min.y = min->y;
    this->min.z = min->z;
    this->max.x = max->x;
    this->max.y = max->y;
    this->max.z = max->z;
    this->center.x = 0.5f * (this->max.x + this->min.x);
    this->center.y = 0.5f * (this->max.y + this->min.y);
    this->center.z = 0.5f * (this->max.z + this->min.z);
    PSVECSubtract(&this->max, &this->center, &d);
    this->radius = PSVECMag(&d);
}

void BBox::Clear() {
    if (next) {
        delete next;
        next = 0;
    }
    if (child) {
        delete child;
        child = 0;
    }
    FreeEntries();
    min.x = 0.0f;
    min.y = 0.0f;
    min.z = 0.0f;
    max.x = 0.0f;
    max.y = 0.0f;
    max.z = 0.0f;
    radius = 0.0f;
}

/* Files a display object under the smallest box that holds its sphere. */
void BBox::Insert(FlagObject *jobj, FlagObject *dobj, Vec *pos, float radius) {
    int oct = FindOctant(this, pos, radius);
    if (oct >= 0) {
        BBox *c;
        EnsureChild(oct);
        for (c = this->child; c; c = c->next) {
            if ((c->oct & 0xf) == oct) {
                c->Insert(jobj, dobj, pos, radius);
                return;
            }
        }
    }
    if (!this->head) {
        ShadowEntry *entry = new ShadowEntry;
        if (entry) {
            g_bboxEntryCount++;
            entry->next = 0;
            entry->dobj = dobj;
            entry->pos.x = pos->x;
            entry->pos.y = pos->y;
            entry->pos.z = pos->z;
            entry->radius = radius;
            entry->jobj = jobj;
        }
        this->head = entry;
    } else {
        ShadowEntry *l = this->head;
        while (l->next) {
            l = l->next;
        }
        ShadowEntry *entry = new ShadowEntry;
        if (entry) {
            g_bboxEntryCount++;
            entry->next = 0;
            entry->dobj = dobj;
            entry->pos.x = pos->x;
            entry->pos.y = pos->y;
            entry->pos.z = pos->z;
            entry->radius = radius;
            entry->jobj = jobj;
        }
        l->next = entry;
    }
}

void BBox::FreeEntries() {
    ShadowEntry *l = this->head;
    while (l != 0) {
        ShadowEntry *next = l->next;
        if (l != 0) {
            g_bboxEntryCount--;
            delete l;
        }
        l = next;
    }
    this->head = 0;
}

/* Adds the octant `oct` child box unless it already exists. */
void BBox::EnsureChild(int oct) {
    BBox *c;
    BBox *nb;
    Vec lo;
    Vec hi;
    float hx, hy, hz;
    float cx, cy, cz;
    for (c = this->child; c != 0; c = c->next) {
        int o = c->oct & 0xf;
        if (o == oct) {
            return;
        }
    }
    hx = 0.25f * (this->max.x - this->min.x);
    hy = 0.25f * (this->max.y - this->min.y);
    hz = 0.25f * (this->max.z - this->min.z);
    cx = hx * g_bboxOctantDirs[oct].x + this->center.x;
    cy = hy * g_bboxOctantDirs[oct].y + this->center.y;
    cz = hz * g_bboxOctantDirs[oct].z + this->center.z;
    lo.x = cx - hx;
    lo.y = cy - hy;
    lo.z = cz - hz;
    hi.x = cx + hx;
    hi.y = cy + hy;
    hi.z = cz + hz;
    nb = new BBox(&lo, &hi, this, oct);
    if (this->child == 0) {
        this->child = nb;
    } else {
        for (c = this->child; c->next != 0; c = c->next) {
        }
        c->next = nb;
    }
}

/* Visible shows or hides each shadow of a box by its own sphere test and
 * recurses into the children; a box outside the frustum is hidden whole
 * with Hide, which sets the hidden bit on every shadow of the box and its
 * children (HideList).
 *
 * ASSUMED: HideList and Hide carry one compiled-out assertion each. Nothing
 * of an assertion is left in a release build, but the inliner counts the
 * empty statement, and that weight gives the expansion depth of both
 * recursive functions (docs/thread_tips.md, "Draw utility TU, solved"). */
extern "C" {
#include "game/Cull_SphereInFrustum.h"
}
#define BBOX_ASSERT(cond) ((void)0)

void BBox::Visible() {
    if (Cull_SphereInFrustum(&center, radius)) {
        {
            ShadowEntry *l;
            for (l = head; l; l = l->next) {
                if (!(l->jobj->flags & 0x10)) {
                    if (Cull_SphereVisible(&l->pos, l->radius)) {
                        l->dobj->flags &= ~1;
                    } else {
                        l->dobj->flags |= 1;
                    }
                }
            }
        }
        {
            BBox *c;
            for (c = child; c; c = c->next) {
                c->Visible();
            }
        }
    } else {
        Hide();
    }
}

void BBox::HideList() {
    ShadowEntry *l;
    BBOX_ASSERT(this);
    for (l = head; l; l = l->next) {
        l->dobj->flags |= 1;
    }
}

void BBox::Hide() {
    BBOX_ASSERT(this);
    HideList();
    {
        BBox *c;
        for (c = child; c; c = c->next) {
            c->Hide();
        }
    }
}
