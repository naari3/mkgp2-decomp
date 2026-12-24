#ifndef GAME_PATHCURSOR_H
#define GAME_PATHCURSOR_H

#include "game/types/Vec3.h"

#include "game/types/PathCursor.h"


extern unsigned char Terrain_GetGroundHeightWithPenetration(Vec3 *pos, float *height,
                                                            int a, int b, float range);
extern float Vec3_Magnitude(Vec3 *v);
extern void Vec3_Normalize(Vec3 *src, Vec3 *dst);
extern float Vec3_Dot(Vec3 *a, Vec3 *b);

static inline int PathCursor_Wrap(PathCursor *path, int delta)
{
    int index = path->cursor + delta;

    if (delta >= 0) {
        while (index >= path->count) {
            index -= path->count;
        }
    } else {
        while (index < 0) {
            index += path->count;
        }
    }
    return index;
}

static inline float PathCursor_sqrtf(float x)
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

static inline float PathCursor_CursorDistance(PathCursor *path, float x, float y, float z)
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
    return PathCursor_sqrtf(dx * dx + dy * dy + dz * dz);
}

static inline float PathCursor_OffsetDistance(PathCursor *path, int step, float x, float y, float z)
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
    return PathCursor_sqrtf(dx * dx + dy * dy + dz * dz);
}

/* Data of this unit that other units use (tools/data_header.py, from the
 * users' own declarations). */
#ifdef __cplusplus
extern "C" {
#endif
extern struct clLineManager *g_courseData;
#ifdef __cplusplus
}
#endif

#endif
