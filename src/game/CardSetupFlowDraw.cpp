#include "game/FlowScene.h"
#include "game/types/clSceneInterface.h"
#include "game/types/PrintErrorCaption.h"

/* Name-entry keyboard rows (hiragana, katakana, then upper- and lower-case
 * Latin with symbols), 60 two-byte Shift-JIS cells each. */
extern "C" const char lbl_803EF950[0x78] = "\202\240\202\242\202\244\202\246\202\250\202\251\202\253\202\255\202\257\202\261\202\263\202\265\202\267\202\271\202\273\202\275\202\277\202\302\202\304\202\306\202\310\202\311\202\312\202\313\202\314\202\315\202\320\202\323\202\326\202\331\202\334\202\335\202\336\202\337\202\340\202\342\202\344\202\346\201J\201\213\202\347\202\350\202\351\202\352\202\353\202\355\202\360\202\361\202\301\201@\202\237\202\241\202\243\202\245\202\247\202\341\202\343\202\345\201[";
extern "C" const char lbl_803EF9C8[0x78] = "\201@\201@\201@\201@\201@\202\252\202\254\202\256\202\260\202\262\202\264\202\266\202\270\202\272\202\274\202\276\202\300\202\303\202\305\202\307\201@\201@\201@\201@\201@\202\316\202\321\202\324\202\327\202\332\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@";
extern "C" const char lbl_803EFA40[0x78] = "\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\202\317\202\322\202\325\202\330\202\333\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@";
extern "C" const char lbl_803EFAB8[0x78] = "\203A\203C\203E\203G\203I\203J\203L\203N\203P\203R\203T\203V\203X\203Z\203\\\203^\203`\203c\203e\203g\203i\203j\203k\203l\203m\203n\203q\203t\203w\203z\203}\203~\203\200\203\201\203\202\203\204\203\206\203\210\201J\201\213\203\211\203\212\203\213\203\214\203\215\203\217\203\222\203\223\203b\201@\203@\203B\203D\203F\203H\203\203\203\205\203\207\201[";
extern "C" const char lbl_803EFB30[0x78] = "\201@\201@\201@\201@\201@\203K\203M\203O\203Q\203S\203U\203W\203Y\203[\203]\203_\203a\203d\203f\203h\201@\201@\201@\201@\201@\203o\203r\203u\203x\203{\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@";
extern "C" const char lbl_803EFBA8[0x78] = "\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\203p\203s\203v\203y\203|\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@";
extern "C" const char lbl_803EFC20[0x78] = "\202`\202a\202b\202c\202d\202e\202f\202g\202h\202i\202j\202k\202l\202m\202n\202o\202p\202q\202r\202s\202t\202u\202v\202w\202x\202y\201I\201H\201\225\201\227\202P\202Q\202R\202S\202T\202U\202V\202W\202X\202O\201i\201j\201\203\201\204\201O\201{\201[\201~\201\200\201\201\201^\201_\201Q\201D\201E\201G\201F\201\226\201\236";
extern "C" const char lbl_803EFC98[0x78] = "\202\201\202\202\202\203\202\204\202\205\202\206\202\207\202\210\202\211\202\212\202\213\202\214\202\215\202\216\202\217\202\220\202\221\202\222\202\223\202\224\202\225\202\226\202\227\202\230\202\231\202\232\201I\201H\201\225\201\227\202P\202Q\202R\202S\202T\202U\202V\202W\202X\202O\201i\201j\201\203\201\204\201O\201{\201[\201~\201\200\201\201\201^\201_\201Q\201D\201E\201G\201F\201\226\201\236";

/* Hand-built RTTI for the menu tasks this flow dynamic_casts: names here,
 * {name, base list} pairs in .sdata, and base lists in .data as {type,
 * offset} pairs ending in a zero word. */
extern "C" const char lbl_803EFD10[] = "clMnTimeSprTask";
extern "C" const char lbl_803EFD20[] = "clYTaskInterface";
extern "C" const char lbl_803EFD34[] = "clMnTaskInterface";
extern "C" const char lbl_803EFD48[] = "clMnPedalSprTask";
extern "C" const char lbl_803EFD5C[] = "clMnHandleTask";
extern "C" const PrintErrorCaption g_printErrorCaptions[7] = {
    { 55, 156 },
    { 51, 155 },
    { 52, 157 },
    { 0, 0 },
    { 53, 154 },
    { 54, 158 },
    { 55, 156 }
};
extern "C" const char lbl_803EFDA4[] = "clMnCardT01";
extern "C" const char lbl_803EFDB0[] = "clMnCardT0Interface";
extern "C" const char lbl_803EFDC4[] = "clMnCardRenew";
extern "C" const char g_rttiName_clSceneInterface[] = "clSceneInterface";
extern "C" const char lbl_803EFDE8[] = "clRsCardT1::run Wait card printer\n";
extern "C" const char lbl_803EFE0C[] = "clRsCardT1::run Card printer is ok\n";
extern "C" const char g_rttiName_clRsCard[] = "clRsCard";

