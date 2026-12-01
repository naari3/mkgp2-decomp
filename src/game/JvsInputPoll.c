enum { CURRENT, PREVIOUS, PRESSED, RELEASED };
enum { PLAYER_STRIDE = 4, ANALOG_BASE = 4, COUNTER_BASE = 12 };

extern volatile unsigned short g_jvsPlayerButtons[16];
extern unsigned short g_jvsOperatorBits[16];
/* The game reads word-sized return values at these two SDK call sites. */
#ifdef __MWERKS__
extern int fn_8028B090(void);
extern int fn_8028B0B4(void);
extern int fn_8028AF48(int node, unsigned char *players, unsigned char *width);
extern int fn_8028A808(int node, unsigned char *channels, unsigned char *width);
extern int fn_8028ACEC(int node, unsigned char *counters);
extern int fn_8028AE64(int node, unsigned char player, unsigned char byte);
extern int fn_8028A740(int node, unsigned char channel);
extern int fn_8028AC1C(int node, unsigned char counter);
extern int fn_80293580(void);
#else
#include "triforce/amjvs_internal.h"
#endif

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

int JvsInput_PollAndUpdate(void)
{
    unsigned short *operatorEdges;
    unsigned short operatorBits;
    unsigned int invertedOperatorBits;
    int node;
    unsigned char playerIndex, analogIndex, counterIndex;
    unsigned char playerCount, buttonWidth, analogCount, counterCount;

    operatorBits = fn_8028B090();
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
    node = fn_8028B0B4();
    for (;;) {
        int i;
        fn_8028AF48(node, &playerCount, &buttonWidth);
        if (playerCount > 4) playerCount = 4;
        fn_8028A808(node, &analogCount, 0);
        if (analogCount > 8) analogCount = 8;
        fn_8028ACEC(node, &counterCount);
        if (counterCount > 4) counterCount = 4;
        operatorBits |= fn_8028AE64(node, 0xFF, 0);
        for (i = 0; i < playerCount; ++i) {
            if (playerIndex < 4) {
                volatile unsigned short *p = &g_jvsPlayerButtons[(unsigned char)playerIndex++ * 4];
                *p = fn_8028AE64(node, (unsigned char)i, 0);
                *p |= (unsigned int)fn_8028AE64(node, (unsigned char)i, 1) << 8;
            }
        }
        for (i = 0; i < analogCount; ++i) {
            if (analogIndex < 8) {
                g_jvsOperatorBits[ANALOG_BASE + analogIndex++] = fn_8028A740(node, (unsigned char)i);
            }
        }
        for (i = 0; i < counterCount; ++i) {
            if (counterIndex < 4) {
                g_jvsOperatorBits[COUNTER_BASE + counterIndex++] = fn_8028AC1C(node, (unsigned char)i);
            }
        }
        if (node <= fn_8028B0B4() - 2) break;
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
    fn_80293580();
    return 1;
}
