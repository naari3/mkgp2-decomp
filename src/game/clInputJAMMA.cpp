/* clInputJAMMA : clInputInterface, the player input object read from the
 * cabinet's JVS I/O board (0x80039154..0x80039A78). One TU: the virtual
 * readers, the per-frame conversion of the raw JVS samples into axes and
 * button masks, the analog calibration and the JVS poll itself.
 *
 * Compiled with `-inline deferred`: the class name strings lead `.rodata`
 * and the functions are generated in reverse source order, so the
 * definitions below run from the last function in the binary to the first.
 * The base class is defined in JvsInputStubs.c. */
#include "game/types/clInputInterface.h"
#include "game/types/RawButtonMap.h"

extern "C" {
void DebugPrintf(const char *fmt, ...);
void *memset(void *dest, int value, unsigned long size);
void MemoryManager_TimedFree(void *);
int AmJvs_GetBaseStatus(void);
int AmJvs_GetNodeCount(void);
int AmJvs_GetSwitchInfo(int node, unsigned char *players, unsigned char *width);
int AmJvs_GetAnalogInfo(int node, unsigned char *channels, unsigned char *width);
int AmJvs_GetCoinSlotCount(int node, unsigned char *counters);
int AmJvs_GetSwitchByte(int node, unsigned char player, unsigned char byte);
int AmJvs_GetAnalog(int node, unsigned char channel);
int AmJvs_GetCoin(int node, unsigned char counter);
int AmUart_Update(void);
extern unsigned short g_jvsOperatorBits[16];
extern volatile unsigned short g_jvsPlayerButtons[16];
#include "game/types/BackupData.h"
extern BackupData g_backupData;
extern int g_steeringMaxRange;
extern int g_steeringCenterRaw;
extern int g_accelCenterRaw;
extern int g_accelRange;
extern int g_brakeCenterRaw;
extern int g_brakeRange;
}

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
    static int Poll();
    static void ClearBuffers();

    int mPort;
    unsigned int mPressed;     /* 0x08 */
    unsigned int mHeld;        /* 0x0C */
    unsigned int mPrev;        /* 0x10 */
    int mRepeatA;              /* 0x14 */
    int mRepeatB;              /* 0x18 */
    float mSteering;           /* 0x1C */
    float mAccelerator;        /* 0x20 */
    float mBrake;              /* 0x24 */
};

RawButtonMap kRawGameMap_Raw0[5] = {
    { 0x200, 0x8400 },
    { 0x8000, 0x40 },
    { 0x4000, 0x80 },
    { 0x2000, 0x6001 },
    { 0x1000, 0x6002 }
};

#pragma push
#pragma dont_inline on
void clInputJAMMA::ClearBuffers()
{
    memset((void *)g_jvsPlayerButtons, 0, sizeof(g_jvsPlayerButtons));
    memset(g_jvsOperatorBits, 0, sizeof(g_jvsOperatorBits));
}
#pragma pop

enum { CURRENT, PREVIOUS, PRESSED, RELEASED };
enum { PLAYER_STRIDE = 4, ANALOG_BASE = 4, COUNTER_BASE = 12 };

static inline int PressedButtons(volatile unsigned short *p)
{
    unsigned short current = p[CURRENT];
    unsigned short previous = p[PREVIOUS];
    return current & ~previous;
}

static inline int ReleasedButtons(volatile unsigned short *p)
{
    int previous = p[PREVIOUS];
    int current = p[CURRENT];
    return previous & ~current;
}

#pragma push
#pragma use_lmw_stmw on
int clInputJAMMA::Poll()
{
    unsigned short *operatorEdges;
    unsigned short operatorBits;
    unsigned int invertedOperatorBits;
    int node;
    unsigned char playerIndex, analogIndex, counterIndex;
    unsigned char playerCount, buttonWidth, analogCount, counterCount;

    operatorBits = AmJvs_GetBaseStatus();
    playerIndex = 0;
    analogIndex = 0;
    counterIndex = 0;
    invertedOperatorBits = ~(unsigned int)operatorBits;
    {
        int player;
        volatile unsigned short *p = g_jvsPlayerButtons;
        for (player = 0; player < 4; ++player, p += PLAYER_STRIDE) {
            p[PREVIOUS] = p[CURRENT];
        }
    }
    operatorEdges = g_jvsOperatorBits;
    operatorEdges[PREVIOUS] = operatorEdges[CURRENT];
    operatorBits = (unsigned short)(invertedOperatorBits << 8);
    node = AmJvs_GetNodeCount();
    for (;;) {
        int i;
        AmJvs_GetSwitchInfo(node, &playerCount, &buttonWidth);
        if (playerCount > 4) playerCount = 4;
        AmJvs_GetAnalogInfo(node, &analogCount, 0);
        if (analogCount > 8) analogCount = 8;
        AmJvs_GetCoinSlotCount(node, &counterCount);
        if (counterCount > 4) counterCount = 4;
        operatorBits |= AmJvs_GetSwitchByte(node, 0xFF, 0);
        for (i = 0; i < playerCount; ++i) {
            if (playerIndex < 4) {
                volatile unsigned short *p = &g_jvsPlayerButtons[(unsigned char)playerIndex++ * 4];
                *p = AmJvs_GetSwitchByte(node, (unsigned char)i, 0);
                *p |= (unsigned int)AmJvs_GetSwitchByte(node, (unsigned char)i, 1) << 8;
            }
        }
        for (i = 0; i < analogCount; ++i) {
            if (analogIndex < 8) {
                g_jvsOperatorBits[ANALOG_BASE + analogIndex++] = AmJvs_GetAnalog(node, (unsigned char)i);
            }
        }
        for (i = 0; i < counterCount; ++i) {
            if (counterIndex < 4) {
                g_jvsOperatorBits[COUNTER_BASE + counterIndex++] = AmJvs_GetCoin(node, (unsigned char)i);
            }
        }
        if (node <= AmJvs_GetNodeCount() - 2) break;
        --node;
    }
    {
        int player;
        unsigned short previous = operatorEdges[PREVIOUS];
        for (player = 0; player < 4; ++player) {
            g_jvsPlayerButtons[player * PLAYER_STRIDE + PRESSED] =
                PressedButtons(&g_jvsPlayerButtons[player * PLAYER_STRIDE]);
            g_jvsPlayerButtons[player * PLAYER_STRIDE + RELEASED] =
                ReleasedButtons(&g_jvsPlayerButtons[player * PLAYER_STRIDE]);
        }
        g_jvsOperatorBits[CURRENT] = operatorBits;
        g_jvsOperatorBits[PRESSED] = operatorBits & ~previous;
        g_jvsOperatorBits[RELEASED] = previous & ~operatorBits;
    }
    AmUart_Update();
    return 1;
}
#pragma pop

