#ifndef NET_JOIN_PRIVATE_H
#define NET_JOIN_PRIVATE_H

#include "game/ChoicePanel.h"

#include "game/sprite/Sprite.h"
#include "game/types/clButtonLamp.h"
/*
 * 0x802253EC..0x80226640: network single-play join scene (vtable
 * __vt__19clCSSceneNextRaceBT, base clSceneInterface __vt__16clSceneInterface). Scrolls a "waiting
 * for host" text, waits for the host PCB through a clCSPartsContPlayerBT and lets the
 * player open a coin popup (NetJoinPopup) while waiting.
 */

#include "game/FlowScene.h"
#include "game/TextRenderer.h"

typedef long long OSTime;
extern "C" OSTime OSGetTime(void);
#define OS_BUS_CLOCK (*(unsigned long *)0x800000F8)
#define OS_TIMER_CLOCK (OS_BUS_CLOCK / 4)
#define OSTicksToMilliseconds(ticks) ((ticks) / (OS_TIMER_CLOCK / 1000))

#include "game/types/Sprite.h"

struct SpriteBox;

#include "game/types/TextSprite.h"

#include "game/types/SpritePairOwner.h"

#include "game/types/clCSPartsContPlayerBT.h"

#include "game/types/FlowPanel.h"

#include "game/types/ChoicePanel.h"

#include "game/types/clTimerDisp.h"


class clRankLog;

extern "C" {
#include "game/clFlowItem.h"
extern unsigned char g_continueChosen;
extern unsigned char g_continueAsBattleGuest;
/* fn_80226640 sets this timeout to 1200 at startup. MWCC sees the
 * original const object here; the host declaration follows the C initializer. */
extern const int g_nextRaceCountdownFrames;
#include "game/clGame.h"
void SetSyncTarget(int target);
float PcbSyncTable_LookupValueByState(int state);
#include "game/PCBCheck.h"
void PlayStats_IncPlayCount(void);






void clFlowKart_SetupTextLayout(FlowPanel *p, int layout);
#include "game/GetTextureByIdAndLang.h"
void SpritePairOwner_Reset(SpritePairOwner *p);
void UiSE_CountdownTick(int t);
void UiSE_Decide2(void);
void TitleStats_ResetRaceStagingState(clRankLog *log);
void RankLog_OnRoundComplete(clRankLog *log);
void ChoicePanel_Update(ChoicePanel *p, int dir, bool confirm);
void ResCtrl_Clear(ResCtrl *rc);
int SpriteHandle_CreateDefault(ResCtrl *ctrl, int layer);
void SpriteHandle_Destroy(int sprite);
void SpriteLayer_SetResource(int sprite, int id);
void SpriteHandle_SetActiveFlag(int sprite, int active);
void SpriteHandle_SetCornerAlpha(int sprite, int alpha);
void SpriteHandle_RecomputeCull(int sprite);
}

#include "game/types/SpriteBox.h"

#include "game/singleton/TimerDisp.h"

#include "game/singleton/RankLog.h"

static inline void SetPcbMode(int mode) {
    clButtonLamp *m = clButtonLamp_GetInstance();
    m->mode[0] = mode;
}

static inline void SetPcbSub(int sub) {
    clButtonLamp *m = clButtonLamp_GetInstance();
    m->mode[1] = sub;
}

static inline void SetInput(unsigned char en) {
    InputState *in = MenuInput_Get();
    in->enabled = en;
    in->held = 0;
    in->edge = 0;
}

struct NetJoinPopup {
    /* state: the join prompt's steps */
    enum State {
        STATE_OPEN = 0,
        STATE_CHOOSE = 1,       /* the ChoicePanel; ok is its answer */
        STATE_CLOSE_PANEL = 2,
        STATE_CLOSE = 3,
        STATE_DONE = 4
    };
    int state;
    int timer;
    bool ok;
    ChoicePanel *popup;
    Sprite *spr;
    SpriteBox *boxes[3];
    NetJoinPopup();
    ~NetJoinPopup();
    void Draw();
    void Update();
};

#include "game/types/clSceneInterface.h"

struct clCSSceneNextRaceBT : clSceneInterface {
    /* state: Update's steps between two battles */
    enum State {
        STATE_INTRO = 0,
        STATE_WAIT = 1,         /* until the host confirms the next battle */
        STATE_JOIN_POPUP = 2,   /* NetJoinPopup asks this cabinet to join */
        STATE_DECIDED = 3,
        STATE_DONE = 4
    };
    int state;
    float time;
    int x10;
    int x14;
    int x18;
    unsigned char x1c;
    float scroll;
    unsigned char joined;
    float scrollMin;
    char pad2C[4];
    OSTime t0;
    unsigned char timing;
    int count;
    FlowSceneList *list;
    clCSPartsContPlayerBT *waiter;
    FlowPanel *panel;
    SpriteBox *box;
    TextSprite *text;
    SpritePairOwner *prompt;
    NetJoinPopup *popup;
    clCSSceneNextRaceBT();
    ~clCSSceneNextRaceBT();
    void Destroy();
    void Update();
    void Draw();
};


#endif
