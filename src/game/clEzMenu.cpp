/*
 * 0x801F0CBC..0x801F26C8: clEzMenu, a small menu scene in steps: a title
 * that fades in, a page with two choices, an option page and a level page,
 * each reached and left through a fade (clEzMenu::State). The constructor
 * is dropped by the linker, so nothing in the game builds one. It calls
 * the empty debug hooks of clCGameDemoWC.cpp (DebugHook_*).
 */
#include "game/types/pmf.h"
#include "game/types/StrPcb.h"
#include "game/types/InputManager.h"
#include "game/InputButtons.h"
/* The counters with every destructor inline, as in the other units that
 * own one (types/clCounters.h), and clSceneInterface without a key
 * function. This unit therefore writes weak tables for clIntCounter (the
 * first in link order, kept: 0x804E5284), clCounterInterface and
 * clSceneInterface (dropped by the linker: the zero bytes at the end of
 * the unit's .data), and weak destructors that go to their headers'
 * .text sections (-sym on).
 *
 * FAKEMATCH: tools/data_order.json moves clCounterInterface's table, which
 * the linker drops, behind clIntCounter's. The compiler writes the class
 * referred to last first, and ~clIntCounter names its own table, then the
 * base's. The rest of the class data is in the target's order since the unit
 * is built with -inline deferred, which generates the functions from the last
 * to the first; the source therefore starts with the constructor
 * (docs/thread_tips.md, "The order of class tables at the end of a unit").
 * natural: a constructor that builds the counter
 * (`fade = std::auto_ptr<clIntCounter>(new clIntCounter)`) and stands after
 * ~clEzMenu in the source gives every table its place. The static initialiser
 * then follows ~clEzMenu, not the header functions: one more dropped function,
 * at the top of the source, is missing. */
#define CLSCENEINTERFACE_WEAK_TABLE
#define CLCOUNTERS_INLINE_DTORS
#include "game/types/clEzMenu.h"

/* Menu layout coordinates (separate objects: the menu methods reach them through the
 * section anchor, base + object offset, then + element offset), followed by two
 * dynamically initialized method tables. */
