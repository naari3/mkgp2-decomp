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
extern InputState *g_pInputState;
extern clRankLog *g_rankLog;
#include "game/RoundResult.h"
#include "game/FlowPanel.h"
#include "game/PlayStats.h"
}

static inline InputState *GetInput() {
    return SINGLETON_INSTANCE(g_pInputState);
}

static inline clRankLog *GetRankLog() {
    return SINGLETON_INSTANCE(g_rankLog);
}

#include "game/types/clSceneInterface.h"
#include "game/RankLog.h"
#include "game/clGame.h"
#include "game/types/teSingleton.h"
#include "game/types/clRankLog.h"

struct clCSSceneNextRaceGP : clSceneInterface {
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
    bool pressed = GetInput()->held == 1;
    if (done == 1) {
        return;
    }
    if (state == 3) {
        done = 1;
        return;
    }
    switch (state) {
    case 0:
        if (time >= 30.0f) {
            time = 0.0f;
            state = 1;
            clFlowKart_SetupTextLayout(panel, 0xD);
        }
        break;
    case 1:
        if (panel->state == 0) {
            time = 0.0f;
            state = 2;
        }
        break;
    case 2:
        if (time >= 30.0f) {
            time = 0.0f;
            state = 3;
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
    state = 0;
    time = 0.0f;
    panel = 0;
    panel = new FlowPanel;
    g_raceCounter++;
    if (g_ccClass == CCCLASS_150) {
        g_cc150RaceCount++;
    }
    if (GetRankLog()) {
        RankLog_OnRoundComplete(GetRankLog());
        (GetRankLog())->ResetRaceStagingState();
    }
    PlayStats_IncPlayCount();
}

extern "C" clCSSceneNextRaceGP *clCSSceneNextRaceGP_Create(void) {
    return new clCSSceneNextRaceGP;
}
