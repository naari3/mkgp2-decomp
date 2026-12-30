/* clInputJAMMA : clInputInterface, the player input object read from the
 * cabinet's JVS I/O board: the virtual readers, the per-frame conversion of
 * the raw JVS samples into axes and button masks and the analog calibration.
 * The samples are taken in JvsInput.cpp.
 *
 * Compiled with `-inline deferred,auto`: the class name strings lead `.rodata`
 * and the functions are generated in reverse source order, so the
 * definitions below run from the last function in the binary to the first.
 * The base class is defined in clInputInterface.cpp. */
#include "game/clInputJAMMA.h"
#include "game/types/clInputInterface.h"
#include "game/types/RawButtonMap.h"
#include "game/InputButtons.h"

#include "game/JvsInput.h"

#include "game/Debug.h"
#include "game/types/BackupData.h"
extern "C" {
int g_steeringMaxRange;
int g_steeringCenterRaw;
int g_accelCenterRaw;
int g_accelRange;
int g_brakeCenterRaw;
int g_brakeRange;
}

RawButtonMap kRawGameMap_Raw0[5] = {
    { 0x200, INPUT_ITEM_RED | INPUT_CANCEL },
    { 0x8000, INPUT_UP },
    { 0x4000, INPUT_DOWN },
    { 0x2000, INPUT_ITEM_BLUE | INPUT_ITEM | INPUT_DECIDE },
    { 0x1000, INPUT_ITEM_BLUE | INPUT_ITEM | INPUT_BUTTON2 }
};

/* Default analog calibration values. */
void clInputJAMMA::Initialize() {
    JvsInput_ClearBuffers();
    g_steeringCenterRaw = 0x7724;
    g_steeringMaxRange = 0x5000;
    DebugPrintf("clInputJAMMA::AX %d %d\n", g_steeringCenterRaw, 0x5000);
    g_accelRange = 0x5000;
    g_accelCenterRaw = 0x88B8;
    DebugPrintf("clInputJAMMA::R %d %d\n", g_accelCenterRaw, 0x5000);
    g_brakeCenterRaw = 0x7148;
    g_brakeRange = 0x5000;
    DebugPrintf("clInputJAMMA::L %d %d\n", g_brakeCenterRaw, 0x5000);
}

void clInputJAMMA::Finalize() {}

void clInputJAMMA::Tick() {
    JvsInput_Poll();
}

clInputJAMMA::clInputJAMMA(int port) {
    mPort = port;
    mPressed = 0;
    mHeld = 0;
    mPrev = 0;
    mBlueDebounce = 0;
    mRedDebounce = 0;
    mSteering = 0.0f;
    mAccelerator = 0.0f;
    mBrake = 0.0f;
}

clInputJAMMA::~clInputJAMMA() {}

/* The calibration (from the backup at boot, the volume calibration job and
 * the test mode): the wheel's centre (the range turns negative if centre +
 * range would overflow), and each pedal's rest value plus a dead zone of
 * 0x800 with a range of 0x4000. */
void clInputJAMMA::SetSteeringCalibration(int raw) {
    int range = 0x5000;
    g_steeringCenterRaw = raw;
    if (raw > raw + 0x5000) {
        range = -0x5000;
    }
    g_steeringMaxRange = range;
    DebugPrintf("clInputJAMMA::AX %d %d\n", raw, range);
}

void clInputJAMMA::SetAccelCalibration(int raw) {
    g_accelCenterRaw = raw + 0x800;
    g_accelRange = 0x4000;
    DebugPrintf("clInputJAMMA::R %d %d\n", g_accelCenterRaw, 0x4000);
}

void clInputJAMMA::SetBrakeCalibration(int raw) {
    g_brakeCenterRaw = raw + 0x800;
    g_brakeRange = 0x4000;
    DebugPrintf("clInputJAMMA::L %d %d\n", g_brakeCenterRaw, 0x4000);
}

static inline void PedalLevel(int &raw, float &level, int &range) {
    if (raw != 0) {
        level = (float)raw / (float)range;
    }
    if (level < 0.0f) {
        level = 0.0f;
    } else if (level > 1.0f) {
        level = 1.0f;
    }
}

