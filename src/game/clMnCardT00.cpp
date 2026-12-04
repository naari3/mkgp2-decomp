/* clMnCardT00 card read/print/cleaning task; RTTI and vtable emitted by C++. */
#include "game/types/size_t.h"
#include "game/types/PlayerData.h"
#include "game/types/InputPlayer.h"
#include "game/types/clButtonLamp.h"
void *operator new(size_t);
void operator delete(void *) throw();
#include "game/FlowScene.h"
#include "game/types/clMnSetting.h"
extern "C" const int lbl_803BFF40[];
struct clMnCardT00 : clMnCardT0Interface {
    clMnCardT00(int arg) : clMnCardT0Interface(arg), kind(2), retries(0), reading(0), flash(0) {
        state = 0; subState = 0; timer = lbl_803BFF40[0] + 1;
    }
    virtual ~clMnCardT00();
    virtual void Finish(); virtual void Update(); virtual void Draw();
    void PrintCard(); void CleanCard();
    int kind, retries; unsigned char reading; char pad31[3]; int flash;
};
extern "C" {
extern unsigned char g_yesNoHideButtonText;
void YesNo_Open(int, int);
void YesNo_ShowButtonText(int);
void card_send_cleaning_cmd_init();
unsigned char card_cleaning_state_machine();
int Sci2Card_GetPrintErrorCode();
int CardErr_CheckCleaning(int, int);
void YesNo_SetChoice(int);
void UiSE_Decide2();
void MsgPopup_Finish();
void YesNo_Finish();
void card_send_ping_cmd_init();
unsigned char card_ping_state_machine();
int CardErr_CheckPing();
void Sci2Card_ResetRetryAndStatus();
unsigned char Sci2Card_IsCardInReader();
void card_send_read_cmd_init();
void YesNo_Close();
unsigned char YesNo_IsOpen();
int Sci2Card_PollResponseStatusTri();
void UiSE_CountdownTick(int);
extern const int lbl_806DA860;
extern const int lbl_803BFF54[];
extern PlayerData g_playerData;
void *GetInputManager(void);
InputPlayer *InputMgr_GetPlayer(void *mgr, int idx);
unsigned char card_read_tick(void);
void MsgPopup_Close(void);
void CardRegister_KickoffArm(void);
int MsgPopup_GetCurrent(void);
int CardErr_CheckRead(int code);
int CardErr_CheckEject(int code);
clMnSetting *clMnSetting_GetInstance(void);
void clMnCardInfo_IncCardCheckCount(clMnSetting *info);
void clMnCardInfo_Reset(clMnSetting *info);
void DebugPrintf(const char *fmt, ...);
void PlayerData_ResetForFlow(void);
void MsgPopup_Open(int id);
void TweenI_Set(clIntCounter *f, int a, int b, int c);
void card_eject_init(void);
void PlayerData_Reset(PlayerData *data, int arg);
unsigned char card_eject_state_machine(void);
unsigned char YesNo_GetPromptActive(void);
int MenuInput_GetDir(InputPlayer *input);
void YesNo_SetPromptActive(int arg);
void UiSE_SelectChange(void);
}

clMnCardT00::~clMnCardT00() {}

extern "C" clMnCardT00 *clMnCardT00_Create(int arg) { return new clMnCardT00(arg); }

void clMnCardT00::Finish() { delete this; }

void clMnCardT00::CleanCard() {
    InputPlayer *input = InputMgr_GetPlayer(GetInputManager(), 0);
    unsigned char busy = YesNo_GetPromptActive();
    int prev = this->cursor;
    unsigned char done;
    int retry;

    if (MsgPopup_GetCurrent() == -1) {
        this->cursor += MenuInput_GetDir(input);
    }
    if (this->cursor < 0) {
        this->cursor = 0;
    } else if (this->cursor > 1) {
        this->cursor = 1;
    }
    YesNo_SetChoice(this->cursor);
    done = card_cleaning_state_machine();
    if (input->IsPressed(lbl_806DA860)) {
        if (this->cursor == 1) {
            this->state = 3;
            done = 0;
        } else if (!busy) {
            if (this->retries < 1) {
                this->retries++;
                this->timer = lbl_803BFF54[0] + 1;
            }
            UiSE_Decide2();
            YesNo_SetPromptActive(1);
        }
    }
    if (done == 1) {
        retry = 1;
        if (this->timer <= 1) {
            retry = 0;
        }
        switch (CardErr_CheckCleaning(Sci2Card_GetPrintErrorCode(), retry)) {
        case 0:
            MsgPopup_Close();
            YesNo_SetChoice(0);
            this->cursor = 0;
            UiSE_Decide2();
            this->state = 7;
            break;
        case 6:
        case 7:
            MnTaskManager_KillAll(this->list.p);
            MsgPopup_Finish();
            YesNo_Finish();
            this->state = -1;
            break;
        case 9:
            break;
        }
    }
    if (prev != this->cursor) {
        UiSE_SelectChange();
    }
    if (this->timer <= 0) {
        this->state = 3;
    }
}

