#ifndef MAPFX16A_PRIVATE_H
#define MAPFX16A_PRIVATE_H

#include "game/miyazakishare/DListUtil.h"
#include "game/Scene3D.h"
#include "game/mapobject/mapobject.h"

struct MapPart16A {
    MapPart16A() {}
    virtual ~MapPart16A();
    virtual void Update();
    virtual void Draw();
    virtual void Enable(int);
};
#include "game/types/ZoneVolume.h"
struct DObj16A {
    void *parent;
    DObj16A *next;
    void *material;
};
struct TObj16A { char pad[0x48]; unsigned char s, t; };
#include "game/types/RainScreen.h"
#include "game/types/operator_new.h"
#include "game/KartItem.h"
struct Cave16A : MapPart16A {
    RainScreen *model;
    ZoneVolume *zone;
    unsigned char hit;
    clNormal3D *archive;
    float alpha;
    Cave16A();
    virtual ~Cave16A();
};
extern "C" {
#include <dolphin/mtx.h>
}
extern int g_longRoundFlag;
extern "C" DObj16A *HSD_JObjGetDObj(HSD_JObj *);
extern "C" TObj16A *HSD_MObjGetTObj(void *);
struct KartDriver *RaceSlot_GetDriverPtr(int);
struct clCamera *GetCourseScene3D(void);
#endif
