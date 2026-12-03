#include "game/types/text_word.h"
#include "game/types/PlayerData.h"
#include "game/types/sjis_word.h"
#include "game/types/size_t.h"
#include "game/singleton.h"
#include <new>
/* FAKEMATCH: never called (the linker drops it). The target's string pool
 * holds "nsMenuUtil::clSpriteNode" after clMenuNode's name: the original
 * emitted clSpriteNode's table here (weak, discarded at link) and only the
 * name survived. A dynamic_cast probe would allocate the name while parsing,
 * in front of the CardBuy strings; this literal is allocated when the function
 * is generated, after them. tools/data_order.json moves it next to clMenuNode. */
static const char *clSpriteNode_Name() { return "nsMenuUtil::clSpriteNode"; }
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

/* types/ResCtrl.h, spelled out here: KeyLabel_MakeResCtrl returns one by
 * value, and the header's `int tail[4]` would make that copy go through
 * __copy. Keep the fields in step with the header. */
struct ResCtrl {
    int resId;
    int pad_4, mode, textMode;
    unsigned char flag;
    float x, y, z, width, height, rotation, scaleX, scaleY;
    unsigned int colors[4];
    bool flipX;
    bool flipY;
    int tail0, tail1, tail2, tail3;
    ResCtrl();
    ~ResCtrl() {}
    void SetSize(float w, float h) {
        width = w;
        height = h;
    }
    void Show(float px, float py, float pz) {
        flag = 1;
        x = px;
        y = py;
        z = pz;
    }
    void SetColor(unsigned int c) {
        colors[0] = c;
        colors[1] = c;
        colors[2] = c;
        colors[3] = c;
    }
};

/* 0x30-byte animated sprite (dtor Sprite_Destroy). */
struct Sprite {
    int x0;
    int layer;
    int x8;
    float x;
    float y;
    float sx;
    float sy;
    char pad1C[4];
    float alpha;
    char pad24[0x30 - 0x24];
    Sprite(int res, int a, int b);
    ~Sprite();
};

/* 0x230-byte text sprite (ctor TexMgr_Init). */
#if defined(__MWERKS__) || __cplusplus < 201103L
typedef std::auto_ptr<Sprite> OwnedSprite;
#else
typedef std::unique_ptr<Sprite> OwnedSprite;
#endif

struct TextSprite {
    char pad000[0x18];
    int visible;
    char pad01C[4];
    unsigned int color;
    char pad024[0x22C - 0x24];
    float spacing;
    TextSprite();
    ~TextSprite() {}
};

template <class T> struct Own {
    T *p;
    Own(T *q) throw() : p(q) {}
    ~Own() throw();
    T *operator->() const throw() { return p; }
};

#pragma push
template <class T> Own<T>::~Own() throw() { delete p; }

/* Same as Own, but its destructor is never inlined. */
template <class T> struct OwnX {
    T *p;
    OwnX(T *q) throw() : p(q) {}
    ~OwnX() throw();
    T *operator->() const throw() { return p; }
};
#pragma pop

template <class T> OwnX<T>::~OwnX() throw() {
    delete p;
}

struct SpritePair;
template <> Own<SpritePair>::~Own() throw();
struct CreditView;
template <> Own<CreditView>::~Own() throw();
struct MsgWindow;
template <> Own<MsgWindow>::~Own() throw();
struct ChoicePanel;
template <> OwnX<ChoicePanel>::~OwnX() throw();

/* 0x8C-byte two-button yes/no panel (ctor ChoicePanel_ctor, dtor ChoicePanel_dtor). */
struct ChoicePanel {
    int x0;
    std::vector<Sprite *> buttons;
    int state;
    int x14;
    int result;
    float ax, ay, bx, by;
    char pad2C[0x50 - 0x2C];
    std::vector<TextSprite *> labels;
    int x5C;
    Sprite *cursor;
    int x64;
    int x68;
    float labelOfs[4][2];
    ChoicePanel(int a, int b, int c);
    ~ChoicePanel();
    int Choice() {
        if (state < 2) {
            return 2;
        }
        return result;
    }
    bool IsOpen() { return state == 1 ? true : false; }
    void SetCursor(float x, float y) {
        cursor->x = x;
        cursor->y = y;
    }
    void SetButton(int i, float x, float y) {
        Sprite *s = buttons.at(i);
        s->x = x;
        s->y = y;
    }
};

/* 0x68-byte message window (ctor fn_801DA06C, dtor FlowPanel_Destroy). */
struct MsgWindow {
    int busy;
    int kind;
    char pad08[0x18];
    unsigned char open;
    unsigned char shown;
    char pad22[0x68 - 0x22];
    MsgWindow();
    ~MsgWindow();
};

/* 0x10-byte credit counter (ctor fn_8024E2A4, dtor CoinCounter_dtor). */
struct CreditView {
    int x0;
    int x4;
    unsigned char ready;
    char pad09[7];
    CreditView(int mode);
    ~CreditView();
};

/* 0x5C-byte screen fader (ctor fn_802325FC, dtor clTimerDisp_dtor). */
struct Fader {
    char pad[0x5C];
    Fader();
    ~Fader();
};

extern "C" {
extern InputState *g_pInputState;
extern Fader *g_flowCardFader;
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
extern const float lbl_806D9AD8;
extern const float lbl_806D9ADC;
extern const float lbl_806D9AE0;
extern const float lbl_806D9AE8;
extern const float lbl_806D9AEC;
extern const float lbl_806D9A0C[2];
extern const float lbl_806D9A14[2];
extern const float lbl_806D9A1C[2];
extern const char lbl_806D9A44[4];
extern char SetCourseParams_bss_805D275C[];
extern PlayerData g_playerData;

void DebugPrintf(const char *fmt, ...);
int isJapanese(void);
void FlowTimer_Set(float b);
void SpriteHandle_DrawAllLayersThunk2(void);
void SpriteHandle_DrawOnce(ResCtrl *r, int layer);
void SpriteAnim_Draw(Sprite *s);
unsigned char Sprite_AdvanceAnim(Sprite *s, float step);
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
void ChoicePanel_Draw(ChoicePanel *p);
void ChoicePanel_Close(ChoicePanel *p);
void ChoicePanel_Choose(ChoicePanel *p, int a, int b);
void FlowPanel_SetLayer(MsgWindow *w, int a);
void clFlowKart_SetupTextLayout(MsgWindow *w, int kind);
void FlowPanel_Close(MsgWindow *w);
void FlowPanel_Draw(MsgWindow *w);
void FlowPanel_Update(MsgWindow *w, bool held);
void CoinCounter_Update(CreditView *v);
void CoinCounter_Draw(CreditView *v);
void CoinCounter_Show(CreditView *v);
void clTimerDisp_Draw(Fader *f);
void clTimerDisp_SetTime(Fader *f, float b);
void *ItemDisplay_GetOrCreate(void);
void ItemDisplay_Hide(void *d);
void ItemDisplay_Draw(void *d);
void ItemDisplay_Update(void *d);
void ItemDisplay_Start(void *d, int id);

void SetRumbleMode(int a, int b, int c);
void SetRumbleOutput(int a, int b);
void FlowGuide_Close(void);
void FlowGuide_Open(int id);
void PlayerData_Reset(void *p, int a);
unsigned char PlayerData_HasItem(void *pd, int id, int a);
void PlayerData_ResetForFlow(void);
void PlayStats_IncVs4PJoin(void);
unsigned char ServiceValue_Get(void);
unsigned char ServiceEnable_Get(void);

unsigned char card_eject_state_machine(void);
void card_eject_init(void);
unsigned char card_rw_kick_state_machine(void);
int Sci2Card_GetPrintErrorCode(void);
unsigned char Sci2Card_GetByteFlag1224(void);
unsigned char Sci2Card_GetReceiptTestFlag(void);
int Sci2Card_GetUnpackStatusCode(void);
}

