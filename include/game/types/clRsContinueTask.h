#ifndef GAME_TYPES_CLRSCONTINUETASK_H
#define GAME_TYPES_CLRSCONTINUETASK_H
#include "game/clFlow.h"
#include "game/PlayerData_IsUraUnlocked.h"
#include "game/PlayerDataCard.h"
#include "game/types/clRankLog.h"
#include "game/TitleDisplay.h"
#include "game/FlowScene.h"
#include "game/PlayerData.h"
#include "game/types/RoundResult.h"
#include "game/types/FlowPanel.h"
#include "game/types/SpritePairOwner.h"
#include "game/types/ChoicePanel.h"
#include "game/types/clTimerDisp.h"
#include "game/singleton/TimerDisp.h"
#include "game/CreditReady.h"
#include "game/types/CoinCounter.h"
#include <memory>
#include "game/types/str_fns.h"
#include "game/types/clMnCardClasses.h"

/* Continue (insert coin) flow scene @ 0x8024D764..0x8024E338.
 *
 * clRsContinueTask derives from clMnCardT0Interface (vtable
 * __vt__16clRsContinueTask). CoinCounter (0x10 bytes) is defined first so CW
 * auto-inlines its methods into the scene; its out-of-line copies are the
 * functions at the end of the range. */

struct TitleDisplay;
class clRankLog;

extern "C" {
extern const int g_continueTimerStart;
extern const char *g_continueCreditFormats[2];

struct PlayerData;
}

// The task of the continue screen (RsContinue00.cpp). The destructor is
// its key function.
struct clRsContinueTask : clMnCardT0Interface {
    /* state: Update's steps of the grand prix continue prompt (6 is not
     * used; clRsContinueTaskBT has the battle version) */
    enum State {
        STATE_INIT = 0,
        STATE_FADE_IN = 1,
        STATE_SELECT = 2,       /* Select: continue or quit */
        STATE_CHOOSE_YES = 3,   /* ChooseYes: move the choice to yes once the credit is in */
        STATE_CHOOSE_NO = 4,    /* ChooseNo: the countdown ran out on yes: move to no and close */
        STATE_COIN_COUNT = 5,   /* Continue without enough credit: the "N more coins" panel */
        STATE_CLOSE = 7,
        STATE_FINISH = 8        /* until the list and the panel are closed */
    };
    virtual ~clRsContinueTask();
    virtual void Finish();
    virtual void run();
    virtual void Draw();
    int timerRestarts;          /* 1 once yes without credit has given the countdown again */
    int coins;                  /* the coin count last seen */
    unsigned char creditReady;  /* the credit was enough last frame */
    unsigned char readyShown;   /* the choice has already jumped to yes once */
    CoinCounter *counter;
    ChoicePanel *choice;
    std::auto_ptr<SpritePairOwner> prompt;
    clRsContinueTask(int id);
    void Select();
    void ChooseNo();
    void ChooseYes();
};
#endif
