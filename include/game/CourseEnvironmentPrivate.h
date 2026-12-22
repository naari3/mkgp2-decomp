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
struct CourseZoneSlot {
    int references;
    const char *filename, *jointName;
    clNormal3D *model;
    HSD_JObj *joint;
};
class CourseSubsystem {
public:
    virtual void Destroy(int);
    virtual void Update();
    virtual void Render(int);
};
struct CourseEnvironmentView {
    HSD_JObj *joint0, *joint4, *joint8;
    char reserved0C[0xC];
    HSD_JObj *joint18, *joint1C, *joint20, *joint24;
    HSD_JObj *joint28, *joint2C, *joint30, *joint34;
    HSD_JObj *joint38, *joint3C, *joint40, *joint44, *joint48;
    CourseObject *objects;
    clNormal3D *models[8];
    clNormal3D *secondaryModel;
    float view[3][4];
    float projection[3];
    CollisionFile *collision;
    void *archiveRegistration;
    clRom *archive;
    CourseZone *zones;
    CourseZoneSlot slots[32];
    Caster *renderers[8];
    Caster *secondaryRenderer;
    ZoneVisibility *zoneVisibility;
    clModelMgr *effects;
    CourseSubsystem *subsystem;
    SwitchList *objectManager;
    clMapAnimManager *zoneManager;
    unsigned char unused378;
};

/* Each external constructor is bridged to its existing unmangled symbol. */
#include "game/types/clNormal3D.h"
#include "game/types/clMapAnimManager.h"

#endif
