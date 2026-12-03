#ifndef CLCSSCENEENDING_PRIVATE_H
#define CLCSSCENEENDING_PRIVATE_H
#include "game/FlowScene.h"
#include "game/PlayerDataProgressPrivate.h"
#include "game/types/clCSSceneEnding.h"
/* The message task's sprite (resource 0x99). */
struct ResultParamsSprite {
    char data[0x30];
    ResultParamsSprite();
};
/* The podium of the accolade task (a clCSPartsPlatform, 0x48 bytes). */
struct ResultInnerModel : clCSPartsInerface {
    char data[0x48 - 0x18];
    ResultInnerModel(int);
};
#endif
