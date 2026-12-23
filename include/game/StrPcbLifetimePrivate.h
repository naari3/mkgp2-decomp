#ifndef GAME_STRPCB_LIFETIME_PRIVATE_H
#define GAME_STRPCB_LIFETIME_PRIVATE_H
#include "game/types/bitfields.h"
#include "game/types/size_t.h"

typedef unsigned char u8;

extern "C" {
unsigned int OSGetTick(void);
void *memset(void *dst, int c, unsigned long n);
int Clamp_Int(int value, int min, int max);
void Frame_PostDrawOverlay(void);
void Frame_UpdatePerFrameState(void);
void AmUart_Open0(u8 *tx, int txSize, u8 *rx, int rxSize, void *owner);
void AmUart_Close0(void);
int AmUart_GetRxCount(int chan, int *count);
unsigned char AmUart_GetByte(int chan);

extern u8 g_strPcbRespBuf[3];
extern int g_strPcbRespLen;
}

extern "C++" {
void *operator new(size_t size);
void operator delete(void *ptr);
}

#include "game/types/Stopwatch.h"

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

};

extern "C" StrPcb *g_strPcbInstance;

static inline void StrPcb_ClearTransient(StrPcb *pcb)
{
    pcb->shakeLevel = 0;
    pcb->shakeFrames = 0;
    pcb->shakePeriod = 0;
    pcb->pulseLevel = 0;
    pcb->pulseFrames = 0;
}

static inline void StrPcb_SetNeutralCommands(StrPcb *pcb)
{
    pcb->dirty = 1; pcb->forceLevel = 0x2D;
    pcb->dirty = 1; pcb->damperLevel = 0x14;
    pcb->dirty = 1; pcb->vibrationLevel = 0;
    pcb->dirty = 1; pcb->positionOffset = 0;
    StrPcb_ClearTransient(pcb);
}

static inline void StrPcb_ResetNeutralDefault(StrPcb *pcb)
{
    pcb->gainStep = (-0.016666668f);
    StrPcb_SetNeutralCommands(pcb);
}

static inline u8 StrPcb_HasErrorInline(StrPcb *pcb)
{
    if ((char)pcb->errorCode[0] == 'E') {
        if ((char)pcb->errorCode[1] != '0' || (char)pcb->errorCode[2] != '0') {
            return 1;
        }
    }
    return pcb->stickyError;
}

#endif