/* One frame of the cabinet's controls: wheel, accelerator and brake from
 * their analog channels and calibration (wheel -1..1, pedals 0..1), the
 * player's switches mapped to game bits, the item buttons (masked when off
 * in the settings; a press in the 18 frames after one is let go is
 * ignored), the operator switches, and the pedal / wheel bits; then the
 * pressed edges. */
void clInputJAMMA::Read() {
    float v = 0.0f;
    int d = g_jvsOperatorInput.analog[JVS_ANALOG_STEERING] - g_steeringCenterRaw;
    if (d != 0) {
        v = (float)d / (float)g_steeringMaxRange;
    }
    if (v > 1.0f) {
        v = 1.0f;
    } else if (v < -1.0f) {
        v = -1.0f;
    }
    mSteering = v;

    v = 0.0f;
    d = g_jvsOperatorInput.analog[JVS_ANALOG_ACCEL] - g_accelCenterRaw;
    PedalLevel(d, v, g_accelRange);
    mAccelerator = v;

    v = 0.0f;
    d = g_jvsOperatorInput.analog[JVS_ANALOG_BRAKE] - g_brakeCenterRaw;
    PedalLevel(d, v, g_brakeRange);
    mBrake = v;

    unsigned int bits = 0;
    unsigned int prev = g_jvsPlayerButtons[mPort].current;
    for (int i = 0; i < 5; i++) {
        if (prev & kRawGameMap_Raw0[i].mask) {
            bits |= kRawGameMap_Raw0[i].bit;
        }
    }

    if (g_backupData.panel.itemButtonBlue == 1) {
        if (mPrev & INPUT_ITEM_BLUE) {
            mBlueDebounce = 18;
        } else if (mBlueDebounce != 0) {
            mBlueDebounce--;
            if (bits & INPUT_ITEM_BLUE) {
                bits &= ~INPUT_ITEM_BLUE;
            }
        }
    } else {
        bits &= ~INPUT_ITEM_BLUE;
    }

    if (g_backupData.panel.itemButtonRed == 1) {
        if (mPrev & INPUT_ITEM_RED) {
            mRedDebounce = 18;
        } else if (mRedDebounce != 0) {
            mRedDebounce--;
            if (bits & INPUT_ITEM_RED) {
                bits &= ~INPUT_ITEM_RED;
            }
        }
    } else {
        bits &= ~INPUT_ITEM_RED;
    }

    if (mBrake > 0.7f && (bits & INPUT_DECIDE)) {
        bits |= INPUT_DOWN;
        bits &= ~INPUT_DECIDE;
    }
    unsigned short op = g_jvsOperatorInput.buttons.current;
    if (op & (JVS_OPERATOR_BOARD_TEST | JVS_OPERATOR_IO_TEST)) {
        bits |= INPUT_TEST;
    }
    if ((op & JVS_OPERATOR_BOARD_SERVICE) || (g_jvsPlayerButtons[mPort].current & JVS_PLAYER_SERVICE)) {
        bits |= INPUT_SERVICE;
    }
    if (mAccelerator > 0.7f) {
        bits |= INPUT_ACCEL;
    }
    if (mBrake > 0.7f) {
        bits |= INPUT_BRAKE;
    }
    if (mSteering > 0.6f) {
        bits |= INPUT_STEER_PLUS;
    } else if (mSteering < -0.6f) {
        bits |= INPUT_STEER_MINUS;
    }
    prev = mPrev;
    mPrev = bits;
    mPressed = bits & (bits ^ prev);
    mHeld = bits;
}

float clInputJAMMA::GetSteering() {
    return mSteering;
}

float clInputJAMMA::GetAccelerator() {
    return mAccelerator;
}

float clInputJAMMA::GetBrake() {
    return mBrake;
}

unsigned char clInputJAMMA::IsPressed(unsigned int mask) {
    return (mask & mPressed) != 0;
}

unsigned char clInputJAMMA::IsHeld(unsigned int mask) {
    return (mask & mHeld) != 0;
}

unsigned int clInputJAMMA::GetPressed(unsigned int mask) {
    return mPressed & mask;
}

unsigned int clInputJAMMA::GetHeld(unsigned int mask) {
    return mHeld & mask;
}
