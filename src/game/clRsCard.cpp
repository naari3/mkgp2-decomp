/* clRsCard (0x80249E0C..0x8024B77C): the card setup scene. It reads the
 * card, then runs the card menus (save, name entry, renew, print through
 * clRsCardT1) and shows the result or a notice. */
#include "game/ItemDisplay.h"
#include "game/FlowPanelMsg.h"
#include "game/Rumble.h"
#include "game/FlowScene.h"
#include "game/types/clSceneInterface.h"
#include "game/types/PrintErrorCaption.h"
#include "game/CardRwResult.h"

/* Name-entry keyboard pages, 60 two-byte Shift-JIS cells each: hiragana
 * and katakana, each with a dakuten (voiced) and a handakuten page that
 * hold only the cells that take the mark, then upper- and lower-case Latin
 * with symbols. CardPrintFlow.cpp's __sinit puts them in g_nameKeyPages. */
extern "C" const char g_nameKeysHiragana[0x78] = "あいうえおかきくけこさしすせそたちつてとなにぬねのはひふへほまみむめもやゆよ゛°らりるれろわをんっ　ぁぃぅぇぉゃゅょー";
extern "C" const char g_nameKeysHiraganaDakuten[0x78] = "　　　　　がぎぐげござじずぜぞだぢづでど　　　　　ばびぶべぼ　　　　　　　　　　　　　　　　　　　　　　　　　　　　　";
extern "C" const char g_nameKeysHiraganaHandakuten[0x78] = "　　　　　　　　　　　　　　　　　　　　　　　　　ぱぴぷぺぽ　　　　　　　　　　　　　　　　　　　　　　　　　　　　　";
extern "C" const char g_nameKeysKatakana[0x78] = "アイウエオカキクケコサシスセソタチツテトナニヌネノハヒフヘホマミムメモヤユヨ゛°ラリルレロワヲンッ　ァィゥェォャュョー";
extern "C" const char g_nameKeysKatakanaDakuten[0x78] = "　　　　　ガギグゲゴザジズゼゾダヂヅデド　　　　　バビブベボ　　　　　　　　　　　　　　　　　　　　　　　　　　　　　";
extern "C" const char g_nameKeysKatakanaHandakuten[0x78] = "　　　　　　　　　　　　　　　　　　　　　　　　　パピプペポ　　　　　　　　　　　　　　　　　　　　　　　　　　　　　";
extern "C" const char g_nameKeysUpper[0x78] = "ＡＢＣＤＥＦＧＨＩＪＫＬＭＮＯＰＱＲＳＴＵＶＷＸＹＺ！？＆＠１２３４５６７８９０（）＜＞＾＋ー×÷＝／＼＿．・；：＊◇";
extern "C" const char g_nameKeysLower[0x78] = "ａｂｃｄｅｆｇｈｉｊｋｌｍｎｏｐｑｒｓｔｕｖｗｘｙｚ！？＆＠１２３４５６７８９０（）＜＞＾＋ー×÷＝／＼＿．・；：＊◇";
/* The pages by address. CardPrintFlow.cpp copies these eight pointers at
 * start-up, so it saw declarations only; they are this file's .sdata2. */
extern const char *const g_nameKeysHiraganaPtr = g_nameKeysHiragana;
extern const char *const g_nameKeysHiraganaDakutenPtr = g_nameKeysHiraganaDakuten;
extern const char *const g_nameKeysHiraganaHandakutenPtr = g_nameKeysHiraganaHandakuten;
extern const char *const g_nameKeysKatakanaPtr = g_nameKeysKatakana;
extern const char *const g_nameKeysKatakanaDakutenPtr = g_nameKeysKatakanaDakuten;
extern const char *const g_nameKeysKatakanaHandakutenPtr = g_nameKeysKatakanaHandakuten;
extern const char *const g_nameKeysUpperPtr = g_nameKeysUpper;
extern const char *const g_nameKeysLowerPtr = g_nameKeysLower;

/* Hand-built RTTI for the menu tasks this flow dynamic_casts: names here,
 * {name, base list} pairs in .sdata, and base lists in .data as {type,
 * offset} pairs ending in a zero word. */
