/* CoinSystem_RemoveCoins (0x8013A5BC): take up to `n` coins away from
 * `owner`. Coins in state 4 that belong to the owner are counted; every coin
 * of the owner then loses that many from its counter, and coins whose counter
 * drops below zero are released (state 5) with staggered timers following the
 * already released ones. Stores the number of coins the owner still holds in
 * owner+0x2CC and returns the number removed. */

#include "game/types/Coin.h"

extern Coin *g_coinRows;
extern int g_coinRowCount;

int CoinSystem_RemoveCoins(CoinKart *owner, int n)
{
    int removed;
    int held;
    float t;
    Coin *c;

    if (g_coinRowCount == 0) {
        return 0;
    }
    if (owner == 0 || n <= 0) {
        return 0;
    }
    removed = 0;
    held = 0;
    t = 0.0f;
    for (c = g_coinRows; c < g_coinRows + g_coinRowCount; c++) {
        if (c->owner == owner) {
            if (c->state == 4) {
                removed++;
            } else if (c->state == 5 && c->timer >= t) {
                t = 5.0f + c->timer;
            }
        }
    }
    if (removed > n) {
        removed = n;
    }
    for (c = g_coinRows; c < g_coinRows + g_coinRowCount; c++) {
        if (c->owner == owner && c->count >= 0) {
            c->count -= removed;
            if (c->count < 0) {
                c->mode = 1;
                c->state = 5;
                c->timer = t;
                c->scale = 0.0f;
                t += 5.0f;
            } else {
                held++;
            }
        }
    }
    owner->coins = held;
    return removed;
}
