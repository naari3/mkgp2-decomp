/*
 * clCSSceneNextRace (the "next race" scene after a result) and the panel it
 * opens, clCSPartsYNWindowNR (the credit yes/no window asking for coins).
 *
 * `-inline deferred`: ordinary definitions in reverse address order. The
 * scene's key function (its destructor) is defined last, so its class action
 * comes first (base list, table, names), then all ordinary code, then the
 * panel's class action. The panel's Poll and SetLabels are inline in the
 * class: they are only generated for its table, i.e. after its names, which
 * is why the label strings follow "clCSPartsYNWindow" in `.rodata` and the
 * two functions are the last code of the unit (0x80162D90, 0x8016303C).
 */
#include "game/types/clSceneInterface.h"
#include "game/CSParts.h"
#include "game/DemoKartScene.h"
#include "game/singleton.h"
#include "game/Scene_8016234CPrivate.h"

/* The 255-float table every unit including this header family starts its
 * .rodata with (the section anchor; see clYokome in docs/notes/rtti_classes.md). */
#pragma force_active on
static const float sHeaderFloats[255] = {
    1.0f, 0.7f, 0.9f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f,
    66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f,
    66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f,
    66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f,
    0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f,
    66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f,
    66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f,
    66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f,
    66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f,
    66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f,
    66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f,
    0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f,
    66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f,
    66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f,
    66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f,
    66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f,
    66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f,
    66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f,
    0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f,
    66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f,
    66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f,
    66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 83.333336f, 1000.0f,
    83.333336f, 2000.0f, 83.333336f, 3000.0f, 83.333336f, 4000.0f, 83.333336f, 5000.0f,
    83.333336f, 0.0f, 0.0f, 500.0f, 83.333336f, 1000.0f, 83.333336f, 2000.0f,
    83.333336f, 3000.0f, 83.333336f, 4000.0f, 83.333336f, 5000.0f, 83.333336f, 0.0f,
    0.0f, 500.0f, 83.333336f, 1000.0f, 83.333336f, 2000.0f, 83.333336f, 3000.0f,
    83.333336f, 4000.0f, 83.333336f, 5000.0f, 83.333336f, 0.0f, 0.0f, 500.0f,
    83.333336f, 1000.0f, 83.333336f, 2000.0f, 83.333336f, 3000.0f, 83.333336f, 4000.0f,
    83.333336f, 5000.0f, 83.333336f, 0.0f, 0.0f, 500.0f, 83.333336f, 1000.0f,
    83.333336f, 2000.0f, 83.333336f, 3000.0f, 83.333336f, 4000.0f, 83.333336f, 5000.0f,
    83.333336f, 0.0f, 0.0f, 500.0f, 83.333336f, 1000.0f, 83.333336f, 2000.0f,
    83.333336f, 3000.0f, 83.333336f, 4000.0f, 83.333336f, 5000.0f, 83.333336f
};

#pragma force_active reset

#include "game/types/InputState.h"

extern "C" {
extern InputState *g_pInputState;
extern void *g_rankLog;
extern unsigned char g_continueChosen;
unsigned char CreditMgr_TryConfirmPlay(int);
unsigned char clCSPartsYNWindow_TickTimer(void *);
void clCSPartsYNWindow_SetCursor(void *, int);
int clCSPartsYNWindow_GetCursor(void *);
void clCSPartsYNWindow_StartSlotAnim(void *, int);
void SetRumbleMode(int, int, int);
void TitleStats_ResetRaceStagingState(void *);
void RankLog_OnRoundComplete(void *);
extern const char lbl_806D88DC[8];
extern const float lbl_806D8890;
extern const float lbl_806D88CC, lbl_806D88D0, lbl_806D88D4;
extern const float lbl_806D88D8, lbl_806D88E4, lbl_806D88E8;
int isJapanese();
void clCSPartsYNWindow_DrawSprite(void *, int, int, int, float, float, float, float, float, float, float, float);
void clCSPartsYNWindow_DrawText(void *, int, const char *, float, float, float, float, float, float, float, float, ...);
}

static inline InputState *GetInputState() { return SINGLETON_INSTANCE(g_pInputState); }
static inline void *TitleTracker() { return SINGLETON_INSTANCE(g_rankLog); }

