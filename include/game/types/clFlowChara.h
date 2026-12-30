#ifndef GAME_TYPES_CLFLOWCHARA_H
#define GAME_TYPES_CLFLOWCHARA_H

#include <dolphin/mtx.h>
#include "game/types/clFlowProcess.h"
#include "game/types/ResCtrl.h"

struct Sprite;
struct clCamera;
struct LObjList;
struct clNormal3D;
struct clCSOrgKartModel;
struct TextManager;
struct HSD_JObj;

/* clFlowChara, the character select flow. */
class clFlowChara : public clFlowProcess {
public:
    /* state: each step sets pending, and the next Update moves on by one. */
    enum State {
        STATE_LOAD = 0,    /* open the models, one per frame */
        STATE_OPEN = 1,    /* the frames slide in */
        STATE_SELECT = 2,
        STATE_DECIDED = 3, /* wait for the other cabinets (complete) */
        STATE_CONFIRM = 4, /* the chosen frame's animation */
        STATE_CLOSE = 5,   /* the other frames slide out */
        STATE_DONE = 6     /* Update returns the result */
    };
    int selection;                  /* 0x004 */
    int state;                      /* 0x008 State */
    unsigned char pending;          /* 0x00C */
    int frame;                      /* 0x010 */
    Sprite* sprites[13];       /* 0x014 */
    Sprite* leftArrow;         /* 0x048 */
    Sprite* rightArrow;        /* 0x04C */
    Sprite* accelBar;          /* 0x050 */
    Sprite* weightBar;         /* 0x054 */
    Sprite* topSpeedBar;       /* 0x058 */
    Sprite* header;            /* 0x05C */
    int result;                     /* 0x060 */
    unsigned char complete;         /* 0x064 */
    unsigned char display;          /* 0x065 */
    int shownChara;              /* 0x068: the character SetupCharacterDisplay shows */
    float timeLeft;               /* 0x06C */
    clCamera* owner;                /* 0x070 the 3D scene camera */
    LObjList* lightList;            /* 0x074 */
    Mtx matrix;             /* 0x078 */
    int variants[13];               /* 0x0A8 each kart's level by coin mileage: 0, 1 or 2 (1 without card play) */
    clNormal3D* normals[13];       /* 0x0DC */
    clNormal3D* alternateNormals[13]; /* 0x110 */
    clCSOrgKartModel* models[13];         /* 0x144 */
    TextManager* texMgr;                 /* 0x178 */
    ResCtrl resCtrl;                /* 0x17C */
    struct HSD_JObj* joint;         /* 0x1D4 */

    clFlowChara();
    virtual ~clFlowChara();
    virtual int Update();
    virtual void Draw();
    int HandleConfirm();
    void SetFrameSprite(int slot, int anim, int index, float scale);
    void SetupCharacterDisplay(int character);
    int CharacterAtSlot(int visualIdx);
    void SetupModelMatrix();
};

#endif
