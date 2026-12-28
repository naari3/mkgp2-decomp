/* clFlowEntry (0x801BA1A4..0x801BA9A0): the entry countdown, in which
 * linked cabinets gather (button 0x2000 sends this one's entry). When it
 * ends the race is a versus while this cabinet keeps its link role
 * (g_localPcbRole), else a Grand Prix; button 0x400 opens a choice whose
 * option 0 drops the role and leaves at once for a Grand Prix alone. Poll, then
 * Draw, Update, the destructor and the constructor.
 * Deferred compilation emits the definitions below in reverse source order.
 * The compiler owns the vtable, base list, RTTI records and class-name pool;
 * per-TU symbol bridges retain the names used by the other flow units.
 */
#include "game/ChoicePanelClass.h"
#include "game/GameIds.h"
#include "game/ChoicePanel.h"
#include "game/sprite/Sprite.h"
#include "game/Rumble.h"
#include "game/FlowScene.h"
#include "game/types/clInputInterface.h"
#include "game/types/ChoicePanel.h"
#include "game/types/clFlowProcess.h"
#include "game/singleton.h"
#include "game/types/Sprite.h"
#include "game/types/clFlowEntry.h"
#include "game/ChoicePanelInline.h"
extern "C" {
/* Entry-screen animation for 0..4 peers. */
int g_entryPeerAnimIds[5] = {6936, 6937, 6938, 6939, 7874};
#include "game/Sci2CardRW.h"
#include "game/PCBCheck.h"
#include "game/clFlow.h"

struct InputManager;
#include "game/InputMgr.h"

#include "game/clGame.h"
unsigned char PCBComm_ConfirmHostLobby();
#include "game/types/BackupData.h"
#include "game/types/teSingleton.h"
#include "game/types/clMenuInput.h"
#include "game/types/clMenuInput.h"
#include "game/BootDispatcher.h"
}

clFlowEntry::clFlowEntry() {
    SetSyncTarget(FLOW_ENTRY);
    SetLocalPcbRole(1);
    done = 0;
    cardMode = 0;
    cardDone = 0;
    choice = 0;
    timeLeft = PcbSyncTable_GetMyValue();
    peers = CountPeersWithRole(1);
    sprite = new Sprite(0x1E5, 1, 0.0f, 0.0f);
    fade = new Sprite(0x5B, 0, 320.0f, 240.0f, 1.0f, 1.0f, 0.0f, 1.0f);
    next = -1;
    takeCard = 1;
    sprite->SetAnimParam(0x1B18, (short)g_entryPeerAnimIds[peers]);
    if (!CardRwAvailable_Get() || CardRwOff_Get()) {
        takeCard = 0;
    } else if (!g_backupData.options.cardRwAvailable || !g_backupData.options.cardRw) {
        takeCard = 0;
    }
    if (teSingleton<clMenuInput>::GetInstance()) {
        teSingleton<clMenuInput>::GetInstance()->SetEnabled(1);
    }
    SetupBgSprites(1);
    InitRumbleController(1);
    SetRumbleOutput(0, 1);
    SetRumbleOutput(1, 1);
    if (takeCard) {
        card_send_insert_cmd_init();
    } else {
        sprite->SetAnimParam(0x1B21, 0x1B20);
    }
}

clFlowEntry::~clFlowEntry() {
    SetRumbleOutput(0, 0);
    SetRumbleOutput(1, 0);
    DestroyRumbleController();
    if (teSingleton<clMenuInput>::GetInstance()) {
        teSingleton<clMenuInput>::GetInstance()->SetEnabled(0);
    }
    if (sprite) sprite->SetAnimParam((short)g_entryPeerAnimIds[peers], 0x1B18);
    delete choice;
    delete sprite;
    delete fade;
    FlowTimer_Set(-1.0f);
}

/* Follows the shared countdown and the number of linked cabinets, fading
 * in the last 6 seconds. Button 0x400, with more than 3 seconds left,
 * opens the choice; under 1.5 seconds it closes on option 1. Once done,
 * waits for the host to confirm the lobby, sets versus or Grand Prix and
 * returns FLOW_CARD; returns -1 until then. */
