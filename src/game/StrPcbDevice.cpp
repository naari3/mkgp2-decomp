/* StrPcb: the steering wheel board (force feedback). */
#include "game/StrPcbDevice.h"

extern "C" {
unsigned int OSGetTick(void);
#include "game/types/mem_fns.h"
#include "game/BootDispatcher.h"
void AmUart_Open0(u8 *tx, int txSize, u8 *rx, int rxSize, void *owner);
void AmUart_Close0(void);
int AmUart_GetRxCount(int chan, int *count);
unsigned char AmUart_GetByte(int chan);

extern u8 g_strPcbRespBuf[3];
extern int g_strPcbRespLen;
}

#include "game/types/Stopwatch.h"

void *operator new(size_t size);

extern "C" StrPcb *g_strPcbInstance;

/* The two tick stamps (.sbss 0x806D1008/0x806D100C) are stopwatches: global
 * objects of a class with a destructor, which the file's static initializer
 * registers for destruction at exit. */
extern "C" {
extern Stopwatch g_strPcbLastOutputTick;
extern Stopwatch g_strPcbLastResponseTick;
}

inline void StrPcb::ClearTransient()
{
    shakeLevel = 0;
    shakeFrames = 0;
    shakePeriod = 0;
    pulseLevel = 0;
    pulseFrames = 0;
}

inline void StrPcb::SetNeutralCommands()
{
    dirty = 1; forceLevel = 0x2D;
    dirty = 1; damperLevel = 0x14;
    dirty = 1; vibrationLevel = 0;
    dirty = 1; positionOffset = 0;
    ClearTransient();
}

inline void StrPcb::ResetNeutralDefault()
{
    gainStep = (-0.016666668f);
    SetNeutralCommands();
}

inline void StrPcb::ForceRun()
{
    if (linkState != 0) {
        linkState = 3;
    }
    status |= 0x80;
    gainStep = 0.016666668f;
    g_strPcbLastResponseTick.m_start = OSGetTick();
    SetNeutralCommands();
}

extern "C" {
#include "game/types/BackupData.h"
typedef struct StrPcbChanStatus {
    int word0;
    int word4;
    int word8;
    int errorCount;
} StrPcbChanStatus;
extern u8 g_strPcbOutputPacket[0xC];
extern u8 g_strPcbRxLog[0x24];
/* triforce/amjvs.h returns unsigned char here and takes struct JvsStats
 * (amjvs_internal.h, the layout of StrPcbChanStatus); with the header the
 * code changes (12-27). */
extern long AmJvs_GetNodeCount(void);
extern void AmJvs_GetErrorStats(long node, StrPcbChanStatus *status); /* see AmJvs_GetNodeCount */
extern int AmJvs_SetGpOut(long node, unsigned char n, u8 *data);
#include "game/types/str_fns.h"
/* triforce/amuart.h declares it as long (long, unsigned char); this unit's int (int, u8) view */
extern int AmUart_PutByte(int chan, u8 data);
#include "game/types/mem_fns.h"
#include "game/os_time.h"
inline void StrPcb::SetCommError()
{
    stickyError = 1;
    linkState = 4;
}
/* Same body as SetVibrationLevel, which OutputTick cannot call: it
 * is defined further down and the unit is not deferred (-inline deferred
 * changes three functions, docs/thread_tips.md). */
inline void StrPcb::SetVibrationLevelInline(u8 value)
{
    dirty = 1;
    vibrationLevel = value;
}
inline void StrPcb::SendPacket(u8 *data, int len)
{
    int i;

    for (i = 0; i < len; i++) {
        if (AmUart_PutByte(0, data[i]) != 0) {
            SetCommError();
            break;
        }
    }
}
inline u8 StrPcb::IsIdle()
{
    return linkState == 0;
}
inline u8 StrPcb::IsRunning()
{
    return linkState == 1;
}
static inline u8 StrPcb_ResponseTimedOut(void)
{
    if ((float)OSTicksToMicroseconds(OSGetTick() - g_strPcbLastResponseTick.m_start) / 1000000.0f >= 60.0f) {
        return 1;
    }
    return 0;
}
/* Effect number to command byte. */
const int g_strPcbEffectIds[4] = { 16, 80, 48, 112 };
/* Output scale of the three intensity settings (weak, normal, strong). */
const float g_strPcbIntensityScales[3] = { 0.0f, 0.5f, 1.0f };
#include "game/acLib.h"
#include "triforce/jvsboot.h"
/* The class part: constructor, destructor and accessors, written as C++. */

} /* extern "C" */
/* The rx/tx/control buffers are owned here (.bss 0x80598100..0x80598530):
 * the StrPcb constructor addresses them all from one base register, which MWCC only
 * does for data defined in the same TU. */
