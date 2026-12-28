#ifndef GAME_PATHDATA_H
#define GAME_PATHDATA_H

/* The course path data singleton (PathData.cpp): an empty object, an
 * Alloc(1) handle, whose GetByContext picks the path of the current round. */
class PathData {
public:
    ~PathData() {}
    void Render(int arg);  /* empty in this build (a path debug draw) */
    void *GetByContext(int variant);
    static void Release(void);
    static PathData *Get(void);
};

#endif /* GAME_PATHDATA_H */
