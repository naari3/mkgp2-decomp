#ifndef GAME_CLINPUTJAMMA_H
#define GAME_CLINPUTJAMMA_H

#include "game/JvsInput.h"

/* The calibration setters are clInputJAMMA's static members. */

#include "game/types/clInputInterface.h"

/* The player input object read from the cabinet's JVS I/O board
 * (clInputJAMMA.cpp); InputManager (InputMgr.cpp) owns one. 0x28 bytes. */
class clInputJAMMA : public clInputInterface {
public:
    clInputJAMMA(int port);
    virtual ~clInputJAMMA();
    virtual float GetSteering();
    virtual float GetAccelerator();
    virtual float GetBrake();
    virtual unsigned char IsPressed(unsigned int mask);
    virtual unsigned char IsHeld(unsigned int mask);
    virtual unsigned int GetPressed(unsigned int mask);
    virtual unsigned int GetHeld(unsigned int mask);
    virtual void Read();

    static void SetBrakeCalibration(int raw);
    static void SetAccelCalibration(int raw);
    static void SetSteeringCalibration(int raw);
    static void Tick();
    static void Finalize();
    static void Initialize();

    int mPort;
    unsigned int mPressed;     /* 0x08 */
    unsigned int mHeld;        /* 0x0C */
    unsigned int mPrev;        /* 0x10 */
    int mBlueDebounce;         /* 0x14: frames a blue item press is still ignored */
    int mRedDebounce;          /* 0x18: the same for the red one */
    float mSteering;           /* 0x1C */
    float mAccelerator;        /* 0x20 */
    float mBrake;              /* 0x24 */
};

#endif /* GAME_CLINPUTJAMMA_H */
