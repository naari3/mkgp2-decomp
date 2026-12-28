/*
 * clRsCard and clRsCardT1 (0x80249E0C..0x8024BE64): the card setup scene. It
 * reads the card, then runs the card menus (save, name entry, renew, print
 * through clRsCardT1) and shows the result or a notice. clRsCardT1 is the
 * card print screen. Built with -inline deferred: the functions are written
 * highest address first.
 *
 * FAKEMATCH: clDroppedScene at the end of the file (see there).
 */
#include "game/ItemDisplay.h"
#include "game/GameIds.h"
#include "game/FlowPanelMsg.h"
#include "game/Rumble.h"
#include "game/FlowScene.h"
#include "game/types/clSceneInterface.h"
#include "game/types/PrintErrorCaption.h"
#include "game/CardRwResult.h"

/* Name-entry keyboard pages, 60 two-byte Shift-JIS cells each: hiragana
 * and katakana, each with a dakuten (voiced) and a handakuten page that
 * hold only the cells that take the mark, then upper- and lower-case Latin
 * with symbols. */
extern "C" const char g_nameKeysHiragana[0x78] = "あいうえおかきくけこさしすせそたちつてとなにぬねのはひふへほまみむめもやゆよ゛°らりるれろわをんっ　ぁぃぅぇぉゃゅょー";
extern "C" const char g_nameKeysHiraganaDakuten[0x78] = "　　　　　がぎぐげござじずぜぞだぢづでど　　　　　ばびぶべぼ　　　　　　　　　　　　　　　　　　　　　　　　　　　　　";
extern "C" const char g_nameKeysHiraganaHandakuten[0x78] = "　　　　　　　　　　　　　　　　　　　　　　　　　ぱぴぷぺぽ　　　　　　　　　　　　　　　　　　　　　　　　　　　　　";
extern "C" const char g_nameKeysKatakana[0x78] = "アイウエオカキクケコサシスセソタチツテトナニヌネノハヒフヘホマミムメモヤユヨ゛°ラリルレロワヲンッ　ァィゥェォャュョー";
extern "C" const char g_nameKeysKatakanaDakuten[0x78] = "　　　　　ガギグゲゴザジズゼゾダヂヅデド　　　　　バビブベボ　　　　　　　　　　　　　　　　　　　　　　　　　　　　　";
extern "C" const char g_nameKeysKatakanaHandakuten[0x78] = "　　　　　　　　　　　　　　　　　　　　　　　　　パピプペポ　　　　　　　　　　　　　　　　　　　　　　　　　　　　　";
extern "C" const char g_nameKeysUpper[0x78] = "ＡＢＣＤＥＦＧＨＩＪＫＬＭＮＯＰＱＲＳＴＵＶＷＸＹＺ！？＆＠１２３４５６７８９０（）＜＞＾＋ー×÷＝／＼＿．・；：＊◇";
extern "C" const char g_nameKeysLower[0x78] = "ａｂｃｄｅｆｇｈｉｊｋｌｍｎｏｐｑｒｓｔｕｖｗｘｙｚ！？＆＠１２３４５６７８９０（）＜＞＾＋ー×÷＝／＼＿．・；：＊◇";
/* The pages by address. */
extern const char *const g_nameKeysHiraganaPtr = g_nameKeysHiragana;
extern const char *const g_nameKeysHiraganaDakutenPtr = g_nameKeysHiraganaDakuten;
extern const char *const g_nameKeysHiraganaHandakutenPtr = g_nameKeysHiraganaHandakuten;
extern const char *const g_nameKeysKatakanaPtr = g_nameKeysKatakana;
extern const char *const g_nameKeysKatakanaDakutenPtr = g_nameKeysKatakanaDakuten;
extern const char *const g_nameKeysKatakanaHandakutenPtr = g_nameKeysKatakanaHandakuten;
extern const char *const g_nameKeysUpperPtr = g_nameKeysUpper;
extern const char *const g_nameKeysLowerPtr = g_nameKeysLower;
/* The pages of the name entry keyboard, three per mode (base, dakuten,
 * handakuten): hiragana, katakana, upper- and lower-case Latin. Filled by
 * the static initialiser, like the four Latin page pointers in front of
 * them, which nothing reads (their names are guesses). */
