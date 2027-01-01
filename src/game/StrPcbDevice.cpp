/* StrPcb: the steering wheel board (force feedback). */
#include "game/Clamp.h"
#include "game/StrPcbDevice.h"

#include <dolphin/os.h>
#include "game/types/Stopwatch.h"
#include "game/types/operator_new.h"
#include "game/types/mem_fns.h"
#include "game/BootDispatcher.h"
#include "triforce/amuart.h"
#include "game/types/BackupData.h"
#include "game/types/str_fns.h"
#include <dolphin/os/OSTime.h>
#include "game/acLib.h"
#include "triforce/amjvs_stats.h"
#include "triforce/jvsboot.h"
extern "C" {

extern u8 g_strPcbRespBuf[3];
extern int g_strPcbRespLen;
}

extern "C" StrPcb *g_strPcbInstance;

/* The two tick stamps are stopwatches: global objects of a class with a
 * destructor, which the file's static initializer registers for destruction at
 * exit. */
extern "C" {
extern Stopwatch g_strPcbLastOutputTick;
extern Stopwatch g_strPcbLastResponseTick;

extern u8 g_strPcbOutputPacket[0xC];
extern u8 g_strPcbRxLog[0x24];
/* triforce/amjvs.h returns unsigned char here; with the header the code
 * changes. */
extern long AmJvs_GetNodeCount();
extern void AmJvs_GetErrorStats(long node, JvsStats *status); /* see AmJvs_GetNodeCount */
extern int AmJvs_SetGpOut(long node, unsigned char n, u8 *data);
/* The output bits (STRPCB_OUT_CABINET) that give the cabinet number (options.cabinet
 * 1 to 4, index 0 to 3), set by StateTick 20 seconds after
 * BeginCabinetIdOutput. */
const int g_strPcbCabinetIdBits[4] = { 0x10, 0x50, 0x30, 0x70 };
/* Output scale of the three intensity settings (weak, normal, strong). */
const float g_strPcbIntensityScales[3] = { 0.0f, 0.5f, 1.0f };
/* The class part: constructor, destructor and accessors. */
} /* extern "C" */
/* The rx/tx/control buffers are owned here: the StrPcb constructor addresses
 * them all from one base register, which MWCC only does for data defined in
 * the same TU. */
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

static void DrainUart();

inline StrPcb::~StrPcb() {
    WaitUntilRunning();
    AmUart_Close0();
}

void StrPcb_EnsureInstance()
{
    if (g_strPcbInstance == 0) {
        g_strPcbInstance = new StrPcb(STRPCB_POS_CENTER);
    }
}

void StrPcb_Shutdown()
{
    delete g_strPcbInstance;
    g_strPcbInstance = 0;
}

StrPcb *StrPcb_GetInstance()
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

/* Sets up the steering board's state and packets (wheel centred at STRPCB_POS_CENTER,
 * no force, damper or vibration), opens its UART, waits one second and
 * drains what the board sent. */
