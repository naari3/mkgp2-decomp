#ifndef GAME_INPUTCMD_H
#define GAME_INPUTCMD_H

#include "game/InputJumpMode.h"

/* Observed accesses only, not a complete runtime class reconstruction. */
typedef struct InputCmdSampleView {
#ifdef __cplusplus
    InputCmdSampleView();
#endif
    float x, y, z;
    int code;
    unsigned char live;
    unsigned char pad11[3];
} InputCmdSampleView;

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
    InputCmdSampleView *samples;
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
