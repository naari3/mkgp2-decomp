/* clFlowCard (0x801BA9A0..0x801C1F88): the card step of the game flow and
 * the flow pieces it runs in turn: the card read (CardRead), then by the
 * result the rewrite of a GP 1 card (OldCardRewrite), the renewal of a
 * used-up card (CardRenew), the purchase of a new card (NewCardBuy) and the name
 * entry (NameEntry) for a new card, and
 * the pages of what the card holds (clFlowCardCheck) before the flow goes
 * on. */
#include "game/ItemDisplay.h"
#include "game/FlowPanelMsg.h"
#include "game/clFlow.h"
#include "game/GameIds.h"
/* The yes/no panel as the class it is, with its inline functions
 * (game/ChoicePanelInline.h). */
#include "game/ChoicePanel.h"
#include "game/sprite/Sprite.h"
#include "game/Rumble.h"
#include "game/types/PlayerData.h"
#include "game/types/sjis_word.h"
#include "game/types/size_t.h"
#include "game/singleton.h"
#include <new>
#include <vector>
#include <memory>
/*
 * 0x801BA9A0..0x801C1F88: clFlowCard, the card flow that runs after
 * credits go in: it takes in and reads the player's magnetic card, offers
 * the "insert card / play without card" choice, prints a new card and
 * shows card reader errors.  Each step is its own small scene object
 * owned by the flow; they share the nsMenuUtil fade nodes for the
 * captions.
 */

#include "game/types/operator_new.h"

#include "game/types/clMenuInput.h"

#include "game/types/ResCtrl.h"

#include "game/types/Sprite.h"

#if defined(__MWERKS__) || __cplusplus < 201103L
typedef std::auto_ptr<Sprite> OwnedSprite;
#else
typedef std::unique_ptr<Sprite> OwnedSprite;
#endif

/* 0x230-byte text sprite (ctor TextManager::Init). */
#define TEXTMANAGER_STRINGNODE_DTOR
#include "game/types/TextManager.h"
#include "game/TexMgr.h"
#include "game/TextRenderer.h"

#include "game/types/clFlowCard.h"


struct SpritePair;
struct CoinCounter;
struct FlowPanel;
struct ChoicePanel;

struct TextManager;
#include <memory>
#include "game/types/ChoicePanel.h"

#include "game/types/FlowPanel.h"

#include "game/types/CoinCounter.h"

#include "game/types/clTimerDisp.h"

extern "C" {
#include "game/types/teSingleton.h"
#include "game/types/clMenuInput.h"
#include "game/clFlowItem.h"

#include "game/Debug.h"
#include "game/SpriteHandle.h"
#include "game/TextRenderer_Draw.h"
#include "game/GetLangText.h"

#include "game/ContinueScene.h"
#include "game/TimerDisp.h"

#include "game/PlayerData.h"
#include "game/clGame.h"
#include "game/PlayStats.h"

#include "game/Sci2CardRW.h"
}

#include "game/flowcard/menu_input.hpp"

/* This unit's copies of the rows' functions and tables are dropped at link;
 * clSpriteNode's class name stays in its strings, behind clMenuNode's. */
#include "game/types/clMenuNode.h"
typedef nsMenuUtil::clMenuNode FadeObj;
typedef nsMenuUtil::clStringNode TextNode;

/* The card reader error screen: a dimmed backdrop, the error caption
 * and the "E<code>" line. */
