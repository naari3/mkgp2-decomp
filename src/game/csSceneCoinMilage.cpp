/* TextManager's out-of-line constructor (TextManager::TextManager) is not emitted here. */
#define TEXTMANAGER_EXTERN_CTOR
/*
 * csSceneCoinMilage.cpp (0x8021F088..0x80224ECC): clCSSceneCoinMilage, the
 * coin mileage scene after a race, and the menu nodes it draws.
 *
 * GC/2.6, -inline deferred,noauto -sym on: the definitions are in reverse
 * address order. Class tables, base lists and RTTI come from the compiler;
 * FadeTrack's constructor is the .text of its own header, hence last.
 */
#include "game/sprite/Sprite.h"
#include "game/GameIds.h"
#include "game/Rumble.h"
#include "game/clsound/ClSound.h"
#include <vector>
#include "game/types/PlayerData.h"
#include <memory>
/*
 * 0x8021F088..0x80224ECC: csSceneCoinMilage.cpp, clCSSceneCoinMilage
 * (vtable __vt__19clCSSceneCoinMilage, base clSceneInterface __vt__16clSceneInterface).
 *
 * After a race the scene rains coins, adds up the coins earned this game
 * into the coin mileage, then walks through every item the new mileage
 * unlocks and finally shows how many coins are left to the next one.
 *
 * The menu nodes it draws (nsMenuUtil::clMenuNode, vtable __vt__Q210nsMenuUtil10clMenuNode):
 * clGetCoinLine / clGetSumLine (one line of the coin breakdown),
 * clCoinPerfect (the "perfect" bonus) and clGetCoinSum (the mileage total).
 */

#include "game/types/size_t.h"
#include "game/types/operator_new.h"

#include "game/types/InputState.h"

/* This unit emits ResCtrl's empty destructor inside its own .text (-sym on
 * places an inline function in the file that defines it), so it is defined
 * here rather than in the header. */
#define RESCTRL_EXTERN_DTOR
#include "game/types/ResCtrl.h"
inline ResCtrl::~ResCtrl() {}

/* 0x30-byte animated sprite (dtor Sprite_Destroy). */
#include "game/types/Sprite.h"

template <class T> struct Own {
    T *p;
    Own(T *q) : p(q) {}
    ~Own() throw() { delete p; }
};

#include "game/types/TextSprite.h"

/* 0x230-byte text manager (ctor __ct__11TextManagerFv, dtor TextManager_Dtor). */
#include "game/types/TextManager.h"

/* 0x20-byte 3D model (ctor __ct__9clCSModelFPvUc). */
#include "game/types/clCSModel.h"

#include "game/types/clCSOrgKartModel.h"

struct KartPose {
    float pos[3];
    float rot[3];
    float scale;
};

struct ItemPose {
    float x, y;
    float rot[3];
    float scale;
};

#include "game/CoinMilestone.h"

struct Int5 {
    int v[5];
};

#include "game/ItemDisplay.h"

extern "C" {
#include "game/MenuInput.h"
#include "game/types/FlashFx.h"
/* SDK and C library functions: their headers need MSL's <stdarg.h>, which game units do not see (docs/open_work.md). */
int rand(void);
double cos(double x);
int sprintf(char *buf, const char *fmt, ...);
char *strcpy(char *dst, const char *src);
#include "game/Debug.h"
#include "game/SpriteHandle.h"
/* Not from CourseTables.h and TextRenderer_Draw.h: this unit's texts are
 * TextSprites (types/TextSprite.h), which the header's TexMgr_* do not take,
 * and it reads Item_GetDisplayXform's result as a KartPose (the header says
 * ShowXform *). */
void ItemClass_GetColor(int id);
const char *Chara_GetName(int id, int lang);
void *TextRenderer_GetInstance(void);
void TextRenderer_Draw(void *mgr, void *t, int layer);
void TexMgr_ApplyAlign(void *t);
void TexMgr_SetAlign(void *t, int mode);
void TexMgr_SetScale(void *t, float sx, float sy);
void TexMgr_SetPos(void *t, float x, float y);
void TexMgr_SetTexture(void *t, const char *s, ...);
void TexMgr_Apply(void *mgr);
#include "game/GetTextureByIdAndLang.h"




#include "game/CardSession.h"
#include "game/CardReward.h"
#include "game/clCSOrgKartModel.h"
#include "game/ItemUnlockGrid.h"
#include "game/ItemTables.h"
#include "game/clGame.h"
#include "game/SpriteGroupCreate.h"
#include "game/CoinMilage.h"
#include "game/PlayerData.h"
}

KartPose *Item_GetDisplayXform(int id); /* see the note above (CourseTables.h) */

/* Coin mileage display poses and diagnostic resource pool. */
/* Three zero floats next to the table in .rodata. Nothing reads them
 * (ASSUMED: one more unused static constant of a shared header). */
static const float sUnusedZero[3] = { 0.0f, 0.0f, 0.0f };
#include "game/speed_curves.h"
static const float kOrigin[3] = {
    0.0f, 0.0f, 0.0f,
};
static const float kLineY[5] = {
    102.5f, 161.5f, 221.5f, 299.5f, 265.5f,
};
static const ItemPose kItemPoses[13] = {
    {335.0f, 272.0f, {28.0f, -31.0f, -12.0f}, 0.0125f},
    {340.0f, 281.0f, {30.0f, -40.0f, -14.0f}, 0.013f},
    {346.0f, 257.0f, {26.0f, -28.0f, -8.0f}, 0.014f},
    {335.0f, 265.0f, {26.0f, -30.0f, -12.0f}, 0.013f},
    {329.0f, 277.0f, {25.0f, -34.0f, -12.0f}, 0.016f},
    {327.0f, 295.0f, {30.0f, -35.0f, -14.0f}, 0.0155f},
    {318.0f, 300.0f, {27.0f, -35.0f, -12.0f}, 0.013f},
    {323.0f, 277.0f, {25.0f, -34.0f, -14.0f}, 0.016f},
    {323.0f, 289.0f, {25.0f, -32.0f, -12.0f}, 0.0145f},
    {332.0f, 280.0f, {29.0f, -36.0f, -14.0f}, 0.0125f},
    {324.0f, 279.0f, {25.0f, -28.0f, -10.0f}, 0.0145f},
    {322.0f, 284.0f, {29.0f, -30.0f, -14.0f}, 0.0125f},
    {347.0f, 273.0f, {25.0f, -34.0f, -12.0f}, 0.015f},
};
// Zero-valued aggregate defaults from the original resource pool.
static const int kCounters[5] = {
    0, 0, 0, 0, 0,
};
static const int kWork[16] = {
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
};
static const int kDigits[4] = {
    0, 0, 0, 0,
};
static const float kDigitPositions[3][4] = {
    {268.5f, 213.5f, 158.5f, 103.5f},
    {360.5f, 305.5f, 250.5f, -100.0f},
    {375.0f, 328.0f, 286.0f, 244.0f},
};

static inline const ItemPose *ItemPoses() {
    return kItemPoses;
}

static inline InputState *GetInput() {
    return g_pInputState == 0 ? (InputState *)0 : g_pInputState;
}

static inline void SetInput(unsigned char en) {
    InputState *in = GetInput();
    in->enabled = en;
    in->held = 0;
    in->edge = 0;
}

static inline unsigned int PackColor(int r, int g, int b, unsigned char a) {
    return ((r & 0xFF) << 24) | ((g & 0xFF) << 16) | ((b & 0xFF) << 8) | a;
}

#include "game/CoinMilageFadeTrack.h"

#define MENUNODE_FRAME_DT 0.0165f
#include "game/types/clMenuNode.h"
inline nsMenuUtil::clMenuNode::~clMenuNode() { delete sprite; }
typedef nsMenuUtil::clMenuNode FadeObj;

#include "game/types/nsMenuUtilNodes.h"
/* nsMenuUtil::clFilterNode's inline members, with this unit's constants. */
inline nsMenuUtil::clFilterNode::~clFilterNode() {}
inline void nsMenuUtil::clFilterNode::Draw() {
    ResCtrl ctrl;
    ctrl.mode = 2;
    ctrl.width = 640.0f;
    ctrl.height = 480.0f;
    ctrl.Show(320.0f, 240.0f, 1.0f);
    unsigned char a = (unsigned char)(255.0f * tracks[0].value);
    ctrl.SetColor((r << 24) | (g << 16) | (b << 8) | a);
    SpriteHandle_DrawOnce(&ctrl, layer);
}
typedef nsMenuUtil::clFilterNode FilterNode;

/* clGetCoinLine (0x4E8): one line of the coin breakdown. */
struct clGetCoinLine : FadeObj {
    int value;
    int add;
    clCSModel *model;
    float rot;
    std::auto_ptr<Sprite> spr;
    ResCtrl digits[3];
    ResCtrl glow[3];
    TextSprite text;
    int timer;
    int flashTimer;
    unsigned char flash;
    unsigned char pad4E5[3]; /* tail padding, named so a derived class cannot use it */
    void Update();
    clGetCoinLine(const char *label, int n, float y, clCSModel *m);
    ~clGetCoinLine() {}
    void Layout(float y);
    void Draw();
    void Bump(int n) {
        add = n;
        flash = 1;
        flashTimer = 0;
    }
};

