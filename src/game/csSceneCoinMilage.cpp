/*
 * csSceneCoinMilage.cpp (0x8021F088..0x80224ECC): clCSSceneCoinMilage, the
 * coin mileage scene after a race, and the menu nodes it draws.
 *
 * After a race the scene rains coins, adds up the coins earned this game
 * into the coin mileage, then walks through every item the new mileage
 * unlocks and finally shows how many coins are left to the next one.
 *
 * The menu nodes it draws (nsMenuUtil::clMenuNode, vtable __vt__Q210nsMenuUtil10clMenuNode):
 * clGetCoinLine / clGetSumLine (one line of the coin breakdown),
 * clCoinPerfect (the "perfect" bonus) and clGetCoinSum (the mileage total).
 *
 * GC/2.6, -inline deferred,noauto -sym on: the definitions are in reverse
 * address order. Class tables, base lists and RTTI come from the compiler;
 * FadeTrack's constructor is in the menu rows' header's .text, hence last.
 */
#include "game/DegToRad.h"
#include "game/SoundIds.h"
#include "game/sprite/Sprite.h"
#include "game/clCSSceneCreators.h"
#include "game/GameIds.h"
#include "game/Rumble.h"
#include "game/clsound/ClSound.h"
#include <vector>
#include "game/types/PlayerData.h"
#include <memory>

#include "game/types/size_t.h"
#include "game/types/operator_new.h"

#include "game/types/clMenuInput.h"

#include "game/types/ResCtrl.h"

#include "game/types/Sprite.h"
#include "game/ItemPoseInline.h"

extern "C++" {
#include <memory>
}

#include "game/types/TextManager.h"


#include "game/types/clCSModel.h"
#include "game/types/SpriteAnimSample.h"

#include "game/types/clCSOrgKartModel.h"

struct KartPose {
    float x, y;
    float rot[3];
    float scale;
};

#include "game/CoinMilestone.h"

#include "game/ItemDisplay.h"

#include "game/types/teSingleton.h"
#include "game/types/FlashFx.h"
#include "game/types/math_fns.h"
#include "game/types/str_fns.h"
#include "game/Debug.h"
#include "game/SpriteHandle.h"
#include "game/TextRenderer_Draw.h"
#include "game/CourseTables.h"
#include "game/types/stCSItemData.h"
#include "game/GetLangText.h"
#include "game/CardSession.h"
#include "game/CardReward.h"
#include "game/ItemUnlockGrid.h"
#include "game/ItemTables.h"
#include "game/clGame.h"
#include "game/SpriteGroupCreate.h"
#include "game/CoinMilage.h"
#include "game/PlayerData.h"
extern "C" {
/* SDK and C library functions: their headers need MSL's <stdarg.h>, which game units do not see (docs/open_work.md). */
#include "libc/stdlib.h"
#include "libc/string.h"

}

