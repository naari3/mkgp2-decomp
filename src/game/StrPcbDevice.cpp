/* StrPcb: the steering wheel board (force feedback). */
#include "game/Clamp.h"
#include "game/StrPcbDevice.h"

#include <dolphin/os.h>
extern "C" {
#include "game/types/mem_fns.h"
#include "game/BootDispatcher.h"
#include "triforce/amuart.h"

extern u8 g_strPcbRespBuf[3];
extern int g_strPcbRespLen;
}

#include "game/types/Stopwatch.h"

#include "game/types/operator_new.h"

extern "C" StrPcb *g_strPcbInstance;

/* The two tick stamps (.sbss 0x806D1008/0x806D100C) are stopwatches: global
 * objects of a class with a destructor, which the file's static initializer
 * registers for destruction at exit. */
extern "C" {
extern Stopwatch g_strPcbLastOutputTick;
extern Stopwatch g_strPcbLastResponseTick;
}

extern "C" {
#include "game/types/BackupData.h"
struct StrPcbChanStatus {
    int word0;
    int word4;
    int word8;
    int errorCount;
};
extern u8 g_strPcbOutputPacket[0xC];
extern u8 g_strPcbRxLog[0x24];
/* triforce/amjvs.h returns unsigned char here and takes struct JvsStats
 * (amjvs_internal.h, the layout of StrPcbChanStatus); with the header the
 * code changes (12-27). */
extern long AmJvs_GetNodeCount();
extern void AmJvs_GetErrorStats(long node, StrPcbChanStatus *status); /* see AmJvs_GetNodeCount */
extern int AmJvs_SetGpOut(long node, unsigned char n, u8 *data);
#include "game/types/str_fns.h"
#include "game/os_time.h"
/* The output bits (status 0x70) that give the cabinet number (options.cabinet
 * 1 to 4, index 0 to 3), set by StateTick 20 seconds after
 * BeginCabinetIdOutput. */
const int g_strPcbCabinetIdBits[4] = { 16, 80, 48, 112 };
/* Output scale of the three intensity settings (weak, normal, strong). */
const float g_strPcbIntensityScales[3] = { 0.0f, 0.5f, 1.0f };
#include "game/acLib.h"
#include "triforce/jvsboot.h"
/* The class part: constructor, destructor and accessors. */


} /* extern "C" */
/* The rx/tx/control buffers are owned here (.bss 0x80598100..0x80598530):
 * the StrPcb constructor addresses them all from one base register, which MWCC only
 * does for data defined in the same TU. */
extern "C" {
u8 g_strPcbUartTxBuf[0x200]; /* AmUart_Open0: the send buffer */
u8 g_strPcbUartRxBuf[0x200]; /* AmUart_Open0: the receive ring (jvsio ring 0) */
u8 g_strPcbOutputPacket[0xC];
u8 g_strPcbRxLog[0x24];
int g_strPcbRxLogPos;
int g_strPcbRxLogTickStart;
u8 g_strPcbRespBuf[3];
int g_strPcbRespLen;
Stopwatch g_strPcbLastOutputTick;
Stopwatch g_strPcbLastResponseTick;
StrPcb *g_strPcbInstance;
}
extern "C" {

} /* extern "C" */

extern "C" {

} /* extern "C" */

static void DrainUart();

inline StrPcb::~StrPcb() {
    WaitForState1();
    AmUart_Close0();
}

extern "C" void StrPcb_EnsureInstance()
{
    if (g_strPcbInstance == 0) {
        g_strPcbInstance = new StrPcb(0x1FF);
    }
}

extern "C" void StrPcb_Shutdown()
{
    delete g_strPcbInstance;
    g_strPcbInstance = 0;
}

extern "C" StrPcb *StrPcb_GetInstance()
{
    return g_strPcbInstance;
}

inline void StrPcb::ClearTransient() {
    shakeLevel = 0;
    shakeFrames = 0;
    shakePeriod = 0;
    pulseLevel = 0;
    pulseFrames = 0;
}

