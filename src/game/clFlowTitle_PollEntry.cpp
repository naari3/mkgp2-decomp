#include "game/types/clInputInterface.h"
#include "game/GameIds.h"
typedef clInputInterface InputPlayer;

extern "C" unsigned char CreditMgr_TryConfirmPlay(int);
struct InputManager;
extern "C" struct InputManager *GetInputManager(void);
extern "C" InputPlayer *InputMgr_GetPlayer(struct InputManager *mgr, int idx);
extern "C" float PcbSyncTable_GetMyValue(void);
extern "C" unsigned char PcbSync_AnyJoinedPcbHasReadyFlagBit1(void);
extern "C" int PcbSync_AnyPeerAtState5(void);
extern "C" int PcbSync_CountJoinedPcbsAdvancedKarts(void);
extern "C" void SetLocalPcbRole(int);
extern "C" void SetSyncTarget(int);
extern "C" void SetTimerModeEnabled(int);
extern int g_gameMode;
extern unsigned char g_noCreditAtTitle;
extern signed char g_playConfirmed;

#include "game/types/clFlowTitle.h"

int clFlowTitle::PollEntry() {
    unsigned char ready;
    InputPlayer *player;
    unsigned char confirmed;

    if (this->next != -1) {
        return this->next;
    }
    ready = 0;
    if (PcbSync_AnyJoinedPcbHasReadyFlagBit1() && PcbSyncTable_GetMyValue() > 1.5f) {
        ready = 1;
    }
    player = InputMgr_GetPlayer(GetInputManager(), 0);
    confirmed = 0;
    if (g_noCreditAtTitle == 1) {
        if (player->IsPressed(0x2100) && CreditMgr_TryConfirmPlay(0)) {
            confirmed = 1;
        }
    } else if (CreditMgr_TryConfirmPlay(0)) {
        confirmed = 1;
    }
    if (confirmed) {
        g_playConfirmed = 1;
        if (player->IsHeld(0x400) || PcbSync_CountJoinedPcbsAdvancedKarts() == 1) {
            g_gameMode = GAMEMODE_GP;
            SetTimerModeEnabled(0);
            this->next = 9;
        } else {
            SetSyncTarget(7);
            SetLocalPcbRole(1);
            this->next = 7;
        }
    } else if (this->timer == 0) {
        if (ready) {
            this->next = 6;
        } else if (PcbSync_AnyPeerAtState5()) {
            this->next = 0x30;
        }
    } else {
        this->timer--;
    }
    return this->next;
}
