/* clMnCardT00 card read/print/cleaning task; RTTI and __vt__9clCGameKP emitted by C++. */
#include "game/types/size_t.h"
#include "game/types/PlayerData.h"
#include "game/types/InputPlayer.h"
#include "game/types/PcbMode.h"
void *operator new(size_t);
void operator delete(void *) throw();
struct Fader { int vptr; short duration, time; };
struct CardSeq {
    virtual void v8(); virtual void Tick(); virtual void Draw();
    int count;
};
struct CardInfo { int unk0, printCount; };
struct clYTaskInterface {
    virtual ~clYTaskInterface();
    int id, wait, done;
};
struct clMnTaskInterface : clYTaskInterface {
    virtual ~clMnTaskInterface();
    virtual void Finish(); virtual void Update(); virtual void Draw();
};
struct clMnCardT0Interface : clMnTaskInterface {
    clMnCardT0Interface(int);
    virtual ~clMnCardT0Interface();
    CardSeq *seq; Fader *fader;
    int state, result, timeout, active;
};
extern "C" const int lbl_803BFF40[];
struct clMnCardT00 : clMnCardT0Interface {
    clMnCardT00(int arg) : clMnCardT0Interface(arg), kind(2), retries(0), reading(0), flash(0) {
        state = 0; result = 0; timeout = lbl_803BFF40[0] + 1;
    }
    virtual ~clMnCardT00();
    virtual void Finish(); virtual void Update(); virtual void Draw();
    void PrintCard(); void CleanCard();
    int kind, retries; unsigned char reading; char pad31[3]; int flash;
};
extern "C" {
extern unsigned char lbl_806D14A0;
void YesNo_Open(int, int);
void YesNo_ShowButtonText(int);
void card_send_cleaning_cmd_init();
unsigned char card_cleaning_state_machine();
int Sci2Card_GetPrintErrorCode();
int CardErr_CheckCleaning(int, int);
void YesNo_SetChoice(int);
void UiSE_Decide2();
void MnTaskManager_KillAll(void *);
void MsgPopup_Finish();
void YesNo_Finish();
void card_send_ping_cmd_init();
unsigned char card_ping_state_machine();
int CardErr_CheckPing();
void Sci2Card_ResetRetryAndStatus();
unsigned char Sci2Card_GetByteFlag1224();
void card_send_read_cmd_init();
void YesNo_Close();
unsigned char YesNo_IsOpen();
int Sci2Card_PollResponseStatusTri();
void UiSE_CountdownTick(int);
extern const int lbl_806DA860;
extern const char lbl_803BFCB8[];
extern const int lbl_803BFF54[];
extern PlayerData g_playerData;
void *GetInputManager(void);
InputPlayer *InputMgr_GetPlayer(void *mgr, int idx);
PcbMode *PcbLink_GetInstance(void);
unsigned char card_read_tick(void);
void MsgPopup_Close(void);
void CardRegister_KickoffArm(void);
int MsgPopup_GetCurrent(void);
int CardErr_CheckRead(int code);
int CardErr_CheckEject(int code);
CardInfo *clMnSetting_GetInstance(void);
void clMnCardInfo_IncCardCheckCount(CardInfo *info);
void clMnCardInfo_Reset(CardInfo *info);
void DebugPrintf(const char *fmt, ...);
void PlayerData_ResetForFlow(void);
void MsgPopup_Open(int id);
void TweenI_Set(Fader *f, int a, int b, int c);
void card_eject_init(void);
void PlayerData_Reset(PlayerData *data, int arg);
unsigned char card_eject_state_machine(void);
unsigned char YesNo_GetPromptActive(void);
int MenuInput_GetDir(InputPlayer *input);
void YesNo_SetPromptActive(int arg);
void UiSE_SelectChange(void);
}
static inline void FaderTick(Fader *f) {
    short d;
    f->time++; d = f->duration;
    if (f->time >= d) f->time = d;
}
static inline bool FaderDone(Fader *f) { return f->time >= f->duration; }
static inline void CardFadeTick(Fader *f) {
    f->time++;
    short d = f->duration;
    if (f->time >= d) f->time = d;
}