struct CardFlowTypeInfo { const char *name; const void *bases; };
extern "C" {
extern CardFlowTypeInfo lbl_806D08F0, lbl_806D08F8, lbl_806D0918;
const char *CardPrintConfig_data_804EED20[12] = { 0 };
const void *lbl_804EED50[3] = { &lbl_806D08F0, 0, 0 };
const void *lbl_804EED5C[5] = { &lbl_806D08F0, 0, &lbl_806D08F8, 0, 0 };
const void *lbl_804EED70[5] = { &lbl_806D08F0, 0, &lbl_806D08F8, 0, 0 };
const void *lbl_804EED84[5] = { &lbl_806D08F0, 0, &lbl_806D08F8, 0, 0 };
const void *lbl_804EED98[5] = { &lbl_806D08F0, 0, &lbl_806D08F8, 0, 0 };
const void *sdata_806D0728_data_804EEDAC[7] = { &lbl_806D08F0, 0, &lbl_806D08F8, 0, &lbl_806D0918, 0, 0 };
const void *sdata_806D0728_data_804EEDC8[7] = { &lbl_806D08F0, 0, &lbl_806D08F8, 0, &lbl_806D0918, 0, 0 };
CardFlowTypeInfo lbl_806D08F0 = { lbl_803EFD20, 0 };
CardFlowTypeInfo lbl_806D08F8 = { lbl_803EFD34, lbl_804EED50 };
CardFlowTypeInfo lbl_806D0900 = { lbl_803EFD10, lbl_804EED5C };
CardFlowTypeInfo lbl_806D0908 = { lbl_803EFD48, lbl_804EED70 };
CardFlowTypeInfo lbl_806D0910 = { lbl_803EFD5C, lbl_804EED84 };
CardFlowTypeInfo lbl_806D0918 = { lbl_803EFDB0, lbl_804EED98 };
CardFlowTypeInfo CardSetupFlowSelect_data_806D0920 = { lbl_803EFDA4, sdata_806D0728_data_804EEDAC };
CardFlowTypeInfo CardSetupFlowResult_data_806D0928 = { lbl_803EFDC4, sdata_806D0728_data_804EEDC8 };
}
struct SetupReceipt;

