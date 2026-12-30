/* The JVS I/O board's samples: the four players' buttons, the operator
 * buttons, the analog channels and the coin counters, polled once a frame.
 * clInputJAMMA turns them into axes and button masks; the card, calibration
 * and backup screens read them directly.
 *
 * A file of its own: clInputJAMMA::Initialize calls JvsInput_ClearBuffers,
 * which automatic inlining would expand if it stood in the same file, and
 * these two functions own the whole .bss of the range. Their original names
 * are not known. Compiled with `-inline deferred,auto`, so the functions stand
 * in the reverse of their address order. */
#include "game/JvsInput.h"

#include "game/types/mem_fns.h"
#include "triforce/amuart.h"
extern "C" {
/* triforce/amjvs.h returns unsigned char from AmJvs_GetBaseStatus and
 * AmJvs_GetNodeCount and takes unsigned long channels; with the header the
 * code changes, so this unit keeps its own view. */
int AmJvs_GetBaseStatus();
int AmJvs_GetNodeCount();
int AmJvs_GetSwitchInfo(int node, unsigned char *players, unsigned char *width);
int AmJvs_GetAnalogInfo(int node, unsigned char *channels, unsigned char *width);
int AmJvs_GetCoinSlotCount(int node, unsigned char *counters);
int AmJvs_GetSwitchByte(int node, unsigned char player, unsigned char byte);
int AmJvs_GetAnalog(int node, unsigned char channel);
int AmJvs_GetCoin(int node, unsigned char counter);
}
JvsOperatorInput g_jvsOperatorInput;
volatile JvsButtons g_jvsPlayerButtons[4];

void JvsInput_ClearBuffers() {
    memset((void *)g_jvsPlayerButtons, 0, sizeof(g_jvsPlayerButtons));
    memset(&g_jvsOperatorInput, 0, sizeof(g_jvsOperatorInput));
}

static int PressedButtons(volatile JvsButtons *buttons) {
    unsigned short current = buttons->current;
    unsigned short previous = buttons->previous;
    return current & ~previous;
}

static int ReleasedButtons(volatile JvsButtons *buttons) {
    int previous = buttons->previous;
    int current = buttons->current;
    return previous & ~current;
}

/* Reads the JVS boards once a frame: the operator switches (test, service,
 * from the base status and each board's system byte), up to 4 players' two
 * switch bytes, 8 analog channels and 4 coin counters, from the last node
 * and the one before it; then each player's and the operator's pressed and
 * released edges, and steps the UART. */
int JvsInput_Poll() {
    int node;

    unsigned short operatorBits = AmJvs_GetBaseStatus();
    unsigned char playerIndex = 0;
    unsigned char analogIndex = 0;
    unsigned char counterIndex = 0;
    unsigned int invertedOperatorBits = ~operatorBits;
    volatile JvsButtons *p = g_jvsPlayerButtons;
    for (int player = 0; player < 4; ++player, ++p) {
        p->previous = p->current;
    }
    g_jvsOperatorInput.buttons.previous = g_jvsOperatorInput.buttons.current;
    operatorBits = (unsigned short)(invertedOperatorBits << 8);
    node = AmJvs_GetNodeCount();
    for (;;) {
        unsigned char playerCount;
        unsigned char buttonWidth;
        unsigned char analogCount;
        unsigned char counterCount;
        int i;
        AmJvs_GetSwitchInfo(node, &playerCount, &buttonWidth);
        if (playerCount > 4) {
            playerCount = 4;
        }
        AmJvs_GetAnalogInfo(node, &analogCount, 0);
        if (analogCount > 8) {
            analogCount = 8;
        }
        AmJvs_GetCoinSlotCount(node, &counterCount);
        if (counterCount > 4) {
            counterCount = 4;
        }
        operatorBits |= AmJvs_GetSwitchByte(node, 0xFF, 0);
        for (i = 0; i < playerCount; ++i) {
            if (playerIndex < 4) {
                volatile JvsButtons *p = &g_jvsPlayerButtons[playerIndex++];
                p->current = AmJvs_GetSwitchByte(node, i, 0);
                p->current |= (unsigned int)AmJvs_GetSwitchByte(node, i, 1) << 8;
            }
        }
        for (i = 0; i < analogCount; ++i) {
            if (analogIndex < 8) {
                g_jvsOperatorInput.analog[analogIndex++] = AmJvs_GetAnalog(node, i);
            }
        }
        for (i = 0; i < counterCount; ++i) {
            if (counterIndex < 4) {
                g_jvsOperatorInput.coins[counterIndex++] = AmJvs_GetCoin(node, i);
            }
        }
        if (node <= AmJvs_GetNodeCount() - 2) {
            break;
        }
        --node;
    }
    unsigned short previous = g_jvsOperatorInput.buttons.previous;
    for (int player = 0; player < 4; ++player) {
        g_jvsPlayerButtons[player].pressed = PressedButtons(&g_jvsPlayerButtons[player]);
        g_jvsPlayerButtons[player].released = ReleasedButtons(&g_jvsPlayerButtons[player]);
    }
    g_jvsOperatorInput.buttons.current = operatorBits;
    g_jvsOperatorInput.buttons.pressed = operatorBits & ~previous;
    g_jvsOperatorInput.buttons.released = previous & ~operatorBits;
    AmUart_Update();
    return 1;
}