/* clGetSumLine (0x548): the total line. */
struct clGetSumLine : clGetCoinLine {
    ~clGetSumLine();
    unsigned char perfect;
    ResCtrl label;
    std::auto_ptr<Sprite> bar;
    clGetSumLine(int n, unsigned char p, float y);
    void Draw();
};

/* clCoinPerfect (0x3C0): the "perfect" bonus label. */
struct clCoinPerfect : FadeObj {
    ~clCoinPerfect();
    TextSprite text;
    ResCtrl r[3];
    clCoinPerfect(int n) {
        tracks[0].Set(0.0f, 1.0f, 0.2f);
        r[0].resId = (short)(n % 10 + 0x14BA);
        r[0].Show(584.5f, 138.0f, 1.0f);
        r[0].scaleX = 0.6f;
        r[0].scaleY = 0.6f;
        r[2].resId = 0x14C9;
        r[2].Show(560.5f, 138.0f, 1.0f);
        r[2].scaleX = 0.4f;
        r[2].scaleY = 0.4f;
        TexMgr_SetTexture(&text, "%s ", GetTextureByIdAndLang(0x72, -1));
        text.font = 1;
        TexMgr_SetScale(&text, 0.833f, 0.833f);
        TexMgr_SetPos(&text, 544.5f, 138.0f);
        TexMgr_SetAlign(&text, 2);
        TexMgr_ApplyAlign(&text);
        SoundMgr_Play(0x1B);
    }
    void Update();
    void Draw();
};

/* clGetCoinSum (0x6E8): the coin mileage total. */
struct clGetCoinSum : FadeObj {
    ~clGetCoinSum();
    int value;
    std::auto_ptr<Sprite> spr;
    ResCtrl r[2];
    ResCtrl digits[5];
    TextSprite text;
    ResCtrl glow[5];
    unsigned char flash;
    unsigned char done;
    int timer;
    clGetCoinSum();
    void Layout();
    void Update();
    void Draw();
    void Flash() {
        flash = 1;
        done = 0;
        timer = 0;
    }
};

/* Window that shows one unlocked item (0x1190). */
struct ItemWnd {
    /* state: what Update runs */
    enum State {
        STATE_IDLE = 0,
        STATE_OPEN = 1,     /* Open */
        STATE_SHOW = 2,     /* ShowItem / ShowTicket / ShowKart / ShowOther */
        STATE_CLOSE = 3
    };
    int coins;
    int state;
    int timer;
    int sub;
    CoinMilestone *entry;
    int itemId;
    clCSModel *kart;
    clCSOrgKartModel *item;
    Sprite *spr[3];
    TextManager texts[7];
    ResCtrl label;
    int labelLayer;
    ResCtrl digits[4];
    ResCtrl fade;
    ItemWnd();
    ~ItemWnd() {
        for (int i = 0; i < 3; i++) {
            if (spr[i] != 0) {
                delete spr[i];
                spr[i] = 0;
            }
        }
        if (kart) {
            delete kart;
            kart = 0;
        }
        if (item) {
            delete item;
            item = 0;
        }
    }
    void Setup(int n, CoinMilestone *e);
    void Update();
    void Open();
    void ShowKart();
    void ShowItem();
    void ShowTicket();
    void ShowOther();
    void SetTextAlpha(unsigned int c) {
        digits[0].SetColor(c);
        digits[1].SetColor(c);
        digits[2].SetColor(c);
        digits[3].SetColor(c);
    }
    void Draw() {
        /* one counter for all three loops: its later ranges are split-off
           temps numbered below the loop pointers (regalloc_patterns 73) */
        int i;
        for (i = 0; i < 3; i++) {
            if (spr[i] != 0) {
                spr[i]->Draw();
            }
        }
        void *mgr = TextRenderer_GetInstance();
        for (i = 0; i < 7; i++) {
            TextRenderer_Draw(mgr, &texts[i], 5);
        }
        for (i = 0; i < 4; i++) {
            SpriteHandle_DrawOnce(&digits[i], 5);
        }
        SpriteHandle_DrawOnce(&label, labelLayer);
        SpriteHandle_DrawOnce(&fade, 3);
    }
};

/* "N more coins to the next item" window (0x1CC). */
struct NextWnd {
    enum State {
        STATE_IDLE = 0,
        STATE_FADE_IN = 1,
        STATE_INTRO = 2,     /* spr[0] plays its opening animation */
        STATE_COUNT = 3,     /* Count */
        STATE_OUTRO = 4,     /* spr[0] plays its closing animation */
        STATE_FADE_OUT = 5
    };
    Sprite *spr[2];
    ResCtrl back;
    ResCtrl label;
    ResCtrl digits[3];
    int value;
    int state;
    int timer;
    NextWnd();
    ~NextWnd() {
        for (int i = 0; i < 2; i++) {
            if (spr[i] != 0) {
                delete spr[i];
                spr[i] = 0;
            }
        }
    }
    void Start(int n);
    void Update();
    void Count();
    void SetDigitColor(unsigned int c) {
        digits[0].SetColor(c);
        digits[1].SetColor(c);
        digits[2].SetColor(c);
    }
    void Draw() {
        if (state != STATE_IDLE) {
            SpriteHandle_DrawOnce(&back, 3);
            SpriteHandle_DrawOnce(&label, 4);
            int i;
            for (i = 0; i < 3; i++) {
                SpriteHandle_DrawOnce(&digits[i], 5);
            }
            for (i = 0; i < 2; i++) {
                if (spr[i] != 0) {
                    spr[i]->Draw();
                }
            }
        }
    }
};

struct MilageCoin {
    float x;
    float y;
    float z;
    float vy;
    float vx;
    float rot;
    float vrot;
    unsigned char bounced;
};

#include "game/types/clSceneInterface.h"
typedef clSceneInterface SceneBase;

struct clCSSceneCoinMilage : SceneBase {
    /* state: the step Update runs */
    enum State {
        STATE_INTRO = 0,     /* waits for the item display */
        STATE_COINS = 1,     /* StateCoins */
        STATE_LINES = 2,     /* StateLines */
        STATE_SUM = 3,       /* StateSum */
        STATE_ITEMS = 4,     /* StateItems */
        STATE_NEXT = 5,      /* StateNext */
        STATE_SYNC = 6,      /* versus: wait for the other cabinets */
        STATE_FADE_OUT = 7,
        STATE_DONE = 8
    };
    MilageCoin coins[30];
    int numCoins;
    clCSModel *model;
    int startMilage;
    int milage;
    int earned;
    int bonus1;
    int bonus2;
    int pad3E4;
    int perfectCoins;
    unsigned char hasPerfect;
    unsigned char hasBonus1;
    unsigned char hasBonus2;
    int counter;
    int itemIndex;
    int state;
    int sub;
    int timer;
    int wait;
    int tick;
    clGetCoinSum *sum;
    ItemWnd *wnd;
    NextWnd *next;
    clGetCoinLine *lines[4];
    clCoinPerfect *perfect;
    std::vector<FadeObj *> nodes;
    void Draw();
    clCSSceneCoinMilage();
    ~clCSSceneCoinMilage();
    void Destroy();
    void Update();
    void StateNext();
    void StateItems();
    void StateSum();
    void StateLines();
    void StateCoins();
    int Total() {
        int n = earned;
        if (hasBonus1 == 1) {
            n += bonus1;
        }
        if (hasBonus2 == 1) {
            n += bonus2;
        }
        if (hasPerfect == 1) {
            n += perfectCoins;
        }
        return n;
    }
};

#include "game/singleton.h"
#include "game/PCBCheck.h"
#include "game/BootDispatcher.h"
#include "game/KartPreview.h"

static inline void SetTicketText(ItemWnd *w, const char *name) {
    TexMgr_SetTexture(&w->texts[0], GetTextureByIdAndLang(0x5F, -1), name);
}

static inline void FormatItemNames(char *buf, int first, int second) {
    sprintf(buf, "%s\201\225%s", Chara_GetName(first, -1), Chara_GetName(second, -1));
}

static inline void SetItemLabels(ItemWnd *w, unsigned int color) {
    w->label.SetColor(color);
    w->SetTextAlpha(color);
}

static inline void SetItemSprites(ItemWnd *w, float alpha) {
    w->spr[1]->alpha = alpha;
    w->spr[2]->alpha = alpha;
}

extern "C" clCSSceneCoinMilage *clCSSceneCoinMilage_Create(void);
void clGetCoinSum::Draw() {
        (spr.get())->Draw();
        if (isJapanese() == 0) {
            SpriteHandle_DrawOnce(&r[0], 1);
        } else {
            TextRenderer_Draw(TextRenderer_GetInstance(), &text, 1);
        }
        SpriteHandle_DrawOnce(&r[1], 1);
        for (int i = 0; i < 5; i++) {
            SpriteHandle_DrawOnce(&digits[i], 1);
            SpriteHandle_DrawOnce(&glow[i], 1);
        }
    }
