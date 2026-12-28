#ifndef GAME_RACE_DIGIT_GAP_PRIVATE_H
#define GAME_RACE_DIGIT_GAP_PRIVATE_H
#include "game/RaceDigitsPrivate.h"
extern "C" {
#include "game/RaceClock.h"
extern const DigitPosition g_raceDigitPositions[2][4];
int GetDisplayBufferIndex(void);
unsigned char CardRwAvailable_Get();
unsigned char CardRwOff_Get();
unsigned char Sci2Card_IsCardInReader();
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
