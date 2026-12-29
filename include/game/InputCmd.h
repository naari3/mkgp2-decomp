#ifndef GAME_INPUTCMD_H
#define GAME_INPUTCMD_H

#include "game/InputJumpMode.h"

/* One sample of InputCmd's ring (InputCmd::PushSample): the steering,
 * accelerator and brake; code is passed with them (0 from the karts), live
 * is set when the sample is pushed (ClearSamples clears it). */
typedef struct InputCmdSample {
    InputCmdSample();
    float steer, accel, brake;
    int code;
    unsigned char live;
    unsigned char pad11[3];
} InputCmdSample;

extern "C"

/* The input command reader of a kart (cmd.cpp; owned by clCarObject and
 * clCGameKP). */
typedef struct InputCmd {
    InputCmd(int count);
    ~InputCmd();
    unsigned char pad00[0x10];
    unsigned char mode;
    unsigned char pad11[3];
    int config;
    int capacity;
    InputCmdSample *samples;
    int readIndex;
    int writeIndex;
    unsigned char detected;
    unsigned char pad29[3];
    int cooldown;
    int DetectGesturePattern();
    void ClearSamples();
    void TickAndDetectAndClear();
    void PushSample(int code, float steer, float accel, float brake);
    void SetCooldown(int cooldown);
    unsigned char GetDetectedFlag();
    /* The three gestures DetectGesturePattern looks for (by the jump mode). */
    int ScanDoubleAccel();
    int ScanAccelAddBrake();
    int ScanAccelAndBrake();
} InputCmd;

#endif
