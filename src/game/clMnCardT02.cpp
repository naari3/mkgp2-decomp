#include "game/types/clMnCardT02.h"
#include "game/types/PlayerData.h"
struct CardInput {
    virtual void v0(); virtual void v1(); virtual float v2();
    virtual void v3(); virtual float v4(); virtual float v5();
    virtual unsigned char Pressed(int);
};
struct CardMode { int pad[2]; int light; };
extern "C" {
extern const int lbl_806DA860;
void *GetInputManager();
CardInput *InputMgr_GetPlayer(void *, int);
CardMode *PcbLink_GetInstance();
void MsgPopup_Close();
void TweenI_Set(FlowFaderI *, int, int, int);
int MsgPopup_GetCurrent();
}
extern "C" {
extern unsigned char lbl_806D19C0;
extern int lbl_806D19C4;
/* fakematch: natural decl is `extern int lbl_806D19C8[2];` (written by
 * anon_801FD320.cpp). The const view lets the scheduler hoist the fade
 * duration load above the `subState = N` store, as in the target
 * (clMnCardT02_Save, clMnCardT02_Eject). */
extern const int lbl_806D19C8[2];
extern PlayerData g_playerData;
extern int g_currentSceneState;
void MsgPopup_Open(int);
void card_save_trigger(int);
unsigned char CardSave_Tick();
int Sci2Card_GetPrintErrorCode();
int CardErr_CheckSave(int);
int CardErr_CheckEject(int);
void MsgPopup_Finish();
void YesNo_Finish();
int CardRW_GetSubState();
void card_eject_init();
unsigned char card_eject_state_machine();
void PlayerData_Reset(void *, int);
unsigned char YesNo_GetPromptActive();
int MenuInput_GetDir(CardInput *);
void YesNo_SetChoice(int);
int CreditMgr_GetPlayState(int);
int CreditMgr_GetCreditCount(int);
unsigned char CreditMgr_TryConfirmPlay(int);
void UiSE_Decide2();
void UiSE_SelectChange();
void clMnSetting_Destroy();
void clMnSetting_GetInstance();
void UiSE_CountdownTick(int);
void PlayerData_ResetForFlow();
void YesNo_SetPromptActive(int);
unsigned char Sci2Card_GetReceiptTestFlag();
void YesNo_Open(int, int);
void YesNo_Close();
unsigned char YesNo_IsOpen();
}

static inline unsigned char CardCreditUnavailable(clMnCardT02 *self) {
    if (CreditMgr_GetPlayState(0) == 3) return 1;
    if (CreditMgr_GetCreditCount(self->slot) == 0) return 1;
    return 0;
}

clMnCardT02::clMnCardT02(int arg, int base) : clMnCardT0Interface(base) {
    kind = 5;
    arg2C = arg;
    waitTimer = 0;
    coins = CreditMgr_GetCoinCount(0, -1);
    firstTry = 1;
    slot = 3;
    unavailableShown = 0;
    creditUnavailable = 0;
    lightTimer = 0;
    state = 0;
    subState = 0;
    timer = 0x4B1;
    CreditMgr_SetActiveSlot(slot);
}

clMnCardT02::~clMnCardT02() {
    CreditMgr_SetActiveSlot(0);
}

