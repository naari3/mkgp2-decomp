/* clFlowTitle (0x801B785C..0x801B7B04): the title step of the flow, which
 * runs the attract loop (clAttract) until a player joins. */
#include "game/types/clFlowProcess.h"
#include "game/GameIds.h"
#include "game/StrPcbDevice.h"
#include "game/singleton.h"

#include "game/MenuInput.h"

#include "game/types/clJobRunner.h"

extern "C" {
#include "game/clMenuInput.h"
extern unsigned char g_flowTitleActive;
#include "game/MemoryManager_Alloc.h"
#include "game/clGame.h"
}


static inline void CreateInputState() {
    InputState *p = (InputState *)Alloc(0x28);
    if (p != 0) {
        *(void **)p = teSingleton_clMenuInput_vtable_803FDF28; /* the base, then the class table, as `new clMenuInput` would */
        g_pInputState = p;
        *(void **)p = clMenuInput_vtable_803FDF40; /* the base, then the class table, as `new clMenuInput` would */
        p->enabled = 0;
        p->flag5 = 1;
        p->armed = 1;
        p->notch = 0;
        p->idleTimer = 0;
        p->cooldown = 0;
        p->dir = INPUT_STEP_NONE;
        p->held = 0;
        p->edge = 0;
        p->buttons = 0;
        p->prevButtons = 0;
    }
}

extern "C" {
#include "game/CreditMgr.h"
#include "game/clFlow.h"
/* Returns the attract-mode clAttract (ZoneList_Attract.cpp), a clJobRunner. */
clJobRunner *clAttract_Create(void);
}

#include "game/types/clFlowTitle.h"
#include "game/SpriteHandle.h"

clFlowTitle::clFlowTitle() {
    g_flowTitleActive = 1;
    SetSyncTarget(FLOW_TITLE);
    child = clAttract_Create();
    next = -1;
    timer = 0xF;
    SetLocalPcbRole(0);
    g_playConfirmed = 0;
    PlayerData_ResetForFlow();
    SetCardUse(0);
    g_continueChosen = 0;
    g_continueAsBattleGuest = 0;
    g_continueAfterGpClear = 0;
    g_creditReadyAtTitle = CreditMgr_GetCoinsNeeded(0) <= 0;
    if (MenuInput_Get()) {
        StrPcb_ResetCommands_Zero(StrPcb_GetInstance(), 1);
        StrPcb_ResetCommands_NeutralDefault(StrPcb_GetInstance());
    }
    delete g_pInputState;
    g_pInputState = 0;
}

clFlowTitle::~clFlowTitle() {
    if (child != 0) {
        delete child;
    }
    RaceFlow_ResetState_FullColdInit();
    RaceSlot_ResetAll();
    if (MenuInput_Get() == 0) {
        CreateInputState();
    }
    StrPcb_ForceRun_Neutral(StrPcb_GetInstance());
    StrPcb_ResetCommands_Neutral(StrPcb_GetInstance(), 1);
    SpriteHandle_ResetAll();
    g_flowTitleActive = 0;
}

int clFlowTitle::Update() {
    if (child != 0) {
        child->Update();
    }
    return this->PollEntry();
}

void clFlowTitle::Draw() {
    if (child != 0) {
        child->Draw();
    }
}
