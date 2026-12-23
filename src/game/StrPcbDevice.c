#include "game/StrPcb.h"
#include "game/types/BackupData.h"
typedef struct StrPcbChanStatus {
    int word0;
    int word4;
    int word8;
    int errorCount;
} StrPcbChanStatus;
extern u8 g_strPcbOutputPacket[0xC];
extern u8 g_strPcbRxLog[0x24];
extern void *AmJvs_GetNodeCount(void);
extern void AmJvs_GetErrorStats(void *chan, StrPcbChanStatus *status);
extern int AmJvs_SetGpOut(void *chan, int count, u8 *data);
extern int sprintf(char *buf, const char *fmt, ...);
extern int AmUart_PutByte(int chan, u8 data);
extern void *memcpy(void *dst, const void *src, unsigned long n);
extern void *memmove(void *dst, const void *src, unsigned long n);
#define OS_BUS_CLOCK (*(unsigned int *)0x800000F8)
#define OS_TIMER_CLOCK (OS_BUS_CLOCK / 4)
#define OSTicksToMicroseconds(ticks) (((ticks) * 8) / (OS_TIMER_CLOCK / 125000))
static inline void StrPcb_SetCommError(StrPcbCmd *pcb)
{
    pcb->stickyError = 1;
    pcb->linkState = 4;
}
static inline void StrPcb_SetVibrationLevelInline(StrPcbCmd *pcb, u8 value)
{
    pcb->dirty = 1;
    pcb->vibrationLevel = value;
}
static inline void StrPcb_SendPacket(StrPcbCmd *pcb, u8 *data, int len)
{
    int i;

    for (i = 0; i < len; i++) {
        if (AmUart_PutByte(0, data[i]) != 0) {
            StrPcb_SetCommError(pcb);
            break;
        }
    }
}
static inline u8 StrPcb_IsIdle(StrPcbCmd *pcb)
{
    return pcb->linkState == 0;
}
static inline u8 StrPcb_IsRunning(StrPcbCmd *pcb)
{
    return pcb->linkState == 1;
}
static inline u8 StrPcb_ResponseTimedOut(void)
{
    if ((float)OSTicksToMicroseconds(OSGetTick() - g_strPcbLastResponseTick.m_start) / 1000000.0f >= 60.0f) {
        return 1;
    }
    return 0;
}
/*
 * StrPcb control / error queries, 0x80037AB0..0x80037CC0.
 * Absorbs the former StrPcb_Error.c (its raw asm float stores are now
 * plain C with const sdata2 externs).
 */
static inline u8 HasErr(StrPcbCmd *pcb)
{
    if ((int)pcb->errorCode[0] == 'E') {
        if ((int)pcb->errorCode[1] != '0' || (int)pcb->errorCode[2] != '0') {
            return 1;
        }
    }
    return pcb->stickyError;
}
/* Effect number to command byte. */
const int g_strPcbEffectIds[4] = { 16, 80, 48, 112 };
/* Output scale of the three intensity settings (weak, normal, strong). */
const float g_strPcbIntensityScales[3] = { 0.0f, 0.5f, 1.0f };
extern BackupData g_backupData;
#include "game/acLib.h"
extern void Jvs_SendMainBoardId(void);
/* The class part: constructor, destructor and accessors, written as C++. */

#pragma cplusplus on
#include "game/StrPcbLifetimePrivate.h"
/* The rx/tx/control buffers are owned here (.bss 0x80598100..0x80598530):
 * StrPcb_Init addresses them all from one base register, which MWCC only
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
#pragma push
#pragma use_lmw_stmw on
static inline void StrPcb_SetPositionTargetInline(StrPcb *pcb, int target)
{
    pcb->dirty = 1;
    pcb->positionTarget = target & 0x3FF;
}
static inline u8 StrPcb_HasErrorInt(StrPcb *pcb)
{
    if ((int)pcb->errorCode[0] == 'E') {
        if ((int)pcb->errorCode[1] != '0' || (int)pcb->errorCode[2] != '0') {
            return 1;
        }
    }
    return pcb->stickyError;
}
inline StrPcb::~StrPcb()
{
    int timeout;

    if (intensityMode != 0 && linkState != 4 && linkState != 1) {
        StrPcb_ResetNeutralDefault(this);
        timeout = 3600;
        while (linkState != 1) {
            Frame_PostDrawOverlay();
            Frame_UpdatePerFrameState();
            if (commError == 1 || StrPcb_HasErrorInt(this) == 1) {
                break;
            }
            if (timeout-- < 0) {
                stickyError = 1;
                linkState = 4;
                break;
            }
        }
    }
    AmUart_Close0();
}
#pragma pop
#pragma cplusplus reset
/* Defined in game/Clamp.h, included at the end of the file. */
int Clamp_Int(int v, int lo, int hi);
int Saturate_Int(int v, int lo, int hi);
float Saturate_Double(float v, float lo, float hi);

