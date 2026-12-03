#include "game/FlowScene.h"
#include "game/types/clSceneInterface.h"
struct SetupReceipt;

#include "game/types/clRsCardT1.h"
extern "C" void FlowPanel_Destroy(PrintKart *, short);
struct PrintKartHolder {
    PrintKart *p;
    PrintKartHolder(PrintKart *q) : p(q) {}
    ~PrintKartHolder() throw() { FlowPanel_Destroy(p, 1); }
};
struct PrintSprite { ~PrintSprite(); };
template <class T> struct PrintOwn {
    T *p;
    ~PrintOwn() throw() { delete p; }
};
template <class T> struct PrintVecData {
    int cap, count;
    T *data;
    ~PrintVecData() { if (data) operator delete(data); }
};
template <class T> struct PrintVecBase : PrintVecData<T> { ~PrintVecBase() {} };
template <class T> struct PrintVec : PrintVecBase<T> {
    ~PrintVec() {}
    T *begin() { return this->data; }
    T *end() { return this->data + this->count; }
};
struct PrintKeyData { int cap, count; void *data; ~PrintKeyData(); };
struct PrintKeyMid : PrintKeyData { ~PrintKeyMid() {} };
struct PrintKeyVec : PrintKeyMid { ~PrintKeyVec() {} };
struct PrintKeyboard {
    unsigned char english;
    PrintKeyVec groups;
    char tail[0x40 - 0x10];
};
struct SetupName {
    PrintKeyboard keyboard;
    PrintOwn<PrintSprite> cursor;
    char *bufs[4][15];
    int phase;
    char pad138[0x10];
    PrintVec<VObject *> objs;
    SetupName(bool english);
    ~SetupName();
    unsigned char Done() { return phase == 5 ? true : false; }
};
struct PrintMessage { ~PrintMessage(); };
extern "C" {
extern PrintMessage *g_flowCardFader;
extern const int g_cardFadeFrames;
void SetRumbleOutput(int, int);
}
static inline void SetInput(unsigned char enabled) {
    InputState *in = GetInput();
    in->enabled = enabled;
    in->held = 0;
    in->edge = 0;
}
inline SetupName::~SetupName() {
    for (VObject **it = objs.begin(); it != objs.end(); it++) delete *it;
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 15; j++) operator delete(bufs[i][j]);
    }
    SetInput(0);
    if (g_flowCardFader) {
        delete g_flowCardFader;
        g_flowCardFader = 0;
    }
    SetRumbleOutput(0, 0);
    SetRumbleOutput(1, 0);
}
struct clRsCard : clSceneInterface {
    VHolder<FlowSceneList> list;
    VHolder<clIntCounter> fader;
    int state, selection;
    SetupName *name;
    PrintKartHolder kart;
    SetupReceipt *receipt;
    clRsCard();
    ~clRsCard();
    virtual void Destroy();
    virtual void Update();
    virtual void Draw();
    void Receipt();
    void Result();
    void Name();
    void Select();
    void Initial();
};
struct SetupReceipt { int phase; char pad[0x1C]; unsigned char accepted; char tail[15]; SetupReceipt(int); unsigned char Done() { return phase == 5 ? true : false; } };
struct clMnCardRenew : clMnTaskInterface { char pad[0x48]; clMnCardRenew(int, int); };
struct SetupChoiceView { char pad[0x20]; int result; int selection; };
extern "C" {
extern char CardSetupFlowSelect_data_806D0920[8], lbl_806D0900[8], lbl_806D08F8[8], lbl_806D0910[8], lbl_806D0908[8];
void *__dynamic_cast(void *, int, const void *, const void *, int);
void clMnTimeSprTask_SetTimer(void *, int);
void clMnHandleTask_Close(void *);
void clMnPedalSprTask_Close(void *);
void clMnTaskManager_Kill(FlowSceneList *, int);
void PlayStats_AccumulatePlayTime(int);
void *ItemDisplay_GetOrCreate();
void ItemDisplay_Start(void *, int);
void ItemDisplay_Hide(void *);
void NameEntry_Draw(SetupName *);
void NameEntry_Update(SetupName *);
void FlowPanel_Draw(PrintKart *);
void HSD_StateInvalidate(int);
void CardSession_AbortForService();
void CardSession_Start(int);
void CardSession_RequestEject();
void card_force_backup_now();
void PreloadResource(int);
}
extern "C" {
void FlowPanel_Close(PrintKart *);
void clFlowKart_SetupTextLayout(PrintKart *, int);
void FlowPanel_Update(PrintKart *, int);
unsigned char CardSession_IsFinished();
unsigned char CardSession_IsRwDone();
unsigned char CardSession_IsRwStarted();
int Sci2Card_GetPrintErrorCode();
int CardSession_GetRwError();
int CardSession_GetEjectError();
unsigned char card_is_ejected();
int card_rw_get_substate();
void DebugPrintf(const char *, ...);
/* read-only for the card flow views (only CardPrintConfig writes it, with its own
   non-const declaration); const lets GC/2.6 hoist its load over member stores. */
extern const int g_cardFadeFrames;
}
inline clRsCardT1::clRsCardT1() : clMnTaskInterface(3), list(new SceneListImpl), fader(new clIntCounter), kart(new PrintKart), phase(0) {
    PreloadResource(0x1ECD);
    PreloadResource(0x72F);
    PreloadResource(0x734);
    fader.p->Set(0, g_cardFadeFrames, (short)g_cardFadeFrames);
    kart.p->visible = 1;
    kart.p->active = 0;
    if (CardSession_IsRwDone() == 1) clFlowKart_SetupTextLayout((PrintKart *)kart.p, 2);
    else clFlowKart_SetupTextLayout((PrintKart *)kart.p, 5);
    CardSession_AbortForService();
    CardSession_Start(1);
    CardSession_RequestEject();
}



