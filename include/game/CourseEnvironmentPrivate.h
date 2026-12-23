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

/* Private views of the fields consumed by 80046D84..8004893C. */
struct CourseObject {
    unsigned char mode;
    char reserved[3];
    float nearZ, farZ;
    clNormal3D *model;
    HSD_JObj *joint;
    const char *filename, *jointName;
};
struct ZoneObject {
    signed char kind, variant;
    short slot;
    const char *filename, *jointName;
};
struct CourseZone {
    int kind;
    float x0, z0, x1, z1, x2, z2, x3, z3;
    ZoneObject *objects;
};
class CourseSubsystem {
public:
    virtual void Destroy(int);
    virtual void Update();
    virtual void Render(int);
};

/* Each external constructor is bridged to its existing unmangled symbol. */
#include "game/types/clNormal3D.h"
#include "game/types/clMapAnimManager.h"

#endif