static inline InputState *GetInput() {
    InputState *p = g_pInputState;
    return SINGLETON_INSTANCE(p);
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

static inline Fader *GetFader() {
    return g_flowCardFader ? g_flowCardFader : (g_flowCardFader = new Fader);
}

struct FadeTrack {
    unsigned char active;
    float from;
    float to;
    float speed;
    float t;
    float value;
    FadeTrack();
    void Set(float f, float e, float s) {
        from = f;
        to = e;
        speed = s;
        t = lbl_806D9A74;
        value = f;
        active = 1;
    }
    void Step() {
        if (active == 1) {
            value = from * (lbl_806D9A34 - t) + to * t;
            t += speed;
            if (t > lbl_806D9A34) {
                t = lbl_806D9A34;
            }
        }
    }
};

namespace nsMenuUtil {
/* Keyed in game/clCSPartsTARanking.cpp (Update). */
struct clMenuNode {
    virtual ~clMenuNode() { delete sprite; }
    virtual void Update();
    virtual void Draw();
    Sprite *sprite;
    int delay;
    FadeTrack tracks[5];
    unsigned char shown;
    unsigned char flush;
    unsigned char pad86[2]; /* tail padding, named so a derived class cannot use it */
    clMenuNode(Sprite *s, int d) : sprite(s), delay(d) {
        shown = 0;
        flush = 0;
        tracks[0].active = 0;
        tracks[1].active = 0;
        tracks[2].active = 0;
        tracks[3].active = 0;
        tracks[4].active = 0;
    }
    clMenuNode() : sprite(0), delay(0) {
        shown = 0;
        flush = 0;
        tracks[0].active = 0;
        tracks[1].active = 0;
        tracks[2].active = 0;
        tracks[3].active = 0;
        tracks[4].active = 0;
    }
    void Tick() {
        if (delay > 0) {
            delay--;
        } else {
            if (delay <= 0) {
                shown = 1;
            }
            for (int i = 0; i < 5; i++) {
                tracks[i].Step();
            }
            Update();
            if (sprite != 0) {
                if (tracks[0].active == 1) {
                    sprite->alpha = tracks[0].value;
                }
                if (tracks[1].active == 1) {
                    sprite->sx = tracks[1].value;
                }
                if (tracks[2].active == 1) {
                    sprite->sy = tracks[2].value;
                }
                if (tracks[3].active == 1) {
                    sprite->x = tracks[3].value;
                }
                if (tracks[4].active == 1) {
                    sprite->y = tracks[4].value;
                }
                Sprite_AdvanceAnim(sprite, lbl_806D9A70);
            }
        }
    }
    void Render() {
        if (shown) {
            if (sprite != 0) {
                SpriteAnim_Draw(sprite);
            }
            Draw();
            if (flush == 1) {
                SpriteHandle_DrawAllLayersThunk2();
            }
        }
    }
};

/* A caption line: a fade node drawing one text sprite. */
struct clStringNode : clMenuNode {
    TextSprite text;
    int layer;
    unsigned char r;
    unsigned char g;
    unsigned char b;
    float scale;
    clStringNode(float x, float y, const char *s) {
        tracks[3].Set(x, x, lbl_806D9A34);
        tracks[4].Set(y, y, lbl_806D9A34);
        text.visible = 1;
        TexMgr_SetAlign(&text, 1);
        TexMgr_SetTextureW(&text, s);
        TexMgr_ApplyAlign(&text);
        r = 0xFF;
        g = 0xFF;
        b = 0xFF;
        scale = lbl_806D9A34;
        layer = 7;
    }
    void SetSpacing(int spacing) {
        text.spacing = spacing;
        TexMgr_ApplyAlign(&text);
    }
    ~clStringNode();
    void Draw();
};
}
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
        TextSprite t;                                                   \
        TexMgr_SetAlign(&t, 1);                                             \
        t.visible = 1;                                                  \
        t.spacing = lbl_806D9A38;                                       \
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
    Own<MsgWindow> msg;
    OwnX<ChoicePanel> panel;
    Own<CreditView> credit;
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
    Own<MsgWindow> msg;
    OwnX<ChoicePanel> panel;
    Own<CreditView> credit;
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
void FlowCoinDisplay_Show(int a);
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
    Own<CreditView> credit;
    Own<MsgWindow> msg;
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
    Own<MsgWindow> msg;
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
        if (msg->busy == 0) {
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
void SpriteAnim_SetFlag(Sprite *s, int a);
void RumbleUpdate(void);
void SpriteHandle_ResetAll(void);
void clRom_PurgeAll(void);
void DestroyRumbleController(void);
void CardRegister_KickoffArm(void);
void SetSyncTarget(int t);
void InitBGM(void);
void SetupBgSprites(int a);
unsigned char IsCardValid(void);
void InitRumbleController(int a);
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

/* A group of keys that light up together (0x1C). */
struct KeyGroup {
    struct {
        short x;
        short y;
        int res;
    } img[2];
    struct {
        short x;
        short y;
    } label;
    int x14;
    signed char cols[4];
    bool HasCol(int c) {
        for (int i = 0; i < 4; i++) {
            if (cols[i] == c) {
                return true;
            }
        }
        return false;
    }
};

/* 0x154: card name entry keyboard (main flow +0x14). */
extern "C" KeyGroup lbl_806792B8;
/* .rodata 0x80399870..0x8039A300: the tables this TU defines, in address order. */
extern "C" {
extern char lbl_806D9988[];
extern char lbl_806D998C[];
extern char lbl_806D9994[];
extern char lbl_806D999C[];
extern char lbl_806D99A4[];
extern char lbl_806D99AC[];
}
/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80399994_Pool {
    char s_000[12];
} lbl_80399994_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_803999A0_Pool {
    char s_000[16];
} lbl_803999A0_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_803999B0_Pool {
    char s_000[16];
} lbl_803999B0_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_803999C0_Pool {
    char s_000[16];
} lbl_803999C0_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_803999D0_Pool {
    char s_000[12];
} lbl_803999D0_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_803999DC_Pool {
    char s_000[12];
} lbl_803999DC_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_803999E8_Pool {
    char s_000[12];
} lbl_803999E8_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_803999F4_Pool {
    char s_000[12];
} lbl_803999F4_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80399A00_Pool {
    char s_000[16];
} lbl_80399A00_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80399A10_Pool {
    char s_000[16];
} lbl_80399A10_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80399A20_Pool {
    char s_000[12];
} lbl_80399A20_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80399A2C_Pool {
    char s_000[12];
} lbl_80399A2C_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80399A38_Pool {
    char s_000[12];
} lbl_80399A38_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80399D78_Pool {
    char s_000[12];
} lbl_80399D78_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80399D84_Pool {
    char s_000[12];
} lbl_80399D84_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80399D90_Pool {
    char s_000[12];
} lbl_80399D90_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80399D9C_Pool {
    char s_000[12];
} lbl_80399D9C_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80399DA8_Pool {
    char s_000[12];
} lbl_80399DA8_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80399DB4_Pool {
    char s_000[12];
} lbl_80399DB4_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80399DC0_Pool {
    char s_000[12];
} lbl_80399DC0_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80399DCC_Pool {
    char s_000[12];
} lbl_80399DCC_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80399DD8_Pool {
    char s_000[12];
} lbl_80399DD8_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80399DE4_Pool {
    char s_000[12];
} lbl_80399DE4_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80399DF0_Pool {
    char s_000[12];
} lbl_80399DF0_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80399DFC_Pool {
    char s_000[12];
} lbl_80399DFC_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80399E08_Pool {
    char s_000[12];
} lbl_80399E08_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80399E14_Pool {
    char s_000[12];
} lbl_80399E14_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80399E20_Pool {
    char s_000[12];
} lbl_80399E20_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80399E2C_Pool {
    char s_000[12];
} lbl_80399E2C_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80399E38_Pool {
    char s_000[12];
} lbl_80399E38_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80399E44_Pool {
    char s_000[12];
} lbl_80399E44_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80399E50_Pool {
    char s_000[12];
} lbl_80399E50_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80399F28_Pool {
    char s_000[120];
} lbl_80399F28_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80399FA0_Pool {
    char s_000[120];
} lbl_80399FA0_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8039A018_Pool {
    char s_000[120];
} lbl_8039A018_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8039A090_Pool {
    char s_000[120];
} lbl_8039A090_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8039A108_Pool {
    char s_000[120];
} lbl_8039A108_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8039A180_Pool {
    char s_000[120];
} lbl_8039A180_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8039A1F8_Pool {
    char s_000[120];
} lbl_8039A1F8_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8039A270_Pool {
    char s_000[120];
} lbl_8039A270_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8039A50C_Pool {
    char s_000[56];
    char s_038[20];
    char s_04C[16];
    char s_05C[20];
    char s_070[20];
    char s_084[12];
    int i_090;
} lbl_8039A50C_Pool;


/* 8-aligned in the original: probably the first object of a TU */
/* element type read off the values (all small integers), not from code */
extern "C" const int lbl_80399870[73] __attribute__((aligned(8))) = {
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
extern "C" const lbl_80399994_Pool lbl_80399994 = {
    "\203J\201[\203h\202\360"
};
extern "C" const lbl_803999A0_Pool lbl_803999A0 = {
    "\223\374\202\352\202\304\202\255\202\276\202\263\202\242"
};
extern "C" const lbl_803999B0_Pool lbl_803999B0 = {
    "\216\235\202\301\202\304\202\242\202\310\202\242"
};
extern "C" const lbl_803999C0_Pool lbl_803999C0 = {
    "\203R\203C\203\223\202\360%d\226\207"
};
extern "C" const lbl_803999D0_Pool lbl_803999D0 = {
    "\215\354\202\347\202\310\202\242"
};
extern "C" const lbl_803999DC_Pool lbl_803999DC = {
    "\215X\220V\202\267\202\351"
};
extern "C" const lbl_803999E8_Pool lbl_803999E8 = {
    "\215X\220V\202\265\202\310\202\242"
};
extern "C" const lbl_803999F4_Pool lbl_803999F4 = {
    "\217\221\202\253\202\251\202\246\202\351"
};
extern "C" const lbl_80399A00_Pool lbl_80399A00 = {
    "\217\221\202\253\202\251\202\246\202\310\202\242"
};
extern "C" const lbl_80399A10_Pool lbl_80399A10 = {
    "\203R\203\223\203e\203B\203j\203\205\201["
};
extern "C" const lbl_80399A20_Pool lbl_80399A20 = {
    "\221\316\220\355\202\267\202\351"
};
extern "C" const lbl_80399A2C_Pool lbl_80399A2C = {
    "\221\316\220\355\202\265\202\310\202\242"
};
extern "C" const lbl_80399A38_Pool lbl_80399A38 = {
    "\213L\230^\202\267\202\351"
};
/* pointers mixed with values */
extern "C" void *const lbl_80399A44[99] = {
    (void *)TEXT_WORD(0x8B, 'L', 0x98, '^'),
    (void *)TEXT_WORD(0x82, 0xB5, 0x82, 0xC8),
    (void *)TEXT_WORD(0x82, 0xA2, 0, 0),
    0,
    (void *)0x1CFB,
    (void *)&lbl_806D9988,
    (void *)&lbl_806D9988,
    0,
    (void *)0x1D05,
    (void *)&lbl_806D9988,
    (void *)&lbl_806D9988,
    (void *)0x2,
    (void *)0x1CFD,
    (void *)&lbl_80399994,
    (void *)&lbl_803999A0,
    (void *)0x1,
    (void *)0x1D05,
    (void *)&lbl_803999B0,
    (void *)&lbl_806D9988,
    (void *)0x2,
    (void *)0x1CFE,
    (void *)&lbl_803999C0,
    (void *)&lbl_803999A0,
    (void *)0x1,
    (void *)0x1D05,
    (void *)&lbl_803999D0,
    (void *)&lbl_806D9988,
    (void *)0x2,
    (void *)0x1CFE,
    (void *)&lbl_806D998C,
    (void *)&lbl_803999A0,
    (void *)0x1,
    (void *)0x1D05,
    (void *)&lbl_803999D0,
    (void *)&lbl_806D9988,
    (void *)0x1,
    (void *)0x1CFB,
    (void *)&lbl_806D9994,
    (void *)&lbl_806D9988,
    (void *)0x1,
    (void *)0x1D05,
    (void *)&lbl_803999D0,
    (void *)&lbl_806D9988,
    (void *)0x1,
    (void *)0x1D03,
    (void *)&lbl_803999DC,
    (void *)&lbl_806D9988,
    (void *)0x1,
    (void *)0x1D05,
    (void *)&lbl_803999E8,
    (void *)&lbl_806D9988,
    (void *)0x1,
    (void *)0x1D03,
    (void *)&lbl_803999F4,
    (void *)&lbl_806D9988,
    (void *)0x1,
    (void *)0x1D05,
    (void *)&lbl_80399A00,
    (void *)&lbl_806D9988,
    (void *)0x2,
    (void *)0x1D02,
    (void *)&lbl_80399A10,
    (void *)&lbl_806D999C,
    (void *)0x2,
    (void *)0x1D05,
    (void *)&lbl_80399A10,
    (void *)&lbl_806D99A4,
    (void *)0x1,
    (void *)0x1D02,
    (void *)&lbl_80399A20,
    (void *)&lbl_806D9988,
    (void *)0x1,
    (void *)0x1D05,
    (void *)&lbl_80399A2C,
    (void *)&lbl_806D9988,
    0,
    (void *)0x1D01,
    (void *)&lbl_806D9988,
    (void *)&lbl_806D9988,
    0,
    (void *)0x1D07,
    (void *)&lbl_806D9988,
    (void *)&lbl_806D9988,
    (void *)0x1,
    (void *)0x1D03,
    (void *)&lbl_803999F4,
    (void *)&lbl_806D9988,
    (void *)0x1,
    (void *)0x1D05,
    (void *)&lbl_80399A00,
    (void *)&lbl_806D9988,
    (void *)0x1,
    (void *)0x1CFF,
    (void *)&lbl_80399A38,
    (void *)&lbl_806D9988,
    (void *)0x1,
    (void *)0x1D05,
    (void *)&lbl_80399A44,
    (void *)&lbl_806D9988
};
extern "C" const char lbl_80399BD0[] = "insert card";
extern "C" const char lbl_80399BDC[] = "Please insert";
/* pointers mixed with values */
extern "C" void *const lbl_80399BEC[99] = {
    (void *)TEXT_WORD('%', 'd', ' ', 'c'),
    (void *)TEXT_WORD('o', 'i', 'n', '('),
    (void *)TEXT_WORD('s', ')', 0, 0),
    0,
    (void *)0x1CFB,
    (void *)&lbl_806D9988,
    (void *)&lbl_806D9988,
    0,
    (void *)0x1D05,
    (void *)&lbl_806D9988,
    (void *)&lbl_806D9988,
    (void *)0x2,
    (void *)0x1CFD,
    (void *)&lbl_806D99AC,
    (void *)&lbl_80399BD0,
    0,
    (void *)0x1D05,
    (void *)&lbl_806D9988,
    (void *)&lbl_806D9988,
    (void *)0x2,
    (void *)0x1CFE,
    (void *)&lbl_80399BDC,
    (void *)&lbl_80399BEC,
    0,
    (void *)0x1D05,
    (void *)&lbl_806D9988,
    (void *)&lbl_806D9988,
    (void *)0x2,
    (void *)0x1CFE,
    (void *)&lbl_80399BDC,
    (void *)&lbl_80399BEC,
    0,
    (void *)0x1D05,
    (void *)&lbl_806D9988,
    (void *)&lbl_806D9988,
    0,
    (void *)0x1CFB,
    (void *)&lbl_806D9988,
    (void *)&lbl_806D9988,
    0,
    (void *)0x1D05,
    (void *)&lbl_806D9988,
    (void *)&lbl_806D9988,
    0,
    (void *)0x1D03,
    (void *)&lbl_806D9988,
    (void *)&lbl_806D9988,
    0,
    (void *)0x1D05,
    (void *)&lbl_806D9988,
    (void *)&lbl_806D9988,
    0,
    (void *)0x1D03,
    (void *)&lbl_806D9988,
    (void *)&lbl_806D9988,
    0,
    (void *)0x1D05,
    (void *)&lbl_806D9988,
    (void *)&lbl_806D9988,
    0,
    (void *)0x1D02,
    (void *)&lbl_806D9988,
    (void *)&lbl_806D9988,
    0,
    (void *)0x1D05,
    (void *)&lbl_806D9988,
    (void *)&lbl_806D9988,
    0,
    (void *)0x1D02,
    (void *)&lbl_806D9988,
    (void *)&lbl_806D9988,
    0,
    (void *)0x1D05,
    (void *)&lbl_806D9988,
    (void *)&lbl_806D9988,
    0,
    (void *)0x1D01,
    (void *)&lbl_806D9988,
    (void *)&lbl_806D9988,
    0,
    (void *)0x1D07,
    (void *)&lbl_806D9988,
    (void *)&lbl_806D9988,
    0,
    (void *)0x1D03,
    (void *)&lbl_806D9988,
    (void *)&lbl_806D9988,
    0,
    (void *)0x1D05,
    (void *)&lbl_806D9988,
    (void *)&lbl_806D9988,
    0,
    (void *)0x1CFF,
    (void *)&lbl_806D9988,
    (void *)&lbl_806D9988,
    0,
    (void *)0x1D05,
    (void *)&lbl_806D9988,
    (void *)&lbl_806D9988
};
extern "C" const lbl_80399D78_Pool lbl_80399D78 = {
    "\203\213\203C\201[\203W"
};
extern "C" const lbl_80399D84_Pool lbl_80399D84 = {
    "\203L\203m\203s\203I"
};
extern "C" const lbl_80399D90_Pool lbl_80399D90 = {
    "\203h\203\223\203L\201["
};
extern "C" const lbl_80399D9C_Pool lbl_80399D9C = {
    "\203\210\203b\203V\201["
};
extern "C" const lbl_80399DA8_Pool lbl_80399DA8 = {
    "\203p\203b\203N\203}\203\223"
};
extern "C" const lbl_80399DB4_Pool lbl_80399DB4 = {
    "\203~\203Y\203p\203b\203N"
};
extern "C" const lbl_80399DC0_Pool lbl_80399DC0 = {
    "\203A\203J\203x\203C"
};
extern "C" const lbl_80399DCC_Pool lbl_80399DCC = {
    "\203\217\203\213\203C\201[\203W"
};
extern "C" const lbl_80399DD8_Pool lbl_80399DD8 = {
    "\202\334\202\337\202\301\202\277"
};
extern "C" const lbl_80399DE4_Pool lbl_80399DE4 = {
    "\202l\202`\202q\202h\202n"
};
extern "C" const lbl_80399DF0_Pool lbl_80399DF0 = {
    "\202k\202t\202h\202f\202h"
};
extern "C" const lbl_80399DFC_Pool lbl_80399DFC = {
    "\202v\202`\202q\202h\202n"
};
extern "C" const lbl_80399E08_Pool lbl_80399E08 = {
    "\202o\202d\202`\202b\202g"
};
extern "C" const lbl_80399E14_Pool lbl_80399E14 = {
    "\202j\202h\202m\202f"
};
extern "C" const lbl_80399E20_Pool lbl_80399E20 = {
    "\202s\202n\202`\202c"
};
extern "C" const lbl_80399E2C_Pool lbl_80399E2C = {
    "\202x\202n\202r\202g\202h"
};
extern "C" const lbl_80399E38_Pool lbl_80399E38 = {
    "\202l\202\223\201D\202o"
};
extern "C" const lbl_80399E44_Pool lbl_80399E44 = {
    "\202v\202`\202k\202t"
};
extern "C" const lbl_80399E50_Pool lbl_80399E50 = {
    "\202l\202`\202l\202d"
};
extern "C" const int lbl_80399E5C[4] = {
    6421, 6413, 6415, 6414
};
extern "C" const int lbl_80399E6C[4][3] = {
    { 1, 2, 3 },
    { 0, 2, 3 },
    { 0, 1, 3 },
    { 0, 1, 2 }
};
/* decl: KeyGroup */
/* KeyGroup of clFlowCard_Update.cpp */
extern "C" const KeyGroup lbl_80399E9C[5] = {
    { { { 92, 388, 0x1909 }, { 92, 388, 0x190A } }, { 92, 388 }, 0x190D, { 0, 1, 2, 100 } },
    { { { 188, 388, 0x1909 }, { 188, 388, 0x190A } }, { 188, 388 }, 0x190F, { 3, 4, 100, 100 } },
    { { { 284, 388, 0x1909 }, { 284, 388, 0x190A } }, { 284, 388 }, 0x190E, { 5, 6, 7, 100 } },
    { { { 395, 388, 0x1909 }, { 395, 388, 0x190A } }, { 395, 388 }, 0x1910, { 8, 9, 10, 100 } },
    { { { 521, 388, 0x190B }, { 521, 388, 0x190C } }, { 521, 388 }, 0x1911, { 11, 12, 13, 14 } }
};
extern "C" const lbl_80399F28_Pool lbl_80399F28 = {
    "\202\240\202\242\202\244\202\246\202\250\202\251\202\253\202\255\202\257\202\261\202\263\202\265\202\267\202\271\202\273\202\275\202\277\202\302\202\304\202\306\202\310\202\311\202\312\202\313\202\314\202\315\202\320\202\323\202\326\202\331\202\334\202\335\202\336\202\337\202\340\202\342\202\344\202\346\201J\201\213\202\347\202\350\202\351\202\352\202\353\202\355\202\360\202\361\202\301\201@\202\237\202\241\202\243\202\245\202\247\202\341\202\343\202\345\201["
};
extern "C" const lbl_80399FA0_Pool lbl_80399FA0 = {
    "\201@\201@\201@\201@\201@\202\252\202\254\202\256\202\260\202\262\202\264\202\266\202\270\202\272\202\274\202\276\202\300\202\303\202\305\202\307\201@\201@\201@\201@\201@\202\316\202\321\202\324\202\327\202\332\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@"
};
extern "C" const lbl_8039A018_Pool lbl_8039A018 = {
    "\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\202\317\202\322\202\325\202\330\202\333\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@"
};
extern "C" const lbl_8039A090_Pool lbl_8039A090 = {
    "\203A\203C\203E\203G\203I\203J\203L\203N\203P\203R\203T\203V\203X\203Z\203\\\203^\203`\203c\203e\203g\203i\203j\203k\203l\203m\203n\203q\203t\203w\203z\203}\203~\203\200\203\201\203\202\203\204\203\206\203\210\201J\201\213\203\211\203\212\203\213\203\214\203\215\203\217\203\222\203\223\203b\201@\203@\203B\203D\203F\203H\203\203\203\205\203\207\201["
};
extern "C" const lbl_8039A108_Pool lbl_8039A108 = {
    "\201@\201@\201@\201@\201@\203K\203M\203O\203Q\203S\203U\203W\203Y\203[\203]\203_\203a\203d\203f\203h\201@\201@\201@\201@\201@\203o\203r\203u\203x\203{\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@"
};
extern "C" const lbl_8039A180_Pool lbl_8039A180 = {
    "\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\203p\203s\203v\203y\203|\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@"
};
extern "C" const lbl_8039A1F8_Pool lbl_8039A1F8 = {
    "\202`\202a\202b\202c\202d\202e\202f\202g\202h\202i\202j\202k\202l\202m\202n\202o\202p\202q\202r\202s\202t\202u\202v\202w\202x\202y\201I\201H\201\225\201\227\202P\202Q\202R\202S\202T\202U\202V\202W\202X\202O\201i\201j\201\203\201\204\201O\201{\201[\201~\201\200\201\201\201^\201_\201Q\201D\201E\201G\201F\201\226\201\236"
};
extern "C" const lbl_8039A270_Pool lbl_8039A270 = {
    "\202\201\202\202\202\203\202\204\202\205\202\206\202\207\202\210\202\211\202\212\202\213\202\214\202\215\202\216\202\217\202\220\202\221\202\222\202\223\202\224\202\225\202\226\202\227\202\230\202\231\202\232\201I\201H\201\225\201\227\202P\202Q\202R\202S\202T\202U\202V\202W\202X\202O\201i\201j\201\203\201\204\201O\201{\201[\201~\201\200\201\201\201^\201_\201Q\201D\201E\201G\201F\201\226\201\236"
};
/* element type read off the values (all small integers), not from code */
extern "C" const int lbl_8039A2E8[6] = {
    6261, 244, 450, 6260, 400, 450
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

/* fakematch (hand): the named owner keeps its out-of-line destructor beside
 * the keyboard destructor. The original vector has one storage base at this
 * point; using the concrete MSL storage retains that depth under MWCC.
 * natural: std::vector<KeyGroup>. */
#ifdef __MWERKS__
typedef std::__vector_imp<KeyGroup, std::allocator<KeyGroup>, false> KeyboardGroupStorage;
#else
typedef std::vector<KeyGroup> KeyboardGroupStorage;
#endif
class KeyboardGroups : private KeyboardGroupStorage {
public:
    KeyboardGroups() : KeyboardGroupStorage(5) {}
    ~KeyboardGroups();
    void RestoreLayout() {
        for (int i = 0; i < size(); i++) {
            at(i) = lbl_80399E9C[i];
        }
    }
    using KeyboardGroupStorage::at;
    using KeyboardGroupStorage::operator[];
    using KeyboardGroupStorage::size;
};

#ifdef __MWERKS__
namespace std { template <> void __vector_deleter<KeyGroup, allocator<KeyGroup> >::clear(); }
#endif
struct KeyBoard {
    unsigned char ascii;
    KeyboardGroups groups;
    int group;
    int page;
    unsigned char shift;
    int lastCol;
    int saveCol;
    int saveRow;
    ~KeyBoard();
    bool Navigate();
    void SelectGroupOf(int col) {
        for (int i = 0; i < groups.size(); i++) {
            if (groups[i].HasCol(col) == 1) {
                group = i;
                return;
            }
        }
    }
    int PeekAction() {
        if (shift == 0) {
            return -1;
        }
        if (group == 3) {
            return 4;
        }
        if (group == 4) {
            return 5;
        }
        return lbl_80399E6C[page][group];
    }
    int TakeAction() {
        if (shift == 0) {
            return -1;
        }
        shift = 0;
        if (group == 3) {
            return 4;
        }
        if (group == 4) {
            return 5;
        }
        return page = lbl_80399E6C[page][group];
    }
    KeyBoard(int a) : ascii(a) {
        group = -1;
        page = (unsigned char)a == 1 ? 0 : 2;
        shift = 0;
        lastCol = -1;
        groups.RestoreLayout();
    }
};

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

namespace nsMenuUtil {
/* 0x94: fading resource label node (keyed in RankPanel, __vt__Q210nsMenuUtil12clSpriteNode). */
struct clSpriteNode : clMenuNode {
    short res;
    int layer;
    unsigned char flag;
    clSpriteNode(short r, float x, float y) : clMenuNode(0, 30) {
        res = r;
        layer = 7;
        flag = 0;
        tracks[3].Set(x, x, lbl_806D9A34);
        tracks[4].Set(y, y, lbl_806D9A34);
    }
    virtual ~clSpriteNode();
    virtual void Draw();
};
}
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
    void MoveKeys(int &vert, int &c, int &r, bool &wrap);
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
class clIndicator;
#include "game/types/clFlowCardCheck.h"

struct clFlowCard : clFlowProcess {
    int next;
    Own<SpritePair> sprites;
    CardRead *read;
    CoinWait *coin;
    NameEntry *name;
    clFlowCardCheck *print;
    int state;
    CardBuy *buy;
    CardEntry *entry;
    unsigned char newCard;
    unsigned char readOk;
    clFlowCard();
    ~clFlowCard();
    virtual int Update();
    virtual void Draw();
};

static inline int IsAsciiKeyboard() {
    return isJapanese() == 0 ? 1 : 0;
}


extern "C" ResCtrl KeyLabel_MakeResCtrl(const KeyLabel *k);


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
void NameEntry_BuildKeys(NameEntry *self);
}


extern "C" {
void PlayCursorMoveSE(void);
void PlayKeyPressSE(void);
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
extern const float lbl_806D9A58;
extern const float lbl_806D9A5C;
extern const double lbl_806D9A60;
extern const float lbl_806D9A6C;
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
        res = lbl_80399E5C[lbl_80399E6C[board.page][g]];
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
extern const char lbl_806D99B4[];
extern const char lbl_806D99BC[];
extern const char lbl_806D99C4[];
extern const char lbl_806D99CC[];
extern const char lbl_806D99D4[];
extern const char lbl_806D99DC[];
extern const char lbl_806D99E4[];
const unsigned short *g_defaultCharaNamesEn[13] = {
    (const unsigned short *)lbl_806D99B4,
    (const unsigned short *)&lbl_80399D78,
    (const unsigned short *)lbl_806D99BC,
    (const unsigned short *)lbl_806D99C4,
    (const unsigned short *)lbl_806D99CC,
    (const unsigned short *)&lbl_80399D84,
    (const unsigned short *)&lbl_80399D90,
    (const unsigned short *)&lbl_80399D9C,
    (const unsigned short *)&lbl_80399DA8,
    (const unsigned short *)&lbl_80399DB4,
    (const unsigned short *)&lbl_80399DC0,
    (const unsigned short *)&lbl_80399DCC,
    (const unsigned short *)&lbl_80399DD8,
};
const unsigned short *g_defaultCharaNamesJp[13] = {
    (const unsigned short *)&lbl_80399DE4,
    (const unsigned short *)&lbl_80399DF0,
    (const unsigned short *)&lbl_80399DFC,
    (const unsigned short *)&lbl_80399E08,
    (const unsigned short *)&lbl_80399E14,
    (const unsigned short *)&lbl_80399E20,
    (const unsigned short *)lbl_806D99D4,
    (const unsigned short *)&lbl_80399E2C,
    (const unsigned short *)lbl_806D99DC,
    (const unsigned short *)&lbl_80399E38,
    (const unsigned short *)lbl_806D99E4,
    (const unsigned short *)&lbl_80399E44,
    (const unsigned short *)&lbl_80399E50,
};
KeyTable g_kanaMarkTables[4] = { 0 };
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
void fn_801FE2B8(void);
void PlayNameDecideSE(void);
}


extern "C" void fn_801FE2DC(void);

/* fakematch (hand, regalloc_patterns 98): the key-move block is an inline member
 * whose only locals are dx and btn, so that both are frontend temps numbered
 * above the `this` temp of the FadeObj::Tick loop at the end of Update (dx
 * declared last = created first). vert, c, r and wrap stay named locals of
 * Update and are passed by reference.
 * natural: the block written out in Update with `int dx = GetInput()->dir;
 * int btn = GetInput()->held; int vert; ... int c = col; int r = row;`. */
inline void NameEntry::MoveKeys(int &vert, int &c, int &r, bool &wrap) {
    int btn;
    int dx;
    dx = GetInput()->dir;
    btn = GetInput()->held;
    if (dx != 0) {
        vert = 0;
    } else {
        vert = btn == 3 ? 1 : 0;
    }
    c = col;
    r = row;
    if (btn == 1) {
        SetRumbleMode(0, 1, 1);
    }
    if (btn == 3) {
        SetRumbleMode(1, 1, 1);
    }
    if (dx != 0 || vert != 0) {
        PlayCursorMoveSE();
    }
    do {
        c += dx;
        r += vert;
        if (c < 0) {
            c = 14;
            r--;
        } else if (c > 14) {
            c = 0;
            r++;
        }
    } while (r >= 0 && r <= 3 && keys[r][c]->res == 0x2B00);
    if (r < 0 || r > 3) {
        wrap = false;
        if (started == 0 && c < 5) {
            if (vert == 0) {
                c = 5;
            } else {
                wrap = true;
            }
        }
        if (wrap == 1) {
            keys[0][c]->Select();
            r = 0;
        } else {
            state = 3;
            board.SelectGroupOf(c);
            board.lastCol = c;
        }
        keys[row][col]->Deselect();
    } else if (dx != 0 || vert != 0) {
        keys[row][col]->Deselect();
        keys[r][c]->Select();
    } else if (btn == 1) {
        if (!name.Add(keys[r][c]->code)) {
            state = 3;
            board.SelectGroupOf(14);
            board.lastCol = 14;
            keys[row][col]->Deselect();
        }
        PlayKeyPressSE();
    }
    col = c;
    row = r;
}


/* Initialize the shared keyboard tables before the card flow starts. */
extern "C" {
extern const unsigned short *const lbl_806D99EC;
extern const unsigned short *const lbl_806D99F0;
extern const unsigned short *const lbl_806D99F4;
extern const unsigned short *const lbl_806D99F8;
extern const unsigned short *const lbl_806D99FC;
extern const unsigned short *const lbl_806D9A00;
extern const unsigned short *const lbl_806D9A04;
extern const unsigned short *const lbl_806D9A08;
extern const unsigned short *lbl_806D1860;
extern const unsigned short *lbl_806D1864;
extern const unsigned short *lbl_806D1868;
extern const unsigned short *lbl_806D186C;


}


#pragma push
#pragma auto_inline on
template <> Own<SpritePair>::~Own() throw() { delete p; }
#pragma pop
#pragma push
#pragma auto_inline on
template <> Own<CreditView>::~Own() throw() { delete p; }
#pragma pop
#pragma push
#pragma auto_inline on
template <> Own<MsgWindow>::~Own() throw() { delete p; }
#pragma pop
template <> OwnX<ChoicePanel>::~OwnX() throw() { delete p; }

#pragma push
#pragma auto_inline on
KeyboardGroups::~KeyboardGroups() {}
#pragma pop
#pragma push
#pragma auto_inline on
KeyBoard::~KeyBoard() {}
#pragma pop


extern "C" void KanaMarkTables_Init() {
    lbl_806D1860 = lbl_806D9A04;
    lbl_806D1864 = lbl_806D9A04;
    lbl_806D1868 = lbl_806D9A08;
    lbl_806D186C = lbl_806D9A08;
    g_kanaMarkTables[0].chars = lbl_806D99EC;
    g_kanaMarkTables[0].marks[0] = lbl_806D99F0;
    g_kanaMarkTables[0].marks[1] = lbl_806D99F4;
    g_kanaMarkTables[1].chars = lbl_806D99F8;
    g_kanaMarkTables[1].marks[0] = lbl_806D99FC;
    g_kanaMarkTables[1].marks[1] = lbl_806D9A00;
    g_kanaMarkTables[2].chars = lbl_806D9A04;
    g_kanaMarkTables[2].marks[0] = lbl_806D9A04;
    g_kanaMarkTables[2].marks[1] = lbl_806D9A04;
    g_kanaMarkTables[3].chars = lbl_806D9A08;
    g_kanaMarkTables[3].marks[0] = lbl_806D9A08;
    g_kanaMarkTables[3].marks[1] = lbl_806D9A08;
}
/* fakematch (hand): placing the existing KeyVecBase reverse-destruction loop
 * here emits clear after the storage destructor. The keyboard records use
 * the default allocator. The natural implementation is MSL vector::clear. */
#ifdef __MWERKS__
namespace std {
template <> void __vector_deleter<KeyGroup, allocator<KeyGroup> >::clear() {
    KeyGroup *end = data() + size_;
    while (end > data()) {
        --end;
        end->~KeyGroup();
    }
    size_ = 0;
}
template class __vector_deleter<KeyGroup, allocator<KeyGroup> >;
/* fakematch (hand): the original unit emits no reserve/assign (their
 * length-error strings are not in its .rodata); declaring the two members
 * specialized keeps the explicit instantiation below from emitting them. */
template <> inline void __vector_imp<KeyGroup, allocator<KeyGroup>, false>::reserve(size_type) {}
template <> inline void __vector_imp<KeyGroup, allocator<KeyGroup>, false>::assign(size_type, const KeyGroup &) {}
template class __vector_imp<KeyGroup, allocator<KeyGroup>, false>;
}
#endif


CardRead::CardRead(unsigned char m)
    : mode(m), panel(new ChoicePanel(1, 0, 1)), state(0), retries(g_gameMode == 2 ? 2 : 3), timeLeft(lbl_806D9AB8),
      msg(new MsgWindow()) {
    newCard = 0;
    readOk = 0;
    prompted = 0;
    skip = 0;
    pinged = 0;
    errTex = lbl_806D9AB4;
    errCode = 0;
    pingFails = 0;
    msg->open = 1;
    FlowPanel_SetLayer(msg.p, 5);
    if (ServiceValue_Get() || !ServiceEnable_Get()) {
        msg->shown = 1;
        clFlowKart_SetupTextLayout(msg.p, 6);
        state = 9;
        timeLeft = lbl_806D9AB0;
        next = 7;
        skip = 1;
    } else {
        FlowGuide_Open(0x1AD4);
        if (Sci2Card_GetByteFlag1224() == 1) {
            card_send_read_cmd_init();
            ChoicePanel_Choose(panel.p, 0, 0);
            state = 2;
        } else {
            card_send_cleaning_cmd_init();
        }
    }
}

extern "C" void CardRead_TickCleaning(CardRead *self) {
    if (card_cleaning_state_machine() == 1) {
        switch (Sci2Card_GetPrintErrorCode()) {
        case 6:
            card_send_cleaning_cmd_init();
            break;
        case 0x64:
            if (!CardRead_ConsumeRetry(self)) {
                card_send_cleaning_cmd_init();
                break;
            }
            return;
        case 0x68:
            self->SetError(0x35, 0x9A);
            return;
        case 0x65:
            self->SetError(0x33, 0x9B);
            return;
        case 0x6A:
            self->SetError(0x37, 0x9C);
            return;
        case 0x69:
        default:
            if (Sci2Card_GetByteFlag1224() == 1) {
                ChoicePanel_Choose(self->panel.p, 0, 0);
                self->state = 2;
                FlowPanel_Close(self->msg.p);
                card_send_read_cmd_init();
            } else {
                card_send_cleaning_cmd_init();
            }
            break;
        }
    }
    InputState *in = GetInput();
    int dir = in->dir;
    /* fakematch: the (unsigned char) cast forces the extrwi truncation. Natural code: bool press = in->held == 1; */
    bool press = (unsigned char)(in->held == 1);
    if (Sci2Card_GetByteFlag1224() == 1) {
        dir = 0;
        press = 0;
        ChoicePanel_Choose(self->panel.p, 0, 0);
    }
    if (self->msg->busy == 0) {
        ChoicePanel_Update(self->panel.p, dir, press);
        self->timeLeft -= lbl_806D9A78;
        if (self->timeLeft < lbl_806D9A74) {
            self->timeLeft = lbl_806D9AB0;
        }
        if (press == 1) {
            SetRumbleMode(0, 1, 1);
        }
    } else {
        ChoicePanel_Update(self->panel.p, 0, 0);
    }
    if (self->panel->Choice() == 1 || self->timeLeft <= lbl_806D9A74) {
        ChoicePanel_Choose(self->panel.p, 1, 1);
        self->state = 3;
        return;
    }
    if (self->panel->Choice() == 0 && !Sci2Card_GetByteFlag1224()) {
        self->panel->state = 1;
        if (GetInput()) {
            SetInput(1);
        }
        if (self->timeLeft > lbl_806D9A74 && self->msg->busy == 0) {
            clFlowKart_SetupTextLayout(self->msg.p, 4);
            SetInput(1);
            if (self->prompted == 0) {
                self->prompted = 1;
                self->timeLeft = lbl_806D9AB8;
            }
        }
    }
}

extern "C" void CardRead_TickRead(CardRead *self) {
    if (card_read_tick()) {
        switch (Sci2Card_GetPrintErrorCode()) {
        case 1:
        case 3:
            switch (Sci2Card_GetUnpackStatusCode()) {
            case 1:
            case 2:
            case 4:
                if ((signed char)g_playerData.cardState != 2) {
                    self->readOk = 1;
                }
                ChoicePanel_Choose(self->panel.p, 0, 0);
                CardRead_Finish(self);
                break;
            case 6:
                PlayerData_ResetForFlow();
                self->Eject(0x11);
                break;
            case 5:
                if ((signed char)g_playerData.cardState != 2) {
                    self->readOk = 1;
                }
                CardRead_Finish(self);
                self->newCard = 1;
                self->state = 6;
                break;
            default:
                self->Eject(0x12);
                break;
            }
            break;
        case 0x67:
            self->Eject(0x15);
            break;
        case 4:
            self->Eject(0x10);
            break;
        case 5:
            self->Eject(0x13);
            break;
        case 2:
        default:
            self->Eject(0x14);
            break;
        }
    }
}

extern "C" void CardRead_TickPing(CardRead *self) {
    if (self->pinged == 0) {
        if (!card_ping_state_machine()) {
            return;
        }
    } else if (!Sci2Card_WaitPingStatus()) {
        return;
    }
    if (Sci2Card_GetPrintErrorCode() >= 0x65) {
        if (!CardRead_ConsumeRetry(self)) {
            card_send_ping_cmd_init();
        }
        return;
    }
    switch (Sci2Card_GetPrintErrorCode()) {
    case 6:
    case 0x64:
        if (++self->pingFails >= 3) {
            self->SetError(0x37, 0x9C);
        } else {
            Sci2Card_ResetRetryAndStatus();
            card_send_cleaning_cmd_init();
            self->state = 3;
        }
        break;
    case 1:
        if (Sci2Card_GetByteFlag1224() == 1 || Sci2Card_IsStatus1OneTwoThree(Sci2Card_Singleton_Get()) == 1) {
            ChoicePanel_Choose(self->panel.p, 0, 0);
            self->state = 2;
            Sci2Card_ResetRetryAndStatus();
            card_send_read_cmd_init();
        } else if (self->pinged == 0) {
            self->pinged = 1;
            Sci2Card_BeginSpace();
        } else {
            CardRead_Finish(self);
        }
        break;
    default:
        ChoicePanel_Choose(self->panel.p, 0, 0);
        Sci2Card_ResetRetryAndStatus();
        card_send_read_cmd_init();
        self->state = 2;
        break;
    }
}

extern "C" void CardRead_TickCleanThenPing(CardRead *self) {
    if (card_cleaning_state_machine()) {
        switch (Sci2Card_GetPrintErrorCode()) {
        case 6:
        case 0x64:
            self->pinged = 0;
            card_send_ping_cmd_init();
            self->state = 4;
            break;
        case 0x68:
            self->SetError(0x35, 0x9A);
            break;
        case 0x65:
            self->SetError(0x33, 0x9B);
            break;
        case 0x6A:
            self->SetError(0x37, 0x9C);
            break;
        case 0x69:
        default:
            if (Sci2Card_GetByteFlag1224() == 1) {
                ChoicePanel_Choose(self->panel.p, 0, 0);
                self->state = 2;
                card_send_read_cmd_init();
            } else {
                self->pinged = 0;
                card_send_ping_cmd_init();
                self->state = 4;
            }
            break;
        }
    }
}

extern "C" unsigned char CardRead_ConsumeRetry(CardRead *self) {
    self->retries--;
    Sci2Card_ResetRetryAndStatus();
    if (self->retries <= 0) {
        self->state = 8;
        if (self->msg->busy != 0) {
            FlowPanel_Close(self->msg.p);
        }
        clFlowKart_SetupTextLayout(self->msg.p, 0x19);
        ChoicePanel_Choose(self->panel.p, 1, 0);
        return 1;
    }
    return 0;
}

extern "C" void CardRead_TickEject(CardRead *self) {
    if (self->msg->kind != 2 && self->msg->busy == 0) {
        clFlowKart_SetupTextLayout(self->msg.p, 2);
        self->msg->shown = 0;
    }
    if (card_eject_state_machine()) {
        switch (Sci2Card_GetPrintErrorCode()) {
        case 1:
            if (!CardRead_ConsumeRetry(self)) {
                card_send_cleaning_cmd_init();
                FlowPanel_Close(self->msg.p);
                self->msg->shown = 1;
                self->state = 1;
                self->timeLeft = lbl_806D9AB8;
            }
            break;
        case 7:
            if (!CardRead_ConsumeRetry(self)) {
                card_eject_init();
            }
            break;
        case 0x64:
            self->SetError(0x37, 0x9C);
            break;
        case 0x68:
            self->SetError(0x35, 0x9A);
            break;
        }
    }
}

extern "C" void CardRead_Finish(CardRead *self) {
    self->timeLeft = lbl_806D9AB0;
    FlowTimer_Set(lbl_806D9AB0);
    self->state = 6;
    ChoicePanel_Close(self->panel.p);
    if (g_cardUse == 0) {
        FlowGuide_Close();
    }
    SetRumbleOutput(0, 0);
}

extern "C" void CardRead_TickRetryOut(CardRead *self) {
    if (self->msg->busy == 0) {
        CardRead_Finish(self);
    }
}

extern "C" void CardRead_Update(CardRead *self) {
    switch (self->state) {
    case 0:
        card_cleaning_state_machine();
        if (self->panel->state == 1) {
            self->state = 1;
            SetRumbleOutput(0, 1);
        }
        break;
    case 1:
        CardRead_TickCleaning(self);
        break;
    case 2:
        CardRead_TickRead(self);
        break;
    case 4:
        CardRead_TickPing(self);
        break;
    case 3:
        CardRead_TickCleanThenPing(self);
        break;
    case 5:
        CardRead_TickEject(self);
        break;
    case 6:
        if (self->panel->state == 6) {
            self->state = 7;
        }
        break;
    case 8:
        CardRead_TickRetryOut(self);
        break;
    case 9:
        if (self->msg->busy == 0) {
            self->state = self->next;
        }
        break;
    case 7:
    case 10:
        break;
    }
    if (self->skip == 0 && self->state != 1) {
        ChoicePanel_Update(self->panel.p, 0, 0);
    }
    FlowPanel_Update(self->msg.p, GetInput()->held == 1);
    FlowTimer_Set(self->timeLeft);
}

CardRead::~CardRead() {
    FlowTimer_Set(lbl_806D9AB0);
}

extern "C" void CardRead_Draw(CardRead *self) {
    if (self->state == 10) {
        DRAW_CARD_ERROR(self->errTex, self->errCode, 1)
    } else {
        ChoicePanel_Draw(self->panel.p);
        FlowPanel_Draw(self->msg.p);
    }
}

CoinWait::CoinWait()
    : panel(new ChoicePanel(1, 0, 4)), state(1), timeLeft(lbl_806D9AB8), coins(CreditMgr_GetCoinCount(0, -1)),
      errTex(lbl_806D9AB4), errCode(0), credit(new CreditView(2)), msg(new MsgWindow()) {
    msg->open = 1;
    FlowPanel_SetLayer(msg.p, 5);
    CreditMgr_SetActiveSlot(2);
    FlowCoinDisplay_Show(-1);
    FlowCoinDisplay_Show(2);
    if (ServiceValue_Get()) {
        msg->shown = 1;
        clFlowKart_SetupTextLayout(msg.p, 6);
        state = 7;
        timeLeft = lbl_806D9AB0;
    } else if (Sci2Card_GetReceiptTestFlag() == 1) {
        msg->shown = 1;
        clFlowKart_SetupTextLayout(msg.p, 7);
        state = 7;
        timeLeft = lbl_806D9AB0;
    } else {
        msg->shown = 0;
        FlowGuide_Open(0x1AD5);
    }
    SetRumbleOutput(0, 1);
}

extern "C" void CoinWait_ShowReceiptTest(CoinWait *self) {
    self->state = 7;
    self->timeLeft = lbl_806D9AB0;
    clFlowKart_SetupTextLayout(self->msg.p, 7);
    self->msg->shown = 1;
    ChoicePanel_Choose(self->panel.p, 1, 0);
    ChoicePanel_Close(self->panel.p);
}

extern "C" void CoinWait_TickPanelOpen(CoinWait *self) {
    if (self->panel->state == 1) {
        if (Sci2Card_GetReceiptTestFlag() == 1) {
            CoinWait_ShowReceiptTest(self);
        } else {
            self->state = 1;
        }
    }
}

/* fakematch (hand): opt_propagation off keeps `dir` a local, so its load is
 * emitted before the panel load (the scheduler keeps block order for the two
 * equal-key loads). natural: no pragma, ChoicePanel_Update(self->panel.p, in->dir, press). */
#pragma push
#pragma opt_propagation off
extern "C" void CoinWait_TickChoice(CoinWait *self) {
    InputState *in = GetInput();
    InputMgr_GetPlayer(GetInputManager(), 0);
    /* fakematch: the (unsigned char) cast forces the extrwi truncation. Natural code: bool press = in->held == 1; */
    bool press = (unsigned char)(in->held == 1);
    int dir = in->dir;
    ChoicePanel_Update(self->panel.p, dir, press);
    if (press == 1) {
        SetRumbleMode(0, 1, 1);
    }
    int coins = CreditMgr_GetCoinCount(0, -1);
    if (self->coins != coins) {
        self->timeLeft = lbl_806D9AB8;
    }
    self->coins = coins;
    if (self->panel->Choice() == 1) {
        CoinWait_Finish(self);
    } else if (self->panel->Choice() == 0) {
        if (CreditMgr_GetCreditCount(2) > 0) {
            CoinCounter_Show(self->credit.p);
            self->state = 6;
            self->panel->state = 1;
            if (GetInput()) {
                SetInput(1);
            }
        } else {
            card_save_trigger(0);
            self->state = 2;
            self->timeLeft = lbl_806D9AB0;
            FlowTimer_Set(lbl_806D9AB0);
            if (PlayerData_HasItem(&g_playerData, 0x33, 0) == 1 || PlayerData_HasItem(&g_playerData, 0x3A, 0) == 1 ||
                PlayerData_HasItem(&g_playerData, 0x3F, 0) == 1) {
                clFlowKart_SetupTextLayout(self->msg.p, 1);
            } else {
                clFlowKart_SetupTextLayout(self->msg.p, 0);
            }
            return;
        }
    }
    self->timeLeft -= lbl_806D9A78;
    if (self->timeLeft < lbl_806D9A74) {
        self->timeLeft = lbl_806D9ABC;
    }
    FlowTimer_Set(self->timeLeft);
    if (self->timeLeft <= lbl_806D9A74) {
        ChoicePanel_Choose(self->panel.p, 1, 1);
        CoinWait_Finish(self);
    }
}
#pragma pop

extern "C" void CoinWait_TickCardSave(CoinWait *self) {
    if (CardSave_Tick()) {
        switch (Sci2Card_GetPrintErrorCode()) {
        case 1:
            CoinWait_Finish(self);
            CreditMgr_TryConfirmPlay(2);
            break;
        case 2:
            self->SetError(0, 0x9F);
            break;
        case 0x64:
        case 0x6A:
            self->SetError(0x37, 0x9C);
            break;
        case 0x68:
            self->SetError(0x35, 0x9A);
            break;
        case 0x65:
            self->SetError(0x33, 0x9B);
            break;
        case 0x69:
            break;
        }
    }
}

extern "C" void CoinWait_Finish(CoinWait *self) {
    self->state = 4;
    ChoicePanel_Close(self->panel.p);
    if (self->msg->busy != 0) {
        FlowPanel_Close(self->msg.p);
    }
    self->timeLeft = lbl_806D9AB0;
    FlowGuide_Close();
    FlowTimer_Set(lbl_806D9AB0);
    SetRumbleOutput(0, 0);
}

extern "C" void CoinWait_TickFinish(CoinWait *self) {
    CoinWait_Finish(self);
}

extern "C" void CoinWait_Update(CoinWait *self) {
    switch (self->state) {
    case 0:
        CoinWait_TickPanelOpen(self);
        break;
    case 1:
        CoinWait_TickChoice(self);
        break;
    case 2:
        CoinWait_TickCardSave(self);
        break;
    case 3:
        CoinWait_TickFinish(self);
        break;
    case 4:
        if (self->panel->state == 6) {
            self->state = 5;
        }
        break;
    case 6:
        if (self->credit->ready == 1) {
            self->state = 1;
        }
        break;
    case 7:
        if (self->msg->busy == 0) {
            self->state = 5;
        }
        break;
    case 5:
    case 8:
        break;
    }
    if (self->state != 1) {
        ChoicePanel_Update(self->panel.p, 0, 0);
    }
    FlowPanel_Update(self->msg.p, 0);
    CoinCounter_Draw(self->credit.p);
}

CoinWait::~CoinWait() {
    FlowTimer_Set(lbl_806D9AB0);
}

extern "C" void CoinWait_Draw(CoinWait *self) {
    if (self->state == 8) {
        DRAW_CARD_ERROR(self->errTex, self->errCode, self->errCode != 0)
    } else {
        if (self->state != 7) {
            ChoicePanel_Draw(self->panel.p);
        }
        FlowPanel_Draw(self->msg.p);
        CoinCounter_Update(self->credit.p);
    }
}

FadeTrack::FadeTrack() : speed(lbl_806D9A74), t(lbl_806D9A74) {}

NameEntry::NameEntry(int ascii) : board(ascii), started(ascii), frame(new Sprite(0x150, 1, 0)), state(0), mode((unsigned char)ascii == 1 ? 0 : 2),
      col(0), row(0), timeLeft(lbl_806D9A7C) {
    Sprite *f = frame.get();
    f->x = lbl_806D9A2C;
    f->y = lbl_806D9A80;
    FlowGuide_Open(0x1AD8);
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 15; j++) {
            keys[i][j] = 0;
        }
    }
    BuildKeys();
    Sprite *s;
    FadeObj *o;
    ResNode *r;
    {
        s = new Sprite(0x3F, 1, 0);
        SpriteAnim_SetFlag(s, 1);
        s->x = lbl_806D9A84;
        s->y = lbl_806D9A40;
        s->sx = lbl_806D9A88;
        s->sy = lbl_806D9A88;
        o = new FadeObj(s, 30);
        o->tracks[0].Set(lbl_806D9A74, lbl_806D9A34, lbl_806D9A8C);
        nodes.push_back(o);
    }
    {
        s = new Sprite(0x4A, 1, 0);
        SpriteAnim_SetFlag(s, 1);
        s->x = lbl_806D9A90;
        s->y = lbl_806D9A48;
        o = new FadeObj(s, 30);
        o->tracks[0].Set(lbl_806D9A74, lbl_806D9A34, lbl_806D9A8C);
        nodes.push_back(o);
    }
    {
        s = new Sprite(0x75, 1, 0);
        SpriteAnim_SetFlag(s, 1);
        s->x = lbl_806D9A94;
        s->y = lbl_806D9A98;
        o = new FadeObj(s, 30);
        o->tracks[0].Set(lbl_806D9A74, lbl_806D9A34, lbl_806D9A8C);
        nodes.push_back(o);
    }
    {
        s = new Sprite(0x74, 1, 0);
        SpriteAnim_SetFlag(s, 1);
        s->x = lbl_806D9A9C;
        s->y = lbl_806D9A98;
        o = new FadeObj(s, 30);
        o->tracks[0].Set(lbl_806D9A74, lbl_806D9A34, lbl_806D9A8C);
        nodes.push_back(o);
    }
    {
        r = new ResNode(0x1875, lbl_806D9AA0, lbl_806D9AA4);
        r->tracks[0].Set(lbl_806D9A74, lbl_806D9A34, lbl_806D9A8C);
        nodes.push_back(r);
    }
    {
        r = new ResNode(0x1873, lbl_806D9AA8, lbl_806D9AA4);
        r->tracks[0].Set(lbl_806D9A74, lbl_806D9A34, lbl_806D9A8C);
        nodes.push_back(r);
    }
    {
        r = new ResNode(0x1874, lbl_806D9AAC, lbl_806D9AA4);
        r->tracks[0].Set(lbl_806D9A74, lbl_806D9A34, lbl_806D9A8C);
        nodes.push_back(r);
    }
}

bool NameBuf::Add(unsigned short ch) {
    bool full = false;
    if (pos < 5) {
        bool next = false;
        KanaOut out;
        int res;
        if (c[pos + 1] != 0x8162) {
            next = true;
            res = ConvertKana(c[pos + 1], ch, &out);
        } else {
            res = ConvertKana(c[pos], ch, &out);
        }
        if (res == 0) {
            if (next == 1) {
                c[pos + 1] = out.c;
                if (++pos >= 5) {
                    pos = 4;
                    full = true;
                }
            } else {
                c[pos] = out.c;
            }
        } else if (res == 1) {
            c[pos + 1] = out.c;
            if (++pos >= 5) {
                pos = 4;
                full = true;
            }
        }
    }
    if (full == 1 && pos >= 4) {
        return false;
    }
    return true;
}

bool KeyBoard::Navigate() {
    if (group < 0) {
        return false;
    }
    int dx = GetInput()->dir;
    int btn = GetInput()->held;
    int vert;
    if (dx != 0) {
        vert = 0;
    } else {
        vert = btn == 3 ? 1 : 0;
    }
    if (btn == 1) {
        SetRumbleMode(0, 1, 1);
    }
    if (btn == 3) {
        SetRumbleMode(1, 1, 1);
    }
    if (dx != 0 || vert != 0) {
        PlayCursorMoveSE();
    }
    int g = group;
    if (dx != 0) {
        g = group + dx;
        int min = 0;
        if (ascii == 0) {
            min = 2;
        }
        if (g < min) {
            saveCol = 14;
            saveRow = 3;
            g = -1;
        } else if ((unsigned long)g > groups.size() - 1) {
            saveCol = 0;
            saveRow = 0;
            g = -1;
        }
        if (g != -1) {
            int col = FindCol(groups.at(g), -dx);
            if (col != -1) {
                lastCol = col;
            }
        }
    } else if (vert != 0) {
        saveCol = PickCol(groups.at(g), lastCol);
        if (vert < 0) {
            saveRow = 3;
        } else {
            saveRow = 0;
        }
        g = -1;
    }
    group = g;
    if (group == -1) {
        return false;
    }
    if (btn == 1) {
        shift = 1;
        if (group < 3) {
            PlayKeyPressSE();
        }
    } else {
        shift = 0;
    }
    return true;
}

void NameEntry::BuildKeys() {
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 15; j++) {
            delete keys[i][j];
        }
    }
    int y = 0xEC;
    int n = 0;
    for (int r = 0; r < 4; r++) {
        short sy = y;
        for (int g = 0; g < 3; g++) {
            short x = 0x3C + g * 0xBB;
            for (int k = 0; k < 5; k++) {
                unsigned int code = SJIS_WORD(&g_kanaMarkTables[mode].chars[n]);
                if (n != 59) {
                    if (code != 0x8140) {
                        keys[r][g * 5 + k] = new NameKey(x, sy, code);
                    } else {
                        keys[r][g * 5 + k] = new NameKey(x, sy, 9);
                    }
                } else {
                    keys[r][g * 5 + k] = new NameKey(x, sy, 0x8140);
                }
                n++;
                x += 0x20;
            }
        }
        y += 0x26;
    }
}

