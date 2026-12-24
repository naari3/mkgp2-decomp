#include "game/FlowScene.h"
#include "game/types/clButtonLamp.h"
#include "game/types/clSceneInterface.h"
#include "game/types/clMnTaskInterface.h"
#include "game/types/clMnSetting.h"
#include "game/types/clMnCardT02.h"
#include "game/types/clMnCardT01.h"
#include "game/types/clMnCardT00.h"
#include "game/types/clMnTimeSprTask.h"
#include "game/types/clMnPedalTasks.h"

extern "C" {
extern int g_cardMenuStep;
void SetSyncTarget(int); void *TextRenderer_GetInstance();
void clMnYesNoManager_Load(int); void clMnPopupManager_Load(int); void PreloadResource(int);
void clMnPopupManager_Free(); void clMnYesNoManager_Free(); void CardName_ReleaseTexture();
void SpriteHandle_DrawAllLayersThunk2(); void clMnPopupManager_Draw(); void clMnYesNoManager_Draw();
void HSD_StateInvalidate(int); void clMnPopupManager_Update(); void clMnYesNoManager_Update();
}
struct clMnCardT0 : clMnTaskInterface {
    std::auto_ptr<FlowSceneList> seq;
    std::auto_ptr<clIntCounter> fade;
    int state, result;
    virtual ~clMnCardT0();
    virtual void Finish();
    virtual void Update();
    virtual void Draw();
    void Start();
    void Advance();
    void Close();
    clMnCardT0() : clMnTaskInterface(0), seq(new clMnTaskManager), fade(new clIntCounter), state(0), result(0) {
        PreloadResource(0x1ECD);
        PreloadResource(0x72F);
        PreloadResource(0x734);
        PreloadResource(0x730);
        fade->Set(0, 0, 1);
    }
};

#include "game/types/clInputInterface.h"
extern "C" {
extern const int g_mnProceedButtons;
struct InputManager;
struct InputManager *GetInputManager(void); clInputInterface *InputMgr_GetPlayer(struct InputManager *,int);
void MsgPopup_Close();

void clMnTimeSprTask_SetTimer(clMnTimeSprTask *,int); void clMnLabel_Select(int);
void clMnTaskManager_Kill(void *,int);  int MsgPopup_GetCurrent();
clMnSetting *clMnSetting_GetInstance(); int Sci2Card_GetUnpackStatusCode(); unsigned char Sci2Card_GetReceiptTestFlag();
void MsgPopup_Open(int); void *clMnCardT01_Create(int); unsigned char ServiceValue_Get();
void *clMnTimeSprTask_Create(int,int); void *clMnCardT00_Create(int);
void ReleaseResource(int);
}


void clMnCardT0::Finish() { delete this; }
clMnCardT0::~clMnCardT0() {
    seq->KillAll();
    ReleaseResource(0x72F);
    ReleaseResource(0x734);
    ReleaseResource(0x730);
}
void clMnCardT0::Start() { clMnCardT0 *self = this;

    int mode;
    clMnTaskInterface *p;

    if (ServiceValue_Get()) {
        self->fade->Set(0, 0x78, 0x78);
        MsgPopup_Open(9);
        self->state = 1;
        return;
    }
    mode = clMnSetting_GetInstance()->mode;
    /* The list pointers are const locals: a const local keeps its own
     * register number (below `mode`, so mode is coloured first and takes
     * r30), where a plain local is replaced by get()'s temporary, which is
     * numbered above mode (docs/thread_tips.md, "A const local is not
     * replaced by the value it copies"). */
    {
        FlowSceneList *const seq = self->seq.get();
        seq->Add((clMnTaskInterface *)clMnTimeSprTask_Create(0, 8), 0);
    }
    p = self->seq->Find(8);
    if (p != 0) {
        clMnTimeSprTask_SetTimer(dynamic_cast<clMnTimeSprTask *>(p), g_cardMenuTimeouts[0] + 1);
    }
    {
        FlowSceneList *const seq = self->seq.get();
        seq->Add((clMnTaskInterface *)clMnPedalSprTask_Create(0, 0, 9), 0x32);
    }
    {
        FlowSceneList *const seq = self->seq.get();
        seq->Add((clMnTaskInterface *)clMnHandleTask_Create(0, 0xA), 0x32);
    }
    if (mode == 2) {
        FlowSceneList *const seq = self->seq.get();
        seq->Add((clMnTaskInterface *)clMnCardT00_Create(2), 0x28);
    } else if (Sci2Card_GetUnpackStatusCode() == 5) {
        FlowSceneList *list = self->seq.get();
        list->Add(new clMnCardT02(0, 4), 0x28);
    } else {
        FlowSceneList *const seq = self->seq.get();
        seq->Add((clMnTaskInterface *)clMnCardT00_Create(2), 0x28);
    }
    self->fade->Set(0, 0x3C, 0x3C);
    self->state = 2;
}

inline void clMnCardT0::Close() {
    clMnTaskManager_Kill(seq.get(), 8);
    clMnTaskInterface *p = seq->Find(9);
    if (p) clMnPedalSprTask_Close(dynamic_cast<clMnPedalSprTask *>(p));
    p = seq->Find(10);
    if (p) clMnHandleTask_Close(dynamic_cast<clMnHandleTask *>(p));
    MsgPopup_Close();
    state = 9;
}

