#ifndef GAME_TYPES_CLSHADOWMANAGER_H
#define GAME_TYPES_CLSHADOWMANAGER_H

/* The shadow volumes of a course (game/clShadowManager.cpp): up to 0x40
 * convex boxes of six faces each, read from an archive. */
extern "C++" { /* includers may wrap this header in extern "C" */
#include "game/types/DListQuad.h"
#include "game/types/teSingleton.h"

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

/* The six faces of a volume as they come from the archive. */
struct ShadowAreaFaces {
    DListQuad quads[6];
};

struct ShadowAreaEntry {
    unsigned char valid;
    ShadowAreaFaces faces;
    ShadowAreaEdge edges[6];
    ShadowAreaEntry();
    unsigned char Contains(const Vec3f &p) const;
    int ComputeEdgeNormals(ShadowAreaFaces *src);
};

class clShadowManager : public teSingleton<clShadowManager> {
public:
    ShadowAreaEntry entries[0x40];
    int count;

    clShadowManager(const char *archive);
    virtual ~clShadowManager();
    int BuildFromArchive(const char *archive);
    /* Is the point inside one of the volumes? */
    unsigned char QueryPoint(float x, float y, float z) const;
};
} /* extern "C++" */

#endif /* GAME_TYPES_CLSHADOWMANAGER_H */