void NameEntry::Commit() {
    unsigned short tmp[5];
    CopyCardWide(tmp, &name.c[1], 5);
    for (int i = 0; i < 5; i++) {
        if (tmp[i] == 0x8162) {
            tmp[i] = 0;
        }
    }
    unsigned short buf[6];
    buf[0] = tmp[0];
    buf[1] = tmp[1];
    buf[2] = tmp[2];
    buf[3] = tmp[3];
    buf[4] = tmp[4];
    buf[5] = 0;
    int n;
    for (n = 0; n < 5; n++) {
        if (buf[n] != 0) {
            break;
        }
    }
    if (NameCheck_CardName(buf) == 1) {
        for (int i = 0; i < 6; i++) {
            name.Back();
        }
        fn_801FE2B8();
        return;
    }
    if (n >= 5) {
        DebugPrintf("NameCheck %s\n", "name_entry.hpp");
        int chr = g_characterId;
        CopyCardWide(buf, isJapanese() == 0 ? g_defaultCharaNamesEn[chr] : g_defaultCharaNamesJp[chr], 5);
        for (int i = 0; i < 5; i++) {
            name.Back();
        }
        for (int i = 0; i < 5; i++) {
            name.Add(buf[i]);
        }
        for (int i = 5; i >= 0; i--) {
            if (buf[i] != 0x8140) {
                break;
            }
            buf[i] = 0;
        }
    }
    CopyCardWide((unsigned short *)&g_playerData, buf, 5);
    state = 4;
    FlowGuide_Close();
    PlayNameDecideSE();
}

