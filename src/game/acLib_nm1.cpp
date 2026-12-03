/* acLib JVS coin and service input polling. */
#include "game/acLib_private.h"

static inline void ReadCoinPulse(unsigned int service, unsigned int *counts, int channel, unsigned int &pressed) {
    unsigned int mask = 1u << channel;
    if (!(service & mask)) {
        if (counts[channel] != 0) {
            counts[channel]--;
            pressed |= mask;
        }
    } else {
        counts[channel] = 0;
    }
}

extern "C" int AcLib_PollBoardCoins(int board, int id) {
    int a;
    unsigned char *data;
    unsigned char b;
    unsigned char players;
    unsigned char bits;
    unsigned int coin;
    unsigned int u;
    unsigned int service;
    unsigned int pressed;

    board = (unsigned char)board;
    if (AmJvs_GetCoins(board, &a, &b)) {
        return 1;
    }
    if (AmJvs_GetSwitches(board, &data, &players, &bits)) {
        return 1;
    }
    bits = (bits + 7) / 8;
    coin = 0;
    service = 0;
    for (u = 0; u < players; u++) {
        unsigned char v = data[u * bits + 1];
        if (v & 0x40) {
            coin |= 1u << (u + 4);
        }
        if (v & 0x80) {
            service |= 1u << (u + 4);
        }
    }

    int i;
    int prev;
    long cur;
    acLib_nm1_bss_80679E34[acLib_tail_bss_806D1AD4] = coin;
    if (++acLib_tail_bss_806D1AD4 >= 8) {
        acLib_tail_bss_806D1AD4 = 0;
    }
    cur = acLib_tail_bss_806D1AD4;
    {
        int t = cur - 1;
        prev = 7;
        if (t >= 0) {
            prev = t;
        }
    }
    cur -= 2;
    for (i = 0; i < 32; i++) {
        unsigned int mask = 1u << i;
        if (!(acLib_nm1_bss_80679E34[prev] & mask)) {
            int k = cur;
            int n = 7;
            int j;
            for (j = 0; j < 7; j++) {
                if (k < 0) {
                    k = 7;
                }
                if (acLib_nm1_bss_80679E34[k] & mask) {
                    n--;
                }
                k--;
            }
            if (n <= 0) {
                acLib_nm1_bss_80679E54[i] = 8;
            }
        }
    }

    pressed = 0;
    if (g_acLibCoinInputDisabled == 0) {
        for (int channel = 0; channel < 32; channel++) {
            ReadCoinPulse(service, acLib_nm1_bss_80679E54, channel, pressed);
        }
    }
    AmCoin_UpdateChute(id, b, a, pressed);
    return 0;
}