#define DRAW_CARD_ERROR(TEX, CODE, COND)                                \
    {                                                                   \
        ResCtrl rc;                                                     \
        rc.mode = RESCTRL_TEV_COLOR;                                    \
        rc.SetSize(640.0f, 480.0f);                         \
        rc.Show(320.0f, 240.0f, 1.0f);              \
        rc.SetColor(0xFF);                                              \
        rc.DrawOnce(6);                                            \
        TextManager t;                                                  \
        t.SetAlign(1);                                             \
        t.font = 1;                                                     \
        t.advance = -2.0f;                                       \
        t.color = 0xFFFFFFFF;                                           \
        t.SetPos(320.0f, 240.0f);                    \
        t.SetTexture(GetLangText(LANG_CALL_ATTENDANT, -1));         \
        t.ApplyAlign();                                                \
        TextRenderer_Draw(TextRenderer_GetInstance(), &t, 7);                              \
        t.SetPos(320.0f, 270.0f);                    \
        t.SetTexture(TEX);                                     \
        t.ApplyAlign();                                                \
        TextRenderer_Draw(TextRenderer_GetInstance(), &t, 7);                              \
        if (COND) {                                                     \
            t.SetPos(320.0f, 300.0f);                \
            t.SetTexture("E%d", CODE);                         \
            t.ApplyAlign();                                            \
            TextRenderer_Draw(TextRenderer_GetInstance(), &t, 7);                          \
        }                                                               \
    }

#include "game/types/OldCardRewrite.h"


/* 0x24: the renewal of a used-up card, or of a GP 1 card once rewritten
 * (main flow +0x20; coins on CREDIT_SLOT_CARD_RENEW). */
struct CardRenew {
    /* Steps: wait for the panel, let the player pay or skip (CHOICE), then
     * renew the card (CREATE: card_save_trigger(1), the old card written as
     * updated, then a new one) or, when skipped, write the rewritten GP 1
     * card (REWRITE) or eject the card, close. NOTICE shows a message (cards off, or no new cards in the
     * dispenser); ERROR an E5x code. */
    enum State {
        STATE_OPEN = 0,
        STATE_CHOICE = 1,
        STATE_CREATE = 2,
        STATE_REWRITE = 3,
        STATE_EJECT = 4,
        STATE_CLOSE = 5,
        STATE_DONE = 6,
        STATE_NOTICE = 7,
        STATE_ERROR = 8
    };
    int coins;
    int state;
    float timeLeft;
    std::auto_ptr<FlowPanel> msg;
    std::auto_ptr<ChoicePanel> panel;
    std::auto_ptr<CoinCounter> credit;
    const char *errTex;
    int errCode;
    unsigned char noticeOnly; /* opened on a notice: no choice, no coins */
    unsigned char rewrite;
    unsigned char kicked;
    CardRenew(unsigned char rewrite);
    ~CardRenew();
    bool RWError();
    void TickChoice();
    void TickCreate();
    void TickRewrite();
    void Finish();
    void TickEject();
    void Update();
    void Draw();
    bool IsDone() { return state == STATE_DONE ? true : false; }
    void SetError(int code, int tex) {
        errCode = code;
        errTex = GetLangText(tex, -1);
        state = STATE_ERROR;
    }
};

extern "C" {
#include "game/CreditMgr.h"
#include "game/CardSave_Tick.h"
}

/* Shows the error of the card reader's last job (the eject jams and unknown
 * failures as a system error). False when the job succeeded. */
inline bool CardRenew::RWError() {
    switch (Sci2Card_GetJobResult()) {
    case CARDRW_ERR_WRITE:
        this->SetError(CARDERRNO_WRITE, CARDERRTEX_WRITE);
        return true;
    case CARDRW_ERR_JAM:
        this->SetError(CARDERRNO_JAM, CARDERRTEX_JAM);
        return true;
    case CARDRW_ERR_PRINTER:
        this->SetError(CARDERRNO_PRINTER, CARDERRTEX_PRINTER);
        return true;
    case CARDRW_ERR_EJECT_JAM:
    case CARDRW_ERR_SYSTEM:
    case CARDRW_ERR_UNKNOWN:
        this->SetError(CARDERRNO_SYSTEM, CARDERRTEX_SYSTEM);
        return true;
    case CARDRW_ERR_LINK:
        this->SetError(CARDERRNO_LINK, CARDERRTEX_LINK);
        return true;
    case CARDRW_OK:
        return false;
    }
    return false;
}

/* 0x20: the purchase of a new card from the dispenser when none was read
 * (main flow +0x10; coins on CREDIT_SLOT_CARD_BUY). */