void clMnCardT02::Select() {
    CardInput *input = InputMgr_GetPlayer(GetInputManager(), 0);
    unsigned char promptActive = YesNo_GetPromptActive();
    int previous = this->cursor;
    this->cursor += MenuInput_GetDir(input);
    int selected = this->cursor;
    if (selected < 0) this->cursor = 0;
    if (selected > 1) this->cursor = 1;
    YesNo_SetChoice(this->cursor);
    int coins = CreditMgr_GetCoinCount(0, -1);
    if (this->coins != coins) this->timer = 1201;
    this->coins = coins;
    unsigned char unavailable = CardCreditUnavailable(this);
    if (unavailable && this->creditUnavailable != unavailable && !this->unavailableShown && this->cursor > 0) {
        TweenI_Set(this->fader.p, 0, 15, 15);
        this->unavailableShown = 1;
        this->state = 6;
        this->kind = 5;
    }
    if (input->Pressed(lbl_806DA860)) {
        if (this->cursor == 0) {
            UiSE_Decide2();
            if (CreditMgr_TryConfirmPlay(this->slot)) {
                this->state = 9;
                this->subState = 4;
            } else {
                if (this->firstTry) {
                    this->firstTry = 0;
                    this->timer = 1201;
                }
                if (!promptActive) YesNo_SetPromptActive(1);
            }
        } else {
            UiSE_Decide2();
            PlayerData_ResetForFlow();
            clMnSetting_Destroy();
            clMnSetting_GetInstance();
            lbl_806D19C0 = 0;
            this->state = 8;
            this->subState = 0;
        }
    }
    if (this->timer > 0) --this->timer;
    UiSE_CountdownTick(this->timer);
    if (previous != this->cursor) UiSE_SelectChange();
    if (this->timer <= 0) {
        PlayerData_ResetForFlow();
        clMnSetting_Destroy();
        clMnSetting_GetInstance();
        if (this->cursor == 0) {
            TweenI_Set(this->fader.p, 0, 15, 15);
            this->state = 7;
            this->kind = 8;
            this->subState = 0;
        } else {
            UiSE_Decide2();
            this->state = 8;
            this->subState = 0;
        }
        lbl_806D19C0 = 0;
    }
    this->creditUnavailable = unavailable;
}

void clMnCardT02::Eject() {
    CardInput *input = InputMgr_GetPlayer(GetInputManager(), 0);
    switch (this->subState) {
    case 0:
        if (MsgPopup_GetCurrent() == -1) {
            this->subState = 1;
            TweenI_Set(this->fader.p, 0, lbl_806D19C8[0], (short)lbl_806D19C8[0]);
            if (lbl_806D19C0 == 1) MsgPopup_Open(20);
            else MsgPopup_Open(1);
            card_eject_init();
            PlayerData_Reset(&g_playerData, 1);
        }
        break;
    case 1:
        if (card_eject_state_machine()) {
            switch (CardErr_CheckEject(Sci2Card_GetPrintErrorCode())) {
            case 0:
                TweenI_Set(this->fader.p, 0, lbl_806D19C8[0], (short)lbl_806D19C8[0]);
                this->subState = 2;
                break;
            case 6: case 7:
                MsgPopup_Finish();
                YesNo_Finish();
                this->state = -1;
                break;
            }
        }
        break;
    case 2:
        this->fader.p->Step();
        if (input->Pressed(lbl_806DA860) || this->fader.p->b >= this->fader.p->a) {
            MsgPopup_Close();
            this->subState = 3;
        }
        break;
    case 3:
        if (MsgPopup_GetCurrent() == -1) this->subState = 7;
        break;
    case 7:
        this->state = 10;
        this->subState = 8;
        break;
    }
}

void clMnCardT02::Save() {
    CardInput *input = InputMgr_GetPlayer(GetInputManager(), 0);
    switch (this->subState) {
    case 4:
        if (MsgPopup_GetCurrent() == -1) {
            card_save_trigger(1);
            MsgPopup_Open(8);
            this->subState = 5;
            lbl_806D19C0 = 1;
            lbl_806D19C4 = 0;
        }
        break;
    case 5:
        if (CardSave_Tick()) {
            switch (CardErr_CheckSave(Sci2Card_GetPrintErrorCode())) {
            case 0:
                this->subState = 6;
                TweenI_Set(this->fader.p, 0, lbl_806D19C8[0], (short)lbl_806D19C8[0]);
                break;
            case 6: case 7:
                MsgPopup_Finish();
                YesNo_Finish();
                this->state = -1;
                break;
            }
        } else {
            if (lbl_806D19C4 == 0) {
                if (CardRW_GetSubState() == 1) {
                    MsgPopup_Open(1);
                    lbl_806D19C4 = 1;
                }
            } else if (lbl_806D19C4 == 1) {
                if (CardRW_GetSubState() == 2) {
                    MsgPopup_Finish();
                    lbl_806D19C4 = 2;
                }
            }
        }
        break;
    case 6:
        this->fader.p->Step();
        if (input->Pressed(lbl_806DA860) || this->fader.p->b >= this->fader.p->a) {
            MsgPopup_Close();
            this->subState = 7;
        }
        break;
    case 7:
        if (MsgPopup_GetCurrent() == -1) {
            this->state = 10;
            this->subState = 8;
        }
        break;
    }
}

