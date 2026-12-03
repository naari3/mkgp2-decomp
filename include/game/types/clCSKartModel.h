#ifndef GAME_TYPES_CLCSKARTMODEL_H
#define GAME_TYPES_CLCSKARTMODEL_H

/*
 * clCSKartModel (RTTI): a kart with its driver as a 3D model on the 2D
 * screens (card browser, result podium, accolade). 0x90 bytes; the code is
 * in game/KartPreview.c, the setters are clCSKartModel_Set* there.
 */
#include "game/types/clCSModelInterface.h"

struct KPNormal3D;
struct KPJObj;

struct clCSKartModel : clCSModelInterface {
    KPNormal3D *kart;
    KPNormal3D *obj8;
    KPNormal3D *driver;
    KPNormal3D *obj10;
    KPNormal3D *anims14[4];
    KPNormal3D *obj24;
    KPJObj *jobj28;
    KPJObj *jobj2C;
    KPJObj *jobj30;
    KPJObj *jobj34;
    KPJObj *jobj38;
    KPJObj *jobj3C;
    KPJObj *jobj40;
    KPJObj *jobj44;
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
};

#endif /* GAME_TYPES_CLCSKARTMODEL_H */
