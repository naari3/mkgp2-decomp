#ifndef GAME_TYPES_CLMNCARDT02_H
#define GAME_TYPES_CLMNCARDT02_H
#include "game/types/clMnCardClasses.h"
struct clMnCardT02 : clMnCardT0Interface {
    virtual ~clMnCardT02();
    virtual void Finish() { delete this; }
    virtual void Update();
    virtual void Draw();
    void Save();
    void Eject();
    void Select();
    int kind, arg2C, waitTimer, coins;
    unsigned char firstTry;
    char pad39[3];
    int slot;
    unsigned char unavailableShown, creditUnavailable;
    char pad42[2];
    int lightTimer;
    clMnCardT02(int arg, int base);
};
#endif
