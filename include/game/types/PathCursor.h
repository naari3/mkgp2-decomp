#ifndef GAME_TYPES_PATHCURSOR_H
#define GAME_TYPES_PATHCURSOR_H

/* One course path waypoint; a list ends at the first negative flag. */
typedef struct Waypoint {
    int flag;
    float x, y, z;
} Waypoint;

/* Cursor over a course path's waypoint list (PathCursor_InitFromPath /
 * PathCursor_ResetToPath set it up). The path manager embeds one at 0. */
typedef struct PathCursor PathCursor;
struct PathCursor {
    /* 0x000 */ int count;        /* CourseData_ResolveByKey: number of waypoints */
    /* 0x004 */ int cursor;       /* current waypoint, -1 before the first */
    /* 0x008 */ int progress;
    /* 0x00C */ Waypoint *points;
#ifdef __cplusplus
    PathCursor(Waypoint *points);  /* PathCursor_InitFromPath */
    ~PathCursor();                 /* PathCursor_Free */
    void ResetToPath(Waypoint *points);
    int HasPathLoaded();
    int AdvanceIndex(int delta);
    int GetCurrentIndex();
    int GetTotalCount();
    Waypoint *GetWaypointPtr(int index);
    Waypoint *SetIndex(int index);
    Waypoint *Advance();
    int FindBestAhead(int start, int from, int to, float x, float y, float z, float *outDist);
    int FindNearest(float *outDist, float x, float y, float z, float maxDist);
#endif
};

#endif /* GAME_TYPES_PATHCURSOR_H */