#define LABEL(p, slot, text, y) clCSPartsYNWindow_DrawText(p, slot, text, lbl_806D88D4, y, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f)
#define COUNT_LABEL(p, text, y) clCSPartsYNWindow_DrawText(p, 0, text, lbl_806D88D4, y, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, p->credits)
#define TEXTURE(p, slot, text, x) clCSPartsYNWindow_DrawText(p, slot, text, x, lbl_806D8890, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f)

/* Yes/no window (clCSPartsYNWindow.c, table 0x8048EFD4). Poll and SetLabels are
 * its last two slots, overridden by the credit panel. */
struct clCSPartsYNWindow : clCSPartsInerface {
    clCSPartsYNWindow(int mode);
    virtual ~clCSPartsYNWindow();
    virtual void Update();
    virtual void Draw();
    virtual void m1C();
    virtual int Poll();
    virtual void SetLabels();
    char pad18[0x84 - 0x18];
};

struct clCSPartsYNWindowNR;
static inline unsigned char HasNoCredits(const clCSPartsYNWindowNR *panel);

struct clCSPartsYNWindowNR : clCSPartsYNWindow {
    int credits;
    unsigned char noCredits, expired, multiple, changed, confirmed;
    clCSPartsYNWindowNR() : clCSPartsYNWindow(0) {
        clCSPartsYNWindow_SetTimer(this, 1200);
        credits = CreditMgr_GetCreditCount(1);
        changed = 0;
        int coins = CreditMgr_GetCoinsPerCredit(1);
        if (coins > 1 && coins != credits) changed = 1;
        noCredits = 0;
        expired = 0;
        multiple = g_backupData.coin;
        confirmed = 0;
        CreditMgr_SetActiveSlot(1);
    }
    virtual ~clCSPartsYNWindowNR();
    virtual int Poll() {
        clCSPartsYNWindowNR *s = this;
    int oldCredits = s->credits;
    s->credits = CreditMgr_GetCreditCount(1);
    if (oldCredits != s->credits) {
        s->changed = 1;
        clCSPartsYNWindow_SetTimer(s, 1200);
    }
    unsigned char noCredits = HasNoCredits(s);
    int state = 0;
    unsigned char pressed = 0;
    if (GetInputState()) state = GetInputState()->dir;
    if (InputMgr_GetPlayer(GetInputManager(), 0)->Pressed(0x100) ||
        InputMgr_GetPlayer(GetInputManager(), 0)->Pressed(0x2000)) pressed = 1;
    if (!clCSPartsYNWindow_TickTimer(s)) {
        clCSPartsYNWindow_SetCursor(s, 1);
    } else {
        if (clCSPartsYNWindow_GetCursor(s) == 0) {
            if (s->credits > 0) {
                if (pressed) {
                    SetRumbleMode(0, 1, 1);
                    clCSPartsYNWindow_StartSlotAnim(s, 0);
                    if (!s->confirmed) {
                        s->confirmed = 1;
                        clCSPartsYNWindow_SetTimer(s, 1200);
                    }
                }
            } else if (pressed) {
                SetRumbleMode(0, 4, 10);
                goto finish;
            }
            if (state == 1) clCSPartsYNWindow_SetCursor(s, 1);
        } else {
            if (pressed) {
                SetRumbleMode(0, 4, 10);
                goto finish;
            }
            if (state == -1) {
                clCSPartsYNWindow_SetCursor(s, 0);
            } else if (noCredits && noCredits != s->noCredits && !s->expired) {
                s->expired = 1;
                clCSPartsYNWindow_SetCursor(s, 0);
            }
        }
        s->noCredits = noCredits;
        return 0;
    }
finish:
    if (clCSPartsYNWindow_GetCursor(s) == 0) {
        if (s->credits <= 0 && CreditMgr_TryConfirmPlay(1)) {
            g_continueChosen = 1;
            void *t = TitleTracker();
            if (t) {
                TitleStats_ResetRaceStagingState(t);
                RankLog_OnRoundComplete(t);
            }
        } else {
            clCSPartsYNWindow_SetCursor(s, 1);
        }
    }
    return 1;
}
    virtual void SetLabels() {
        clCSPartsYNWindowNR *s = this;
    clCSPartsYNWindow_DrawSprite(s, 0, 0x737, 0, lbl_806D88CC, lbl_806D88D0, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f);
    if (s->credits > 0) {
        if (isJapanese() == 1) {
            if (s->changed) {
                LABEL(s, 0, "Please insert", lbl_806D8890);
                COUNT_LABEL(s, "\201@\201@more %d coin(s)", lbl_806D88D8);
            } else {
                LABEL(s, 0, "Please insert", lbl_806D8890);
                COUNT_LABEL(s, "\201@\201@\201@\201@\201@\201@ %d coin(s)", lbl_806D88D8);
            }
        } else if (s->multiple) {
            if (s->changed) {
                COUNT_LABEL(s, "\202\240\202\306%d00\211~", lbl_806D8890);
                LABEL(s, 0, "\201@\201@\223\374\202\352\202\304\202\255\202\276\202\263\202\242", lbl_806D88D8);
            } else {
                COUNT_LABEL(s, lbl_806D88DC, lbl_806D8890);
                LABEL(s, 0, "\201@\201@\223\374\202\352\202\304\202\255\202\276\202\263\202\242", lbl_806D88D8);
            }
        } else {
            if (s->changed) {
                COUNT_LABEL(s, "\203R\203C\203\223\202\360\202\240\202\306%d\226\207", lbl_806D8890);
                LABEL(s, 0, "\201@\201@\223\374\202\352\202\304\202\255\202\276\202\263\202\242", lbl_806D88D8);
            } else {
                COUNT_LABEL(s, "\203R\203C\203\223\202\360%d\226\207", lbl_806D8890);
                LABEL(s, 0, "\201@\201@\223\374\202\352\202\304\202\255\202\276\202\263\202\242", lbl_806D88D8);
            }
        }
    } else {
        if (isJapanese() == 1) {
            if (s->credits < 0) {
                LABEL(s, 0, "Step on gas pedal", lbl_806D8890);
                LABEL(s, 0, "\201@\201@\201@\201@\201@\201@to start", lbl_806D88D8);
            }
        } else {
            TEXTURE(s, 0, (const char *)GetTextureByIdAndLang(0x4f, -1), lbl_806D88E4);
        }
    }
    clCSPartsYNWindow_DrawSprite(s, 1, 0x73d, 0, lbl_806D88CC, lbl_806D88D0, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f);
    TEXTURE(s, 1, (const char *)GetTextureByIdAndLang(0x50, -1), lbl_806D88E8);
}
};

