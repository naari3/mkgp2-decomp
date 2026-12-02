#ifndef MAPFX16A_PRIVATE_H
#define MAPFX16A_PRIVATE_H
#include "game/mapobject/mapobject.h"

struct MapPart16A {
    MapPart16A() {}
    virtual ~MapPart16A();
    virtual void Update();
    virtual void Draw();
    virtual void Enable(int);
};
struct Zone16A {
    void *data;
    Zone16A(const void *, int);
};
struct DObj16A {
    void *parent;
    DObj16A *next;
    void *material;
};
struct TObj16A { char pad[0x48]; unsigned char s, t; };
struct Obj16A { char pad[0x18]; unsigned char flag; char tail[3]; Obj16A(); };
struct Cave16A : MapPart16A {
    Obj16A *model;
    Zone16A *zone;
    unsigned char hit;
    clNormal3D *archive;
    float alpha;
    Cave16A();
    virtual ~Cave16A();
};
extern "C" {
extern const float lbl_806D8A70;
extern int g_longRoundFlag;
void *FUN_8003b120(unsigned long);
DObj16A *HSD_JObjGetDObj(HSD_JObj *);
TObj16A *HSD_MObjGetTObj(void *);
void Object_RenderJObjEx(clNormal3D *, HSD_JObj *, int);
void *GetKartSlotKartVariant(int);
float *KartDriver_GetKartRootMtx(void *);
unsigned char Contains__10ZoneVolumeFP5Vec3f(Zone16A *, Vec3f *);
float LUT_CosineDeg(float);
void *GetCourseScene3D();
void CObj_LoadProjMatrix(void *, Vec3f *);
float *CObj_GetViewMatrix_Cached(void *);
float Vec3_Dot(const Vec3f *, const Vec3f *);
}
#endif