void clRsCard::Draw() {
    if (!this->done) {
        if (this->state == 4) NameEntry_Draw(this->name);
        this->list.p->Draw();
        FlowPanel_Draw(this->kart.p);
        HSD_StateInvalidate(-1);
    }
}

extern "C" {


void CardEntry_Draw(SetupReceipt *);
}
void clRsCard::Update() {
    if (!this->done) {
        InputState *input = GetInput();
        switch (this->state) {
        case 0: Initial(); break;
        case 2:
            this->fader.p->Step();
            if (this->fader.p->Done() || input->held == 1) {
                FlowPanel_Close(this->kart.p);
                this->state = 13;
            }
            break;
        case 3: Select(); break;
        case 4: Name(); break;
        case 5: Result(); break;
        case 6:
            if (!MnTaskManager_Find(this->list.p, 3)) this->state = 13;
            break;
        case 12: Receipt(); break;
        case 13: {
            clMnTaskInterface *task = MnTaskManager_Find(this->list.p, 6);
            if (task) clMnHandleTask_Close(__dynamic_cast(task, 0, lbl_806D0910, lbl_806D08F8, 0));
            task = MnTaskManager_Find(this->list.p, 5);
            if (task) clMnPedalSprTask_Close(__dynamic_cast(task, 0, lbl_806D0908, lbl_806D08F8, 0));
            clMnTaskManager_Kill(this->list.p, 4);
            this->state = 14;
            ItemDisplay_Hide(ItemDisplay_GetOrCreate());
            break;
        }
        case 14:
            if (this->list.p->entries.count <= 0 && this->kart.p->busy == 0) {
                this->done = 1;
                this->state = -1;
            }
            break;
        }
        this->list.p->Update();
        if (this->receipt) CardEntry_Draw(this->receipt);
        FlowPanel_Update(this->kart.p, 0);
    }
}


extern "C" {
void CardEntry_Update(SetupReceipt *);
void CardEntry_dtor(SetupReceipt *, int);
int Sci2Card_GetUnpackStatusCode();
unsigned char Sci2Card_GetReceiptTestFlag();
}
void clRsCard::Receipt() {
    if (!this->receipt) this->receipt = new SetupReceipt(1);
    CardEntry_Update(this->receipt);
    if (this->receipt->Done() == 1) {
        if (this->receipt->accepted == 1) {
            if (Sci2Card_GetUnpackStatusCode() == 5) {
                FlowSceneList *list = this->list.p;
                MnTaskManager_Add(list, new clMnCardRenew(1, 2), 40);
                if (Sci2Card_GetReceiptTestFlag()) {
                    this->fader.p->Set(0, g_cardFadeFrames, (short)g_cardFadeFrames);
                    this->state = 2;
                } else this->state = 5;
            } else {
                FlowSceneList *list = this->list.p;
                MnTaskManager_Add(list, (clMnTaskInterface *)new clRsCardT1, 0);
                this->state = 6;
            }
        } else this->state = 13;
        CardEntry_dtor(this->receipt, 1);
        this->receipt = 0;
    }
}


