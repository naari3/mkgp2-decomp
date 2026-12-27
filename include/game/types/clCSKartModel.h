#ifndef GAME_TYPES_CLCSKARTMODEL_H
#define GAME_TYPES_CLCSKARTMODEL_H

/*
 * clCSKartModel (RTTI): a kart with its driver as a 3D model on the 2D
 * screens (card browser, result podium, accolade). 0x90 bytes; the code is
 * in game/KartPreview.cpp, the setters are clCSKartModel::Set* there.
 */
#include "game/types/clCSModelInterface.h"

struct clNormal3D;
struct HSD_JObj;

struct clCSKartModel : clCSModelInterface {
    clNormal3D *kart;
    clNormal3D *tires;
    clNormal3D *driver;
    clNormal3D *bonePose;
    clNormal3D *anims[4];
    clNormal3D *ponytail;
    HSD_JObj *ponytailJoint;
    HSD_JObj *tireSetFL;
    HSD_JObj *tireSetFR;
    HSD_JObj *tireSetRL;
    HSD_JObj *tireSetRR;
    HSD_JObj *handGooJoint;
    HSD_JObj *handPaJoint;
    HSD_JObj *handFinJoint;
    int chara;
    int anim_state;
    float frame;
    float end_frame;
    unsigned char pad58[0x88 - 0x58];
    float view_x;
    float view_y;
    clCSKartModel(int chara, unsigned char flag);
    virtual ~clCSKartModel();
    virtual void Draw();
    void PlayWinAnim();
    void PlayPlacedAnim();
    void Animate();
    void SetViewOffset(float x, float y);
    void SetScale(float x, float y, float z);
    void SetRotationX(float r);
    void SetRotationY(float r);
    void SetColor(float r, float g, float b, float a);
    void SetAlpha(float a);
};

/* The setters (game/KartPreview.cpp); they do nothing until the models are
 * loaded. */
extern "C" {
}

#endif /* GAME_TYPES_CLCSKARTMODEL_H */