/* Default analog calibration values. */
void clInputJAMMA::Initialize()
{
    ClearBuffers();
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

void clInputJAMMA::Tick() { Poll(); }

clInputJAMMA::clInputJAMMA(int port)
{
    mPort = port;
    mPressed = 0;
    mHeld = 0;
    mPrev = 0;
    mRepeatA = 0;
    mRepeatB = 0;
    mSteering = 0.0f;
    mAccelerator = 0.0f;
    mBrake = 0.0f;
}

clInputJAMMA::~clInputJAMMA() {}

void clInputJAMMA::SetSteeringCalibration(int raw)
{
    int range = 0x5000;
    g_steeringCenterRaw = raw;
    if (raw > raw + 0x5000) {
        range = -0x5000;
    }
    g_steeringMaxRange = range;
    DebugPrintf("clInputJAMMA::AX %d %d\n", raw, range);
}

void clInputJAMMA::SetAccelCalibration(int raw)
{
    g_accelCenterRaw = raw + 0x800;
    g_accelRange = 0x4000;
    DebugPrintf("clInputJAMMA::R %d %d\n", g_accelCenterRaw, 0x4000);
}

void clInputJAMMA::SetBrakeCalibration(int raw)
{
    g_brakeCenterRaw = raw + 0x800;
    g_brakeRange = 0x4000;
    DebugPrintf("clInputJAMMA::L %d %d\n", g_brakeCenterRaw, 0x4000);
}

void clInputJAMMA::Read()
{
    unsigned int bits;
    unsigned short op;
    int d;
    int i;
    float v;
    unsigned int prev;

    v = 0.0f;
    d = g_jvsOperatorBits[4] - g_steeringCenterRaw;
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
    d = g_jvsOperatorBits[5] - g_accelCenterRaw;
    if (d != 0) {
        v = (float)d / (float)g_accelRange;
    }
    if (v < 0.0f) {
        v = 0.0f;
    } else if (v > 1.0f) {
        v = 1.0f;
    }
    mAccelerator = v;

    v = 0.0f;
    d = g_jvsOperatorBits[6] - g_brakeCenterRaw;
    if (d != 0) {
        v = (float)d / (float)g_brakeRange;
    }
    if (v < 0.0f) {
        v = 0.0f;
    } else if (v > 1.0f) {
        v = 1.0f;
    }
    mBrake = v;

    bits = 0;
    prev = g_jvsPlayerButtons[mPort * 4];
    for (i = 0; i < 5; i++) {
        if (prev & kRawGameMap_Raw0[i].mask) {
            bits |= kRawGameMap_Raw0[i].bit;
        }
    }

    if (g_backupData.itemButton2000 == 1) {
        if (mPrev & 0x4000) {
            mRepeatA = 0x12;
        } else if (mRepeatA != 0) {
            mRepeatA--;
            if (bits & 0x4000) {
                bits &= ~0x4000;
            }
        }
    } else {
        bits &= ~0x4000;
    }

    if (g_backupData.itemButton400 == 1) {
        if (mPrev & 0x8000) {
            mRepeatB = 0x12;
        } else if (mRepeatB != 0) {
            mRepeatB--;
            if (bits & 0x8000) {
                bits &= ~0x8000;
            }
        }
    } else {
        bits &= ~0x8000;
    }

    if (mBrake > 0.7f && (bits & 1)) {
        bits |= 0x80;
        bits &= ~1;
    }
    op = g_jvsOperatorBits[0];
    if (op & 0x4080) {
        bits |= 0x1000;
    }
    if ((op & 0x8000) || (g_jvsPlayerButtons[mPort * 4] & 0x40)) {
        bits |= 0x800;
    }
    if (mAccelerator > 0.7f) {
        bits |= 0x100;
    }
    if (mBrake > 0.7f) {
        bits |= 0x200;
    }
    if (mSteering > 0.6f) {
        bits |= 0x20;
    } else if (mSteering < -0.6f) {
        bits |= 0x10;
    }
    prev = mPrev;
    mPrev = bits;
    mPressed = bits & (bits ^ prev);
    mHeld = bits;
}

float clInputJAMMA::GetSteering() { return mSteering; }
float clInputJAMMA::GetAccelerator() { return mAccelerator; }
float clInputJAMMA::GetBrake() { return mBrake; }
unsigned char clInputJAMMA::IsPressed(unsigned int mask) { return (mask & mPressed) != 0; }
unsigned char clInputJAMMA::IsHeld(unsigned int mask) { return (mask & mHeld) != 0; }
unsigned int clInputJAMMA::GetPressed(unsigned int mask) { return mPressed & mask; }
unsigned int clInputJAMMA::GetHeld(unsigned int mask) { return mHeld & mask; }