void StrPcb_StateTick(StrPcbCmd *pcb);

u8 StrPcb_ParseResponse(StrPcbCmd *pcb, const u8 *resp);

void StrPcb_InputTick(StrPcbCmd *pcb);

void StrPcb_OutputTick(StrPcbCmd *pcb);

int StrPcb_TimerTick(StrPcbCmd *pcb);

void StrPcb_BeginTimedNeutral(StrPcbCmd *pcb);

int StrPcb_HasError(StrPcbCmd *pcb);

u8 StrPcb_GetCommErrorFlag(StrPcbCmd *pcb);

char *StrPcb_GetErrorCodeString(StrPcbCmd *pcb);

void StrPcb_ResetCommands_Zero(StrPcbCmd *pcb, u8 resetValues);

void StrPcb_ResetCommands_Neutral(StrPcbCmd *pcb, u8 resetValues);

int StrPcb_WaitForState1(StrPcbCmd *pcb);

int StrPcb_RunAndWaitIdle(StrPcbCmd *pcb);

void StrPcb_ResetCommands_NeutralDefault(StrPcbCmd *pcb);

void StrPcb_ForceRun_Neutral(StrPcbCmd *pcb);

void StrPcb_ClearStatusBits(StrPcbCmd *pcb, u8 bits);

void StrPcb_SetStatusBits(StrPcbCmd *pcb, u8 bits, u8 force);

void StrPcb_StartPulse(StrPcbCmd *pcb, float time, int mode);

void StrPcb_StartShake(StrPcbCmd *pcb, int shakeFrames, int shakePeriod, float time);

void StrPcb_SetVibrationLevel(StrPcbCmd *pcb, u8 value);

void StrPcb_SetDamperLevel(StrPcbCmd *pcb, u8 value);

void StrPcb_SetForceLevel(StrPcbCmd *pcb, u8 value);

void StrPcb_SetPositionOffset(StrPcbCmd *pcb, int value);

int StrPcb_GetReceivedPosData(StrPcbCmd *pcb);

void StrPcb_SetPositionTarget(StrPcbCmd *pcb, int target);

u8 StrPcb_IsInErrorState(StrPcbCmd *pcb);

float StrPcb_GetIntensityScale(StrPcbCmd *pcb);

void StrPcb_SetIntensityMode(StrPcbCmd *pcb, int mode);

void StrPcb_BeginEffect(StrPcbCmd *pcb, int effect);

void StrPcb_DrainInputBuffer(void);


/*
 * StrPcb serial protocol ticks, 0x80036E7C..0x80037AB0:
 * StrPcb_StateTick, StrPcb_ParseResponse, StrPcb_InputTick,
 * StrPcb_OutputTick, StrPcb_TimerTick.
 */
