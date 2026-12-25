/* clItemboxCheck (name from its debug output): the item box positions of a
 * course reduced to at most 20 distinct XZ points, and the singleton that
 * holds it. */

#include "game/types/Vec.h"
#include "game/mapeffect/clItemboxCheck.h"

extern "C" {
/* SDK, C library and runtime prototypes: this unit cannot include the dolphin
 * or MSL headers (they clash with the game's Vec/Mtx types or are not on its
 * include path), and no shared game header declares these. */
extern float PSVECSquareMag(const Vec *);
#include "game/Debug.h"
#include "game/MemoryManager_Alloc.h"
}

inline clItemboxCheck::~clItemboxCheck() {
    if (pts) {
        MemoryManager_Free(pts);
    }
    count = 0;
    pts = 0;
}

clItemboxCheck *g_itemboxCheck;

/* The position is read inside the loop: through a pointer to const the
 * compiler moves the two reads and the two constants in front of it. */
int clItemboxCheck::FindWithinRadiusXZ(const Vec *pos) {
    clItemboxCheck *l = this;
    int i;
    Vec d;
    if (l->count == 0) return -1;
    for (i = 0; i < l->count; i++) {
        d.x = pos->x - l->pts[i].x;
        d.y = 0.0f;
        d.z = pos->z - l->pts[i].z;
        if (PSVECSquareMag(&d) < 250000.0f) return i;
    }
    return -1;
}

clItemboxCheck::clItemboxCheck(const ItemBoxSpawnEntry *spawn) {
    clItemboxCheck *l = this;
    Vec points[20];
    Vec delta;
    int j, n;
    const ItemBoxSpawnEntry *cur;
    l->count = 0;
    l->pts = 0;
    if (!spawn) return;
    cur = spawn;
    n = 0;
    while (!IsSpawnTableTerminator(cur)) {
        for (j = 0; j < n; ++j) {
            float dx = points[j].x-cur->x;
            float dz = points[j].z-cur->z;
            delta.y = 0.0f;
            delta.x = dx;
            delta.z = dz;
            if (PSVECSquareMag(&delta) < 250000.0f) break;
        }
        if (j >= n) {
            points[n].x = cur->x;
            points[n].y = 0.0f;
            points[n].z = cur->z;
            if (++n >= 20) break;
        }
        ++cur;
    }
    if (n <= 0) return;
    DebugPrintf(" ****** clItemboxCheck : area %d\n", n);
    l->count = n;
    l->pts = (Vec *)AllocArray(l->count * sizeof(Vec));
    if (!l->pts) {
        l->count = 0;
        l->pts = 0;
        return;
    }
    for (j = 0; j < l->count; ++j) {
        l->pts[j] = points[j];
    }
    int k;
    for (k = 0; k < l->count; ++k) DebugPrintf(" ****** clItemboxCheck : %f %f %f \n", l->pts[k].x, l->pts[k].y, l->pts[k].z);
    return;
}

extern "C" clItemboxCheck *clItemboxCheck_Get(void) {
    return g_itemboxCheck;
}

extern "C" void clItemboxCheck_Destroy(void) {
    if (g_itemboxCheck) {
        delete g_itemboxCheck;
        g_itemboxCheck = 0;
    }
}

extern "C" void clItemboxCheck_Create(const void *table) {
    if (g_itemboxCheck == 0) {
        g_itemboxCheck = new clItemboxCheck(static_cast<const ItemBoxSpawnEntry *>(table));
    }
}
