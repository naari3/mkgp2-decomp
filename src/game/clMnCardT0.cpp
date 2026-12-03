#include "game/FlowScene.h"
#include "game/types/clSceneInterface.h"
#include "game/types/clMnTaskInterface.h"
#include "game/types/clMnSetting.h"

extern "C" {
extern int lbl_806D19B8, lbl_806D0108, lbl_806D00C8;
void SetSyncTarget(int); void *TextRenderer_GetInstance();
void clMnYesNoManager_Load(int); void clMnPopupManager_Load(int); void PreloadResource(int);
char *__dynamic_cast(void *, int, void *, void *, int);
void clMnPopupManager_Free(); void clMnYesNoManager_Free(); void fn_801F8E54();
void SpriteHandle_DrawAllLayersThunk2(); void clMnPopupManager_Draw(); void clMnYesNoManager_Draw();
void HSD_StateInvalidate(int); void clMnPopupManager_Update(); void clMnYesNoManager_Update();
}
struct clMnCardT0 : clMnTaskInterface {
    VHolder<FlowSceneList> seq;
    VHolder<clIntCounter> fade;
    int state, result;
    virtual ~clMnCardT0();
    virtual void Finish();
    virtual void Update();
    virtual void Draw();
    void Start();
    void Advance();
    clMnCardT0() : clMnTaskInterface(0), seq(new SceneListImpl), fade(new clIntCounter), state(0), result(0) {
        PreloadResource(0x1ECD); PreloadResource(0x72F); PreloadResource(0x734); PreloadResource(0x730);
        fade.p->Set(0, 0, 1);
    }
};

struct CardInput {
    virtual void v0(); virtual void v1(); virtual float v2();
    virtual void v3(); virtual float v4(); virtual float v5();
    virtual unsigned char Pressed(int);
};
struct CardMode { int pad[2]; int light; };
struct StepSeq { void Add(void *, int); };
struct Obj801FA6A4 { char pad[0x48]; Obj801FA6A4(int,int); };
struct Obj801FA864 { char pad[0x48]; Obj801FA864(int,int); };
extern "C" {
extern const int lbl_806DA860;
extern int lbl_803BFF40[], lbl_806D00D0, lbl_806D00D8, lbl_806D00E0, lbl_806D00F0, lbl_806D00F8, lbl_806D0100;
void *GetInputManager(); CardInput *InputMgr_GetPlayer(void *,int);
CardMode *PcbLink_GetInstance(); void MsgPopup_Close();
void TweenI_Set(void *,int,int,int);
void clMnTimeSprTask_SetTimer(void *,int); void clMnLabel_Select(int);
void clMnTaskManager_Kill(void *,int); void clMnPedalSprTask_Close(void *); void clMnHandleTask_Close(void *); int MsgPopup_GetCurrent();
clMnSetting *clMnSetting_GetInstance(); int Sci2Card_GetUnpackStatusCode(); unsigned char Sci2Card_GetReceiptTestFlag();
void MsgPopup_Open(int); void *clMnCardT01_Create(int); unsigned char ServiceValue_Get();
void *clMnTimeSprTask_Create(int,int); void *clMnPedalSprTask_Create(int,int,int); void *clMnHandleTask_Create(int,int); void *clMnCardT00_Create(int);
void ReleaseResource(int);
}

struct clMnCard : clSceneInterface {
    virtual ~clMnCard();
    virtual void Destroy();
    virtual void Update();
    virtual void Draw();
    VHolder<FlowSceneList> seq;
    int step;
    clMnCard() : seq(new SceneListImpl), step(0) {
        SetSyncTarget(9); lbl_806D19B8 = 0;
        TextRenderer_GetInstance(); clMnYesNoManager_Load(6); clMnPopupManager_Load(7);
        FlowSceneList *list = seq.p;
        MnTaskManager_Add(list, (clMnTaskInterface *)new clMnCardT0, 0);
        clMnTaskInterface *task = MnTaskManager_Find(seq.p, 0);
        if (task) {
            int n = step;
            dynamic_cast<clMnCardT0 *>((clMnTaskInterface *)task)->result = n;
        }
    }
};