extern "C" {
u8 g_strPcbUartRxBuf[0x200];
u8 g_strPcbUartTxBuf[0x200];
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
inline StrPcb::~StrPcb()
{
    WaitForState1();
    AmUart_Close0();
}
extern "C" {
/* Defined in game/Clamp.h, included at the end of the file. */
int Saturate_Int(int v, int lo, int hi);

/*
 * StrPcb serial protocol ticks, 0x80036E7C..0x80037AB0:
 * StrPcb_StateTick, StrPcb_ParseResponse, StrPcb_InputTick,
 * StrPcb_OutputTick, StrPcb_TimerTick.
 */
void StrPcb::StateTick() {
    StrPcbChanStatus chanStatus;
    long node;

    if (linkState == 4) {
        status &= 0x7F;
    }
    if (effectState == 1) {
        effectTimer = 20.0f;
        effectState = 2;
    } else if (effectState == 2) {
        effectTimer -= 0.016666668f;
        if (effectTimer <= 0.0f) {
            effectState = 3;
            effectTimer = 20.0f;
            status |= effectId;
        }
    } else if (effectState == 3) {
        effectTimer -= 0.016666668f;
        if (effectTimer <= 0.0f) {
            effectState = 4;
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
        stickyError = 1;
        linkState = 4;
        g_strPcbRespBuf[0] = 'E';
        g_strPcbRespBuf[1] = '2';
        g_strPcbRespBuf[2] = '0';
        memcpy(errorCode, g_strPcbRespBuf, 3);
    }
}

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

/* ASSUMED: a compiled-out assertion (the condition cannot be recovered); it
 * keeps StrPcb_OutputTick from inlining this function, which the unit used to
 * get from `#pragma auto_inline off`. */
#define STRPCB_ASSERT(cond) ((void)0)

void StrPcb::InputTick() {
    int count;

    STRPCB_ASSERT(this != 0);
    if (linkState == 4) {
        return;
    }
    g_strPcbRxLogTickStart = g_strPcbRxLogPos;
    if (AmUart_GetRxCount(0, &count) == 0) {
        if (count > 0) {
            while (count-- > 0) {
                u8 c = AmUart_GetByte(0);

                g_strPcbRespBuf[g_strPcbRespLen++] = g_strPcbRxLog[g_strPcbRxLogPos++] = c;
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
    delta = Saturate_Int(positionTarget + positionOffset, 0, 0x3FF);
    delta = Saturate_Int(delta - position, -96.0f * gain, 96.0f * gain);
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
        SetVibrationLevelInline(shakeLevel);
        pulseFrames = 0;
        if (shakeFrames <= 0) {
            SetVibrationLevelInline(0);
        }
    } else if (pulseFrames > 0) {
        pulseFrames--;
        SetVibrationLevelInline(pulseLevel);
        if (pulseFrames <= 0) {
            SetVibrationLevelInline(0);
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
    gain = Saturate_Double(gain, 0.0f, 1.0f);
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

void StrPcb::BeginTimedNeutral() {
    if (intensityMode != 0) {
        neutralDone = 0;
        neutralTimeout = 3600;
        ForceRun();
    }
}

u8 StrPcb::HasError() {
    if (errorCode[0] == 'E') {
        if (errorCode[1] != '0' || errorCode[2] != '0') {
            return 1;
        }
    }
    return stickyError;
}

u8 StrPcb::GetCommErrorFlag() {
    return commError;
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

void StrPcb::ResetCommandsZero(u8 resetValues) {
    dirty = 1;
    forceLevel = 0;
    dirty = 1;
    damperLevel = 0;
    dirty = 1;
    vibrationLevel = 0;
    dirty = 1;
    positionOffset = 0;
    ClearTransient();
    if (resetValues == 1) {
        gain = 1.0f;
        gainStep = -0.016666668f;
    }
    ClearTransient();
}

void StrPcb::ResetCommandsNeutral(u8 resetValues) {
    SetNeutralCommands();
    if (resetValues == 1) {
        gain = 0.0f;
        gainStep = 0.016666668f;
    }
    ClearTransient();
}

/*
 * StrPcb_WaitForState1 @ 0x80037CC0 (0x148).
 *
 * Built with GC/1.3: under 1.3.2 the pcb/timeout callee-saved registers
 * come out swapped. The error check compares the code bytes as int
 * (target cmpwi), so the TU keeps its own copy of the header inline.
 */
/* Built with GC/1.3 (as StrPcb_WaitForState1): the error-code bytes are
 * compared as int (target cmpwi), so the TU keeps its own inline. */
int StrPcb::WaitForState1() {
    int timeout;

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
    timeout = 3600;
    while (linkState != 1) {
        Frame_PostDrawOverlay();
        Frame_UpdatePerFrameState();
        if (commError == 1 || HasError() == 1) {
            return 0;
        }
        if (timeout-- < 0) {
            stickyError = 1;
            linkState = 4;
            return 0;
        }
    }
    return 1;
}

int StrPcb::RunAndWaitIdle() {
    int timeout;

    if (intensityMode == 0) {
        return 1;
    }
    if (linkState == 4) {
        return 0;
    }
    ForceRun();
    timeout = 3600;
    while (linkState != 0) {
        Frame_PostDrawOverlay();
        Frame_UpdatePerFrameState();
        if (commError == 1 || HasError() == 1) {
            return 0;
        }
        if (timeout-- < 0) {
            stickyError = 1;
            linkState = 4;
            return 0;
        }
    }
    return 1;
}

void StrPcb::ResetCommandsNeutralDefault() {
    ResetNeutralDefault();
}

void StrPcb::ForceRunNeutral() {
    ForceRun();
}

void StrPcb::ClearStatusBits(u8 bits) {
    status &= ~bits;
}

void StrPcb::SetStatusBits(u8 bits, u8 force) {
    if (!force && (bits & 4) && g_backupData.itemButtonBlue == 0) {
        bits &= ~4;
    }
    if (!force && (bits & 8) && g_backupData.itemButtonRed == 0) {
        bits &= ~8;
    }
    status |= bits;
}

/*
 * StrPcb command / status setters, 0x80037E08..0x80038288.
 *
 * Absorbs the former single-function TUs StrPcb_SetTimer3c40.c,
 * StrPcb_SetTimer3034_38.c and StrPcb_BeginEffect.c.
 */
void StrPcb::StartPulse(float time, int mode) {
    float scale = 127.0f;
    pulseLevel = scale * time;
    pulseFrames = mode;
}

void StrPcb::StartShake(int frames, int period, float time) {
    float scale = 127.0f;
    shakeLevel = scale * time;
    shakeFrames = frames;
    shakePeriod = period;
}

void StrPcb::SetVibrationLevel(u8 value) {
    dirty = 1;
    vibrationLevel = value;
}

void StrPcb::SetDamperLevel(u8 value) {
    dirty = 1;
    damperLevel = value;
}

void StrPcb::SetForceLevel(u8 value) {
    dirty = 1;
    forceLevel = value;
}

void StrPcb::SetPositionOffset(int value) {
    dirty = 1;
    positionOffset = value;
}

int StrPcb::GetReceivedPosData() {
    return receivedPosData;
}

void StrPcb::SetPositionTarget(short target) {
    dirty = 1;
    positionTarget = target & 0x3FF;
}

u8 StrPcb::IsInErrorState() {
    return effectState == 4;
}

float StrPcb::GetIntensityScale() {
    return intensityScale;
}

void StrPcb::SetIntensityMode(int mode) {
    int m = Clamp_Int(mode, 0, 2);
    intensityMode = m;
    intensityScale = g_strPcbIntensityScales[m];
}

void StrPcb::BeginEffect(int effect) {
    effectId = g_strPcbEffectIds[effect];
    effectState = 1;
}

void StrPcb::DrainInputBuffer() {
    int i;
    int count;

    AcLib_Update();
    Jvs_SendMainBoardId();
    for (i = 0; i < 20; i++) {
        if (AmUart_GetRxCount(0, &count) == 0 && count > 0) {
            while (count-- > 0) {
                AmUart_GetByte(0);
            }
        }
    }
    g_strPcbLastOutputTick.m_start = OSGetTick();
}

} /* extern "C" */




StrPcb::StrPcb(int target) : buffer(new int)
{
    int mode = Clamp_Int(1, 0, 2);

    intensityMode = mode;
    intensityScale = g_strPcbIntensityScales[mode];
    positionTarget = target;
    position = 0x1FF;
    committedPosition = 0x1FF;
    positionOffset = 0;
    receivedPosData = 0x1FF;
    memset(&g_strPcbOutputPacket[0], 0, 4);
    memset(&g_strPcbRxLog[0], 0, 4);
    memset(g_strPcbUartTxBuf, 0, 4);
    memset(g_strPcbUartRxBuf, 0, 4);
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
    dirty = 1;
    forceLevel = 0;
    dirty = 1;
    damperLevel = 0;
    dirty = 1;
    vibrationLevel = 0;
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
    effectState = 0;
    effectTimer = 0.0f;
    effectId = 0;
    errorCode[0] = 0;
    errorCode[1] = 0;
    errorCode[2] = 0;
    stickyError = 0;
    AmUart_Open0(g_strPcbUartTxBuf, 0x200, g_strPcbUartRxBuf, 0x200, this);
    {
        Stopwatch sw;
        sw.Start();
        while ((sw.ElapsedMs() >= 1.0f) == 0) {
        }
    }
    for (int i = 0; i < 20; i++) {
        int count;
        if (AmUart_GetRxCount(0, &count) == 0 && count > 0) {
            while (count-- > 0) {
                AmUart_GetByte(0);
            }
        }
    }
}

extern "C" StrPcb *StrPcb_GetInstance(void)
{
    return g_strPcbInstance;
}

extern "C" void StrPcb_Shutdown(void)
{
    delete g_strPcbInstance;
    g_strPcbInstance = 0;
}

extern "C" void StrPcb_EnsureInstance(void)
{
    if (g_strPcbInstance == 0) {
        g_strPcbInstance = new StrPcb(0x1FF);
    }
}

extern "C" {

#include "game/Clamp.h"
} /* extern "C" */