#pragma inline_max_size(1000)
#include "game/types/PlayerData.h"
extern "C" { extern PlayerData g_playerData, SetCourseParams_bss_805D275C; extern char CardSetupFlowResult_data_806D0928[8]; }
void clRsCard::Result() {
    clMnTaskInterface *task = MnTaskManager_Find(this->list.p, 2);
    if (task) {
        this->selection = ((SetupChoiceView *)__dynamic_cast(task, 0, CardSetupFlowResult_data_806D0928, lbl_806D08F8, 0))->selection;
        int result = ((SetupChoiceView *)__dynamic_cast(task, 0, CardSetupFlowResult_data_806D0928, lbl_806D08F8, 0))->result;
        task = MnTaskManager_Find(this->list.p, 4);
        if (task) clMnTimeSprTask_SetTimer(__dynamic_cast(task, 0, lbl_806D0900, lbl_806D08F8, 0), result);
    } else {
        task = MnTaskManager_Find(this->list.p, 6);
        if (task) clMnHandleTask_Close(__dynamic_cast(task, 0, lbl_806D0910, lbl_806D08F8, 0));
        clMnTaskManager_Kill(this->list.p, 4);
        task = MnTaskManager_Find(this->list.p, 5);
        if (task) clMnPedalSprTask_Close(__dynamic_cast(task, 0, lbl_806D0908, lbl_806D08F8, 0));
        if (this->selection == 0) {
            FlowSceneList *list = this->list.p;
            MnTaskManager_Add(list, (clMnTaskInterface *)new clRsCardT1, 0);
            this->state = 6;
        } else if ((int)g_playerData.cardState == 2) {
            this->state = 13;
        } else {
            PlayerData *player = &g_playerData;
            *player = SetCourseParams_bss_805D275C;
            FlowSceneList *list = this->list.p;
            MnTaskManager_Add(list, (clMnTaskInterface *)new clRsCardT1, 0);
            this->state = 6;
        }
    }
}

void clRsCard::Name() {
    NameEntry_Update(this->name);
    if (this->name->Done() == 1) {
        FlowSceneList *list = this->list.p;
        MnTaskManager_Add(list, (clMnTaskInterface *)new clRsCardT1, 0);
        this->state = 6;
        card_force_backup_now();
        ItemDisplay_Hide(ItemDisplay_GetOrCreate());
        CardSession_AbortForService();
    }
}

void clRsCard::Select() {
    clMnTaskInterface *task = MnTaskManager_Find(this->list.p, 1);
    if (task) {
        this->selection = ((SetupChoiceView *)__dynamic_cast(task, 0, CardSetupFlowSelect_data_806D0920, lbl_806D08F8, 0))->selection;
        int result = ((SetupChoiceView *)__dynamic_cast(task, 0, CardSetupFlowSelect_data_806D0920, lbl_806D08F8, 0))->result;
        task = MnTaskManager_Find(this->list.p, 4);
        if (task) clMnTimeSprTask_SetTimer(__dynamic_cast(task, 0, lbl_806D0900, lbl_806D08F8, 0), result);
    } else {
        task = MnTaskManager_Find(this->list.p, 6);
        if (task) clMnHandleTask_Close(__dynamic_cast(task, 0, lbl_806D0910, lbl_806D08F8, 0));
        clMnTaskManager_Kill(this->list.p, 4);
        task = MnTaskManager_Find(this->list.p, 5);
        if (task) clMnPedalSprTask_Close(__dynamic_cast(task, 0, lbl_806D0908, lbl_806D08F8, 0));
        clMnTaskManager_Kill(this->list.p, 1);
        PlayStats_AccumulatePlayTime(1);
        if (this->selection == 0) {
            this->state = 4;
            ItemDisplay_Start(ItemDisplay_GetOrCreate(), 0x1AD8);
        } else this->state = 13;
    }
}