void clMnCardT0::Finish() { delete this; }
clMnCardT0::~clMnCardT0() {
    MnTaskManager_KillAll(seq.p);
    ReleaseResource(0x72F); ReleaseResource(0x734); ReleaseResource(0x730);
}
void clMnCardT0::Start() { clMnCardT0 *self = this;

    int mode;
    void *p;

    if (ServiceValue_Get()) {
        TweenI_Set(self->fade.p, 0, 0x78, 0x78);
        MsgPopup_Open(9);
        self->state = 1;
        return;
    }
    mode = clMnSetting_GetInstance()->mode;
    {
        StepSeq *seq = (StepSeq *)self->seq.p;
        seq->Add(clMnTimeSprTask_Create(0, 8), 0);
    }
    p = MnTaskManager_Find(self->seq.p, 8);
    if (p != 0) {
        clMnTimeSprTask_SetTimer(__dynamic_cast(p, 0, &lbl_806D00D0, &lbl_806D00C8, 0), lbl_803BFF40[0] + 1);
    }
    {
        StepSeq *seq = (StepSeq *)self->seq.p;
        seq->Add(clMnPedalSprTask_Create(0, 0, 9), 0x32);
    }
    {
        StepSeq *seq = (StepSeq *)self->seq.p;
        seq->Add(clMnHandleTask_Create(0, 0xA), 0x32);
    }
    if (mode == 2) {
        StepSeq *seq = (StepSeq *)self->seq.p;
        seq->Add(clMnCardT00_Create(2), 0x28);
    } else if (Sci2Card_GetUnpackStatusCode() == 5) {
        /* Reusing the dead mode slot reproduces the original register choice. */
        mode = (int)self->seq.p;
        ((StepSeq *)mode)->Add(new Obj801FA864(0, 4), 0x28);
    } else {
        StepSeq *seq = (StepSeq *)self->seq.p;
        seq->Add(clMnCardT00_Create(2), 0x28);
    }
    TweenI_Set(self->fade.p, 0, 0x3C, 0x3C);
    self->state = 2;
}

void clMnCardT0::Advance() { clMnCardT0 *self = this;

    void *p = MnTaskManager_Find(self->seq.p, 2);
    if (p) self->result = *(int *)(__dynamic_cast(p, 0, &lbl_806D00F0, &lbl_806D00C8, 0) + 0x24);
    int n = 0;
    if (p) n = *(int *)(__dynamic_cast(p, 0, &lbl_806D00F0, &lbl_806D00C8, 0) + 0x20);
    void *o = MnTaskManager_Find(self->seq.p, 8);
    if (o) clMnTimeSprTask_SetTimer(__dynamic_cast(o, 0, &lbl_806D00D0, &lbl_806D00C8, 0), n);
    if (!p) {
        p = (void *)clMnSetting_GetInstance()->mode;
        if (self->result == 0) {
            if (Sci2Card_GetUnpackStatusCode() == 5) {
                if ((int)p == 2) self->state = 8;
                else {
                    p = self->seq.p;
                    ((StepSeq *)p)->Add(new Obj801FA6A4(0, 4), 0);
                    clMnLabel_Select(0x10);
                    self->state = 5;
                }
            } else self->state = 8;
        } else if ((int)p == 2) self->state = 8;
        else if (Sci2Card_GetReceiptTestFlag()) {
            TweenI_Set(self->fade.p, 0, 0x78, 0x78);
            MsgPopup_Open(10);
            self->state = 1;
        } else {
            p = self->seq.p;
            ((StepSeq *)p)->Add(clMnCardT01_Create(3), 0);
            self->state = 4;
            clMnLabel_Select(0x11);
        }
    }
}