extern "C" {
const char *g_nameKeyLatinPageA = g_nameKeysUpperPtr;
const char *g_nameKeyLatinPageB = g_nameKeysUpperPtr;
const char *g_nameKeyLatinPageC = g_nameKeysLowerPtr;
const char *g_nameKeyLatinPageD = g_nameKeysLowerPtr;
const char *g_nameKeyPages[4][3] = {
    { g_nameKeysHiraganaPtr, g_nameKeysHiraganaDakutenPtr, g_nameKeysHiraganaHandakutenPtr },
    { g_nameKeysKatakanaPtr, g_nameKeysKatakanaDakutenPtr, g_nameKeysKatakanaHandakutenPtr },
    { g_nameKeysUpperPtr, g_nameKeysUpperPtr, g_nameKeysUpperPtr },
    { g_nameKeysLowerPtr, g_nameKeysLowerPtr, g_nameKeysLowerPtr }
};
#include "game/clMnSetting.h"
extern const int g_cardFadeFrames = g_mnFadeFrames;
}

#include "game/types/CardEntry.h"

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
    clMenuInput *in = teSingleton<clMenuInput>::GetInstance();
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
    std::auto_ptr<clMnTaskManager> list;
    std::auto_ptr<clIntCounter> fader;
    int state, selection;
    NameEntry *name;
    std::auto_ptr<FlowPanel> message;
    CardEntry *entry;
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
#include "game/types/clMnCardRenew.h"
#include "game/clMnBackTask.h"
extern "C" {
#include "game/clMnPopup.h"
#include "game/PlayStats.h"
#include "game/types/FlowPanel.h"

#include "sysdolphin/baselib/state.h"
#include "game/CardSession.h"
#include "game/SpriteHandle.h"
}
extern "C" {

#include "game/Sci2CardRW.h"
#include "game/Debug.h"
}
inline clRsCardT1::clRsCardT1() :
    clMnTaskInterface(3), list(new clMnTaskManager), fader(new clIntCounter), message(new FlowPanel),
    phase(PHASE_WAIT_START) {
    PreloadResource(RES_BLANK);
    PreloadResource(0x72F);
    PreloadResource(RES_SEL_CARD_MARIO);
    fader->Set(0, g_cardFadeFrames, (short)g_cardFadeFrames);
    message->showBg = 1;
    message->autoClose = 0;
    if (CardSession_IsRwDone() == 1) {
        message.get()->SetLayout(FLOWMSG_TAKE_CARD);
    } else {
        message.get()->SetLayout(FLOWMSG_SAVING);
    }
    CardSession_AbortForService();
    CardSession_Start(1);
    CardSession_RequestEject();
}

#include "game/types/PlayerData.h"
extern "C" {

extern int g_cardMenuStep;
#include "game/clMnCardT01.h"
}
static inline int IsAsciiKeyboard() {
    return isEnglishVersion() == 0 ? 1 : 0;
}

#include "game/TextRenderer_Draw.h"
#include "game/GetLangText.h"
#include "game/types/clMnTimeSprTask.h"
#include "game/types/clMnPedalTasks.h"
#include "game/types/clMnCardT01.h"
static inline void SetTaskTimer(clMnTaskInterface *task, int timer) {
    dynamic_cast<clMnTimeSprTask *>(task)->SetTimer(timer);
}
static inline void ClosePedalTask(clMnTaskInterface *task) {
    dynamic_cast<clMnPedalSprTask *>(task)->Close();
}
static inline void CloseHandleTask(clMnTaskInterface *task) {
    dynamic_cast<clMnHandleTask *>(task)->Close();
}
#include "game/clRsCard.h"
/* The error screen's code and text, by CardRwResult - CARDRW_ERR_EJECT_JAM. */
extern "C" const PrintErrorCaption g_printErrorCaptions[7] = {
    { CARDERRNO_SYSTEM, CARDERRTEX_SYSTEM },
    { CARDERRNO_LINK, CARDERRTEX_LINK },
    { CARDERRNO_WRITE, CARDERRTEX_WRITE },
    { CARDERRNO_NONE, 0 },
    { CARDERRNO_JAM, CARDERRTEX_JAM },
    { CARDERRNO_PRINTER, CARDERRTEX_PRINTER },
    { CARDERRNO_SYSTEM, CARDERRTEX_SYSTEM }
};

clRsCardT1::~clRsCardT1() {
    list->KillAll();
}