/* Sets up the steering board's state and packets (wheel centred at 0x1FF,
 * no force, damper or vibration), opens its UART, waits one second and
 * drains what the board sent. */
StrPcb::StrPcb(int target) : buffer(new int) {
    SetIntensityMode(1);
    positionTarget = target;
    position = 0x1FF;
    committedPosition = 0x1FF;
    positionOffset = 0;
    receivedPosData = 0x1FF;
    memset(&g_strPcbOutputPacket[0], 0, 4);
    memset(&g_strPcbRxLog[0], 0, 4);
    memset(g_strPcbUartRxBuf, 0, 4);
    memset(g_strPcbUartTxBuf, 0, 4);
    memset(g_strPcbRespBuf, 0, 3);
    memset(this, 0, 3);
    flags.bit40 = 0;
    flags.bit20 = 0;
    flags.bit10 = 0;
    flags.bit08 = 0;
    flags.low = 0;
    flags.id = 0x35;
    flags.bit01 = 0;
    g_strPcbRespLen = 0;
    g_strPcbOutputPacket[0] = 0xFF;
    g_strPcbOutputPacket[1] = 0xFF;
    g_strPcbOutputPacket[5] = 0;
    g_strPcbOutputPacket[7] = 0;
    g_strPcbOutputPacket[9] = 0;
    SetPositionTarget(positionTarget);
    SetForceLevel(0);
    SetDamperLevel(0);
    SetVibrationLevel(0);
    dirty = 0;
    status = 0;
    statusSent = 0;
    commError = 0;
    positionAck = 1;
    linkState = 1;
    forceLevel = 0;
    damperLevel = 0;
    gain = 0.0f;
    gainStep = 0.0f;
    ClearTransient();
    cabinetIdState = 0;
    cabinetIdTimer = 0.0f;
    cabinetIdBits = 0;
    errorCode[0] = 0;
    errorCode[1] = 0;
    errorCode[2] = 0;
    stickyError = 0;
    AmUart_Open0(g_strPcbUartRxBuf, 0x200, g_strPcbUartTxBuf, 0x200,
                 (u8 *)&flags); /* Open0 copies its 3 settings bytes from flags */
    {
        Stopwatch sw;
        sw.Start();
        while ((sw.ElapsedSeconds() >= 1.0f) == 0) {
        }
    }
    DrainUart();
}

void StrPcb::DrainInputBuffer() {
    AcLib_Update();
    Jvs_SendMainBoardId();
    DrainUart();
    g_strPcbLastOutputTick.m_start = OSGetTick();
}

/* Throws away what the UART has received. */
static void DrainUart() {
    long count;
    for (int i = 0; i < 20; i++) {
        if (AmUart_GetRxCount(0, &count) == 0 && count > 0) {
            while (count-- > 0) {
                AmUart_GetByte(0);
            }
        }
    }
}

/* Boot (BootDispatcher): after 20 seconds StateTick adds the cabinet number
 * (0 to 3) to the JVS outputs; 20 seconds later IsCabinetIdOutputDone. */
void StrPcb::BeginCabinetIdOutput(int cabinet) {
    cabinetIdBits = g_strPcbCabinetIdBits[cabinet];
    cabinetIdState = 1;
}

void StrPcb::SetIntensityMode(int mode) {
    int m = Clamp<int>(mode, 0, 2);
    intensityMode = m;
    intensityScale = g_strPcbIntensityScales[m];
}

float StrPcb::GetIntensityScale() {
    return intensityScale;
}

/* 1 once the cabinet number has been on the outputs for 20 seconds: the
 * camera test waits for it ("CAMERA IP INITIALIZE WAIT"), and so does the
 * boot camera check before NamCam_Init. */
u8 StrPcb::IsCabinetIdOutputDone() {
    return cabinetIdState == 4;
}