#pragma push
void NameEntry::Update() {
    int vert;
    int c;
    int r;
    bool wrap;
    if (state == 0) {
        if (Sprite_AdvanceAnim(frame.get(), lbl_806D9A70) == 1) {
            return;
        }
        SetInput(1);
        state = 1;
        keys[row][col]->Select();
        SetRumbleOutput(0, 1);
        SetRumbleOutput(1, 1);
    } else if (state == 1) {
        MoveKeys(vert, c, r, wrap);
    } else if (state == 3) {
        if (!board.Navigate()) {
            int oc = col;
            int orow = row;
            if (board.group == -1) {
                col = board.saveCol;
                row = board.saveRow;
            }
            keys[row][col]->Select();
            state = 1;
            if (col != oc || row != orow) {
                PlayCursorMoveSE();
            }
        } else {
            switch (board.PeekAction()) {
            case 0:
            case 1:
            case 2:
            case 3:
                mode = board.TakeAction();
                BuildKeys();
                break;
            case 4:
                name.Back();
                fn_801FE2DC();
                break;
            case 5:
                Commit();
                break;
            }
        }
    } else if (state == 4) {
        state = 5;
    }
    if (state == 1 || state == 3) {
        if (GetInput()->held == 2) {
            name.Back();
            fn_801FE2DC();
        }
    }
    timeLeft -= 0.016666668f;
    if (timeLeft < 0.0f) {
        timeLeft = 0.0f;
    }
    clTimerDisp_SetTime(GetFader(), timeLeft);
    if (state != 4 && state != 5 && timeLeft <= 0.0f) {
        Commit();
    }
    for (std::vector<FadeObj *>::iterator it = nodes.begin(); it != nodes.end(); it++) {
        (*it)->Tick();
    }
}
#pragma pop