extern "C" const char g_rttiName_clMnTimeSprTask[] = "clMnTimeSprTask";
extern "C" const char g_rttiName_clYTaskInterface[] = "clYTaskInterface";
extern "C" const char g_rttiName_clMnTaskInterface[] = "clMnTaskInterface";
extern "C" const char g_rttiName_clMnPedalSprTask[] = "clMnPedalSprTask";
extern "C" const char g_rttiName_clMnHandleTask[] = "clMnHandleTask";
#include "game/clRsCard.h"
extern "C" const PrintErrorCaption g_printErrorCaptions[7] = {
    { CARDERRNO_SYSTEM, CARDERRTEX_SYSTEM },
    { CARDERRNO_LINK, CARDERRTEX_LINK },
    { CARDERRNO_WRITE, CARDERRTEX_WRITE },
    { CARDERRNO_NONE, 0 },
    { CARDERRNO_JAM, CARDERRTEX_JAM },
    { CARDERRNO_PRINTER, CARDERRTEX_PRINTER },
    { CARDERRNO_SYSTEM, CARDERRTEX_SYSTEM }
};
extern "C" const char g_rttiName_clMnCardT01[] = "clMnCardT01";
extern "C" const char g_rttiName_clMnCardT0Interface[] = "clMnCardT0Interface";
extern "C" const char g_rttiName_clMnCardRenew[] = "clMnCardRenew";
extern "C" const char g_rttiName_clSceneInterface[] = "clSceneInterface";
extern "C" const char g_rsCardWaitPrinterMsg[] = "clRsCardT1::run Wait card printer\n";
extern "C" const char g_rsCardPrinterOkMsg[] = "clRsCardT1::run Card printer is ok\n";
extern "C" const char g_rttiName_clRsCard[] = "clRsCard";

struct CardFlowTypeInfo { const char *name; const void *bases; };
extern "C" {
extern CardFlowTypeInfo __RTTI__16clYTaskInterface, __RTTI__17clMnTaskInterface, __RTTI__19clMnCardT0Interface;
/* Set by CardPrintFlow.cpp's __sinit as four modes of three pages (base,
 * dakuten, handakuten): hiragana, katakana, then upper- and lower-case Latin
 * repeated three times. The grouping is a guess from the values; no code
 * but that __sinit refers to it by address. */
const char *g_nameKeyPages[12] = { 0 };
const void *g_rttiBases_clMnTaskInterface[3] = { &__RTTI__16clYTaskInterface, 0, 0 };
const void *g_rttiBases_clMnTimeSprTask[5] = { &__RTTI__16clYTaskInterface, 0, &__RTTI__17clMnTaskInterface, 0, 0 };
const void *g_rttiBases_clMnPedalSprTask[5] = { &__RTTI__16clYTaskInterface, 0, &__RTTI__17clMnTaskInterface, 0, 0 };
const void *g_rttiBases_clMnHandleTask[5] = { &__RTTI__16clYTaskInterface, 0, &__RTTI__17clMnTaskInterface, 0, 0 };
const void *g_rttiBases_clMnCardT0Interface[5] = { &__RTTI__16clYTaskInterface, 0, &__RTTI__17clMnTaskInterface, 0, 0 };
const void *g_rttiBases_clMnCardT01[7] = { &__RTTI__16clYTaskInterface, 0, &__RTTI__17clMnTaskInterface, 0, &__RTTI__19clMnCardT0Interface, 0, 0 };
const void *g_rttiBases_clMnCardRenew[7] = { &__RTTI__16clYTaskInterface, 0, &__RTTI__17clMnTaskInterface, 0, &__RTTI__19clMnCardT0Interface, 0, 0 };
CardFlowTypeInfo __RTTI__16clYTaskInterface = { g_rttiName_clYTaskInterface, 0 };
CardFlowTypeInfo __RTTI__17clMnTaskInterface = { g_rttiName_clMnTaskInterface, g_rttiBases_clMnTaskInterface };
CardFlowTypeInfo __RTTI__15clMnTimeSprTask = { g_rttiName_clMnTimeSprTask, g_rttiBases_clMnTimeSprTask };
CardFlowTypeInfo __RTTI__16clMnPedalSprTask = { g_rttiName_clMnPedalSprTask, g_rttiBases_clMnPedalSprTask };
CardFlowTypeInfo __RTTI__14clMnHandleTask = { g_rttiName_clMnHandleTask, g_rttiBases_clMnHandleTask };
CardFlowTypeInfo __RTTI__19clMnCardT0Interface = { g_rttiName_clMnCardT0Interface, g_rttiBases_clMnCardT0Interface };
CardFlowTypeInfo __RTTI__11clMnCardT01 = { g_rttiName_clMnCardT01, g_rttiBases_clMnCardT01 };
CardFlowTypeInfo __RTTI__13clMnCardRenew = { g_rttiName_clMnCardRenew, g_rttiBases_clMnCardRenew };
}
struct SetupReceipt;

