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
/* clFlowCard's .sdata2 pool stays in autodata/sdata2_806D9988.c: own_pool.py
 * refuses it (the run holds the g_flowCardKeys*Ptr pointers; docs/open_work.md),
 * so the code reads its floats and strings as externs. */
extern const float lbl_806D9A24;
extern const float lbl_806D9A28;
extern const float lbl_806D9A2C;
extern const float lbl_806D9A30;
extern const float lbl_806D9A34;
extern const float lbl_806D9A38;
extern const float lbl_806D9A3C;
extern const float lbl_806D9A40;
extern const float lbl_806D9A68;
extern const float lbl_806D9A70;
extern const float lbl_806D9A74;
extern const float lbl_806D9A78;
extern const float lbl_806D9AB0;
extern const float lbl_806D9AB8;
extern const float lbl_806D9ABC;
extern const float lbl_806D9AC0;
extern const float lbl_806D9AC4;
extern const float lbl_806D9AC8;
extern const float lbl_806D9ACC;
extern const float lbl_806D9AD4;
extern const float lbl_806D9ADC;
extern const float lbl_806D9AE0;
extern const float lbl_806D9AE8;
extern const float lbl_806D9AEC;
/* CardEntry's caption layout per language, indexed by isJapanese(), which
 * is 0 in this Japanese build: [0] Japanese, [1] English. */
extern const float g_cardEntryCaptionScale[2];
extern const float g_cardEntryCaptionX[2];
extern const float g_cardEntryCaptionSpacing[2];
extern const char lbl_806D9A44[4];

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

static inline InputState *GetInput() {
    InputState *p = g_pInputState;
    return SINGLETON_INSTANCE(p);
}

/* The stick direction and the held button. Each has a local: NameEntry::Update
 * keeps the two values in those (regalloc_patterns 98). */
static inline int InputDir() {
    int d = GetInput()->dir;
    return d;
}
static inline int InputHeld() {
    int h = GetInput()->held;
    return h;
}

static inline void SetInput(unsigned char en) {
    InputState *in = GetInput();
    in->enabled = en;
    in->held = 0;
    in->edge = 0;
}

static inline unsigned int PackColor(int r, int g, int b, int a) {
    return ((r & 0xFF) << 24) | ((g & 0xFF) << 16) | ((b & 0xFF) << 8) | (a & 0xFF);
}

static inline clTimerDisp *GetFader() {
    return g_flowCardFader ? g_flowCardFader : (g_flowCardFader = new clTimerDisp);
}

#define FADETRACK_ZERO lbl_806D9A74
#define FADETRACK_ONE lbl_806D9A34
#define FADETRACK_EXTERN_CTOR
#include "game/types/FadeTrack.h"

