#ifndef GAME_TYPES_CLCSKARTMODEL_H
#define GAME_TYPES_CLCSKARTMODEL_H

/*
 * clCSKartModel (RTTI): a kart with its driver as a 3D model on the 2D
 * screens (card browser, result podium, accolade). 0x90 bytes; the code is
 * in game/KartPreview.c, the setters are clCSKartModel_Set* there.
 */
#include "game/types/clCSModelInterface.h"

struct KPNormal3D;
struct HSD_JObj;

struct clCSKartModel : clCSModelInterface {
    KPNormal3D *kart;
    KPNormal3D *obj8;
    KPNormal3D *driver;
    KPNormal3D *obj10;
    KPNormal3D *anims14[4];
    KPNormal3D *obj24;
    HSD_JObj *jobj28;
    HSD_JObj *jobj2C;
    HSD_JObj *jobj30;
    HSD_JObj *jobj34;
    HSD_JObj *jobj38;
    HSD_JObj *jobj3C;
    HSD_JObj *jobj40;
    HSD_JObj *jobj44;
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

/* The setters (game/KartPreview.c); they do nothing until the models are
 * loaded. */
extern "C" {
void clCSKartModel_PlayWinAnim(clCSKartModel *m);
void clCSKartModel_PlayPlacedAnim(clCSKartModel *m);
void clCSKartModel_Animate(clCSKartModel *m);
void clCSKartModel_SetViewOffset(clCSKartModel *m, float x, float y);
void clCSKartModel_SetScale(clCSKartModel *m, float x, float y, float z);
void clCSKartModel_SetRotationX(clCSKartModel *m, float r);
void clCSKartModel_SetRotationY(clCSKartModel *m, float r);
void clCSKartModel_SetColor(clCSKartModel *m, float r, float g, float b, float a);
void clCSKartModel_SetAlpha(clCSKartModel *m, float a);
}

#endif /* GAME_TYPES_CLCSKARTMODEL_H */
