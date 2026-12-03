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
    if (teSingleton<clShadowManager>::ms_instance == 0) {
        teSingleton<clShadowManager>::ms_instance = new ShadowAreaMgr(archive);
    }
    return 1;
}

extern "C" int ShadowAreaMgr_Destroy(void)
{
    delete teSingleton<clShadowManager>::ms_instance;
    teSingleton<clShadowManager>::ms_instance = 0;
    return 1;
}

static inline u8 ShadowAreaEntry_Contains(const ShadowAreaEntry *entry, const Vec3f &p)
{
    if (!entry->valid) {
        return FALSE;
    }
    for (int i = 0; i < 6; i++) {
        Vec3f d;
        d.x = p.x - entry->edges[i].point.x;
        d.y = p.y - entry->edges[i].point.y;
        d.z = p.z - entry->edges[i].point.z;
        if (d.Dot(entry->edges[i].normal) < 0.0f) {
            return FALSE;
        }
    }
    return TRUE;
}

extern "C" int ShadowAreaMgr_QueryPoint(const ShadowAreaMgr *self, float x, float y, float z)
{
    Vec3f p(x, y, z);
    int i = self->count;
    while (i > 0) {
        i--;
        if (ShadowAreaEntry_Contains(&self->entries[i], p) == TRUE) {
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
    VHolder<clNormal3D> model(new clNormal3D((const char *)archive, 0));
    root = (HSD_JObj *)Archive_GetRootJObj(model.p);
    count = 0;
    while (root != 0) {
        node = HSD_JObjGetDObj(root);
        while (node != 0) {
            it = DObjGetPObj(node);
            while (it != 0) {
                if (DList_GetPObjWorldQuads(root, it, buf) == 1) {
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
