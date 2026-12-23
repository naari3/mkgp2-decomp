#include "game/clFlow.h"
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

void *operator new(size_t size);
void operator delete(void *p) throw();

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

#include "game/types/clFlowCard.h"

#include "game/flowcard/own.hpp"

struct SpritePair;
struct CoinCounter;
struct FlowPanel;
struct ChoicePanel;

struct ResultPopupText;
#define CHOICEPANEL_SPRITE_LIST std::vector<Sprite *>
#define CHOICEPANEL_TEXT_LIST std::vector<ResultPopupText *>
#include "game/types/SpriteHolder.h"
#define CHOICEPANEL_PART SpriteHolder
#include "game/types/ChoicePanel.h"

#include "game/types/FlowPanel.h"

#include "game/types/CoinCounter.h"

#include "game/types/clTimerDisp.h"

extern "C" {
extern InputState *g_pInputState;
extern clTimerDisp *g_flowCardFader;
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
extern char g_playerDataBackup[];
extern PlayerData g_playerData;

void DebugPrintf(const char *fmt, ...);
void SpriteHandle_DrawAllLayersThunk2(void);
void *TextRenderer_GetInstance(void);
void TextRenderer_Draw(void *mgr, void *t, int layer);
void TexMgr_ApplyAlign(void *t);
void TexMgr_SetAlign(void *t, int mode);
void TexMgr_SetTextureW(void *t, const char *s, ...);
void TexMgr_SetScale(void *t, float sx, float sy);
void TexMgr_SetPos(void *t, float x, float y);
void TexMgr_SetTexture(void *t, const char *s, ...);
const char *GetTextureByIdAndLang(int id, int lang);

void ChoicePanel_Update(ChoicePanel *p, int dir, bool press);
void FlowPanel_SetLayer(FlowPanel *w, int a);
void clFlowKart_SetupTextLayout(FlowPanel *w, int kind);
void FlowPanel_Close(FlowPanel *w);
void FlowPanel_Draw(FlowPanel *w);
void FlowPanel_Update(FlowPanel *w, bool held);
void CoinCounter_Update(CoinCounter *v);
void CoinCounter_Draw(CoinCounter *v);
void CoinCounter_Show(CoinCounter *v);
void clTimerDisp_Draw(clTimerDisp *f);
void clTimerDisp_SetTime(clTimerDisp *f, float b);
void *ItemDisplay_GetOrCreate(void);
void ItemDisplay_Hide(void *d);
void ItemDisplay_Draw(void *d);
void ItemDisplay_Update(void *d);
void ItemDisplay_Start(void *d, int id);

void PlayerData_Reset(void *p, int a);
unsigned char PlayerData_HasItem(void *pd, int id, int a);
void PlayerData_ResetForFlow(void);
void PlayStats_IncCardRewrite(void);

unsigned char card_eject_state_machine(void);
void card_eject_init(void);
unsigned char card_rw_kick_state_machine(void);
int Sci2Card_GetPrintErrorCode(void);
unsigned char Sci2Card_IsCardInReader(void);
unsigned char Sci2Card_GetReceiptTestFlag(void);
int Sci2Card_GetUnpackStatusCode(void);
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
        rc.mode = 2;                                                    \
        rc.SetSize(lbl_806D9A24, lbl_806D9A28);                         \
        rc.Show(lbl_806D9A2C, lbl_806D9A30, lbl_806D9A34);              \
        rc.SetColor(0xFF);                                              \
        SpriteHandle_DrawOnce(&rc, 6);                                            \
        TextManager t;                                                  \
        TexMgr_SetAlign(&t, 1);                                             \
        t.font = 1;                                                     \
        t.advance = lbl_806D9A38;                                       \
        t.color = 0xFFFFFFFF;                                           \
        TexMgr_SetPos(&t, lbl_806D9A2C, lbl_806D9A30);                    \
        TexMgr_SetTexture(&t, GetTextureByIdAndLang(0x99, -1));         \
        TexMgr_ApplyAlign(&t);                                                \
        TextRenderer_Draw(TextRenderer_GetInstance(), &t, 7);                              \
        TexMgr_SetPos(&t, lbl_806D9A2C, lbl_806D9A3C);                    \
        TexMgr_SetTexture(&t, TEX);                                     \
        TexMgr_ApplyAlign(&t);                                                \
        TextRenderer_Draw(TextRenderer_GetInstance(), &t, 7);                              \
        if (COND) {                                                     \
            TexMgr_SetPos(&t, lbl_806D9A2C, lbl_806D9A40);                \
            TexMgr_SetTexture(&t, lbl_806D9A44, CODE);                         \
            TexMgr_ApplyAlign(&t);                                            \
            TextRenderer_Draw(TextRenderer_GetInstance(), &t, 7);                          \
        }                                                               \
    }