clMnCardT00::~clMnCardT00() {}

extern "C" clMnCardT00 *clMnCardT00_Create(int arg) { return new clMnCardT00(arg); }

void clMnCardT00::Finish() { delete this; }

void clMnCardT00::CleanCard() {
    InputPlayer *input = InputMgr_GetPlayer(GetInputManager(), 0);
    unsigned char busy = YesNo_GetPromptActive();
    int prev = this->active;
    unsigned char done;
    int retry;

    if (MsgPopup_GetCurrent() == -1) {
        this->active += MenuInput_GetDir(input);
    }
    if (this->active < 0) {
        this->active = 0;
    } else if (this->active > 1) {
        this->active = 1;
    }
    YesNo_SetChoice(this->active);
    done = card_cleaning_state_machine();
    if (input->Pressed(lbl_806DA860)) {
        if (this->active == 1) {
            this->state = 3;
            done = 0;
        } else if (!busy) {
            if (this->retries < 1) {
                this->retries++;
                this->timeout = lbl_803BFF54[0] + 1;
            }
            UiSE_Decide2();
            YesNo_SetPromptActive(1);
        }
    }
    if (done == 1) {
        retry = 1;
        if (this->timeout <= 1) {
            retry = 0;
        }
        switch (CardErr_CheckCleaning(Sci2Card_GetPrintErrorCode(), retry)) {
        case 0:
            MsgPopup_Close();
            YesNo_SetChoice(0);
            this->active = 0;
            UiSE_Decide2();
            this->state = 7;
            break;
        case 6:
        case 7:
            MnTaskManager_KillAll(this->seq);
            MsgPopup_Finish();
            YesNo_Finish();
            this->state = -1;
            break;
        case 9:
            break;
        }
    }
    if (prev != this->active) {
        UiSE_SelectChange();
    }
    if (this->timeout <= 0) {
        this->state = 3;
    }
}

