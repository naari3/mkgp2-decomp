#ifndef CONTINUE_SCENE_PRIVATE_H
#define CONTINUE_SCENE_PRIVATE_H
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
extern unsigned char g_continueChosen;
extern unsigned char g_continueAsBattleGuest;
extern unsigned char g_continueAfterGpClear;
#include "game/clGame.h"
extern clRankLog *g_rankLog;
extern PlayerData g_playerData;
extern const char *g_continueCreditFormats[2];
#include "game/types/BackupData.h"
extern BackupData g_backupData;
int CreditMgr_GetPlayState(int slot);
int CreditMgr_GetCoinsNeeded(int slot);
bool CreditMgr_TryConfirmPlay(int slot);






void SpritePairOwner_dtor(SpritePairOwner *p, int flag);
void SpritePairOwner_Reset(SpritePairOwner *p);


void UiSE_CountdownTick(int t);
void TitleStats_ResetRaceStagingState(clRankLog *log);
void RankLog_OnRoundComplete(clRankLog *log);
void DebugPrintf(const char *fmt, ...);
int sprintf(char *buf, const char *fmt, ...);
unsigned char PlayerData_AllCupsCleared3rd(PlayerData *data, int cc);
unsigned char PlayerData_HasReachedRound(PlayerData *data, int cc, int cup, int round);
}

#include "game/singleton/TimerDisp.h"

#include "game/singleton/RankLog.h"

#include "game/CreditIds.h"
/* Free play, or no more coins needed for one more race. */
static inline bool HasEnoughCredit() {
    if (CreditMgr_GetPlayState(CREDIT_SLOT_GAME) == PLAYSTATE_FREE_PLAY) {
        return 1;
    }
    if (CreditMgr_GetCoinsNeeded(CREDIT_SLOT_NEXT_RACE) == 0) {
        return 1;
    }
    return 0;
}

#include "game/types/CoinPromptHolder.h"

#include "game/types/CoinCounter.h"

struct ContinueScene : clMnCardT0Interface {
    int retries;
    int coins;
    unsigned char creditReady;
    unsigned char started;
    CoinCounter *counter;
    ChoicePanel *detail;
    CoinPromptHolder prompt;
    ContinueScene(int id);
    ~ContinueScene();
    virtual void _key4();
    void Update();
    void Confirm();
    void Cancel();
};


#endif
