#ifndef GAME_TYPES_CLFLOWKART_H
#define GAME_TYPES_CLFLOWKART_H

#include "game/types/clFlowProcess.h"
#include "game/types/ResCtrl.h"

struct Sprite;
struct clCamera;
struct LObjList;
struct TextManager;
struct KartDriver;

#include "game/types/Vec.h"

/* The kart select flow scene (game/clFlowKart.cpp). */
struct clMenuInput;
class clFlowKart : public clFlowProcess {
public:
    virtual ~clFlowKart();
    virtual int Update();
    virtual void Draw();
    /* state: Update's steps, advanced by one through pending: the panel
     * opens, the player picks, the karts and sprites go 50 frames later, a
     * last wait, then Update returns result. */
    enum State { STATE_OPEN, STATE_SELECT, STATE_CLOSE, STATE_WAIT, STATE_DONE };
    int selection;           /* 0: the normal kart, 1: the original kart (drivers[]) */
    int result, state;
    unsigned char pending, pad11[3];
    int frame;
    float timeLeft;
    clCamera* scene;
    LObjList* lights;        /* cone.dat */
    KartDriver* drivers[2];
    float matrix[3][4];
    Vec position;
    Sprite* nameplate;
    Sprite* leftArrow;
    Sprite* rightArrow;
    Sprite* accelBar;
    Sprite* weightBar;
    Sprite* topSpeedBar;
    TextManager* classText;  /* the character's weight class (sCharacterWeightClass) */
    ResCtrl enhancedMark;    /* RES_COIN_PRIZE_TUNE, dimmed below the second enhancement mileage */
    clFlowKart();
    void UpdateDisplay(int);
    void SetupDrivers(int character);
    int HandleConfirm();
    void ApplyInput(clMenuInput *state);
};

#endif