struct NewCardBuy {
    /* Steps: wait for the panel, let the player pay or skip (CHOICE; CREDIT
     * while the coins are counted), dispense and write the new card
     * (card_save_trigger(0)), close. NOTICE shows a message (cards off, or
     * no new cards in the dispenser); ERROR an E5x code. */
    enum State {
        STATE_OPEN = 0,
        STATE_CHOICE = 1,
        STATE_SAVE = 2,
        STATE_FINISH = 3,
        STATE_CLOSE = 4,
        STATE_DONE = 5,
        STATE_CREDIT = 6,
        STATE_NOTICE = 7,
        STATE_ERROR = 8
    };
    std::auto_ptr<ChoicePanel> panel;
    int state;
    float timeLeft;
    int coins;
    const char *errTex;
    int errCode;
    std::auto_ptr<CoinCounter> credit;
    std::auto_ptr<FlowPanel> msg;
    NewCardBuy();
    ~NewCardBuy();
    void ShowNoNewCards();
    void TickPanelOpen();
    void TickChoice();
    void TickCardSave();
    void Finish();
    void TickFinish();
    void Update();
    void Draw();
    bool IsDone() { return state == STATE_DONE ? true : false; }
    void SetError(int code, int tex) {
        errCode = code;
        errTex = GetLangText(tex, -1);
        state = STATE_ERROR;
    }
};

extern "C" {
struct InputManager;
#include "game/InputMgr.h"
}


/* 0x30: card insert / read step (main flow +0x0C). */
struct CardRead {
    /* Steps: wait for the panel to open, have the reader take in a card,
     * read it; when no card got in, cancel the wait, ask the status and try
     * the take-in again (three tries), eject an unusable card, then close.
     * NOTICE shows a message (cards off) first; ERROR shows an E5x code. */
    enum State {
        STATE_OPEN = 0,
        STATE_INSERT = 1,
        STATE_READ = 2,
        STATE_INSERT_THEN_CANCEL = 3,
        STATE_CANCEL = 4,
        STATE_EJECT = 5,
        STATE_FINISH = 6,
        STATE_DONE = 7,
        STATE_RETRY_OUT = 8,
        STATE_NOTICE = 9,
        STATE_ERROR = 10
    };
    unsigned char mode;
    std::auto_ptr<ChoicePanel> panel;
    int state;
    int retries;
    float timeLeft;
    std::auto_ptr<FlowPanel> msg;
    int next;
    unsigned char usedUp;      /* the card has no plays left */
    unsigned char legacyCard;  /* a GP 1 card (cardState is not CARDVER_CURRENT) */
    unsigned char prompted;    /* the insert message was shown once (the 20 s restart) */
    unsigned char cardsOff;    /* cards are off: only the notice, no panel */
    unsigned char statusAsked; /* the status was asked once after the cancel */
    const char *errTex;
    int errCode;
    int cancelFails;           /* cancels that still found no card */
    CardRead(unsigned char mode);
    ~CardRead();
    void TickInsert();
    void TickRead();
    void TickCancel();
    void TickInsertThenCancel();
    unsigned char ConsumeRetry();
    void TickEject();
    void Finish();
    void TickRetryOut();
    void Update();
    void Draw();
    bool IsDone() { return state == STATE_DONE ? true : false; }
    void SetError(int code, int tex) {
        errCode = code;
        errTex = GetLangText(tex, -1);
        state = STATE_ERROR;
    }
    void Eject(int text) {
        state = STATE_EJECT;
        if (msg->state == FlowPanel::STATE_CLOSED) {
            msg->Close();
        }
        msg->SetLayout(text);
        card_eject_init();
    }
};

extern "C" {
#include "game/Sci2Card.h"
#include "game/Sci2Card_Status.h"
}




extern "C" {
#include "game/clRom.h"
#include "game/SpriteGroupCreate.h"
}

struct NameEntry;

/* --- the card flow itself --- */

