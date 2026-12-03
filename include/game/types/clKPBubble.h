#ifndef GAME_TYPES_CLKPBUBBLE_H
#define GAME_TYPES_CLKPBUBBLE_H

#include "game/types/size_t.h"
#include "game/types/Vec3f.h"
typedef Vec3f BoxVec;
#include "game/types/clMapEffectParts.h"
#include "game/types/HSD_JObj.h"
#include "game/types/HSD_DObj.h"
#include "game/types/clNormal3D.h"
struct BoxSlot {
    BoxVec points[3]; BoxVec pos; float rx, ry, unknown, t; int delay;
    unsigned char visible; char pad[3];
    struct Shadow { BoxVec pos; float scale; } shadows[10];
    int cooldown, randIdx;
};
struct clKPBubble : clMapEffectParts {
    virtual ~clKPBubble();
    virtual void Update();
    virtual void Draw();
    void *sound;
    clNormal3D *modelA, *modelB, *archive;
    HSD_DObj *nodes;
    int selected;
    BoxSlot *slots;
    int count;
    clKPBubble(HSD_JObj *);
};
extern "C" {
extern char lbl_806D8B34[7], lbl_806D8B3C[5];
extern const float lbl_806D8B30, lbl_806D8B0C;
void DebugPrintf(const char *, ...);
void *AllocArray(int);
void Object_SetJObjScaleXYZ(void *,float,float,float);
HSD_JObj *Archive_GetRootJObj(void *);
void HSD_JObjSetFlags(HSD_JObj *,unsigned int);
HSD_DObj *HSD_JObjGetDObj(HSD_JObj *);
void HSD_DObjSetFlags(HSD_DObj *,int);
void __assert(char *,int,char *);
}
void *operator new(size_t);
void operator delete(void *);

#endif /* GAME_TYPES_CLKPBUBBLE_H */
