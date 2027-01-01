#ifndef GAME_TYPES_CLSHADOWMANAGER_H
#define GAME_TYPES_CLSHADOWMANAGER_H

#include "game/types/teSingleton.h"
#include "game/types/Vec3c.h"

/* The shadow volumes of a course (game/clShadowManager.cpp): up to 0x40
 * convex boxes of six faces each, read from an archive. */
extern "C++" { /* includers may wrap this header in extern "C" */
#include "game/types/DListQuad.h"

/* Vec3c's empty constructor and destructor make the implicit ones of
 * ShadowAreaEdge real functions (0x800AB130 and 0x800AA9E4). */
struct ShadowAreaEdge {
    Vec3c point;
    Vec3c normal;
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
    unsigned char Contains(const Vec3c &pos) const;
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
