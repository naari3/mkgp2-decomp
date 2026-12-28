#ifndef CONTINUE_SCENE_PRIVATE_H
#define CONTINUE_SCENE_PRIVATE_H

#include "game/Debug.h"
#include "game/clFlow.h"
#include "game/UISeHelpers.h"
#include "game/PlayerData_IsUraUnlocked.h"
#include "game/PlayerDataCard.h"

#include "game/types/clRankLog.h"
#include "game/ItemDisplay.h"

#include "game/ChoicePanel.h"
/*
 * Continue (insert coin) flow scene @ 0x8024D764..0x8024E338.
 *
 * RsContinue00 derives from clMnCardT0Interface (vtable __vt__16clRsContinueTask). CoinCounter
 * (0x10 bytes) is defined first so CW auto-inlines its methods into the
 * scene; its out-of-line copies are the functions at the end of the range.
 */

#include "game/FlowScene.h"
#include "game/types/PlayerData.h"
#include "game/types/RoundResult.h"

#include "game/types/FlowPanel.h"

#include "game/types/SpritePairOwner.h"

#include "game/types/ChoicePanel.h"

#include "game/types/clTimerDisp.h"

struct ItemDisplay;
class clRankLog;

extern "C" {
#include "game/clFlowItem.h"
extern const int g_continueTimerStart;
#include "game/clGame.h"
#include "game/types/teSingleton.h"
extern const char *g_continueCreditFormats[2];
#include "game/types/BackupData.h"
#include "game/CreditMgr.h"

int sprintf(char *buf, const char *fmt, ...);
struct PlayerData;
}

#include "game/singleton/TimerDisp.h"

#include "game/CreditIds.h"
#include "game/CreditReady.h"
extern "C++" {
#include <memory>
}

#include "game/types/CoinCounter.h"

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

#endif