static float menuGeometryA[66] = {
    0.0f, 0.0f, 0.0f, 0.0f,
    256.0f, 0.0f, 0.0f, 0.0f,
    512.0f, 0.0f, 0.0f, 0.0f,
    0.0f, 256.0f, 0.0f, 0.0f,
    256.0f, 256.0f, 0.0f, 0.0f,
    512.0f, 256.0f, 0.0f, 0.0f,
    0.0f, 25.0f, 0.0f, 0.0f,
    320.0f, 97.0f, 320.0f, 25.0f,
    0.0f, 97.0f, 320.0f, 88.0f,
    158.0f, 352.0f, 0.0f, 410.0f,
    324.0f, 28.0f, 96.0f, 380.0f,
    320.0f, 62.0f, 150.0f, 62.0f,
    398.0f, 380.0f, 320.0f, 0.0f,
    150.0f, 62.0f, 115.0f, 122.0f,
    0.0f, 184.0f, 409.0f, 226.0f,
    55.0f, 386.0f, 0.0f, 438.0f,
    232.0f, 40.0f,
};
static G2DRect menuSelectRects[2] = {
    {55.0f, 386.0f, 0.0f, 0.0f},
    {355.0f, 386.0f, 0.0f, 0.0f},
};
static float menuOptionArt[50] = {
    0.0f, 27.0f, 0.0f, 0.0f,
    640.0f, 90.0f, 160.0f, 239.0f,
    0.0f, 90.0f, 284.0f, 201.0f,
    480.0f, 239.0f, 284.0f, 90.0f,
    284.0f, 201.0f, 57.0f, 340.0f,
    493.0f, 341.0f, 531.0f, 137.0f,
    145.0f, 364.0f, 0.0f, 377.0f,
    351.0f, 50.0f, 110.0f, 419.0f,
    0.0f, 291.0f, 420.0f, 37.0f,
    288.0f, 202.0f, 568.0f, 90.0f,
    64.0f, 75.0f, 632.0f, 90.0f,
    -64.0f, 75.0f, 568.0f, 90.0f,
    64.0f, 75.0f,
};
static G2DRect menuOptionTabA[2] = {
    {0.0f, 377.0f, 351.0f, 50.0f},
    {0.0f, 427.0f, 351.0f, 50.0f},
};
static G2DRect menuOptionTabB[3] = {
    {0.0f, 327.0f, 420.0f, 37.0f},
    {0.0f, 291.0f, 420.0f, 37.0f},
    {320.0f, 271.0f, 0.0f, 0.0f},
};
static G2DRect menuLevelGauge[7] = {
    {159.0f, 157.0f, 0.0f, 0.0f},
    {223.0f, 125.0f, 0.0f, 0.0f},
    {288.0f, 110.0f, 0.0f, 0.0f},
    {355.0f, 110.0f, 0.0f, 0.0f},
    {420.0f, 125.0f, 0.0f, 0.0f},
    {483.0f, 157.0f, 0.0f, 0.0f},
    {320.0f, 392.0f, 0.0f, 0.0f},
};
static G2DRect menuLevelLabel[7] = {
    {368.0f, 258.0f, 264.0f, 176.0f},
    {0.0f, 0.0f, 296.0f, 236.0f},
    {592.0f, 0.0f, 298.0f, 236.0f},
    {296.0f, 0.0f, 296.0f, 252.0f},
    {632.0f, 258.0f, 300.0f, 234.0f},
    {0.0f, 258.0f, 368.0f, 262.0f},
    {932.0f, 0.0f, 64.0f, 75.0f},
};
static G2DRect menuLevelIcon[6] = {
    {0.0f, 0.0f, 256.0f, 41.0f},
    {0.0f, 41.0f, 256.0f, 44.0f},
    {0.0f, 85.0f, 256.0f, 41.0f},
    {0.0f, 126.0f, 256.0f, 42.0f},
    {0.0f, 168.0f, 256.0f, 45.0f},
    {0.0f, 213.0f, 256.0f, 43.0f},
};
/* MWCC emits the default ptmf records and the .ctors initializer. */
static clEzMenuMethod liveA[clEzMenu::STATE_COUNT] = {
    PMF_OF(&clEzMenu::TickTitleFadeIn),
    PMF_OF(&clEzMenu::TickTitleWait),
    PMF_OF(&clEzMenu::TickTitleToSelect),
    PMF_OF(&clEzMenu::TickSelectToTitle),
    PMF_OF(&clEzMenu::TickSelectFadeIn),
    PMF_OF(&clEzMenu::TickSelect),
    PMF_OF(&clEzMenu::TickSelectToOption),
    PMF_OF(&clEzMenu::TickOptionToSelect),
    PMF_OF(&clEzMenu::TickOption),
    PMF_OF(&clEzMenu::TickOptionToLevel),
    PMF_OF(&clEzMenu::TickLevelToOption),
    PMF_OF(&clEzMenu::TickLevel),
    PMF_OF(&clEzMenu::TickLevelFadeOut),
    PMF_OF(&clEzMenu::TickFinish)
};
static clEzMenuMethod liveB[clEzMenu::STATE_COUNT] = {
    PMF_OF(&clEzMenu::DrawTitle),
    PMF_OF(&clEzMenu::DrawTitle),
    PMF_OF(&clEzMenu::DrawTitleAndSelect),
    PMF_OF(&clEzMenu::DrawTitleAndSelect),
    PMF_OF(&clEzMenu::DrawSelect),
    PMF_OF(&clEzMenu::DrawSelect),
    PMF_OF(&clEzMenu::DrawSelectAndOption),
    PMF_OF(&clEzMenu::DrawSelectAndOption),
    PMF_OF(&clEzMenu::DrawOption),
    PMF_OF(&clEzMenu::DrawOptionAndLevel),
    PMF_OF(&clEzMenu::DrawOptionAndLevel),
    PMF_OF(&clEzMenu::DrawLevel),
    PMF_OF(&clEzMenu::DrawLevel),
    PMF_OF(&clEzMenu::DrawNone)
};
#ifndef __MWERKS__
/* The build gives the two static PMF tables their shared legacy names. */
#define clEzMenu_data_804E5050 ((clEzMenuMethod *)liveA)
#define clEzMenu_data_804E51A0 ((clEzMenuMethod *)liveB)
#endif

static inline unsigned int MenuRGBA(unsigned int r, unsigned int g, unsigned int b, unsigned int a) {
    return (r << 24) | ((g & 255) << 16) | ((b & 255) << 8) | (a & 255);
}

/* GC/2.6: `0xFFFFFF00 | alpha` gives the target's li -0x100 + rlwimi / or
 * (regalloc_patterns §11); 1.3.2 needs __rlwimi and colors it differently. */
static inline unsigned int WithAlpha(unsigned int color, unsigned char alpha) { return color | alpha; }

/* Loops in a static inline: only an inlined loop gets the target's
 * `mr rOff, rI` strength-reduction init (see DrawTitle). */
