/* ---- PathCursor.c ---- */
#include "game/PathCursor.h"

/*
 * Waypoint path cursor, 0x800461F0..0x80046680.
 *
 * Path layout: count, cursor index, waypoint array of 16-byte entries
 * (flag >= 0 marks a live entry, then x/y/z).
 */

int Path_CountWaypointsAndSnapGround(Waypoint *list)
{
    Waypoint *points = list;
    int count = 0;
    float zero = 0.0f;

    while (points->flag >= 0) {
        float height = points->y;
        Vec3 pos = Path_CountWaypointsAndSnapGround_rodata_802EAF00;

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

/* The unit's square root (the shape of MSL's inline sqrtf). An ordinary
 * function: MWCC generates it here, which is where the pool has its two
 * doubles (after Path_CountWaypointsAndSnapGround's literals, before the
 * -1.0f of the functions below); -inline auto expands it at its callers and
 * mwld drops the unreferenced copy. */
static float PathCursor_Sqrt(float x)
{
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

int PathManager_HasPathLoaded(PathCursor *path)
{
    return path->points != 0;
}

int PathIndex_AdvanceCircular(PathCursor *path, int delta)
{
    return PathCursor_Wrap(path, delta);
}

int Path_GetCurrentIndex(PathCursor *path)
{
    return path->cursor;
}

int Path_GetTotalCount(PathCursor *path)
{
    return path->count;
}

Waypoint *Path_GetWaypointPtr(PathCursor *path, int index)
{
    if (path->points == 0) {
        return 0;
    }
    if (index < 0) {
        return 0;
    }
    if (index >= path->count) {
        return 0;
    }
    return &path->points[index];
}

Waypoint *PathCursor_SetIndex(PathCursor *path, int index)
{
    if (path->points == 0) {
        return 0;
    }
    if (index < 0) {
        return 0;
    }
    if (index >= path->count) {
        return 0;
    }
    path->cursor = index;
    return &path->points[index];
}

Waypoint *Waypoint_Advance(PathCursor *path)
{
    path->cursor = (path->cursor + 1) % path->count;
    return &path->points[path->cursor];
}

static inline float PathCursor_ProjectAlongSegment(PathCursor *path, int step, float x, float z)
{
    Vec3 dir;
    Vec3 to;
    float dist;
    float dot;
    int a;
    int b;

    if (path->points == 0) {
        return (-1.0f);
    }
    a = PathCursor_Wrap(path, step);
    b = PathCursor_Wrap(path, step - 1);
    dir.x = path->points[b].x - path->points[a].x;
    dir.y = 0.0f;
    dir.z = path->points[b].z - path->points[a].z;
    to.x = x - path->points[a].x;
    to.y = 0.0f;
    to.z = z - path->points[a].z;
    dist = Vec3_Magnitude(&to);
    Vec3_Normalize(&dir, &dir);
    Vec3_Normalize(&to, &to);
    dot = Vec3_Dot(&to, &dir);
    if (dot < 0.0f) {
        return (-1.0f);
    }
    return dist * dot;
}

int Waypoint_FindBestAhead(PathCursor *path, int start, int from, int to, float x, float y, float z, float *outDist)
{
    int best;
    int saved;
    int step;
    float dist;

    if (path->points == 0) {
        return -1;
    }
    if (start < 0) {
        return -1;
    }
    if (start >= path->count) {
        return -1;
    }
    if (from >= to) {
        return -1;
    }
    saved = path->cursor;
    step = from;
    dist = (-1.0f);
    best = -1;
    path->cursor = start;
    for (; step <= to; step++) {
        dist = PathCursor_ProjectAlongSegment(path, step, x, z);
        if (dist >= 0.0f) {
            best = PathCursor_Wrap(path, step);
            break;
        }
    }
    if (saved != -1) {
        path->cursor = saved;
    }
    if (outDist != 0) {
        *outDist = dist;
    }
    return best;
}

/* Waypoint_FindNearest @ 0x80046680 (0x1D8).
 * Keep squared distance in the dx web so the sqrt input and return share
 * the target FPR, while the first two squared terms use a scratch register.
 * Private copies leave the already-matched PathCursor family unchanged.
 */

static inline float Nearest_CursorDistance(PathCursor *path, float x, float y, float z)
{
    Waypoint *p;
    float dx;
    float dy;
    float dz;

    if (path->points == 0) {
        return (-1.0f);
    }
    p = &path->points[path->cursor];
    dx = p->x - x;
    dy = p->y - y;
    dz = p->z - z;
    dx = dx * dx + dy * dy + dz * dz;
    return PathCursor_Sqrt(dx);
}

static inline float Nearest_OffsetDistance(PathCursor *path, int step, float x, float y, float z)
{
    Waypoint *p;
    float dx;
    float dy;
    float dz;

    if (path->points == 0) {
        return (-1.0f);
    }
    p = &path->points[PathCursor_Wrap(path, step)];
    dx = p->x - x;
    dy = p->y - y;
    dz = p->z - z;
    dx = dx * dx + dy * dy + dz * dz;
    return PathCursor_Sqrt(dx);
}

int Waypoint_FindNearest(PathCursor *path, float *outDist, float x, float y, float z,
                         float maxDist)
{
    int i;
    int saved;
    int best;
    float bestDist;
    float dist;

    if (path->points == 0) {
        return -1;
    }
    saved = path->cursor;
    bestDist = maxDist;
    best = -1;
    path->cursor = 0;
    for (i = 0; path->points[i].flag >= 0; i++) {
        dist = Nearest_CursorDistance(path, x, y, z);
        if (dist < maxDist && dist < bestDist) {
            best = i;
            bestDist = dist;
        }
        path->cursor++;
    }
    path->cursor = saved;
    if (outDist != 0) {
        *outDist = Nearest_OffsetDistance(path, 4, x, y, z);
    }
    return best;
}

/* ---- PathCursor_ResetToPath.c ---- */
#pragma push
#pragma use_lmw_stmw off
/* Reset a path cursor onto the path with the given key. */
#include "game/types/PathCursor.h"

extern void *g_courseData;
extern int CourseData_ResolveByKey(void *courseData, Waypoint *points);

void PathCursor_ResetToPath(PathCursor *self, Waypoint *points)
{
    self->count = 0;
    self->cursor = -1;
    self->points = points;
    if (points != 0) {
        self->count = CourseData_ResolveByKey(g_courseData == 0 ? 0 : g_courseData, points);
    }
}
#pragma pop

/* ---- PathCursor_Free.c ---- */
#pragma push
#pragma use_lmw_stmw off
extern void MemoryManager_TimedFree(void *p);

#pragma exceptions on
void *PathCursor_Free(void *p, short should_delete) {
    if ((p != 0) && (0 < should_delete)) {
        MemoryManager_TimedFree(p);
    }
    return p;
}
#pragma pop

/* ---- PathCursor_InitFromPath.c ---- */
#pragma push
#pragma use_lmw_stmw off
/* Initialise a path cursor onto the path with the given key. */
#include "game/types/PathCursor.h"

extern void *g_courseData;
extern int CourseData_ResolveByKey(void *courseData, Waypoint *points);

PathCursor *PathCursor_InitFromPath(PathCursor *self, Waypoint *points)
{
    self->count = 0;
    self->cursor = -1;
    self->points = points;
    if (points != 0) {
        self->count = CourseData_ResolveByKey(g_courseData == 0 ? 0 : g_courseData, points);
    }
    self->progress = 0;
    return self;
}
#pragma pop