void clGetCoinSum::Layout() {
    float px = tracks[3].value;
    float py = tracks[4].value;
    int n = 1;
    Int5 d = *(const Int5 *)kCounters;
    d.v[0] = value % 10;
    d.v[1] = value / 10 % 10;
    d.v[2] = value / 100 % 10;
    d.v[3] = value / 1000 % 10;
    d.v[4] = value / 10000 % 10;
    if (d.v[4] != 0) {
        n = 5;
    } else if (d.v[3] != 0) {
        n = 4;
    } else if (d.v[2] != 0) {
        n = 3;
    } else if (d.v[1] != 0) {
        n = 2;
    }
    float x = 138.0f + px;
    float y = 8.5f + py;
    for (int i = 0; i < 5; i++) {
        ResCtrl_Clear(&digits[i]);
        digits[i].Show(x, y, 1.0f);
        digits[i].scaleX = 1.1f;
        digits[i].scaleY = 1.1f;
        digits[i].resId = i >= n ? 0x1ECD : d.v[i] + 0x14BA;
        x -= 42.0f;
    }
    if (flash == 1) {
        int a = 0;
        if (timer <= 20) {
            a = 0;
        } else if (timer <= 40) {
            a = (int)(300.0f * ((timer - 20) / 20.0f));
        } else if (timer <= 60) {
            a = (int)(300.0f * (1.0f - (timer - 40) / 20.0f));
        }
        if (a > 0xFF) {
            a = 0xFF;
        }
        for (int i = 0; i < 5; i++) {
            glow[i] = digits[i];
            glow[i].mode = 3;
            glow[i].SetColor(PackColor(0xFF, 0xFF, 0xFF, a));
        }
        if (timer >= 110) {
            timer = 0;
            flash = 0;
            done = 1;
        }
    }
}
void clGetCoinSum::Update() {
        float x = tracks[3].value;
        float y = tracks[4].value;
        if (isJapanese() == 0) {
            r[0].Show(x - 201.0f, y - 28.5f, 1.0f);
        } else {
            TexMgr_SetPos(&text, x - 250.0f, y - 28.5f);
        }
        r[1].Show(215.0f + x, 8.5f + y, 1.0f);
        Layout();
        spr->SetPos(tracks[3].value, tracks[4].value);
        (spr.get())->AdvanceAnim(0.0165f);
        if (timer < 240) {
            timer++;
        }
    }
clGetCoinSum::~clGetCoinSum() {}
void clCoinPerfect::Draw() {
        TextRenderer_Draw(TextRenderer_GetInstance(), &text, 1);
        for (int i = 0; i < 3; i++) {
            SpriteHandle_DrawOnce(&r[i], 1);
        }
    }
void clCoinPerfect::Update() {
        int a = (int)(255.0f * tracks[0].value);
        text.color = PackColor(0xE0, 0x20, 0x20, a);
        unsigned int c = PackColor(0xFF, 0x55, 0x55, a);
        r[0].SetColor(c);
        r[1].SetColor(c);
        r[2].SetColor(c);
    }
clCoinPerfect::~clCoinPerfect() {}
void clGetSumLine::Draw() {
        float x = tracks[3].value;
        float y = tracks[4].value;
        clGetCoinLine::Draw();
        if (perfect) {
            bar->SetPos(x - 20.0f, y - 40.0f);
        } else {
            bar->SetPos(x - 20.0f, y - 30.0f);
        }
        (bar.get())->Draw();
        if (isJapanese() == 0) {
            label.Show(43.0f + x, y - 1.0f, 1.0f);
        } else {
            label.Show(27.0f + x, y - 1.0f, 1.0f);
        }
        SpriteHandle_DrawOnce(&label, 1);
    }
clGetSumLine::~clGetSumLine() {}
void clGetCoinLine::Draw() {
        float x = tracks[3].value;
        float y = tracks[4].value;
        spr->SetPos(x, y);
        (spr.get())->Draw();
        SpriteHandle_DrawSingleLayer(1);
        if (model != 0) {
            model->SetScreenPos(x - 285.0f, 23.0f + y);
            model->SetPos(0.0f, 0.0f, (-2.0f));
            model->SetRotation(0.0f, 0.017453292f * rot, 0.0f);
            model->SetScale(0.015f, 0.015f, 0.015f);
            model->Draw();
        }
        Layout(y);
        for (int i = 0; i < 3; i++) {
            SpriteHandle_DrawOnce(&digits[i], 1);
        }
        if (flash) {
            for (int i = 0; i < 3; i++) {
                SpriteHandle_DrawOnce(&glow[i], 1);
            }
        }
        void *mgr = TextRenderer_GetInstance();
        TexMgr_SetPos(&text, x - 230.0f, y - 2.0f);
        TextRenderer_Draw(mgr, &text, 1);
    }
void clGetCoinLine::Update() {
        rot += 3.0f;
        if (rot >= 360.0f) {
            rot -= 360.0f;
        }
        (spr.get())->AdvanceAnim(0.0165f);
        if (timer < 80) {
            timer++;
        }
        if (timer == 70) {
            SoundMgr_Play(0x1B);
        }
        if (flash) {
            flashTimer++;
        }
    }