/* 0x30: "insert your card" step (main flow +0x24). */
struct CardEntry {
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
    bool IsDone() { return state == 5 ? true : false; }
    void SetError(int code, int tex) {
        errCode = code;
        errTex = GetTextureByIdAndLang(tex, -1);
        state = 7;
    }
};

extern "C" {
void CardEntry_Update(CardEntry *self);
void CardEntry_TickEject(CardEntry *self);
void CardEntry_Finish(CardEntry *self);
void CardEntry_TickAccepted(CardEntry *self);
void CardEntry_TickChoice(CardEntry *self);
void CardEntry_TickPanelOpen(CardEntry *self);
}

extern "C" void CardEntry_Update(CardEntry *self);

extern "C" void CardEntry_TickEject(CardEntry *self);

extern "C" void CardEntry_Finish(CardEntry *self);

extern "C" void CardEntry_TickAccepted(CardEntry *self);

extern "C" void CardEntry_TickChoice(CardEntry *self);

extern "C" void CardEntry_TickPanelOpen(CardEntry *self);

/* 0x24: "buy a new card" step (main flow +0x20). */
struct CardBuy {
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
    bool IsDone() { return state == 6 ? true : false; }
    void SetError(int code, int tex) {
        errCode = code;
        errTex = GetTextureByIdAndLang(tex, -1);
        state = 8;
    }
};

extern "C" {
extern const char lbl_806D9AB4[4];
extern signed char g_flowHintFade;
int CreditMgr_GetCoinCount(int a, int b);
int CreditMgr_GetCreditCount(int slot);
void CreditMgr_SetActiveSlot(int slot);
void CreditMgr_TryConfirmPlay(int slot);
void card_save_trigger(int a);
unsigned char CardSave_Tick(void);
int CardRW_GetSubState(void);
int card_rw_get_substate(void);
unsigned char card_rw_state_machine(void);
void CardBuy_TickEject(CardBuy *self);
void CardBuy_Finish(CardBuy *self);
void CardBuy_TickRewrite(CardBuy *self);
void CardBuy_TickCreate(CardBuy *self);
void CardBuy_TickChoice(CardBuy *self);
}

extern "C" void CardBuy_Update(CardBuy *self);

extern "C" void CardBuy_TickEject(CardBuy *self);

extern "C" void CardBuy_Finish(CardBuy *self);

static inline bool CardBuy_RWError(CardBuy *self) {
    switch (Sci2Card_GetPrintErrorCode()) {
    case 0x66:
        self->SetError(0x34, 0x9D);
        return true;
    case 0x68:
        self->SetError(0x35, 0x9A);
        return true;
    case 0x69:
        self->SetError(0x36, 0x9E);
        return true;
    case 0x64:
    case 0x6A:
    case 0xFF:
        self->SetError(0x37, 0x9C);
        return true;
    case 0x65:
        self->SetError(0x33, 0x9B);
        return true;
    case 1:
        return false;
    }
    return false;
}

extern "C" void CardBuy_TickRewrite(CardBuy *self);

extern "C" void CardBuy_TickCreate(CardBuy *self);

extern "C" void CardBuy_TickChoice(CardBuy *self);

/* 0x20: "insert coins" step (main flow +0x10). */
struct CoinWait {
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
    bool IsDone() { return state == 5 ? true : false; }
    void SetError(int code, int tex) {
        errCode = code;
        errTex = GetTextureByIdAndLang(tex, -1);
        state = 8;
    }
};

extern "C" {
extern int g_gameMode;
void *GetInputManager(void);
void *InputMgr_GetPlayer(void *mgr, int idx);
void CoinWait_Finish(CoinWait *self);
void CoinWait_TickCardSave(CoinWait *self);
void CoinWait_TickChoice(CoinWait *self);
void CoinWait_TickPanelOpen(CoinWait *self);
void CoinWait_ShowReceiptTest(CoinWait *self);
}