void StrPcb::SetPositionTarget(short target) {
    dirty = 1;
    positionTarget = target & 0x3FF;
}

int StrPcb::GetReceivedPosData() {
    return receivedPosData;
}

void StrPcb::SetPositionOffset(int value) {
    dirty = 1;
    positionOffset = value;
}

void StrPcb::SetForceLevel(u8 value) {
    dirty = 1;
    forceLevel = value;
}

void StrPcb::SetDamperLevel(u8 value) {
    dirty = 1;
    damperLevel = value;
}

void StrPcb::SetVibrationLevel(u8 value) {
    dirty = 1;
    vibrationLevel = value;
}

/* Shake the wheel for `frames` frames, period `period`; the level is
 * stored times 127 (car.cpp also passes -1). */
void StrPcb::StartShake(int frames, int period, float level) {
    shakeLevel = 127.0f * level;
    shakeFrames = frames;
    shakePeriod = period;
}

/*
 * StrPcb command / status setters, 0x80037E08..0x80038288.
 *
 * Absorbs the former single-function TUs StrPcb_SetTimer3c40.c,
 * StrPcb_SetTimer3034_38.c and StrPcb_BeginEffect.c.
 */
/* One pulse on the wheel: the level times 127, lasting `frames` frames. */
void StrPcb::StartPulse(float level, int frames) {
    pulseLevel = 127.0f * level;
    pulseFrames = frames;
}

void StrPcb::SetStatusBits(u8 bits, u8 force) {
    if (!force && (bits & STRPCB_LAMP_BLUE) && g_backupData.panel.itemButtonBlue == 0) {
        bits &= ~STRPCB_LAMP_BLUE;
    }
    if (!force && (bits & STRPCB_LAMP_RED) && g_backupData.panel.itemButtonRed == 0) {
        bits &= ~STRPCB_LAMP_RED;
    }
    status |= bits;
}

void StrPcb::ClearStatusBits(u8 bits) {
    status &= ~bits;
}

inline void StrPcb::SetNeutralCommands() {
    SetForceLevel(0x2D);
    SetDamperLevel(0x14);
    SetVibrationLevel(0);
    SetPositionOffset(0);
    ClearTransient();
}

inline void StrPcb::ForceRun() {
    if (linkState != 0) {
        linkState = 3;
    }
    status |= 0x80;
    gainStep = 0.016666668f;
    g_strPcbLastResponseTick.m_start = OSGetTick();
    SetNeutralCommands();
}

void StrPcb::ForceRunNeutral() {
    ForceRun();
}

inline void StrPcb::ResetNeutralDefault() {
    gainStep = (-0.016666668f);
    SetNeutralCommands();
}

void StrPcb::ResetCommandsNeutralDefault() {
    ResetNeutralDefault();
}

int StrPcb::RunAndWaitIdle() {
    if (intensityMode == 0) {
        return 1;
    }
    if (linkState == 4) {
        return 0;
    }
    ForceRun();
    return WaitForLinkState(0);
}

/*
 * StrPcb::WaitForState1 @ 0x80037CC0 (0x148).
 *
 * Built with GC/1.3: under 1.3.2 the pcb/timeout callee-saved registers
 * come out swapped. The error check compares the code bytes as int
 * (target cmpwi), so the TU keeps its own copy of the header inline.
 */
int StrPcb::WaitForState1() {
    if (intensityMode == 0) {
        return 1;
    }
    if (linkState == 4) {
        return 0;
    }
    if (linkState == 1) {
        return 1;
    }
    ResetNeutralDefault();
    return WaitForLinkState(1);
}

/* Runs frames until the link reaches the state: 0 on an error or after 3600
 * frames, which leaves the error set. */
int StrPcb::WaitForLinkState(int state) {
    int timeout = 3600;
    while (linkState != state) {
        Frame_PostDrawOverlay();
        Frame_UpdatePerFrameState();
        if (commError == 1 || HasError() == 1) {
            return 0;
        }
        if (timeout-- < 0) {
            SetCommError();
            return 0;
        }
    }
    return 1;
}

