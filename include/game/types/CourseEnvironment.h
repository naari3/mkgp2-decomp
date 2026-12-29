#ifndef GAME_TYPES_COURSEENVIRONMENT_H
#define GAME_TYPES_COURSEENVIRONMENT_H

/* The loaded course: models, collision, zones, shadows and effects (0x37C
 * bytes, CourseEnvironment.cpp). The tables the fields point at
 * (CourseObject, CourseZone, ZoneObject) are in CourseEnvironment.cpp. */
#include "game/types/Vec.h"
struct HSD_JObj;
struct clNormal3D;
struct CourseObject;
struct CourseZone;
struct ZoneObject;
struct CollisionFile;
struct clRom;
struct Caster;
struct ZoneVisibility;
struct clModelMgr;
struct clMapEffect;
struct SwitchList;
struct clMapAnimManager;

/* A model that zones show and hide by reference count. */
struct CourseZoneSlot {
    int references;
    const char *filename, *jointName;
    clNormal3D *model;
    HSD_JObj *joint;
};

enum { COURSE_MODELS = 8, COURSE_ZONE_SLOTS = 32 };

class CourseEnvironment {
public:
    CourseEnvironment();
    ~CourseEnvironment();
    void ZeroInit();
    void ShowJoint(struct HSD_JObj *joint);
    void HideJoint(struct HSD_JObj *joint);
    int Load(int course);
    inline void LoadZoneObjects(ZoneObject *object, int &slotCount, int &slot); /* CourseEnvironment.cpp */
    void RenderSubsystemPass4_Timed();
    void RenderSubsystemPass2_Timed();
    void RenderObjects();
    void RenderChainInZRange(void *arg, struct HSD_JObj *node, struct clNormal3D *obj, float hi, float lo);
    void RenderObjects_Timed();
    void UpdateAndCullZones();
    void UpdateAndCullZones_Timed();
    HSD_JObj *ResolveJointInSlot0(const char *name);

    /* The course model's joints by the names in the course's joint name
     * table (GetJointNameTable, e.g. "MR_highway_short_alpha_joint"); the
     * second branch pair is in secondaryModel, noFogJoint only on KP. */
    HSD_JObj *shareRoadJoint, *shortRoadJoint, *longRoadJoint;
    char reserved0C[0xC];
    HSD_JObj *shortBranchJoint, *longBranchJoint, *secondShortBranchJoint, *secondLongBranchJoint;
    HSD_JObj *opacJoint, *alphaJoint, *shortAlphaJoint, *longAlphaJoint;
    HSD_JObj *shortNormalJoint, *longNormalJoint, *shortReverseJoint, *longReverseJoint, *noFogJoint;
    CourseObject *objects;
    clNormal3D *models[COURSE_MODELS];
    clNormal3D *secondaryModel;
    float view[3][4];
    Vec eye; /* of the camera */
    CollisionFile *collision;
    int lightsOwner;   /* the scene light pool owner of the archive's lights (SceneLights_RegisterArchive) */
    clRom *archive;
    CourseZone *zones;
    CourseZoneSlot slots[COURSE_ZONE_SLOTS];
    Caster *renderers[COURSE_MODELS]; /* casters made from models[] */
    Caster *secondaryRenderer;
    ZoneVisibility *zoneVisibility;
    clModelMgr *effects;
    clMapEffect *subsystem;
    SwitchList *objectManager;
    clMapAnimManager *zoneManager;
    unsigned char unused378;
};

#endif /* GAME_TYPES_COURSEENVIRONMENT_H */
