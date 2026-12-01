/*
 * 0x800AA8FC..0x800AB17C: clShadowManager, the singleton holding the course's
 * convex shadow volumes (teSingleton<clShadowManager> base). One TU (was
 * ShadowAreaMgr_Dtor.c, dtor_800AA980.c, ShadowAreaEdge_Dtor.c,
 * ShadowAreaMgr_Ctor.c and this file), compiled with -inline deferred: the
 * definitions are in reverse address order. It owns .rodata
 * 0x80328570..0x803285BC, .data 0x80411DF8..0x80411E20 and .sdata
 * 0x806CF248..0x806CF258; the compiler emits the class names, RTTI, base
 * list and vtables.
 */
#include "game/ShadowAreaMgr_private.h"
#include "libc/stddef.h"

extern "C" void DebugPrintf(const char *, ...);

/* fakematch (deferred codegen order): the natural code is the inline
 * `virtual ~teSingleton() {}` in the template; as a specialization it is an
 * ordinary function, which deferred mode emits last, where the original has
 * it (same as clDrawManager.cpp). */
template <> teSingleton<clShadowManager>::~teSingleton() {}

ShadowAreaEntry::ShadowAreaEntry() : valid(0)
{
}

static inline float ShadowArea_Sqrt(float x)
{
    volatile float result;

    if (x > 0.0f) {
        double g = __frsqrte(x);
        g = 0.5 * g * (3.0 - x * (g * g));
        g = 0.5 * g * (3.0 - x * (g * g));
        g = 0.5 * g * (3.0 - x * (g * g));
        result = (float)(x * g);
        return result;
    }
    return x;
}

inline void Vec3f::Normalize()
{
    float len = ShadowArea_Sqrt(Dot(*this));
    if (len <= 0.0f) {
        z = 0.0f;
        y = 0.0f;
        x = 0.0f;
    } else {
        float s = 1.0f / len;
        x *= s;
        y *= s;
        z *= s;
    }
}

static inline void CrossInto(Vec3f *o, const Vec3f &a, const Vec3f &b)
{
    float cx, cy, cz;
    cy = a.z * b.x - a.x * b.z;
    cz = a.x * b.y - a.y * b.x;
    cx = a.y * b.z - a.z * b.y;
    o->Set(cx, cy, cz);
}

extern "C" int ShadowAreaEntry_ComputeEdgeNormals(ShadowAreaEntry *self, ShadowAreaSrc *src)
{
    int i;
    ShadowAreaEdge *edge;

    if (self->valid == 1) {
        return 0;
    }
    for (i = 0; i < 6; i++) {
        ShadowAreaSrc *s = &src[i];
        edge = &self->edges[i];
        edge->point.Set(s->origin.x, s->origin.y, s->origin.z);
        Vec3f a(s->a.x - s->origin.x, s->a.y - s->origin.y,
                s->a.z - s->origin.z);
        a.Normalize();
        Vec3f b(s->b.x - s->origin.x, s->b.y - s->origin.y,
                s->b.z - s->origin.z);
        b.Normalize();
        CrossInto(&b, a, b);
        edge->normal.Set(b.x, b.y, b.z);
    }
    self->src = *(ShadowAreaMesh *)src;
    self->valid = 1;
    return 1;
}

extern "C" int ShadowAreaMgr_GetOrCreate(void *archive)
{
    if (g_shadowAreaMgr == 0) {
        g_shadowAreaMgr = new ShadowAreaMgr(archive);
    }
    return 1;
}

extern "C" int ShadowAreaMgr_Destroy(void)
{
    delete g_shadowAreaMgr;
    g_shadowAreaMgr = 0;
    return 1;
}

/* fakematch (register allocation): Separate point and normal cursors reproduce the unrolled plane loop.
 * natural: subtract the edge point from p and test the dot product with the edge normal. */
static inline const unsigned char *ShadowEntryBase(const ShadowAreaMgr *mgr, int index)
{
    return reinterpret_cast<const unsigned char *>(mgr)
           + index * static_cast<int>(sizeof(ShadowAreaEntry));
}

static inline const Vec3f &ShadowEdgePoint(const unsigned char *base)
{
    return *reinterpret_cast<const Vec3f *>(base + offsetof(ShadowAreaMgr, entries)
                                            + offsetof(ShadowAreaEntry, edges));
}

static inline u8 ShadowAreaEntry_Contains(const ShadowAreaMgr *mgr, int index,
                                          const ShadowAreaEntry *entry, const Vec3f &p)
{
    if (!entry->valid) {
        return FALSE;
    }

    const unsigned char *normals = reinterpret_cast<const unsigned char *>(entry);
    const unsigned char *points = ShadowEntryBase(mgr, index);
    const Vec3f *normal;
    for (int i = 0; i < 6; i++) {
        Vec3f d;
        normal = reinterpret_cast<const Vec3f *>(normals + offsetof(ShadowAreaEntry, edges)
                                                 + offsetof(ShadowAreaEdge, normal));
        d.x = p.x - ShadowEdgePoint(points).x;
        d.y = p.y - ShadowEdgePoint(points).y;
        d.z = p.z - ShadowEdgePoint(points).z;
        if (d.Dot(*normal) < 0.0f) {
            return FALSE;
        }
        points += sizeof(ShadowAreaEdge);
        normals += sizeof(ShadowAreaEdge);
    }
    return TRUE;
}

extern "C" int ShadowAreaMgr_QueryPoint(const ShadowAreaMgr *self, float x, float y, float z)
{
    Vec3f p(x, y, z);
    int i = self->count;
    while (i > 0) {
        i--;
        if (ShadowAreaEntry_Contains(self, i, reinterpret_cast<const ShadowAreaEntry *>(
                ShadowEntryBase(self, i) + offsetof(ShadowAreaMgr, entries)), p) == TRUE) {
            return 1;
        }
    }
    return 0;
}

#pragma use_lmw_stmw on
extern "C" int ShadowAreaMgr_BuildFromArchive(ShadowAreaMgr *self, void *archive)
{
    u8 buf[0x120];
    HSD_JObj *root;
    int count;
    HSD_DObj *node;
    HSD_PObj *it;

    if (archive == 0) {
        return 0;
    }
    SAArchiveOwner model(new SAArchiveModel(archive, 0));
    root = (HSD_JObj *)Archive_GetRootJObj(model.object);
    count = 0;
    while (root != 0) {
        node = HSD_JObjGetDObj(root);
        while (node != 0) {
            it = DObjGetPObj(node);
            while (it != 0) {
                if (fn_80184928(root, it, buf) == 1) {
                    ShadowAreaEntry_ComputeEdgeNormals(&self->entries[count], (ShadowAreaSrc *)buf);
                    it = PObjNext(it);
                    count++;
                    if (count >= 0x40) {
                        return count;
                    }
                }
            }
            node = DObjNext(node);
        }
        root = root == 0 ? 0 : root->next;
    }
    return count;
}

#pragma use_lmw_stmw reset

clShadowManager::clShadowManager(void *archive)
{
    count = 0;
    count = ShadowAreaMgr_BuildFromArchive(this, archive);
    DebugPrintf("all shadow area object %d\n", count);
}

clShadowManager::~clShadowManager()
{
}