inline void clRsCardT1::SetError(int error) {
    switch (error) {
    case CARDRW_ERR_WRITE:
        this->error = CARDRW_ERR_WRITE;
        this->phase = clRsCardT1::PHASE_ERROR;
        break;
    case CARDRW_ERR_JAM:
        this->error = CARDRW_ERR_JAM;
        this->phase = clRsCardT1::PHASE_ERROR;
        break;
    case CARDRW_ERR_PRINTER:
        this->error = CARDRW_ERR_PRINTER;
        this->phase = clRsCardT1::PHASE_ERROR;
        break;
    case CARDRW_ERR_EJECT_JAM:
    case CARDRW_ERR_SYSTEM:
    case CARDRW_ERR_UNKNOWN:
        this->error = CARDRW_ERR_SYSTEM;
        this->phase = clRsCardT1::PHASE_ERROR;
        break;
    case CARDRW_ERR_LINK:
        this->error = CARDRW_ERR_LINK;
        this->phase = clRsCardT1::PHASE_ERROR;
        break;
    }
}
void clRsCardT1::CheckErrors() {
    if (CardSession_IsFinished() == 1) {
        if (phase != PHASE_ERROR) {
            SetError(Sci2Card_GetPrintErrorCode());
        }
        if (phase != PHASE_ERROR) {
            SetError(CardSession_GetRwError());
        }
        if (phase != PHASE_ERROR) {
            SetError(CardSession_GetEjectError());
        }
        if (phase != PHASE_ERROR && card_is_ejected()) {
            phase = PHASE_WAIT_EJECT;
        }
    } else if (CardSession_IsRwDone() == 1) {
        SetError(CardSession_GetRwError());
    }
    switch (card_rw_get_substate()) {
    case CARDCMD_WRITE:
    case CARDCMD_PRINT:
        if (message->layout != FLOWMSG_SAVING) {
            message->Close();
            message.get()->SetLayout(FLOWMSG_SAVING);
        }
        break;
    case CARDCMD_EJECT_START:
    case CARDCMD_EJECT:
        if (message->layout != FLOWMSG_TAKE_CARD) {
            message->Close();
            message.get()->SetLayout(FLOWMSG_TAKE_CARD);
        }
        break;
    }
}

void clRsCardT1::DrawError() {
    int error = this->error - CARDRW_ERR_EJECT_JAM;
    if (error < 0) {
        error = 0;
    }
    if (error > CARDRW_ERR_SYSTEM - CARDRW_ERR_EJECT_JAM) {
        error = 0;
    }
    ResCtrl ctrl;
    ctrl.mode = RESCTRL_TEV_COLOR;
    ctrl.SetSize(640.0f, 480.0f);
    ctrl.Show(320.0f, 240.0f, 1.0f);
    ctrl.SetColor(255);
    ctrl.DrawOnce(6);
    TextManager text;
    text.SetAlign(1);
    text.font = 1;
    text.advance = -2.0f;
    text.color = ~0U;
    text.SetPos(320.0f, 240.0f);
    text.SetTexture(GetLangText(LANG_CALL_ATTENDANT, -1));
    text.ApplyAlign();
    TextRenderer_Draw(TextRenderer_GetInstance(), &text, 7);
    text.SetPos(320.0f, 270.0f);
    text.SetTexture(GetLangText(g_printErrorCaptions[error].texture, -1));
    text.ApplyAlign();
    TextRenderer_Draw(TextRenderer_GetInstance(), &text, 7);
    text.SetPos(320.0f, 300.0f);
    text.SetTexture("E%d", g_printErrorCaptions[error].code);
    text.ApplyAlign();
    TextRenderer_Draw(TextRenderer_GetInstance(), &text, 7);
}

void clRsCardT1::Update() {
    clMenuInput *input = teSingleton<clMenuInput>::GetInstance();
    switch (this->phase) {
    case PHASE_WAIT_START:
        if (!CardSession_IsRwStarted()) {
            DebugPrintf("clRsCardT1::run Wait card printer\n");
        } else {
            DebugPrintf("clRsCardT1::run Card printer is ok\n");
            this->phase = PHASE_PRINT;
        }
        break;
    case PHASE_PRINT:
        CheckErrors();
        break;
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
                this->message.get()->SetLayout(FLOWMSG_RENEW_DUE);
                this->fader->Set(0, g_cardFadeFrames, (short)g_cardFadeFrames);
                this->phase = PHASE_NO_PLAYS;
            } else {
                this->message->Close();
                this->phase = PHASE_CLOSE;
            }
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
        if (this->message->state == 0) {
            this->finishState = 1;
            this->phase = PHASE_ERROR;
        }
        break;
    case PHASE_ERROR:
        DrawError();
        break;
    }
    this->message->Update(0);
}

