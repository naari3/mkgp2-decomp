#ifndef GAME_TYPES_CLINPUTINTERFACE_H
#define GAME_TYPES_CLINPUTINTERFACE_H
#include "game/InputButtons.h"
class clInputInterface {
public:
    virtual ~clInputInterface();
    virtual int Update();
    virtual float GetSteering();
    virtual float GetDefaultFloat();
    virtual float GetAccelerator();
    virtual float GetBrake();
    virtual unsigned char IsPressed(unsigned int mask);
    virtual unsigned char IsHeld(unsigned int mask);
    virtual unsigned int GetPressed(unsigned int mask);
    virtual unsigned int GetHeld(unsigned int mask);
    virtual void Read();
    clInputInterface();
};
#endif