static inline unsigned char HasNoCredits(const clCSPartsYNWindowNR *panel) {
    return panel->credits <= 0;
}

struct clCSSceneNextRace : clSceneInterface {
    virtual ~clCSSceneNextRace();
    virtual void Destroy();
    virtual void Update();
    virtual void Draw();
    clCSPartsYNWindow *panel;
    int padC;
    unsigned char active;
    unsigned char pad11[3];
    int phase;
    float timer;
    unsigned char service;
    unsigned char pad1D[3];
    int a, b, c, d, item;
    clCSSceneNextRace();
};
extern "C" {
void SpriteHandle_DrawSingleLayer(int); void HSD_StateInvalidate(int);
void SpriteHandle_ResetAll(); void DestroyRumbleController();
}
extern "C" {
extern const float lbl_806D8894;
unsigned char ServiceEnable_Get(void);
unsigned char ServiceValue_Get(void);
int *RoundResult_GetInstance(void);
void *CupRoundTable_GetInstance(void);
int CupRoundTable_GetCourse(void *p, int a, int b);
int CupRoundTable_GetVariant(void *p, int a, int b);
int CardReward_Pick(int a, int b);
void CupRoundTable_Destroy(void);
void InitRumbleController(int on);
}

extern "C" clCSSceneNextRace *clCSSceneNextRace_Create() { return new clCSSceneNextRace; }
inline clCSSceneNextRace::clCSSceneNextRace() {
    void *p;
    panel = 0;
    active = 0;
    phase = 0;
    timer = lbl_806D8894;
    service = 1;
    if (!ServiceEnable_Get() || ServiceValue_Get() == 1) service = 0;
    a = RoundResult_GetInstance()[1];
    b = RoundResult_GetInstance()[2];
    c = -1;
    d = -1;
    item = 0;
    p = CupRoundTable_GetInstance();
    if (p != 0) {
        c = CupRoundTable_GetCourse(p, a, b);
        d = CupRoundTable_GetVariant(p, a, b);
        item = CardReward_Pick(a, b);
        if (item <= 0 || item >= 0x115) {
            item = 0;
        } else if (service == 0) {
            item = 0;
        }
        CupRoundTable_Destroy();
    }
    CreditMgr_SetActiveSlot(1);
    InitRumbleController(1);
}
void clCSSceneNextRace::Destroy() { delete this; }
clCSPartsYNWindowNR::~clCSPartsYNWindowNR() {
    CreditMgr_SetActiveSlot(0);
}
clCSSceneNextRace::~clCSSceneNextRace() {
    SpriteHandle_ResetAll();
    if (panel) delete panel;
    DestroyRumbleController();
}
static inline void DrawCredit162(clCSSceneNextRace *s, float alpha) {
    Draw2D_SpriteAlpha(0, 104.0f, 113.0f, alpha, Cup_GetSpriteResource(s->a, s->c, s->d), 0);
    const char *first = Course_GetName(s->a, s->c, -1);
    const char *second = Round_GetName(s->b, -1);
    Draw2D_TextF1Alpha(0, lbl_806D88A8, 185.0f, 93.0f, alpha, second, first);
    if (s->service && s->item != 0) {
        int special = (s->item >= 159) ? 1 : 0;
        int descriptor = Item_GetDescriptorField8(s->item);
        Item_GetDescriptorFieldC(s->item);
        ItemTransform162 *transform = ItemClass_GetColor(descriptor);
        Draw2D_SpriteAlpha(0, 281.0f, 134.0f, alpha, Item_GetDescriptorField0(s->item, 0), 0);
        if (special) Draw2D_SpriteAlpha(0, 301.0f, 120.0f, alpha, 0x7c5, 0);
        Draw2D_TextF0Alpha(0, GetTextureByIdAndLang(0x4c, -1), 332.0f, 121.0f, alpha);
        if (transform) {
            Draw2D_TextF0RGBA(0, Item_GetLocalizedName(s->item), 332.0f, 141.0f, transform->x, transform->y, transform->z, transform->scale * alpha);
        } else {
            Draw2D_TextF0Alpha(0, Item_GetLocalizedName(s->item), 332.0f, 141.0f, alpha);
        }
    }
}

