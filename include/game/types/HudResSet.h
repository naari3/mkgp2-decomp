#ifndef GAME_TYPES_HUDRESSET_H
#define GAME_TYPES_HUDRESSET_H

/*
 * HudResSet: the challenge result record panel's sprite set
 * (game/clCSResultChallenge.cpp). The constructor (HudResSet_ctor) builds
 * the member arrays itself and its exception table names their
 * destructors.
 *
 * Include game/types/TextManager.h first with the knobs the unit needs.
 */
#include "game/types/ResTrio.h"
#include "game/types/TextManager.h"

struct HudResState {
    int state;
    int layer;
    int timer;
    unsigned char skipCheck;
    HudResState(int ly) : state(0), layer(ly), timer(0), skipCheck(0) {}
};

struct HudResSet : HudResState {
    HudResSet(int coins, int score, int ly);
    ResCtrl res[11];
    TextManager texts[3];
    ResTrio tail;
    ~HudResSet() {}
    void Update();
    void AnimResult();
    void AnimExtra();
    void SetScale(int first, int end, float scale);        /* of res[first..end) */
    void SetColor(int first, int end, unsigned int color);
};

#endif /* GAME_TYPES_HUDRESSET_H */
