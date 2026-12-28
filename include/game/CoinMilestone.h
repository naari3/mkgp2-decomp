#ifndef GAME_COINMILESTONE_H
#define GAME_COINMILESTONE_H

/* Coin mileage milestone (93 entries at g_coinMilestones). */
typedef struct CoinMilestone {
    int threshold;
    int type;
    int param;
    CoinMilestone(int threshold_, int type_, int param_) : threshold(threshold_), type(type_), param(param_) {}
} CoinMilestone;

extern "C" {
extern CoinMilestone g_coinMilestones[93];
}

#endif