ItemWnd::ItemWnd()
    : state(0), timer(0), sub(0), entry(0), itemId(0), kart(0), item(0), labelLayer(5) {
    spr[0] = 0;
    spr[1] = 0;
    spr[2] = 0;
    spr[0] = new Sprite(0x192, 1, 0);
    spr[0]->SetPos(320.0f, 260.0f);
    spr[0]->layer = 4;
    spr[0]->alpha = 0.0f;
    label.resId = 0x1ECD;
    fade.mode = 2;
    fade.width = 640.0f;
    fade.height = 480.0f;
    fade.Show(320.0f, 240.0f, 1.0f);
    fade.SetColor(0);
    for (int i = 0; i < 3; i++) {
        texts[i].advance = (-3.0f);
        texts[i].font = 1;
        TexMgr_SetAlign(&texts[i], 1);
    }
    if (isJapanese() == 0) {
        TexMgr_SetPos(&texts[0], 320.0f, 341.0f);
        TexMgr_SetPos(&texts[1], 320.0f, 365.0f);
        TexMgr_SetPos(&texts[2], 320.0f, 389.0f);
    } else {
        TexMgr_SetPos(&texts[0], 350.0f, 341.0f);
        TexMgr_SetPos(&texts[1], 350.0f, 365.0f);
        TexMgr_SetPos(&texts[2], 350.0f, 389.0f);
    }
    texts[3].advance = (-1.0f);
    texts[4].advance = (-1.0f);
    texts[5].advance = (-1.0f);
    texts[6].advance = (-1.0f);
}
NextWnd::NextWnd() : value(0), state(STATE_IDLE), timer(0) {
    spr[0] = 0;
    spr[1] = 0;
    spr[0] = new Sprite(0x12, 1, 0);
    spr[1] = new Sprite(0x149, 1, 0);
    spr[0]->alpha = 0.0f;
    spr[1]->alpha = 0.0f;
    spr[0]->layer = 4;
    spr[1]->layer = 5;
    spr[0]->SetPos(320.0f, 260.0f);
    spr[1]->SetPos(320.0f, 240.0f);
    spr[1]->SetAnimParam(0x1931, 0x1ECD);
    spr[1]->SetAnimParam(0x1932, 0x1ECD);
    back.mode = 2;
    back.width = 640.0f;
    back.height = 480.0f;
    back.Show(320.0f, 240.0f, 1.0f);
    back.SetColor(0);
    label.Show(320.0f, 260.0f, 1.0f);
    label.resId = 0x1E88;
    label.SetColor(0xFFFFFF00);
}
clCSSceneCoinMilage::clCSSceneCoinMilage()
    : numCoins(0), model(new clCSModel((void *)"mario_coin.dat", 1)), startMilage(0), perfectCoins(0), hasPerfect(0), hasBonus1(0),
      hasBonus2(0), counter(0), itemIndex(-1), state(0), sub(0), timer(0), wait(0), sum(0), wnd(0), next(0) {
    if (!IsCardValid()) {
        state = STATE_DONE;
        done = 1;
        return;
    }
    if (g_cupId >= CUP_MR_CHALLENGE) {
        AddCoinsFromExtraStage();
    } else if (g_gameMode != GAMEMODE_TA) {
        CalcEarnedCoins();
    }
    CheckEarnedCoinMilestones(&g_playerData);
    AddCoinMilage(&g_playerData, GetEarnedCoins());
    SetInput(1);
    ItemDisplay_GetOrCreate();
    {
        ItemDisplay *d = ItemDisplay_GetOrCreate();
        d->styleId = 2;
    }
    PreviewModel_InitLists();
    for (int i = 0; i < 4; i++) {
        lines[i] = 0;
    }
    perfect = 0;
    for (int i = 0; i < 30; i++) {
        coins[i].x = (rand() % 6400) / 10.0f;
        coins[i].y = (-100.0f);
        coins[i].z = (rand() % 500) / 1000.0f;
        coins[i].vy = 0.01f * (rand() % 300) + 5.0f;
        coins[i].rot = rand() % 360;
        coins[i].bounced = 0;
        coins[i].vx = 0.0f;
        float v = 0.01f * (rand() % 1600 - 800);
        if (v >= 0.0f) {
            v += 1.0f;
        } else {
            v -= 1.0f;
        }
        coins[i].vrot = v;
    }
    int c = GetCoinMilageBeforeRace();
    counter = c;
    startMilage = c;
    milage = GetCoinMilage(&g_playerData);
    perfectCoins = GetWinBonus();
    earned = GetBaseCoins();
    if (g_gameMode == GAMEMODE_TA) {
        bonus1 = GetBattleBonus();
        bonus2 = GetExtraBattleBonus();
    } else if (g_gameMode == GAMEMODE_GP) {
        bonus1 = GetPositionBonus();
        bonus2 = GetCoinCount();
    } else {
        bonus1 = GetPositionBonus();
        bonus2 = -1;
    }
    if (bonus1 >= 0) {
        hasBonus1 = 1;
    }
    if (bonus2 >= 0) {
        hasBonus2 = 1;
    }
    if (perfectCoins > 0) {
        hasPerfect = 1;
    }
    model->SetRotation(0.017453292f * kOrigin[0], 0.017453292f * kOrigin[1], 0.017453292f * kOrigin[2]);
    model->SetScale(0.005f, 0.005f, 0.005f);
    model->SetAlpha(1.0f);
    model->SetScreenScale(0.0f, 1.0f);
    FadeObj *fill = new FilterNode;
    fill->tracks[0].Set(1.0f, 0.0f, 0.033333335f);
    nodes.push_back(fill);
    itemIndex = CoinMilestone_FindIndex(startMilage);
    wnd = new ItemWnd;
    next = new NextWnd;
    TextSprite tmp;
    tmp.font = 1;
    TexMgr_SetTexture(&tmp, GetTextureByIdAndLang(0x6C, -1));
    TexMgr_Apply(&tmp);
    TexMgr_SetTexture(&tmp, GetTextureByIdAndLang(0x72, -1));
    TexMgr_Apply(&tmp);
    if (g_gameMode == GAMEMODE_TA) {
        TexMgr_SetTexture(&tmp, GetTextureByIdAndLang(0x71, -1));
        TexMgr_Apply(&tmp);
        TexMgr_SetTexture(&tmp, GetTextureByIdAndLang(0x70, -1));
        TexMgr_Apply(&tmp);
    } else {
        TexMgr_SetTexture(&tmp, GetTextureByIdAndLang(0x6E, -1));
        TexMgr_Apply(&tmp);
        TexMgr_SetTexture(&tmp, GetTextureByIdAndLang(0x6F, -1));
        TexMgr_Apply(&tmp);
    }
    InitRumbleController(1);
    SetRumbleOutput(0, 1);
    CardSession_AbortForService();
    CardSession_Start(0);
}
clCSSceneCoinMilage::~clCSSceneCoinMilage() {
    delete wnd;
    delete next;
    for (std::vector<FadeObj *>::iterator it = nodes.begin(); it != nodes.end(); it++) {
        delete *it;
    }
    delete model;
    SetInput(0);
    ItemDisplay_Destroy();
    g_flashFx->Hide();
    SetRumbleOutput(0, 0);
    DestroyRumbleController();
}
extern "C" clCSSceneCoinMilage *clCSSceneCoinMilage_Create(void) {
    return new clCSSceneCoinMilage;
}
void clCSSceneCoinMilage::Destroy() {
    delete this;
}
void ItemWnd::Open() {
    switch (sub) {
    case 0: {
        int a = (int)(144.0f * (timer / 10.0f));
        fade.SetColor((unsigned char)a);
        if (timer >= 10) {
            sub++;
            timer = 0;
            spr[0]->alpha = 1.0f;
            spr[0]->scaleX = 0.0f;
            spr[0]->scaleY = 0.0f;
        }
        return;
    }
    case 1: {
        float f = timer / 15.0f;
        float c = 1.0f - (float)cos(0.017453292f * (90.0f * f));
        c = c * c;
        spr[0]->scaleX = c;
        spr[0]->scaleY = c;
        spr[0]->alpha = f * f;
        if (timer >= 15) {
            sub = 0;
            timer = 0;
            state = STATE_SHOW;
            if (spr[2] != 0) {
                delete spr[2];
                spr[2] = 0;
            }
            spr[2] = new Sprite(0x14A, 1, 0);
            spr[2]->SetPos(320.0f, 240.0f);
            spr[2]->layer = 5;
            spr[2]->alpha = 0.0f;
            spr[2]->SetAnimParam(0x1931, 0x1ECD);
            spr[2]->SetAnimParam(0x1932, 0x1ECD);
            spr[2]->SetAnimParam(0x1933, 0x1ECD);
            spr[2]->SetAnimParam(0x1934, 0x1ECD);
            int d[4];
            struct Digits4 { int v[4]; };
            *(struct Digits4 *)d = *(const struct Digits4 *)kDigits;
            d[0] = coins % 10;
            d[1] = coins / 10 % 10;
            d[2] = coins / 100 % 10;
            d[3] = coins / 1000 % 10;
            if (d[3] == 0) {
                d[3] = -1;
            }
            if (d[2] == 0 && d[3] < 0) {
                d[2] = -1;
            }
            int row = 0;
            if (isJapanese() == 1) {
                if (d[3] < 0) {
                    row = 1;
                } else {
                    row = 2;
                }
            }
            const float *xs = kDigitPositions[row];
            for (int i = 0; i < 4; i++) {
                ResCtrl_Clear(&digits[i]);
                if (d[i] < 0) {
                    digits[i].resId = 0x1ECD;
                } else {
                    digits[i].resId = (short)(d[i] + 0x1931);
                }
                digits[i].Show(xs[i], 146.0f, 1.0f);
                digits[i].SetColor(0xFFFFFF00);
            }
        }
        break;
    }
    }
}
/* The colour with its alpha byte replaced. */
static inline unsigned int WithAlpha(unsigned int color, int alpha) {
    return (color & 0xFFFFFF00u) | (alpha & 0xFF);
}
void ItemWnd::ShowItem() {
    float f = 0.0f;
    bool pressed = SINGLETON_INSTANCE(g_pInputState)->held == 1;
    switch (sub) {
    case 0: {
        int a = Item_GetTier(itemId);
        int b = Item_GetOverlayIcon(itemId);
        short ra = a >= 0 ? a + 0x17A3 : -1;
        short rb = b >= 0 ? b + 0x1E1D : -1;
        ItemClass_GetColor(a);
        if (spr[1] != 0) {
            delete spr[1];
            spr[1] = 0;
        }
        spr[1] = new Sprite(0x19F, 1, 0);
        spr[1]->SetPos(386.0f, 256.0f);
        spr[1]->SetAnimParam(0x1E1D, rb);
        spr[1]->SetAnimParam(0x17A4, ra);
        spr[1]->SetAnimParam(0x13B9, (short)Item_GetIconSprite(itemId, 0));
        spr[1]->layer = 5;
        spr[1]->alpha = 0.0f;
        float pos[12];
        char buf[0x40]; // SpriteAnim_Sample writes a 0x30-byte sprite node record.
        spr[1]->Sample(0x1ECD, (SpriteAnimSample *)pos);
        TexMgr_SetPos(&texts[3], pos[0], pos[1]);
        spr[1]->Sample(0x1ECF, (SpriteAnimSample *)pos);
        TexMgr_SetPos(&texts[4], pos[0], pos[1]);
        spr[1]->Sample(0x1ED1, (SpriteAnimSample *)pos);
        TexMgr_SetPos(&texts[5], pos[0], pos[1]);
        spr[1]->Sample(0x1ED3, (SpriteAnimSample *)pos);
        TexMgr_SetPos(&texts[6], pos[0], pos[1]);
        TexMgr_SetTexture(&texts[3], Item_GetLocalizedName(itemId));
        TexMgr_SetTexture(&texts[4], Item_GetLocalizedVariantText(itemId, 0));
        TexMgr_SetTexture(&texts[5], Item_GetLocalizedVariantText(itemId, 1));
        TexMgr_SetTexture(&texts[6], Item_GetLocalizedVariantText(itemId, 2));
        struct Buf40 { char c[0x40]; };
        *(struct Buf40 *)buf = *(const struct Buf40 *)kWork;
        int kind = ItemUnlockGrid_FindRow(itemId);
        switch (kind) {
        case -1:
            break;
        case 0:
        case 1: {
            FormatItemNames(buf, 0, 1);
            break;
        }
        case 8:
        case 9: {
            FormatItemNames(buf, 8, 9);
            texts[1].advance = (-4.0f);
            break;
        }
        default:
            strcpy(buf, Chara_GetName(kind, -1));
            break;
        }
        if (kind == -1) {
            TexMgr_SetTexture(&texts[1], GetTextureByIdAndLang(0x5E, -1));
        } else {
            TexMgr_SetTexture(&texts[1], GetTextureByIdAndLang(0x5D, -1), buf);
        }
        TexMgr_ApplyAlign(&texts[1]);
        spr[1]->SetAnimParam(0x1ECF, 0x1ECD);
        spr[1]->SetAnimParam(0x1ED1, 0x1ECD);
        spr[1]->SetAnimParam(0x1ED3, 0x1ECD);
        texts[3].color = 0xE0202000;
        texts[4].color = 0xFFFFFF00;
        texts[5].color = 0xFFFFFF00;
        texts[6].color = 0xFFFFFF00;
        ResCtrl_Clear(&label);
        label.resId = 0x1D5E;
        label.Show(200.0f, 260.0f, 1.0f);
        label.SetColor(0xFFFFFF00);
        labelLayer = 5;
        sub++;
        timer = 0;
        break;
    }
    case 1: {
        /* const, so that both colours start as copies of one register */
        const unsigned int white = 0xFFFFFF00;
        unsigned int textColor = white;
        unsigned int labelColor = white;
        float alpha = timer / 15.0f;
        SetItemSprites(this, alpha);
        f = alpha;
        int a = (int)(255.0f * f);
        texts[3].color = PackColor(0xE0, 0x20, 0x20, a);
        labelColor = (labelColor & 0xFFFFFF00u) | (unsigned char)a;
        textColor = WithAlpha(textColor, a);
        texts[4].color = textColor;
        texts[5].color = textColor;
        texts[6].color = textColor;
        SetItemLabels(this, labelColor);
        if (timer >= 15) {
            spr[2]->alpha = 1.0f;
            spr[1]->alpha = 1.0f;
            timer = 0;
            sub++;
        }
        break;
    }
    case 2:
        f = 1.0f;
        if (timer >= 200 || pressed) {
            sub++;
            timer = 0;
        }
        break;
    case 3: {
        const unsigned int white = 0xFFFFFF00;
        unsigned int textColor = white;
        unsigned int labelColor = white;
        float alpha = 1.0f - timer / 10.0f;
        SetItemSprites(this, alpha);
        f = alpha;
        int a = (int)(255.0f * f);
        texts[3].color = PackColor(0xE0, 0x20, 0x20, a);
        labelColor = (labelColor & 0xFFFFFF00u) | (unsigned char)a;
        textColor = WithAlpha(textColor, a);
        texts[4].color = textColor;
        texts[5].color = textColor;
        texts[6].color = textColor;
        SetItemLabels(this, labelColor);
        if (timer >= 10) {
            label.resId = -1;
            sub = 0;
            timer = 0;
            state = STATE_CLOSE;
            if (spr[1] != 0) {
                delete spr[1];
                spr[1] = 0;
            }
            TexMgr_SetTexture(&texts[0], "");
            TexMgr_SetTexture(&texts[1], "");
            TexMgr_SetTexture(&texts[2], "");
            texts[1].advance = (-3.0f);
        }
        break;
    }
    }
    if (kart != 0) {
        kart->SetAlpha(f);
        PreviewModel_Queue(kart, 5);
    }
}
void ItemWnd::ShowTicket() {
    bool pressed = GetInput()->held == 1;
    switch (sub) {
    case 0: {
        if (spr[1] != 0) {
            delete spr[1];
            spr[1] = 0;
        }
        spr[1] = new Sprite(0x1B3, 1, 0);
        spr[1]->SetPos(320.0f, 258.0f);
        spr[1]->SetAnimParam(0xC3F, (short)CoinTicket_GetAnimId(CoinMilestone_GetTicket(entry->param)));
        spr[1]->layer = 5;
        spr[1]->alpha = 0.0f;
        SetTicketText(this, CoinTicket_GetText(entry->param));
        TexMgr_ApplyAlign(&texts[0]);
        TexMgr_SetTexture(&texts[1], GetTextureByIdAndLang(0x60, -1));
        TexMgr_ApplyAlign(&texts[1]);
        sub++;
        timer = 0;
        break;
    }
    case 1: {
        float f = timer / 15.0f;
        spr[1]->alpha = f;
        spr[2]->alpha = f;
        SetTextAlpha(PackColor(0xFF, 0xFF, 0xFF, (int)(255.0f * f)));
        if (timer >= 15) {
            spr[2]->alpha = 1.0f;
            spr[1]->alpha = 1.0f;
            SetTextAlpha(0xFFFFFFFF);
            timer = 0;
            sub++;
        }
        break;
    }
    case 2:
        if (timer >= 200 || pressed) {
            sub++;
            timer = 0;
        }
        break;
    case 3: {
        float f = 1.0f - timer / 10.0f;
        spr[1]->alpha = f;
        spr[2]->alpha = f;
        SetTextAlpha(PackColor(0xFF, 0xFF, 0xFF, (int)(255.0f * f)));
        if (timer >= 10) {
            state = STATE_CLOSE;
            sub = 0;
            timer = 0;
            if (spr[1] != 0) {
                delete spr[1];
                spr[1] = 0;
            }
            SetTextAlpha(0xFFFFFF00);
            TexMgr_SetTexture(&texts[0], "");
            TexMgr_SetTexture(&texts[1], "");
            TexMgr_SetTexture(&texts[2], "");
        }
        break;
    }
    }
}
void ItemWnd::ShowOther() {
    bool pressed = SINGLETON_INSTANCE(g_pInputState)->held == 1;
    switch (sub) {
    case 0: {
        if (spr[1] != 0) {
            delete spr[1];
            spr[1] = 0;
        }
        ResCtrl_Clear(&label);
        const char *name = Chara_GetName(CoinMilestone_GetChara(entry->param), -1);
        if (entry->type == 3) {
            TexMgr_SetTexture(&texts[0], GetTextureByIdAndLang(0x61, -1), name);
            TexMgr_SetTexture(&texts[1], GetTextureByIdAndLang(0x62, -1));
            label.resId = 0x1ECD;
        } else {
            TexMgr_SetTexture(&texts[0], GetTextureByIdAndLang(0x63, -1), name);
            TexMgr_SetTexture(&texts[1], GetTextureByIdAndLang(0x64, -1));
            label.resId = 0x1D5C;
            if (spr[1] != 0) {
                delete spr[1];
                spr[1] = 0;
            }
            spr[1] = new Sprite(0x21, 1, 0);
            spr[1]->SetPos(320.0f, 260.0f);
            spr[1]->layer = 6;
            spr[1]->alpha = 1.0f;
        }
        if (item != 0) {
            ObjGroup_SetColor(item, 1.0f, 1.0f, 1.0f, 0.0f);
        }
        TexMgr_ApplyAlign(&texts[0]);
        TexMgr_ApplyAlign(&texts[1]);
        label.SetColor(0xFFFFFF00);
        label.Show(320.0f, 260.0f, 1.0f);
        labelLayer = 6;
        sub++;
        timer = 0;
        break;
    }
    case 1: {
        float f = timer / 15.0f;
        spr[2]->alpha = f;
        if (item != 0) {
            ObjGroup_SetAlpha(item, f);
        }
        SetTextAlpha(PackColor(0xFF, 0xFF, 0xFF, (int)(255.0f * f)));
        if (timer >= 15) {
            spr[2]->alpha = 1.0f;
            timer = 0;
            sub++;
            if (item != 0) {
                ObjGroup_SetAlpha(item, 1.0f);
            }
        }
        break;
    }
    case 2: {
        float s = 1.0f;
        float f = timer / 15.0f;
        if (entry->type == 4) {
            s = s - 0.4f * f;
        }
        if (item != 0) {
            ObjGroup_SetColor(item, s, s, s, 1.0f);
        }
        label.SetColor(PackColor(0xFF, 0xFF, 0xFF, (int)(255.0f * f)));
        if (timer >= 15) {
            label.SetColor(0xFFFFFFFF);
            timer = 0;
            sub++;
        }
        break;
    }
    case 3:
        if (timer >= 200 || pressed) {
            sub++;
            timer = 0;
        }
        break;
    case 4: {
        float f = 1.0f - timer / 10.0f;
        spr[2]->alpha = f;
        unsigned int c = PackColor(0xFF, 0xFF, 0xFF, (int)(255.0f * f));
        label.SetColor(c);
        SetTextAlpha(c);
        if (item != 0) {
            if (entry->type == 4) {
                ObjGroup_SetColor(item, 0.6f, 0.6f, 0.6f, f);
            } else {
                ObjGroup_SetColor(item, 1.0f, 1.0f, 1.0f, f);
            }
        }
        if (timer >= 10) {
            state = STATE_CLOSE;
            sub = 0;
            label.SetColor(0xFFFFFF00);
            label.resId = 0x1ECD;
            TexMgr_SetTexture(&texts[0], "");
            TexMgr_SetTexture(&texts[1], "");
            TexMgr_SetTexture(&texts[2], "");
            if (spr[1] != 0) {
                delete spr[1];
                spr[1] = 0;
            }
        }
        break;
    }
    }
    if (item != 0) {
        PreviewModel_Queue((clCSModel *)item, 5);
    }
}
void ItemWnd::ShowKart() {
    bool pressed = GetInput()->held == 1;
    switch (sub) {
    case 0:
        ResCtrl_Clear(&label);
        label.resId = 0x1D5D;
        label.SetColor(0xFFFFFF00);
        label.Show(320.0f, 260.0f, 1.0f);
        labelLayer = 5;
        TexMgr_SetTexture(&texts[0], GetTextureByIdAndLang(0x65, -1));
        TexMgr_ApplyAlign(&texts[0]);
        TexMgr_SetTexture(&texts[1], GetTextureByIdAndLang(0x66, -1));
        TexMgr_ApplyAlign(&texts[1]);
        sub++;
        timer = 0;
        break;
    case 1: {
        float f = timer / 15.0f;
        spr[2]->alpha = f;
        unsigned int c = PackColor(0xFF, 0xFF, 0xFF, (int)(255.0f * f));
        label.SetColor(c);
        SetTextAlpha(c);
        if (timer >= 15) {
            label.SetColor(0xFFFFFFFF);
            spr[2]->alpha = 1.0f;
            timer = 0;
            sub++;
        }
        break;
    }
    case 2:
        if (timer >= 200 || pressed) {
            sub++;
            timer = 0;
        }
        break;
    case 3: {
        float f = 1.0f - timer / 10.0f;
        spr[2]->alpha = f;
        unsigned int c = PackColor(0xFF, 0xFF, 0xFF, (int)(255.0f * f));
        label.SetColor(c);
        SetTextAlpha(c);
        if (timer >= 10) {
            state = STATE_CLOSE;
            sub = 0;
            TexMgr_SetTexture(&texts[0], "");
            TexMgr_SetTexture(&texts[1], "");
            ResCtrl_Clear(&label);
            label.resId = 0x1ECD;
            label.SetColor(0xFFFFFF00);
        }
        break;
    }
    }
}
void ItemWnd::Update() {
    switch (state) {
    case STATE_IDLE:
        return;
    case STATE_OPEN:
        Open();
        break;
    case STATE_SHOW:
        switch (entry->type) {
        case 1:
            ShowItem();
            break;
        case 0:
            ShowTicket();
            break;
        case 3:
        case 4:
            ShowOther();
            break;
        case 2:
            ShowKart();
            break;
        }
        break;
    case STATE_CLOSE:
        switch (sub) {
        case 0:
            sub++;
            timer = 0;
            if (spr[2] != 0) {
                delete spr[2];
                spr[2] = 0;
            }
            break;
        case 1: {
            float f = 1.0f - timer / 20.0f;
            float a = 144.0f * (f * f);
            fade.SetColor((unsigned char)(int)a);
            spr[0]->alpha = f;
            float c = 1.0f - (float)cos(0.017453292f * (90.0f * f));
            c = c * c;
            spr[0]->scaleX = c;
            spr[0]->scaleY = c;
            if (timer >= 20) {
                sub = 0;
                timer = 0;
                state = STATE_IDLE;
            }
            break;
        }
        }
        break;
    }
    timer++;
    for (int i = 0; i < 3; i++) {
        if (spr[i] != 0) {
            spr[i]->AdvanceAnim(0.0165f);
        }
    }
}
void NextWnd::Count() {
    bool pressed = GetInput()->held == 1;
    if (timer <= 10) {
        float f = timer / 10.0f;
        spr[1]->alpha = f;
        SetDigitColor(PackColor(0xFF, 0xFF, 0xFF, (int)(255.0f * f)));
    }
    if (timer > 10 && timer < 250 && pressed) {
        timer = 250;
    }
    if (timer >= 250 && timer >= 260) {
        float f = 1.0f - timer / 10.0f;
        spr[1]->alpha = f;
        SetDigitColor(PackColor(0xFF, 0xFF, 0xFF, (int)(255.0f * f)));
    }
    if (timer >= 260) {
        state = STATE_OUTRO;
        timer = 0;
        spr[0]->SetupAnim(0x11, 1, 0);
        spr[1]->alpha = 0.0f;
        label.SetColor(0xFFFFFF00);
        SetDigitColor(0xFFFFFF00);
    }
}
void NextWnd::Update() {
    switch (state) {
    case STATE_IDLE:
        return;
    case STATE_FADE_IN: {
        int a = (int)(144.0f * (timer / 10.0f));
        back.SetColor((unsigned char)a);
        if (timer >= 10) {
            state = STATE_INTRO;
            timer = 0;
            spr[0]->SetupAnim(0x12, 1, 0);
            spr[0]->alpha = 1.0f;
        }
        break;
    }
    case STATE_INTRO:
        if (spr[0]->IsPlaying() == 0) {
            spr[0]->Release();
            state = STATE_COUNT;
            timer = 0;
            spr[1]->SetAnimTime(0.0f);
            spr[1]->alpha = 0.0f;
            label.SetColor(0xFFFFFFFF);
        }
        break;
    case STATE_COUNT:
        Count();
        break;
    case STATE_OUTRO:
        if (spr[0]->IsPlaying() == 0) {
            timer = 0;
            state = STATE_FADE_OUT;
            spr[0]->alpha = 0.0f;
        }
        break;
    case STATE_FADE_OUT: {
        int a = (int)(144.0f * (1.0f - timer / 10.0f));
        back.SetColor((unsigned char)a);
        if (timer >= 10) {
            state = STATE_IDLE;
            timer = 0;
        }
        break;
    }
    }
    timer++;
    for (int i = 0; i < 2; i++) {
        if (spr[i] != 0) {
            spr[i]->AdvanceAnim(0.0165f);
        }
    }
}
void CoinMilage_FadeIn(FadeTrack *track);
void clCSSceneCoinMilage::Update() {
    switch (state) {
    case STATE_INTRO:
        if (timer == 30) {
            ItemDisplay_GetOrCreate()->Start(0x1ADB);
        }
        if (ItemDisplay_GetOrCreate()->state == ItemDisplay::STATE_SHOWN) {
            timer = 0;
            state = STATE_COINS;
        }
        break;
    case STATE_COINS:
        StateCoins();
        break;
    case STATE_LINES:
        StateLines();
        break;
    case STATE_SUM:
        StateSum();
        break;
    case STATE_ITEMS:
        StateItems();
        break;
    case STATE_NEXT:
        StateNext();
        break;
    case STATE_SYNC:
        SetSyncTarget(0x2F);
        if (IsSyncReached() == 1) {
            timer = 0;
            wait = 0;
            state = STATE_FADE_OUT;
        }
        break;
    case STATE_FADE_OUT:
        if (timer == 90) {
            CoinMilage_FadeIn(&nodes.at(0)->tracks[0]);
        }
        if (timer >= 120) {
            timer = 0;
            wait = 0;
            state = STATE_DONE;
            done = 1;
            ItemDisplay_GetOrCreate()->Stop();
            g_flashFx->Hide();
        }
        break;
    case STATE_DONE:
        done = 1;
        break;
    }
    timer++;
    if (state == STATE_ITEMS) {
        wnd->Update();
    }
    if (state == STATE_NEXT) {
        next->Update();
    }
    for (std::vector<FadeObj *>::iterator it = nodes.begin(); it != nodes.end(); it++) {
        (*it)->Tick();
    }
    if (GetInput()->held == 1) {
        SetRumbleMode(0, 1, 1);
    }
    RumbleUpdate();
}
void clCSSceneCoinMilage::Draw() {
    std::vector<FadeObj *>::iterator it;
    SpriteHandle_DrawAllLayersThunk2();
    SprSlot_ClearAll();
    if (state == STATE_ITEMS) {
        wnd->Draw();
    }
    if (state == STATE_NEXT) {
        next->Draw();
    }
    for (it = nodes.begin(); it != nodes.end(); it++) {
        (*it)->Render();
    }
    if (state == STATE_COINS) {
        for (int i = 0; i < numCoins; i++) {
            model->SetPos(0.0f, 0.0f, coins[i].z);
            model->SetScreenPos(coins[i].x, coins[i].y);
            model->SetRotation(0.0f, 0.017453292f * coins[i].rot, 0.0f);
            model->Draw();
        }
    }
}
void clCSSceneCoinMilage::StateCoins() {
    unsigned char end = 0;
    if (timer == 1) {
        SoundMgr_Play(0x72);
    }
    int landed = 0;
    for (int i = 0; i < numCoins; i++) {
        MilageCoin *c = &coins[i];
        if (c->y >= 640.0f) {
            landed++;
        } else {
            c->x += c->vx;
            c->y += c->vy;
            c->rot += c->vrot;
            c->vy += 0.8f;
            if (c->rot > 360.0f) {
                c->rot -= 360.0f;
            }
            if (c->rot < 0.0f) {
                c->rot += 360.0f;
            }
            if (c->bounced == 0 && c->y >= 480.0f) {
                c->bounced = 1;
                c->vy = 0.4f * -c->vy;
                c->vx = rand() % 2 ? 1.5f : (-1.5f);
            }
        }
    }
    if (--wait < 0) {
        if (numCoins < 30) {
            numCoins++;
            wait = rand() % 2 + 2;
        } else {
            wait = 0;
            if (landed == 30) {
                end = 1;
            }
        }
    }
    if (GetInput()->held == 1) {
        end = 1;
    }
    if (end == 1) {
        ClSound_FadeOut(0x72, 1);
        timer = 0;
        sub = 0;
        wait = 0;
        state = STATE_LINES;
        model->SetPos(0.0f, 0.0f, 0.0f);
        model->SetRotation(0.0f, 0.0f, 0.0f);
    }
}
void clGetCoinLine::Layout(float y) {
    int a = (int)(255.0f * ((timer - 70) / 10.0f));
    if (timer < 70) {
        a = 0;
    }
    for (int i = 0; i < 3; i++) {
        ResCtrl_Clear(&digits[i]);
        digits[i].scaleX = 0.8f;
        digits[i].scaleY = 0.8f;
        digits[i].SetColor(PackColor(0xFF, 0xFF, 0xFF, a));
    }
    int h = value / 100 % 10;
    digits[2].resId = h != 0 ? (short)(h + 0x14BA) : 0x1ECD;
    digits[2].Show(520.5f, y - 1.0f, 1.0f);
    int t = value / 10 % 10;
    unsigned char blank = 0;
    if (t == 0 && h == 0) {
        blank = 1;
    }
    digits[1].resId = !blank ? (short)(t + 0x14BA) : 0x1ECD;
    digits[1].Show(552.5f, y - 1.0f, 1.0f);
    digits[0].resId = (short)(value % 10 + 0x14BA);
    digits[0].Show(584.5f, y - 1.0f, 1.0f);
    if (flash == 1) {
        if (flashTimer < 12) {
            a = 0;
        } else if (flashTimer <= 19) {
            float f = (flashTimer - 12) / 7.0f;
            int v = (int)(300.0f * f);
            if (v > 0xFF) {
                v = 0xFF;
            }
            a = v & 255;
            float s = 0.4f * f + 0.8f;
            digits[0].scaleX = s;
            digits[0].scaleY = s;
            digits[1].scaleX = s;
            digits[1].scaleY = s;
            digits[2].scaleX = s;
            digits[2].scaleY = s;
        } else if (flashTimer <= 23) {
            a = 0xFF;
            digits[0].scaleX = 1.2f;
            digits[0].scaleY = 1.2f;
            digits[1].scaleX = 1.2f;
            digits[1].scaleY = 1.2f;
            digits[2].scaleX = 1.2f;
            digits[2].scaleY = 1.2f;
        } else if (flashTimer <= 30) {
            float f = (flashTimer - 23) / 7.0f;
            int v = (int)(300.0f * (1.0f - f));
            if (v > 0xFF) {
                v = 0xFF;
            }
            a = v & 255;
            float s = 0.2f * (1.0f - f) + 0.8f;
            digits[0].scaleX = s;
            digits[0].scaleY = s;
            digits[1].scaleX = s;
            digits[1].scaleY = s;
            digits[2].scaleX = s;
            digits[2].scaleY = s;
        }
        if (flashTimer == 19) {
            value += add;
            add = 0;
        }
        if (flashTimer >= 30) {
            flash = 0;
        }
        for (int i = 0; i < 3; i++) {
            glow[i] = digits[i];
            glow[i].mode = 3;
            glow[i].SetColor(PackColor(0xFF, 0xFF, 0xFF, a));
        }
    }
}
clGetCoinLine::clGetCoinLine(const char *label, int n, float y, clCSModel *m)
    : value(n), add(0), model(m), rot(0.0f), spr(new Sprite(0x13E, 1, 0)) {
    timer = 0;
    flashTimer = 0;
    flash = 0;
    tracks[4].Set(y, y, 1.0e39f);
    tracks[3].Set(980.0f, 340.0f, 0.05f);
    spr->SetPos(980.0f, y);
    spr->layer = 1;
    TexMgr_SetTexture(&text, label);
    text.font = 1;
    TexMgr_SetPos(&text, 101.0f, 0.5f + y);
    text.advance = (-2.0f);
    Layout(y);
}
clGetSumLine::clGetSumLine(int n, unsigned char p, float y)
    : clGetCoinLine("", n, y, 0), perfect(p), bar(new Sprite(0x140, 1, 0)) {
    bar->SetPos(640.0f, 269.5f);
    bar->layer = 1;
    ResCtrl_Clear(&label);
    label.resId = 0x16D7;
    if (isJapanese() == 0) {
        label.Show(393.0f, 298.0f, 1.0f);
    } else {
        label.Show(377.0f, 284.0f, 1.0f);
    }
}
void clCSSceneCoinMilage::StateLines() {
    bool pressed = SINGLETON_INSTANCE(g_pInputState)->held == 1;
    switch (sub) {
    case 0:
        if (timer == 10) {
            lines[0] = new clGetCoinLine(GetTextureByIdAndLang(0x6C, -1), earned, kLineY[0], model);
            nodes.push_back((FadeObj *&)lines[0]);
        }
        if (timer >= 140) {
            timer = 0;
            sub = hasPerfect == 1 ? 1 : 2;
        }
        break;
    case 1:
        if (timer == 1) {
            perfect = new clCoinPerfect(perfectCoins);
            nodes.push_back((FadeObj *&)perfect);
            lines[0]->Bump(perfectCoins);
        }
        if (timer == 75) {
            perfect->tracks[0].Set(1.0f, 0.0f, 0.2f);
        }
        if (timer >= 100) {
            timer = 0;
            sub++;
        }
        break;
    case 2:
        if (timer == 1) {
            if (hasBonus1 == 0) {
                timer = 0;
                sub = hasBonus2 == 1 ? 3 : 4;
                break;
            }
            const char *tex = g_gameMode == GAMEMODE_TA ? GetTextureByIdAndLang(0x70, -1) : GetTextureByIdAndLang(0x6E, -1);
            lines[1] = new clGetCoinLine(tex, bonus1, kLineY[1], model);
            lines[1]->rot = ((clGetCoinLine *)nodes.at(1))->rot;
            nodes.push_back((FadeObj *&)lines[1]);
        }
        if (timer >= 140) {
            timer = 0;
            sub = hasBonus2 == 1 ? 3 : 4;
        }
        break;
    case 3:
        if (timer == 1) {
            const char *tex = g_gameMode == GAMEMODE_TA ? GetTextureByIdAndLang(0x71, -1) : GetTextureByIdAndLang(0x6F, -1);
            lines[2] = new clGetCoinLine(tex, bonus2, kLineY[2], model);
            lines[2]->rot = ((clGetCoinLine *)nodes.at(1))->rot;
            nodes.push_back((FadeObj *&)lines[2]);
        }
        if (timer >= 140) {
            timer = 0;
            sub++;
        }
        break;
    case 4:
        if (timer == 1) {
            int n = Total();
            lines[3] = new clGetSumLine(n, hasPerfect, kLineY[hasBonus2 == 1 ? 3 : 4]);
            nodes.push_back((FadeObj *&)lines[3]);
        }
        if (timer >= 140) {
            timer = 0;
            sub++;
        }
        break;
    case 5:
        if (timer >= 60 || pressed == 1) {
            timer = 0;
            wait = 0;
            sub = 0;
            state = STATE_SUM;
        }
        return;
    }
    if (SINGLETON_INSTANCE(g_pInputState)->held == 1) {
        if (lines[0] == 0) {
            lines[0] = new clGetCoinLine(GetTextureByIdAndLang(0x6C, -1), earned, kLineY[0], model);
            nodes.push_back((FadeObj *&)lines[0]);
        }
        if (hasPerfect == 1) {
            if (perfect == 0) {
                lines[0]->Bump(perfectCoins);
            } else {
                perfect->tracks[0].Set(0.0f, 0.0f, 1.0f);
            }
        }
        if (hasBonus1 == 1 && lines[1] == 0) {
            const char *tex = g_gameMode == GAMEMODE_TA ? GetTextureByIdAndLang(0x70, -1) : GetTextureByIdAndLang(0x6E, -1);
            lines[1] = new clGetCoinLine(tex, bonus1, kLineY[1], model);
            lines[1]->rot = lines[0]->rot;
            nodes.push_back((FadeObj *&)lines[1]);
        }
        if (hasBonus2 == 1 && lines[2] == 0) {
            const char *tex = g_gameMode == GAMEMODE_TA ? GetTextureByIdAndLang(0x71, -1) : GetTextureByIdAndLang(0x6F, -1);
            lines[2] = new clGetCoinLine(tex, bonus2, kLineY[2], model);
            lines[2]->rot = lines[0]->rot;
            nodes.push_back((FadeObj *&)lines[2]);
        }
        if (lines[3] == 0) {
            int n = Total();
            lines[3] = new clGetSumLine(n, hasPerfect, kLineY[hasBonus2 == 1 ? 3 : 4]);
            nodes.push_back((FadeObj *&)lines[3]);
        }
        clGetCoinLine *l;
        int i;
        for (i = 0; i < 4; i++) {
            l = lines[i];
            if (l != 0) {
                l->tracks[3].Set(340.0f, 340.0f, 1.0e39f);
                l->timer = 80;
                l->value += l->add;
                l->add = 0;
                l->flash = 0;
            }
        }
        timer = 0;
        wait = 0;
        sub = 0;
        state = STATE_SUM;
    }
}
clGetCoinSum::clGetCoinSum() : value(0), spr(new Sprite(0x13F, 1, 0)) {
    flash = 0;
    done = 0;
    timer = 0;
    spr->layer = 1;
    tracks[4].Set(379.5f, 379.5f, 1.0e39f);
    tracks[3].Set(960.0f, 320.0f, 0.05f);
    r[0].resId = 0x16D6;
    if (isJapanese() == 0) {
        r[1].resId = 0x16D8;
    } else {
        r[1].resId = 0x1924;
        r[1].scaleX = 0.8f;
        r[1].scaleY = 0.8f;
    }
    TexMgr_SetTexture(&text, "Total MARIO  COIN");
    text.font = 1;
    text.advance = (-4.0f);
    TexMgr_SetScale(&text, 0.8f, 0.8f);
    for (int i = 0; i < 5; i++) {
        glow[i].resId = 0x1ECD;
    }
}
void clCSSceneCoinMilage::StateSum() {
    bool pressed = GetInput()->held == 1;
    switch (sub) {
    case 0:
        sum = new clGetCoinSum;
        nodes.push_back((FadeObj *&)sum);
        timer = 0;
        sub++;
        break;
    case 1:
        if (timer >= 120 || pressed == 1) {
            sub++;
            timer = 0;
            wait = 11;
            tick = 0;
        }
        break;
    case 2:
        if (pressed) {
            timer = 0;
            counter = milage;
            sum->Flash();
            sub++;
        } else {
            if (++tick % 50 == 0) {
                if (wait > 4) {
                    wait--;
                }
            }
            if (timer >= wait) {
                timer = 0;
                SoundMgr_Play(0x19);
                if (++counter >= milage) {
                    counter = milage;
                    sum->Flash();
                    sub++;
                }
            }
        }
        break;
    case 3:
        if (sum->done == 1) {
            timer = 0;
            sub = 0;
            wait = 0;
            state = STATE_ITEMS;
        }
        break;
    }
    sum->value = counter;
}
void ItemWnd::Setup(int n, CoinMilestone *e) {
    if (e != 0) {
        coins = n;
        entry = e;
        state = STATE_OPEN;
        timer = 0;
        sub = 0;
        if (e->type == 1) {
            itemId = CoinMilestone_PopUnlocked();
            if (itemId <= 0) {
                DebugPrintf("Get Item Scene Error!!, %s - %d\n", "csSceneCoinMilage.cpp", 950);
                state = STATE_IDLE;
                return;
            }
            KartPose *pose = Item_GetDisplayXform(itemId);
            if (kart) {
                delete kart;
                kart = 0;
            }
            kart = new clCSModel(ItemRes_LookupByKey_Thunk(itemId), 1);
            kart->SetScreenScale(0.0f, 1.0f);
            kart->SetScreenPos(200.0f, 262.0f);
            kart->SetPos(0.02f * pose->pos[0], 0.02f * pose->pos[1], 0.02f * pose->pos[2]);
            kart->SetRotation(0.017453292f * pose->rot[0], 0.017453292f * pose->rot[1], 0.017453292f * pose->rot[2]);
            float s = 0.02f * pose->scale;
            kart->SetScale(s, s, s);
            TextSprite tmp;
            tmp.font = 0;
            TexMgr_SetTexture(&tmp, Item_GetLocalizedName(itemId));
            TexMgr_Apply(&tmp);
            TexMgr_SetTexture(&tmp, Item_GetLocalizedVariantText(itemId, 0));
            TexMgr_Apply(&tmp);
            TexMgr_SetTexture(&tmp, Item_GetLocalizedVariantText(itemId, 1));
            TexMgr_Apply(&tmp);
            TexMgr_SetTexture(&tmp, Item_GetLocalizedVariantText(itemId, 2));
            TexMgr_Apply(&tmp);
        } else if (e->type == 3 || e->type == 4) {
            int k = CoinMilestone_GetChara(entry->param);
            if (item) {
                delete item;
                item = 0;
            }
            item = new clCSOrgKartModel(k, 2, 0, 1);
            item->SetViewOffset(kItemPoses[k].x, kItemPoses[k].y);
            ObjGroup_SetRotation(item, 0.017453292f * kItemPoses[k].rot[0], 0.017453292f * kItemPoses[k].rot[1],
                        0.017453292f * kItemPoses[k].rot[2]);
            ObjGroup_SetScale(item, kItemPoses[k].scale, kItemPoses[k].scale, kItemPoses[k].scale);
            ObjGroup_SetAlpha(item, 0.0f);
        }
    }
}
void clCSSceneCoinMilage::StateItems() {
    if (wnd->state == ItemWnd::STATE_IDLE) {
        unsigned char end = 0;
        if (itemIndex != CoinMilestone_FindIndex(milage)) {
            CoinMilestone *e = CoinMilestone_Get(itemIndex);
            if (e != 0) {
                wnd->Setup(e->threshold, e);
                itemIndex++;
                SoundMgr_Play(0x22);
            } else {
                DebugPrintf("Can't get item struct.");
                end = 1;
            }
        } else {
            DebugPrintf("Have last item.");
            end = 1;
        }
        if (end == 1) {
            timer = 0;
            wait = 0;
            if (CoinMilestone_Get(CoinMilestone_FindIndex(milage)) == 0) {
                int s = STATE_FADE_OUT;
                if (g_gameMode == GAMEMODE_VS) {
                    s = STATE_SYNC;
                }
                state = s;
            } else {
                state = STATE_NEXT;
            }
        }
    }
}
void NextWnd::Start(int n) {
    if (n > 0) {
        value = n;
        timer = 0;
        state = STATE_FADE_IN;
        for (int i = 0; i < 3; i++) {
            ResCtrl_Clear(&digits[i]);
            digits[i].SetColor(0xFFFFFF00);
        }
        digits[0].resId = value % 10 + 0x1931;
        digits[1].resId = value / 10 % 10 + 0x1931;
        digits[2].resId = value / 100 % 10 + 0x1931;
        if (value < 100) {
            if (isJapanese() == 0) {
                digits[0].Show(323.5f, 295.0f, 1.0f);
                digits[1].Show(258.0f, 295.0f, 1.0f);
            } else {
                digits[0].Show(282.5f, 198.0f, 1.0f);
                digits[1].Show(217.5f, 198.0f, 1.0f);
            }
            ResCtrl_Clear(&digits[2]);
            digits[2].resId = 0x1ECD;
        } else if (isJapanese() == 0) {
            digits[0].Show(344.5f, 295.0f, 1.0f);
            digits[1].Show(289.5f, 295.0f, 1.0f);
            digits[2].Show(234.5f, 295.0f, 1.0f);
        } else {
            digits[0].Show(303.5f, 198.0f, 1.0f);
            digits[1].Show(248.5f, 198.0f, 1.0f);
            digits[2].Show(193.5f, 198.0f, 1.0f);
        }
    }
}
void clCSSceneCoinMilage::StateNext() {
    if (timer == 1) {
        int i = CoinMilestone_FindIndex(milage);
        if (i >= 0) {
            unsigned char found = 0;
            CoinMilestone *e;
            for (;;) {
                e = CoinMilestone_Get(i);
                if (e == 0) {
                    break;
                }
                if (e->type != 1) {
                    found = 1;
                    break;
                }
                if (CardReward_PickForCategory(g_characterId) > 0) {
                    found = 1;
                    break;
                }
                i++;
            }
            if (found == 1) {
                DebugPrintf("Next coin is %d, num : %d, afterCoin : %d\n", e->threshold - milage, e->threshold, milage);
                next->Start(e->threshold - milage);
            }
        }
    }
    if (next->state == NextWnd::STATE_IDLE) {
        int s = STATE_FADE_OUT;
        timer = 0;
        wait = 0;
        if (g_gameMode == GAMEMODE_VS) {
            s = STATE_SYNC;
        }
        state = s;
    }
}

