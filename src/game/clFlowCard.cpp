#include "game/ItemDisplay.h"
#include "game/FlowPanelMsg.h"
#include "game/clFlow.h"
#include "game/GameIds.h"
/* The yes/no panel as the class it is, with its inline functions
 * (game/ChoicePanelInline.h). */
#define CHOICEPANEL_INLINE
#include "game/ChoicePanel.h"
#include "game/sprite/Sprite.h"
#include "game/Rumble.h"
#include "game/types/text_word.h"
#include "game/types/PlayerData.h"
#include "game/types/sjis_word.h"
#include "game/types/size_t.h"
#include "game/singleton.h"
#include <new>
#include <vector>
#include <memory>
/*
 * 0x801BAA88..0x801C1F88: clFlowCard, the card flow that runs after
 * credits go in: it reads (or cleans) the player's magnetic card, offers
 * the "insert card / play without card" choice, prints a new card and
 * shows card reader errors.  Each step is its own small scene object
 * owned by the flow; they share the nsMenuUtil fade nodes for the
 * captions.
 */

#include "game/types/operator_new.h"

#include "game/types/InputState.h"

#include "game/types/ResCtrl.h"

/* 0x30-byte animated sprite (dtor Sprite_Destroy). */
#include "game/types/Sprite.h"

/* 0x230-byte text sprite (ctor TexMgr_Init). */
#if defined(__MWERKS__) || __cplusplus < 201103L
typedef std::auto_ptr<Sprite> OwnedSprite;
#else
typedef std::unique_ptr<Sprite> OwnedSprite;
#endif

#define TEXTMANAGER_STRINGNODE_DTOR
#include "game/types/TextManager.h"
#include "game/TexMgr.h"
#include "game/TextRenderer.h"

#include "game/types/clFlowCard.h"

#include "game/flowcard/own.hpp"

struct SpritePair;
struct CoinCounter;
struct FlowPanel;
struct ChoicePanel;

struct TextManager;
#include "game/types/SpriteHolder.h"
#define CHOICEPANEL_PART SpriteHolder
#include "game/types/ChoicePanel.h"

#include "game/types/FlowPanel.h"

#include "game/types/CoinCounter.h"

#include "game/types/clTimerDisp.h"

extern "C" {
#include "game/MenuInput.h"
#include "game/clFlowItem.h"

#include "game/Debug.h"
#include "game/SpriteHandle.h"
#include "game/TextRenderer_Draw.h"
#include "game/GetTextureByIdAndLang.h"
#include "game/FlowPanel.h"

#include "game/ContinueScene.h"
#include "game/TimerDisp.h"

#include "game/PlayerData.h"
#include "game/clGame.h"
#include "game/PlayStats.h"

#include "game/Sci2CardRW.h"
}

#include "game/flowcard/menu_input.hpp"

#define FADETRACK_EXTERN_CTOR
#include "game/types/FadeTrack.h"

#define MENUNODE_FRAME_DT 0.0165f
#include "game/types/clMenuNode.h"
inline nsMenuUtil::clMenuNode::~clMenuNode() { delete sprite; }
/* The destructor is inline here, so this unit emits a weak copy of
 * clSpriteNode's table and of its functions (all dropped at link; the copies
 * of clCSPartsTARanking.cpp are kept). What stays is the class name in this
 * unit's strings, behind clMenuNode's. */
#define NSMENUUTIL_SPRITENODE_INLINE_DTOR
#include "game/types/nsMenuUtilNodes.h"
#define NSMENUUTIL_STRINGNODE_INLINE
#include "game/types/nsMenuUtilStringNode.h"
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
        SpriteHandle_DrawOnce(&rc, 6);                                            \
        TextManager t;                                                  \
        t.SetAlign(1);                                             \
        t.font = 1;                                                     \
        t.advance = -2.0f;                                       \
        t.color = 0xFFFFFFFF;                                           \
        t.SetPos(320.0f, 240.0f);                    \
        t.SetTexture(GetTextureByIdAndLang(0x99, -1));         \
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