void StrPcb::ResetCommandsNeutral(u8 resetValues) {
    SetNeutralCommands();
    if (resetValues == 1) {
        gain = 0.0f;
        gainStep = 0.016666668f;
    }
    ClearTransient();
}

/* Zeroes force, damper, vibration and the position offset (marking them to
 * send); with resetValues 1 also fades the gain down from 1 over 60 frames. */
void StrPcb::ResetCommandsZero(u8 resetValues) {
    SetForceLevel(0);
    SetDamperLevel(0);
    SetVibrationLevel(0);
    SetPositionOffset(0);
    ClearTransient();
    if (resetValues == 1) {
        gain = 1.0f;
        gainStep = -0.016666668f;
    }
    ClearTransient();
}

char *StrPcb::GetErrorCodeString() {
    char *code = (char *)errorCode;
    if (stickyError == 0) {
        return "";
    }
    if (code[0] == 'E') {
        return code;
    }
    return "E20";
}

u8 StrPcb::GetCommErrorFlag() {
    return commError;
}

u8 StrPcb::HasError() {
    if (errorCode[0] == 'E') {
        if (errorCode[1] != '0' || errorCode[2] != '0') {
            return 1;
        }
    }
    return stickyError;
}

void StrPcb::BeginTimedNeutral() {
    if (intensityMode != 0) {
        neutralDone = 0;
        neutralTimeout = 3600;
        ForceRun();
    }
}

inline u8 StrPcb::IsIdle() {
    return linkState == 0;
}

inline u8 StrPcb::IsRunning() {
    return linkState == 1;
}

/* Each frame after BeginTimedNeutral: retries ForceRun once a second until
 * the board is ready, then keeps it at the neutral defaults; after 3600
 * frames without an answer it sets the error. Returns 2 on that error, 1
 * without a board or once ready with linkState 1, else 0. */
int StrPcb::TimerTick() {
    if (intensityMode == 0) {
        return 1;
    }
    if (neutralTimeout-- <= 0) {
        linkState = 4;
        stickyError = 1;
        return 2;
    }
    if (neutralDone == 0) {
        if (neutralTimeout % 60 == 1) {
            ForceRun();
        } else if (IsIdle() == 1) {
            neutralDone = 1;
            neutralTimeout = 3600;
            ResetNeutralDefault();
        }
    } else {
        if (neutralTimeout % 60 == 0 && IsIdle() == 1) {
            ResetNeutralDefault();
        }
        if (IsRunning() == 1) {
            return 1;
        }
    }
    return 0;
}

inline void StrPcb::SetCommError() {
    stickyError = 1;
    linkState = 4;
}

inline void StrPcb::SendPacket(u8 *data, int len) {
    int i;

    for (i = 0; i < len; i++) {
        if (AmUart_PutByte(0, data[i]) != 0) {
            SetCommError();
            break;
        }
    }
}

/* Each frame: steps the position, plays the shake or pulse, ramps the gain,
 * fills and sends the 10-byte command packet, then reads the answers. */
