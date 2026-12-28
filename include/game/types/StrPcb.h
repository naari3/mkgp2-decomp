#ifndef GAME_TYPES_STRPCB_H
#define GAME_TYPES_STRPCB_H

/* StrPcb: the steering wheel board (force feedback), driven over the serial
 * port and the JVS outputs (StrPcbDevice.cpp). */
#include "game/types/bitfields.h"
#include "game/types/size_t.h"

typedef unsigned char u8;

extern "C++" {
#include "game/types/operator_new.h"
struct StrPcbBuffer {
    int *p;

    StrPcbBuffer(int *q) : p(q) {}
    /* Inline: StrPcb_Shutdown expands it, and the copy the constructor's
     * exception table needs (__dt__12StrPcbBufferFv) comes out after the TU's own text. */
    ~StrPcbBuffer()
    {
        if (p != 0) {
            delete p;
        }
    }
};

struct StrPcbFlags {
    BITFIELDS7(u8 bit80:1, u8 bit40:1, u8 bit20:1, u8 bit10:1, u8 bit08:1, u8 bit04:1, u8 low:2)
    u8 id;
    BITFIELDS2(u8 pad2:7, u8 bit01:1)
};

class StrPcb {
public:
    StrPcbFlags flags;
    u8 pad_03;
    float intensityScale;
    int intensityMode;
    int positionTarget;
    int position;
    int positionOffset;
    u8 dirty;
    u8 pad_19[7];
    int linkState;
    u8 status;
    u8 statusSent;
    u8 commError;
    u8 positionAck;
    int committedPosition;
    u8 pad_2C;
    u8 forceLevel;
    u8 damperLevel;
    u8 vibrationLevel;
    u8 shakeLevel;
    u8 pad_31[3];
    int shakeFrames;
    int shakePeriod;
    u8 pulseLevel;
    u8 pad_3D[3];
    int pulseFrames;
    int receivedPosData;
    float gain;
    float gainStep;
    int neutralDone;
    int neutralTimeout;
    u8 errorCode[3];
    u8 pad_5B;
    u8 stickyError;
    u8 pad_5D[3];
    int effectState;
    float effectTimer;
    StrPcbBuffer buffer;
    u8 effectId;

    StrPcb(int target);
    ~StrPcb();
    void StateTick();
    u8 ParseResponse(const u8 *resp);
    void InputTick();
    void OutputTick();
    int TimerTick();
    void BeginTimedNeutral();
    u8 HasError();
    u8 GetCommErrorFlag();
    char *GetErrorCodeString();
    void ResetCommandsZero(u8 resetValues);
    void ResetCommandsNeutral(u8 resetValues);
    int WaitForState1();
    int WaitForLinkState(int state);
    int RunAndWaitIdle();
    void ResetCommandsNeutralDefault();
    void ForceRunNeutral();
    void ClearStatusBits(u8 bits);
    void SetStatusBits(u8 bits, u8 force);
    void StartPulse(float time, int mode);
    void StartShake(int frames, int period, float time);
    void SetVibrationLevel(u8 value);
    void SetDamperLevel(u8 value);
    void SetForceLevel(u8 value);
    void SetPositionOffset(int value);
    int GetReceivedPosData();
    void SetPositionTarget(short target);
    u8 IsInErrorState();
    float GetIntensityScale();
    void SetIntensityMode(int mode);
    void BeginEffect(int effect);
    void DrainInputBuffer();
    /* inline, defined with their users in StrPcbDevice.cpp and its headers */
    void ClearTransient();
    void SetNeutralCommands();
    void ResetNeutralDefault();
    void ForceRun();
    void SetCommError();
    void SetVibrationLevelInline(u8 value);
    void SendPacket(u8 *data, int len);
    u8 IsIdle();
    u8 IsRunning();
};
}

#endif /* GAME_TYPES_STRPCB_H */
