/*
 * clRsCard and clRsCardT1 (0x80249E0C..0x8024BE64): the card setup scene. It
 * reads the card, then runs the card menus (save, name entry, the rewrite
 * of a GP 1 card, renew, print through clRsCardT1) and shows the result or
 * a notice. clRsCardT1 is the
 * card print screen. Built with -inline deferred: the functions are written
 * highest address first.
 *
 * FAKEMATCH: clDroppedScene at the end of the file (see there).
 */
#include "game/ItemDisplay.h"
#include "game/MenuInputReset.h"
#include "game/GameIds.h"
#include "game/FlowPanelMsg.h"
#include "game/Rumble.h"
#include "game/FlowScene.h"
#include "game/types/clSceneInterface.h"
#include "game/types/PrintErrorCaption.h"
#include "game/CardRwResult.h"

#include "game/flowcard/name_tables.h"

#include "game/clMnSetting.h"
extern "C" {
extern const int g_cardFadeFrames = g_mnFadeFrames;
}

#include "game/types/OldCardRewrite.h"

#include "game/types/clRsCardT1.h"

#include "game/types/clTimerDisp.h"
#include "game/clFlowItem.h"
/* The name entry screen (game/types/NameEntry.h). */
#include "game/types/clMenuNode.h"
typedef nsMenuUtil::clMenuNode FadeObj;
typedef std::auto_ptr<Sprite> OwnedSprite;
#include "game/types/NameEntry.h"
struct clRsCard : clSceneInterface {
    /* Steps of the card setup: read the card, then with no card ask
     * whether to buy one (clMnCardT01) and take its name, renew a card with
     * no plays left (clMnCardRenew), or print it (clRsCardT1); NOTICE shows
     * a message (cards off, or no new cards in the dispenser) until it
     * fades. */
    enum State {
        STATE_DONE = -1,
        STATE_INITIAL = 0,
        STATE_NOTICE = 2,
        STATE_SELECT = 3,
        STATE_NAME = 4,
        STATE_RENEW = 5,
        STATE_PRINT = 6,
        STATE_OLD_CARD = 12,   /* a GP 1 card: offer to rewrite it (OldCardRewrite) */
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
    OldCardRewrite *oldCard;
    clRsCard();
    ~clRsCard();
    void StartPrint();
    virtual void Destroy();
    virtual void Update();
    virtual void Draw();
    void RewriteOldCard();
    void Result();
    void Name();
    void Select();
    void Initial();
};
#include "game/types/clMnCardRenew.h"
#include "game/clMnBackTask.h"
#include "game/clMnPopup.h"
#include "game/PlayStats.h"
#include "game/types/FlowPanel.h"
#include "game/CardSession.h"
#include "game/SpriteHandle.h"
#include "game/Sci2CardRW.h"
#include "game/Debug.h"
extern "C" {

#include "sysdolphin/baselib/state.h"

}
/* The result screen's card save: "take your card" if the reader is done,
 * "saving" otherwise; starts the card session and asks for the eject. */
inline clRsCardT1::clRsCardT1() :
    clMnTaskInterface(3), list(new clMnTaskManager), fader(new clIntCounter), message(new FlowPanel),
    phase(PHASE_WAIT_START) {
    PreloadResource(RES_BLANK);
    PreloadResource(RES_SEL3_SHADOW);
    PreloadResource(RES_SEL_CARD_MARIO);
    fader->Set(0, g_cardFadeFrames, g_cardFadeFrames);
    message->showBg = 1;
    message->autoClose = 0;
    if (CardSession_IsRwDone() == 1) {
        message->SetLayout(FLOWMSG_TAKE_CARD);
    } else {
        message->SetLayout(FLOWMSG_SAVING);
    }
    CardSession_PrintResults();
    CardSession_Start(1);
    CardSession_RequestEject();
}

#include "game/types/PlayerData.h"
#include "game/clMnCardT01.h"
extern "C" {
extern int g_cardMenuStep;
}
#include "game/TextRenderer_Draw.h"
#include "game/GetLangText.h"
#include "game/types/clMnTimeSprTask.h"
#include "game/types/clMnPedalTasks.h"
#include "game/types/clMnCardT01.h"
inline void clMnTaskInterface::SetTaskTimer(int timer) {
    dynamic_cast<clMnTimeSprTask *>(this)->SetTimer(timer);
}
inline void clMnTaskInterface::ClosePedalTask() {
    dynamic_cast<clMnPedalSprTask *>(this)->Close();
}
inline void clMnTaskInterface::CloseHandleTask() {
    dynamic_cast<clMnHandleTask *>(this)->Close();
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

/* Goes to PHASE_ERROR with the error to show for a card error code; the
 * eject jam and unknown errors show as the system error, and other codes
 * are ignored. */
inline void clRsCardT1::SetError(int error) {
    switch (error) {
    case CARDRW_ERR_WRITE:
        this->error = CARDRW_ERR_WRITE;
        phase = clRsCardT1::PHASE_ERROR;
        break;
    case CARDRW_ERR_JAM:
        this->error = CARDRW_ERR_JAM;
        phase = clRsCardT1::PHASE_ERROR;
        break;
    case CARDRW_ERR_PRINTER:
        this->error = CARDRW_ERR_PRINTER;
        phase = clRsCardT1::PHASE_ERROR;
        break;
    case CARDRW_ERR_EJECT_JAM:
    case CARDRW_ERR_SYSTEM:
    case CARDRW_ERR_UNKNOWN:
        this->error = CARDRW_ERR_SYSTEM;
        phase = clRsCardT1::PHASE_ERROR;
        break;
    case CARDRW_ERR_LINK:
        this->error = CARDRW_ERR_LINK;
        phase = clRsCardT1::PHASE_ERROR;
        break;
    }
}
/* PHASE_PRINT: once the card session ends, takes the first error of the
 * print, the read / write and the eject, or with none moves on to
 * PHASE_WAIT_EJECT when the card is out; a finished read / write is checked
 * early. The message follows the command: "Saving game data." while
 * writing or printing, "Take card." while ejecting. */
void clRsCardT1::CheckErrors() {
    if (CardSession_IsFinished() == 1) {
        if (phase != PHASE_ERROR) {
            SetError(Sci2Card_GetJobResult());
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
    switch (CardCmd_GetSubStep()) {
    case CARDCMD_WRITE:
    case CARDCMD_PRINT:
        if (message->layout != FLOWMSG_SAVING) {
            message->Close();
            message->SetLayout(FLOWMSG_SAVING);
        }
        break;
    case CARDCMD_EJECT_START:
    case CARDCMD_EJECT:
        if (message->layout != FLOWMSG_TAKE_CARD) {
            message->Close();
            message->SetLayout(FLOWMSG_TAKE_CARD);
        }
        break;
    }
}

/* The error screen: a full-screen fill, "call an attendant", the error's
 * caption and its E code (out-of-range errors show the first entry). */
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
    ctrl.Show(320.0f, 240.0f);
    ctrl.SetColor(255);
    ctrl.DrawOnce(6);
    TextManager text;
    text.SetAlign(1);
    text.font = 1;
    text.advance = -2.0f;
    text.color = ~0U;
    text.SetPos(320.0f, 240.0f);
    text.SetTexture(GetLangText(LANG_CALL_ATTENDANT));
    text.ApplyAlign();
    TextRenderer::GetInstance()->Draw(&text, 7);
    text.SetPos(320.0f, 270.0f);
    text.SetTexture(GetLangText(g_printErrorCaptions[error].texture));
    text.ApplyAlign();
    TextRenderer::GetInstance()->Draw(&text, 7);
    text.SetPos(320.0f, 300.0f);
    text.SetTexture("E%d", g_printErrorCaptions[error].code);
    text.ApplyAlign();
    TextRenderer::GetInstance()->Draw(&text, 7);
}

/* Waits for the card session to start, follows the write and print until
 * the card is out, fades the message, then shows the renew notice when no
 * plays are left. PHASE_CLOSE sets finishState and parks in PHASE_ERROR;
 * the task manager finishes the task at its next Draw. */
void clRsCardT1::Update() {
    clMenuInput *input = teSingleton<clMenuInput>::GetInstance();
    switch (phase) {
    case PHASE_WAIT_START:
        if (!CardSession_IsRwStarted()) {
            DebugPrintf("clRsCardT1::run Wait card printer\n");
        } else {
            DebugPrintf("clRsCardT1::run Card printer is ok\n");
            phase = PHASE_PRINT;
        }
        break;
    case PHASE_PRINT:
        CheckErrors();
        break;
    case PHASE_WAIT_EJECT:
        if (CardCmd_GetSubStep() == CARDCMD_DONE) {
            message->Close();
            fader->Set(0, g_cardFadeFrames, g_cardFadeFrames);
            phase = PHASE_FADE_OUT;
        }
        break;
    case PHASE_FADE_OUT:
        fader->Step();
        if (fader->Done()) {
            message->Close();
            phase = PHASE_CHECK_PLAYS;
        }
        break;
    case PHASE_CHECK_PLAYS:
        if (message->state == FlowPanel::STATE_CLOSED) {
            if (g_playerData.playsLeft <= 0) {
                message->SetLayout(FLOWMSG_RENEW_DUE);
                fader->Set(0, g_cardFadeFrames, g_cardFadeFrames);
                phase = PHASE_NO_PLAYS;
            } else {
                message->Close();
                phase = PHASE_CLOSE;
            }
        }
        break;
    case PHASE_NO_PLAYS:
        fader->Step();
        if (fader->Done() || input->held == MENUCMD_DECIDE) {
            message->Close();
            phase = PHASE_CLOSE;
        }
        break;
    case PHASE_CLOSE:
        if (message->state == FlowPanel::STATE_CLOSED) {
            finishState = 1;
            phase = PHASE_ERROR;
        }
        break;
    case PHASE_ERROR:
        DrawError();
        break;
    }
    message->Update(0);
}

void clRsCardT1::Draw() {
    message->Draw();
}

clRsCard::clRsCard() :
    list(new clMnTaskManager), fader(new clIntCounter), state(STATE_INITIAL), selection(0), name(0),
    message(new FlowPanel), oldCard(0) {
    if (teSingleton<clMenuInput>::GetInstance()) {
        teSingleton<clMenuInput>::GetInstance()->SetEnabled(1);
    }
    fader->Set(0, g_cardFadeFrames, g_cardFadeFrames);
    name = new NameEntry(isEnglishVersion() == 0 ? 1 : 0);
    message->showBg = 1;
    message->autoClose = 0;
}

clRsCard::~clRsCard() {
    MenuInput_Disable();
    delete name;
    list->KillAll();
}

extern "C" clSceneInterface *clRsCard_Create() {
    return new clRsCard;
}

void clRsCard::Destroy() {
    delete this;
}

/* Adds the card print task. */
inline void clRsCard::StartPrint() {
    clMnTaskManager *list = this->list.get();
    list->Add(new clRsCardT1, 0);
    state = STATE_PRINT;
}


/* Picks the first step from the card in the reader: none, the buy offer
 * (or a notice when cards are off or the dispenser is empty); a card of an
 * older version, the rewrite; a card with no plays left, the renew offer
 * (a notice too when no new card can be given); else the print. */
void clRsCard::Initial() {
    if (!Sci2Card_IsCardInReader()) {
        if (CardRwOff_Get()) {
            state = STATE_NOTICE;
            int duration = g_cardFadeFrames;
            fader->Set(0, duration, duration);
            message->SetLayout(FLOWMSG_CARDS_UNAVAILABLE);
        } else if (Sci2Card_IsDispenserEmpty()) {
            state = STATE_NOTICE;
            int duration = g_cardFadeFrames;
            fader->Set(0, duration, duration);
            message->SetLayout(FLOWMSG_NO_NEW_CARDS);
        } else {
            g_cardMenuStep = 5;
            this->list->Add(clMnCardT01_Create(TASK_SELECT), 40);
            ItemDisplay_GetOrCreate()->Start(RES_TITLE_MAKE_CARD);
            state = STATE_SELECT;
        }
    } else if (g_playerData.cardState != CARDVER_CURRENT) {
        state = STATE_OLD_CARD;
    } else if (Sci2Card_GetUnpackStatusCode() == CARDREAD_NO_PLAYS) {
        if (Sci2Card_IsDispenserEmpty()) {
            clMnTaskManager *list = this->list.get();
            list->Add(new clMnCardRenew(1, TASK_RENEW), 40);
            fader->Set(0, g_cardFadeFrames, g_cardFadeFrames);
            state = STATE_NOTICE;
        } else {
            clMnTaskManager *list = this->list.get();
            list->Add(new clMnCardRenew(1, TASK_RENEW), 40);
            state = STATE_RENEW;
        }
    } else {
        StartPrint();
    }
}

/* While the buy offer runs, follows its cursor and timer; once it closes,
 * goes on to the name entry when the player bought a card, else closes. */
void clRsCard::Select() {
    clMnTaskInterface *task = list->Find(TASK_SELECT);
    if (task) {
        selection = dynamic_cast<clMnCardT01 *>(task)->cursor;
        int result = dynamic_cast<clMnCardT01 *>(task)->timer;
        task = list->Find(TASK_TIMER);
        if (task) {
            task->SetTaskTimer(result);
        }
    } else {
        task = list->Find(TASK_HANDLE);
        if (task) {
            task->CloseHandleTask();
        }
        list->Kill(TASK_TIMER);
        task = list->Find(TASK_PEDAL);
        if (task) {
            task->ClosePedalTask();
        }
        list->Kill(TASK_SELECT);
        PlayStats_CountCardPlay(1);
        if (selection == 0) {
            state = STATE_NAME;
            ItemDisplay_GetOrCreate()->Start(RES_TITLE_ENTER_NAME_GUIDE);
        } else {
            state = STATE_CLOSE;
        }
    }
}

/* Runs the name entry; when done, keeps the player record in the backup,
 * queues the results print (CardSession_PrintResults) and starts the print
 * screen. */
void clRsCard::Name() {
    name->Update();
    if (name->IsDone() == 1) {
        StartPrint();
        card_force_backup_now();
        ItemDisplay_GetOrCreate()->Hide();
        CardSession_PrintResults();
    }
}

/* While the renew offer runs, follows its cursor and timer; once it
 * closes: renewed, the print; declined, close, except that a card of an
 * older version gets its backed-up data (g_playerDataBackup) back and is
 * printed. */
void clRsCard::Result() {
    clMnTaskInterface *task = list->Find(TASK_RENEW);
    if (task) {
        selection = dynamic_cast<clMnCardRenew *>(task)->cursor;
        int result = dynamic_cast<clMnCardRenew *>(task)->timer;
        task = list->Find(TASK_TIMER);
        if (task) {
            task->SetTaskTimer(result);
        }
    } else {
        task = list->Find(TASK_HANDLE);
        if (task) {
            task->CloseHandleTask();
        }
        list->Kill(TASK_TIMER);
        task = list->Find(TASK_PEDAL);
        if (task) {
            task->ClosePedalTask();
        }
        if (selection == 0) {
            StartPrint();
        } else if (g_playerData.cardState == CARDVER_CURRENT) {
            state = STATE_CLOSE;
        } else {
            g_playerData = g_playerDataBackup;
            StartPrint();
        }
    }
}

/* Runs the rewrite of an older card (OldCardRewrite); rewritten, it goes
 * on as Initial would for a current card (renew or print), else closes. */
void clRsCard::RewriteOldCard() {
    if (!oldCard) {
        oldCard = new OldCardRewrite(1);
    }
    oldCard->Update();
    if (oldCard->IsDone() == 1) {
        if (oldCard->ok == 1) {
            if (Sci2Card_GetUnpackStatusCode() == CARDREAD_NO_PLAYS) {
                clMnTaskManager *list = this->list.get();
                list->Add(new clMnCardRenew(1, TASK_RENEW), 40);
                if (Sci2Card_IsDispenserEmpty()) {
                    fader->Set(0, g_cardFadeFrames, g_cardFadeFrames);
                    state = STATE_NOTICE;
                } else {
                    state = STATE_RENEW;
                }
            } else {
                StartPrint();
            }
        } else {
            state = STATE_CLOSE;
        }
        delete oldCard;
        oldCard = 0;
    }
}

/* Runs the step of the card screen after a race (the notice waits for the
 * fade or the decide button); then closes the handle, pedal and timer
 * tasks and is done once they and the message are gone. The old card's
 * rewrite panel is drawn here, in Update. */
void clRsCard::Update() {
    if (!done) {
        clMenuInput *input = teSingleton<clMenuInput>::GetInstance();
        switch (state) {
        case STATE_INITIAL:
            Initial();
            break;
        case STATE_NOTICE:
            fader->Step();
            if (fader->Done() || input->held == MENUCMD_DECIDE) {
                message->Close();
                state = STATE_CLOSE;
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
            if (!list->Find(TASK_PRINT)) {
                state = STATE_CLOSE;
            }
            break;
        case STATE_OLD_CARD:
            RewriteOldCard();
            break;
        case STATE_CLOSE: {
            clMnTaskInterface *task = list->Find(TASK_HANDLE);
            if (task) {
                task->CloseHandleTask();
            }
            task = list->Find(TASK_PEDAL);
            if (task) {
                task->ClosePedalTask();
            }
            list->Kill(TASK_TIMER);
            state = STATE_CLOSING;
            ItemDisplay_GetOrCreate()->Hide();
            break;
        }
        case STATE_CLOSING:
            if (list->Count() <= 0 && message->state == FlowPanel::STATE_CLOSED) {
                done = 1;
                state = STATE_DONE;
            }
            break;
        }
        list->Update();
        if (oldCard) {
            oldCard->Draw();
        }
        message->Update(0);
    }
}

void clRsCard::Draw() {
    if (!done) {
        if (state == STATE_NAME) {
            name->Draw();
        }
        list->Draw();
        message->Draw();
        HSD_StateInvalidate(HSD_STATE_ALL);
    }
}

/* FAKEMATCH: a scene class the linker dropped whole; its name and its members
 * are ASSUMED. What the target keeps of it:
 * - The last class whose destructor a deferred file defines has its type names
 *   written before the function strings; in the target that place holds only
 *   "clSceneInterface", so the class was a clSceneInterface of its own whose
 *   name went with it.
 * - Its code used 1.0f before any other float: DrawError's 1.0 stands first in
 *   .sdata2. The name entry's fade nodes start with Set(0.0f, 1.0f, 0.1f).
 * - It had a constructor with a std::vector member: that generates code from
 *   <vector> early, whose .text section the static initializer joins, and only
 *   then does clRsCardT1::Finish follow the initializer. */
struct clDroppedScene : clSceneInterface {
    std::vector<FadeObj *> nodes;
    clDroppedScene();
    ~clDroppedScene();
    virtual void Destroy();
    virtual void Update();
    virtual void Draw();
};
clDroppedScene::~clDroppedScene() {}
clDroppedScene::clDroppedScene() {
    FadeObj *node = new FadeObj(new Sprite(0x3F), 30);
    node->tracks[0].Set(0.0f, 1.0f, 0.1f);
    nodes.push_back(node);
}
