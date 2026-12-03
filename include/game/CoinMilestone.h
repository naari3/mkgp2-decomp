#ifndef GAME_COINMILESTONE_H
#define GAME_COINMILESTONE_H

/* Coin mileage milestone (93 entries at g_coinMilestones). */
typedef struct CoinMilestone {
    int threshold;
    int type;
    int param;
#ifdef __cplusplus
    CoinMilestone(int threshold_, int type_, int param_) : threshold(threshold_), type(type_), param(param_) {}
#endif
} CoinMilestone;

#ifdef __cplusplus
extern "C" {
#endif
extern CoinMilestone g_coinMilestones[93];
#ifdef __cplusplus
}
#endif

#endif
