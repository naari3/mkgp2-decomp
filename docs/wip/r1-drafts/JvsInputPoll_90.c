/*
 * Complete NonMatching draft for 0x80039780..0x80039A34.
 * Three bounded approaches reached 63.231213%, not byte-identical.
 * CW groups snapshot/edge loads before stores, removes the target reloads,
 * retains an extra player-buffer base web, and saves r21 instead of r22.
 * Observed 16-halfword buffers, not a complete runtime class definition.
 */
enum { CURRENT, PREVIOUS, PRESSED, RELEASED };
enum { PLAYER_STRIDE = 4, ANALOG_BASE = 4, COUNTER_BASE = 12 };

extern volatile unsigned short g_jvsPlayerButtons[16];
extern unsigned short g_jvsOperatorBits[16];
extern int AmJvs_GetBaseStatus(void);
extern int AmJvs_GetNodeCount(void);
extern int AmJvs_GetSwitchInfo(int node, unsigned char *players, unsigned char *width);
extern int AmJvs_GetAnalogInfo(int node, unsigned char *channels, unsigned char *width);
extern int AmJvs_GetCoinSlotCount(int node, unsigned char *counters);
extern int AmJvs_GetSwitchByte(int node, unsigned char player, unsigned char byte);
extern int AmJvs_GetAnalog(int node, unsigned char channel);
extern int AmJvs_GetCoin(int node, unsigned char counter);
extern int AmUart_Update(void);

int JvsInput_PollAndUpdate(void)
{
    unsigned short *operatorEdges;
    unsigned short operatorBits;
    unsigned short raw;
    int node;
    unsigned char playerIndex, analogIndex, counterIndex;
    unsigned char playerCount, buttonWidth, analogCount, counterCount;

    raw = AmJvs_GetBaseStatus();
    playerIndex = 0;
    analogIndex = 0;
    counterIndex = 0;
    g_jvsPlayerButtons[PREVIOUS] = g_jvsPlayerButtons[CURRENT];
    operatorEdges = g_jvsOperatorBits;
    operatorEdges[PREVIOUS] = operatorEdges[CURRENT];
    g_jvsPlayerButtons[PLAYER_STRIDE + PREVIOUS] = g_jvsPlayerButtons[PLAYER_STRIDE + CURRENT];
    g_jvsPlayerButtons[2 * PLAYER_STRIDE + PREVIOUS] = g_jvsPlayerButtons[2 * PLAYER_STRIDE + CURRENT];
    operatorBits = ~raw;
    operatorBits = (unsigned char)operatorBits << 8;
    g_jvsPlayerButtons[3 * PLAYER_STRIDE + PREVIOUS] = g_jvsPlayerButtons[3 * PLAYER_STRIDE + CURRENT];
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
                *p |= AmJvs_GetSwitchByte(node, (unsigned char)i, 1) << 8;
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
        unsigned short previous = operatorEdges[PREVIOUS];
        g_jvsOperatorBits[PRESSED] = operatorBits & ~previous;
        g_jvsPlayerButtons[PRESSED] = g_jvsPlayerButtons[CURRENT] & ~g_jvsPlayerButtons[PREVIOUS];
        g_jvsOperatorBits[CURRENT] = operatorBits;
        g_jvsPlayerButtons[RELEASED] = g_jvsPlayerButtons[PREVIOUS] & ~g_jvsPlayerButtons[CURRENT];
        g_jvsOperatorBits[RELEASED] = previous & ~operatorBits;
        g_jvsPlayerButtons[PLAYER_STRIDE + PRESSED] = g_jvsPlayerButtons[PLAYER_STRIDE + CURRENT] & ~g_jvsPlayerButtons[PLAYER_STRIDE + PREVIOUS];
        g_jvsPlayerButtons[PLAYER_STRIDE + RELEASED] = g_jvsPlayerButtons[PLAYER_STRIDE + PREVIOUS] & ~g_jvsPlayerButtons[PLAYER_STRIDE + CURRENT];
        g_jvsPlayerButtons[2 * PLAYER_STRIDE + PRESSED] = g_jvsPlayerButtons[2 * PLAYER_STRIDE + CURRENT] & ~g_jvsPlayerButtons[2 * PLAYER_STRIDE + PREVIOUS];
        g_jvsPlayerButtons[2 * PLAYER_STRIDE + RELEASED] = g_jvsPlayerButtons[2 * PLAYER_STRIDE + PREVIOUS] & ~g_jvsPlayerButtons[2 * PLAYER_STRIDE + CURRENT];
        g_jvsPlayerButtons[3 * PLAYER_STRIDE + PRESSED] = g_jvsPlayerButtons[3 * PLAYER_STRIDE + CURRENT] & ~g_jvsPlayerButtons[3 * PLAYER_STRIDE + PREVIOUS];
        g_jvsPlayerButtons[3 * PLAYER_STRIDE + RELEASED] = g_jvsPlayerButtons[3 * PLAYER_STRIDE + PREVIOUS] & ~g_jvsPlayerButtons[3 * PLAYER_STRIDE + CURRENT];
    }
    AmUart_Update();
    return 1;
}