int clFlowEntry::Update() {
    RumbleUpdate();
    if (this->takeCard) card_insert_state_machine();
    int peers = CountPeersWithRole(1);
    if (this->peers != peers) {
        if (this->sprite) this->sprite->SetAnimParam((short)g_entryPeerAnimIds[this->peers], (short)g_entryPeerAnimIds[peers]);
        this->peers = peers;
    }
    this->timeLeft = PcbSyncTable_GetMyValue();
    FlowTimer_Set(this->timeLeft);
    float timeLeft = this->timeLeft;
    if (timeLeft < 6.0f && this->fade) this->fade->SetAnimTime(6.0f - timeLeft);
    if (this->sprite) this->sprite->AdvanceAnim(0.0165f);
    if (this->next == -1) {
        clInputInterface *pad = GetInputManager()->GetPlayer(0);
        if (this->cardMode) {
            int dir = 0;
            bool held = false;
            if (this->cardDone) {
                int finished = this->choice->Closed();
                if (finished) {
                    delete this->choice;
                    this->choice = 0;
                    this->cardMode = 0;
                }
            } else if (this->timeLeft < 1.5f) {
                ChoicePanel_Choose(this->choice, 1, 0);
                ChoicePanel_Close(this->choice);
                this->cardDone = 1;
            } else {
                clMenuInput *input = teSingleton<clMenuInput>::GetInstance();
                if (input) {
                    dir = input->dir;
                    held = input->Decided();
                    if (held) SetRumbleMode(0, RUMBLE_FLASH, 1);
                }
            }
            if (this->choice) ChoicePanel_Update(this->choice, dir, held);
        } else if (!this->done && this->timeLeft > 3.0f) {
            if (pad->GetPressed(0x400)) {
                SetRumbleMode(1, RUMBLE_FLASH, 1);
                this->cardMode = 1;
                this->choice = new ChoicePanel(1, 0, 9);
                this->choice->showFrame = 1;
                this->cardDone = 0;
            }
        }
        if (!this->done && this->next == -1) this->Poll();
    } else {
        if (this->choice) {
            if (this->choice->state == 6) return this->next;
            else ChoicePanel_Update(this->choice, 0, 0);
        } else return this->next;
    }
    if (this->done) {
        SetSyncTarget(FLOW_ENTRY + 1);
        if (PCBComm_ConfirmHostLobby() == 1) {
            if (g_localPcbRole) { g_gameMode = GAMEMODE_VS; SetTimerModeEnabled(1); }
            else { g_gameMode = GAMEMODE_GP; SetTimerModeEnabled(0); }
            this->next = FLOW_CARD;
        }
        return this->next;
    }
    return -1;
}
void clFlowEntry::Draw() {
    if (sprite) sprite->Draw();
    if (timeLeft < 6.0f && fade) fade->Draw();
    if (choice) ChoicePanel_Draw(choice);
}

/* ---- clFlowEntry::Poll (first in .text: -inline deferred emits in reverse order) ---- */
typedef clInputInterface InputPlayer;

/* Update calls this and does not inline it: the unit is built with
 * -inline deferred,noauto, so only functions marked inline are inlined. */
int clFlowEntry::Poll() {
    InputPlayer *pad;
    int peers;

    if (this->next != -1) {
        return this->next;
    }
    pad = GetInputManager()->GetPlayer(0);
    peers = CountPeersWithRole(1);
    if (PcbSync_CountJoinedPcbsAdvancedKarts() <= peers) {
        this->done = 1;
    } else if (PcbSyncTable_GetMyValue() <= 0.0f) {
        this->done = 1;
    } else if (this->cardMode && !this->cardDone) {
        if (this->choice->Choice() == 1) {
            ChoicePanel_Close(this->choice);
            this->cardDone = 1;
        } else if (this->choice->Choice() == 0) {
            ChoicePanel_Close(this->choice);
            this->cardDone = 1;
            g_gameMode = GAMEMODE_GP;
            SetTimerModeEnabled(0);
            SetLocalPcbRole(0);
            this->next = FLOW_CARD;
        }
    } else if (pad->GetPressed(0x2000) != 0) {
        SetRumbleMode(0, RUMBLE_FLASH, 1);
        PCBComm_SetEntryPressed();
    }
    return this->next;
}