void clMnCardT02::Update() {
    CardInput *input = InputMgr_GetPlayer(GetInputManager(), 0);
    int state = this->state;
    if (state != 1 && state != 8) {
        if (input->Pressed(lbl_806DA860)) this->lightTimer = 10;
        if (this->lightTimer > 0) {
            --this->lightTimer;
            { CardMode *mode = PcbLink_GetInstance(); mode->light = 4; }
        } else {
            { CardMode *mode = PcbLink_GetInstance(); mode->light = 1; }
        }
    }
    switch (state) {
    case 0:
        if (this->arg2C == 1) {
            if (!g_playerData.b1A0) {
                this->slot = 3;
                MsgPopup_Open(6);
            } else {
                this->slot = 4;
                MsgPopup_Open(27);
            }
        } else {
            if (!g_playerData.b1A0) {
                this->slot = 3;
                MsgPopup_Open(7);
            } else {
                this->slot = 4;
                MsgPopup_Open(26);
            }
        }
        CreditMgr_SetActiveSlot(this->slot);
        TweenI_Set(this->fader.p, 0, lbl_806D19C8[0], (short)lbl_806D19C8[0]);
        this->state = 1;
        break;
    case 1:
        if (input->Pressed(lbl_806DA860)) { CardMode *mode = PcbLink_GetInstance(); mode->light = 0; }
        else { CardMode *mode = PcbLink_GetInstance(); mode->light = 1; }
        this->fader.p->Step();
        if (this->fader.p->b >= this->fader.p->a || input->Pressed(lbl_806DA860)) {
            if (Sci2Card_GetReceiptTestFlag()) {
                MsgPopup_Open(10);
                TweenI_Set(this->fader.p, 0, lbl_806D19C8[0], (short)lbl_806D19C8[0]);
                this->waitTimer = 180;
                this->state = 2;
            } else {
                MsgPopup_Close();
                this->state = 3;
            }
        }
        break;
    case 2:
        if (input->Pressed(lbl_806DA860)) { CardMode *mode = PcbLink_GetInstance(); mode->light = 0; }
        else { CardMode *mode = PcbLink_GetInstance(); mode->light = 1; }
        this->fader.p->Step();
        if (this->waitTimer != 0) --this->waitTimer;
        else if (this->fader.p->b >= this->fader.p->a || input->Pressed(lbl_806DA860)) {
            MsgPopup_Close();
            PlayerData_ResetForFlow();
            clMnSetting_Destroy();
            clMnSetting_GetInstance();
            lbl_806D19C0 = 0;
            this->state = 8;
            this->subState = 0;
        }
        break;
    case 3:
        if (MsgPopup_GetCurrent() == -1) {
            if (g_currentSceneState < 44) {
                if (this->slot == 3) YesNo_Open(10, 1);
                else YesNo_Open(12, 1);
            } else {
                if (this->slot == 3) YesNo_Open(2, 1);
                else YesNo_Open(11, 1);
            }
            TweenI_Set(this->fader.p, 0, 30, 30);
            this->state = 4;
        }
        break;
    case 4:
        this->fader.p->Step();
        if (this->fader.p->b >= this->fader.p->a) {
            int coins = CreditMgr_GetCoinCount(0, -1);
            if (this->coins != coins) this->timer = 1201;
            this->coins = coins;
            this->creditUnavailable = CardCreditUnavailable(this);
            this->state = 5;
        }
        break;
    case 5:
        Select();
        break;
    case 6:
        YesNo_SetChoice(0);
        this->fader.p->Step();
        if (this->fader.p->b >= this->fader.p->a) {
            this->cursor = 0;
            UiSE_Decide2();
            this->state = this->kind;
        }
        break;
    case 7:
        YesNo_SetChoice(1);
        this->fader.p->Step();
        if (this->fader.p->b >= this->fader.p->a) {
            this->cursor = 1;
            UiSE_Decide2();
            this->state = this->kind;
        }
        break;
    case 8:
        { CardMode *mode = PcbLink_GetInstance(); mode->light = 0; }
        Eject();
        break;
    case 9:
        Save();
        break;
    case 10:
        YesNo_Close();
        this->state = 11;
        break;
    case 11:
        if (list.p->entries.count <= 0 && !YesNo_IsOpen()) {
            this->finishState = 1;
            this->state = -1;
        }
        break;
    }
    list.p->Update();
}

void clMnCardT02::Draw() {
    list.p->Draw();
}