StrPcb::StrPcb(int target) : buffer(new int) {
    SetIntensityMode(1);
    positionTarget = target;
    position = STRPCB_POS_CENTER;
    committedPosition = STRPCB_POS_CENTER;
    positionOffset = 0;
    receivedPosData = STRPCB_POS_CENTER;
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
    linkState = STRPCB_RUNNING;
    forceLevel = 0;
    damperLevel = 0;
    gain = 0.0f;
    gainStep = 0.0f;
    ClearTransient();
    cabinetIdState = CABINETID_IDLE;
    cabinetIdTimer = 0.0f;
    cabinetIdBits = 0;
    for (int i = 0; i < 3; i++) {
        errorCode[i] = 0;
    }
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
    for (int i = 0; i < 20; i++) {
        long count;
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
    cabinetIdState = CABINETID_START;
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
    return cabinetIdState == CABINETID_DONE;
}

void StrPcb::SetPositionTarget(short target) {
    dirty = 1;
    positionTarget = target & STRPCB_POS_MAX;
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

void StrPcb::SetVibrationLevel(signed char value) {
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

/* StrPcb command / status setters. */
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
    SetForceLevel(45);
    SetDamperLevel(20);
    SetVibrationLevel(0);
    SetPositionOffset(0);
    ClearTransient();
}

inline void StrPcb::ForceRun() {
    if (linkState != STRPCB_READY) {
        linkState = STRPCB_STARTING;
    }
    status |= STRPCB_OUT_RUN;
    gainStep = 1.0f / 60.0f;
    g_strPcbLastResponseTick.m_start = OSGetTick();
    SetNeutralCommands();
}

void StrPcb::ForceRunNeutral() {
    ForceRun();
}

inline void StrPcb::ResetNeutralDefault() {
    gainStep = -(1.0f / 60.0f);
    SetNeutralCommands();
}

void StrPcb::ResetCommandsNeutralDefault() {
    ResetNeutralDefault();
}

int StrPcb::RunAndWaitIdle() {
    if (intensityMode == 0) {
        return 1;
    }
    if (linkState == STRPCB_ERROR) {
        return 0;
    }
    ForceRun();
    return WaitForLinkState(STRPCB_READY);
}

/* Built with GC/1.3: under 1.3.2 the pcb/timeout callee-saved registers come
 * out swapped. The error check compares the code bytes as int (target cmpwi),
 * so the TU keeps its own copy of the header inline.
 * Puts the wheel in neutral and waits until the board runs (STRPCB_RUNNING);
 * 1 at once when it runs already or there is no wheel board, 0 on an error. */
int StrPcb::WaitUntilRunning() {
    if (intensityMode == 0) {
        return 1;
    }
    if (linkState == STRPCB_ERROR) {
        return 0;
    }
    if (IsRunning()) {
        return 1;
    }
    ResetNeutralDefault();
    return WaitForLinkState(STRPCB_RUNNING);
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
        gainStep = 1.0f / 60.0f;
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
        gainStep = -(1.0f / 60.0f);
    }
    ClearTransient();
}

const char *StrPcb::GetErrorCodeString() {
    const char *code = (const char *)errorCode;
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
    if (errorCode[0] == 'E' && (errorCode[1] != '0' || errorCode[2] != '0')) {
        return 1;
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
    return linkState == STRPCB_READY;
}

inline u8 StrPcb::IsRunning() {
    return linkState == STRPCB_RUNNING;
}

/* Each frame after BeginTimedNeutral: retries ForceRun once a second until
 * the board is ready, then keeps it at the neutral defaults; after 3600
 * frames without an answer it sets the error (STRPCB_TICK_ERROR). */
int StrPcb::TimerTick() {
    if (intensityMode == 0) {
        return STRPCB_TICK_READY;
    }
    if (neutralTimeout-- <= 0) {
        linkState = STRPCB_ERROR;
        stickyError = 1;
        return STRPCB_TICK_ERROR;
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
            return STRPCB_TICK_READY;
        }
    }
    return STRPCB_TICK_WAIT;
}

inline void StrPcb::SetCommError() {
    stickyError = 1;
    linkState = STRPCB_ERROR;
}

inline void StrPcb::SendPacket(u8 *data, int len) {
    for (int i = 0; i < len; i++) {
        if (AmUart_PutByte(0, data[i]) != 0) {
            SetCommError();
            break;
        }
    }
}

/* Each frame: steps the position, plays the shake or pulse, ramps the gain,
 * fills and sends the 10-byte command packet, then reads the answers. */
void StrPcb::OutputTick() {
    if (linkState == STRPCB_ERROR || stickyError == 1) {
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
    int delta = Saturate<int>(positionTarget + positionOffset, 0, STRPCB_POS_MAX);
    delta = Saturate<int>(delta - position, -96.0f * gain, 96.0f * gain);
    if (IsRunning()) {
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
    if (IsIdle()) {
        gain += gainStep;
        if (gainStep < 0.0f && gain <= 0.0f) {
            status &= ~STRPCB_OUT_RUN;
            linkState = STRPCB_STARTING;
        }
    }
    if (IsRunning()) {
        status &= ~STRPCB_OUT_RUN;
    }
    gain = Saturate<float>(gain, 0.0f, 1.0f);
    g_strPcbOutputPacket[4] = forceLevel * gain * intensityScale;
    if (intensityScale <= 0.0f) {
        g_strPcbOutputPacket[6] = 0;
    } else {
        g_strPcbOutputPacket[6] = damperLevel * gain;
    }
    g_strPcbOutputPacket[8] = vibrationLevel * gain * intensityScale;
    StateTick();
    if (linkState != STRPCB_ERROR && dirty != 0) {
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
 * an unknown one; 60 s without an answer was meant to be a communication
 * error, but the 32-bit tick arithmetic starts again every 13.3 s
 * (docs/notes/original_bugs.md). */
void StrPcb::InputTick() {
    long count;

    if (linkState == STRPCB_ERROR) {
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
        receivedPosData = STRPCB_POS_CENTER;
        return 1;
    }
    if (resp[0] == 'C') {
        if (resp[1] == '0' && resp[2] == '1') {
            linkState = STRPCB_READY;
            position = STRPCB_POS_CENTER;
            committedPosition = STRPCB_POS_CENTER;
            return 1;
        }
        if (resp[1] == '0' && resp[2] == '6') {
            linkState = STRPCB_RUNNING;
            position = STRPCB_POS_CENTER;
            committedPosition = STRPCB_POS_CENTER;
            return 1;
        }
        sprintf(badCMsg, "strpcb result code is %c%c%c\n", resp[0], resp[1], resp[2]);
        return 0;
    }
    if (resp[0] == 'E') {
        sprintf(errorMsg, "strpcb(e) result code is %c%c%c\n", resp[0], resp[1], resp[2]);
        if (resp[1] != '0' || resp[2] != '0') {
            for (int i = 0; i < 3; i++) {
                errorCode[i] = resp[i];
            }
        }
        if (resp[1] == '0') {
            switch (resp[2]) {
            case '0':
                linkState = STRPCB_READY;
                position = STRPCB_POS_CENTER;
                committedPosition = STRPCB_POS_CENTER;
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
        if (resp[1] == '1') {
            switch (resp[2]) {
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
        if (resp[1] == '2') {
            switch (resp[2]) {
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
    if (resp[0] == 'H') {
        receivedPosData = (resp[1] << 8) | resp[2];
        positionAck = 1;
        return 1;
    }
    sprintf(unknownMsg, "strpcb result code is %c%c%c\n", resp[0], resp[1], resp[2]);
    return 0;
}

/*
 * StrPcb serial protocol ticks: StrPcb::StateTick, StrPcb::ParseResponse,
 * StrPcb::InputTick, StrPcb::OutputTick, StrPcb::TimerTick.
 */
void StrPcb::StateTick() {
    JvsStats chanStatus;

    if (linkState == STRPCB_ERROR) {
        status &= ~STRPCB_OUT_RUN;
    }
    if (cabinetIdState == CABINETID_START) {
        cabinetIdTimer = 20.0f;
        cabinetIdState = CABINETID_WAIT;
    } else if (cabinetIdState == CABINETID_WAIT) {
        cabinetIdTimer -= 1.0f / 60.0f;
        if (cabinetIdTimer <= 0.0f) {
            cabinetIdState = CABINETID_ON;
            cabinetIdTimer = 20.0f;
            status |= cabinetIdBits;
        }
    } else if (cabinetIdState == CABINETID_ON) {
        cabinetIdTimer -= 1.0f / 60.0f;
        if (cabinetIdTimer <= 0.0f) {
            cabinetIdState = CABINETID_DONE;
        }
    }
    if (intensityMode == 0) {
        status &= ~STRPCB_OUT_RUN;
    }
    statusSent = status;
    long node = AmJvs_GetNodeCount();
    AmJvs_GetErrorStats(node, &chanStatus);
    if (AmJvs_SetGpOut(node, 1, &status) != 0 || chanStatus.streak >= 10) {
        commError = 1;
        SetCommError();
        g_strPcbRespBuf[0] = 'E';
        g_strPcbRespBuf[1] = '2';
        g_strPcbRespBuf[2] = '0';
        memcpy(errorCode, g_strPcbRespBuf, 3);
    }
}
