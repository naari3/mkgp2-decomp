#include "game/types/c_region.h"
C_REGION_BEGIN
/* Warp zones, oriented bounds, and automatic driving after entry. */

extern void DebugPrintf(const char *fmt, ...);
extern void MemoryManager_TimedFree(void *);
extern double cos(double);
extern double sin(double);

extern const float lbl_806D4E1C;
extern char lbl_80328468[];
extern char lbl_80328474[];
extern char lbl_80328480[];

#include "game/MathInline.h"

/* Course-side warp node: four ground corners plus entry/exit points. */
typedef struct WarpNode {
    Vec3f corner[4]; /* 0x00 */
    Vec3f exitPos;   /* 0x30 */
    Vec3f exitAim;   /* 0x3C */
    float speed;     /* 0x48 */
} WarpNode;

typedef struct WarpAutoRun {
    int state;           /* 0x00 */
    int zone;            /* 0x04 */
    float timer;         /* 0x08 */
    float yaw;           /* 0x0C */
    float yawTarget;     /* 0x10 */
    Vec3f vel;           /* 0x14 */
    unsigned char mgrId; /* 0x20 */
} WarpAutoRun;

C_REGION_END
#pragma cplusplus on
struct WarpEdgeVec {
    float x, y, z;
    WarpEdgeVec();
    ~WarpEdgeVec();
};

struct WarpZone {
    WarpNode *node;      /* 0x00 */
    WarpEdgeVec edge[4]; /* 0x04 */
    Vec3f normal;        /* 0x34 */
    Vec3f dir;           /* 0x40 */
    int pad4C;           /* 0x4C */
    WarpZone(WarpNode *n);
    ~WarpZone();
};

struct WarpZoneList {
    int pad_0;
    int count;
    WarpZone *zones;
    const WarpZone &operator[](unsigned int index) const { return zones[index]; }
    ~WarpZoneList();
};

struct WarpZoneListBase : WarpZoneList {
    ~WarpZoneListBase() {}
};

struct WarpZoneSet : WarpZoneListBase {
    ~WarpZoneSet();
};

struct WarpDashMgr {
    WarpZoneSet zones;       /* 0x00 */
    WarpZoneSet obbs;        /* 0x0C */
    unsigned char enabled;   /* 0x18 */
    WarpDashMgr(int cup, unsigned char course, unsigned char reverse, unsigned char id);
    ~WarpDashMgr();
};

typedef struct WarpDashMgr WarpDashMgr;
extern "C" WarpDashMgr *g_warpDashMgrs[2];

extern "C" {
static inline void WarpZone_GetOBBSpeed(WarpDashMgr *mgr, int zone, float *speed) {
    if (mgr->enabled) {
        if (zone == -1) {
            DebugPrintf(lbl_80328468);
        } else {
            *speed = mgr->obbs[zone].node->speed;
        }
    }
}

}
#pragma cplusplus off
C_REGION_BEGIN
static inline float WarpAutoRun_sinf(float x) {
    return sin(x);
}

static inline float WarpAutoRun_cosf(float x) {
    return cos(x);
}

/* --- forward decls --- */
int WarpZone_FindContainingOBB(WarpDashMgr *mgr, float x, float y, float z);
void WarpZone_CalcExitPosition(WarpDashMgr *mgr, int zone, float x, float y, float z, float *ox, float *oy, float *oz, float *speed);
int WarpZone_FindContaining(WarpDashMgr *mgr, float x, float y, float z);
void WarpDashMgr_Cleanup(void);
WarpDashMgr *WarpDashMgr_GetInstance(unsigned char id);
WarpDashMgr *WarpDashMgr_GetOrCreate(int cup, unsigned char course, unsigned char reverse, unsigned char id);
void *Free_IfOwnedShort(void *p, short flag);
void WarpAutoRun_Init(WarpAutoRun *self, unsigned char mgrId);
int DashZone_ProcessAutoRun(WarpAutoRun *self, float x, float y, float z, float yaw);
int WarpAutoRun_GetParam(WarpAutoRun *self, float *vx, float *vy, float *vz, float *yaw);
void WarpAutoRun_OnEnter(WarpAutoRun *self, float f1, float f2, float f3, float f4, float vx, float vy, float vz);
unsigned char WarpZone_CheckEntry(WarpAutoRun *self, float x, float y, float z);
int Field4NotMinusOne(WarpAutoRun *self);

C_REGION_END
#pragma cplusplus on
struct WarpVec {
    float x, y, z;
    WarpVec(float ax, float ay, float az) { x = ax; y = ay; z = az; }
    ~WarpVec() {}
};

static inline float WarpVec_Dot(const WarpVec &a, const Vec3f &b) {
    float x = a.x * b.x;
    float y = a.y * b.y;
    float z = a.z * b.z;
    return z + (x + y);
}

static inline float WarpZone_PlaneDistance(const WarpZone &zone, float x, float y, float z) {
    WarpVec p(x, y, z);
    p.x -= zone.node->corner[0].x;
    p.y -= zone.node->corner[0].y;
    p.z -= zone.node->corner[0].z;
    return WarpVec_Dot(p, zone.normal);
}

