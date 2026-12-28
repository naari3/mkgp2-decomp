#ifndef GAME_TYPES_CLMODELMGR_H
#define GAME_TYPES_CLMODELMGR_H

struct ZoneVisibility;
struct clModelGroup;

/* The course's placed-object models (8 bytes): the model groups the course
 * table names (the constructor in mapobject/mapobject.cpp builds them from the
 * course model), drawn for the camera's zone in `zones`; Update and Draw walk the
 * groups. */
struct clModelMgr {
    ZoneVisibility *zones;
    clModelGroup *groups;
    clModelMgr(struct clNormal3D *model);
    ~clModelMgr();
    void Draw();
    void Update();
};

#endif /* GAME_TYPES_CLMODELMGR_H */
