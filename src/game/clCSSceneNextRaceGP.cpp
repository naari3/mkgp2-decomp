/*
 * 0x8022664C..0x80226954: clCSSceneNextRaceGP, the scene before the next
 * Grand Prix race. Its constructor counts the race (g_raceCounter, the
 * 150cc count, the round in the rank log, the play count); the scene then
 * shows one FlowPanel message and is done.
 * The TU owns the vtable and RTTI (0x804EDF58..0x804EDF80, .sdata 0x806D0530;
 * clCSSceneNextRaceGP : clSceneInterface).
 * Built with -inline deferred: the functions stand in the reverse of their
 * .text order. */
#include "game/clCSSceneNextRaceGP.h"
#include "game/FlowPanelMsg.h"
#include "game/types/size_t.h"
#include "game/GameIds.h"
#include "game/types/operator_new.h"
#include "game/types/clMenuInput.h"
#include "game/types/FlowPanel.h"
#include "game/types/clSceneInterface.h"
#include "game/RankLog.h"
#include "game/clGame.h"
#include "game/types/teSingleton.h"
#include "game/types/clRankLog.h"
#include "game/RoundResult.h"
#include "game/PlayStats.h"

class clRankLog;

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

static void NextRaceGP_CountFrame(float *time);

/* Counts the race (and a 150 cc race), closes the round in the rank log
 * and counts a play. */
inline clCSSceneNextRaceGP::clCSSceneNextRaceGP() {
    state = STATE_INTRO;
    time = 0.0f;
    panel = 0;
    panel = new FlowPanel;
    g_raceCounter++;
    if (g_ccClass == CCCLASS_150) {
        g_cc150RaceCount++;
    }
    if (teSingleton<clRankLog>::GetInstance()) {
        teSingleton<clRankLog>::GetInstance()->OnRoundComplete();
        teSingleton<clRankLog>::GetInstance()->ResetRaceStagingState();
    }
    PlayStats_IncPlayCount();
}

extern "C" clSceneInterface *clCSSceneNextRaceGP_Create(void) { return new clCSSceneNextRaceGP; }

void clCSSceneNextRaceGP::Destroy() { delete this; }

clCSSceneNextRaceGP::~clCSSceneNextRaceGP() {
    if (panel) {
        delete panel;
        panel = 0;
    }
}

/* Waits 30 frames, shows the next-race message (picture 0x18D1) until it is
 * closed, then waits 30 more frames. */
void clCSSceneNextRaceGP::Update() {
    bool pressed = teSingleton<clMenuInput>::GetInstance()->held == MENUCMD_DECIDE;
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
            panel->SetLayout(FLOWMSG_PICTURE_18D1);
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

static void NextRaceGP_CountFrame(float *time) { *time += 1.0f; }

void clCSSceneNextRaceGP::Draw() { panel->Draw(); }
