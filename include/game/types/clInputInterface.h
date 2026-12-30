#ifndef GAME_TYPES_CLINPUTINTERFACE_H
#define GAME_TYPES_CLINPUTINTERFACE_H
#include "game/InputButtons.h"
class clInputInterface {
public:
    virtual ~clInputInterface();
    virtual int Update();
    virtual float GetSteering();
    /* A second analog axis; only the developers' map viewer reads it (forward
     * and back), and the cabinet input (clInputJAMMA) leaves it at 0. */
    virtual float GetSecondAxis();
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
