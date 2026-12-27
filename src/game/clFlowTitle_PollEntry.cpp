/* clFlowTitle::PollEntry (0x801B76C8..0x801B785C): the title's entry check:
 * a start press with the coins in, or a linked host that has started. */
#include "game/types/clInputInterface.h"
#include "game/GameIds.h"
typedef clInputInterface InputPlayer;

struct InputManager;
#include "game/InputMgr.h"
#include "game/PCBCheck.h"
extern "C" unsigned char PcbSync_AnyJoinedIsHost(void);
#include "game/clGame.h"
#include "game/CreditMgr.h"

#include "game/types/clFlowTitle.h"

int clFlowTitle::PollEntry() {
    unsigned char ready;
    InputPlayer *player;
    unsigned char confirmed;

    if (this->next != -1) {
        return this->next;
    }
    ready = 0;
    if (PcbSync_AnyJoinedIsHost() && PcbSyncTable_GetMyValue() > 1.5f) {
        ready = 1;
    }
    player = InputMgr_GetPlayer(GetInputManager(), 0);
    confirmed = 0;
    if (g_creditReadyAtTitle == 1) {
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
            this->next = FLOW_CARD;
        } else {
            SetSyncTarget(FLOW_ENTRY);
            SetLocalPcbRole(1);
            this->next = FLOW_ENTRY;
        }
    } else if (this->timer == 0) {
        if (ready) {
            this->next = FLOW_FIGURE;
        } else if (PcbSync_AnyPeerConfirmed()) {
            this->next = FLOW_FIGURE_BT;
        }
    } else {
        this->timer--;
    }
    return this->next;
}
