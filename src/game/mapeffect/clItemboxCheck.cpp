/* clItemboxCheck (name from its debug output), 0x8016C850..0x8016CC04: the
 * item box positions of a course reduced to at most 20 distinct XZ points,
 * and the singleton that holds it. */

#include "game/types/Vec.h"
#include "game/mapeffect/clItemboxCheck.h"

extern "C" {
#include "game/types/mtx_fns.h"
#include "game/Debug.h"
#include "game/types/operator_new.h"
}

inline clItemboxCheck::~clItemboxCheck() {
    if (pts) {
        delete[] pts;
    }
    count = 0;
    pts = 0;
}

clItemboxCheck *g_itemboxCheck;

/* The position is read inside the loop: through a pointer to const the
 * compiler moves the two reads and the two constants in front of it. */
int clItemboxCheck::FindWithinRadiusXZ(const Vec *pos) {
    int i;
    Vec d;
    if (count == 0) {
        return -1;
    }
    for (i = 0; i < count; i++) {
        d.x = pos->x - pts[i].x;
        d.y = 0.0f;
        d.z = pos->z - pts[i].z;
        if (PSVECSquareMag(&d) < 250000.0f) {
            return i;
        }
    }
    return -1;
}

/* Keeps each item box position of the spawn list that is not within 500
 * units (on X and Z) of one already kept, up to 20, with y set to 0. */
clItemboxCheck::clItemboxCheck(const SpawnRow *spawn) {
    Vec points[20];
    Vec delta;
    int j, n;
    const SpawnRow *cur;
    count = 0;
    pts = 0;
    if (!spawn) {
        return;
    }
    cur = spawn;
    n = 0;
    while (!cur->IsEnd()) {
        for (j = 0; j < n; ++j) {
            float dx = points[j].x - cur->x;
            float dz = points[j].z - cur->z;
            delta.y = 0.0f;
            delta.x = dx;
            delta.z = dz;
            if (PSVECSquareMag(&delta) < 250000.0f) {
                break;
            }
        }
        if (j >= n) {
            points[n].x = cur->x;
            points[n].y = 0.0f;
            points[n].z = cur->z;
            if (++n >= 20) {
                break;
            }
        }
        ++cur;
    }
    if (n <= 0) {
        return;
    }
    DebugPrintf(" ****** clItemboxCheck : area %d\n", n);
    count = n;
    pts = new Vec[count];
    if (!pts) {
        count = 0;
        pts = 0;
        return;
    }
    for (j = 0; j < count; ++j) {
        pts[j] = points[j];
    }
    int k;
    for (k = 0; k < count; ++k) {
        DebugPrintf(" ****** clItemboxCheck : %f %f %f \n", pts[k].x, pts[k].y, pts[k].z);
    }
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

extern "C" void clItemboxCheck_Create(const SpawnRow *table) {
    if (g_itemboxCheck == 0) {
        g_itemboxCheck = new clItemboxCheck(table);
    }
}