/* 0x30: "insert your card" step (main flow +0x24). */
struct CardEntry {
    /* Steps: wait for the panel, let the player keep the card or not
     * (CHOICE), show the accepted message or eject the card, close. NOTICE
     * shows a message (service mode, receipt test); ERROR an E5x code. */
    enum State {
        STATE_OPEN = 0,
        STATE_CHOICE = 1,
        STATE_ACCEPTED = 2,
        STATE_EJECT = 3,
        STATE_CLOSE = 4,
        STATE_DONE = 5,
        STATE_NOTICE = 6,
        STATE_ERROR = 7
    };
    int state;
    float timeLeft;
    Own<FlowPanel> msg;
    OwnX<ChoicePanel> panel;
    Own<CoinCounter> credit;
    std::vector<FadeObj *> nodes;
    unsigned char ok;
    unsigned char withItems;
    int errCode;
    const char *errTex;
    unsigned char x2C;
    CardEntry(unsigned char withItems);
    ~CardEntry();
    bool IsDone() { return state == STATE_DONE ? true : false; }
    void SetError(int code, int tex) {
        errCode = code;
        errTex = GetTextureByIdAndLang(tex, -1);
        state = STATE_ERROR;
    }
};

extern "C" void CardEntry_Finish(CardEntry *self);

/* 0x24: "buy a new card" step (main flow +0x20). */
struct CardBuy {
    /* Steps: wait for the panel, let the player pay or skip (CHOICE), then
     * write a new card (CREATE), rewrite the old one (REWRITE) or eject it,
     * close. NOTICE shows a message (service mode, receipt test); ERROR an
     * E5x code. */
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
    Own<FlowPanel> msg;
    OwnX<ChoicePanel> panel;
    Own<CoinCounter> credit;
    const char *errTex;
    int errCode;
    unsigned char skip;
    unsigned char rewrite;
    unsigned char kicked;
    CardBuy(unsigned char rewrite);
    ~CardBuy();
    bool IsDone() { return state == STATE_DONE ? true : false; }
    void SetError(int code, int tex) {
        errCode = code;
        errTex = GetTextureByIdAndLang(tex, -1);
        state = STATE_ERROR;
    }
};

extern "C" {
#include "game/CreditMgr.h"
#include "game/card_save_trigger.h"
#include "game/CardSave_Tick.h"
#include "game/CardRW_GetSubState.h"
}

extern "C" void CardBuy_Finish(CardBuy *self);

static inline bool CardBuy_RWError(CardBuy *self) {
    switch (Sci2Card_GetPrintErrorCode()) {
    case CARDRW_ERR_WRITE:
        self->SetError(CARDERRNO_WRITE, CARDERRTEX_WRITE);
        return true;
    case CARDRW_ERR_JAM:
        self->SetError(CARDERRNO_JAM, CARDERRTEX_JAM);
        return true;
    case CARDRW_ERR_PRINTER:
        self->SetError(CARDERRNO_PRINTER, CARDERRTEX_PRINTER);
        return true;
    case CARDRW_ERR_EJECT_JAM:
    case CARDRW_ERR_SYSTEM:
    case 0xFF:
        self->SetError(CARDERRNO_SYSTEM, CARDERRTEX_SYSTEM);
        return true;
    case CARDRW_ERR_LINK:
        self->SetError(CARDERRNO_LINK, CARDERRTEX_LINK);
        return true;
    case CARDRW_OK:
        return false;
    }
    return false;
}

/* 0x20: "insert coins" step (main flow +0x10). */
struct CoinWait {
    /* Steps: wait for the panel, let the player pay or skip (CHOICE; CREDIT
     * while the coins are counted), save the card, close. NOTICE shows a
     * message (service mode, receipt test); ERROR an E5x code. */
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
    OwnX<ChoicePanel> panel;
    int state;
    float timeLeft;
    int coins;
    const char *errTex;
    int errCode;
    Own<CoinCounter> credit;
    Own<FlowPanel> msg;
    CoinWait();
    ~CoinWait();
    bool IsDone() { return state == STATE_DONE ? true : false; }
    void SetError(int code, int tex) {
        errCode = code;
        errTex = GetTextureByIdAndLang(tex, -1);
        state = STATE_ERROR;
    }
};

extern "C" {
struct InputManager;
#include "game/InputMgr.h"
}

extern "C" void CoinWait_Finish(CoinWait *self);