void StrPcb::OutputTick() {
    int delta;

    if (linkState == 4 || stickyError == 1) {
        StateTick();
        return;
    }
    if (positionAck == 0) {
        position = committedPosition;
    } else {
        committedPosition = position;
    }
    positionAck = 0;
    g_strPcbLastOutputTick.m_start = OSGetTick();
    delta = Saturate<int>(positionTarget + positionOffset, 0, 0x3FF);
    delta = Saturate<int>(delta - position, -96.0f * gain, 96.0f * gain);
    if (linkState == 1) {
        delta = 0;
    }
    position += delta;
    g_strPcbOutputPacket[2] = position;
    g_strPcbOutputPacket[3] = (position >> 8) & 0x3F;
    if (shakeFrames > 0) {
        shakeFrames--;
        if (shakeFrames % shakePeriod == 0) {
            shakeLevel = -shakeLevel;
        }
        SetVibrationLevel(shakeLevel);
        pulseFrames = 0;
        if (shakeFrames <= 0) {
            SetVibrationLevel(0);
        }
    } else if (pulseFrames > 0) {
        pulseFrames--;
        SetVibrationLevel(pulseLevel);
        if (pulseFrames <= 0) {
            SetVibrationLevel(0);
        }
    }
    if (linkState == 0) {
        gain += gainStep;
        if (gainStep < 0.0f && gain <= 0.0f) {
            status &= 0x7F;
            linkState = 3;
        }
    }
    if (linkState == 1) {
        status &= 0x7F;
    }
    gain = Saturate<float>(gain, 0.0f, 1.0f);
    g_strPcbOutputPacket[4] = intensityScale * (forceLevel * gain);
    if (intensityScale <= 0.0f) {
        g_strPcbOutputPacket[6] = 0;
    } else {
        g_strPcbOutputPacket[6] = damperLevel * gain;
    }
    g_strPcbOutputPacket[8] = intensityScale * ((signed char)vibrationLevel * gain);
    StateTick();
    if (linkState != 4 && dirty != 0) {
        SendPacket(g_strPcbOutputPacket, 10);
    }
    if (intensityMode != 0) {
        InputTick();
    }
}

static u8 StrPcb_ResponseTimedOut() {
    if ((float)OSTicksToMicroseconds(OSGetTick() - g_strPcbLastResponseTick.m_start) / 1000000.0f >= 60.0f) {
        return 1;
    }
    return 0;
}

/* Reads the serial bytes and parses each 3-byte answer, sliding one byte on
 * an unknown one; 60 s without an answer is a communication error. */
void StrPcb::InputTick() {
    long count;

    if (linkState == 4) {
        return;
    }
    g_strPcbRxLogTickStart = g_strPcbRxLogPos;
    if (AmUart_GetRxCount(0, &count) == 0) {
        if (count > 0) {
            while (count-- > 0) {
                u8 c = AmUart_GetByte(0);

                g_strPcbRxLog[g_strPcbRxLogPos++] = c;
                g_strPcbRespBuf[g_strPcbRespLen++] = c;
                if (g_strPcbRespLen >= 3) {
                    if (ParseResponse(g_strPcbRespBuf) == 1) {
                        g_strPcbRespLen = 0;
                        g_strPcbLastResponseTick.m_start = OSGetTick();
                    } else {
                        memmove(g_strPcbRespBuf, g_strPcbRespBuf + 1, 2);
                        if (intensityMode == 0) {
                            g_strPcbRespBuf[0] = 'H';
                            g_strPcbRespBuf[1] = '0';
                            g_strPcbRespBuf[2] = '0';
                        }
                        g_strPcbRespLen--;
                    }
                }
                if (g_strPcbRxLogPos >= 0x24) {
                    g_strPcbRxLogPos = 0;
                }
            }
        } else if (count < 0) {
            SetCommError();
        }
    } else {
        SetCommError();
    }
    if (StrPcb_ResponseTimedOut() == 1) {
        SetCommError();
    }
}

/* One 3-byte answer: C01 / C06 (ready / position held), Exx (E00 ready,
 * anything else an error, kept in errorCode), Hxx (the position data).
 * Returns 1 if it was understood. The messages are formatted and never
 * printed. */