static inline void SetColorRange(clEzMenu *self, int from, int to, unsigned int c) {
    for (int i = from; i < to; i++) {
        self->sprites[i].SetColor(c);
    }
}
static inline void SetAlphaRange(clEzMenu *self, int from, int to, unsigned char alpha) {
    int i;
    unsigned int c = 0xFFFFFF00 | alpha;
    for (i = from; i < to; ++i) {
        self->sprites[i].SetColor(c);
    }
}

static inline void DrawRange(clEzMenu *self, int from, int to, float z) {
    for (int i = from; i < to; i++) {
        self->context->DrawAtZ(&self->sprites[i], z);
    }
}

// Shared option artwork; inlined by both input handlers.
static inline void SetOption(clEzMenu *self) {
    if (self->option == 0) {
        self->sprites[20].SetScale(1.0f, 1.0f);
        self->sprites[21].SetScale(0.6f, 0.6f);
        self->sprites[23].SetRect(&menuOptionTabA[0], 0, 0);
        self->sprites[24].SetRect(&menuOptionTabB[0], 0, 0);
        self->sprites[25].SetRect((G2DRectEntry *)&menuOptionArt[36], 1, 0);
    } else {
        self->sprites[20].SetScale(0.6f, 0.6f);
        self->sprites[21].SetScale(1.0f, 1.0f);
        self->sprites[23].SetRect(&menuOptionTabA[1], 0, 0);
        self->sprites[24].SetRect(&menuOptionTabB[1], 0, 0);
        self->sprites[25].SetRect((G2DRectEntry *)&menuOptionArt[36], 0, 0);
    }
}

/* The loop sits in an inline helper: only an inlined loop gets the target's
 * `mr rOff, rI` strength-reduction init (see docs/archive/per_fn_matching_strategy.md). */
static inline void DrawFirstSprites(clEzMenu *self) {
    for (int i = 0; i < 6; i++) {
        self->context->DrawAtZ(&self->sprites[i], -1.0f);
    }
}

/* fakematch (assumed function): nothing in the image constructs a clEzMenu
 * (the class is abstract and no derived class is left), so the linker
 * dropped its constructor. That it stood here is measured: the unit holds
 * an out-of-line std::auto_ptr<clIntCounter> destructor that only other
 * units' exception tables refer to, and ~clEzMenu expands its own copy
 * inline. A constructor is what asks for the out-of-line one (to destroy
 * `fade` if construction fails), and the destructor's place in .text and
 * in extab, behind ~clIntCounter, puts that constructor after ~clEzMenu.
 * The body is not known.
 * natural: the same constructor with its real body. */
clEzMenu::clEzMenu() {}

clEzMenu::~clEzMenu() {
    delete[] sprites;
    delete context;
}

void clEzMenu::Update() { PMF_CALL(this, clEzMenu_data_804E5050[state % STATE_COUNT])(); }

void clEzMenu::Draw() {
    G2D_Begin(0);
    PMF_CALL(this, clEzMenu_data_804E51A0[state % STATE_COUNT])();
    G2D_End();
}

void clEzMenu::TickTitleFadeIn() {
    unsigned int v = fade->Value();
    unsigned int c = (v << 24) | ((v & 255) << 16) | ((v & 255) << 8) | 255;
    int i;
    for (i = 0; i < 6; ++i) {
        sprites[i].SetColor(c);
    }
    fade->Step();
    if (fade->Done()) {
        SetColorRange(this, 0, 6, 0xFFFFFFFF);
        state = STATE_TITLE_WAIT;
    }
}

void clEzMenu::TickTitleWait() {
    if (GetInputManager()->GetPlayer(0)->IsPressed(0x400)) {
        fade->Set(255, 0, 22);
        sprites[18].SetCenter((Vec2f *)&menuSelectRects[selection], 1.0f);
        state = STATE_TITLE_TO_SELECT;
    }
}

void clEzMenu::DrawTitle() { DrawFirstSprites(this); }

void clEzMenu::TickTitleToSelect() {
    unsigned char v = fade->Value();
    unsigned int c = WithAlpha(0xFFFFFF00, v);
    SetColorRange(this, 0, 6, c);
    SetAlphaRange(this, 12, 19, (unsigned char)(255 - v));
    fade->Step();
    if (fade->Done()) {
        SetColorRange(this, 0, 6, 0xFFFFFF00);
        SetColorRange(this, 12, 19, 0xFFFFFFFF);
        StrPcb_GetInstance()->RunAndWaitIdle();
        StrPcb_GetInstance()->ResetCommandsNeutral(1);
        state = STATE_SELECT;
        DebugHook_SetPhase(2);
    }
}

