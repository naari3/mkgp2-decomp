#ifndef GAME_TYPES_CLMODELMGR_H
#define GAME_TYPES_CLMODELMGR_H

struct ZoneVisibility;
struct clModelGroup;

/* The course's placed-object models (8 bytes): the model groups the course
 * table names (mapobject/fn_8017B1C0.cpp builds them from the course
 * model), drawn for the camera's zone in `zones` clModelMgr_Update / _Draw walk the
 * groups; clModelMgr_Delete is the deleting destructor. */
struct clModelMgr {
    ZoneVisibility *zones;
    clModelGroup *groups;
    clModelMgr(void *model);
    ~clModelMgr(); /* clModelMgr_Delete */
};

#endif /* GAME_TYPES_CLMODELMGR_H */