void clMnCardT00::PrintCard() {
    InputPlayer *input = InputMgr_GetPlayer(GetInputManager(), 0);
    int state = this->subState;
    int voices[8] = { 0x12, 0x13, 0x15, 0x16, 0xC, 0xD, 0xF, 0x10 };
    int voice;
    int sel;

    if (state != 0 && state != 1) {
        clButtonLamp *m = PcbLink_GetInstance();
        m->mode[0] = 0;
    } else {
        clButtonLamp *m = PcbLink_GetInstance();
        m->mode[0] = 4;
    }

    switch (state) {
    case 0:
        if (card_read_tick()) {
            MsgPopup_Close();
            this->subState = 1;
            CardRegister_KickoffArm();
        }
        break;
    case 1:
        if (MsgPopup_GetCurrent() != -1) {
            break;
        }
        sel = -1;
        switch (CardErr_CheckRead(Sci2Card_GetPrintErrorCode())) {
        case 0:
            clMnCardInfo_IncCardCheckCount(clMnSetting_GetInstance());
            clMnCardInfo_Reset(clMnSetting_GetInstance());
            this->subState = 6;
            DebugPrintf("card read ok *************\n");
            break;
        case 1:
            sel = 0;
            break;
        case 2:
            sel = 1;
            break;
        case 3:
            sel = 2;
            break;
        case 4:
            sel = 3;
            break;
        case 6:
        case 7:
            MnTaskManager_KillAll(this->list.p);
            MsgPopup_Finish();
            YesNo_Finish();
            this->state = -1;
            break;
        case 9:
            this->subState = 0;
            break;
        }
        if (sel == -1) {
            break;
        }
        clMnCardInfo_IncCardCheckCount(clMnSetting_GetInstance());
        voice = voices[sel * 2];
        if (clMnSetting_GetInstance()->checkCount >= 3) {
            voice = voices[sel * 2 + 1];
        }
        PlayerData_ResetForFlow();
        clMnCardInfo_Reset(clMnSetting_GetInstance());
        MsgPopup_Open(voice);
        TweenI_Set(this->fader.p, 0, 0x78, 0x78);
        this->subState = 2;
        break;
    case 2:
        this->fader.p->Step();
        if (input->IsPressed(lbl_806DA860) || this->fader.p->Done()) {
            card_eject_init();
            PlayerData_Reset(&g_playerData, 1);
            MsgPopup_Open(1);
            this->subState = 3;
        }
        break;
    case 3:
        if (!card_eject_state_machine()) {
            break;
        }
        switch (CardErr_CheckEject(Sci2Card_GetPrintErrorCode())) {
        case 0:
            TweenI_Set(this->fader.p, 0, 0x78, 0x78);
            this->subState = 4;
            break;
        case 6:
        case 7:
            MnTaskManager_KillAll(this->list.p);
            MsgPopup_Finish();
            YesNo_Finish();
            this->state = -1;
            this->subState = 7;
            break;
        case 9:
            this->subState = 3;
            break;
        }
        break;
    case 4:
        this->fader.p->Step();
        if (input->IsPressed(lbl_806DA860) || this->fader.p->Done()) {
            MsgPopup_Close();
            Sci2Card_ResetRetryAndStatus();
            if (clMnSetting_GetInstance()->checkCount < 3 && this->timer > 1) {
                this->subState = 5;
            } else {
                this->subState = 6;
            }
        }
        break;
    case 5:
        if (MsgPopup_GetCurrent() == -1) {
            this->timer = lbl_803BFF54[0] + 1;
            YesNo_ShowButtonText(1);
            card_send_cleaning_cmd_init();
            this->reading = 0;
            this->state = 2;
            this->subState = 0;
        }
        break;
    case 6:
        if (MsgPopup_GetCurrent() == -1) {
            this->subState = 7;
            MsgPopup_Close();
            this->state = 9;
        }
        break;
    }
}