void clEzMenu::TickSelectToTitle() {
    unsigned char v = fade->Value();
    unsigned int c = WithAlpha(0xFFFFFF00, (unsigned char)(255 - v));
    SetColorRange(this, 0, 6, c);
    SetAlphaRange(this, 12, 19, v);
    fade->Step();
    if (fade->Done()) {
        SetColorRange(this, 0, 6, 0xFFFFFFFF);
        SetColorRange(this, 12, 19, 0xFFFFFF00);
        state = STATE_TITLE_WAIT;
    }
}

void clEzMenu::DrawTitleAndSelect() {
    DrawRange(this, 6, 12, -1.0f);
    DrawRange(this, 12, 19, -1.0f);
    DrawRange(this, 0, 6, -1.0f);
}

void clEzMenu::TickSelectFadeIn() {
    unsigned int v = fade->Value();
    unsigned int c = (v << 24) | ((v & 255) << 16) | ((v & 255) << 8) | 255;
    int i;
    for (i = 6; i < 19; ++i) {
        sprites[i].SetColor(c);
    }
    fade->Step();
    if (fade->Done()) {
        SetColorRange(this, 6, 19, 0xFFFFFFFF);
        StrPcb_GetInstance()->RunAndWaitIdle();
        StrPcb_GetInstance()->ResetCommandsNeutral(1);
        state = STATE_SELECT;
        DebugHook_SetPhase(2);
    }
}

void clEzMenu::TickSelect() {
    InputPlayer *input = GetInputManager()->GetPlayer(0);
    if (input->IsPressed(INPUT_STEER_MINUS) == 1) {
        selection = 0;
    } else if (input->IsPressed(INPUT_STEER_PLUS) == 1) {
        selection = 1;
    }
    sprites[18].SetCenter((Vec2f *)&menuSelectRects[selection], 1.0f);
    if (input->IsPressed(2) == 1) {
        fade->Set(255, 0, 22);
        SetColorRange(this, 0, 6, 0xFFFFFF00);
        state = STATE_SELECT_TO_TITLE;
    }
    if (input->IsPressed(INPUT_ACCEL) == 1) {
        fade->Set(0, 255, 22);
        SetColorRange(this, 19, 26, 0xFFFFFF00);
        SetOption(this);
        state = STATE_SELECT_TO_OPTION;
    }
}

void clEzMenu::DrawSelect() {
    DrawRange(this, 6, 12, -1.0f);
    DrawRange(this, 12, 19, -1.0f);
}

void clEzMenu::TickSelectToOption() {
    unsigned char v = fade->Value();
    unsigned int c = WithAlpha(0xFFFFFF00, (unsigned char)(255 - v));
    SetColorRange(this, 12, 19, c);
    SetAlphaRange(this, 19, 26, v);
    fade->Step();
    if (fade->Done()) {
        SetColorRange(this, 12, 26, 0xFFFFFFFF);
        state = STATE_OPTION;
    }
}

void clEzMenu::TickOptionToSelect() {
    unsigned char v = fade->Value();
    unsigned int c = WithAlpha(0xFFFFFF00, v);
    SetColorRange(this, 12, 19, c);
    SetAlphaRange(this, 19, 26, (unsigned char)(255 - v));
    fade->Step();
    if (fade->Done()) {
        SetColorRange(this, 12, 26, 0xFFFFFFFF);
        state = STATE_SELECT;
    }
}

void clEzMenu::DrawSelectAndOption() {
    DrawRange(this, 6, 12, -1.0f);
    DrawRange(this, 19, 26, -1.0f);
    DrawRange(this, 12, 19, -1.0f);
}

void clEzMenu::TickOption() {
    InputPlayer *input = GetInputManager()->GetPlayer(0);
    if (input->IsPressed(INPUT_STEER_MINUS) == 1) {
        option = 0;
    } else if (input->IsPressed(INPUT_STEER_PLUS) == 1) {
        option = 1;
    }
    SetOption(this);
    if (input->IsPressed(2) == 1) {
        fade->Set(0, 255, 22);
        SetColorRange(this, 12, 19, 0xFFFFFF00);
        state = STATE_OPTION_TO_SELECT;
    }
    if (input->IsPressed(INPUT_ACCEL) == 1) {
        fade->Set(0, 255, 22);
        SetColorRange(this, 26, 32, 0xFFFFFF00);
        SetColorRange(this, 32, 35, 0xFFFFFF00);
        state = STATE_OPTION_TO_LEVEL;
    }
}