#include "game/types/clRsCardT1.h"

template <class T> struct PrintOwn {
    T *p;
    ~PrintOwn() throw() { delete p; }
};
#include "game/types/clTimerDisp.h"
extern "C" {
#include "game/clFlowItem.h"
}
static inline void SetInput(unsigned char enabled) {
    InputState *in = MenuInput_Get();
    in->enabled = enabled;
    in->held = 0;
    in->edge = 0;
}
/* The name entry screen (game/types/NameEntry.h). Its sprite owner is
 * PrintOwn<Sprite>: std::auto_ptr would give the inlined destructor one more
 * exception-spec region than the target (as in clCSSceneAccoladeTA). */
#include "game/types/clMenuNode.h"
typedef nsMenuUtil::clMenuNode FadeObj;
typedef PrintOwn<Sprite> OwnedSprite;
#include "game/types/NameEntry.h"
struct clRsCard : clSceneInterface {
    /* Steps of the card setup: read the card, then ask whether to save
     * (clMnCardT01), take a name, renew a card with no plays left
     * (clMnCardRenew) or print it (clRsCardT1); NOTICE shows a message
     * (service mode, receipt test) until it fades. */
    enum State {
        STATE_DONE = -1,
        STATE_INITIAL = 0,
        STATE_NOTICE = 2,
        STATE_SELECT = 3,
        STATE_NAME = 4,
        STATE_RENEW = 5,
        STATE_PRINT = 6,
        STATE_RECEIPT = 12,
        STATE_CLOSE = 13,
        STATE_CLOSING = 14
    };
    /* Ids of the tasks in list (Add / Find). */
    enum Task {
        TASK_SELECT = 1,
        TASK_RENEW = 2,
        TASK_PRINT = 3,
        TASK_TIMER = 4,
        TASK_PEDAL = 5,
        TASK_HANDLE = 6
    };
    std::auto_ptr<FlowSceneList> list;
    std::auto_ptr<clIntCounter> fader;
    int state, selection;
    NameEntry *name;
    std::auto_ptr<FlowPanel> message;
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
#include "game/clMnBackTask.h"
extern "C" {
/* the C++ runtime's dynamic_cast helper: no header on the game units' path declares it */
void *__dynamic_cast(void *, int, const void *, const void *, int);
#include "game/clMnPopup.h"
#include "game/PlayStats.h"
#include "game/FlowPanel.h"




/* sysdolphin state functions: no header in include/ declares them */
#include "sysdolphin/baselib/state.h"
#include "game/CardSession.h"
#include "game/SpriteHandle.h"
}
extern "C" {


#include "game/Sci2CardRW.h"
#include "game/Debug.h"
/* read-only for the card flow views (only CardPrintConfig writes it, with its own
   non-const declaration); const lets GC/2.6 hoist its load over member stores. */
extern const int g_cardFadeFrames;
}
inline clRsCardT1::clRsCardT1() : clMnTaskInterface(3), list(new clMnTaskManager), fader(new clIntCounter), message(new FlowPanel), phase(PHASE_WAIT_START) {
    PreloadResource(0x1ECD);
    PreloadResource(0x72F);
    PreloadResource(0x734);
    fader->Set(0, g_cardFadeFrames, (short)g_cardFadeFrames);
    message->showBg = 1;
    message->autoClose = 0;
    if (CardSession_IsRwDone() == 1) FlowPanel_SetLayout((FlowPanel *)message.get(), FLOWMSG_TAKE_CARD);
    else FlowPanel_SetLayout((FlowPanel *)message.get(), FLOWMSG_SAVING);
    CardSession_AbortForService();
    CardSession_Start(1);
    CardSession_RequestEject();
}



void clRsCard::Draw() {
    if (!this->done) {
        if (this->state == STATE_NAME) this->name->Draw();
        this->list->Draw();
        this->message->Draw();
        HSD_StateInvalidate(-1);
    }
}

extern "C" {
/* clFlowCard.h declares these on struct CardEntry; this file drives the
   entry through its SetupReceipt view, so it keeps its own declarations. */
void CardEntry_Draw(SetupReceipt *);
}
void clRsCard::Update() {
    if (!this->done) {
        InputState *input = MenuInput_Get();
        switch (this->state) {
        case STATE_INITIAL: Initial(); break;
        case STATE_NOTICE:
            this->fader->Step();
            if (this->fader->Done() || input->held == 1) {
                this->message->Close();
                this->state = STATE_CLOSE;
            }
            break;
        case STATE_SELECT: Select(); break;
        case STATE_NAME: Name(); break;
        case STATE_RENEW: Result(); break;
        case STATE_PRINT:
            if (!this->list->Find(TASK_PRINT)) this->state = STATE_CLOSE;
            break;
        case STATE_RECEIPT: Receipt(); break;
        case STATE_CLOSE: {
            clMnTaskInterface *task = this->list->Find(TASK_HANDLE);
            if (task) clMnHandleTask_Close((clMnHandleTask *)__dynamic_cast(task, 0, &__RTTI__14clMnHandleTask, &__RTTI__17clMnTaskInterface, 0));
            task = this->list->Find(TASK_PEDAL);
            if (task) clMnPedalSprTask_Close((clMnPedalSprTask *)__dynamic_cast(task, 0, &__RTTI__16clMnPedalSprTask, &__RTTI__17clMnTaskInterface, 0));
            clMnTaskManager_Kill(this->list.get(), TASK_TIMER);
            this->state = STATE_CLOSING;
            ItemDisplay_GetOrCreate()->Hide();
            break;
        }
        case STATE_CLOSING:
            if (this->list->Count() <= 0 && this->message->state == 0) {
                this->done = 1;
                this->state = STATE_DONE;
            }
            break;
        }
        this->list->Update();
        if (this->receipt) CardEntry_Draw(this->receipt);
        this->message->Update(0);
    }
}


extern "C" {
/* SetupReceipt views of clFlowCard.h's CardEntry functions (see above) */
void CardEntry_Update(SetupReceipt *);
void __dt__9CardEntryFv(SetupReceipt *, int);
}
void clRsCard::Receipt() {
    if (!this->receipt) this->receipt = new SetupReceipt(1);
    CardEntry_Update(this->receipt);
    if (this->receipt->Done() == 1) {
        if (this->receipt->accepted == 1) {
            if (Sci2Card_GetUnpackStatusCode() == CARDREAD_NO_PLAYS) {
                FlowSceneList *list = this->list.get();
                list->Add(new clMnCardRenew(1, TASK_RENEW), 40);
                if (Sci2Card_GetReceiptTestFlag()) {
                    this->fader->Set(0, g_cardFadeFrames, (short)g_cardFadeFrames);
                    this->state = STATE_NOTICE;
                } else this->state = STATE_RENEW;
            } else {
                FlowSceneList *list = this->list.get();
                list->Add((clMnTaskInterface *)new clRsCardT1, 0);
                this->state = STATE_PRINT;
            }
        } else this->state = STATE_CLOSE;
        __dt__9CardEntryFv(this->receipt, 1);
        this->receipt = 0;
    }
}


#include "game/types/PlayerData.h"
void clRsCard::Result() {
    clMnTaskInterface *task = this->list->Find(TASK_RENEW);
    if (task) {
        this->selection = ((clMnCardRenew *)__dynamic_cast(task, 0, &__RTTI__13clMnCardRenew, &__RTTI__17clMnTaskInterface, 0))->cursor;
        int result = ((clMnCardRenew *)__dynamic_cast(task, 0, &__RTTI__13clMnCardRenew, &__RTTI__17clMnTaskInterface, 0))->timer;
        task = this->list->Find(TASK_TIMER);
        if (task) clMnTimeSprTask_SetTimer((clMnTimeSprTask *)__dynamic_cast(task, 0, &__RTTI__15clMnTimeSprTask, &__RTTI__17clMnTaskInterface, 0), result);
    } else {
        task = this->list->Find(TASK_HANDLE);
        if (task) clMnHandleTask_Close((clMnHandleTask *)__dynamic_cast(task, 0, &__RTTI__14clMnHandleTask, &__RTTI__17clMnTaskInterface, 0));
        clMnTaskManager_Kill(this->list.get(), TASK_TIMER);
        task = this->list->Find(TASK_PEDAL);
        if (task) clMnPedalSprTask_Close((clMnPedalSprTask *)__dynamic_cast(task, 0, &__RTTI__16clMnPedalSprTask, &__RTTI__17clMnTaskInterface, 0));
        if (this->selection == 0) {
            FlowSceneList *list = this->list.get();
            list->Add((clMnTaskInterface *)new clRsCardT1, 0);
            this->state = STATE_PRINT;
        } else if ((int)g_playerData.cardState == CARDVER_CURRENT) {
            this->state = STATE_CLOSE;
        } else {
            PlayerData *player = &g_playerData;
            *player = g_playerDataBackup;
            FlowSceneList *list = this->list.get();
            list->Add((clMnTaskInterface *)new clRsCardT1, 0);
            this->state = STATE_PRINT;
        }
    }
}

void clRsCard::Name() {
    this->name->Update();
    if (this->name->IsDone() == 1) {
        FlowSceneList *list = this->list.get();
        list->Add((clMnTaskInterface *)new clRsCardT1, 0);
        this->state = STATE_PRINT;
        card_force_backup_now();
        ItemDisplay_GetOrCreate()->Hide();
        CardSession_AbortForService();
    }
}

void clRsCard::Select() {
    clMnTaskInterface *task = this->list->Find(TASK_SELECT);
    if (task) {
        this->selection = ((clMnCardT0Interface *)__dynamic_cast(task, 0, &__RTTI__11clMnCardT01, &__RTTI__17clMnTaskInterface, 0))->cursor;
        int result = ((clMnCardT0Interface *)__dynamic_cast(task, 0, &__RTTI__11clMnCardT01, &__RTTI__17clMnTaskInterface, 0))->timer;
        task = this->list->Find(TASK_TIMER);
        if (task) clMnTimeSprTask_SetTimer((clMnTimeSprTask *)__dynamic_cast(task, 0, &__RTTI__15clMnTimeSprTask, &__RTTI__17clMnTaskInterface, 0), result);
    } else {
        task = this->list->Find(TASK_HANDLE);
        if (task) clMnHandleTask_Close((clMnHandleTask *)__dynamic_cast(task, 0, &__RTTI__14clMnHandleTask, &__RTTI__17clMnTaskInterface, 0));
        clMnTaskManager_Kill(this->list.get(), TASK_TIMER);
        task = this->list->Find(TASK_PEDAL);
        if (task) clMnPedalSprTask_Close((clMnPedalSprTask *)__dynamic_cast(task, 0, &__RTTI__16clMnPedalSprTask, &__RTTI__17clMnTaskInterface, 0));
        clMnTaskManager_Kill(this->list.get(), TASK_SELECT);
        PlayStats_AccumulatePlayTime(1);
        if (this->selection == 0) {
            this->state = STATE_NAME;
            ItemDisplay_GetOrCreate()->Start(0x1AD8);
        } else this->state = STATE_CLOSE;
    }
}

extern "C" {

extern int g_cardMenuStep;
#include "game/clMnCardT01.h"
}
void clRsCard::Initial() {
    if (!Sci2Card_IsCardInReader()) {
        if (CardRwOff_Get()) {
            this->state = STATE_NOTICE;
            int duration = g_cardFadeFrames;
            this->fader->Set(0, duration, (short)duration);
            FlowPanel_SetLayout(this->message.get(), FLOWMSG_CARDS_UNAVAILABLE);
        } else if (Sci2Card_GetReceiptTestFlag()) {
            this->state = STATE_NOTICE;
            int duration = g_cardFadeFrames;
            this->fader->Set(0, duration, (short)duration);
            FlowPanel_SetLayout(this->message.get(), FLOWMSG_NO_NEW_CARDS);
        } else {
            g_cardMenuStep = 5;
            FlowSceneList *list = this->list.get();
            list->Add((clMnTaskInterface *)clMnCardT01_Create(TASK_SELECT), 40);
            ItemDisplay_GetOrCreate()->Start(0x1AD5);
            this->state = STATE_SELECT;
        }
    } else if ((int)g_playerData.cardState != CARDVER_CURRENT) this->state = STATE_RECEIPT;
    else if (Sci2Card_GetUnpackStatusCode() == CARDREAD_NO_PLAYS) {
        if (Sci2Card_GetReceiptTestFlag()) {
            FlowSceneList *list = this->list.get();
            list->Add(new clMnCardRenew(1, TASK_RENEW), 40);
            this->fader->Set(0, g_cardFadeFrames, (short)g_cardFadeFrames);
            this->state = STATE_NOTICE;
        } else {
            FlowSceneList *list = this->list.get();
            list->Add(new clMnCardRenew(1, TASK_RENEW), 40);
            this->state = STATE_RENEW;
        }
    } else {
        FlowSceneList *list = this->list.get();
        list->Add((clMnTaskInterface *)new clRsCardT1, 0);
        this->state = STATE_PRINT;
    }
}


static inline int IsAsciiKeyboard() {
    return isEnglishVersion() == 0 ? 1 : 0;
}

void clRsCard::Destroy() { delete this; }
extern "C" clRsCard *clRsCard_Create() { return new clRsCard; }
clRsCard::~clRsCard() {
    if (MenuInput_Get()) SetInput(0);
    delete name;
    list->KillAll();
}
clRsCard::clRsCard() : list(new clMnTaskManager), fader(new clIntCounter),
    state(STATE_INITIAL), selection(0), name(0), message(new FlowPanel), receipt(0) {
    if (MenuInput_Get()) SetInput(1);
    fader->Set(0, g_cardFadeFrames, (short)g_cardFadeFrames);
    name = new NameEntry(IsAsciiKeyboard());
    message->showBg = 1;
    message->autoClose = 0;
}

void clRsCardT1::Draw() {
    this->message->Draw();
}

void clRsCardT1::Update() {
    InputState *input = MenuInput_Get();
    switch (this->phase) {
    case PHASE_WAIT_START:
        if (!CardSession_IsRwStarted()) DebugPrintf(g_rsCardWaitPrinterMsg);
        else { DebugPrintf(g_rsCardPrinterOkMsg); this->phase = PHASE_PRINT; }
        break;
    case PHASE_PRINT: CheckErrors(); break;
    case PHASE_WAIT_EJECT:
        if (card_rw_get_substate() == CARDCMD_DONE) {
            this->message->Close();
            this->fader->Set(0, g_cardFadeFrames, (short)g_cardFadeFrames);
            this->phase = PHASE_FADE_OUT;
        }
        break;
    case PHASE_FADE_OUT:
        this->fader->Step();
        if (this->fader->Done()) {
            this->message->Close();
            this->phase = PHASE_CHECK_PLAYS;
        }
        break;
    case PHASE_CHECK_PLAYS:
        if (this->message->state == 0) {
            if (g_playerData.playsLeft <= 0) {
                FlowPanel_SetLayout(this->message.get(), FLOWMSG_RENEW_DUE);
                this->fader->Set(0, g_cardFadeFrames, (short)g_cardFadeFrames);
                this->phase = PHASE_NO_PLAYS;
            } else { this->message->Close(); this->phase = PHASE_CLOSE; }
        }
        break;
    case PHASE_NO_PLAYS:
        this->fader->Step();
        if (this->fader->Done() || input->held == 1) {
            this->message->Close();
            this->phase = PHASE_CLOSE;
        }
        break;
    case PHASE_CLOSE:
        if (this->message->state == 0) { this->finishState = 1; this->phase = PHASE_ERROR; }
        break;
    case PHASE_ERROR: DrawError(); break;
    }
    this->message->Update(0);
}
