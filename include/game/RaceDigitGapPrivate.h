#ifndef GAME_RACE_DIGIT_GAP_PRIVATE_H
#define GAME_RACE_DIGIT_GAP_PRIVATE_H
#include "game/RaceDigitsPrivate.h"
extern "C" {
extern int g_totalLaps;
extern const DigitPosition g_raceDigitPositions[2][4];
int GetDisplayBufferIndex();
unsigned char ServiceEnable_Get();
unsigned char ServiceValue_Get();
unsigned char Sci2Card_IsCardInReader();
struct LapNode { LapNode *prev,*next; float value; };
void RaceDigitList_Insert(void *, DigitList *, LapNode **,float *);
}
struct AdvanceCard : DigitHudBase {
    int layer;
    int sprite;
    int state,enabled;
    std::auto_ptr<clFloatCounter> slide,scale;
    AdvanceCard(int);
    virtual void Key();
};
static inline void HideDigitPanel(DigitPanel *p) {
    if(p && p->state<5) {
        p->state=5;
        p->slide->Set(0.0f,220.0f,7);
        for(int i=0;i<10;i++) p->tweens[i].Set(0.0f,220.0f,7);
        p->reveal->Set(10,0,20);
    }
}
#endif
