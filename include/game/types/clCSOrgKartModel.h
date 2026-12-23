#ifndef GAME_TYPES_CLCSORGKARTMODEL_H
#define GAME_TYPES_CLCSORGKARTMODEL_H

/*
 * clCSOrgKartModel (RTTI, 0x64 bytes): a kart, its tires and driver as a 3D
 * model on the 2D screens (character select, coin mileage items, result
 * screens). Code in game/clCSOrgKartModel.cpp; the setters are the
 * ObjGroup_* and clCSOrgKartModel::SetViewOffset functions there.
 *
 * CLCSORGKARTMODEL_IMPL: the inline DrawPony, for the unit that sees the
 * complete clNormal3D and HSD_JObj.
 */
#include "game/types/clCSModelInterface.h"

struct clNormal3D;
struct HSD_JObj;

struct clCSOrgKartModel : clCSModelInterface {
    clNormal3D *kart;
    clNormal3D *tires;
    clNormal3D *driver;
    clNormal3D *driverAnim;
    clNormal3D *anims[4];
    clNormal3D *pony;
    HSD_JObj *ponyJoint;
    HSD_JObj *tireJoints[4];
    HSD_JObj *handJoints[3];
    int character;
    int animSel;
    float animTime;
    float animEnd;
    void *kartMtx;          /* the matrix the kart is bound to, 0 for its own (clFlowChara sets it) */
    float viewX;            /* frustum shift (clCSOrgKartModel::SetViewOffset) */
    float viewY;
    clCSOrgKartModel(int character_, int variant, unsigned char withDriver, unsigned char flag);
    virtual ~clCSOrgKartModel();
    virtual void Draw();
    /* Five more slots that are null in the table, as pure virtuals give;
     * yet the class is created with new, so its users see them plain. */
#ifdef CLCSORGKARTMODEL_IMPL
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual void Slot7() = 0;
    virtual void Slot8() = 0;
#else
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
#endif
    void Update();
#ifdef CLCSORGKARTMODEL_IMPL
    void DrawPony() {
        if (pony != 0) {
            HSD_JObj *j = ponyJoint;
            if (j != 0) {
                HSD_JObjSetupMatrix(j);
                Object_SetAnimBinding(pony, j->mtx, 0);
                Object_DriveAnimMatrix(pony);
                Object_RenderJObjTree(pony, 7);
            }
        }
    }
#endif
    void SetViewOffset(float x, float y);
};

#endif /* GAME_TYPES_CLCSORGKARTMODEL_H */
