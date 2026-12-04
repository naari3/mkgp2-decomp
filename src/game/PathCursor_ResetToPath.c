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