void NameEntry::DrawKeys() {
    NameKey *k;
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 15; j++) {
            k = keys[i][j];
            if (k->res == 0x2B00) {
                continue;
            }
            if (k->blink != 1) {
                k->t += 0.05f;
                if (k->t > 1.0f) {
                    k->t -= 1.0f;
                    if (k->sel == 0) {
                        k->blink = 1;
                    }
                }
                k->t2 += 0.025f;
                if (k->t2 >= 1.0f) {
                    k->t2 -= 1.0f;
                    if (k->sel == 0) {
                        k->blink = 1;
                    }
                }
            }
            ResCtrl rc;
            if (k->lit == 1) {
                rc.resId = 0x1913;
                rc.Show(k->x, k->y, 1.0f);
                float a = k->blink == 1 ? 1.0f : CardSinF(3.141592653589793 * k->t2);
                rc.tail0 = 1;
                rc.tail1 = 4;
                rc.tail2 = 1;
                unsigned char al = (int)(255.0f * a);
                rc.SetColor(0xFFFFFF00 | al);
                SpriteHandle_DrawOnce(&rc, 7);
            }
            ResCtrl_Clear(&rc);
            rc.resId = k->res;
            rc.Show(k->x, k->y, 1.0f);
            float sy = k->blink == 1 ? 1.0f : 0.25f * CardSinF(3.141592653589793 * k->t) + 1.0f;
            float sx = k->blink == 1 ? 1.0f : 0.25f * CardSinF(3.141592653589793 * k->t) + 1.0f;
            rc.scaleX = sx;
            rc.scaleY = sy;
            SpriteHandle_DrawOnce(&rc, 7);
        }
    }
}