/* 0x30: card check / cleaning / read step (main flow +0x0C). */
struct CardRead {
    /* Steps: wait for the panel to open, clean the reader until a card goes
     * in, read it, clean and ping when it is not there, eject an unusable
     * card, then close. NOTICE shows a message (service mode) first; ERROR
     * shows an E5x code. */
    enum State {
        STATE_OPEN = 0,
        STATE_CLEANING = 1,
        STATE_READ = 2,
        STATE_CLEAN_THEN_PING = 3,
        STATE_PING = 4,
        STATE_EJECT = 5,
        STATE_FINISH = 6,
        STATE_DONE = 7,
        STATE_RETRY_OUT = 8,
        STATE_NOTICE = 9,
        STATE_ERROR = 10
    };
    unsigned char mode;
    OwnX<ChoicePanel> panel;
    int state;
    int retries;
    float timeLeft;
    Own<FlowPanel> msg;
    int next;
    unsigned char newCard;
    unsigned char readOk;
    unsigned char prompted;
    unsigned char skip;
    unsigned char pinged;
    const char *errTex;
    int errCode;
    int pingFails;
    CardRead(unsigned char mode);
    ~CardRead();
    bool IsDone() { return state == STATE_DONE ? true : false; }
    void SetError(int code, int tex) {
        errCode = code;
        errTex = GetTextureByIdAndLang(tex, -1);
        state = STATE_ERROR;
    }
    void Eject(int text) {
        state = STATE_EJECT;
        if (msg->state == FlowPanel::STATE_CLOSED) {
            msg.p->Close();
        }
        clFlowKart_SetupTextLayout(msg.p, text);
        card_eject_init();
    }
};

extern "C" {
#include "game/Sci2Card_WaitPingStatus.h"
#include "game/Sci2Card_BeginSpace.h"
#include "game/Sci2Card.h"
#include "game/Sci2Card_Status.h"
}

extern "C" void CardRead_Finish(CardRead *self);


extern "C" unsigned char CardRead_ConsumeRetry(CardRead *self);