void StrPcb_StateTick(StrPcbCmd *pcb)
{
    StrPcbChanStatus status;
    void *chan;

    if (pcb->linkState == 4) {
        pcb->status &= 0x7F;
    }
    if (pcb->effectState == 1) {
        pcb->effectTimer = 20.0f;
        pcb->effectState = 2;
    } else if (pcb->effectState == 2) {
        pcb->effectTimer -= 0.016666668f;
        if (pcb->effectTimer <= 0.0f) {
            pcb->effectState = 3;
            pcb->effectTimer = 20.0f;
            pcb->status |= pcb->effectId;
        }
    } else if (pcb->effectState == 3) {
        pcb->effectTimer -= 0.016666668f;
        if (pcb->effectTimer <= 0.0f) {
            pcb->effectState = 4;
        }
    }
    if (pcb->intensityMode == 0) {
        pcb->status &= 0x7F;
    }
    pcb->statusSent = pcb->status;
    chan = AmJvs_GetNodeCount();
    AmJvs_GetErrorStats(chan, &status);
    if (AmJvs_SetGpOut(chan, 1, &pcb->status) != 0 || status.errorCount >= 10) {
        pcb->commError = 1;
        pcb->stickyError = 1;
        pcb->linkState = 4;
        g_strPcbRespBuf[0] = 'E';
        g_strPcbRespBuf[1] = '2';
        g_strPcbRespBuf[2] = '0';
        memcpy(pcb->errorCode, g_strPcbRespBuf, 3);
    }
}

u8 StrPcb_ParseResponse(StrPcbCmd *pcb, const u8 *resp)
{
    char badCMsg[0x100];
    char errorMsg[0x100];
    char badE0Msg[0x100];
    char badE1Msg[0x100];
    char badE2Msg[0x100];
    char unknownMsg[0x100];

    if (pcb->intensityMode == 0) {
        pcb->receivedPosData = 0x1FF;
        return 1;
    }
    if ((int)resp[0] == 'C') {
        if ((int)resp[1] == '0' && (int)resp[2] == '1') {
            pcb->linkState = 0;
            pcb->position = 0x1FF;
            pcb->committedPosition = 0x1FF;
            return 1;
        }
        if ((int)resp[1] == '0' && (int)resp[2] == '6') {
            pcb->linkState = 1;
            pcb->position = 0x1FF;
            pcb->committedPosition = 0x1FF;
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
                pcb->errorCode[i] = resp[i];
            }
        }
        if ((int)resp[1] == '0') {
            switch ((int)resp[2]) {
            case '0':
                pcb->linkState = 0;
                pcb->position = 0x1FF;
                pcb->committedPosition = 0x1FF;
                break;
            case '2':
            case '3':
            case '4':
            case '5':
            case '7':
            case '8':
                StrPcb_SetCommError(pcb);
                break;
            case '1':
            case '6':
            default:
                sprintf(badE0Msg, "strpcb result code is %c%c%c\n", resp[0], resp[1], resp[2]);
                StrPcb_SetCommError(pcb);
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
                StrPcb_SetCommError(pcb);
                break;
            default:
                sprintf(badE1Msg, "strpcb result code is %c%c%c\n", resp[0], resp[1], resp[2]);
                StrPcb_SetCommError(pcb);
                return 0;
            }
            return 1;
        }
        if ((int)resp[1] == '2') {
            switch ((int)resp[2]) {
            case '0':
                StrPcb_SetCommError(pcb);
                break;
            default:
                sprintf(badE2Msg, "strpcb result code is %c%c%c\n", resp[0], resp[1], resp[2]);
                StrPcb_SetCommError(pcb);
                return 0;
            }
            return 1;
        }
        return 0;
    }
    if ((int)resp[0] == 'H') {
        pcb->receivedPosData = (resp[1] << 8) | resp[2];
        pcb->positionAck = 1;
        return 1;
    }
    sprintf(unknownMsg, "strpcb result code is %c%c%c\n", resp[0], resp[1], resp[2]);
    return 0;
}

/* ASSUMED: a compiled-out assertion (the condition cannot be recovered); it
 * keeps StrPcb_OutputTick from inlining this function, which the unit used to
 * get from `#pragma auto_inline off`. */
#define STRPCB_ASSERT(cond) ((void)0)

