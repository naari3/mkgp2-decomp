#include <triforce/amcoin_private.h>
#include <stdio.h>
#include <string.h>

static inline u32 GetCoinMul(s32 i) {
    CoinConfig* cfg = &Coin.cfg;
    OSSemaphore* sem = &Coin.sem;
    u32 mul;

    OSWaitSemaphore(sem);
    if (Coin.cfg.separate == 1) {
        mul = cfg->coinMul[0];
    } else {
        mul = cfg->coinMul[i & 1];
    }
    OSSignalSemaphore(sem);
    return mul;
}

static inline u32 GetCoinStatsIndex(u32 chute, u32 index) {
    return chute == 2 ? index + 2 : index;
}

static inline void AddCoinStats(u32 buttons, u32 idx, s32 coins, s32 credits) {
    if ((buttons & 0x80000000) || idx > 3) {
        return;
    }
    {
        CoinStats* stats = &Coin.stats;
        OSSemaphore* sem = &Coin.sem;
        OSWaitSemaphore(sem);
        stats->coins[idx] += coins;
        stats->totalCoins += coins;
        stats->paidCredits += credits;
        stats->allCredits += credits;
        Coin.dirty[2] = 1;
        OSSignalSemaphore(sem);
    }
}

s32 AmCoin_UpdateChute(u32 chute, s32 n, u16* counters, u32 buttons) {
    u32 idx;
    s32 added;
    s32 i;
    CoinState* st = &Coin;
    s32 d;
    CoinChute* c;
    u32 bits;

    if (chute > st->numChutes || (chute != 0 && counters == NULL)) {
        return 1;
    }
    c = &Coin.chute[chute];
    if (chute != 0 && Coin.chuteMode[chute] != 0) {
        if (n > 4) {
            n = 4;
        }
        for (i = 0; i < n; i++) {
            if (!((counters[i] | c->count[i]) & ~0x3FFF)) {
                d = (counters[i] - c->count[i]) & 0xFFF;
                if (d > 0) {
                    u32 slot;
                    slot = AmCoin_ChuteToSlot(chute, i);
                    idx = GetCoinStatsIndex(chute, i);
                    added = AmCoin_InsertCoins(slot, d * GetCoinMul(i));
                    AddCoinStats(buttons, idx, d, added);
                    if (!(counters[i] & 0xFFF)) {
                        AmCoin_PushEvent(1, chute, i + 1, counters[i] & ~0xFFF);
                    }
                }
            }
            c->count[i] = counters[i];
        }
    }
    if (chute == 0 && Coin.chuteMode[chute] != 0) {
        for (i = 0; i < 4; i++) {
            if ((1 << i) & (c->prev & ~buttons)) {
                u32 slot;
                slot = AmCoin_ChuteToSlot(chute, i);
                added = AmCoin_InsertCoins(slot, GetCoinMul(i));
                AddCoinStats(buttons, i, 1, added);
                if (st->cfg.serviceSplit == 0) {
                    c->count[0]++;
                } else {
                    c->count[i]++;
                }
            }
        }
        if (c->timer == 0) {
            bits = 0;
            for (i = 0; i < 4; i++) {
                if (c->count[i] != 0) {
                    c->count[i]--;
                    bits |= 1 << i;
                }
            }
            if (bits != 0) {
                AmCoin_PushEvent(2, bits, 0, 0);
                c->timer = 13;
            }
        } else {
            c->timer--;
        }
    }
    if (Coin.chuteMode[chute] != 0) {
        for (i = 0; i < 4; i++) {
            if (buttons & (1 << (i + 4))) {
                if (++c->hold[i] == 7) {
                    added = AmCoin_AddService(AmCoin_ChuteToSlot(chute, i), 1);
                    if (!(buttons & 0x80000000)) {
                        OSWaitSemaphore(&Coin.sem);
                        Coin.stats.serviceCredits += added;
                        Coin.stats.allCredits += added;
                        Coin.dirty[2] = 1;
                        OSSignalSemaphore(&Coin.sem);
                    }
                }
            } else {
                c->hold[i] = 0;
            }
        }
    }
    c->prev = buttons;
    return 0;
}

