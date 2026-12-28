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
extern "C" {
#include "sysdolphin/baselib/jobj.h"
#include "sysdolphin/baselib/dobj.h"
}
#include "game/types/operator_new.h"
#include "game/types/clShadowManager.h"
#include "game/ShadowAreaMgr.h"
#include "game/types/clNormal3D.h"
#include "game/types/HSD_PObj.h"
#include <memory>
#include "game/clNormal3D.h"
#include "game/miyazakishare/DListUtil.h"
#include "libc/stddef.h"

#include "game/Debug.h"
#include "game/MathInline.h"

static inline HSD_PObj *DObjGetPObj(HSD_DObj *p) {
    return p ? p->pobj : 0;
}
static inline HSD_DObj *DObjNext(HSD_DObj *p) {
    return p ? p->next : 0;
}
static inline HSD_PObj *PObjNext(HSD_PObj *p) {
    return p ? p->next : 0;
}

ShadowAreaEntry::ShadowAreaEntry() : valid(0) {}

inline void Vec3f::Normalize() {
    float len = MathInline_sqrtf(Dot(*this));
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

static inline void CrossInto(Vec3f *o, const Vec3f &a, const Vec3f &b) {
    float cx, cy, cz;
    cy = a.z * b.x - a.x * b.z;
    cz = a.x * b.y - a.y * b.x;
    cx = a.y * b.z - a.z * b.y;
    o->Set(cx, cy, cz);
}

int ShadowAreaEntry::ComputeEdgeNormals(ShadowAreaFaces *src) {
    int i;
    ShadowAreaEdge *edge;

    if (this->valid == 1) {
        return 0;
    }
    for (i = 0; i < 6; i++) {
        const DListQuad *s = &src->quads[i];
        edge = &this->edges[i];
        edge->point.Set(s->vertex[0].x, s->vertex[0].y, s->vertex[0].z);
        Vec3f a(s->vertex[1].x - s->vertex[0].x, s->vertex[1].y - s->vertex[0].y,
                s->vertex[1].z - s->vertex[0].z);
        a.Normalize();
        Vec3f b(s->vertex[2].x - s->vertex[0].x, s->vertex[2].y - s->vertex[0].y,
                s->vertex[2].z - s->vertex[0].z);
        b.Normalize();
        CrossInto(&b, a, b);
        edge->normal.Set(b.x, b.y, b.z);
    }
    this->faces = *src;
    this->valid = 1;
    return 1;
}

extern "C" int ShadowAreaMgr_GetOrCreate(void *archive)
{
    if (teSingleton<clShadowManager>::ms_instance == 0) {
        teSingleton<clShadowManager>::ms_instance = new clShadowManager(archive);
    }
    return 1;
}

extern "C" int ShadowAreaMgr_Destroy(void)
{
    delete teSingleton<clShadowManager>::ms_instance;
    teSingleton<clShadowManager>::ms_instance = 0;
    return 1;
}

inline unsigned char ShadowAreaEntry::Contains(const Vec3f &p) const {
    if (!valid) {
        return 0;
    }
    for (int i = 0; i < 6; i++) {
        Vec3f d;
        d.x = p.x - edges[i].point.x;
        d.y = p.y - edges[i].point.y;
        d.z = p.z - edges[i].point.z;
        if (d.Dot(edges[i].normal) < 0.0f) {
            return 0;
        }
    }
    return 1;
}

unsigned char clShadowManager::QueryPoint(float x, float y, float z) const {
    Vec3f p(x, y, z);
    int i = count;
    while (i > 0) {
        i--;
        if (entries[i].Contains(p) == 1) {
            return 1;
        }
    }
    return 0;
}

int clShadowManager::BuildFromArchive(void *archive) {
    ShadowAreaFaces faces;
    HSD_JObj *root;
    int count;
    HSD_DObj *node;
    HSD_PObj *it;

    if (archive == 0) {
        return 0;
    }
    std::auto_ptr<clNormal3D> model(new clNormal3D((const char *)archive, 0));
    root = model.get()->GetRootJObj();
    count = 0;
    while (root != 0) {
        node = HSD_JObjGetDObj(root);
        while (node != 0) {
            it = DObjGetPObj(node);
            while (it != 0) {
                if (DList_GetPObjWorldQuads(root, it, faces.quads) == 1) {
                    entries[count].ComputeEdgeNormals(&faces);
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

clShadowManager::clShadowManager(void *archive) {
    count = 0;
    count = BuildFromArchive(archive);
    DebugPrintf("all shadow area object %d\n", count);
}

clShadowManager::~clShadowManager() {}