#define MENUNODE_FRAME_DT lbl_806D9A70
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
        rc.SetSize(lbl_806D9A24, lbl_806D9A28);                         \
        rc.Show(lbl_806D9A2C, lbl_806D9A30, lbl_806D9A34);              \
        rc.SetColor(0xFF);                                              \
        SpriteHandle_DrawOnce(&rc, 6);                                            \
        TextManager t;                                                  \
        t.SetAlign(1);                                             \
        t.font = 1;                                                     \
        t.advance = lbl_806D9A38;                                       \
        t.color = 0xFFFFFFFF;                                           \
        t.SetPos(lbl_806D9A2C, lbl_806D9A30);                    \
        t.SetTexture(GetTextureByIdAndLang(0x99, -1));         \
        t.ApplyAlign();                                                \
        TextRenderer_Draw(TextRenderer_GetInstance(), &t, 7);                              \
        t.SetPos(lbl_806D9A2C, lbl_806D9A3C);                    \
        t.SetTexture(TEX);                                     \
        t.ApplyAlign();                                                \
        TextRenderer_Draw(TextRenderer_GetInstance(), &t, 7);                              \
        if (COND) {                                                     \
            t.SetPos(lbl_806D9A2C, lbl_806D9A40);                \
            t.SetTexture(lbl_806D9A44, CODE);                         \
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
/* from clFlowCard's pool in autodata/sdata2_806D9988.c (see the note at the top) */
extern const char lbl_806D9AB4[4];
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
/* from clFlowCard's pool in autodata/sdata2_806D9988.c (see the note at the top) */
extern const float lbl_806D9A48;
extern const float lbl_806D9A98;
extern const float lbl_806D9AD0;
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


/* from clFlowCard's pool in autodata/sdata2_806D9988.c (see the note at the top) */
extern "C" const char lbl_806D9AE4[2];
struct KeyTable {
    const unsigned short *chars;
    const unsigned short *marks[2];
};
extern "C" KeyTable g_kanaMarkTables[4];

#include "game/types/KeyGroup.h"

/* 0x154: card name entry keyboard (main flow +0x14). */
/* .rodata 0x80399870..0x8039A300: the tables this TU defines, in address order. */
extern "C" {
extern char g_cardCaptionBlank[];
extern char g_cardCaptionPrice[];
extern char g_cardCaptionMake[];
extern char g_cardCaptionYes[];
extern char g_cardCaptionNo[];
extern char g_cardCaptionPlease[];
}

/* 8-aligned in the original: probably the first object of a TU */
/* element type read off the values (all small integers), not from code */
extern "C" const int clFlowCard_rodata_80399870[73] __attribute__((aligned(8))) = {
    0, 0, 0, 96, 255, 0, 200, 64,
    0, 0, 96, 255, 0, 96, 255, 0,
    96, 255, 0, 96, 255, 0, 96, 255,
    0, 96, 255, 0, 96, 255, 0, 96,
    255, 0, 96, 255, 0, 96, 255, 0,
    96, 255, 0, 96, 255, 137, 135, 134,
    136, 106, 436, 105, 141, 139, 138, 140,
    108, 437, 107, 145, 143, 142, 144, 110,
    438, 109, 149, 147, 146, 148, 112, 439,
    111
};
/* The card flow's captions as text, per screen: how many lines, the
 * caption sprite they stand for and the lines (" " when unused). Japanese,
 * then English. Nothing reads them; the sprites are drawn instead. */
struct CardFlowCaption {
    int lineCount;
    int spriteId;
    const char *line1;
    const char *line2;
};
extern "C" const CardFlowCaption g_cardFlowCaptionsJa[24] = {
    { 0, 0x1CFB, g_cardCaptionBlank, g_cardCaptionBlank },
    { 0, 0x1D05, g_cardCaptionBlank, g_cardCaptionBlank },
    { 2, 0x1CFD, "カードを", "入れてください" },
    { 1, 0x1D05, "持っていない", g_cardCaptionBlank },
    { 2, 0x1CFE, "コインを%d枚", "入れてください" },
    { 1, 0x1D05, "作らない", g_cardCaptionBlank },
    { 2, 0x1CFE, g_cardCaptionPrice, "入れてください" },
    { 1, 0x1D05, "作らない", g_cardCaptionBlank },
    { 1, 0x1CFB, g_cardCaptionMake, g_cardCaptionBlank },
    { 1, 0x1D05, "作らない", g_cardCaptionBlank },
    { 1, 0x1D03, "更新する", g_cardCaptionBlank },
    { 1, 0x1D05, "更新しない", g_cardCaptionBlank },
    { 1, 0x1D03, "書きかえる", g_cardCaptionBlank },
    { 1, 0x1D05, "書きかえない", g_cardCaptionBlank },
    { 2, 0x1D02, "コンティニュー", g_cardCaptionYes },
    { 2, 0x1D05, "コンティニュー", g_cardCaptionNo },
    { 1, 0x1D02, "対戦する", g_cardCaptionBlank },
    { 1, 0x1D05, "対戦しない", g_cardCaptionBlank },
    { 0, 0x1D01, g_cardCaptionBlank, g_cardCaptionBlank },
    { 0, 0x1D07, g_cardCaptionBlank, g_cardCaptionBlank },
    { 1, 0x1D03, "書きかえる", g_cardCaptionBlank },
    { 1, 0x1D05, "書きかえない", g_cardCaptionBlank },
    { 1, 0x1CFF, "記録する", g_cardCaptionBlank },
    { 1, 0x1D05, "記録しない", g_cardCaptionBlank },
};
extern "C" const CardFlowCaption g_cardFlowCaptionsEn[24] = {
    { 0, 0x1CFB, g_cardCaptionBlank, g_cardCaptionBlank },
    { 0, 0x1D05, g_cardCaptionBlank, g_cardCaptionBlank },
    { 2, 0x1CFD, g_cardCaptionPlease, "insert card" },
    { 0, 0x1D05, g_cardCaptionBlank, g_cardCaptionBlank },
    { 2, 0x1CFE, "Please insert", "%d coin(s)" },
    { 0, 0x1D05, g_cardCaptionBlank, g_cardCaptionBlank },
    { 2, 0x1CFE, "Please insert", "%d coin(s)" },
    { 0, 0x1D05, g_cardCaptionBlank, g_cardCaptionBlank },
    { 0, 0x1CFB, g_cardCaptionBlank, g_cardCaptionBlank },
    { 0, 0x1D05, g_cardCaptionBlank, g_cardCaptionBlank },
    { 0, 0x1D03, g_cardCaptionBlank, g_cardCaptionBlank },
    { 0, 0x1D05, g_cardCaptionBlank, g_cardCaptionBlank },
    { 0, 0x1D03, g_cardCaptionBlank, g_cardCaptionBlank },
    { 0, 0x1D05, g_cardCaptionBlank, g_cardCaptionBlank },
    { 0, 0x1D02, g_cardCaptionBlank, g_cardCaptionBlank },
    { 0, 0x1D05, g_cardCaptionBlank, g_cardCaptionBlank },
    { 0, 0x1D02, g_cardCaptionBlank, g_cardCaptionBlank },
    { 0, 0x1D05, g_cardCaptionBlank, g_cardCaptionBlank },
    { 0, 0x1D01, g_cardCaptionBlank, g_cardCaptionBlank },
    { 0, 0x1D07, g_cardCaptionBlank, g_cardCaptionBlank },
    { 0, 0x1D03, g_cardCaptionBlank, g_cardCaptionBlank },
    { 0, 0x1D05, g_cardCaptionBlank, g_cardCaptionBlank },
    { 0, 0x1CFF, g_cardCaptionBlank, g_cardCaptionBlank },
    { 0, 0x1D05, g_cardCaptionBlank, g_cardCaptionBlank },
};
/* The default card names, per character: katakana for this build, then the
 * full-width Latin ones isJapanese() picks elsewhere. */
extern "C" {
extern const char lbl_806D99B4[];
extern const char lbl_806D99BC[];
extern const char lbl_806D99C4[];
extern const char lbl_806D99CC[];
extern const char lbl_806D99D4[];
extern const char lbl_806D99DC[];
extern const char lbl_806D99E4[];
const unsigned short *g_defaultCharaNamesJa[13] = {
    (const unsigned short *)lbl_806D99B4,
    (const unsigned short *)"ルイージ",
    (const unsigned short *)lbl_806D99BC,
    (const unsigned short *)lbl_806D99C4,
    (const unsigned short *)lbl_806D99CC,
    (const unsigned short *)"キノピオ",
    (const unsigned short *)"ドンキー",
    (const unsigned short *)"ヨッシー",
    (const unsigned short *)"パックマン",
    (const unsigned short *)"ミズパック",
    (const unsigned short *)"アカベイ",
    (const unsigned short *)"ワルイージ",
    (const unsigned short *)"まめっち",
};
const unsigned short *g_defaultCharaNamesEn[13] = {
    (const unsigned short *)"ＭＡＲＩＯ",
    (const unsigned short *)"ＬＵＩＧＩ",
    (const unsigned short *)"ＷＡＲＩＯ",
    (const unsigned short *)"ＰＥＡＣＨ",
    (const unsigned short *)"ＫＩＮＧ",
    (const unsigned short *)"ＴＯＡＤ",
    (const unsigned short *)lbl_806D99D4,
    (const unsigned short *)"ＹＯＳＨＩ",
    (const unsigned short *)lbl_806D99DC,
    (const unsigned short *)"Ｍｓ．Ｐ",
    (const unsigned short *)lbl_806D99E4,
    (const unsigned short *)"ＷＡＬＵ",
    (const unsigned short *)"ＭＡＭＥ",
};
}
extern "C" const int g_keyboardPageKeySprites[4] = {
    6421, 6413, 6415, 6414
};
extern "C" const int g_keyboardPageTargets[4][3] = {
    { 1, 2, 3 },
    { 0, 2, 3 },
    { 0, 1, 3 },
    { 0, 1, 2 }
};
/* decl: KeyGroup */
/* KeyGroup of clFlowCard_Update.cpp */
extern "C" const KeyGroup g_keyboardDefaultGroups[5] = {
    { { { 92, 388, 0x1909 }, { 92, 388, 0x190A } }, { 92, 388 }, 0x190D, { 0, 1, 2, 100 } },
    { { { 188, 388, 0x1909 }, { 188, 388, 0x190A } }, { 188, 388 }, 0x190F, { 3, 4, 100, 100 } },
    { { { 284, 388, 0x1909 }, { 284, 388, 0x190A } }, { 284, 388 }, 0x190E, { 5, 6, 7, 100 } },
    { { { 395, 388, 0x1909 }, { 395, 388, 0x190A } }, { 395, 388 }, 0x1910, { 8, 9, 10, 100 } },
    { { { 521, 388, 0x190B }, { 521, 388, 0x190C } }, { 521, 388 }, 0x1911, { 11, 12, 13, 14 } }
};
extern "C" const char g_flowCardKeysHiragana[120] = "あいうえおかきくけこさしすせそたちつてとなにぬねのはひふへほまみむめもやゆよ゛°らりるれろわをんっ　ぁぃぅぇぉゃゅょー";
extern "C" const char g_flowCardKeysHiraganaDakuten[120] = "　　　　　がぎぐげござじずぜぞだぢづでど　　　　　ばびぶべぼ　　　　　　　　　　　　　　　　　　　　　　　　　　　　　";
extern "C" const char g_flowCardKeysHiraganaHandakuten[120] = "　　　　　　　　　　　　　　　　　　　　　　　　　ぱぴぷぺぽ　　　　　　　　　　　　　　　　　　　　　　　　　　　　　";
extern "C" const char g_flowCardKeysKatakana[120] = "アイウエオカキクケコサシスセソタチツテトナニヌネノハヒフヘホマミムメモヤユヨ゛°ラリルレロワヲンッ　ァィゥェォャュョー";
extern "C" const char g_flowCardKeysKatakanaDakuten[120] = "　　　　　ガギグゲゴザジズゼゾダヂヅデド　　　　　バビブベボ　　　　　　　　　　　　　　　　　　　　　　　　　　　　　";
extern "C" const char g_flowCardKeysKatakanaHandakuten[120] = "　　　　　　　　　　　　　　　　　　　　　　　　　パピプペポ　　　　　　　　　　　　　　　　　　　　　　　　　　　　　";
extern "C" const char g_flowCardKeysUpper[120] = "ＡＢＣＤＥＦＧＨＩＪＫＬＭＮＯＰＱＲＳＴＵＶＷＸＹＺ！？＆＠１２３４５６７８９０（）＜＞＾＋ー×÷＝／＼＿．・；：＊◇";
extern "C" const char g_flowCardKeysLower[120] = "ａｂｃｄｅｆｇｈｉｊｋｌｍｎｏｐｑｒｓｔｕｖｗｘｙｚ！？＆＠１２３４５６７８９０（）＜＞＾＋ー×÷＝／＼＿．・；：＊◇";
/* The two prompt sprites Draw shows under the pedal pair. */
extern "C" const KeyLabel g_flowCardPromptLabels[2] = {
    { 0x1875, 244, 450 },
    { 0x1874, 400, 450 }
};

static inline int FindCol(const KeyGroup &kg, int dir) {
    if (dir == 0) {
        return -1;
    }
    if (dir < 0) {
        for (int i = 0; i < 4; i++) {
            if (kg.cols[i] != 100) {
                return kg.cols[i];
            }
        }
    } else if (dir > 0) {
        for (int i = 3; i > 0; i--) {
            if (kg.cols[i] != 100) {
                return kg.cols[i];
            }
        }
    }
    return -1;
}

static inline int PickCol(const KeyGroup &kg, const int &col) {
    for (int i = 0; i < 4; i++) {
        if (kg.cols[i] == col) {
            return col;
        }
    }
    return kg.cols[0];
}

#include "game/types/KeyBoard.h"

typedef nsMenuUtil::clSpriteNode ResNode;

#include "game/types/NameEntry.h"

struct SpritePair {
    OwnedSprite a;
    OwnedSprite b;
    unsigned char show;
    SpritePair() : a(new Sprite(0x4A, 1, 0)), b(new Sprite(0x74, 1, 0)) {
        Sprite *s = a.get();
        s->x = lbl_806D9ACC;
        s->y = lbl_806D9A48;
        (a.get())->SetFlag(1);
        s = b.get();
        s->x = lbl_806D9AD0;
        s->y = lbl_806D9A98;
        (b.get())->SetFlag(1);
    }
    void Advance() {
        (a.get())->AdvanceAnim(lbl_806D9A70);
        (b.get())->AdvanceAnim(lbl_806D9A70);
    }
};

#include "game/types/clFlowProcess.h"
class clFlowCCInterface;
struct SpritePairOwner;
#include "game/types/clFlowCardCheck.h"
#include "game/BootDispatcher.h"


static inline int IsAsciiKeyboard() {
    return isJapanese() == 0 ? 1 : 0;
}


extern "C" {
/* from clFlowCard's pool in autodata/sdata2_806D9988.c (see the note at the top) */
extern const float lbl_806D9A7C;
extern const float lbl_806D9A80;
extern const float lbl_806D9A84;
extern const float lbl_806D9A88;
extern const float lbl_806D9A8C;
extern const float lbl_806D9A90;
extern const float lbl_806D9A94;
extern const float lbl_806D9A9C;
extern const float lbl_806D9AA0;
extern const float lbl_806D9AA4;
extern const float lbl_806D9AA8;
extern const float lbl_806D9AAC;
}


struct KanaOut {
    unsigned short c;
};

static inline int ConvertKana(unsigned short prev, unsigned short ch, void *out) {
    int type = -1;
    if (ch == 0x814A) {
        type = 0;
    }
    if (ch == 0x818B) {
        type = 1;
    }
    if (prev == 0x8162 && type < 0) {
        *(unsigned short *)out = ch;
        return 1;
    }
    if (type < 0) {
        *(unsigned short *)out = ch;
        return 1;
    }
    for (int t = 0; t < 4; t++) {
        for (int i = 0; i < 60; i++) {
            if (prev == SJIS_WORD(&g_kanaMarkTables[t].chars[i]) && SJIS_WORD(&g_kanaMarkTables[t].marks[type][i]) != 0x8140) {
                *(unsigned short *)out = SJIS_WORD(&g_kanaMarkTables[t].marks[type][i]);
                return 0;
            }
        }
    }
    return -1;
}

#include "game/GlyphLookup.h"
extern "C" {
/* from clFlowCard's pool in autodata/sdata2_806D9988.c (see the note at the top) */
extern const float lbl_806D9A4C;
/* SDK, C library and runtime prototypes: this unit cannot include the dolphin
 * or MSL headers (they clash with the game's Vec/Mtx types or are not on its
 * include path), and no shared game header declares these. */
double sin(double x);
}

static inline float CardSinF(float x) {
    return sin(x);
}

static inline void DrawKeyGroup(KeyBoard &board, int g) {
    int res;
    if (g < 3) {
        res = g_keyboardPageKeySprites[g_keyboardPageTargets[board.page][g]];
    } else {
        res = g + 0x190D;
    }
    int sel = g == board.group ? 1 : 0;
    KeyGroup &kg = board.groups.at(g);
    int n = (bool)sel == true ? 1 : 0;
    {
        ResCtrl rc;
        rc.resId = kg.img[n].res;
        rc.Show(kg.img[n].x, kg.img[n].y, lbl_806D9A34);
        SpriteHandle_DrawOnce(&rc, 7);
    }
    {
        ResCtrl lc;
        lc.resId = res;
        lc.Show(kg.label.x, kg.label.y, lbl_806D9A34);
        SpriteHandle_DrawOnce(&lc, 7);
    }
}

static inline void DrawKeyGroups(KeyBoard &board) {
    int g = 0;
    if (board.ascii == 0) {
        g = 2;
    }
    for (; (unsigned long)g < (unsigned long)board.groups.size(); g++) {
        DrawKeyGroup(board, g);
    }
}

#include "game/UISeHelpers.h"
extern "C" {
/* The game library copies 16-bit code units on every host. Keep its C symbol
 * separate from the host CRT's wchar_t overload in this C++ file. */
#ifdef __MWERKS__
#define CopyCardWide wcsncpy
/* MSL's wcsncpy (its <wchar.h> is not on the game units' include path) */
unsigned short *CopyCardWide(unsigned short *dst, const unsigned short *src, size_t n);
#elif defined(_MSC_VER) && !defined(__clang__)
#if defined(_M_IX86)
#pragma comment(linker, "/alternatename:_CopyCardWide=_wcsncpy")
#else
#pragma comment(linker, "/alternatename:CopyCardWide=wcsncpy")
#endif
#else
#define CARD_SYMBOL_TEXT_(x) #x
#define CARD_SYMBOL_TEXT(x) CARD_SYMBOL_TEXT_(x)
/* the same function bound to the host CRT's wcsncpy symbol */
unsigned short *CopyCardWide(unsigned short *dst, const unsigned short *src, size_t n)
    __asm__(CARD_SYMBOL_TEXT(__USER_LABEL_PREFIX__) "wcsncpy");
#undef CARD_SYMBOL_TEXT
#undef CARD_SYMBOL_TEXT_
#endif
}

#include "game/ChoicePanelInline.h"

/* The keyboard tables. Their initializers read pointer objects of other
 * units, so the compiler initializes them at start-up: the unit's static
 * initializer (__sinit_clFlowCard_cpp, json-named KanaMarkTables_Init). */
extern "C" {
extern const unsigned short *const g_flowCardKeysHiraganaPtr;
extern const unsigned short *const g_flowCardKeysHiraganaDakutenPtr;
extern const unsigned short *const g_flowCardKeysHiraganaHandakutenPtr;
extern const unsigned short *const g_flowCardKeysKatakanaPtr;
extern const unsigned short *const g_flowCardKeysKatakanaDakutenPtr;
extern const unsigned short *const g_flowCardKeysKatakanaHandakutenPtr;
extern const unsigned short *const g_flowCardKeysUpperPtr;
extern const unsigned short *const g_flowCardKeysLowerPtr;
const unsigned short *g_flowCardKeysUpperDakutenPtr = g_flowCardKeysUpperPtr;
const unsigned short *g_flowCardKeysUpperHandakutenPtr = g_flowCardKeysUpperPtr;
const unsigned short *g_flowCardKeysLowerDakutenPtr = g_flowCardKeysLowerPtr;
const unsigned short *g_flowCardKeysLowerHandakutenPtr = g_flowCardKeysLowerPtr;
KeyTable g_kanaMarkTables[4] = {
    { g_flowCardKeysHiraganaPtr, { g_flowCardKeysHiraganaDakutenPtr, g_flowCardKeysHiraganaHandakutenPtr } },
    { g_flowCardKeysKatakanaPtr, { g_flowCardKeysKatakanaDakutenPtr, g_flowCardKeysKatakanaHandakutenPtr } },
    { g_flowCardKeysUpperPtr, { g_flowCardKeysUpperPtr, g_flowCardKeysUpperPtr } },
    { g_flowCardKeysLowerPtr, { g_flowCardKeysLowerPtr, g_flowCardKeysLowerPtr } },
};
}

#include "game/flowcard/card_read.hpp"

#include "game/flowcard/coin_wait.hpp"


#include "game/flowcard/name_entry.hpp"

#include "game/flowcard/card_buy.hpp"




inline ResCtrl KeyLabel::MakeResCtrl() const {
    ResCtrl r;
    r.resId = res;
    r.Show(x, y, lbl_806D9A34);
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
