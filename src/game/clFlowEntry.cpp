#pragma cplusplus on
/* clFlowEntry: Draw, Update, destructor and constructor, 0x801BA318..0x801BA9A0.
 * Deferred compilation emits the definitions below in reverse source order.
 * The compiler owns the vtable, base list, RTTI records and class-name pool;
 * per-TU symbol bridges retain the names used by the other flow units.
 */
#include "game/FlowScene.h"
#include "game/types/clInputInterface.h"
#include "game/types/ChoicePanel.h"
#include "game/types/clFlowProcess.h"
#include "game/singleton.h"
#include "game/types/Sprite.h"
class clFlowEntry : public clFlowProcess {
public:
    virtual ~clFlowEntry();
    virtual int Update();
    virtual void Draw();
    clFlowEntry();
    unsigned char done, cardMode, cardDone, clean;
    int peers; float timeLeft; int next;
    void *sprite, *fade;
    ChoicePanel *card;
};
extern "C" {
extern int g_entryPeerAnimIds[];
extern const float lbl_806D9968, lbl_806D996C, lbl_806D9978, lbl_806D997C;
extern int g_gameMode, g_localPcbRole;
void RumbleUpdate(); void card_cleaning_state_machine(); int CountPeersWithRole(int);

float PcbSyncTable_GetMyValue(); void FlowTimer_Set(float);
void Sprite_SetAnimTime(void *, float); void Sprite_AdvanceAnim(void *, float);
void *GetInputManager(); clInputInterface *InputMgr_GetPlayer(void *, int);
void ChoicePanel_dtor(ChoicePanel *, int); void ChoicePanel_Choose(ChoicePanel *, int, int);
void ChoicePanel_Close(ChoicePanel *); void SetRumbleMode(int, int, int);
void ChoicePanel_Update(ChoicePanel *, int, int); int clFlowEntry_Poll(clFlowEntry *);
void SetSyncTarget(int); unsigned char PCBComm_ConfirmHostLobby(); void SetTimerModeEnabled(int);
extern InputState *g_pInputState;
#include "game/types/BackupData.h"
extern BackupData g_backupData;
extern const float lbl_806D9960, lbl_806D9964, lbl_806D9970, lbl_806D9974, lbl_806D9980;
int CountPeersWithRole(int); void InitRumbleController(int);
unsigned char ServiceEnable_Get(); unsigned char ServiceValue_Get();
void SetLocalPcbRole(int); int SetupBgSprites(unsigned char);
void card_send_cleaning_cmd_init(); void SetRumbleOutput(int,int); void DestroyRumbleController();
void Sprite_Destroy(void *, int);
void SpriteAnim_Draw(void *); void ChoicePanel_Draw(void *);
}
extern "C" void Sprite_SetAnimParam(void *, int, int);
static inline InputState *input_state() { return SINGLETON_INSTANCE(g_pInputState); }

clFlowEntry::clFlowEntry() {
    SetSyncTarget(7);
    SetLocalPcbRole(1);
    done = 0;
    cardMode = 0;
    cardDone = 0;
    card = 0;
    timeLeft = PcbSyncTable_GetMyValue();
    peers = CountPeersWithRole(1);
    sprite = new Sprite(0x1E5, 1, lbl_806D9960, lbl_806D9960);
    fade = new Sprite(0x5B, 0, lbl_806D9970, lbl_806D9974, lbl_806D9964, lbl_806D9964, lbl_806D9960, lbl_806D9964);
    next = -1;
    clean = 1;
    Sprite_SetAnimParam(sprite, 0x1B18, (short)g_entryPeerAnimIds[peers]);
    if (!ServiceEnable_Get() || ServiceValue_Get()) {
        clean = 0;
    } else if (!g_backupData.cardRwAvailable || !g_backupData.cardRw) {
        clean = 0;
    }
    if (input_state()) {
        InputState *input = input_state();
        input->enabled = 1;
        input->held = 0;
        input->edge = 0;
    }
    SetupBgSprites(1);
    InitRumbleController(1);
    SetRumbleOutput(0, 1);
    SetRumbleOutput(1, 1);
    if (clean) {
        card_send_cleaning_cmd_init();
    } else {
        Sprite_SetAnimParam(sprite, 0x1B21, 0x1B20);
    }
}

clFlowEntry::~clFlowEntry() {
    SetRumbleOutput(0, 0);
    SetRumbleOutput(1, 0);
    DestroyRumbleController();
    if (input_state()) {
        InputState *input = input_state();
        input->enabled = 0; input->held = 0; input->edge = 0;
    }
    if (sprite) Sprite_SetAnimParam(sprite, (short)g_entryPeerAnimIds[peers], 0x1B18);
    ChoicePanel_dtor(card, 1);
    Sprite_Destroy(sprite, 1);
    Sprite_Destroy(fade, 1);
    FlowTimer_Set(lbl_806D9980);
}