void NameEntry::Draw() {
    SpriteAnim_Draw(frame.get());
    DrawKeys();
    for (int i = 0; i < 5; i++) {
        ResCtrl rc;
        /* fakematch (hand): the unsigned long index keeps `(i + 1) * 2 + 0x28`
         * apart from the base (`slwi; addi; lhzx`); an int index folds the + 1
         * into the displacement. natural: unsigned int ch = name.Get(i + 1);
         * with Get(unsigned long n) { return c[n]; } (same code, but using the
         * inline moves "name_entry.hpp" ahead of the class names in .rodata). */
        unsigned int ch = name.c[(unsigned long)(i + 1)];
        if (ch == 0x8140) {
            rc.resId = 0x2AF7;
        } else if (ch != 0x8162) {
            rc.resId = Glyph_GetAltResource(ch);
        } else {
            rc.resId = Glyph_GetAltResource(0x8151);
        }
        rc.Show(0xB0 + i * 0x48, lbl_806D9A4C, lbl_806D9A34);
        if (i == name.pos) {
            rc.SetColor(0xE0E020FF);
        }
        SpriteHandle_DrawOnce(&rc, 7);
    }
    DrawKeyGroups(board);
    clTimerDisp_Draw(GetFader());
    for (std::vector<FadeObj *>::iterator it = nodes.begin(); it != nodes.end(); it++) {
        (*it)->Render();
    }
}