void StrPcb_InputTick(StrPcbCmd *pcb)
{
    int count;

    STRPCB_ASSERT(pcb != 0);
    if (pcb->linkState == 4) {
        return;
    }
    g_strPcbRxLogTickStart = g_strPcbRxLogPos;
    if (AmUart_GetRxCount(0, &count) == 0) {
        if (count > 0) {
            while (count-- > 0) {
                u8 c = AmUart_GetByte(0);

                g_strPcbRespBuf[g_strPcbRespLen++] = g_strPcbRxLog[g_strPcbRxLogPos++] = c;
                if (g_strPcbRespLen >= 3) {
                    if (StrPcb_ParseResponse(pcb, g_strPcbRespBuf) == 1) {
                        g_strPcbRespLen = 0;
                        g_strPcbLastResponseTick.m_start = OSGetTick();
                    } else {
                        memmove(g_strPcbRespBuf, g_strPcbRespBuf + 1, 2);
                        if (pcb->intensityMode == 0) {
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
            StrPcb_SetCommError(pcb);
        }
    } else {
        StrPcb_SetCommError(pcb);
    }
    if (StrPcb_ResponseTimedOut() == 1) {
        StrPcb_SetCommError(pcb);
    }
}

void StrPcb_OutputTick(StrPcbCmd *pcb)
{
    int i;
    int delta;

    if (pcb->linkState == 4 || pcb->stickyError == 1) {
        StrPcb_StateTick(pcb);
        return;
    }
    if (pcb->positionAck == 0) {
        pcb->position = pcb->committedPosition;
    } else {
        pcb->committedPosition = pcb->position;
    }
    pcb->positionAck = 0;
    g_strPcbLastOutputTick.m_start = OSGetTick();
    delta = Saturate_Int(pcb->positionTarget + pcb->positionOffset, 0, 0x3FF);
    delta = Saturate_Int(delta - pcb->position, (-96.0f) * pcb->gain, 96.0f * pcb->gain);
    if (pcb->linkState == 1) {
        delta = 0;
    }
    pcb->position += delta;
    g_strPcbOutputPacket[2] = pcb->position;
    g_strPcbOutputPacket[3] = (pcb->position >> 8) & 0x3F;
    if (pcb->shakeFrames > 0) {
        pcb->shakeFrames--;
        if (pcb->shakeFrames % pcb->shakePeriod == 0) {
            pcb->shakeLevel = -pcb->shakeLevel;
        }
        StrPcb_SetVibrationLevelInline(pcb, pcb->shakeLevel);
        pcb->pulseFrames = 0;
        if (pcb->shakeFrames <= 0) {
            StrPcb_SetVibrationLevelInline(pcb, 0);
        }
    } else if (pcb->pulseFrames > 0) {
        pcb->pulseFrames--;
        StrPcb_SetVibrationLevelInline(pcb, pcb->pulseLevel);
        if (pcb->pulseFrames <= 0) {
            StrPcb_SetVibrationLevelInline(pcb, 0);
        }
    }
    if (pcb->linkState == 0) {
        pcb->gain += pcb->gainStep;
        if (pcb->gainStep < 0.0f && pcb->gain <= 0.0f) {
            pcb->status &= 0x7F;
            pcb->linkState = 3;
        }
    }
    if (pcb->linkState == 1) {
        pcb->status &= 0x7F;
    }
    pcb->gain = Saturate_Double(pcb->gain, 0.0f, 1.0f);
    g_strPcbOutputPacket[4] = pcb->intensityScale * (pcb->forceLevel * pcb->gain);
    if (pcb->intensityScale <= 0.0f) {
        g_strPcbOutputPacket[6] = 0;
    } else {
        g_strPcbOutputPacket[6] = pcb->damperLevel * pcb->gain;
    }
    g_strPcbOutputPacket[8] = pcb->intensityScale * ((signed char)pcb->vibrationLevel * pcb->gain);
    StrPcb_StateTick(pcb);
    if (pcb->linkState != 4 && pcb->dirty != 0) {
        StrPcb_SendPacket(pcb, g_strPcbOutputPacket, 10);
    }
    if (pcb->intensityMode != 0) {
        StrPcb_InputTick(pcb);
    }
}

int StrPcb_TimerTick(StrPcbCmd *pcb)
{
    if (pcb->intensityMode == 0) {
        return 1;
    }
    if (pcb->neutralTimeout-- <= 0) {
        pcb->linkState = 4;
        pcb->stickyError = 1;
        return 2;
    }
    if (pcb->neutralDone == 0) {
        if (pcb->neutralTimeout % 60 == 1) {
            StrPcb_ForceRun(pcb);
        } else if (StrPcb_IsIdle(pcb) == 1) {
            pcb->neutralDone = 1;
            pcb->neutralTimeout = 3600;
            StrPcb_ResetNeutralDefault(pcb);
        }
    } else {
        if (pcb->neutralTimeout % 60 == 0 && StrPcb_IsIdle(pcb) == 1) {
            StrPcb_ResetNeutralDefault(pcb);
        }
        if (StrPcb_IsRunning(pcb) == 1) {
            return 1;
        }
    }
    return 0;
}

void StrPcb_BeginTimedNeutral(StrPcbCmd *pcb)
{
    if (pcb->intensityMode != 0) {
        pcb->neutralDone = 0;
        pcb->neutralTimeout = 3600;
        StrPcb_ForceRun(pcb);
    }
}

int StrPcb_HasError(StrPcbCmd *pcb)
{
    if ((char)pcb->errorCode[0] == 'E') {
        if ((char)pcb->errorCode[1] != '0' || (char)pcb->errorCode[2] != '0') {
            return 1;
        }
    }
    return pcb->stickyError;
}

u8 StrPcb_GetCommErrorFlag(StrPcbCmd *pcb)
{
    return pcb->commError;
}

char *StrPcb_GetErrorCodeString(StrPcbCmd *pcb)
{
    char *code = (char *)pcb->errorCode;
    if (pcb->stickyError == 0) {
        return "";
    }
    if (code[0] == 'E') {
        return code;
    }
    return "E20";
}

void StrPcb_ResetCommands_Zero(StrPcbCmd *pcb, u8 resetValues)
{
    pcb->dirty = 1; pcb->forceLevel = 0;
    pcb->dirty = 1; pcb->damperLevel = 0;
    pcb->dirty = 1; pcb->vibrationLevel = 0;
    pcb->dirty = 1; pcb->positionOffset = 0;
    StrPcb_ClearTransient(pcb);
    if (resetValues == 1) {
        pcb->gain = 1.0f;
        pcb->gainStep = -0.016666668f;
    }
    StrPcb_ClearTransient(pcb);
}

void StrPcb_ResetCommands_Neutral(StrPcbCmd *pcb, u8 resetValues)
{
    StrPcb_SetNeutralCommands(pcb);
    if (resetValues == 1) {
        pcb->gain = 0.0f;
        pcb->gainStep = 0.016666668f;
    }
    StrPcb_ClearTransient(pcb);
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
int StrPcb_WaitForState1(StrPcbCmd *pcb)
{
    int timeout;

    if (pcb->intensityMode == 0) {
        return 1;
    }
    if (pcb->linkState == 4) {
        return 0;
    }
    if (pcb->linkState == 1) {
        return 1;
    }
    StrPcb_ResetNeutralDefault(pcb);
    timeout = 3600;
    while (pcb->linkState != 1) {
        Frame_PostDrawOverlay();
        Frame_UpdatePerFrameState();
        if (pcb->commError == 1 || HasErr(pcb) == 1) {
            return 0;
        }
        if (timeout-- < 0) {
            pcb->stickyError = 1;
            pcb->linkState = 4;
            return 0;
        }
    }
    return 1;
}

int StrPcb_RunAndWaitIdle(StrPcbCmd *pcb)
{
    int timeout;

    if (pcb->intensityMode == 0) {
        return 1;
    }
    if (pcb->linkState == 4) {
        return 0;
    }
    StrPcb_ForceRun(pcb);
    timeout = 3600;
    while (pcb->linkState != 0) {
        Frame_PostDrawOverlay();
        Frame_UpdatePerFrameState();
        if (pcb->commError == 1 || StrPcb_HasErrorInline(pcb) == 1) {
            return 0;
        }
        if (timeout-- < 0) {
            pcb->stickyError = 1;
            pcb->linkState = 4;
            return 0;
        }
    }
    return 1;
}

void StrPcb_ResetCommands_NeutralDefault(StrPcbCmd *pcb)
{
    StrPcb_ResetNeutralDefault(pcb);
}

void StrPcb_ForceRun_Neutral(StrPcbCmd *pcb)
{
    StrPcb_ForceRun(pcb);
}

void StrPcb_ClearStatusBits(StrPcbCmd *pcb, u8 bits)
{
    pcb->status &= ~bits;
}

void StrPcb_SetStatusBits(StrPcbCmd *pcb, u8 bits, u8 force)
{
    if (!force && (bits & 4) && g_backupData.itemButton2000 == 0) {
        bits &= ~4;
    }
    if (!force && (bits & 8) && g_backupData.itemButton400 == 0) {
        bits &= ~8;
    }
    pcb->status |= bits;
}

/*
 * StrPcb command / status setters, 0x80037E08..0x80038288.
 *
 * Absorbs the former single-function TUs StrPcb_SetTimer3c40.c,
 * StrPcb_SetTimer3034_38.c and StrPcb_BeginEffect.c.
 */
void StrPcb_StartPulse(StrPcbCmd *pcb, float time, int mode)
{
    float scale = 127.0f;
    pcb->pulseLevel = scale * time;
    pcb->pulseFrames = mode;
}

void StrPcb_StartShake(StrPcbCmd *pcb, int shakeFrames,
                            int shakePeriod, float time)
{
    float scale = 127.0f;
    pcb->shakeLevel = scale * time;
    pcb->shakeFrames = shakeFrames;
    pcb->shakePeriod = shakePeriod;
}

void StrPcb_SetVibrationLevel(StrPcbCmd *pcb, u8 value)
{
    pcb->dirty = 1;
    pcb->vibrationLevel = value;
}

void StrPcb_SetDamperLevel(StrPcbCmd *pcb, u8 value)
{
    pcb->dirty = 1;
    pcb->damperLevel = value;
}

void StrPcb_SetForceLevel(StrPcbCmd *pcb, u8 value)
{
    pcb->dirty = 1;
    pcb->forceLevel = value;
}

void StrPcb_SetPositionOffset(StrPcbCmd *pcb, int value)
{
    pcb->dirty = 1;
    pcb->positionOffset = value;
}

int StrPcb_GetReceivedPosData(StrPcbCmd *pcb)
{
    return pcb->receivedPosData;
}

void StrPcb_SetPositionTarget(StrPcbCmd *pcb, int target)
{
    pcb->dirty = 1;
    pcb->positionTarget = target & 0x3FF;
}

u8 StrPcb_IsInErrorState(StrPcbCmd *pcb)
{
    return pcb->effectState == 4;
}

float StrPcb_GetIntensityScale(StrPcbCmd *pcb)
{
    return pcb->intensityScale;
}

void StrPcb_SetIntensityMode(StrPcbCmd *pcb, int mode)
{
    int m = Clamp_Int(mode, 0, 2);
    pcb->intensityMode = m;
    pcb->intensityScale = g_strPcbIntensityScales[m];
}

void StrPcb_BeginEffect(StrPcbCmd *pcb, int effect)
{
    pcb->effectId = g_strPcbEffectIds[effect];
    pcb->effectState = 1;
}

void StrPcb_DrainInputBuffer(void)
{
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

#pragma cplusplus on
extern "C" StrPcb *StrPcb_GetInstance(void);

extern "C" void StrPcb_EnsureInstance(void);

extern "C" void StrPcb_Shutdown(void);


#pragma push
#pragma use_lmw_stmw on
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
    StrPcb_SetPositionTargetInline(this, positionTarget);
    dirty = 1; forceLevel = 0;
    dirty = 1; damperLevel = 0;
    dirty = 1; vibrationLevel = 0;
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
    StrPcb_ClearTransient(this);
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
#pragma pop

#pragma push
#pragma use_lmw_stmw on
extern "C" StrPcb *StrPcb_GetInstance(void)
{
    return g_strPcbInstance;
}
#pragma pop

#pragma push
#pragma use_lmw_stmw on
extern "C" void StrPcb_Shutdown(void)
{
    delete g_strPcbInstance;
    g_strPcbInstance = 0;
}
#pragma pop

#pragma push
#pragma use_lmw_stmw on
extern "C" void StrPcb_EnsureInstance(void)
{
    if (g_strPcbInstance == 0) {
        g_strPcbInstance = new StrPcb(0x1FF);
    }
}
#pragma pop

#pragma cplusplus reset

#include "game/Clamp.h"