void clMnCardT00::Update() {
    InputPlayer *input = InputMgr_GetPlayer(GetInputManager(), 0);
    int state = this->state;
    if (state != 7 && state != 8) {
        if (input->IsPressed(lbl_806DA860)) this->flash = 10;
        if (this->flash > 0) {
            this->flash--;
            clButtonLamp *m = PcbLink_GetInstance(); m->mode[0] = 4;
        } else { clButtonLamp *m = PcbLink_GetInstance(); m->mode[0] = 1; }
    }
    switch (state) {
    case -1: break;
    case 0:
        YesNo_Open(0, 1);
        if (g_yesNoHideButtonText) YesNo_ShowButtonText(0);
        card_send_cleaning_cmd_init();
        TweenI_Set(this->fader.p, 0, 30, 30);
        this->state = 1;
        break;
    case 1:
        this->fader.p->Step();
        if (this->fader.p->frame >= this->fader.p->duration) this->state = 2;
        break;
    case 2: CleanCard(); break;
    case 3:
        if (card_cleaning_state_machine() == 1) {
            switch (CardErr_CheckCleaning(Sci2Card_GetPrintErrorCode(), 0)) {
            case 0:
                MsgPopup_Close(); YesNo_SetChoice(0); this->cursor = 0;
                UiSE_Decide2(); this->state = 7;
                break;
            case 6: case 7:
                MnTaskManager_KillAll(this->list.p); MsgPopup_Finish(); YesNo_Finish(); this->state = -1;
                break;
            case 9:
                card_send_ping_cmd_init(); this->state = 4;
                break;
            case 8: break;
            }
        }
        break;
    case 4:
        if (card_ping_state_machine()) {
            switch (CardErr_CheckPing()) {
            default:
                YesNo_SetChoice(0); this->cursor = 0; MsgPopup_Close();
                Sci2Card_ResetRetryAndStatus(); this->state = 8; this->subState = 0;
                break;
            case 0:
                if (!Sci2Card_IsCardInReader()) {
                    if (this->cursor == 0) { YesNo_SetChoice(1); this->cursor = 1; }
                    UiSE_Decide2(); MsgPopup_Close(); this->state = 9;
                } else {
                    YesNo_SetChoice(0); this->cursor = 0; MsgPopup_Close(); this->state = 7;
                }
                break;
            case 6: case 7:
                MnTaskManager_KillAll(this->list.p); MsgPopup_Finish(); YesNo_Finish(); this->state = -1;
                break;
            }
        }
        break;
    case 5:
        YesNo_SetChoice(0);
        this->fader.p->Step();
        if (this->fader.p->frame >= this->fader.p->duration) {
            this->cursor = 0; UiSE_Decide2(); this->state = this->kind;
        }
        break;
    case 6:
        YesNo_SetChoice(1);
        this->fader.p->Step();
        if (this->fader.p->frame >= this->fader.p->duration) {
            this->cursor = 1; UiSE_Decide2(); this->state = this->kind;
        }
        break;
    case 7:
        if (MsgPopup_GetCurrent() == -1) { clButtonLamp *m = PcbLink_GetInstance(); m->mode[0] = 4; }
        else { clButtonLamp *m = PcbLink_GetInstance(); m->mode[0] = 0; }
        this->reading = 1; card_send_read_cmd_init(); this->state = 8; this->subState = 0;
        break;
    case 8: PrintCard(); break;
    case 9: YesNo_Close(); this->state = 10; break;
    case 10:
        if (this->list.p->entries.count <= 0 && !YesNo_IsOpen()) { this->finishState = 1; this->state = -1; }
        break;
    }
    if (this->state >= 2 && this->timer > 0 && !this->reading) this->timer--;
    if (this->timer <= 0 && Sci2Card_PollResponseStatusTri() == 2) this->timer = 1;
    UiSE_CountdownTick(this->timer);
    this->list.p->Update();
}

void clMnCardT00::Draw() { list.p->Draw(); }