extern "C" {
unsigned char Sci2Card_GetByteFlag1224();
unsigned char Sci2Card_GetReceiptTestFlag();
unsigned char ServiceValue_Get();
int Sci2Card_GetUnpackStatusCode();

extern int lbl_806D19B8;
clMnTaskInterface *clMnCardT01_Create(int);
}
void clRsCard::Initial() {
    if (!Sci2Card_GetByteFlag1224()) {
        if (ServiceValue_Get()) {
            this->state = 2;
            int duration = g_cardFadeFrames;
            this->fader.p->Set(0, duration, (short)duration);
            clFlowKart_SetupTextLayout(this->kart.p, 6);
        } else if (Sci2Card_GetReceiptTestFlag()) {
            this->state = 2;
            int duration = g_cardFadeFrames;
            this->fader.p->Set(0, duration, (short)duration);
            clFlowKart_SetupTextLayout(this->kart.p, 7);
        } else {
            lbl_806D19B8 = 5;
            FlowSceneList *list = this->list.p;
            MnTaskManager_Add(list, clMnCardT01_Create(1), 40);
            ItemDisplay_Start(ItemDisplay_GetOrCreate(), 0x1AD5);
            this->state = 3;
        }
    } else if ((int)g_playerData.cardState != 2) this->state = 12;
    else if (Sci2Card_GetUnpackStatusCode() == 5) {
        if (Sci2Card_GetReceiptTestFlag()) {
            FlowSceneList *list = this->list.p;
            MnTaskManager_Add(list, new clMnCardRenew(1, 2), 40);
            this->fader.p->Set(0, g_cardFadeFrames, (short)g_cardFadeFrames);
            this->state = 2;
        } else {
            FlowSceneList *list = this->list.p;
            MnTaskManager_Add(list, new clMnCardRenew(1, 2), 40);
            this->state = 5;
        }
    } else {
        FlowSceneList *list = this->list.p;
        MnTaskManager_Add(list, (clMnTaskInterface *)new clRsCardT1, 0);
        this->state = 6;
    }
}


void clRsCard::Destroy() { delete this; }
extern "C" clRsCard *clRsCard_Create() { return new clRsCard; }
clRsCard::~clRsCard() {
    if (GetInput()) SetInput(0);
    delete name;
    MnTaskManager_KillAll(list.p);
}
clRsCard::clRsCard() : list(new SceneListImpl), fader(new clIntCounter),
    state(0), selection(0), name(0), kart(new PrintKart), receipt(0) {
    if (GetInput()) SetInput(1);
    fader.p->Set(0, g_cardFadeFrames, (short)g_cardFadeFrames);
    name = new SetupName(!isJapanese());
    kart.p->visible = 1;
    kart.p->active = 0;
}

void clRsCardT1::Draw() {
    FlowPanel_Draw(this->kart.p);
}

extern "C" { extern const char lbl_803EFDE8[], lbl_803EFE0C[]; }

void clRsCardT1::Update() {
    InputState *input = GetInput();
    switch (this->phase) {
    case 0:
        if (!CardSession_IsRwStarted()) DebugPrintf(lbl_803EFDE8);
        else { DebugPrintf(lbl_803EFE0C); this->phase = 7; }
        break;
    case 7: CheckErrors(); break;
    case 8:
        if (card_rw_get_substate() == 5) {
            FlowPanel_Close(this->kart.p);
            this->fader.p->Set(0, g_cardFadeFrames, (short)g_cardFadeFrames);
            this->phase = 9;
        }
        break;
    case 9:
        this->fader.p->Step();
        if (this->fader.p->Done()) {
            FlowPanel_Close(this->kart.p);
            this->phase = 10;
        }
        break;
    case 10:
        if (this->kart.p->busy == 0) {
            if (g_playerData.playsLeft <= 0) {
                clFlowKart_SetupTextLayout(this->kart.p, 8);
                this->fader.p->Set(0, g_cardFadeFrames, (short)g_cardFadeFrames);
                this->phase = 11;
            } else { FlowPanel_Close(this->kart.p); this->phase = 14; }
        }
        break;
    case 11:
        this->fader.p->Step();
        if (this->fader.p->Done() || input->held == 1) {
            FlowPanel_Close(this->kart.p);
            this->phase = 14;
        }
        break;
    case 14:
        if (this->kart.p->busy == 0) { this->finishState = 1; this->phase = -1; }
        break;
    case -1: DrawError(); break;
    }
    FlowPanel_Update(this->kart.p, 0);
}