extern "C" void CoinWait_TickFinish(CoinWait *self);

extern "C" void CoinWait_Update(CoinWait *self);

extern "C" void CoinWait_Finish(CoinWait *self);

extern "C" void CoinWait_TickCardSave(CoinWait *self);

extern "C" void CoinWait_TickChoice(CoinWait *self);

extern "C" void CoinWait_TickPanelOpen(CoinWait *self);

extern "C" void CoinWait_ShowReceiptTest(CoinWait *self);

/* 0x30: card check / cleaning / read step (main flow +0x0C). */
struct CardRead {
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
    bool IsDone() { return state == 7 ? true : false; }
    void SetError(int code, int tex) {
        errCode = code;
        errTex = GetTextureByIdAndLang(tex, -1);
        state = 10;
    }
    void Eject(int text) {
        state = 5;
        if (msg->state == 0) {
            FlowPanel_Close(msg.p);
        }
        clFlowKart_SetupTextLayout(msg.p, text);
        card_eject_init();
    }
};

extern "C" {
extern unsigned char g_cardUse;
unsigned char card_cleaning_state_machine(void);
void card_send_cleaning_cmd_init(void);
void card_send_ping_cmd_init(void);
void card_send_read_cmd_init(void);
unsigned char card_ping_state_machine(void);
unsigned char card_read_tick(void);
unsigned char Sci2Card_WaitPingStatus(void);
void Sci2Card_ResetRetryAndStatus(void);
void Sci2Card_BeginSpace(void);
void *Sci2Card_Singleton_Get(void);
unsigned char Sci2Card_IsStatus1OneTwoThree(void *c);
void CardRead_TickRetryOut(CardRead *self);
void CardRead_Finish(CardRead *self);
void CardRead_TickEject(CardRead *self);
unsigned char CardRead_ConsumeRetry(CardRead *self);
void CardRead_TickCleanThenPing(CardRead *self);
void CardRead_TickPing(CardRead *self);
void CardRead_TickRead(CardRead *self);
void CardRead_TickCleaning(CardRead *self);
}

extern "C" void CardRead_Update(CardRead *self);

extern "C" void CardRead_TickRetryOut(CardRead *self);

extern "C" void CardRead_Finish(CardRead *self);

extern "C" void CardRead_TickEject(CardRead *self);

extern "C" unsigned char CardRead_ConsumeRetry(CardRead *self);

extern "C" void CardRead_TickCleanThenPing(CardRead *self);

extern "C" void CardRead_TickPing(CardRead *self);

extern "C" void CardRead_TickRead(CardRead *self);

extern "C" void CardRead_TickCleaning(CardRead *self);

extern "C" {
extern const float lbl_806D9A48;
extern const float lbl_806D9A98;
extern const float lbl_806D9AD0;
void SpriteHandle_ResetAll(void);
void clRom_PurgeAll(void);
void CardRegister_KickoffArm(void);
void SetSyncTarget(int t);
unsigned char IsCardValid(void);
}

struct NameEntry;

/* --- the card flow itself --- */

struct KeyLabel {
    int res;
    int x;
    int y;
};

extern "C" int Glyph_GetLargeResource(unsigned short code);