/* Coin mileage display poses and diagnostic resource pool. */
#include "game/unused_zero.h"
#include "game/speed_curves.h"
static const float kOrigin[3] = {
    0.0f, 0.0f, 0.0f,
};
static const float kLineY[5] = {
    102.5f, 161.5f, 221.5f, 299.5f, 265.5f,
};
static const KartPose kKartPoses[13] = {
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
/* The mileage font: digits 0..9 are RES_MILEAGE_DIGIT_0 + n. The two
 * animations also key their digit slots by these ids. */
enum CoinMilageResource { RES_MILEAGE_DIGIT_0 = 0x1931 };

static unsigned int PackColor(int r, int g, int b, unsigned char a) {
    return ((r & 0xFF) << 24) | ((g & 0xFF) << 16) | ((b & 0xFF) << 8) | a;
}

#include "game/types/clMenuNode.h"
typedef nsMenuUtil::clMenuNode FadeObj;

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
    TextManager text;
    int timer;
    int flashTimer;
    unsigned char flash;
    unsigned char pad4E5[3]; /* tail padding, named so a derived class cannot use it */
    void Update();
    clGetCoinLine(const char *label, int n, float y, clCSModel *m);
    void Layout(float y);
    void Flash(int &a);
    void SetGlow(int a) {
        for (int i = 0; i < 3; i++) {
            glow[i] = digits[i];
            glow[i].mode = RESCTRL_TEV_TINT;
            glow[i].SetColor(PackColor(0xFF, 0xFF, 0xFF, a));
        }
    }
    void SetDigitScale(float s) {
        digits[0].SetScale(s);
        digits[1].SetScale(s);
        digits[2].SetScale(s);
    }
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
    TextManager text;
    ResCtrl r[3];
    clCoinPerfect(int n) {
        tracks[0].Set(0.0f, 1.0f, 0.2f);
        r[0].resId = (short)(n % 10 + RES_COIN_DIGIT_0);
        r[0].Show(584.5f, 138.0f);
        r[0].SetScale(0.6f);
        r[2].resId = RES_DK_COIN_PLUS;
        r[2].Show(560.5f, 138.0f);
        r[2].SetScale(0.4f);
        text.SetTexture("%s ", GetLangText(LANG_PERFECT));
        text.font = 1;
        text.SetScale(0.833f, 0.833f);
        text.SetPos(544.5f, 138.0f);
        text.SetAlign(2);
        text.ApplyAlign();
        SoundMgr_Play(SE_NUMBER_CHANGE);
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
    TextManager text;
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

/* Window that shows one coin mileage prize (0x1190): a ticket, an item, the
 * view button, or the original kart and its tune-up (CoinMilestoneType). */
struct ItemWnd {
    /* state: what Update runs */
    enum State {
        STATE_IDLE = 0,
        STATE_OPEN = 1,     /* Open */
        STATE_SHOW = 2,     /* ShowItem / ShowTicket / ShowViewUnlock / ShowKart */
        STATE_CLOSE = 3
    };
    /* sub: the steps of Open, of the show steps and of the close */
    enum OpenSub { OPEN_DIM = 0, OPEN_GROW = 1 };
    enum ShowSub {          /* ShowItem, ShowTicket, ShowViewUnlock */
        SHOW_SETUP = 0,
        SHOW_FADE_IN = 1,   /* 15 frames */
        SHOW_HOLD = 2,      /* 200 frames or the pedal */
        SHOW_FADE_OUT = 3   /* 10 frames, then STATE_CLOSE */
    };
    enum KartShowSub {      /* ShowKart: the label fades in after the kart */
        KARTSHOW_SETUP = 0,
        KARTSHOW_FADE_IN = 1,
        KARTSHOW_LABEL_IN = 2,
        KARTSHOW_HOLD = 3,
        KARTSHOW_FADE_OUT = 4
    };
    enum CloseSub { CLOSE_START = 0, CLOSE_SHRINK = 1 };
    int coins;
    int state;
    int timer;
    int sub;
    CoinMilestone *entry;
    int itemId;
    clCSModel *itemModel;
    clCSOrgKartModel *kartModel;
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
        if (itemModel) {
            delete itemModel;
            itemModel = 0;
        }
        if (kartModel) {
            delete kartModel;
            kartModel = 0;
        }
    }
    void LoadItem();
    void LoadKart();
    void Setup(int n, CoinMilestone *e);
    void Update();
    void Open();
    void ShowViewUnlock();
    void ShowItem();
    void SetGotItemText();
    void ShowTicket();
    void ShowKart();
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
        TextRenderer *mgr = TextRenderer::GetInstance();
        for (i = 0; i < 7; i++) {
            mgr->Draw(&texts[i], 5);
        }
        for (i = 0; i < 4; i++) {
            digits[i].DrawOnce(5);
        }
        label.DrawOnce(labelLayer);
        fade.DrawOnce(3);
    }
    void SetTicketText(const char *name);
    void SetItemLabels(unsigned int color);
    void SetItemSprites(float alpha);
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
    int coinsLeft;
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
    void SetDigits() {
        digits[0].resId = coinsLeft % 10 + RES_MILEAGE_DIGIT_0;
        digits[1].resId = coinsLeft / 10 % 10 + RES_MILEAGE_DIGIT_0;
        digits[2].resId = coinsLeft / 100 % 10 + RES_MILEAGE_DIGIT_0;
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
            back.DrawOnce(3);
            label.DrawOnce(4);
            int i;
            for (i = 0; i < 3; i++) {
                digits[i].DrawOnce(5);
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

struct clCSSceneCoinMilage : clSceneInterface {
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
    /* sub in StateLines: one line each (140 frames), then a wait */
    enum LinesSub {
        LINES_EARNED = 0,   /* the coins received */
        LINES_PERFECT = 1,  /* the perfect bonus, when there is one */
        LINES_BONUS1 = 2,   /* the rank or time bonus */
        LINES_BONUS2 = 3,   /* the challenge or ghost bonus */
        LINES_TOTAL = 4,
        LINES_WAIT = 5      /* 60 frames or the pedal, then STATE_SUM */
    };
    /* sub in StateSum */
    enum SumSub {
        SUM_SETUP = 0,
        SUM_SHOW = 1,       /* 120 frames or the pedal */
        SUM_COUNT = 2,      /* the mileage counts up (the pedal finishes it) */
        SUM_FLASH = 3       /* until the total's flash is done, then STATE_ITEMS */
    };
    MilageCoin coins[30];
    int numCoins;
    clCSModel *model;
    int startMilage;
    int milage;
    int earned;
    int bonus1;
    int bonus2;
    int unused3E4; /* never read or written */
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

#include "game/PCBCheck.h"
#include "game/BootDispatcher.h"
#include "game/PreviewModel.h"

inline void ItemWnd::SetTicketText(const char *name) {
    texts[0].SetTexture(GetLangText(LANG_GOT_FRAME), name);
}

inline void ItemWnd::SetItemLabels(unsigned int color) {
    label.SetColor(color);
    SetTextAlpha(color);
}

inline void ItemWnd::SetItemSprites(float alpha) {
    spr[1]->alpha = alpha;
    spr[2]->alpha = alpha;
}

struct clSceneInterface;
/* The total panel: its sprite, the caption (a picture in Japanese, text in
 * English), the coin mark and the five digits with their glow. */
void clGetCoinSum::Draw() {
    (spr.get())->Draw();
    if (isEnglishVersion() == 0) {
        r[0].DrawOnce(1);
    } else {
        TextRenderer::GetInstance()->Draw(&text, 1);
    }
    r[1].DrawOnce(1);
    for (int i = 0; i < 5; i++) {
        digits[i].DrawOnce(1);
        glow[i].DrawOnce(1);
    }
}
/* Places the total's digits right to left (leading zeros blank) and, while
 * flashing, makes their glow rise from frame 20 to 40 and fall by 60; the
 * flash ends at frame 110. */
void clGetCoinSum::Layout() {
    float px = tracks[3].value;
    float py = tracks[4].value;
    int n = 1;
    int d[5] = { 0 };
    d[0] = value % 10;
    d[1] = value / 10 % 10;
    d[2] = value / 100 % 10;
    d[3] = value / 1000 % 10;
    d[4] = value / 10000 % 10;
    if (d[4] != 0) {
        n = 5;
    } else if (d[3] != 0) {
        n = 4;
    } else if (d[2] != 0) {
        n = 3;
    } else if (d[1] != 0) {
        n = 2;
    }
    float x = 138.0f + px;
    float y = 8.5f + py;
    for (int i = 0; i < 5; i++) {
        digits[i].Clear();
        digits[i].Show(x, y);
        digits[i].SetScale(1.1f);
        digits[i].resId = i >= n ? RES_BLANK : d[i] + RES_COIN_DIGIT_0;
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
            glow[i].mode = RESCTRL_TEV_TINT;
            glow[i].SetColor(PackColor(0xFF, 0xFF, 0xFF, a));
        }
        if (timer >= 110) {
            timer = 0;
            flash = 0;
            done = 1;
        }
    }
}
/* Moves the caption, coin mark, digits and sprite with the slide tracks. */
void clGetCoinSum::Update() {
    float x = tracks[3].value;
    float y = tracks[4].value;
    if (isEnglishVersion() == 0) {
        r[0].Show(x - 201.0f, y - 28.5f);
    } else {
        text.SetPos(x - 250.0f, y - 28.5f);
    }
    r[1].Show(215.0f + x, 8.5f + y);
    Layout();
    spr->SetPos(tracks[3].value, tracks[4].value);
    (spr.get())->AdvanceAnim(0.0165f);
    if (timer < 240) {
        timer++;
    }
}
clGetCoinSum::~clGetCoinSum() {}
void clCoinPerfect::Draw() {
    TextRenderer::GetInstance()->Draw(&text, 1);
    for (int i = 0; i < 3; i++) {
        r[i].DrawOnce(1);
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
/* The line, then the bar above it (higher when there is a perfect bonus)
 * and the "total" picture. */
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
    if (isEnglishVersion() == 0) {
        label.Show(43.0f + x, y - 1.0f);
    } else {
        label.Show(27.0f + x, y - 1.0f);
    }
    label.DrawOnce(1);
}
clGetSumLine::~clGetSumLine() {}
/* The line's sprite, the spinning coin model, the three digits (and their
 * glow while flashing) and the label text. */
void clGetCoinLine::Draw() {
    float x = tracks[3].value;
    float y = tracks[4].value;
    spr->SetPos(x, y);
    (spr.get())->Draw();
    SpriteHandle_DrawSingleLayer(1);
    if (model != 0) {
        model->SetScreenPos(x - 285.0f, 23.0f + y);
        model->SetPos(0.0f, 0.0f, -2.0f);
        model->SetRotation(0.0f, MTXDegToRad(rot), 0.0f);
        model->SetScale(0.015f, 0.015f, 0.015f);
        model->Draw();
    }
    Layout(y);
    for (int i = 0; i < 3; i++) {
        digits[i].DrawOnce(1);
    }
    if (flash) {
        for (int i = 0; i < 3; i++) {
            glow[i].DrawOnce(1);
        }
    }
    TextRenderer *mgr = TextRenderer::GetInstance();
    text.SetPos(x - 230.0f, y - 2.0f);
    mgr->Draw(&text, 1);
}
/* Spins the coin 3 degrees a frame; the digits fade in at frame 70 with a
 * sound. */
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
        SoundMgr_Play(SE_NUMBER_CHANGE);
    }
    if (flash) {
        flashTimer++;
    }
}
ItemWnd::ItemWnd()
    : state(0), timer(0), sub(0), entry(0), itemId(0), itemModel(0), kartModel(0), labelLayer(5) {
    spr[0] = 0;
    spr[1] = 0;
    spr[2] = 0;
    spr[0] = new Sprite(0x192);
    spr[0]->SetPos(320.0f, 260.0f);
    spr[0]->layer = 4;
    spr[0]->alpha = 0.0f;
    label.resId = RES_BLANK;
    fade.FillScreen();
    fade.SetColor(0);
    for (int i = 0; i < 3; i++) {
        texts[i].advance = -3.0f;
        texts[i].font = 1;
        texts[i].SetAlign(1);
    }
    if (isEnglishVersion() == 0) {
        texts[0].SetPos(320.0f, 341.0f);
        texts[1].SetPos(320.0f, 365.0f);
        texts[2].SetPos(320.0f, 389.0f);
    } else {
        texts[0].SetPos(350.0f, 341.0f);
        texts[1].SetPos(350.0f, 365.0f);
        texts[2].SetPos(350.0f, 389.0f);
    }
    for (int k = 3; k < 7; k++) texts[k].advance = -1.0f;
}
NextWnd::NextWnd() : coinsLeft(0), state(STATE_IDLE), timer(0) {
    spr[0] = 0;
    spr[1] = 0;
    spr[0] = new Sprite(0x12);
    spr[1] = new Sprite(0x149);
    spr[0]->alpha = 0.0f;
    spr[1]->alpha = 0.0f;
    spr[0]->layer = 4;
    spr[1]->layer = 5;
    spr[0]->SetPos(320.0f, 260.0f);
    spr[1]->SetPos(320.0f, 240.0f);
    spr[1]->SetAnimParam(RES_MILEAGE_DIGIT_0, RES_BLANK);
    spr[1]->SetAnimParam(RES_MILEAGE_DIGIT_0 + 1, RES_BLANK);
    back.mode = RESCTRL_TEV_COLOR;
    back.width = 640.0f;
    back.height = 480.0f;
    back.Show(320.0f, 240.0f);
    back.SetColor(0);
    label.Show(320.0f, 260.0f);
    label.resId = RES_PLATE_BLUE_LARGE;
    label.SetColor(0xFFFFFF00);
}
clCSSceneCoinMilage::clCSSceneCoinMilage()
    : numCoins(0), model(new clCSModel("mario_coin.dat", 1)), startMilage(0), perfectCoins(0), hasPerfect(0), hasBonus1(0),
      hasBonus2(0), counter(0), itemIndex(-1), state(0), sub(0), timer(0), wait(0), sum(0), wnd(0), next(0) {
    if (!IsCardPlayAvailable()) {
        state = STATE_DONE;
        done = 1;
        return;
    }
    if (g_cupId >= CUP_MR_CHALLENGE) {
        AddChallengeCoins();
    } else if (g_gameMode != GAMEMODE_TA) {
        CalcEarnedCoins();
    }
    CheckEarnedCoinMilestones(&g_playerData);
    g_playerData.AddCoinMilage(GetEarnedCoins());
    teSingleton<clMenuInput>::GetInstance()->SetEnabled(1);
    ItemDisplay_GetOrCreate();
    ItemDisplay_GetOrCreate()->SetStyle(2);
    PreviewModel_InitLists();
    for (int i = 0; i < 4; i++) {
        lines[i] = 0;
    }
    perfect = 0;
    for (int i = 0; i < 30; i++) {
        coins[i].x = (rand() % 6400) / 10.0f;
        coins[i].y = -100.0f;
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
    perfectCoins = GetCoinGoalBonus();
    earned = GetBaseCoins();
    if (g_gameMode == GAMEMODE_TA) {
        bonus1 = GetTaTimeBonus();
        bonus2 = GetTaExtraBonus();
    } else if (g_gameMode == GAMEMODE_GP) {
        bonus1 = GetPositionBonus();
        bonus2 = GetChallengeCoins();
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
    model->SetRotation(MTXDegToRad(kOrigin[0]), MTXDegToRad(kOrigin[1]), MTXDegToRad(kOrigin[2]));
    model->SetScale(0.005f, 0.005f, 0.005f);
    model->SetAlpha(1.0f);
    model->SetScreenScale(0.0f, 1.0f);
    FadeObj *fill = new FilterNode;
    fill->tracks[0].Set(1.0f, 0.0f, 1.0f / 30.0f);
    nodes.push_back(fill);
    itemIndex = CoinMilestone_FindIndex(startMilage);
    wnd = new ItemWnd;
    next = new NextWnd;
    TextManager tmp;
    tmp.font = 1;
    tmp.SetTexture(GetLangText(LANG_COINS_RECEIVED));
    TexMgr_Apply(&tmp);
    tmp.SetTexture(GetLangText(LANG_PERFECT));
    TexMgr_Apply(&tmp);
    if (g_gameMode == GAMEMODE_TA) {
        tmp.SetTexture(GetLangText(LANG_GHOST_BONUS));
        TexMgr_Apply(&tmp);
        tmp.SetTexture(GetLangText(LANG_TIME_BONUS));
        TexMgr_Apply(&tmp);
    } else {
        tmp.SetTexture(GetLangText(LANG_RANK_BONUS));
        TexMgr_Apply(&tmp);
        tmp.SetTexture(GetLangText(LANG_CHALLENGE_BONUS));
        TexMgr_Apply(&tmp);
    }
    InitRumbleController(1);
    SetRumbleOutput(0, 1);
    CardSession_PrintResults();
    CardSession_Start(0);
}
clCSSceneCoinMilage::~clCSSceneCoinMilage() {
    delete wnd;
    delete next;
    for (std::vector<FadeObj *>::iterator it = nodes.begin(); it != nodes.end(); it++) {
        delete *it;
    }
    delete model;
    teSingleton<clMenuInput>::GetInstance()->SetEnabled(0);
    ItemDisplay_Destroy();
    g_flashFx->Hide();
    SetRumbleOutput(0, 0);
    DestroyRumbleController();
}
extern "C" clSceneInterface *clCSSceneCoinMilage_Create(void) {
    return new clCSSceneCoinMilage;
}
void clCSSceneCoinMilage::Destroy() {
    delete this;
}
/* The window's headline: what was won, with the characters the item is for. */
inline void ItemWnd::SetGotItemText() {
    char buf[0x40] = "";
    int kind = ItemUnlockGrid_FindRow(itemId);
    switch (kind) {
    case -1:
        break;
    case CHARA_MARIO:
    case CHARA_LUIGI: {
        sprintf(buf, "%s＆%s", Chara_GetName(CHARA_MARIO), Chara_GetName(CHARA_LUIGI));
        break;
    }
    case CHARA_PACMAN:
    case CHARA_MSPACMAN: {
        sprintf(buf, "%s＆%s", Chara_GetName(CHARA_PACMAN), Chara_GetName(CHARA_MSPACMAN));
        texts[1].advance = -4.0f;
        break;
    }
    default:
        strcpy(buf, Chara_GetName(kind));
        break;
    }
    if (kind == -1) {
        texts[1].SetTexture(GetLangText(LANG_GOT_ITEM));
    } else {
        texts[1].SetTexture(GetLangText(LANG_GOT_CHARA_ITEM), buf);
    }
}

/* Dims the screen over 10 frames, grows the window over 15, then shows
 * the mileage of the milestone (at least two digits). */
void ItemWnd::Open() {
    switch (sub) {
    case OPEN_DIM: {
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
    case OPEN_GROW: {
        float f = timer / 15.0f;
        float c = 1.0f - cosf(MTXDegToRad((90.0f * f)));
        c *= c;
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
            spr[2] = new Sprite(0x14A);
            spr[2]->SetPos(320.0f, 240.0f);
            spr[2]->layer = 5;
            spr[2]->alpha = 0.0f;
            spr[2]->SetAnimParam(RES_MILEAGE_DIGIT_0, RES_BLANK);
            spr[2]->SetAnimParam(RES_MILEAGE_DIGIT_0 + 1, RES_BLANK);
            spr[2]->SetAnimParam(RES_MILEAGE_DIGIT_0 + 2, RES_BLANK);
            spr[2]->SetAnimParam(RES_MILEAGE_DIGIT_0 + 3, RES_BLANK);
            int d[4] = { 0 };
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
            if (isEnglishVersion() == 1) {
                if (d[3] < 0) {
                    row = 1;
                } else {
                    row = 2;
                }
            }
            static const float kDigitPositions[3][4] = {
                {268.5f, 213.5f, 158.5f, 103.5f},
                {360.5f, 305.5f, 250.5f, -100.0f},
                {375.0f, 328.0f, 286.0f, 244.0f},
            };
            const float *xs = kDigitPositions[row];
            for (int i = 0; i < 4; i++) {
                digits[i].Clear();
                if (d[i] < 0) {
                    digits[i].resId = RES_BLANK;
                } else {
                    digits[i].resId = (short)(d[i] + RES_MILEAGE_DIGIT_0);
                }
                digits[i].Show(xs[i], 146.0f);
                digits[i].SetColor(0xFFFFFF00);
            }
        }
        break;
    }
    }
}
/* The colour with its alpha byte replaced. */
static unsigned int WithAlpha(unsigned int color, int alpha) {
    return (color & 0xFFFFFF00u) | (alpha & 0xFF);
}
/* An unlocked item: its picture, model, name and description fade in over
 * 15 frames, stay 200 frames (or until decide), fade out over 10. */
void ItemWnd::ShowItem() {
    float f = 0.0f;
    bool pressed = teSingleton<clMenuInput>::GetInstance()->held == MENUCMD_DECIDE;
    switch (sub) {
    case SHOW_SETUP: {
        int a = Item_GetTier(itemId);
        int b = Item_GetOverlayIcon(itemId);
        short ra = a >= 0 ? a + RES_ITEMINFO_PANEL_RED : -1;
        short rb = b >= 0 ? b + RES_ITEM_OVERLAY_0 : -1;
        ItemClass_GetColor(a);
        if (spr[1] != 0) {
            delete spr[1];
            spr[1] = 0;
        }
        spr[1] = new Sprite(0x19F);
        spr[1]->SetPos(386.0f, 256.0f);
        spr[1]->SetAnimParam(RES_ITEM_OVERLAY_0, rb);
        spr[1]->SetAnimParam(RES_ITEMINFO_PANEL_GREEN, ra);
        spr[1]->SetAnimParam(RES_ITEM_TILE_MIDORI_KOURA, (short)Item_GetIconSprite(itemId));
        spr[1]->layer = 5;
        spr[1]->alpha = 0.0f;
        SpriteAnimSample pos;
        spr[1]->Sample(RES_BLANK, &pos);
        texts[3].SetPos(pos.x, pos.y);
        spr[1]->Sample(RES_SYSFONT_DIGIT_0, &pos);
        texts[4].SetPos(pos.x, pos.y);
        spr[1]->Sample(RES_SYSFONT_DIGIT_0 + 2, &pos);
        texts[5].SetPos(pos.x, pos.y);
        spr[1]->Sample(RES_SYSFONT_DIGIT_0 + 4, &pos);
        texts[6].SetPos(pos.x, pos.y);
        texts[3].SetTexture(Item_GetLocalizedName(itemId));
        texts[4].SetTexture(Item_GetDescription(itemId, 0));
        texts[5].SetTexture(Item_GetDescription(itemId, 1));
        texts[6].SetTexture(Item_GetDescription(itemId, 2));
        SetGotItemText();
        texts[1].ApplyAlign();
        spr[1]->SetAnimParam(RES_SYSFONT_DIGIT_0, RES_BLANK);
        spr[1]->SetAnimParam(RES_SYSFONT_DIGIT_0 + 2, RES_BLANK);
        spr[1]->SetAnimParam(RES_SYSFONT_DIGIT_0 + 4, RES_BLANK);
        texts[3].color = 0xE0202000;
        texts[4].color = 0xFFFFFF00;
        texts[5].color = 0xFFFFFF00;
        texts[6].color = 0xFFFFFF00;
        label.Clear();
        label.resId = RES_COIN_PRIZE_ITEM;
        label.Show(200.0f, 260.0f);
        label.SetColor(0xFFFFFF00);
        labelLayer = 5;
        sub++;
        timer = 0;
        break;
    }
    case SHOW_FADE_IN: {
        unsigned int white = 0xFFFFFF00;
        unsigned int textColor = white;
        unsigned int labelColor = white;
        float alpha = timer / 15.0f;
        SetItemSprites(alpha);
        f = alpha;
        int a = (int)(255.0f * f);
        texts[3].color = PackColor(0xE0, 0x20, 0x20, a);
        labelColor = (labelColor & 0xFFFFFF00u) | (unsigned char)a;
        textColor = WithAlpha(textColor, a);
        texts[4].color = textColor;
        texts[5].color = textColor;
        texts[6].color = textColor;
        SetItemLabels(labelColor);
        if (timer >= 15) {
            spr[2]->alpha = 1.0f;
            spr[1]->alpha = 1.0f;
            timer = 0;
            sub++;
        }
        break;
    }
    case SHOW_HOLD:
        f = 1.0f;
        if (timer >= 200 || pressed) {
            sub++;
            timer = 0;
        }
        break;
    case SHOW_FADE_OUT: {
        unsigned int white = 0xFFFFFF00;
        unsigned int textColor = white;
        unsigned int labelColor = white;
        float alpha = 1.0f - timer / 10.0f;
        SetItemSprites(alpha);
        f = alpha;
        int a = (int)(255.0f * f);
        texts[3].color = PackColor(0xE0, 0x20, 0x20, a);
        labelColor = (labelColor & 0xFFFFFF00u) | (unsigned char)a;
        textColor = WithAlpha(textColor, a);
        texts[4].color = textColor;
        texts[5].color = textColor;
        texts[6].color = textColor;
        SetItemLabels(labelColor);
        if (timer >= 10) {
            label.resId = -1;
            sub = 0;
            timer = 0;
            state = STATE_CLOSE;
            if (spr[1] != 0) {
                delete spr[1];
                spr[1] = 0;
            }
            texts[0].SetTexture("");
            texts[1].SetTexture("");
            texts[2].SetTexture("");
            texts[1].advance = -3.0f;
        }
        break;
    }
    }
    if (itemModel != 0) {
        itemModel->SetAlpha(f);
        PreviewModel_Queue(itemModel, 5);
    }
}
/* A ticket milestone, shown like ShowItem. */
void ItemWnd::ShowTicket() {
    bool pressed = teSingleton<clMenuInput>::GetInstance()->held == MENUCMD_DECIDE;
    switch (sub) {
    case SHOW_SETUP: {
        if (spr[1] != 0) {
            delete spr[1];
            spr[1] = 0;
        }
        spr[1] = new Sprite(0x1B3);
        spr[1]->SetPos(320.0f, 258.0f);
        spr[1]->SetAnimParam(RES_CP_WIG_COLOURFUL, (short)CoinTicket_GetAnimId(CoinMilestone_GetTicket(entry->param)));
        spr[1]->layer = 5;
        spr[1]->alpha = 0.0f;
        SetTicketText(CoinTicket_GetText(entry->param));
        texts[0].ApplyAlign();
        texts[1].SetTexture(GetLangText(LANG_FRAME_NOTE));
        texts[1].ApplyAlign();
        sub++;
        timer = 0;
        break;
    }
    case SHOW_FADE_IN: {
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
    case SHOW_HOLD:
        if (timer >= 200 || pressed) {
            sub++;
            timer = 0;
        }
        break;
    case SHOW_FADE_OUT: {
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
            texts[0].SetTexture("");
            texts[1].SetTexture("");
            texts[2].SetTexture("");
        }
        break;
    }
    }
}
/* An original kart or a kart tune: the kart fades in, then the "tuned"
 * label (a tuned kart darkens to 0.6), stays and fades out. */
void ItemWnd::ShowKart() {
    bool pressed = teSingleton<clMenuInput>::GetInstance()->held == MENUCMD_DECIDE;
    switch (sub) {
    case KARTSHOW_SETUP: {
        if (spr[1] != 0) {
            delete spr[1];
            spr[1] = 0;
        }
        label.Clear();
        const char *name = Chara_GetName(CoinMilestone_GetChara(entry->param));
        if (entry->type == MILESTONE_ORIGINAL_KART) {
            texts[0].SetTexture(GetLangText(LANG_GOT_KART_1), name);
            texts[1].SetTexture(GetLangText(LANG_GOT_KART_2));
            label.resId = RES_BLANK;
        } else {
            texts[0].SetTexture(GetLangText(LANG_KART_TUNED_1), name);
            texts[1].SetTexture(GetLangText(LANG_KART_TUNED_2));
            label.resId = RES_COIN_PRIZE_TUNE;
            if (spr[1] != 0) {
                delete spr[1];
                spr[1] = 0;
            }
            spr[1] = new Sprite(0x21);
            spr[1]->SetPos(320.0f, 260.0f);
            spr[1]->layer = 6;
            spr[1]->alpha = 1.0f;
        }
        if (kartModel != 0) {
            kartModel->SetColor(1.0f, 1.0f, 1.0f, 0.0f);
        }
        texts[0].ApplyAlign();
        texts[1].ApplyAlign();
        label.SetColor(0xFFFFFF00);
        label.Show(320.0f, 260.0f);
        labelLayer = 6;
        sub++;
        timer = 0;
        break;
    }
    case KARTSHOW_FADE_IN: {
        float f = timer / 15.0f;
        spr[2]->alpha = f;
        if (kartModel != 0) {
            kartModel->SetAlpha(f);
        }
        SetTextAlpha(PackColor(0xFF, 0xFF, 0xFF, (int)(255.0f * f)));
        if (timer >= 15) {
            spr[2]->alpha = 1.0f;
            timer = 0;
            sub++;
            if (kartModel != 0) {
                kartModel->SetAlpha(1.0f);
            }
        }
        break;
    }
    case KARTSHOW_LABEL_IN: {
        float s = 1.0f;
        float f = timer / 15.0f;
        if (entry->type == MILESTONE_KART_TUNE) {
            s -= 0.4f * f;
        }
        if (kartModel != 0) {
            kartModel->SetColor(s, s, s, 1.0f);
        }
        label.SetColor(PackColor(0xFF, 0xFF, 0xFF, (int)(255.0f * f)));
        if (timer >= 15) {
            label.SetColor(0xFFFFFFFF);
            timer = 0;
            sub++;
        }
        break;
    }
    case KARTSHOW_HOLD:
        if (timer >= 200 || pressed) {
            sub++;
            timer = 0;
        }
        break;
    case KARTSHOW_FADE_OUT: {
        float f = 1.0f - timer / 10.0f;
        spr[2]->alpha = f;
        SetItemLabels(PackColor(0xFF, 0xFF, 0xFF, (int)(255.0f * f)));
        if (kartModel != 0) {
            if (entry->type == MILESTONE_KART_TUNE) {
                kartModel->SetColor(0.6f, 0.6f, 0.6f, f);
            } else {
                kartModel->SetColor(1.0f, 1.0f, 1.0f, f);
            }
        }
        if (timer >= 10) {
            state = STATE_CLOSE;
            sub = 0;
            label.SetColor(0xFFFFFF00);
            label.resId = RES_BLANK;
            texts[0].SetTexture("");
            texts[1].SetTexture("");
            texts[2].SetTexture("");
            if (spr[1] != 0) {
                delete spr[1];
                spr[1] = 0;
            }
        }
        break;
    }
    }
    if (kartModel != 0) {
        PreviewModel_Queue(kartModel, 5);
    }
}
/* A viewer unlock: the label and two lines, shown like ShowItem. */
void ItemWnd::ShowViewUnlock() {
    bool pressed = teSingleton<clMenuInput>::GetInstance()->held == MENUCMD_DECIDE;
    switch (sub) {
    case SHOW_SETUP:
        label.Clear();
        label.resId = RES_COIN_PRIZE_VIEW;
        label.SetColor(0xFFFFFF00);
        label.Show(320.0f, 260.0f);
        labelLayer = 5;
        texts[0].SetTexture(GetLangText(LANG_VIEW_UNLOCKED_1));
        texts[0].ApplyAlign();
        texts[1].SetTexture(GetLangText(LANG_VIEW_UNLOCKED_2));
        texts[1].ApplyAlign();
        sub++;
        timer = 0;
        break;
    case SHOW_FADE_IN: {
        float f = timer / 15.0f;
        spr[2]->alpha = f;
        SetItemLabels(PackColor(0xFF, 0xFF, 0xFF, (int)(255.0f * f)));
        if (timer >= 15) {
            label.SetColor(0xFFFFFFFF);
            spr[2]->alpha = 1.0f;
            timer = 0;
            sub++;
        }
        break;
    }
    case SHOW_HOLD:
        if (timer >= 200 || pressed) {
            sub++;
            timer = 0;
        }
        break;
    case SHOW_FADE_OUT: {
        float f = 1.0f - timer / 10.0f;
        spr[2]->alpha = f;
        SetItemLabels(PackColor(0xFF, 0xFF, 0xFF, (int)(255.0f * f)));
        if (timer >= 10) {
            state = STATE_CLOSE;
            sub = 0;
            texts[0].SetTexture("");
            texts[1].SetTexture("");
            label.Clear();
            label.resId = RES_BLANK;
            label.SetColor(0xFFFFFF00);
        }
        break;
    }
    }
}
/* Opens, shows the milestone by its type, then shrinks the window over 20
 * frames. */
void ItemWnd::Update() {
    switch (state) {
    case STATE_IDLE:
        return;
    case STATE_OPEN:
        Open();
        break;
    case STATE_SHOW:
        switch (entry->type) {
        case MILESTONE_ITEM:
            ShowItem();
            break;
        case MILESTONE_TICKET:
            ShowTicket();
            break;
        case MILESTONE_ORIGINAL_KART:
        case MILESTONE_KART_TUNE:
            ShowKart();
            break;
        case MILESTONE_VIEW_UNLOCK:
            ShowViewUnlock();
            break;
        }
        break;
    case STATE_CLOSE:
        switch (sub) {
        case CLOSE_START:
            sub++;
            timer = 0;
            if (spr[2] != 0) {
                delete spr[2];
                spr[2] = 0;
            }
            break;
        case CLOSE_SHRINK: {
            float f = 1.0f - timer / 20.0f;
            float a = 144.0f * (f * f);
            fade.SetColor((unsigned char)(int)a);
            spr[0]->alpha = f;
            float c = 1.0f - cosf(MTXDegToRad((90.0f * f)));
            c *= c;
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
/* Fades the coins-to-go count in over 10 frames and holds it until frame
 * 250 (decide skips there); the fade-out is never seen (original_bugs.md),
 * and at 260 the closing animation starts. */
void NextWnd::Count() {
    bool pressed = teSingleton<clMenuInput>::GetInstance()->held == MENUCMD_DECIDE;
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
        spr[0]->SetupAnim(0x11);
        spr[1]->alpha = 0.0f;
        label.SetColor(0xFFFFFF00);
        SetDigitColor(0xFFFFFF00);
    }
}
/* Dims the screen, plays the opening, counts, plays the closing, undims. */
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
            spr[0]->SetupAnim(0x12);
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
/* Waits for the coin roulette, then the coin rain, the lines, the total,
 * the unlocked milestones and the coins to the next one; in versus waits
 * for the other cabinets, then fades out. Decide also gives a rumble. */
void clCSSceneCoinMilage::Update() {
    switch (state) {
    case STATE_INTRO:
        if (timer == 30) {
            ItemDisplay_GetOrCreate()->Start(RES_TITLE_MARIO_COIN);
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
        SetSyncTarget(SYNC_COIN_MILAGE);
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
    if (teSingleton<clMenuInput>::GetInstance()->held == MENUCMD_DECIDE) {
        SetRumbleMode(0, RUMBLE_FLASH, 1);
    }
    RumbleUpdate();
}
/* The window of the current step, the lines and, during the rain, the
 * falling coins. */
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
            model->SetRotation(0.0f, MTXDegToRad(coins[i].rot), 0.0f);
            model->Draw();
        }
    }
}
/* Drops 30 coins two or three frames apart; they fall, bounce once at the
 * bottom edge and leave the screen. Decide, or the last coin leaving, ends
 * the rain. */
void clCSSceneCoinMilage::StateCoins() {
    unsigned char end = 0;
    if (timer == 1) {
        SoundMgr_Play(SE_MILEAGE_COINS);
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
                c->vx = rand() % 2 ? 1.5f : -1.5f;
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
    if (teSingleton<clMenuInput>::GetInstance()->held == MENUCMD_DECIDE) {
        end = 1;
    }
    if (end == 1) {
        ClSound_FadeOut(SE_MILEAGE_COINS, 1);
        timer = 0;
        sub = 0;
        wait = 0;
        state = STATE_LINES;
        model->SetPos(0.0f, 0.0f, 0.0f);
        model->SetRotation(0.0f, 0.0f, 0.0f);
    }
}
/* The flash after Bump: the digits grow and shrink, the count takes
 * the added coins at the peak; a becomes the alpha of the glow. */
inline void clGetCoinLine::Flash(int &a) {
    if (flashTimer < 12) {
        a = 0;
    } else if (flashTimer <= 19) {
        float f = (flashTimer - 12) / 7.0f;
        int v = (int)(300.0f * f);
        if (v > 0xFF) {
            v = 0xFF;
        }
        a = v & 255;
        SetDigitScale(0.4f * f + 0.8f);
    } else if (flashTimer <= 23) {
        a = 0xFF;
        SetDigitScale(1.2f);
    } else if (flashTimer <= 30) {
        float f = (flashTimer - 23) / 7.0f;
        int v = (int)(300.0f * (1.0f - f));
        if (v > 0xFF) {
            v = 0xFF;
        }
        a = v & 255;
        SetDigitScale(0.2f * (1.0f - f) + 0.8f);
    }
    if (flashTimer == 19) {
        value += add;
        add = 0;
    }
    if (flashTimer >= 30) {
        flash = 0;
    }
}
/* Places the three digits (leading zeros blank), fading in from frame 70,
 * with the flash when bumped. */
void clGetCoinLine::Layout(float y) {
    int a = (int)(255.0f * ((timer - 70) / 10.0f));
    if (timer < 70) {
        a = 0;
    }
    for (int i = 0; i < 3; i++) {
        digits[i].Clear();
        digits[i].SetScale(0.8f);
        digits[i].SetColor(PackColor(0xFF, 0xFF, 0xFF, a));
    }
    int h = value / 100 % 10;
    digits[2].resId = h != 0 ? (short)(h + RES_COIN_DIGIT_0) : RES_BLANK;
    digits[2].Show(520.5f, y - 1.0f);
    int t = value / 10 % 10;
    unsigned char blank = 0;
    if (t == 0 && h == 0) {
        blank = 1;
    }
    digits[1].resId = !blank ? (short)(t + RES_COIN_DIGIT_0) : RES_BLANK;
    digits[1].Show(552.5f, y - 1.0f);
    digits[0].resId = (short)(value % 10 + RES_COIN_DIGIT_0);
    digits[0].Show(584.5f, y - 1.0f);
    if (flash == 1) {
        Flash(a);
        SetGlow(a);
    }
}
clGetCoinLine::clGetCoinLine(const char *label, int n, float y, clCSModel *m)
    : value(n), add(0), model(m), rot(0.0f), spr(new Sprite(0x13E)) {
    timer = 0;
    flashTimer = 0;
    flash = 0;
    tracks[4].Set(y, y, 1.0e39f);
    tracks[3].Set(980.0f, 340.0f, 0.05f);
    spr->SetPos(980.0f, y);
    spr->layer = 1;
    text.SetTexture(label);
    text.font = 1;
    text.SetPos(101.0f, 0.5f + y);
    text.advance = -2.0f;
    Layout(y);
}
clGetSumLine::clGetSumLine(int n, unsigned char p, float y)
    : clGetCoinLine("", n, y, 0), perfect(p), bar(new Sprite(0x140)) {
    bar->SetPos(640.0f, 269.5f);
    bar->layer = 1;
    label.Clear();
    label.resId = RES_MILEAGE_TOTAL;
    if (isEnglishVersion() == 0) {
        label.Show(393.0f, 298.0f);
    } else {
        label.Show(377.0f, 284.0f);
    }
}
/* Adds the lines one by one: the coins received, the perfect bonus (added
 * into the first line), the two bonuses and the total; decide adds every
 * missing line at once and goes to the total. */
void clCSSceneCoinMilage::StateLines() {
    bool pressed = teSingleton<clMenuInput>::GetInstance()->held == MENUCMD_DECIDE;
    switch (sub) {
    case LINES_EARNED:
        if (timer == 10) {
            lines[0] = new clGetCoinLine(GetLangText(LANG_COINS_RECEIVED), earned, kLineY[0], model);
            nodes.push_back((FadeObj *&)lines[0]);
        }
        if (timer >= 140) {
            timer = 0;
            sub = hasPerfect == 1 ? 1 : 2;
        }
        break;
    case LINES_PERFECT:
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
    case LINES_BONUS1:
        if (timer == 1) {
            if (hasBonus1 == 0) {
                timer = 0;
                sub = hasBonus2 == 1 ? 3 : 4;
                break;
            }
            const char *tex = g_gameMode == GAMEMODE_TA ? GetLangText(LANG_TIME_BONUS) : GetLangText(LANG_RANK_BONUS);
            lines[1] = new clGetCoinLine(tex, bonus1, kLineY[1], model);
            lines[1]->rot = ((clGetCoinLine *)nodes.at(1))->rot;
            nodes.push_back((FadeObj *&)lines[1]);
        }
        if (timer >= 140) {
            timer = 0;
            sub = hasBonus2 == 1 ? 3 : 4;
        }
        break;
    case LINES_BONUS2:
        if (timer == 1) {
            const char *tex = g_gameMode == GAMEMODE_TA ? GetLangText(LANG_GHOST_BONUS) : GetLangText(LANG_CHALLENGE_BONUS);
            lines[2] = new clGetCoinLine(tex, bonus2, kLineY[2], model);
            lines[2]->rot = ((clGetCoinLine *)nodes.at(1))->rot;
            nodes.push_back((FadeObj *&)lines[2]);
        }
        if (timer >= 140) {
            timer = 0;
            sub++;
        }
        break;
    case LINES_TOTAL:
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
    case LINES_WAIT:
        if (timer >= 60 || pressed == 1) {
            timer = 0;
            wait = 0;
            sub = 0;
            state = STATE_SUM;
        }
        return;
    }
    if (teSingleton<clMenuInput>::GetInstance()->held == MENUCMD_DECIDE) {
        if (lines[0] == 0) {
            lines[0] = new clGetCoinLine(GetLangText(LANG_COINS_RECEIVED), earned, kLineY[0], model);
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
            const char *tex = g_gameMode == GAMEMODE_TA ? GetLangText(LANG_TIME_BONUS) : GetLangText(LANG_RANK_BONUS);
            lines[1] = new clGetCoinLine(tex, bonus1, kLineY[1], model);
            lines[1]->rot = lines[0]->rot;
            nodes.push_back((FadeObj *&)lines[1]);
        }
        if (hasBonus2 == 1 && lines[2] == 0) {
            const char *tex = g_gameMode == GAMEMODE_TA ? GetLangText(LANG_GHOST_BONUS) : GetLangText(LANG_CHALLENGE_BONUS);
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
        for (int i = 0; i < 4; i++) {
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
clGetCoinSum::clGetCoinSum() : value(0), spr(new Sprite(0x13F)) {
    flash = 0;
    done = 0;
    timer = 0;
    spr->layer = 1;
    tracks[4].Set(379.5f, 379.5f, 1.0e39f);
    tracks[3].Set(960.0f, 320.0f, 0.05f);
    r[0].resId = RES_MILEAGE_TOTAL_SO_FAR;
    if (isEnglishVersion() == 0) {
        r[1].resId = RES_MILEAGE_COIN;
    } else {
        r[1].resId = RES_NEXT_GOODS;
        r[1].SetScale(0.8f);
    }
    text.SetTexture("Total MARIO  COIN");
    text.font = 1;
    text.advance = -4.0f;
    text.SetScale(0.8f, 0.8f);
    for (int i = 0; i < 5; i++) {
        glow[i].resId = RES_BLANK;
    }
}
/* Shows the mileage total and counts it up from the old mileage, faster
 * as it goes (decide jumps to the end), then flashes it. */
void clCSSceneCoinMilage::StateSum() {
    bool pressed = teSingleton<clMenuInput>::GetInstance()->held == MENUCMD_DECIDE;
    switch (sub) {
    case SUM_SETUP:
        sum = new clGetCoinSum;
        nodes.push_back((FadeObj *&)sum);
        timer = 0;
        sub++;
        break;
    case SUM_SHOW:
        if (timer >= 120 || pressed == 1) {
            sub++;
            timer = 0;
            wait = 11;
            tick = 0;
        }
        break;
    case SUM_COUNT:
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
                SoundMgr_Play(SE_MILEAGE_COUNT);
                if (++counter >= milage) {
                    counter = milage;
                    sum->Flash();
                    sub++;
                }
            }
        }
        break;
    case SUM_FLASH:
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
/* Loads the item's model and the textures of its name and description. */
inline void ItemWnd::LoadItem() {
    stCSItemData *pose = Item_GetDisplayXform(itemId);
    if (itemModel) {
        delete itemModel;
        itemModel = 0;
    }
    Item_ShowModel(itemModel, itemId, pose, 200.0f, 262.0f, 0.02f);
    TextManager tmp;
    tmp.font = 0;
    tmp.SetTexture(Item_GetLocalizedName(itemId));
    TexMgr_Apply(&tmp);
    tmp.SetTexture(Item_GetDescription(itemId, 0));
    TexMgr_Apply(&tmp);
    tmp.SetTexture(Item_GetDescription(itemId, 1));
    TexMgr_Apply(&tmp);
    tmp.SetTexture(Item_GetDescription(itemId, 2));
    TexMgr_Apply(&tmp);
}
/* Loads the character's kart in the pose of kKartPoses, invisible. */
inline void ItemWnd::LoadKart() {
    int k = CoinMilestone_GetChara(entry->param);
    if (kartModel) {
        delete kartModel;
        kartModel = 0;
    }
    kartModel = new clCSOrgKartModel(k, 2, 0, 1);
    kartModel->SetViewOffset(kKartPoses[k].x, kKartPoses[k].y);
    kartModel->SetRotation(MTXDegToRad(kKartPoses[k].rot[0]), MTXDegToRad(kKartPoses[k].rot[1]), MTXDegToRad(kKartPoses[k].rot[2]));
    kartModel->SetScale(kKartPoses[k].scale, kKartPoses[k].scale, kKartPoses[k].scale);
    kartModel->SetAlpha(0.0f);
}
/* Opens the window on milestone e (n coins); an item milestone takes the
 * next unlocked item and gives up if there is none. */
void ItemWnd::Setup(int n, CoinMilestone *e) {
    if (e != 0) {
        coins = n;
        entry = e;
        state = STATE_OPEN;
        timer = 0;
        sub = 0;
        if (e->type == MILESTONE_ITEM) {
            itemId = CoinMilestone_PopUnlocked();
            if (itemId <= 0) {
                DebugPrintf("Get Item Scene Error!!, %s - %d\n", __FILE__, 950);
                state = STATE_IDLE;
                return;
            }
            LoadItem();
        } else if (e->type == MILESTONE_ORIGINAL_KART || e->type == MILESTONE_KART_TUNE) {
            LoadKart();
        }
    }
}
/* Shows each milestone from itemIndex up to the new mileage, one window at
 * a time; then the next milestone's count, or the end if none is left. */
void clCSSceneCoinMilage::StateItems() {
    if (wnd->state == ItemWnd::STATE_IDLE) {
        unsigned char end = 0;
        if (itemIndex != CoinMilestone_FindIndex(milage)) {
            CoinMilestone *e = CoinMilestone_Get(itemIndex);
            if (e != 0) {
                wnd->Setup(e->threshold, e);
                itemIndex++;
                SoundMgr_Play(SE_MILESTONE_WINDOW);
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
/* Starts the window with n coins to go (two or three digits). */
void NextWnd::Start(int n) {
    if (n > 0) {
        coinsLeft = n;
        timer = 0;
        state = STATE_FADE_IN;
        for (int i = 0; i < 3; i++) {
            digits[i].Clear();
            digits[i].SetColor(0xFFFFFF00);
        }
        SetDigits();
        if (coinsLeft < 100) {
            if (isEnglishVersion() == 0) {
                digits[0].Show(323.5f, 295.0f);
                digits[1].Show(258.0f, 295.0f);
            } else {
                digits[0].Show(282.5f, 198.0f);
                digits[1].Show(217.5f, 198.0f);
            }
            digits[2].Clear();
            digits[2].resId = RES_BLANK;
        } else if (isEnglishVersion() == 0) {
            digits[0].Show(344.5f, 295.0f);
            digits[1].Show(289.5f, 295.0f);
            digits[2].Show(234.5f, 295.0f);
        } else {
            digits[0].Show(303.5f, 198.0f);
            digits[1].Show(248.5f, 198.0f);
            digits[2].Show(193.5f, 198.0f);
        }
    }
}
/* Finds the next milestone (an item one only if the character can still
 * get an item) and shows the coins to it; then ends the scene. */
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
                if (e->type != MILESTONE_ITEM) {
                    found = 1;
                    break;
                }
                if (CardReward_PickForCharacter(g_characterId) > 0) {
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

/* The fade-in that Update starts at timer 90 of STATE_FADE_OUT. An ordinary function,
 * defined last and so generated first (-inline deferred): the pool opens with
 * its 0.0, 1.0 and 1/30. Update expands it, the linker drops this copy. */
void CoinMilage_FadeIn(FadeTrack *track)
{
    track->Set(0.0f, 1.0f, 1.0f / 30.0f);
}