void clEzMenu::DrawOption() {
    DrawRange(this, 6, 12, -1.0f);
    DrawRange(this, 19, 26, -1.0f);
}

void clEzMenu::TickOptionToLevel() {
    unsigned int c;
    unsigned int c2;
    unsigned char v;
    v = fade->Value();
    c = 0xFFFFFF00 | (unsigned char)(255 - v);
    SetColorRange(this, 6, 12, c);
    SetColorRange(this, 19, 26, c);
    c2 = 0xFFFFFF00 | v;
    SetColorRange(this, 26, 32, c2);
    SetColorRange(this, 32, 35, c2);
    fade->Step();
    if (fade->Done()) {
        SetColorRange(this, 6, 12, 0xFFFFFF00);
        SetColorRange(this, 19, 26, 0xFFFFFF00);
        SetColorRange(this, 26, 32, 0xFFFFFFFF);
        SetColorRange(this, 32, 35, 0xFFFFFFFF);
        state = STATE_LEVEL;
    }
}

void clEzMenu::TickLevelToOption() {
    unsigned int c;
    unsigned int c2;
    unsigned char v;
    v = fade->Value();
    c = 0xFFFFFF00 | v;
    SetColorRange(this, 6, 12, c);
    SetColorRange(this, 19, 26, c);
    c2 = 0xFFFFFF00 | (unsigned char)(255 - v);
    SetColorRange(this, 26, 32, c2);
    SetColorRange(this, 32, 35, c2);
    fade->Step();
    if (fade->Done()) {
        SetColorRange(this, 6, 12, 0xFFFFFFFF);
        SetColorRange(this, 19, 26, 0xFFFFFFFF);
        SetColorRange(this, 26, 32, 0xFFFFFF00);
        SetColorRange(this, 32, 35, 0xFFFFFF00);
        state = STATE_OPTION;
    }
}

void clEzMenu::DrawOptionAndLevel() {
    DrawRange(this, 6, 12, -1.0f);
    DrawRange(this, 19, 26, -1.0f);
    DrawRange(this, 26, 32, -1.0f);
    DrawRange(this, 32, 35, -1.0f);
}

void clEzMenu::TickLevel() {
    InputPlayer *input = GetInputManager()->GetPlayer(0);
    float v = input->GetSteering();
    if (v >= -1.0f && v <= -0.6666f) {
        level = 0;
    } else if (v > (-0.6666f) && v <= -0.3333f) {
        level = 1;
    } else if (v > (-0.3333f) && v <= 0.0f) {
        level = 2;
    } else if (v > 0.0f && v <= 0.3333f) {
        level = 3;
    } else if (v > 0.3333f && v <= 0.6666f) {
        level = 4;
    } else if (v > 0.6666f && v <= 1.0f) {
        level = 5;
    }
    sprites[32].SetRect(&menuLevelLabel[level], 0, 0);
    sprites[33].SetPos((Vec2f *)&menuLevelGauge[level], 1.0f);
    sprites[34].SetRect(&menuLevelIcon[level], 0, 0);
    if (input->IsPressed(2) == 1) {
        fade->Set(0, 255, 22);
        SetColorRange(this, 6, 12, 0xFFFFFF00);
        SetColorRange(this, 19, 26, 0xFFFFFF00);
        state = STATE_LEVEL_TO_OPTION;
    }
    if (input->IsPressed(INPUT_ACCEL) == 1) {
        fade->Set(255, 0, 22);
        state = STATE_LEVEL_FADE_OUT;
    }
}

void clEzMenu::DrawLevel() {
    DrawRange(this, 26, 32, -1.0f);
    DrawRange(this, 32, 35, -1.0f);
}

/* The grey is written out in each call; a local holding the packed colour
 * changes which saved register the loop offset gets. */
void clEzMenu::TickLevelFadeOut() {
    unsigned int v = fade->Value();
    for (int i = 26; i < 32; ++i) {
        sprites[i].SetColor(MenuRGBA(v, v, v, 255));
    }
    for (int i = 32; i < 35; ++i) {
        sprites[i].SetColor(MenuRGBA(v, v, v, 255));
    }
    fade->Step();
    if (fade->Done()) {
        for (int i = 26; i < 32; ++i) {
            sprites[i].SetColor(255);
        }
        for (int i = 32; i < 35; ++i) {
            sprites[i].SetColor(255);
        }
        state = STATE_FINISH;
    }
}

void clEzMenu::TickFinish() {
    if (!done) {
        DebugHook_EzMenuDone(this);
        DebugHook_Flush();
    }
    done = 1;
}

void clEzMenu::DrawNone() {}