#include "game/types/clRsCardT1.h"
extern "C" void FlowPanel_Destroy(FlowPanel *, short);
struct PrintKartHolder {
    FlowPanel *p;
    PrintKartHolder(FlowPanel *q) : p(q) {}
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
#include "game/types/clTimerDisp.h"
extern "C" {
extern clTimerDisp *g_flowCardFader;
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
#include "game/types/clMnCardRenew.h"
struct SetupChoiceView { char pad[0x20]; int result; int selection; };
extern "C" {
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
void FlowPanel_Draw(FlowPanel *);
void HSD_StateInvalidate(int);
void CardSession_AbortForService();
void CardSession_Start(int);
void CardSession_RequestEject();
void card_force_backup_now();
void PreloadResource(int);
}
extern "C" {
void FlowPanel_Close(FlowPanel *);
void clFlowKart_SetupTextLayout(FlowPanel *, int);
void FlowPanel_Update(FlowPanel *, int);
unsigned char CardSession_IsRwDone();
unsigned char CardSession_IsRwStarted();
int card_rw_get_substate();
void DebugPrintf(const char *, ...);
/* read-only for the card flow views (only CardPrintConfig writes it, with its own
   non-const declaration); const lets GC/2.6 hoist its load over member stores. */
extern const int g_cardFadeFrames;
}
inline clRsCardT1::clRsCardT1() : clMnTaskInterface(3), list(new clMnTaskManager), fader(new clIntCounter), kart(new FlowPanel), phase(0) {
    PreloadResource(0x1ECD);
    PreloadResource(0x72F);
    PreloadResource(0x734);
    fader.p->Set(0, g_cardFadeFrames, (short)g_cardFadeFrames);
    kart.p->showBg = 1;
    kart.p->autoClose = 0;
    if (CardSession_IsRwDone() == 1) clFlowKart_SetupTextLayout((FlowPanel *)kart.p, 2);
    else clFlowKart_SetupTextLayout((FlowPanel *)kart.p, 5);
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
            if (task) clMnHandleTask_Close(__dynamic_cast(task, 0, &lbl_806D0910, &lbl_806D08F8, 0));
            task = MnTaskManager_Find(this->list.p, 5);
            if (task) clMnPedalSprTask_Close(__dynamic_cast(task, 0, &lbl_806D0908, &lbl_806D08F8, 0));
            clMnTaskManager_Kill(this->list.p, 4);
            this->state = 14;
            ItemDisplay_Hide(ItemDisplay_GetOrCreate());
            break;
        }
        case 14:
            if (this->list.p->entries.count <= 0 && this->kart.p->state == 0) {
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


#include "game/types/PlayerData.h"
extern "C" { extern PlayerData g_playerData, g_playerDataBackup; }
void clRsCard::Result() {
    clMnTaskInterface *task = MnTaskManager_Find(this->list.p, 2);
    if (task) {
        this->selection = ((SetupChoiceView *)__dynamic_cast(task, 0, &CardSetupFlowResult_data_806D0928, &lbl_806D08F8, 0))->selection;
        int result = ((SetupChoiceView *)__dynamic_cast(task, 0, &CardSetupFlowResult_data_806D0928, &lbl_806D08F8, 0))->result;
        task = MnTaskManager_Find(this->list.p, 4);
        if (task) clMnTimeSprTask_SetTimer(__dynamic_cast(task, 0, &lbl_806D0900, &lbl_806D08F8, 0), result);
    } else {
        task = MnTaskManager_Find(this->list.p, 6);
        if (task) clMnHandleTask_Close(__dynamic_cast(task, 0, &lbl_806D0910, &lbl_806D08F8, 0));
        clMnTaskManager_Kill(this->list.p, 4);
        task = MnTaskManager_Find(this->list.p, 5);
        if (task) clMnPedalSprTask_Close(__dynamic_cast(task, 0, &lbl_806D0908, &lbl_806D08F8, 0));
        if (this->selection == 0) {
            FlowSceneList *list = this->list.p;
            MnTaskManager_Add(list, (clMnTaskInterface *)new clRsCardT1, 0);
            this->state = 6;
        } else if ((int)g_playerData.cardState == 2) {
            this->state = 13;
        } else {
            PlayerData *player = &g_playerData;
            *player = g_playerDataBackup;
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
        this->selection = ((SetupChoiceView *)__dynamic_cast(task, 0, &CardSetupFlowSelect_data_806D0920, &lbl_806D08F8, 0))->selection;
        int result = ((SetupChoiceView *)__dynamic_cast(task, 0, &CardSetupFlowSelect_data_806D0920, &lbl_806D08F8, 0))->result;
        task = MnTaskManager_Find(this->list.p, 4);
        if (task) clMnTimeSprTask_SetTimer(__dynamic_cast(task, 0, &lbl_806D0900, &lbl_806D08F8, 0), result);
    } else {
        task = MnTaskManager_Find(this->list.p, 6);
        if (task) clMnHandleTask_Close(__dynamic_cast(task, 0, &lbl_806D0910, &lbl_806D08F8, 0));
        clMnTaskManager_Kill(this->list.p, 4);
        task = MnTaskManager_Find(this->list.p, 5);
        if (task) clMnPedalSprTask_Close(__dynamic_cast(task, 0, &lbl_806D0908, &lbl_806D08F8, 0));
        clMnTaskManager_Kill(this->list.p, 1);
        PlayStats_AccumulatePlayTime(1);
        if (this->selection == 0) {
            this->state = 4;
            ItemDisplay_Start(ItemDisplay_GetOrCreate(), 0x1AD8);
        } else this->state = 13;
    }
}

extern "C" {
unsigned char Sci2Card_IsCardInReader();
unsigned char ServiceValue_Get();

extern int lbl_806D19B8;
clMnTaskInterface *clMnCardT01_Create(int);
}
void clRsCard::Initial() {
    if (!Sci2Card_IsCardInReader()) {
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
clRsCard::clRsCard() : list(new clMnTaskManager), fader(new clIntCounter),
    state(0), selection(0), name(0), kart(new FlowPanel), receipt(0) {
    if (GetInput()) SetInput(1);
    fader.p->Set(0, g_cardFadeFrames, (short)g_cardFadeFrames);
    name = new SetupName(!isJapanese());
    kart.p->showBg = 1;
    kart.p->autoClose = 0;
}

void clRsCardT1::Draw() {
    FlowPanel_Draw(this->kart.p);
}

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
        if (this->kart.p->state == 0) {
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
        if (this->kart.p->state == 0) { this->finishState = 1; this->phase = -1; }
        break;
    case -1: DrawError(); break;
    }
    FlowPanel_Update(this->kart.p, 0);
}