void clMnCardT0::Advance() { clMnCardT0 *self = this;

    int mode;
    clMnTaskInterface *p = self->seq->Find(2);
    if (p) self->result = dynamic_cast<clMnCardT00 *>(p)->cursor;
    int n = 0;
    if (p) n = dynamic_cast<clMnCardT00 *>(p)->timer;
    clMnTaskInterface *o = self->seq->Find(8);
    if (o) clMnTimeSprTask_SetTimer(dynamic_cast<clMnTimeSprTask *>(o), n);
    if (!p) {
        mode = clMnSetting_GetInstance()->mode;
        if (self->result == 0) {
            if (Sci2Card_GetUnpackStatusCode() == 5) {
                if (mode == 2) self->state = 8;
                else {
                    FlowSceneList *list = self->seq.get();
                    list->Add(new clMnCardT02(0, 4), 0);
                    clMnLabel_Select(0x10);
                    self->state = 5;
                }
            } else self->state = 8;
        } else if (mode == 2) self->state = 8;
        else if (Sci2Card_GetReceiptTestFlag()) {
            self->fade->Set(0, 0x78, 0x78);
            MsgPopup_Open(10);
            self->state = 1;
        } else {
            FlowSceneList *list = self->seq.get();
            list->Add((clMnTaskInterface *)clMnCardT01_Create(3), 0);
            self->state = 4;
            clMnLabel_Select(0x11);
        }
    }
}

void clMnCardT0::Update() { clMnCardT0 *self = this;

    int n4;
    clMnTaskInterface *p4;
    clInputInterface *input = InputMgr_GetPlayer(GetInputManager(), 0);
    switch (self->state) {
    case 0: Start(); break;
    case 1:
        if (input->IsPressed(g_mnProceedButtons)) { clButtonLamp *m = PcbLink_GetInstance(); m->mode[0] = 0; }
        else { clButtonLamp *m = PcbLink_GetInstance(); m->mode[0] = 1; }
        self->fade->Step();
        if (input->IsPressed(g_mnProceedButtons) || self->fade->frame >= self->fade->duration) {
            MsgPopup_Close();
            self->state = 8;
        }
        break;
    case 2:
        self->fade->Step();
        if (self->fade->frame >= self->fade->duration) {
            self->fade->Set(0, 0, 1);
            if (self->seq->Find(4)) {
                self->state = 5;
                clMnLabel_Select(0x10);
            } else { self->state = 3; clMnLabel_Select(0x12); }
        }
        break;
    case 3: Advance(); break;
    case 4: {
        p4 = self->seq->Find(3);
        if (p4) self->result = dynamic_cast<clMnCardT01 *>(p4)->cursor;
        n4 = 0;
        if (p4) n4 = dynamic_cast<clMnCardT01 *>(p4)->timer;
        clMnTaskInterface *q = self->seq->Find(8);
        if (q) clMnTimeSprTask_SetTimer(dynamic_cast<clMnTimeSprTask *>(q), n4);
        if (!p4) self->state = 8;
        break;
    }
    case 5: {
        int n;
        clMnTaskInterface *p = self->seq->Find(4);
        if (p) self->result = dynamic_cast<clMnCardT02 *>(p)->cursor;
        n = 0;
        if (p) n = dynamic_cast<clMnCardT02 *>(p)->timer;
        clMnTaskInterface *q = self->seq->Find(8);
        if (q) clMnTimeSprTask_SetTimer(dynamic_cast<clMnTimeSprTask *>(q), n);
        if (!p) self->state = 8;
        break;
    }
    case 8: Close(); break;
    case 9:
        if (self->seq->Count() <= 0 && MsgPopup_GetCurrent() == -1) { self->finishState = 1; self->state = -1; }
        break;
    }
    self->seq->Update();
}

void clMnCardT0::Draw() { seq->Draw(); }

struct clMnCard : clSceneInterface {
    virtual ~clMnCard();
    virtual void Destroy();
    virtual void Update();
    virtual void Draw();
    std::auto_ptr<FlowSceneList> seq;
    int step;
    clMnCard() : seq(new clMnTaskManager), step(0) {
        SetSyncTarget(9);
        g_cardMenuStep = 0;
        TextRenderer_GetInstance();
        clMnYesNoManager_Load(6);
        clMnPopupManager_Load(7);
        FlowSceneList *list = seq.get();
        list->Add((clMnTaskInterface *)new clMnCardT0, 0);
        clMnTaskInterface *task = seq->Find(0);
        if (task) {
            int n = step;
            dynamic_cast<clMnCardT0 *>((clMnTaskInterface *)task)->result = n;
        }
    }
};

clMnCard::~clMnCard() {
    seq->KillAll();
    clMnPopupManager_Free();
    clMnYesNoManager_Free();
    CardName_ReleaseTexture();
}
extern "C" clMnCard *clMnCard_Create() { return new clMnCard; }
void clMnCard::Destroy() { delete this; }
void clMnCard::Update() {
    if (done == 0) {
        clMnTaskInterface *p = seq->Find(0);
        if (p != 0) {
            step = dynamic_cast<clMnCardT0 *>(p)->result;
        }
        if (seq->Count() <= 0) done = 1;
        seq->Update();
        clMnYesNoManager_Update();
        clMnPopupManager_Update();
    }
}
void clMnCard::Draw() {
    if (done == 0) {
        seq->Draw();
        clMnYesNoManager_Draw();
        clMnPopupManager_Draw();
        SpriteHandle_DrawAllLayersThunk2();
        HSD_StateInvalidate(-1);
    }
}