CardBuy::CardBuy(unsigned char rw)
    : coins(CreditMgr_GetCoinCount(0, -1)), state(0), timeLeft(lbl_806D9AB8), msg(new MsgWindow()),
      panel(new ChoicePanel(0, 0, 5)), credit(new CreditView(3)), errTex(lbl_806D9AB4), errCode(0) {
    skip = 0;
    rewrite = rw;
    kicked = 0;
    msg->open = 1;
    CreditMgr_SetActiveSlot(3);
    FlowCoinDisplay_Show(-1);
    FlowCoinDisplay_Show(3);
    if (ServiceValue_Get()) {
        msg->shown = 1;
        clFlowKart_SetupTextLayout(msg.p, 6);
        state = 7;
        timeLeft = lbl_806D9AB0;
        skip = 1;
    } else if (Sci2Card_GetReceiptTestFlag() == 1) {
        msg->shown = 1;
        clFlowKart_SetupTextLayout(msg.p, 7);
        state = 7;
        timeLeft = lbl_806D9AB0;
        skip = 1;
    } else {
        FlowGuide_Open(0x1AD6);
        FlowTimer_Set(lbl_806D9AB8);
    }
    SetInput(1);
}

extern "C" void CardBuy_TickChoice(CardBuy *self) {
    int dir = GetInput()->dir;
    bool press = GetInput()->held == 1;
    if (press == 1) {
        SetRumbleMode(0, 1, 1);
    }
    if (self->credit->ready == 1) {
        ChoicePanel_Update(self->panel.p, dir, press);
        self->timeLeft -= 0.016666668f;
        if (self->timeLeft < 0.0f) {
            self->timeLeft = 0.0f;
        }
    } else {
        ChoicePanel_Update(self->panel.p, 0, 0);
    }
    int coins = CreditMgr_GetCoinCount(0, -1);
    if (self->coins != coins) {
        self->timeLeft = 20.0f;
    }
    self->coins = coins;
    if (self->panel->Choice() == 1 || self->timeLeft <= 0.0f) {
        ChoicePanel_Choose(self->panel.p, 1, 1);
        SetRumbleOutput(0, 0);
        self->msg->shown = 0;
        if (self->rewrite == 1) {
            self->state = 3;
            clFlowKart_SetupTextLayout(self->msg.p, 5);
        } else {
            PlayerData_ResetForFlow();
            self->state = 4;
            card_eject_init();
            clFlowKart_SetupTextLayout(self->msg.p, 2);
        }
    } else if (self->panel->Choice() == 0) {
        if (CreditMgr_GetCreditCount(3) > 0) {
            CoinCounter_Show(self->credit.p);
            self->panel->state = 1;
            if (GetInput()) {
                SetInput(1);
            }
        } else {
            self->state = 2;
            self->timeLeft = -1.0f;
            card_save_trigger(1);
            clFlowKart_SetupTextLayout(self->msg.p, 10);
            self->msg->shown = 0;
            SetRumbleOutput(0, 0);
        }
    }
}

extern "C" void CardBuy_TickCreate(CardBuy *self) {
    if (CardSave_Tick() == 1) {
        switch (Sci2Card_GetPrintErrorCode()) {
        case 0x66:
            DebugPrintf("flow_card_renew - create - ERR_WRITE\n");
            break;
        case 0x69:
            DebugPrintf("flow_card_renew - create - ERR_PRINT\n");
            break;
        case 2:
            self->SetError(0, 0x9F);
            break;
        case 0x64:
        case 0x6A:
            self->SetError(0x37, 0x9C);
            break;
        case 0x68:
            self->SetError(0x35, 0x9A);
            break;
        case 0x65:
            self->SetError(0x33, 0x9B);
            break;
        case 1:
            DebugPrintf("flow_card_renew - create - ERR_NOTHING\n");
            CardBuy_Finish(self);
            CreditMgr_TryConfirmPlay(3);
            self->state = 5;
            break;
        }
    } else if (CardRW_GetSubState() == 1) {
        if (self->msg->kind != 3) {
            FlowPanel_Close(self->msg.p);
            clFlowKart_SetupTextLayout(self->msg.p, 3);
            self->msg->shown = 0;
        }
    } else if (CardRW_GetSubState() == 2) {
        if (self->msg->busy != 0) {
            FlowPanel_Close(self->msg.p);
        }
    }
}

extern "C" void CardBuy_TickRewrite(CardBuy *self) {
    switch (card_rw_get_substate()) {
    case 0:
    case 1:
        if (self->msg->kind != 5) {
            FlowPanel_Close(self->msg.p);
            clFlowKart_SetupTextLayout(self->msg.p, 5);
        }
        break;
    case 2:
    case 3:
        if (self->msg->kind != 2) {
            FlowPanel_Close(self->msg.p);
            clFlowKart_SetupTextLayout(self->msg.p, 2);
        }
        break;
    }
    if (self->kicked == 0) {
        if (!card_rw_kick_state_machine()) {
            return;
        }
        self->kicked = 1;
    }
    if (card_rw_state_machine()) {
        if (!CardBuy_RWError(self)) {
            PlayerData_ResetForFlow();
            CardBuy_Finish(self);
            self->state = 5;
        }
    }
}

extern "C" void CardBuy_Finish(CardBuy *self) {
    ChoicePanel_Close(self->panel.p);
    FlowPanel_Close(self->msg.p);
    FlowGuide_Close();
}

extern "C" void CardBuy_TickEject(CardBuy *self) {
    if (card_eject_state_machine() == 1) {
        switch (Sci2Card_GetPrintErrorCode()) {
        case 0x69:
            DebugPrintf("flow_card_renew - eject - ERR_PRINT\n");
            break;
        case 2:
            DebugPrintf("flow_card_renew - eject - ERR_EMPTY_DISPENSER\n");
            break;
        case 0x64:
        case 0x6A:
            self->SetError(0x37, 0x9C);
            break;
        case 0x68:
            self->SetError(0x35, 0x9A);
            break;
        case 0x65:
            self->SetError(0x33, 0x9B);
            break;
        case 1:
            DebugPrintf("flow_card_renew - eject - ERR_NOTHING\n");
            CardBuy_Finish(self);
            self->state = 5;
            break;
        }
    }
}

extern "C" void CardBuy_Update(CardBuy *self) {
    switch (self->state) {
    case 0:
        if (self->panel->IsOpen() == 1) {
            self->state = 1;
            SetRumbleOutput(0, 1);
        }
        break;
    case 1:
        CardBuy_TickChoice(self);
        break;
    case 2:
        CardBuy_TickCreate(self);
        break;
    case 3:
        CardBuy_TickRewrite(self);
        break;
    case 4:
        CardBuy_TickEject(self);
        break;
    case 5:
        if (self->skip != 0 || (self->credit->ready != 0 && self->panel->state == 6)) {
            if (self->msg->busy == 0) {
                self->state = 6;
            }
        }
        break;
    case 6:
        break;
    case 7:
        if (self->msg->busy == 0) {
            PlayerData_ResetForFlow();
            self->msg->shown = 0;
            if (self->rewrite == 1) {
                self->state = 3;
                card_rw_kick_state_machine();
            } else {
                self->state = 4;
                card_eject_init();
                clFlowKart_SetupTextLayout(self->msg.p, 2);
            }
        }
        break;
    case 8:
        g_flowHintFade = -1;
        return;
    }
    FlowPanel_Update(self->msg.p, GetInput()->held == 1);
    if (self->skip == 0) {
        if (self->state != 1) {
            ChoicePanel_Update(self->panel.p, 0, 0);
        }
        CoinCounter_Draw(self->credit.p);
    }
    FlowTimer_Set(self->timeLeft);
}

CardBuy::~CardBuy() {
    FlowGuide_Close();
    FlowTimer_Set(lbl_806D9AB0);
    SetInput(0);
}

extern "C" void CardBuy_Draw(CardBuy *self) {
    if (self->state == 8) {
        DRAW_CARD_ERROR(self->errTex, self->errCode, self->errCode != 0)
    } else {
        if (self->skip == 0) {
            ChoicePanel_Draw(self->panel.p);
        }
        FlowPanel_Draw(self->msg.p);
        CoinCounter_Update(self->credit.p);
    }
}

nsMenuUtil::clStringNode::~clStringNode() {}

void nsMenuUtil::clStringNode::Draw() {
    TexMgr_SetPos(&text, tracks[3].value, tracks[4].value);
    if (tracks[0].active == 1) {
        text.color = PackColor(r, g, b, (int)(lbl_806D9A68 * tracks[0].value));
    }
    float sx = lbl_806D9A34;
    float sy = sx;
    if (tracks[1].active == 1) {
        sx = tracks[1].value;
    }
    if (tracks[2].active == 1) {
        sy = tracks[2].value;
    }
    TexMgr_SetScale(&text, sx * scale, sy * scale);
    TextRenderer_Draw(TextRenderer_GetInstance(), &text, layer);
}

