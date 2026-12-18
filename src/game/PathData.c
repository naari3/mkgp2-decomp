/*
 * The course path data singleton @ 0x801DC510..0x801DC630: the empty path
 * debug draw, the path lookup for the current round, and the release and
 * lazy getter of the singleton (an Alloc(1) handle) that the lookup takes
 * as its owner.
 */
extern int g_cupId;
extern int g_longRoundFlag;
extern int g_reverseRoundFlag;
extern void *g_courseData;
/* The path given for a round outside the course table: one point. */
int kDummyOnePointPath[8] = {
    1, 0, 0, 0, -1, 0, 0, 0
};
void *g_pathFollowerGlobalAlloc;
extern void *CourseData_GetPath(void *courseData, int variant, int reverse);
extern void *Alloc(int size);
extern void MemoryManager_TimedFree(void *p);

/* AISystem_RenderAll calls this after AI_Render for each kart, with the
 * path follower global and 0. Empty in this build (a path debug draw). */
void PathFollower_Render(void) {
}

static inline void *GetCourseData(void) {
    void *cd = g_courseData;
    if (cd == 0) {
        cd = 0;
    }
    return cd;
}

void *PathData_GetByContext(void *self, int variant) {
    int cup = g_cupId;
    int longRound = g_longRoundFlag;
    int reverse = g_reverseRoundFlag;

    if (cup < 1 || cup >= 9) {
        return kDummyOnePointPath;
    }
    if (longRound < 0 || longRound >= 2) {
        return kDummyOnePointPath;
    }
    if (reverse < 0 || reverse >= 2) {
        return kDummyOnePointPath;
    }
    if (variant < 0) {
        variant = 0;
    } else if (variant >= 6) {
        variant = 5;
    }
    return CourseData_GetPath(GetCourseData(), variant, reverse);
}

void PathFollower_ReleaseGlobalAlloc(void) {
    void *p = g_pathFollowerGlobalAlloc;
    if (p != 0) {
        if (p != 0) {
            MemoryManager_TimedFree(p);
        }
    }
    g_pathFollowerGlobalAlloc = 0;
}

void *PathFollower_EnsureGlobalAlloc(void) {
    if (g_pathFollowerGlobalAlloc == 0) {
        g_pathFollowerGlobalAlloc = Alloc(1);
    }
    return g_pathFollowerGlobalAlloc;
}
