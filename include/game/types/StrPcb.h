#ifndef GAME_TYPES_STRPCB_H
#define GAME_TYPES_STRPCB_H
#include "game/types/bitfields.h"
#include "game/types/operator_new.h"

/* The item button lamps in StrPcb::status (SetStatusBits lights one only
 * where the backup's panel settings have that button). */
enum StrPcbLamp {
    STRPCB_LAMP_BLUE = 0x04, /* the ITEM button (g_backupData.panel.itemButtonBlue) */
    STRPCB_LAMP_RED = 0x08   /* the CANCEL button (g_backupData.panel.itemButtonRed) */
};

/* StrPcb::TimerTick's result. */
enum {
    STRPCB_TICK_WAIT = 0,  /* still waiting for the board */
    STRPCB_TICK_READY = 1, /* running, or there is no board (intensity off) */
    STRPCB_TICK_ERROR = 2  /* no answer within 3600 frames */
};

/* StrPcb::status's other bits. */
enum {
    STRPCB_OUT_CABINET = 0x70, /* the cabinet number (g_strPcbCabinetIdBits) */
    STRPCB_OUT_RUN = 0x80      /* the wheel board is driven (ForceRun) */
};

/* StrPcb: the steering wheel board (force feedback), driven over the serial
 * port and the JVS outputs (StrPcbDevice.cpp). */

typedef unsigned char u8;

extern "C++" {
struct StrPcbBuffer {
    int *p;

    StrPcbBuffer(int *buffer) : p(buffer) {}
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

/* The wheel positions the board reports (10 bits). */
enum { STRPCB_POS_CENTER = 0x1FF, STRPCB_POS_MAX = 0x3FF };

/* StrPcb::cabinetIdState, stepped by StateTick. */
enum StrPcbCabinetIdState {
    CABINETID_IDLE = 0,
    CABINETID_START = 1,
    CABINETID_WAIT = 2, /* 20 seconds before the bits go on */
    CABINETID_ON = 3,   /* 20 seconds with the bits on */
    CABINETID_DONE = 4
};

/* StrPcb::linkState. */
enum StrPcbLinkState {
    STRPCB_READY = 0,   /* the board answered C01 / E00: the gain ramps */
    STRPCB_RUNNING = 1, /* after C06: the position is held */
    STRPCB_STARTING = 3, /* ForceRun, or the gain ramped down to 0 */
    STRPCB_ERROR = 4    /* nothing more is sent */
};

class StrPcb {
public:
    StrPcbFlags flags;
    u8 pad_03;
    float intensityScale;      /* g_strPcbIntensityScales[intensityMode]: scales force and vibration */
    int intensityMode;         /* 0-2 (SetIntensityMode); 0: no wheel board, nothing is read or timed */
    int positionTarget;        /* 0..0x3FF */
    int position;              /* sent in packet bytes 2-3; moves to target + offset by at most 96 * gain a frame */
    int positionOffset;
    u8 dirty;                  /* set by every command setter; OutputTick sends only then */
    u8 pad_19[7];
    int linkState;             /* enum StrPcbLinkState */
    u8 status;                 /* the JVS output byte (StateTick): STRPCB_OUT_*, enum StrPcbLamp */
    u8 statusSent;
    u8 commError;              /* the JVS output failed or counted 10 errors */
    u8 positionAck;            /* an H response came since the last output; else position falls back */
    int committedPosition;     /* the position last acknowledged */
    u8 pad_2C;
    u8 forceLevel;
    u8 damperLevel;
    signed char vibrationLevel;       /* signed: the side the wheel is pushed to */
    signed char shakeLevel;       /* signed, negated every shakePeriod frames */
    int shakeFrames;
    int shakePeriod;
    signed char pulseLevel;       /* signed (ApplyImpact passes -0.6 or 0.6) */
    int pulseFrames;
    int receivedPosData;       /* the last H response's value (STRPCB_POS_CENTER without a board) */
    float gain;                /* 0..1, steps by gainStep a frame while linkState is 0 */
    float gainStep;
    int neutralDone;           /* TimerTick: the board answered after BeginTimedNeutral */
    int neutralTimeout;        /* frames left (3600) before TimerTick gives up with an error */
    u8 errorCode[3];           /* the last E response other than E00 */
    u8 pad_5B;
    u8 stickyError;            /* an error was seen; GetErrorCodeString gives errorCode or "E20" */
    int cabinetIdState;        /* enum StrPcbCabinetIdState */
    float cabinetIdTimer;
    StrPcbBuffer buffer;
    u8 cabinetIdBits;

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
    const char *GetErrorCodeString();
    void ResetCommandsZero(u8 resetValues);
    void ResetCommandsNeutral(u8 resetValues);
    int WaitUntilRunning();
    int WaitForLinkState(int state);
    int RunAndWaitIdle();
    void ResetCommandsNeutralDefault();
    void ForceRunNeutral();
    void ClearStatusBits(u8 bits);
    void SetStatusBits(u8 bits, u8 force);
    void StartPulse(float level, int frames);
    void StartShake(int frames, int period, float level);
    void SetVibrationLevel(signed char value);
    void SetDamperLevel(u8 value);
    void SetForceLevel(u8 value);
    void SetPositionOffset(int value);
    int GetReceivedPosData();
    void SetPositionTarget(short target);
    u8 IsCabinetIdOutputDone();
    float GetIntensityScale();
    void SetIntensityMode(int mode);
    void BeginCabinetIdOutput(int cabinet);
    void DrainInputBuffer();
    /* inline, defined with their users in StrPcbDevice.cpp and its headers */
    void ClearTransient();
    void SetNeutralCommands();
    void ResetNeutralDefault();
    void ForceRun();
    void SetCommError();
    void SendPacket(u8 *data, int len);
    u8 IsIdle();
    u8 IsRunning();
};
}

#endif /* GAME_TYPES_STRPCB_H */