void clRsCardT1::Draw() {
    this->message->Draw();
}

clRsCard::clRsCard() :
    list(new clMnTaskManager), fader(new clIntCounter), state(STATE_INITIAL), selection(0), name(0),
    message(new FlowPanel), entry(0) {
    if (teSingleton<clMenuInput>::GetInstance()) {
        SetInput(1);
    }
    fader->Set(0, g_cardFadeFrames, (short)g_cardFadeFrames);
    name = new NameEntry(IsAsciiKeyboard());
    message->showBg = 1;
    message->autoClose = 0;
}

clRsCard::~clRsCard() {
    if (teSingleton<clMenuInput>::GetInstance()) {
        SetInput(0);
    }
    delete name;
    list->KillAll();
}

extern "C" struct clSceneInterface *clRsCard_Create() {
    return new clRsCard;
}

void clRsCard::Destroy() {
    delete this;
}

void clRsCard::Initial() {
    if (!Sci2Card_IsCardInReader()) {
        if (CardRwOff_Get()) {
            this->state = STATE_NOTICE;
            int duration = g_cardFadeFrames;
            this->fader->Set(0, duration, (short)duration);
            this->message.get()->SetLayout(FLOWMSG_CARDS_UNAVAILABLE);
        } else if (Sci2Card_GetReceiptTestFlag()) {
            this->state = STATE_NOTICE;
            int duration = g_cardFadeFrames;
            this->fader->Set(0, duration, (short)duration);
            this->message.get()->SetLayout(FLOWMSG_NO_NEW_CARDS);
        } else {
            g_cardMenuStep = 5;
            clMnTaskManager *list = this->list.get();
            list->Add((clMnTaskInterface *)clMnCardT01_Create(TASK_SELECT), 40);
            ItemDisplay_GetOrCreate()->Start(0x1AD5);
            this->state = STATE_SELECT;
        }
    } else if ((int)g_playerData.cardState != CARDVER_CURRENT) {
        this->state = STATE_RECEIPT;
    } else if (Sci2Card_GetUnpackStatusCode() == CARDREAD_NO_PLAYS) {
        if (Sci2Card_GetReceiptTestFlag()) {
            clMnTaskManager *list = this->list.get();
            list->Add(new clMnCardRenew(1, TASK_RENEW), 40);
            this->fader->Set(0, g_cardFadeFrames, (short)g_cardFadeFrames);
            this->state = STATE_NOTICE;
        } else {
            clMnTaskManager *list = this->list.get();
            list->Add(new clMnCardRenew(1, TASK_RENEW), 40);
            this->state = STATE_RENEW;
        }
    } else {
        clMnTaskManager *list = this->list.get();
        list->Add(new clRsCardT1, 0);
        this->state = STATE_PRINT;
    }
}

void clRsCard::Select() {
    clMnTaskInterface *task = this->list->Find(TASK_SELECT);
    if (task) {
        this->selection = dynamic_cast<clMnCardT01 *>(task)->cursor;
        int result = dynamic_cast<clMnCardT01 *>(task)->timer;
        task = this->list->Find(TASK_TIMER);
        if (task) {
            SetTaskTimer(task, result);
        }
    } else {
        task = this->list->Find(TASK_HANDLE);
        if (task) {
            CloseHandleTask(task);
        }
        this->list->Kill(TASK_TIMER);
        task = this->list->Find(TASK_PEDAL);
        if (task) {
            ClosePedalTask(task);
        }
        this->list->Kill(TASK_SELECT);
        PlayStats_AccumulatePlayTime(1);
        if (this->selection == 0) {
            this->state = STATE_NAME;
            ItemDisplay_GetOrCreate()->Start(0x1AD8);
        } else {
            this->state = STATE_CLOSE;
        }
    }
}

void clRsCard::Name() {
    this->name->Update();
    if (this->name->IsDone() == 1) {
        clMnTaskManager *list = this->list.get();
        list->Add(new clRsCardT1, 0);
        this->state = STATE_PRINT;
        card_force_backup_now();
        ItemDisplay_GetOrCreate()->Hide();
        CardSession_AbortForService();
    }
}

