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