struct ResCtrl;
struct KeyLabel {
    int res;
    int x;
    int y;
    inline ResCtrl MakeResCtrl() const;
};


#include "game/types/KeyGroup.h"

/* 0x154: card name entry keyboard (main flow +0x14). */
/* .rodata 0x80399870..0x8039A300: the tables this TU defines, in address order. */

#include "game/unused_zero.h"
#include "game/shared_param_table.h"
#include "game/popup_tables.h"
#include "game/flowcard/name_entry.hpp"

/* The two prompt sprites Draw shows under the pedal pair. */
extern "C" const KeyLabel g_flowCardPromptLabels[2] = {
    { RES_JOU_CAPTION_SELECT, 244, 450 },
    { RES_JOU_CAPTION_OK, 400, 450 }
};

struct SpritePair {
    OwnedSprite a;
    OwnedSprite b;
    unsigned char show;
    SpritePair() : a(new Sprite(0x4A, 1, 0)), b(new Sprite(0x74, 1, 0)) {
        Sprite *s = a.get();
        s->SetPos(193.0f, 450.0f);
        (a.get())->SetLoop(1);
        s = b.get();
        s->SetPos(346.0f, 454.0f);
        (b.get())->SetLoop(1);
    }
    void Advance() {
        (a.get())->AdvanceAnim(0.0165f);
        (b.get())->AdvanceAnim(0.0165f);
    }
};

#include "game/types/clFlowProcess.h"
class clFlowCCInterface;
struct SpritePairOwner;
#include "game/types/clFlowCardCheck.h"
#include "game/BootDispatcher.h"

#include "game/ChoicePanelInline.h"


/* OldCardRewrite's caption layout per language, indexed by isEnglishVersion(), which
 * is 0 in this Japanese build: [0] Japanese, [1] English. */
const float g_cardEntryCaptionScale[2] = { 0.8f, 0.65f };
const float g_cardEntryCaptionX[2] = { 340.0f, 392.0f };
const float g_cardEntryCaptionSpacing[2] = { -4.0f, -2.5f };

#include "game/flowcard/card_read.hpp"

#include "game/flowcard/new_card_buy.hpp"


#include "game/flowcard/card_renew.hpp"

inline ResCtrl KeyLabel::MakeResCtrl() const {
    ResCtrl r;
    r.resId = res;
    r.Show(x, y, 1.0f);
    return r;
}

/* Draw a row of labels. A template: the target generates its one instance
 * (ShowLabels<KeyLabel>) behind every ordinary and inline function
 * and behind the class tables, in front of the MSL vector instances. */
template <class T> void ShowLabels(const T *list, int n, int layer) {
    for (int i = 0; i < n; i++) {
        ResCtrl r = list[i].MakeResCtrl();
        r.DrawOnce(layer);
    }
}

#include "game/flowcard/old_card_rewrite.hpp"
#include "game/flowcard/string_node.hpp"

clFlowCard::clFlowCard() : sprites(new SpritePair()), read(new CardRead(0)) {
    newCard = 0;
    name = 0;
    check = 0;
    state = STATE_READ;
    renew = 0;
    oldCard = 0;
    usedUp = 0;
    legacyCard = 0;
    SetSyncTarget(FLOW_CARD);
    next = -1;
    InitBGM();
    SetupBgSprites(0);
    SetupBgSprites(1);
    if (!IsCardPlayAvailable()) {
        state = STATE_DONE;
    }
    InitRumbleController(1);
}

clFlowCard::~clFlowCard() {
    DestroyRumbleController();
    delete read;
    delete newCard;
    delete name;
    delete check;
    delete renew;
    delete oldCard;
    if (Sci2Card_IsCardInReader() == 1) {
        CardPrint_QueueName();
    }
}

/* Runs the current piece and starts the next when it is done. After the
 * read: done at once with the card reader off or missing, or in versus;
 * else a GP 1 card is rewritten, a used-up card renewed, a card in the
 * reader shown (clFlowCardCheck), and with no card one can be bought
 * (and named, if it is new). Returns FLOW_CLASS once done, else -1. */