void clRsCard::Result() {
    clMnTaskInterface *task = this->list->Find(TASK_RENEW);
    if (task) {
        this->selection = dynamic_cast<clMnCardRenew *>(task)->cursor;
        int result = dynamic_cast<clMnCardRenew *>(task)->timer;
        task = this->list->Find(TASK_TIMER);
        if (task) {
            SetTaskTimer(task, result);
        }
    } else {
        task = this->list->Find(TASK_HANDLE);
        if (task) {
            CloseHandleTask(task);
        }
        this->list->Kill(TASK_TIMER);
        task = this->list->Find(TASK_PEDAL);
        if (task) {
            ClosePedalTask(task);
        }
        if (this->selection == 0) {
            clMnTaskManager *list = this->list.get();
            list->Add(new clRsCardT1, 0);
            this->state = STATE_PRINT;
        } else if ((int)g_playerData.cardState == CARDVER_CURRENT) {
            this->state = STATE_CLOSE;
        } else {
            PlayerData *player = &g_playerData;
            *player = g_playerDataBackup;
            clMnTaskManager *list = this->list.get();
            list->Add(new clRsCardT1, 0);
            this->state = STATE_PRINT;
        }
    }
}

void clRsCard::Receipt() {
    if (!this->entry) {
        this->entry = new CardEntry(1);
    }
    this->entry->Update();
    if (this->entry->IsDone() == 1) {
        if (this->entry->ok == 1) {
            if (Sci2Card_GetUnpackStatusCode() == CARDREAD_NO_PLAYS) {
                clMnTaskManager *list = this->list.get();
                list->Add(new clMnCardRenew(1, TASK_RENEW), 40);
                if (Sci2Card_GetReceiptTestFlag()) {
                    this->fader->Set(0, g_cardFadeFrames, (short)g_cardFadeFrames);
                    this->state = STATE_NOTICE;
                } else {
                    this->state = STATE_RENEW;
                }
            } else {
                clMnTaskManager *list = this->list.get();
                list->Add(new clRsCardT1, 0);
                this->state = STATE_PRINT;
            }
        } else {
            this->state = STATE_CLOSE;
        }
        delete this->entry;
        this->entry = 0;
    }
}

void clRsCard::Update() {
    if (!this->done) {
        clMenuInput *input = teSingleton<clMenuInput>::GetInstance();
        switch (this->state) {
        case STATE_INITIAL:
            Initial();
            break;
        case STATE_NOTICE:
            this->fader->Step();
            if (this->fader->Done() || input->held == 1) {
                this->message->Close();
                this->state = STATE_CLOSE;
            }
            break;
        case STATE_SELECT:
            Select();
            break;
        case STATE_NAME:
            Name();
            break;
        case STATE_RENEW:
            Result();
            break;
        case STATE_PRINT:
            if (!this->list->Find(TASK_PRINT)) {
                this->state = STATE_CLOSE;
            }
            break;
        case STATE_RECEIPT:
            Receipt();
            break;
        case STATE_CLOSE: {
            clMnTaskInterface *task = this->list->Find(TASK_HANDLE);
            if (task) {
                CloseHandleTask(task);
            }
            task = this->list->Find(TASK_PEDAL);
            if (task) {
                ClosePedalTask(task);
            }
            this->list->Kill(TASK_TIMER);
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
        if (this->entry) {
            this->entry->Draw();
        }
        this->message->Update(0);
    }
}

void clRsCard::Draw() {
    if (!this->done) {
        if (this->state == STATE_NAME) {
            this->name->Draw();
        }
        this->list->Draw();
        this->message->Draw();
        HSD_StateInvalidate(-1);
    }
}

/* FAKEMATCH: a scene class the linker dropped whole; its name is ASSUMED. The
 * last class whose destructor a deferred file defines has its type names
 * written before the function strings; in the target that place holds only
 * "clSceneInterface", so the class was a clSceneInterface of its own whose
 * name went with it. Its code used 1.0f before any other float: DrawError's
 * 1.0 stands first in .sdata2. */
struct clDroppedScene : clSceneInterface {
    ~clDroppedScene();
    virtual void Destroy();
    virtual void Update();
    virtual void Draw();
};
clDroppedScene::~clDroppedScene() {}
void clDroppedScene::Draw() {
    ResCtrl ctrl;
    ctrl.SetScale(1.0f);
    ctrl.DrawOnce(6);
}
