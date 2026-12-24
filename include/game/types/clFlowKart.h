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

/* The kart select flow scene (game/clFlowKart_Init.c). */
class clFlowKart : public clFlowProcess {
public:
    virtual ~clFlowKart();
    virtual int Update();
    virtual void Draw();
    int selection, result, state;
    unsigned char pending, pad11[3];
    int frame;
    float timeLeft;
    clCamera* scene;
    LObjList* model;
    KartDriver* drivers[2];
    float matrix[12];
    Vec position;
    Sprite* sprites[6];
    TextManager* texture;
    ResCtrl resource;
    clFlowKart();
    void UpdateDisplay(int);
    void SetupDrivers(int character);
    int HandleConfirm();
};

#endif
