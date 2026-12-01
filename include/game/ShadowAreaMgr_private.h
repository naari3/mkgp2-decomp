#ifndef GAME_SHADOWAREAMGR_PRIVATE_H
#define GAME_SHADOWAREAMGR_PRIVATE_H

/* Shadow area manager: up to 0x40 convex shadow volumes (6 planes each)
 * built from an archive; QueryPoint tests a point against all of them. */
extern "C" {
#include "sysdolphin/baselib/jobj.h"
#include "sysdolphin/baselib/dobj.h"
}

typedef unsigned char u8;
typedef unsigned int u32;
#define TRUE 1
#define FALSE 0

struct Vec3f {
    float x, y, z;
    Vec3f() {}
    ~Vec3f() {}
    Vec3f(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    float Dot(const Vec3f &o) const {
        float xx = x * o.x;
        float yy = y * o.y;
        float zz = z * o.z;
        return zz + (xx + yy);
    }
    void Set(float ax, float ay, float az) { x = ax; y = ay; z = az; }
    void Sub(const Vec3f &a, const Vec3f &b) {
        x = a.x - b.x;
        y = a.y - b.y;
        z = a.z - b.z;
    }
    void CrossFrom(const Vec3f &a, const Vec3f &b) {
        float cx, cz, cy;
        cx = a.y * b.z - a.z * b.y;
        cy = a.z * b.x - a.x * b.z;
        cz = a.x * b.y - a.y * b.x;
        Set(cx, cy, cz);
    }
    void Normalize();
};

/* Vec3f's empty constructor and destructor make the implicit ones of
 * ShadowAreaEdge real functions (0x800AB130 and 0x800AA9E4). */
struct ShadowAreaEdge {
    Vec3f point;
    Vec3f normal;
};

/* The archive mesh is a C aggregate. MWCC emits its assignment in place. */
#pragma cplusplus off
typedef struct ShadowAreaMesh { u32 words[0x48]; } ShadowAreaMesh;
#pragma cplusplus on

struct ShadowAreaEntry {
    u8 valid;
    u8 pad1[3];
    ShadowAreaMesh src;
    ShadowAreaEdge edges[6];
    ShadowAreaEntry();
};


typedef struct ShadowAreaSrc {
    Vec3f origin;
    Vec3f a;
    Vec3f b;
    Vec3f pad;
} ShadowAreaSrc;

#ifdef __cplusplus
extern "C" {
#endif
extern void MemoryManager_TimedFree(void *);
extern void *Archive_GetRootJObj(void *);
extern u8 fn_80184928(void *, void *, void *);
extern void Object_DtorWithGXSync(void *, int);
extern int ShadowAreaEntry_ComputeEdgeNormals(ShadowAreaEntry *self, ShadowAreaSrc *src);


#ifdef __cplusplus
}
#endif

class clShadowManager;
extern "C" clShadowManager *g_shadowAreaMgr;

/* The singleton base of the original (RTTI name "teSingleton<clShadowManager>"). */
template <class T> struct teSingleton {
    teSingleton() { g_shadowAreaMgr = (T *)this; }
    virtual ~teSingleton();
};

/* clShadowManager: up to 0x40 convex shadow volumes of the course. */
class clShadowManager : public teSingleton<clShadowManager> {
public:
    ShadowAreaEntry entries[0x40];
    int count;

    clShadowManager(void *archive);
    virtual ~clShadowManager();
};
typedef clShadowManager ShadowAreaMgr;

/* PObj has no public layout header yet; only its next link is used here. */
struct HSD_PObj {
    void *class_info;
    HSD_PObj *next;
};

static inline HSD_PObj *DObjGetPObj(HSD_DObj *p) { return p ? p->pobj : 0; }
static inline HSD_DObj *DObjNext(HSD_DObj *p) { return p ? p->next : 0; }
static inline HSD_PObj *PObjNext(HSD_PObj *p) { return p ? p->next : 0; }

struct SAArchiveModel {
    char opaque[0x5c];
    SAArchiveModel(void *archive, int flags);
};
struct SAArchiveOwner {
    SAArchiveModel *object;
    SAArchiveOwner(SAArchiveModel *p) : object(p) {}
    ~SAArchiveOwner() throw() { Object_DtorWithGXSync(object, 1); }
};
extern "C" HSD_DObj *HSD_JObjGetDObj(HSD_JObj *);

#endif