int clFlowCard::Update() {
    sprites->Advance();
    RumbleUpdate();
    if (state == STATE_READ) {
        read->Update();
        if (read->IsDone() == 1) {
            usedUp = read->usedUp;
            legacyCard = read->legacyCard;
            delete read;
            read = 0;
            SpriteHandle_ResetAll();
            clRom_PurgeAll();
            if (CardRwOff_Get() == 1 || !CardRwAvailable_Get()) {
                state = STATE_DONE;
            } else if (g_gameMode == GAMEMODE_VS) {
                state = STATE_DONE;
            } else if (legacyCard == 1) {
                oldCard = new OldCardRewrite(0);
                state = STATE_OLD_CARD;
            } else if (usedUp == 1) {
                renew = new CardRenew(0);
                state = STATE_RENEW;
            } else if (Sci2Card_IsCardInReader() == 1) {
                check = new clFlowCardCheck();
                state = STATE_CHECK;
                sprites->show = 0;
            } else {
                newCard = new NewCardBuy();
                state = STATE_NEW_CARD;
            }
        }
    } else if (state == STATE_RENEW) {
        renew->Update();
        if (renew->IsDone() == 1) {
            delete renew;
            renew = 0;
            SpriteHandle_ResetAll();
            clRom_PurgeAll();
            if (Sci2Card_IsCardInReader() == 1) {
                check = new clFlowCardCheck();
                state = STATE_CHECK;
                sprites->show = 0;
            } else {
                state = STATE_DONE;
            }
        }
    } else if (state == STATE_OLD_CARD) {
        oldCard->Update();
        if (oldCard->IsDone() == 1) {
            if (oldCard->ok == 0) {
                usedUp = 0;
            }
            delete oldCard;
            oldCard = 0;
            SpriteHandle_ResetAll();
            clRom_PurgeAll();
            if (usedUp == 1) {
                renew = new CardRenew(1);
                state = STATE_RENEW;
            } else if (Sci2Card_IsCardInReader() == 1) {
                check = new clFlowCardCheck();
                state = STATE_CHECK;
                sprites->show = 0;
            } else {
                state = STATE_DONE;
            }
        }
    } else if (state == STATE_NEW_CARD) {
        newCard->Update();
        if (newCard->IsDone() == 1) {
            delete newCard;
            newCard = 0;
            SpriteHandle_ResetAll();
            clRom_PurgeAll();
            if (Sci2Card_GetUnpackStatusCode() == CARDREAD_NEW_CARD) {
                name = new NameEntry(IsAsciiKeyboard());
                sprites->show = 0;
                state = STATE_NAME;
            } else {
                state = STATE_DONE;
            }
        }
    } else if (state == STATE_NAME) {
        name->Update();
        if (name->IsDone() == 1) {
            delete name;
            name = 0;
            SpriteHandle_ResetAll();
            clRom_PurgeAll();
            state = STATE_CHECK;
            sprites->show = 0;
            check = new clFlowCardCheck();
        }
    } else if (state == STATE_CHECK) {
        if (check->Update() != -1) {
            state = STATE_DONE;
        }
    }
    if (state == STATE_DONE) {
        next = FLOW_CLASS;
    }
    return next;
}

void clFlowCard::Draw() {
    SpritePair *pair = sprites.get();
    if (pair->show) {
        (pair->a.get())->Draw();
        (pair->b.get())->Draw();
        ShowLabels(g_flowCardPromptLabels, 2, 5);
    }
    if (state == STATE_READ) {
        read->Draw();
    } else if (state == STATE_NEW_CARD) {
        newCard->Draw();
    } else if (state == STATE_NAME) {
        name->Draw();
    } else if (state == STATE_CHECK) {
        check->Draw();
    } else if (state == STATE_RENEW) {
        renew->Draw();
    } else if (state == STATE_OLD_CARD) {
        oldCard->Draw();
    }
}