static inline bool WarpZone_Contains(const WarpZone &zone, const WarpVec &p) {
    float dx = p.x - zone.node->corner[1].x;
    float dz = p.z - zone.node->corner[1].z;
    if (-dz * zone.edge[0].x + dx * zone.edge[0].z > 0.0f) {
        return false;
    }
    if (-dz * zone.edge[1].x + dx * zone.edge[1].z > 0.0f) {
        return false;
    }
    dx = p.x - zone.node->corner[3].x;
    dz = p.z - zone.node->corner[3].z;
    if (-dz * zone.edge[2].x + dx * zone.edge[2].z > 0.0f) {
        return false;
    }
    if (-dz * zone.edge[3].x + dx * zone.edge[3].z > 0.0f) {
        return false;
    }
    return true;
}

#include "game/WarpDtors.h"

extern "C" int WarpZone_FindContainingOBB(WarpDashMgr *mgr, float x, float y, float z) {
    if (!mgr->enabled) {
        return -1;
    }
    if (mgr->obbs.count <= 0) {
        return -1;
    }
    WarpVec p(x, y, z);
    for (int i = 0; i < mgr->obbs.count; i++) {
        if (WarpZone_Contains(mgr->obbs[i], p) == true) {
            return i;
        }
    }
    return -1;
}

#pragma cplusplus off

#pragma cplusplus on
extern "C" void WarpZone_CalcExitPosition(WarpDashMgr *mgr, int zone, float x, float y, float z, float *ox, float *oy, float *oz, float *speed) {
    if (mgr->enabled) {
        if (zone == -1) {
            DebugPrintf(lbl_80328474);
        } else {
            const WarpZone *wz = &mgr->zones[zone];
            float t = WarpZone_PlaneDistance(*wz, x, y, z);
            WarpVec d(wz->dir.x, wz->dir.y, wz->dir.z);
            d.x *= t;
            d.y *= t;
            d.z *= t;
            *ox = d.x + wz->node->exitPos.x;
            *oy = d.y + wz->node->exitPos.y;
            *oz = d.z + wz->node->exitPos.z;
            *speed = wz->node->speed;
        }
    }
}
#pragma cplusplus off

#pragma cplusplus on
extern "C" int WarpZone_FindContaining(WarpDashMgr *mgr, float x, float y, float z) {
    if (!mgr->enabled) {
        return -1;
    }
    if (mgr->zones.count <= 0) {
        return -1;
    }
    WarpVec p(x, y, z);
    for (int i = 0; i < mgr->zones.count; i++) {
        if (WarpZone_Contains(mgr->zones[i], p) == true) {
            return i;
        }
    }
    return -1;
}
#pragma cplusplus off

#pragma cplusplus on
inline WarpDashMgr::~WarpDashMgr() {}

extern "C" void WarpDashMgr_Cleanup(void) {
    for (int i = 0; i < 2; i++) {
        delete g_warpDashMgrs[i];
        g_warpDashMgrs[i] = 0;
    }
}
#pragma cplusplus off
C_REGION_BEGIN

WarpDashMgr *WarpDashMgr_GetInstance(unsigned char id) {
    return g_warpDashMgrs[id != 0];
}

C_REGION_END
#pragma cplusplus on
#pragma use_lmw_stmw on
extern "C" WarpDashMgr *WarpDashMgr_GetOrCreate(int cup, unsigned char course, unsigned char reverse, unsigned char id) {
    if (g_warpDashMgrs[id != 0] == 0) {
        g_warpDashMgrs[id != 0] = new WarpDashMgr(cup, course, reverse, id);
    }
    return g_warpDashMgrs[id != 0];
}
#pragma use_lmw_stmw reset
#pragma cplusplus off
C_REGION_BEGIN

void *Free_IfOwnedShort(void *p, short flag) {
    if (p != 0 && flag > 0) {
        MemoryManager_TimedFree(p);
    }
    return p;
}

/* fakematch (scheduling 601): the target keeps the zero-float load between
 * the two r0 constants, which only the 601 scheduling model reproduces.
 * Natural code: the same body without the pragma. */
#pragma push
#pragma scheduling 601
void WarpAutoRun_Init(WarpAutoRun *self, unsigned char mgrId) {
    self->state = 0;
    self->zone = -1;
    self->timer = 0.0f;
    self->mgrId = mgrId;
    self->vel.x = 0.0f;
    self->vel.y = 0.0f;
    self->vel.z = 0.0f;
}
#pragma pop

