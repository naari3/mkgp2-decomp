#ifndef GAME_RACE_DIGIT_GAP_PRIVATE_H
#define GAME_RACE_DIGIT_GAP_PRIVATE_H

#include "game/clGame.h"
#include "game/Sci2CardRW.h"
#include "game/BootDispatcher.h"

#include "game/RaceDigitsPrivate.h"
extern "C" {
#include "game/RaceClock.h"
extern const DigitPosition g_raceDigitPositions[2][4];
}
struct AdvanceCard : DigitHudBase {
    int layer;
    int sprite;
    int state,enabled;
    std::auto_ptr<clFloatCounter> slide,scale;
    AdvanceCard(int);
    virtual void Key();
};
#endif
