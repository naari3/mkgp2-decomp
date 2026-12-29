#ifndef GAME_TYPES_CLRSCONTINUETASK_H
#define GAME_TYPES_CLRSCONTINUETASK_H
#include "game/clFlow.h"
#include "game/PlayerData_IsUraUnlocked.h"
#include "game/PlayerDataCard.h"
#include "game/types/clRankLog.h"
#include "game/ItemDisplay.h"
#include "game/ChoicePanel.h"
#include "game/FlowScene.h"
#include "game/types/PlayerData.h"
#include "game/types/RoundResult.h"
#include "game/types/FlowPanel.h"
#include "game/types/SpritePairOwner.h"
#include "game/types/ChoicePanel.h"
#include "game/types/clTimerDisp.h"
#include "game/singleton/TimerDisp.h"
#include "game/CreditReady.h"
#include "game/types/CoinCounter.h"

/*
 * Continue (insert coin) flow scene @ 0x8024D764..0x8024E338.
 *
 * RsContinue00 derives from clMnCardT0Interface (vtable __vt__16clRsContinueTask). CoinCounter
 * (0x10 bytes) is defined first so CW auto-inlines its methods into the
 * scene; its out-of-line copies are the functions at the end of the range.
 */

struct ItemDisplay;
class clRankLog;

extern "C" {
extern const int g_continueTimerStart;
extern const char *g_continueCreditFormats[2];

struct PlayerData;
}

extern "C++" {
#include <memory>
#include "game/types/str_fns.h"
}

struct ContinueScene : clMnCardT0Interface {
    int retries;
    int coins;
    unsigned char creditReady;
    unsigned char started;
    CoinCounter *counter;
    ChoicePanel *detail;
    std::auto_ptr<SpritePairOwner> prompt;
    ContinueScene(int id);
    ~ContinueScene();
    virtual void _key4();
    void Update();
    void Confirm();
    void Cancel();
};
#include "game/types/clMnCardClasses.h"

// The task of the continue screen (RsContinue00.cpp). The destructor is
// its key function.
struct clRsContinueTask : clMnCardT0Interface {
    /* state: Update's steps of the grand prix continue prompt (6 is not
     * used; clRsContinueTaskBT has the battle version) */
    enum State {
        STATE_INIT = 0,
        STATE_FADE_IN = 1,
        STATE_SELECT = 2,       /* Select: continue or quit */
        STATE_CANCEL = 3,       /* Cancel */
        STATE_CONFIRM = 4,      /* Confirm */
        STATE_COIN_COUNT = 5,   /* Continue without enough credit: the "N more coins" panel */
        STATE_CLOSE = 7,
        STATE_FINISH = 8        /* until the list and the panel are closed */
    };
    virtual ~clRsContinueTask();
    virtual void Finish();
    virtual void Update();
    virtual void Draw();
    int retries;
    int coins;
    unsigned char creditReady;
    unsigned char started;
    unsigned char align32[2];
    CoinCounter *counter;
    ChoicePanel *detail;
    std::auto_ptr<SpritePairOwner> prompt;
    clRsContinueTask(int id);
    void Select();
    void Confirm();
    void Cancel();
};
#endif
