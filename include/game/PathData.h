#ifndef GAME_PATHDATA_H
#define GAME_PATHDATA_H

/* The course path data singleton (PathData.cpp): an empty object, an
 * Alloc(1) handle, whose GetByContext picks the path of the current round. */
struct Waypoint;

class PathData {
public:
    ~PathData() {}
    void Render(int context);  /* empty in this build (a path debug draw) */
    Waypoint *GetByContext(int variant);
    static void Release(void);
    static PathData *Get(void);
};

#endif /* GAME_PATHDATA_H */