/* One key of the name entry keyboard (0x20). */
struct NameKey {
    short x;
    short y;
    unsigned short code;
    int res;
    int lit;
    char pad10[4];
    unsigned char blink;
    unsigned char sel;
    float t;
    float t2;
    void Select() {
        lit = 1;
        blink = 0;
        sel = 1;
        t = lbl_806D9A74;
    }
    void Deselect() {
        lit = 0;
        sel = 0;
    }
    NameKey(short px, short py, unsigned short c) : x(px), y(py), code(c), res(0x2B00), lit(0) {
        blink = 1;
        sel = 0;
        t = lbl_806D9A74;
        t2 = lbl_806D9A74;
        if (code == 9) {
            res = 0x2B00;
        } else if (code == 0x8140) {
            res = 0x1912;
        } else {
            res = Glyph_GetLargeResource(code);
        }
    }
};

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
extern char lbl_806D9988[];
extern char lbl_806D998C[];
extern char lbl_806D9994[];
extern char lbl_806D999C[];
extern char lbl_806D99A4[];
extern char lbl_806D99AC[];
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
    { 0, 0x1CFB, lbl_806D9988, lbl_806D9988 },
    { 0, 0x1D05, lbl_806D9988, lbl_806D9988 },
    { 2, 0x1CFD, "カードを", "入れてください" },
    { 1, 0x1D05, "持っていない", lbl_806D9988 },
    { 2, 0x1CFE, "コインを%d枚", "入れてください" },
    { 1, 0x1D05, "作らない", lbl_806D9988 },
    { 2, 0x1CFE, lbl_806D998C, "入れてください" },
    { 1, 0x1D05, "作らない", lbl_806D9988 },
    { 1, 0x1CFB, lbl_806D9994, lbl_806D9988 },
    { 1, 0x1D05, "作らない", lbl_806D9988 },
    { 1, 0x1D03, "更新する", lbl_806D9988 },
    { 1, 0x1D05, "更新しない", lbl_806D9988 },
    { 1, 0x1D03, "書きかえる", lbl_806D9988 },
    { 1, 0x1D05, "書きかえない", lbl_806D9988 },
    { 2, 0x1D02, "コンティニュー", lbl_806D999C },
    { 2, 0x1D05, "コンティニュー", lbl_806D99A4 },
    { 1, 0x1D02, "対戦する", lbl_806D9988 },
    { 1, 0x1D05, "対戦しない", lbl_806D9988 },
    { 0, 0x1D01, lbl_806D9988, lbl_806D9988 },
    { 0, 0x1D07, lbl_806D9988, lbl_806D9988 },
    { 1, 0x1D03, "書きかえる", lbl_806D9988 },
    { 1, 0x1D05, "書きかえない", lbl_806D9988 },
    { 1, 0x1CFF, "記録する", lbl_806D9988 },
    { 1, 0x1D05, "記録しない", lbl_806D9988 },
};
extern "C" const CardFlowCaption g_cardFlowCaptionsEn[24] = {
    { 0, 0x1CFB, lbl_806D9988, lbl_806D9988 },
    { 0, 0x1D05, lbl_806D9988, lbl_806D9988 },
    { 2, 0x1CFD, lbl_806D99AC, "insert card" },
    { 0, 0x1D05, lbl_806D9988, lbl_806D9988 },
    { 2, 0x1CFE, "Please insert", "%d coin(s)" },
    { 0, 0x1D05, lbl_806D9988, lbl_806D9988 },
    { 2, 0x1CFE, "Please insert", "%d coin(s)" },
    { 0, 0x1D05, lbl_806D9988, lbl_806D9988 },
    { 0, 0x1CFB, lbl_806D9988, lbl_806D9988 },
    { 0, 0x1D05, lbl_806D9988, lbl_806D9988 },
    { 0, 0x1D03, lbl_806D9988, lbl_806D9988 },
    { 0, 0x1D05, lbl_806D9988, lbl_806D9988 },
    { 0, 0x1D03, lbl_806D9988, lbl_806D9988 },
    { 0, 0x1D05, lbl_806D9988, lbl_806D9988 },
    { 0, 0x1D02, lbl_806D9988, lbl_806D9988 },
    { 0, 0x1D05, lbl_806D9988, lbl_806D9988 },
    { 0, 0x1D02, lbl_806D9988, lbl_806D9988 },
    { 0, 0x1D05, lbl_806D9988, lbl_806D9988 },
    { 0, 0x1D01, lbl_806D9988, lbl_806D9988 },
    { 0, 0x1D07, lbl_806D9988, lbl_806D9988 },
    { 0, 0x1D03, lbl_806D9988, lbl_806D9988 },
    { 0, 0x1D05, lbl_806D9988, lbl_806D9988 },
    { 0, 0x1CFF, lbl_806D9988, lbl_806D9988 },
    { 0, 0x1D05, lbl_806D9988, lbl_806D9988 },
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

static inline unsigned int ReadNameCharacter(const void *buffer, unsigned long i) {
    int offset = (i + 1) * sizeof(unsigned short);
    return *(const unsigned short *)((const char *)buffer + offset);
}

struct NameBuf {
    unsigned short c[8];
    int pos;
    bool Add(unsigned short ch);
    unsigned int Get(unsigned long i) { return ReadNameCharacter(this, i); }
    void Back() {
        if (pos > 0) {
            c[pos + 1] = 0x8162;
            pos--;
        } else if (pos == 0) {
            c[1] = 0x8162;
        }
    }
    NameBuf() {
        pos = 0;
        c[7] = 0;
        for (int i = 0; i < 7; i++) {
            c[i] = 0x8162;
        }
    }
};

typedef nsMenuUtil::clSpriteNode ResNode;

struct NameEntry {
    KeyBoard board;
    NameBuf name;
    unsigned char started;
    OwnedSprite frame;
    NameKey *keys[4][15];
    int state;
    int mode;
    int col;
    int row;
    float timeLeft;
    std::vector<FadeObj *> nodes;
    NameEntry(int ascii);
    void BuildKeys();
    void Draw();
    void DrawKeys();
    void Commit();
    void Update();
    ~NameEntry() {
        for (std::vector<FadeObj *>::iterator it = nodes.begin(); it != nodes.end(); it++) {
            delete *it;
        }
        for (int i = 0; i < 4; i++) {
            for (int j = 0; j < 15; j++) {
                delete keys[i][j];
            }
        }
        SetInput(0);
        if (g_flowCardFader != 0) {
            delete g_flowCardFader;
            g_flowCardFader = 0;
        }
        SetRumbleOutput(0, 0);
        SetRumbleOutput(1, 0);
    }
    bool IsDone() { return state == 5 ? true : false; }
};

struct SpritePair {
    OwnedSprite a;
    OwnedSprite b;
    unsigned char show;
    SpritePair() : a(new Sprite(0x4A, 1, 0)), b(new Sprite(0x74, 1, 0)) {
        Sprite *s = a.get();
        s->x = lbl_806D9ACC;
        s->y = lbl_806D9A48;
        SpriteAnim_SetFlag(a.get(), 1);
        s = b.get();
        s->x = lbl_806D9AD0;
        s->y = lbl_806D9A98;
        SpriteAnim_SetFlag(b.get(), 1);
    }
    void Advance() {
        Sprite_AdvanceAnim(a.get(), lbl_806D9A70);
        Sprite_AdvanceAnim(b.get(), lbl_806D9A70);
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

extern "C" inline ResCtrl KeyLabel_MakeResCtrl(const KeyLabel *k);

extern "C" {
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

extern "C" {
extern const float lbl_806D9A4C;
int Glyph_GetAltResource(unsigned short ch);
void ResCtrl_Clear(ResCtrl *rc);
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

extern "C" {
extern int g_characterId;
/* The game library copies 16-bit code units on every host. Keep its C symbol
 * separate from the host CRT's wchar_t overload in this C++ file. */
#ifdef __MWERKS__
#define CopyCardWide wcsncpy
unsigned short *CopyCardWide(unsigned short *dst, const unsigned short *src, size_t n);
#elif defined(_MSC_VER) && !defined(__clang__)
unsigned short *CopyCardWide(unsigned short *dst, const unsigned short *src, size_t n);
#if defined(_M_IX86)
#pragma comment(linker, "/alternatename:_CopyCardWide=_wcsncpy")
#else
#pragma comment(linker, "/alternatename:CopyCardWide=wcsncpy")
#endif
#else
#define CARD_SYMBOL_TEXT_(x) #x
#define CARD_SYMBOL_TEXT(x) CARD_SYMBOL_TEXT_(x)
unsigned short *CopyCardWide(unsigned short *dst, const unsigned short *src, size_t n)
    __asm__(CARD_SYMBOL_TEXT(__USER_LABEL_PREFIX__) "wcsncpy");
#undef CARD_SYMBOL_TEXT
#undef CARD_SYMBOL_TEXT_
#endif
unsigned char NameCheck_CardName(const unsigned short *name);
void UiSE_NameRejected(void);
}

#include "game/ChoicePanelInline.h"
extern "C" void UiSE_Backspace(void);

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
const unsigned short *clFlowCard_bss_806D1860 = g_flowCardKeysUpperPtr;
const unsigned short *clFlowCard_bss_806D1864 = g_flowCardKeysUpperPtr;
const unsigned short *clFlowCard_bss_806D1868 = g_flowCardKeysLowerPtr;
const unsigned short *clFlowCard_bss_806D186C = g_flowCardKeysLowerPtr;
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




extern "C" inline ResCtrl KeyLabel_MakeResCtrl(const KeyLabel *k) {
    ResCtrl r;
    r.resId = k->res;
    r.Show(k->x, k->y, lbl_806D9A34);
    return r;
}

/* Draw a row of labels. A template: the target generates its one instance
 * (json-named KeyLabel_ShowList) behind every ordinary and inline function
 * and behind the class tables, in front of the MSL vector instances. */
template <class T> void ShowLabels(const T *list, int n, int layer) {
    const T *p = list;
    for (int i = 0; i < n; i++) {
        ResCtrl r = KeyLabel_MakeResCtrl(p);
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
    state = 0;
    buy = 0;
    entry = 0;
    newCard = 0;
    readOk = 0;
    SetSyncTarget(9);
    next = -1;
    InitBGM();
    SetupBgSprites(0);
    SetupBgSprites(1);
    if (!IsCardValid()) {
        state = 6;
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
    if (state == 0) {
        CardRead_Update(read);
        if (read->IsDone() == 1) {
            newCard = read->newCard;
            readOk = read->readOk;
            delete read;
            read = 0;
            SpriteHandle_ResetAll();
            clRom_PurgeAll();
            if (ServiceValue_Get() == 1 || !ServiceEnable_Get()) {
                state = 6;
            } else if (g_gameMode == 2) {
                state = 6;
            } else if (readOk == 1) {
                entry = new CardEntry(0);
                state = 5;
            } else if (newCard == 1) {
                buy = new CardBuy(0);
                state = 4;
            } else if (Sci2Card_IsCardInReader() == 1) {
                print = new clFlowCardCheck();
                state = 3;
                sprites->show = 0;
            } else {
                coin = new CoinWait();
                state = 1;
            }
        }
    } else if (state == 4) {
        CardBuy_Update(buy);
        if (buy->IsDone() == 1) {
            delete buy;
            buy = 0;
            SpriteHandle_ResetAll();
            clRom_PurgeAll();
            if (Sci2Card_IsCardInReader() == 1) {
                print = new clFlowCardCheck();
                state = 3;
                sprites->show = 0;
            } else {
                state = 6;
            }
        }
    } else if (state == 5) {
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
                state = 4;
            } else if (Sci2Card_IsCardInReader() == 1) {
                print = new clFlowCardCheck();
                state = 3;
                sprites->show = 0;
            } else {
                state = 6;
            }
        }
    } else if (state == 1) {
        CoinWait_Update(coin);
        if (coin->IsDone() == 1) {
            delete coin;
            coin = 0;
            SpriteHandle_ResetAll();
            clRom_PurgeAll();
            if (Sci2Card_GetUnpackStatusCode() == 1) {
                name = new NameEntry(IsAsciiKeyboard());
                sprites->show = 0;
                state = 2;
            } else {
                state = 6;
            }
        }
    } else if (state == 2) {
        name->Update();
        if (name->IsDone() == 1) {
            delete name;
            name = 0;
            SpriteHandle_ResetAll();
            clRom_PurgeAll();
            state = 3;
            sprites->show = 0;
            print = new clFlowCardCheck();
        }
    } else if (state == 3) {
        if (print->Update() != -1) {
            state = 6;
        }
    }
    if (state == 6) {
        next = 11;
    }
    return next;
}

void clFlowCard::Draw() {
    SpritePair *pair = sprites.p;
    if (pair->show) {
        SpriteAnim_Draw(pair->a.get());
        SpriteAnim_Draw(pair->b.get());
        ShowLabels(g_flowCardPromptLabels, 2, 5);
    }
    if (state == 0) {
        CardRead_Draw(read);
    } else if (state == 1) {
        CoinWait_Draw(coin);
    } else if (state == 2) {
        name->Draw();
    } else if (state == 3) {
        print->Draw();
    } else if (state == 4) {
        CardBuy_Draw(buy);
    } else if (state == 5) {
        CardEntry_Draw(entry);
    }
}
