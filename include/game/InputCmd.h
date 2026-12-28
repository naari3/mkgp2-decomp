#ifndef GAME_INPUTCMD_H
#define GAME_INPUTCMD_H

#include "game/InputJumpMode.h"

/* One sample of InputCmd's ring (InputCmd::PushSample): x, y and z are the
 * steering, accelerator and brake, code is passed with them (0 from the
 * karts), live is set when the sample is pushed (ClearSamples clears it). */
typedef struct InputCmdSample {
#ifdef __cplusplus
    InputCmdSample();
#endif
    float x, y, z;
    int code;
    unsigned char live;
    unsigned char pad11[3];
} InputCmdSample;

#ifdef __cplusplus
extern "C"
#endif

/* The input command reader of a kart (cmd.cpp; owned by clCarObject and
 * clCGameKP). */
typedef struct InputCmd {
#ifdef __cplusplus
    InputCmd(int count);
    ~InputCmd();
#endif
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
#ifdef __cplusplus
    int DetectGesturePattern();
    void ClearSamples();
    void TickAndDetectAndClear();
    void PushSample(int code, float x, float y, float z);
    void SetCooldown(int cooldown);
    unsigned char GetDetectedFlag();
#endif
} InputCmd;

#endif
