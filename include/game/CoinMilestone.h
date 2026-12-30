#ifndef GAME_COINMILESTONE_H
#define GAME_COINMILESTONE_H

/* What a milestone gives (csSceneCoinMilage's ItemWnd shows each kind). */
enum CoinMilestoneType {
    MILESTONE_TICKET = 0,       /* ItemWnd::ShowTicket */
    MILESTONE_ITEM = 1,         /* an item for the card (CardReward_PickForCharacter) */
    MILESTONE_VIEW_UNLOCK = 2,  /* the view change button */
    MILESTONE_ORIGINAL_KART = 3,/* the character's original kart */
    MILESTONE_KART_TUNE = 4     /* that kart tuned up */
};

/* Coin mileage milestone (93 entries at g_coinMilestones). */
/* The total coins that unlock the view change button. */
enum { COINS_VIEW_UNLOCK = 4000 };

struct CoinMilestone {
    int threshold;
    int type;
    int index; /* the n-th of its type: the row of the ticket or character table */
    CoinMilestone(int threshold_, int type_, int index_) : threshold(threshold_), type(type_), index(index_) {}
};

extern "C" {
extern CoinMilestone g_coinMilestones[93];
}

#endif
