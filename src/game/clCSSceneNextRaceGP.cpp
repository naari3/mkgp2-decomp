#include "game/FlowPanelMsg.h"
#include "game/types/size_t.h"
#include "game/GameIds.h"
#include "game/singleton.h"
/*
 * 0x80226670..0x80226954: single-play join message scene (vtable
 * __vt__19clCSSceneNextRaceGP, base clSceneInterface __vt__16clSceneInterface). Shows one FlowPanel
 * message and counts the join. RTTI names: clCSSceneNextRaceGP : clSceneInterface.
 * The TU owns the vtable and RTTI (0x804EDF58..0x804EDF80, .sdata 0x806D0530).
 */

void *operator new(size_t size);
void operator delete(void *p) throw();

#include "game/types/InputState.h"

#include "game/types/FlowPanel.h"

class clRankLog;

extern "C" {
#include "game/RoundResult.h"
#include "game/FlowPanel.h"
#include "game/PlayStats.h"
}



#include "game/types/clSceneInterface.h"
#include "game/RankLog.h"
#include "game/clGame.h"
#include "game/types/teSingleton.h"
#include "game/types/clRankLog.h"
#include "game/MenuInput.h"
#include "game/singleton/RankLog.h"

struct clCSSceneNextRaceGP : clSceneInterface {
    /* state: shows one FlowPanel message, then is done */
    enum State {
        STATE_INTRO = 0,
        STATE_MESSAGE = 1,   /* until the panel has closed */
        STATE_OUTRO = 2,
        STATE_DONE = 3
    };
    int state;
    float time;
    FlowPanel *panel;
    clCSSceneNextRaceGP();
    ~clCSSceneNextRaceGP();
    void Destroy();
    void Update();
    void Draw();
};

void clCSSceneNextRaceGP::Draw() {
    panel->Draw();
}

static void NextRaceGP_CountFrame(float *time)
{
    *time += 1.0f;
}

void clCSSceneNextRaceGP::Update() {
    bool pressed = MenuInput_Get()->held == 1;
    if (done == 1) {
        return;
    }
    if (state == STATE_DONE) {
        done = 1;
        return;
    }
    switch (state) {
    case STATE_INTRO:
        if (time >= 30.0f) {
            time = 0.0f;
            state = STATE_MESSAGE;
            clFlowKart_SetupTextLayout(panel, FLOWMSG_PICTURE_18D1);
        }
        break;
    case STATE_MESSAGE:
        if (panel->state == FlowPanel::STATE_CLOSED) {
            time = 0.0f;
            state = STATE_OUTRO;
        }
        break;
    case STATE_OUTRO:
        if (time >= 30.0f) {
            time = 0.0f;
            state = STATE_DONE;
        }
        break;
    }
    NextRaceGP_CountFrame(&time);
    panel->Update(pressed);
}

clCSSceneNextRaceGP::~clCSSceneNextRaceGP() {
    if (panel) {
        delete panel;
        panel = 0;
    }
}

void clCSSceneNextRaceGP::Destroy() {
    delete this;
}

inline clCSSceneNextRaceGP::clCSSceneNextRaceGP() {
    state = STATE_INTRO;
    time = 0.0f;
    panel = 0;
    panel = new FlowPanel;
    g_raceCounter++;
    if (g_ccClass == CCCLASS_150) {
        g_cc150RaceCount++;
    }
    if (RankLog_Get()) {
        RankLog_OnRoundComplete(RankLog_Get());
        (RankLog_Get())->ResetRaceStagingState();
    }
    PlayStats_IncPlayCount();
}

extern "C" clCSSceneNextRaceGP *clCSSceneNextRaceGP_Create(void) {
    return new clCSSceneNextRaceGP;
}