int clFlowEntry::Update() {
    RumbleUpdate();
    if (this->clean) card_cleaning_state_machine();
    int peers = CountPeersWithRole(1);
    if (this->peers != peers) {
        if (this->sprite) Sprite_SetAnimParam(this->sprite, (short)g_entryPeerAnimIds[this->peers], (short)g_entryPeerAnimIds[peers]);
        this->peers = peers;
    }
    this->timeLeft = PcbSyncTable_GetMyValue();
    FlowTimer_Set(this->timeLeft);
    float timeLeft = this->timeLeft;
    if (timeLeft < lbl_806D996C && this->fade) Sprite_SetAnimTime(this->fade, lbl_806D996C - timeLeft);
    if (this->sprite) Sprite_AdvanceAnim(this->sprite, lbl_806D9968);
    if (this->next == -1) {
        clInputInterface *pad = InputMgr_GetPlayer(GetInputManager(), 0);
        if (this->cardMode) {
            int dir = 0;
            int held = 0;
            if (this->cardDone) {
                int finished = this->card->Closed();
                if (finished) {
                    ChoicePanel_dtor(this->card, 1);
                    this->card = 0;
                    this->cardMode = 0;
                }
            } else if (this->timeLeft < lbl_806D9978) {
                ChoicePanel_Choose(this->card, 1, 0);
                ChoicePanel_Close(this->card);
                this->cardDone = 1;
            } else {
                InputState *input = GetInput();
                if (input) {
                    dir = input->dir;
                    held = (unsigned char)(input->held == 1);
                    if (held) SetRumbleMode(0, 1, 1);
                }
            }
            if (this->card) ChoicePanel_Update(this->card, dir, held);
        } else if (!this->done && this->timeLeft > lbl_806D997C) {
            if (pad->GetPressed(0x400)) {
                SetRumbleMode(1, 1, 1);
                this->cardMode = 1;
                this->card = new ChoicePanel(1, 0, 9);
                this->card->showFrame = 1;
                this->cardDone = 0;
            }
        }
        if (!this->done && this->next == -1) clFlowEntry_Poll(this);
    } else {
        if (this->card) {
            if (this->card->state == 6) return this->next;
            else ChoicePanel_Update(this->card, 0, 0);
        } else return this->next;
    }
    if (this->done) {
        SetSyncTarget(8);
        if (PCBComm_ConfirmHostLobby() == 1) {
            if (g_localPcbRole) { g_gameMode = 2; SetTimerModeEnabled(1); }
            else { g_gameMode = 0; SetTimerModeEnabled(0); }
            this->next = 9;
        }
        return this->next;
    }
    return -1;
}
void clFlowEntry::Draw() {
    if (sprite) SpriteAnim_Draw(sprite);
    if (timeLeft < 6.0f && fade) SpriteAnim_Draw(fade);
    if (card) ChoicePanel_Draw(card);
}
#pragma cplusplus reset
#ifdef __MWERKS__
#pragma cplusplus reset
#endif

/* ---- clFlowEntry_Poll (first in .text: -inline deferred emits in reverse order) ---- */
#pragma cplusplus on
#include "game/types/reg_args.h"
typedef clInputInterface InputPlayer;

struct CardReader {
    char pad00[0x10];
    int stage;
    char pad14[4];
    int result;
    int GetResult() {
        if (stage < 2) {
            return 2;
        }
        return result;
    }
};

extern "C" {
extern int g_gameMode;
extern const float lbl_806D9960;
void *GetInputManager(void);
InputPlayer *InputMgr_GetPlayer(void *mgr, int idx);
int CountPeersWithRole(int role);
int PcbSync_CountJoinedPcbsAdvancedKarts(void);
float PcbSyncTable_GetMyValue(void);
void SetTimerModeEnabled(int enable);
void SetLocalPcbRole(int role);
void SetRumbleMode(int a, int b, int c);
void SetPcbScratchFlag_806d11a4(void);
}

/* fakematch (pragma): Update calls this, the deferred inliner would inline it.
 * natural: no pragma; the joined unit then inlines the call (Update 0x444 bytes). */
#pragma push
#pragma auto_inline off
extern "C" int clFlowEntry_Poll(clFlowEntry *self) {
    InputPlayer *pad;
    int peers;

    if (self->next != -1) {
        return self->next;
    }
    pad = InputMgr_GetPlayer(GetInputManager(), 0);
    peers = CountPeersWithRole(1);
    if (PcbSync_CountJoinedPcbsAdvancedKarts() <= peers) {
        self->done = 1;
    } else if (PcbSyncTable_GetMyValue() <= lbl_806D9960) {
        self->done = 1;
    } else if (self->cardMode && !self->cardDone) {
        if (((CardReader *)self->card)->GetResult() == 1) {
            ChoicePanel_Close(self->card);
            self->cardDone = 1;
        } else if (((CardReader *)self->card)->GetResult() == 0) {
            ChoicePanel_Close(self->card);
            self->cardDone = 1;
            g_gameMode = 0;
            SetTimerModeEnabled(0);
            SetLocalPcbRole(0);
            self->next = 9;
        }
    } else if (pad->GetPressed(0x2000) != 0) {
        SetRumbleMode(0, 1, 1);
        SetPcbScratchFlag_806d11a4();
    }
    return self->next;
}
#pragma pop
#pragma cplusplus reset
#ifdef __MWERKS__
#pragma cplusplus reset
#endif