u8 StrPcb::ParseResponse(const u8 *resp) {
    char badCMsg[0x100];
    char errorMsg[0x100];
    char badE0Msg[0x100];
    char badE1Msg[0x100];
    char badE2Msg[0x100];
    char unknownMsg[0x100];

    if (intensityMode == 0) {
        receivedPosData = 0x1FF;
        return 1;
    }
    if ((int)resp[0] == 'C') {
        if ((int)resp[1] == '0' && (int)resp[2] == '1') {
            linkState = 0;
            position = 0x1FF;
            committedPosition = 0x1FF;
            return 1;
        }
        if ((int)resp[1] == '0' && (int)resp[2] == '6') {
            linkState = 1;
            position = 0x1FF;
            committedPosition = 0x1FF;
            return 1;
        }
        sprintf(badCMsg, "strpcb result code is %c%c%c\n", resp[0], resp[1], resp[2]);
        return 0;
    }
    if ((int)resp[0] == 'E') {
        sprintf(errorMsg, "strpcb(e) result code is %c%c%c\n", resp[0], resp[1], resp[2]);
        if ((int)resp[1] != '0' || (int)resp[2] != '0') {
            int i;
            for (i = 0; i < 3; i++) {
                errorCode[i] = resp[i];
            }
        }
        if ((int)resp[1] == '0') {
            switch ((int)resp[2]) {
            case '0':
                linkState = 0;
                position = 0x1FF;
                committedPosition = 0x1FF;
                break;
            case '2':
            case '3':
            case '4':
            case '5':
            case '7':
            case '8':
                SetCommError();
                break;
            case '1':
            case '6':
            default:
                sprintf(badE0Msg, "strpcb result code is %c%c%c\n", resp[0], resp[1], resp[2]);
                SetCommError();
                return 0;
            }
            return 1;
        }
        if ((int)resp[1] == '1') {
            switch ((int)resp[2]) {
            case '0':
            case '1':
            case '2':
            case '3':
            case '4':
                SetCommError();
                break;
            default:
                sprintf(badE1Msg, "strpcb result code is %c%c%c\n", resp[0], resp[1], resp[2]);
                SetCommError();
                return 0;
            }
            return 1;
        }
        if ((int)resp[1] == '2') {
            switch ((int)resp[2]) {
            case '0':
                SetCommError();
                break;
            default:
                sprintf(badE2Msg, "strpcb result code is %c%c%c\n", resp[0], resp[1], resp[2]);
                SetCommError();
                return 0;
            }
            return 1;
        }
        return 0;
    }
    if ((int)resp[0] == 'H') {
        receivedPosData = (resp[1] << 8) | resp[2];
        positionAck = 1;
        return 1;
    }
    sprintf(unknownMsg, "strpcb result code is %c%c%c\n", resp[0], resp[1], resp[2]);
    return 0;
}

/*
 * StrPcb serial protocol ticks, 0x80036E7C..0x80037AB0:
 * StrPcb::StateTick, StrPcb::ParseResponse, StrPcb::InputTick,
 * StrPcb::OutputTick, StrPcb::TimerTick.
 */
void StrPcb::StateTick() {
    StrPcbChanStatus chanStatus;
    long node;

    if (linkState == 4) {
        status &= 0x7F;
    }
    if (cabinetIdState == 1) {
        cabinetIdTimer = 20.0f;
        cabinetIdState = 2;
    } else if (cabinetIdState == 2) {
        cabinetIdTimer -= 0.016666668f;
        if (cabinetIdTimer <= 0.0f) {
            cabinetIdState = 3;
            cabinetIdTimer = 20.0f;
            status |= cabinetIdBits;
        }
    } else if (cabinetIdState == 3) {
        cabinetIdTimer -= 0.016666668f;
        if (cabinetIdTimer <= 0.0f) {
            cabinetIdState = 4;
        }
    }
    if (intensityMode == 0) {
        status &= 0x7F;
    }
    statusSent = status;
    node = AmJvs_GetNodeCount();
    AmJvs_GetErrorStats(node, &chanStatus);
    if (AmJvs_SetGpOut(node, 1, &status) != 0 || chanStatus.errorCount >= 10) {
        commError = 1;
        SetCommError();
        g_strPcbRespBuf[0] = 'E';
        g_strPcbRespBuf[1] = '2';
        g_strPcbRespBuf[2] = '0';
        memcpy(errorCode, g_strPcbRespBuf, 3);
    }
}
