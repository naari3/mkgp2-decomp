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

extern const float g_strPcbIntensityScales[3];
extern u8 g_strPcbRespBuf[3];
extern int g_strPcbRespLen;
}

void *operator new(size_t size);
void operator delete(void *ptr);

class Stopwatch {
public:
    Stopwatch() {}
    void Start() { m_start = OSGetTick(); }
    ~Stopwatch() {}
    float ElapsedMs()
    {
        return (float)(((OSGetTick() - m_start) << 3) / ((*(volatile unsigned int *)0x800000F8 >> 2) / 125000)) / 1000000.0f;
    }

private:
    unsigned int m_start;
};

struct StrPcbBuffer {
    int *p;

    StrPcbBuffer(int *q) : p(q) {}
    /* Inline: StrPcb_Shutdown expands it, and the copy the constructor's
     * exception table needs (dtor_8003871C) comes out after the TU's own text. */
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
    int position10;
    int counter14;
    u8 dirty18;
    u8 pad_19[7];
    int state20;
    u8 status24;
    u8 statusSent25;
    u8 commError26;
    u8 positionAck27;
    int position28;
    u8 pad_2C;
    u8 command2D;
    u8 command2E;
    u8 command2F;
    u8 timer30;
    u8 pad_31[3];
    int value34;
    int value38;
    u8 timer3C;
    u8 pad_3D[3];
    int value40;
    int receivedPosData;
    float value48;
    float value4C;
    int value50;
    int value54;
    u8 errorCode[3];
    u8 pad_5B;
    u8 stickyError5C;
    u8 pad_5D[3];
    int state60;
    float effectTimer64;
    StrPcbBuffer buffer;
    u8 effectId;

    StrPcb(int target);
    ~StrPcb();

};

extern "C" StrPcb *g_strPcbInstance;

static inline void StrPcb_ClearTransient(StrPcb *pcb)
{
    pcb->timer30 = 0;
    pcb->value34 = 0;
    pcb->value38 = 0;
    pcb->timer3C = 0;
    pcb->value40 = 0;
}

static inline void StrPcb_SetNeutralCommands(StrPcb *pcb)
{
    pcb->dirty18 = 1; pcb->command2D = 0x2D;
    pcb->dirty18 = 1; pcb->command2E = 0x14;
    pcb->dirty18 = 1; pcb->command2F = 0;
    pcb->dirty18 = 1; pcb->counter14 = 0;
    StrPcb_ClearTransient(pcb);
}

static inline void StrPcb_ResetNeutralDefault(StrPcb *pcb)
{
    pcb->value4C = (-0.016666668f);
    StrPcb_SetNeutralCommands(pcb);
}

static inline u8 StrPcb_HasErrorInline(StrPcb *pcb)
{
    if ((char)pcb->errorCode[0] == 'E') {
        if ((char)pcb->errorCode[1] != '0' || (char)pcb->errorCode[2] != '0') {
            return 1;
        }
    }
    return pcb->stickyError5C;
}

#endif