void clMnCardT0::Update() { clMnCardT0 *self = this;

    int n4;
    void *p4;
    CardInput *input = InputMgr_GetPlayer(GetInputManager(), 0);
    switch (self->state) {
    case 0: Start(); break;
    case 1:
        if (input->Pressed(lbl_806DA860)) { CardMode *m = PcbLink_GetInstance(); m->light = 0; }
        else { CardMode *m = PcbLink_GetInstance(); m->light = 1; }
        self->fade.p->Step();
        if (input->Pressed(lbl_806DA860) || self->fade.p->frame >= self->fade.p->duration) {
            MsgPopup_Close(); self->state = 8;
        }
        break;
    case 2:
        self->fade.p->Step();
        if (self->fade.p->frame >= self->fade.p->duration) {
            TweenI_Set(self->fade.p, 0, 0, 1);
            if (MnTaskManager_Find(self->seq.p, 4)) {
                self->state = 5; clMnLabel_Select(0x10);
            } else { self->state = 3; clMnLabel_Select(0x12); }
        }
        break;
    case 3: Advance(); break;
    case 4: {
        p4 = MnTaskManager_Find(self->seq.p, 3);
        if (p4) self->result = *(int *)(__dynamic_cast(p4, 0, &lbl_806D00F8, &lbl_806D00C8, 0) + 0x24);
        n4 = 0;
        if (p4) n4 = *(int *)(__dynamic_cast(p4, 0, &lbl_806D00F8, &lbl_806D00C8, 0) + 0x20);
        void *q = MnTaskManager_Find(self->seq.p, 8);
        if (q) clMnTimeSprTask_SetTimer(__dynamic_cast(q, 0, &lbl_806D00D0, &lbl_806D00C8, 0), n4);
        if (!p4) self->state = 8;
        break;
    }
    case 5: {
        int n;
        void *p = MnTaskManager_Find(self->seq.p, 4);
        if (p) self->result = *(int *)(__dynamic_cast(p, 0, &lbl_806D0100, &lbl_806D00C8, 0) + 0x24);
        n = 0;
        if (p) n = *(int *)(__dynamic_cast(p, 0, &lbl_806D0100, &lbl_806D00C8, 0) + 0x20);
        void *q = MnTaskManager_Find(self->seq.p, 8);
        if (q) clMnTimeSprTask_SetTimer(__dynamic_cast(q, 0, &lbl_806D00D0, &lbl_806D00C8, 0), n);
        if (!p) self->state = 8;
        break;
    }
    case 8: {
        clMnTaskManager_Kill(self->seq.p, 8);
        void *p = MnTaskManager_Find(self->seq.p, 9);
        if (p) clMnPedalSprTask_Close(__dynamic_cast(p, 0, &lbl_806D00D8, &lbl_806D00C8, 0));
        p = MnTaskManager_Find(self->seq.p, 10);
        if (p) clMnHandleTask_Close(__dynamic_cast(p, 0, &lbl_806D00E0, &lbl_806D00C8, 0));
        MsgPopup_Close(); self->state = 9;
        break;
    }
    case 9:
        if (self->seq.p->entries.count <= 0 && MsgPopup_GetCurrent() == -1) { self->finishState = 1; self->state = -1; }
        break;
    }
    self->seq.p->Update();
}

void clMnCardT0::Draw() { seq.p->Draw(); }

clMnCard::~clMnCard() {
    MnTaskManager_KillAll(seq.p);
    clMnPopupManager_Free(); clMnYesNoManager_Free(); fn_801F8E54();
}
extern "C" clMnCard *clMnCard_Create() { return new clMnCard; }
void clMnCard::Destroy() { delete this; }
void clMnCard::Update() {
    if (done == 0) {
        clMnTaskInterface *p = MnTaskManager_Find(seq.p, 0);
        if (p != 0) {
            step = dynamic_cast<clMnCardT0 *>((clMnTaskInterface *)p)->result;
        }
        if (seq.p->entries.count <= 0) done = 1;
        seq.p->Update();
        clMnYesNoManager_Update(); clMnPopupManager_Update();
    }
}
void clMnCard::Draw() {
    if (done == 0) {
        seq.p->Draw();
        clMnYesNoManager_Draw(); clMnPopupManager_Draw(); SpriteHandle_DrawAllLayersThunk2(); HSD_StateInvalidate(-1);
    }
}