/* fakematch (pragma): auto_inline on for this one helper. The pool opens
 * with 0.0, 1.0 and 1/30 ahead of every literal of the scene: the fade-in
 * that Update starts at timer 90 (case 7) is an ordinary function defined
 * last, so under -inline deferred it is generated first. The unit is
 * -inline deferred,noauto, which leaves the call a `bl` (measured 12-24 by
 * the fable thread); with auto_inline on here Update expands it and its
 * code is unchanged (lane 2, 12-24). This replaces an uncalled stand-in
 * that only held the three values.
 * natural: the same function without the pragma.
 * 12-25 (fable thread): the unit was probably -inline deferred,auto. Built
 * that way without the pragma, every function matches except the callers
 * of four small ones, which automatic inlining expands: StateItems (25
 * statements, 30 is the limit), StateNext (26), clGetCoinLine::Draw (27)
 * and the clGetCoinLine constructor (25, estimate 431 of 512). Five or six
 * more locals that leave no code keep the first three out without
 * changing any code. The constructor has to pass the estimate instead: as
 * soon as it has over 30 statements StateLines expands the clGetSumLine
 * constructor that calls it. SetLayer, a SetFont and a SetSpacing member
 * bring it to 459. Nothing says which wording was there, so the pragma
 * stays (docs/thread_tips.md, "auto_inline on" helper). */
#pragma push
#pragma auto_inline on
void CoinMilage_FadeIn(FadeTrack *track)
{
    track->Set(0.0f, 1.0f, 0.033333335f);
}
#pragma pop
