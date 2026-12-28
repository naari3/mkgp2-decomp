#ifndef GAME_COURSE_ENVIRONMENT_PRIVATE_H
#define GAME_COURSE_ENVIRONMENT_PRIVATE_H
#include "game/types/clModelMgr.h"
struct clMapAnimManager;
#include "game/types/clRom.h"
#include "game/types/CollisionFile.h"
#include "game/types/ShadowCaster.h"
#include "game/types/ZoneVisibility.h"
struct clNormal3D;
#include "game/types/SwitchList.h"

#include "sysdolphin/baselib/jobj.h"
#include "game/types/CourseEnvironment.h"

/* The course's object and zone tables (CourseEnvironment.cpp). */
#include "game/types/CourseObject.h"
/* ZoneObject::kind. */
enum ZoneObjectKind {
    ZONEOBJ_END = -1,
    ZONEOBJ_MODEL = 0, /* a model file of its own (filename), loaded once per name */
    ZONEOBJ_JOINT = 1  /* a joint of the course model (jointName), shown or hidden */
};
/* CourseZone::kind. */
enum CourseZoneKind {
    ZONE_END = -1,
    ZONE_ALWAYS = 0,   /* its objects are always drawn */
    ZONE_AREA = 1,     /* drawn while the camera is inside the quad x0,z0 .. x3,z3 */
    ZONE_AREA_STOP = 2 /* the camera inside its quad ends the walk of the zones (its own objects too) */
};
struct ZoneObject {
    signed char kind, variant; /* enum ZoneObjectKind; variant -1 or the lap it is drawn on */
    short slot;
    const char *filename, *jointName;
};
struct CourseZone {
    int kind; /* enum CourseZoneKind */
    float x0, z0, x1, z1, x2, z2, x3, z3;
    ZoneObject *objects;
};

/* Each external constructor is bridged to its existing unmangled symbol. */
#include "game/types/clNormal3D.h"
#include "game/types/clMapAnimManager.h"

#endif
