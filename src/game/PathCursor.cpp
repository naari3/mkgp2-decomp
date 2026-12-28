/* PathCursor, 0x800461F0..0x80046960: a cursor over a course path's waypoint
 * list (types/PathCursor.h). */
#include "game/types/clLineManager.h"
#include "game/PathCursor.h"
#include "game/types/teSingleton.h"
#include "game/clLineManager.h"
#include "game/types/operator_new.h"
#include "game/types/PathCursor.h"
static float PathCursor_Sqrt(float x);

/* Start the cursor on the path with the given key. */
PathCursor::PathCursor(Waypoint *path) {
    ResetToPath(path);
    progress = 0;
}

PathCursor::~PathCursor() {}

/* Reset the cursor onto the path with the given key. */
void PathCursor::ResetToPath(Waypoint *path) {
    count = 0;
    cursor = -1;
    points = path;
    if (path != 0) {
        count = teSingleton<clLineManager>::GetInstance()->ResolveByKey(path);
    }
}

/* Keep squared distance in the dx web so the sqrt input and return share
 * the target FPR, while the first two squared terms use a scratch register.
 */
static float WaypointDistance(const Waypoint *p, float x, float y, float z) {
    float dx;
    float dy;
    float dz;

    dx = p->x - x;
    dy = p->y - y;
    dz = p->z - z;
    dx = dx * dx + dy * dy + dz * dz;
    return PathCursor_Sqrt(dx);
}

static inline float Nearest_CursorDistance(PathCursor *path, float x, float y, float z) {
    Waypoint *p;

    if (path->points == 0) {
        return -1.0f;
    }
    p = &path->points[path->cursor];
    return WaypointDistance(p, x, y, z);
}

static inline float Nearest_OffsetDistance(PathCursor *path, int step, float x, float y, float z) {
    Waypoint *p;

    if (path->points == 0) {
        return -1.0f;
    }
    p = &path->points[PathCursor_Wrap(path, step)];
    return WaypointDistance(p, x, y, z);
}

/* The waypoint nearest (x, y, z) closer than maxDist, or -1. outDist gets
 * the distance to the waypoint four ahead of the cursor, which this search
 * leaves where it was. */
int PathCursor::FindNearest(float *outDist, float x, float y, float z, float maxDist) {
    int i;
    int saved;
    int best;
    float bestDist;
    float dist;

    if (this->points == 0) {
        return -1;
    }
    saved = this->cursor;
    bestDist = maxDist;
    best = -1;
    this->cursor = 0;
    for (i = 0; this->points[i].flag >= 0; i++) {
        dist = Nearest_CursorDistance(this, x, y, z);
        if (dist < maxDist && dist < bestDist) {
            best = i;
            bestDist = dist;
        }
        this->cursor++;
    }
    this->cursor = saved;
    if (outDist != 0) {
        *outDist = Nearest_OffsetDistance(this, 4, x, y, z);
    }
    return best;
}

static inline float PathCursor_ProjectAlongSegment(PathCursor *path, int step, float x, float z) {
    Vec dir;
    Vec to;
    float dist;
    float dot;
    int point;
    int prev;

    if (path->points == 0) {
        return -1.0f;
    }
    point = PathCursor_Wrap(path, step);
    prev = PathCursor_Wrap(path, step - 1);
    dir.x = path->points[prev].x - path->points[point].x;
    dir.y = 0.0f;
    dir.z = path->points[prev].z - path->points[point].z;
    to.x = x - path->points[point].x;
    to.y = 0.0f;
    to.z = z - path->points[point].z;
    dist = PSVECMag(&to);
    PSVECNormalize(&dir, &dir);
    PSVECNormalize(&to, &to);
    dot = PSVECDotProduct(&to, &dir);
    if (dot < 0.0f) {
        return -1.0f;
    }
    return dist * dot;
}

/* The first waypoint, `from` to `to` steps past `start`, that the point
 * (x, z) has not passed yet, judged along the segment from the waypoint
 * before it; outDist gets how far short of that waypoint the point is.
 * -1 if none. */
int PathCursor::FindBestAhead(int start, int from, int to, float x, float y, float z, float *outDist) {
    int best;
    int saved;
    int step;
    float dist;

    if (this->points == 0) {
        return -1;
    }
    if (start < 0) {
        return -1;
    }
    if (start >= this->count) {
        return -1;
    }
    if (from >= to) {
        return -1;
    }
    saved = this->cursor;
    step = from;
    dist = -1.0f;
    best = -1;
    this->cursor = start;
    for (; step <= to; step++) {
        dist = PathCursor_ProjectAlongSegment(this, step, x, z);
        if (dist >= 0.0f) {
            best = PathCursor_Wrap(this, step);
            break;
        }
    }
    if (saved != -1) {
        this->cursor = saved;
    }
    if (outDist != 0) {
        *outDist = dist;
    }
    return best;
}

Waypoint *PathCursor::Advance() {
    cursor = (cursor + 1) % count;
    return &points[cursor];
}

Waypoint *PathCursor::SetIndex(int index) {
    if (points == 0) {
        return 0;
    }
    if (index < 0) {
        return 0;
    }
    if (index >= count) {
        return 0;
    }
    cursor = index;
    return &points[index];
}

Waypoint *PathCursor::GetWaypointPtr(int index) {
    if (points == 0) {
        return 0;
    }
    if (index < 0) {
        return 0;
    }
    if (index >= count) {
        return 0;
    }
    return &points[index];
}

int PathCursor::GetTotalCount() {
    return count;
}

int PathCursor::GetCurrentIndex() {
    return cursor;
}

int PathCursor::AdvanceIndex(int delta) {
    return PathCursor_Wrap(this, delta);
}

int PathCursor::HasPathLoaded() {
    return points != 0;
}

/* The unit's square root (the shape of MSL's inline sqrtf). An ordinary
 * function: MWCC generates it here, which is where the pool has its two
 * doubles (after Path_CountWaypointsAndSnapGround's literals, before the
 * -1.0f of the functions above); -inline auto expands it at its callers and
 * mwld drops the unreferenced copy. */
static float PathCursor_Sqrt(float x) {
    volatile float y;

    if (x > 0.0f) {
        double guess = __frsqrte(x);
        guess = 0.5 * guess * (3.0 - x * (guess * guess));
        guess = 0.5 * guess * (3.0 - x * (guess * guess));
        guess = 0.5 * guess * (3.0 - x * (guess * guess));
        y = (float)(x * guess);
        return y;
    }
    return x;
}

/*
 * Waypoint path cursor, 0x800461F0..0x80046680.
 *
 * Path layout: count, cursor index, waypoint array of 16-byte entries
 * (flag >= 0 marks a live entry, then x/y/z).
 */
int Path_CountWaypointsAndSnapGround(Waypoint *list) {
    Waypoint *points = list;
    int count = 0;
    float zero = 0.0f;

    while (points->flag >= 0) {
        float height = points->y;
        Vec pos = { 0.0f, 0.0f, 0.0f };

        pos.x = points->x;
        pos.y = points->y;
        pos.z = points->z;
        if (Terrain_GetGroundHeightWithPenetration(&pos, &height, 0, 0, 5.0f) == 1) {
            points->y = height;
            zero = 0.0f;
        } else {
            points->y = zero;
        }
        count++;
        points++;
    }
    return count;
}
