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
    HSD_JObj *tireJointFL;  /* cart_tireset_fl_joint .. _rr_joint */
    HSD_JObj *tireJointFR;
    HSD_JObj *tireJointRL;
    HSD_JObj *tireJointRR;
    HSD_JObj *handGooJoint; /* chara_*_hand_goo_joint: the fist */
    HSD_JObj *handPaJoint;  /* chara_*_hand_pa_joint: the open hand, hidden */
    HSD_JObj *handFinJoint; /* chara_*_hand_fin_joint, hidden */
    int character;
    int animSel;
    float animTime;
    float animEnd;
    float (*kartMtx)[4];    /* the matrix the kart is bound to, 0 for its own (clFlowChara sets it) */
    float viewX;            /* frustum shift (clCSOrgKartModel::SetViewOffset) */
    float viewY;
    clCSOrgKartModel(int character_, int variant, unsigned char withDriver, unsigned char flag);
    virtual ~clCSOrgKartModel();
    void PlaceTire(HSD_JObj *&tire, const char *name);
    void HideTire(const char *joint);
    virtual void Draw();
    void Update();
#ifdef CLCSORGKARTMODEL_IMPL
    void DrawPony() {
        if (pony != 0) {
            HSD_JObj *j = ponyJoint;
            if (j != 0) {
                HSD_JObjSetupMatrix(j);
                pony->SetAnimBinding(j->mtx);
                pony->DriveAnimMatrix();
                pony->RenderJObjTree(7);
            }
        }
    }
#endif
    void SetViewOffset(float x, float y);

    void SetPos(float x, float y, float z);
    void SetScale(float x, float y, float z);
    void SetRotation(float x, float y, float z);
    void SetColor(float r, float gr, float b, float a);
    void SetAlpha(float a);
};

#endif /* GAME_TYPES_CLCSORGKARTMODEL_H */