int DashZone_ProcessAutoRun(WarpAutoRun *self, float x, float y, float z, float yaw) {
    WarpDashMgr *mgr;
    float angle;
    float diff;
    float step;
    mgr = WarpDashMgr_GetInstance(self->mgrId);
    if (mgr == 0 || self->timer <= 0.0f || self->zone == -1) {
        self->vel.x = 0.0f;
        self->vel.y = 0.0f;
        self->vel.z = 0.0f;
        if (self->state == 1) {
            self->state = 2;
        } else {
            self->state = 0;
        }
        return self->state;
    }
    self->timer -= 0.016666668f;
    WarpZone_GetOBBSpeed(mgr, self->zone, &self->yaw);
    self->yawTarget = self->yaw;
    angle = yaw;
    if (angle > 0.0f) {
        while (angle >= 360.0f) {
            angle -= 360.0f;
        }
    } else if (angle < 0.0f) {
        while (angle < 0.0f) {
            angle += 360.0f;
        }
    }
    diff = self->yaw - angle;
    if (diff > 180.0f) {
        diff -= 360.0f;
    } else if (diff < -180.0f) {
        diff += 360.0f;
    }
    if (diff > 0.0f) {
        step = (float)__fabs(diff) * 0.05f;
        angle += step;
        if (self->yaw < angle) {
            angle = self->yaw;
        }
    } else {
        step = (float)__fabs(diff) * 0.05f;
        angle -= step;
        if (self->yaw > angle) {
            angle = self->yaw;
        }
    }
    self->yaw = angle;
    return 1;
}

#pragma use_lmw_stmw on
int WarpAutoRun_GetParam(WarpAutoRun *self, float *vx, float *vy, float *vz, float *yaw) {
    WarpDashMgr *mgr;
    int zone;
    float len;
    float scale;

    zone = self->zone;
    if (zone == -1) {
        return 0;
    }
    mgr = WarpDashMgr_GetInstance(self->mgrId);
    if (mgr != 0) {
        self->vel.x += WarpAutoRun_sinf(0.017453292519943295 * self->yawTarget);
        self->vel.z += WarpAutoRun_cosf(0.017453292519943295 * self->yawTarget);
    } else {
        DebugPrintf(lbl_80328480, zone);
        return 0;
    }
    len = MathInline_sqrtf(self->vel.x * self->vel.x + self->vel.y * self->vel.y + self->vel.z * self->vel.z);
    if (len > 100.0f) {
        scale = 100.0f / len;
        self->vel.x *= scale;
        self->vel.y *= scale;
        self->vel.z *= scale;
    }
    *vx = self->vel.x;
    *vy = self->vel.y;
    *vz = self->vel.z;
    *yaw = self->yaw;
    return 1;
}
#pragma use_lmw_stmw reset

void WarpAutoRun_OnEnter(WarpAutoRun *self, float f1, float f2, float f3, float f4, float vx, float vy, float vz) {
    self->timer = lbl_806D4E1C;
    self->vel.x = vx;
    self->vel.y = vy;
    self->vel.z = vz;
    self->state = 1;
}

C_REGION_END
#pragma cplusplus on
/* The manager must be a local of an inline function that is loaded straight
 * from the table (not through WarpDashMgr_GetInstance or an inline parameter)
 * and declared before `i`: that numbers it between the loop counter and the
 * zone pointer (r5 / r6 / r7). The search loop of WarpZone_FindContainingOBB is
 * written out here for the same reason. regalloc_patterns 50. */
static inline unsigned char WarpAutoRun_FindZone(WarpAutoRun *self, float x, float y, float z) {
    WarpDashMgr *mgr;
    int i;
    int zone;
    mgr = g_warpDashMgrs[self->mgrId != 0];
    if (mgr == 0) {
        return 0;
    }
    if (!mgr->enabled) {
        zone = -1;
    } else if (mgr->obbs.count <= 0) {
        zone = -1;
    } else {
        WarpVec p(x, y, z);
        for (i = 0; i < mgr->obbs.count; i++) {
            if (WarpZone_Contains(mgr->obbs[i], p) == true) {
                zone = i;
                goto done;
            }
        }
        zone = -1;
    }
done:
    self->zone = zone;
    return zone != -1;
}

extern "C" unsigned char WarpZone_CheckEntry(WarpAutoRun *self, float x, float y, float z) {
    return WarpAutoRun_FindZone(self, x, y, z);
}
#pragma cplusplus off
C_REGION_BEGIN

int Field4NotMinusOne(WarpAutoRun *self) {
    return self->zone != -1;
}

C_REGION_END
#pragma cplusplus on
static inline void WarpZone_SetVec(Vec3f *v, float x, float y, float z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void WarpZone_Normalize(Vec3f *v) {
    float len = MathInline_sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
    if (len <= 0.0f) {
        v->z = 0.0f;
        v->y = 0.0f;
        v->x = 0.0f;
    } else {
        float inv = 1.0f / len;
        v->x *= inv;
        v->y *= inv;
        v->z *= inv;
    }
}

WarpZone::WarpZone(WarpNode *n) : node(n) {
    int i;
    for (i = 0; i < 4; i++) {
        int j = (i + 1) % 4;
        edge[i].x = node->corner[j].x - node->corner[i].x;
        edge[i].y = node->corner[j].y - node->corner[i].y;
        edge[i].z = node->corner[j].z - node->corner[i].z;
    }
    WarpZone_SetVec(&normal, edge[0].x, edge[0].y, edge[0].z);
    WarpZone_Normalize(&normal);
    dir.x = node->exitAim.x - node->exitPos.x;
    dir.y = node->exitAim.y - node->exitPos.y;
    dir.z = node->exitAim.z - node->exitPos.z;
    WarpZone_Normalize(&dir);
}