extern "C" {
#include "game/clRom.h"
#include "game/CardRegister_KickoffArm.h"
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

/* The head of .rodata: a zero vector, then the tables of two shared headers
 * (nothing here reads them; CardCreditFlow.cpp and ContinueScene.cpp have
 * them too), then the name entry's tables. */
static const float sZeroVec[3] = { 0.0f, 0.0f, 0.0f };
#include "game/shared_param_table.h"
#include "game/popup_tables.h"
#include "game/flowcard/name_entry.hpp"

/* The two prompt sprites Draw shows under the pedal pair. */
extern "C" const KeyLabel g_flowCardPromptLabels[2] = {
    { 0x1875, 244, 450 },
    { 0x1874, 400, 450 }
};

struct SpritePair {
    OwnedSprite a;
    OwnedSprite b;
    unsigned char show;
    SpritePair() : a(new Sprite(0x4A, 1, 0)), b(new Sprite(0x74, 1, 0)) {
        Sprite *s = a.get();
        s->x = 193.0f;
        s->y = 450.0f;
        (a.get())->SetFlag(1);
        s = b.get();
        s->x = 346.0f;
        s->y = 454.0f;
        (b.get())->SetFlag(1);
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


/* CardEntry's caption layout per language, indexed by isJapanese(), which
 * is 0 in this Japanese build: [0] Japanese, [1] English. */
const float g_cardEntryCaptionScale[2] = { 0.8f, 0.65f };
const float g_cardEntryCaptionX[2] = { 340.0f, 392.0f };
const float g_cardEntryCaptionSpacing[2] = { -4.0f, -2.5f };

#include "game/flowcard/card_read.hpp"

#include "game/flowcard/coin_wait.hpp"


#include "game/flowcard/card_buy.hpp"

inline ResCtrl KeyLabel::MakeResCtrl() const {
    ResCtrl r;
    r.resId = res;
    r.Show(x, y, 1.0f);
    return r;
}

/* Draw a row of labels. A template: the target generates its one instance
 * (json-named KeyLabel_ShowList) behind every ordinary and inline function
 * and behind the class tables, in front of the MSL vector instances. */
template <class T> void ShowLabels(const T *list, int n, int layer) {
    const T *p = list;
    for (int i = 0; i < n; i++) {
        ResCtrl r = p->MakeResCtrl();
        SpriteHandle_DrawOnce(&r, layer);
        p++;
    }
}

#include "game/flowcard/card_entry.hpp"
#include "game/flowcard/string_node.hpp"
inline nsMenuUtil::clSpriteNode::~clSpriteNode() {}

clFlowCard::clFlowCard() : sprites(new SpritePair()), read(new CardRead(0)) {
    coin = 0;
    name = 0;
    print = 0;
    state = STATE_READ;
    buy = 0;
    entry = 0;
    newCard = 0;
    readOk = 0;
    SetSyncTarget(FLOW_CARD);
    next = -1;
    InitBGM();
    SetupBgSprites(0);
    SetupBgSprites(1);
    if (!IsCardValid()) {
        state = STATE_DONE;
    }
    InitRumbleController(1);
}

clFlowCard::~clFlowCard() {
    DestroyRumbleController();
    delete read;
    delete coin;
    delete name;
    delete print;
    delete buy;
    delete entry;
    if (Sci2Card_IsCardInReader() == 1) {
        CardRegister_KickoffArm();
    }
}

int clFlowCard::Update() {
    sprites->Advance();
    RumbleUpdate();
    if (state == STATE_READ) {
        CardRead_Update(read);
        if (read->IsDone() == 1) {
            newCard = read->newCard;
            readOk = read->readOk;
            delete read;
            read = 0;
            SpriteHandle_ResetAll();
            clRom_PurgeAll();
            if (ServiceValue_Get() == 1 || !ServiceEnable_Get()) {
                state = STATE_DONE;
            } else if (g_gameMode == GAMEMODE_VS) {
                state = STATE_DONE;
            } else if (readOk == 1) {
                entry = new CardEntry(0);
                state = STATE_ENTRY;
            } else if (newCard == 1) {
                buy = new CardBuy(0);
                state = STATE_BUY;
            } else if (Sci2Card_IsCardInReader() == 1) {
                print = new clFlowCardCheck();
                state = STATE_CHECK;
                sprites->show = 0;
            } else {
                coin = new CoinWait();
                state = STATE_COIN;
            }
        }
    } else if (state == STATE_BUY) {
        CardBuy_Update(buy);
        if (buy->IsDone() == 1) {
            delete buy;
            buy = 0;
            SpriteHandle_ResetAll();
            clRom_PurgeAll();
            if (Sci2Card_IsCardInReader() == 1) {
                print = new clFlowCardCheck();
                state = STATE_CHECK;
                sprites->show = 0;
            } else {
                state = STATE_DONE;
            }
        }
    } else if (state == STATE_ENTRY) {
        CardEntry_Update(entry);
        if (entry->IsDone() == 1) {
            if (entry->ok == 0) {
                newCard = 0;
            }
            delete entry;
            entry = 0;
            SpriteHandle_ResetAll();
            clRom_PurgeAll();
            if (newCard == 1) {
                buy = new CardBuy(1);
                state = STATE_BUY;
            } else if (Sci2Card_IsCardInReader() == 1) {
                print = new clFlowCardCheck();
                state = STATE_CHECK;
                sprites->show = 0;
            } else {
                state = STATE_DONE;
            }
        }
    } else if (state == STATE_COIN) {
        CoinWait_Update(coin);
        if (coin->IsDone() == 1) {
            delete coin;
            coin = 0;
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
            print = new clFlowCardCheck();
        }
    } else if (state == STATE_CHECK) {
        if (print->Update() != -1) {
            state = STATE_DONE;
        }
    }
    if (state == STATE_DONE) {
        next = FLOW_CLASS;
    }
    return next;
}

void clFlowCard::Draw() {
    SpritePair *pair = sprites.p;
    if (pair->show) {
        (pair->a.get())->Draw();
        (pair->b.get())->Draw();
        ShowLabels(g_flowCardPromptLabels, 2, 5);
    }
    if (state == STATE_READ) {
        CardRead_Draw(read);
    } else if (state == STATE_COIN) {
        CoinWait_Draw(coin);
    } else if (state == STATE_NAME) {
        name->Draw();
    } else if (state == STATE_CHECK) {
        print->Draw();
    } else if (state == STATE_BUY) {
        CardBuy_Draw(buy);
    } else if (state == STATE_ENTRY) {
        CardEntry_Draw(entry);
    }
}