CardEntry::CardEntry(unsigned char items)
    : state(0), timeLeft(lbl_806D9AB8), msg(new MsgWindow()), panel(new ChoicePanel(0, 0, 10)),
      credit(new CreditView(3)) {
    withItems = items;
    x2C = 0;
    ChoicePanel *p = panel.p;
    p->ax = lbl_806D9AC4;
    p->ay = lbl_806D9AD4;
    p->bx = lbl_806D9AC8;
    p->by = lbl_806D9AD4;
    float by, ay, bx;
    ay = p->ay;
    p->SetButton(0, p->ax, ay);
    by = p->by; bx = p->bx;
    p->SetButton(1, bx, by);
    TexMgr_SetPos(p->labels.at(0), p->ax + p->labelOfs[0][0], p->ay + p->labelOfs[0][1]);
    TexMgr_SetPos(p->labels.at(1), p->ax + p->labelOfs[1][0], p->ay + p->labelOfs[1][1]);
    TexMgr_SetPos(p->labels.at(2), p->bx + p->labelOfs[2][0], p->by + p->labelOfs[2][1]);
    TexMgr_SetPos(p->labels.at(3), p->bx + p->labelOfs[3][0], p->by + p->labelOfs[3][1]);
    float cx = p->ax + 0.5f * (p->bx - p->ax);
    float cy = p->ay + 0.5f * (p->by - p->ay);
    Sprite *c = p->cursor;
    c->x = cx;
    c->y = cy;
    msg->open = 1;
    if (withItems == 0) {
        FlowGuide_Open(0x1AD6);
        FlowTimer_Set(timeLeft);
    } else {
        ItemDisplay_Start(ItemDisplay_GetOrCreate(), 0x1AD6);
        clTimerDisp_SetTime(GetFader(), timeLeft);
    }
    SetInput(1);
    int xOffset;
    int scaleOffset;
    int spacingOffset;
    const float *pScale;
    const float *pX;
    const float *pSp;
    scaleOffset = isJapanese() * sizeof(float);
    pScale = (const float *)((const char *)lbl_806D9A0C + scaleOffset);
    xOffset = isJapanese() * sizeof(float);
    pX = (const float *)((const char *)lbl_806D9A14 + xOffset);
    spacingOffset = isJapanese() * sizeof(float);
    pSp = (const float *)((const char *)lbl_806D9A1C + spacingOffset);
    TextNode *n;

    n = new TextNode(*pX, lbl_806D9ADC, GetTextureByIdAndLang(0x87, -1));
    n->layer = 4;
    n->tracks[0].Set(lbl_806D9A74, lbl_806D9A34, lbl_806D9AC0);
    n->SetSpacing((int)*pSp);
    n->scale = *pScale;
    nodes.push_back(n);

    n = new TextNode(*pX, lbl_806D9AE0, GetTextureByIdAndLang(0x88, -1));
    n->layer = 4;
    n->tracks[0].Set(lbl_806D9A74, lbl_806D9A34, lbl_806D9AC0);
    n->SetSpacing((int)*pSp);
    n->scale = *pScale;
    nodes.push_back(n);

    if (isJapanese() == 1) {
        static const char *quote = lbl_806D9AE4;
        n = new TextNode(*pX - lbl_806D9ACC, lbl_806D9AE8, quote);
        std::vector<FadeObj *> *list = &nodes;
        n->layer = 4;
        n->tracks[0].Set(lbl_806D9A74, lbl_806D9A34, lbl_806D9AC0);
        n->scale = *pScale;
        list->push_back(n);
    }

    n = new TextNode(*pX, lbl_806D9AEC, GetTextureByIdAndLang(0x89, -1));
    n->layer = 4;
    n->tracks[0].Set(lbl_806D9A74, lbl_806D9A34, lbl_806D9AC0);
    n->SetSpacing((int)*pSp);
    n->scale = *pScale;
    nodes.push_back(n);
}

extern "C" void CardEntry_TickPanelOpen(CardEntry *self) {
    if (self->panel->IsOpen() == 1) {
        if (Sci2Card_GetReceiptTestFlag() == 1 && Sci2Card_GetUnpackStatusCode() == 5) {
            ChoicePanel_Choose(self->panel.p, 1, 0);
            self->msg->shown = 1;
            clFlowKart_SetupTextLayout(self->msg.p, 7);
            self->state = 6;
            self->timeLeft = lbl_806D9AB0;
            self->ok = 0;
        } else if (ServiceValue_Get()) {
            ChoicePanel_Choose(self->panel.p, 1, 0);
            self->msg->shown = 1;
            clFlowKart_SetupTextLayout(self->msg.p, 6);
            self->state = 6;
            self->timeLeft = lbl_806D9AB0;
            self->ok = 0;
        } else {
            self->state = 1;
            SetRumbleOutput(0, 1);
        }
    }
}

extern "C" void CardEntry_TickChoice(CardEntry *self) {
    int dir = GetInput()->dir;
    bool press = GetInput()->held == 1;
    if (press == 1) {
        SetRumbleMode(0, 1, 1);
    }
    if (self->credit->ready == 1) {
        ChoicePanel_Update(self->panel.p, dir, press);
        self->timeLeft -= lbl_806D9A78;
        if (self->timeLeft < lbl_806D9A74) {
            self->timeLeft = lbl_806D9AB0;
        }
    } else {
        ChoicePanel_Update(self->panel.p, 0, 0);
    }
    if (self->panel->Choice() == 1 || self->timeLeft <= lbl_806D9A74) {
        PlayerData_ResetForFlow();
        ChoicePanel_Choose(self->panel.p, 1, 1);
        self->state = 3;
        card_eject_init();
        clFlowKart_SetupTextLayout(self->msg.p, 2);
        self->msg->shown = 0;
        self->ok = 0;
    } else if (self->panel->Choice() == 0) {
        PlayStats_IncVs4PJoin();
        self->state = 2;
        self->timeLeft = lbl_806D9AB0;
        clFlowKart_SetupTextLayout(self->msg.p, 0x18);
        self->msg->shown = 1;
        self->ok = 1;
        if (self->withItems == 0) {
            g_playerData.cardState = 2;
        }
    }
}

extern "C" void CardEntry_TickAccepted(CardEntry *self) {
    if (self->msg->busy == 0) {
        CardEntry_Finish(self);
        self->state = 4;
    }
}

extern "C" void CardEntry_Finish(CardEntry *self) {
    ChoicePanel_Close(self->panel.p);
    FlowPanel_Close(self->msg.p);
    if (self->withItems == 0) {
        FlowGuide_Close();
    } else {
        ItemDisplay_Hide(ItemDisplay_GetOrCreate());
    }
    for (std::vector<FadeObj *>::iterator it = self->nodes.begin(); it != self->nodes.end(); it++) {
        FadeObj *n = *it;
        n->tracks[0].Set(lbl_806D9A34, lbl_806D9A74, lbl_806D9AC0);
    }
    SetRumbleOutput(0, 0);
}

static inline bool CardEntry_EjectDone(CardEntry *self) {
    switch (Sci2Card_GetPrintErrorCode()) {
    case 0x69:
        DebugPrintf("flow_card_renew - eject - ERR_PRINT\n");
        break;
    case 2:
        self->errTex = GetTextureByIdAndLang(0x9F, -1);
        self->state = 7;
        break;
    case 0x64:
    case 0x6A:
        self->SetError(0x37, 0x9C);
        break;
    case 0x68:
        self->SetError(0x35, 0x9A);
        break;
    case 0x65:
        self->SetError(0x33, 0x9B);
        break;
    case 1:
        return false;
    }
    return true;
}

extern "C" void CardEntry_TickEject(CardEntry *self) {
    if (card_eject_state_machine() == 1) {
        if (!CardEntry_EjectDone(self)) {
            CardEntry_Finish(self);
            self->state = 4;
        }
    }
}

extern "C" void CardEntry_Update(CardEntry *self) {
    switch (self->state) {
    case 0:
        CardEntry_TickPanelOpen(self);
        break;
    case 1:
        CardEntry_TickChoice(self);
        break;
    case 2:
        CardEntry_TickAccepted(self);
        break;
    case 3:
        CardEntry_TickEject(self);
        break;
    case 4:
        if (self->credit->ready != 0 && self->panel->state == 6 && self->msg->busy == 0) {
            self->state = 5;
        }
        break;
    case 7:
        break;
    case 6:
        if (self->msg->busy == 0) {
            PlayerData_ResetForFlow();
            self->state = 3;
            card_eject_init();
            clFlowKart_SetupTextLayout(self->msg.p, 2);
            self->msg->shown = 0;
        }
        break;
    }
    if (self->state != 1) {
        ChoicePanel_Update(self->panel.p, 0, 0);
    }
    FlowPanel_Update(self->msg.p, GetInput()->held == 1);
    CoinCounter_Draw(self->credit.p);
    if (self->withItems == 0) {
        FlowTimer_Set(self->timeLeft);
    } else {
        clTimerDisp_SetTime(GetFader(), self->timeLeft);
        ItemDisplay_Update(ItemDisplay_GetOrCreate());
    }
    for (std::vector<FadeObj *>::iterator it = self->nodes.begin(); it != self->nodes.end(); it++) {
        (*it)->Tick();
    }
}

CardEntry::~CardEntry() {
    if (withItems == 0) {
        FlowGuide_Close();
        FlowTimer_Set(lbl_806D9AB0);
    } else {
        ItemDisplay_Hide(ItemDisplay_GetOrCreate());
        clTimerDisp_SetTime(GetFader(), lbl_806D9AB0);
    }
    SetInput(0);
    for (std::vector<FadeObj *>::iterator it = nodes.begin(); it != nodes.end(); it++) {
        delete *it;
    }
    if (!Sci2Card_GetByteFlag1224()) {
        PlayerData_ResetForFlow();
        PlayerData_Reset(SetCourseParams_bss_805D275C, 1);
    }
}

extern "C" void CardEntry_Draw(CardEntry *self) {
    if (self->state == 7) {
        DRAW_CARD_ERROR(self->errTex, self->errCode, self->errCode != 0)
    } else {
        ChoicePanel_Draw(self->panel.p);
        FlowPanel_Draw(self->msg.p);
        CoinCounter_Update(self->credit.p);
        for (std::vector<FadeObj *>::iterator it = self->nodes.begin(); it != self->nodes.end(); it++) {
            (*it)->Render();
        }
        if (self->withItems == 1) {
            clTimerDisp_Draw(GetFader());
            ItemDisplay_Draw(ItemDisplay_GetOrCreate());
        }
    }
}

extern "C" ResCtrl KeyLabel_MakeResCtrl(const KeyLabel *k) {
    ResCtrl r;
    r.resId = k->res;
    r.Show(k->x, k->y, lbl_806D9A34);
    return r;
}

extern "C" void KeyLabel_ShowList(const KeyLabel *list, int n, int layer) {
    const KeyLabel *p = list;
    for (int i = 0; i < n; i++) {
        ResCtrl r = KeyLabel_MakeResCtrl(p);
        SpriteHandle_DrawOnce(&r, layer);
        p++;
    }
}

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
    if (Sci2Card_GetByteFlag1224() == 1) {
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
            } else if (Sci2Card_GetByteFlag1224() == 1) {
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
            if (Sci2Card_GetByteFlag1224() == 1) {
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
            } else if (Sci2Card_GetByteFlag1224() == 1) {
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
        KeyLabel_ShowList((const KeyLabel *)lbl_8039A2E8, 2, 5);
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

__declspec(section ".ctors") static void (*const initKeyboardTables)() = KanaMarkTables_Init;

#pragma inline_max_size(100000)

/* FAKEMATCH: never used. The target's string pool has NameEntry::Commit's
 * two debug strings in front of the class names, i.e. allocated while the
 * unit was parsed; literals inside functions are only allocated when their
 * function is generated (in address order). These two initializers allocate
 * them at parse time, so that the CardBuy strings, which the code reaches
 * from the section base (`lbl_80399870 + 0xACC`), land at their offsets.
 * tools/data_order.json then puts the class names first. */
static const char *const kNameCheckFmt = "NameCheck %s\n";
static const char *const kNameCheckFile = "name_entry.hpp";
