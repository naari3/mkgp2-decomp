/* The JVS I/O board's samples (0x80039780..0x80039A78): the four players'
 * buttons, the operator buttons, the analog channels and the coin counters,
 * polled once a frame. clInputJAMMA turns them into axes and button masks;
 * the card, calibration and backup screens read them directly.
 *
 * A file of its own: clInputJAMMA::Initialize calls JvsInput_ClearBuffers,
 * which automatic inlining would expand if it stood in the same file, and
 * these two functions own the whole .bss of the range. Their original names
 * are not known. Compiled with `-inline deferred,auto`, so the functions stand
 * in the reverse of their address order. */
#include "game/JvsInput.h"

extern "C" {
#include "game/types/mem_fns.h"
int AmJvs_GetBaseStatus(void); /* triforce/amjvs.h declares it with other types than this unit uses */
int AmJvs_GetNodeCount(void); /* triforce/amjvs.h declares it with other types than this unit uses */
int AmJvs_GetSwitchInfo(int node, unsigned char *players, unsigned char *width); /* triforce/amjvs.h declares it with other types than this unit uses */
int AmJvs_GetAnalogInfo(int node, unsigned char *channels, unsigned char *width); /* triforce/amjvs.h declares it with other types than this unit uses */
int AmJvs_GetCoinSlotCount(int node, unsigned char *counters); /* triforce/amjvs.h declares it with other types than this unit uses */
int AmJvs_GetSwitchByte(int node, unsigned char player, unsigned char byte); /* triforce/amjvs.h declares it with other types than this unit uses */
int AmJvs_GetAnalog(int node, unsigned char channel); /* triforce/amjvs.h declares it with other types than this unit uses */
int AmJvs_GetCoin(int node, unsigned char counter); /* triforce/amjvs.h declares it with other types than this unit uses */
#include "triforce/amuart.h"
unsigned short g_jvsOperatorBits[16];
volatile unsigned short g_jvsPlayerButtons[16];
}

void JvsInput_ClearBuffers()
{
    memset((void *)g_jvsPlayerButtons, 0, sizeof(g_jvsPlayerButtons));
    memset(g_jvsOperatorBits, 0, sizeof(g_jvsOperatorBits));
}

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

int JvsInput_Poll()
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
