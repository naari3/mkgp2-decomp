#ifndef CONTINUE_SCENE_PRIVATE_H
#define CONTINUE_SCENE_PRIVATE_H
/*
 * Continue (insert coin) flow scene @ 0x8024D764..0x8024E338.
 *
 * ContinueScene derives from clMnCardT0Interface (__vt__9clCGameKP __vt__16clRsContinueTask). CoinCounter
 * (0x10 bytes) is defined first so CW auto-inlines its methods into the
 * scene; its out-of-line copies are the functions at the end of the range.
 */

#include "game/FlowScene.h"
#include "game/types/PlayerData.h"

struct CoinWindow {
    int state;
    char pad04[0x1C];
    unsigned char visible;
    char pad21[0x47];
    CoinWindow();
};

#include "game/types/SpritePairOwner.h"

#include "game/types/ChoicePanel.h"

#include "game/types/clTimerDisp.h"

struct MsgParam {
    int a;
    int b;
    const char *c;
    const char *d;
    const char *e;
    int f;
    int g;
};

struct RoundResult {
    unsigned char pad00[2];
    unsigned char pending;
    unsigned char pad03;
    int cup;
    int round;
    char pad0C[8];
    unsigned char done;
};

struct ItemDisplay;
struct RankLog;

extern "C" {
extern clTimerDisp *g_flowCardFader;
extern const int lbl_806D1AB8;
extern unsigned char g_continueChosen;
extern unsigned char lbl_806D17F1;
extern unsigned char lbl_806D17F2;
extern int lbl_806D12C0;
extern RankLog *g_rankLog;
extern int g_gameMode;
extern int g_cupId;
extern int g_ccClass;
extern int g_roundIndex;
extern PlayerData g_playerData;
extern const char lbl_806DC020[4];
extern const char lbl_803F0848[];
extern const char ContinueScene_rodata_803F0860[];
extern const char lbl_803EFEA0[];
extern const char *lbl_806D0970[2];
#include "game/types/BackupData.h"
extern BackupData g_backupData;
extern const float lbl_806DC024;
extern const float lbl_806DC028;
extern const float lbl_806DC02C;
extern const float lbl_806DC030;
extern const float lbl_806DC014;
extern const float lbl_806DC010;
extern const float lbl_806DC00C;
int CreditMgr_GetPlayState(int slot);
int CreditMgr_GetCreditCount(int slot);
bool CreditMgr_TryConfirmPlay(int slot);
void FlowPanel_Destroy(CoinWindow *p, int flag);
void FlowPanel_Draw(CoinWindow *p);
void FlowPanel_Update(CoinWindow *p, bool on);
void FlowPanel_SetText(CoinWindow *p, const char *text, int line);
void FlowPanel_Close(CoinWindow *p);
void FlowPanel_Open(CoinWindow *p, MsgParam *param);
void SpritePairOwner_dtor(SpritePairOwner *p, int flag);
void SpritePairOwner_Reset(SpritePairOwner *p);
void SpritePairOwner_SetFrontPos(SpritePairOwner *p, float a, float b);
void SpritePairOwner_SetFrontHandlePos(SpritePairOwner *p, float a, float b);
void SpritePairOwner_SetBackPos(SpritePairOwner *p, float a, float b);
void SpritePairOwner_SetBackHandlePos(SpritePairOwner *p, float a, float b);
void clTimerDisp_SetTime(clTimerDisp *wnd, float t);
void ChoicePanel_Choose(ChoicePanel *p, int a, int b);
void ChoicePanel_dtor(ChoicePanel *p, int flag);
void ChoicePanel_Close(ChoicePanel *p);
void TweenI_Set(clIntCounter *f, int a, int b, int c);
ItemDisplay *ItemDisplay_GetOrCreate(void);
void ItemDisplay_Hide(ItemDisplay *d);
void UiSE_CountdownTick(int t);
void TitleStats_ResetRaceStagingState(RankLog *log);
void RankLog_OnRoundComplete(RankLog *log);
RoundResult *RoundResult_GetInstance(void);
void DebugPrintf(const char *fmt, ...);
int sprintf(char *buf, const char *fmt, ...);
unsigned char PlayerData_AllCupsCleared3rd(PlayerData *data, int cc);
unsigned char PlayerData_HasReachedRound(void *data, int cc, int cup, int mode);
}

static inline clTimerDisp *ItemMsg_Get() {
    return g_flowCardFader ? g_flowCardFader : (g_flowCardFader = new clTimerDisp);
}

static inline RankLog *GetRankLog() {
    return g_rankLog == 0 ? (RankLog *)0 : g_rankLog;
}

static inline bool IsNoCredit() {
    if (CreditMgr_GetPlayState(0) == 3) {
        return 1;
    }
    if (CreditMgr_GetCreditCount(1) == 0) {
        return 1;
    }
    return 0;
}

#include "game/types/CoinPromptHolder.h"

struct CoinCounter {
    int slot;
    int timer;
    unsigned char done;
    CoinWindow *window;
    CoinCounter(int s);
    ~CoinCounter();
    void Update();
    void Draw();
    void Show();
};

struct ContinueScene : clMnCardT0Interface {
    int retries;
    int coins;
    unsigned char noCredit;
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
