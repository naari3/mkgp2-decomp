#ifndef GAME_TYPES_HUDRESSET_H
#define GAME_TYPES_HUDRESSET_H

/*
 * HudResSet: the challenge result record panel's sprite set
 * (game/clCSResultChallenge.cpp). The constructor builds
 * the member arrays itself and its exception table names their
 * destructors.
 *
 * Include game/types/TextManager.h first with the knobs the unit needs.
 */
#include "game/types/ResTrio.h"
#include "game/types/TextManager.h"

struct HudResState {
    /* state: the tail opens, the texts fade in, the extra line (AnimExtra;
     * skipped when skipCheck is 0) and the result line (AnimResult) play,
     * then FINISH reads the pad once and DONE stops. */
    enum State { HUD_OPEN, HUD_TEXT_IN, HUD_EXTRA, HUD_RESULT, HUD_FINISH, HUD_DONE };
    int state;
    int layer;
    int timer;
    unsigned char skipCheck;
    HudResState(int ly) : state(HUD_OPEN), layer(ly), timer(0), skipCheck(0) {}
};

struct HudResSet : HudResState {
    HudResSet(int coins, int score, int ly);
    ResCtrl res[11];
    TextManager texts[3];
    ResTrio tail;
    ~HudResSet() {}
    void Update();
    void Draw();
    void AnimResult();
    void AnimExtra();
    void SetScale(int first, int end, float scale);        /* of res[first..end) */
    void SetColor(int first, int end, unsigned int color);
    void SetTailScale(float sx, float sy);
};

#endif /* GAME_TYPES_HUDRESSET_H */