void clMnCardT00::PrintCard() {
    InputPlayer *input = InputMgr_GetPlayer(GetInputManager(), 0);
    int state = this->result;
    int voices[8] = { 0x12, 0x13, 0x15, 0x16, 0xC, 0xD, 0xF, 0x10 };
    int voice;
    int sel;

    if (state != 0 && state != 1) {
        PcbMode *m = PcbLink_GetInstance();
        m->light = 0;
    } else {
        PcbMode *m = PcbLink_GetInstance();
        m->light = 4;
    }

    switch (state) {
    case 0:
        if (card_read_tick()) {
            MsgPopup_Close();
            this->result = 1;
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
            this->result = 6;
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
            MnTaskManager_KillAll(this->seq);
            MsgPopup_Finish();
            YesNo_Finish();
            this->state = -1;
            break;
        case 9:
            this->result = 0;
            break;
        }
        if (sel == -1) {
            break;
        }
        clMnCardInfo_IncCardCheckCount(clMnSetting_GetInstance());
        voice = voices[sel * 2];
        if (clMnSetting_GetInstance()->printCount >= 3) {
            voice = voices[sel * 2 + 1];
        }
        PlayerData_ResetForFlow();
        clMnCardInfo_Reset(clMnSetting_GetInstance());
        MsgPopup_Open(voice);
        TweenI_Set(this->fader, 0, 0x78, 0x78);
        this->result = 2;
        break;
    case 2:
        FaderTick(this->fader);
        if (input->Pressed(lbl_806DA860) || FaderDone(this->fader)) {
            card_eject_init();
            PlayerData_Reset(&g_playerData, 1);
            MsgPopup_Open(1);
            this->result = 3;
        }
        break;
    case 3:
        if (!card_eject_state_machine()) {
            break;
        }
        switch (CardErr_CheckEject(Sci2Card_GetPrintErrorCode())) {
        case 0:
            TweenI_Set(this->fader, 0, 0x78, 0x78);
            this->result = 4;
            break;
        case 6:
        case 7:
            MnTaskManager_KillAll(this->seq);
            MsgPopup_Finish();
            YesNo_Finish();
            this->state = -1;
            this->result = 7;
            break;
        case 9:
            this->result = 3;
            break;
        }
        break;
    case 4:
        FaderTick(this->fader);
        if (input->Pressed(lbl_806DA860) || FaderDone(this->fader)) {
            MsgPopup_Close();
            Sci2Card_ResetRetryAndStatus();
            if (clMnSetting_GetInstance()->printCount < 3 && this->timeout > 1) {
                this->result = 5;
            } else {
                this->result = 6;
            }
        }
        break;
    case 5:
        if (MsgPopup_GetCurrent() == -1) {
            this->timeout = lbl_803BFF54[0] + 1;
            YesNo_ShowButtonText(1);
            card_send_cleaning_cmd_init();
            this->reading = 0;
            this->state = 2;
            this->result = 0;
        }
        break;
    case 6:
        if (MsgPopup_GetCurrent() == -1) {
            this->result = 7;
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
        if (input->Pressed(lbl_806DA860)) this->flash = 10;
        if (this->flash > 0) {
            this->flash--;
            PcbMode *m = PcbLink_GetInstance(); m->light = 4;
        } else { PcbMode *m = PcbLink_GetInstance(); m->light = 1; }
    }
    switch (state) {
    case -1: break;
    case 0:
        YesNo_Open(0, 1);
        if (lbl_806D14A0) YesNo_ShowButtonText(0);
        card_send_cleaning_cmd_init();
        TweenI_Set(this->fader, 0, 30, 30);
        this->state = 1;
        break;
    case 1:
        CardFadeTick(this->fader);
        if (this->fader->time >= this->fader->duration) this->state = 2;
        break;
    case 2: CleanCard(); break;
    case 3:
        if (card_cleaning_state_machine() == 1) {
            switch (CardErr_CheckCleaning(Sci2Card_GetPrintErrorCode(), 0)) {
            case 0:
                MsgPopup_Close(); YesNo_SetChoice(0); this->active = 0;
                UiSE_Decide2(); this->state = 7;
                break;
            case 6: case 7:
                MnTaskManager_KillAll(this->seq); MsgPopup_Finish(); YesNo_Finish(); this->state = -1;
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
                YesNo_SetChoice(0); this->active = 0; MsgPopup_Close();
                Sci2Card_ResetRetryAndStatus(); this->state = 8; this->result = 0;
                break;
            case 0:
                if (!Sci2Card_GetByteFlag1224()) {
                    if (this->active == 0) { YesNo_SetChoice(1); this->active = 1; }
                    UiSE_Decide2(); MsgPopup_Close(); this->state = 9;
                } else {
                    YesNo_SetChoice(0); this->active = 0; MsgPopup_Close(); this->state = 7;
                }
                break;
            case 6: case 7:
                MnTaskManager_KillAll(this->seq); MsgPopup_Finish(); YesNo_Finish(); this->state = -1;
                break;
            }
        }
        break;
    case 5:
        YesNo_SetChoice(0);
        CardFadeTick(this->fader);
        if (this->fader->time >= this->fader->duration) {
            this->active = 0; UiSE_Decide2(); this->state = this->kind;
        }
        break;
    case 6:
        YesNo_SetChoice(1);
        CardFadeTick(this->fader);
        if (this->fader->time >= this->fader->duration) {
            this->active = 1; UiSE_Decide2(); this->state = this->kind;
        }
        break;
    case 7:
        if (MsgPopup_GetCurrent() == -1) { PcbMode *m = PcbLink_GetInstance(); m->light = 4; }
        else { PcbMode *m = PcbLink_GetInstance(); m->light = 0; }
        this->reading = 1; card_send_read_cmd_init(); this->state = 8; this->result = 0;
        break;
    case 8: PrintCard(); break;
    case 9: YesNo_Close(); this->state = 10; break;
    case 10:
        if (this->seq->count <= 0 && !YesNo_IsOpen()) { this->done = 1; this->state = -1; }
        break;
    }
    if (this->state >= 2 && this->timeout > 0 && !this->reading) this->timeout--;
    if (this->timeout <= 0 && Sci2Card_PollResponseStatusTri() == 2) this->timeout = 1;
    UiSE_CountdownTick(this->timeout);
    this->seq->Tick();
}

void clMnCardT00::Draw() { seq->Draw(); }