void clCSSceneNextRace::Update() {
    clCSSceneNextRace *s = this;
    float t;
    if (s->done) return;
    if (s->phase == 99) { s->done = 1; return; }
    switch (s->phase) {
    case 0:
        Draw2D_Sprite(0, 640.0f * (1.0f - s->timer / 30.0f) + 284.0f, 46.0f, 0x8a9, 0);
        if (s->timer >= 30.0f) { s->phase = 1; s->timer = 0.0f; }
        break;
    case 1:
        {
            t = s->timer / 30.0f;
            DrawCredit162(s, t);
        }
        Draw2D_Sprite(0, 284.0f, 46.0f, 0x8a9, 0);
        if (s->timer >= 30.0f) {
            s->phase = 2;
            s->timer = 0.0f;
            if (!s->panel) {
                SetRumbleOutput(0, 1);
                s->panel = new clCSPartsYNWindowNR;
            }
        }
        break;
    case 2:
        {
            DrawCredit162(s, lbl_806D8888);
        }
        Draw2D_Sprite(0, 284.0f, 46.0f, 0x8a9, 0);
        if (s->panel) {
            s->panel->Update();
            if (s->panel->active) { s->phase = 3; s->timer = 0.0f; }
        } else { s->phase = 3; s->timer = 0.0f; }
        break;
    case 3: {
        t = s->timer / 30.0f;
        DrawCredit162(s, 1.0f - t);
        Draw2D_Sprite(0, 284.0f - 640.0f * t, 46.0f, 0x8a9, 0);
        if (s->timer >= 30.0f) { s->phase = 99; s->timer = 0.0f; }
        break;
    }
    }
    if (s->panel) s->panel->Draw();
    RumbleUpdate();
    s->timer += 1.0f;
    if (!s->active) s->active = 1;
}
void clCSSceneNextRace::Draw() {
    clCSSceneNextRace *self = this;
    int i;
    if (!self->done && self->active == 1) {
        for (i = 0; i < 8; i++) {
            SpriteHandle_DrawSingleLayer(i);
        }
        if (self->panel) {
            self->panel->m1C();
        }
        HSD_StateInvalidate(-1);
    }
}
