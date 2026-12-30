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
#include "game/ColorPack.h"
/* The counters with every destructor inline, as in the other units that
 * own one (types/clCounters.h), and clSceneInterface without a key
 * function. This unit therefore writes weak tables for clIntCounter (the
 * first in link order, kept: 0x804E5284), clCounterInterface and
 * clSceneInterface (dropped by the linker, which leaves zero bytes: 12
 * behind clEzMenu's table and those at the end of the unit's .data), and
 * weak destructors that go to their headers' .text sections (-sym on). */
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

/* GC/2.6: `0xFFFFFF00 | alpha` gives the target's li -0x100 + rlwimi / or
 * (regalloc_patterns §11); 1.3.2 needs __rlwimi and colors it differently. */
static unsigned int WithAlpha(unsigned int color, unsigned char alpha) { return color | alpha; }

/* Loops in a static inline: only an inlined loop gets the target's
 * `mr rOff, rI` strength-reduction init (see DrawTitle). */
inline void clEzMenu::SetColorRange(int from, int to, unsigned int c) {
    for (int i = from; i < to; i++) {
        sprites[i].SetColor(c);
    }
}

inline void clEzMenu::SetAlphaRange(int from, int to, unsigned char alpha) {
    int i;
    unsigned int c = 0xFFFFFF00 | alpha;
    for (i = from; i < to; ++i) {
        sprites[i].SetColor(c);
    }
}

inline void clEzMenu::DrawRange(int from, int to, float z) {
    for (int i = from; i < to; i++) {
        context->DrawAtZ(&sprites[i], z);
    }
}

// Shared option artwork; inlined by both input handlers.
inline void clEzMenu::SetOption() {
    if (option == 0) {
        sprites[20].SetScale(1.0f, 1.0f);
        sprites[21].SetScale(0.6f, 0.6f);
        sprites[23].SetRect(&menuOptionTabA[0], 0, 0);
        sprites[24].SetRect(&menuOptionTabB[0], 0, 0);
        sprites[25].SetRect((G2DRectEntry *)&menuOptionArt[36], 1, 0);
    } else {
        sprites[20].SetScale(0.6f, 0.6f);
        sprites[21].SetScale(1.0f, 1.0f);
        sprites[23].SetRect(&menuOptionTabA[1], 0, 0);
        sprites[24].SetRect(&menuOptionTabB[1], 0, 0);
        sprites[25].SetRect((G2DRectEntry *)&menuOptionArt[36], 0, 0);
    }
}

/* The loop sits in an inline helper: only an inlined loop gets the target's
 * `mr rOff, rI` strength-reduction init (see docs/archive/per_fn_matching_strategy.md). */
inline void clEzMenu::DrawFirstSprites() {
    DrawRange(0, 6, -1.0f);
}

/* ASSUMED: nothing in the image constructs a clEzMenu, so the linker
 * dropped its constructor. That it stood here is measured: the unit holds
 * an out-of-line std::auto_ptr<clIntCounter> destructor that only other
 * units' exception tables refer to, and ~clEzMenu expands its own copy
 * inline. A constructor is what asks for the out-of-line one (to destroy
 * `fade` if construction fails), and the destructor's place in .text and
 * in extab, behind ~clIntCounter, puts that constructor after ~clEzMenu.
 * The body is not known. */
clEzMenu::clEzMenu() {}

clEzMenu::~clEzMenu() {
    delete[] sprites;
    delete context;
}

void clEzMenu::Update() { PMF_CALL(this, liveA[state % STATE_COUNT])(); }

void clEzMenu::Draw() {
    G2D_Begin(0);
    PMF_CALL(this, liveB[state % STATE_COUNT])();
    G2D_End();
}

/* Fades the title (sprites 0..6) in from black like TickSelectFadeIn. */
void clEzMenu::TickTitleFadeIn() {
    unsigned int brightness = fade->Value();
    for (int i = 0; i < 6; ++i) {
        sprites[i].SetColor((brightness << 24) | ((brightness & 255) << 16) | ((brightness & 255) << 8) | 255);
    }
    fade->Step();
    if (fade->Done()) {
        SetColorRange(0, 6, 0xFFFFFFFF);
        state = STATE_TITLE_WAIT;
    }
}

void clEzMenu::TickTitleWait() {
    if (GetInputManager()->GetPlayer(0)->IsPressed(INPUT_CANCEL)) {
        fade->Set(255, 0, 22);
        sprites[18].SetCenter((Vec2f *)&menuSelectRects[selection], 1.0f);
        state = STATE_TITLE_TO_SELECT;
    }
}

void clEzMenu::DrawTitle() { DrawFirstSprites(); }

/* Fades the title (sprites 0..6) out and the choices (12..19) in, then
 * resets the steering board's commands and waits on the page. */
void clEzMenu::TickTitleToSelect() {
    unsigned char brightness = fade->Value();
    SetColorRange(0, 6, WithAlpha(0xFFFFFF00, brightness));
    SetAlphaRange(12, 19, 255 - brightness);
    fade->Step();
    if (fade->Done()) {
        SetColorRange(0, 6, 0xFFFFFF00);
        SetColorRange(12, 19, 0xFFFFFFFF);
        StrPcb_GetInstance()->RunAndWaitIdle();
        StrPcb_GetInstance()->ResetCommandsNeutral(1);
        state = STATE_SELECT;
        DebugHook_SetPhase(2);
    }
}

/* The reverse of TickTitleToSelect, back to waiting on the title. */
void clEzMenu::TickSelectToTitle() {
    unsigned char brightness = fade->Value();
    SetColorRange(0, 6, WithAlpha(0xFFFFFF00, (unsigned char)(255 - brightness)));
    SetAlphaRange(12, 19, brightness);
    fade->Step();
    if (fade->Done()) {
        SetColorRange(0, 6, 0xFFFFFFFF);
        SetColorRange(12, 19, 0xFFFFFF00);
        state = STATE_TITLE_WAIT;
    }
}

void clEzMenu::DrawTitleAndSelect() {
    DrawSelect();
    DrawFirstSprites();
}

/* Fades the choice page (sprites 6..19) in from black (the fade value is
 * the brightness, the sprites stay opaque); then resets the steering
 * board's commands and waits on the page. */
void clEzMenu::TickSelectFadeIn() {
    unsigned int brightness = fade->Value();
    for (int i = 6; i < 19; ++i) {
        sprites[i].SetColor((brightness << 24) | ((brightness & 255) << 16) | ((brightness & 255) << 8) | 255);
    }
    fade->Step();
    if (fade->Done()) {
        SetColorRange(6, 19, 0xFFFFFFFF);
        StrPcb_GetInstance()->RunAndWaitIdle();
        StrPcb_GetInstance()->ResetCommandsNeutral(1);
        state = STATE_SELECT;
        DebugHook_SetPhase(2);
    }
}

/* The two-choice page: steering picks a choice; button 2 fades back to the
 * title, the accelerator goes on to the option page. */
void clEzMenu::TickSelect() {
    InputPlayer *input = GetInputManager()->GetPlayer(0);
    if (input->IsPressed(INPUT_STEER_MINUS) == 1) {
        selection = 0;
    } else if (input->IsPressed(INPUT_STEER_PLUS) == 1) {
        selection = 1;
    }
    sprites[18].SetCenter((Vec2f *)&menuSelectRects[selection], 1.0f);
    if (input->IsPressed(INPUT_BUTTON2) == 1) {
        fade->Set(255, 0, 22);
        SetColorRange(0, 6, 0xFFFFFF00);
        state = STATE_SELECT_TO_TITLE;
    }
    if (input->IsPressed(INPUT_ACCEL) == 1) {
        fade->Set(0, 255, 22);
        SetColorRange(19, 26, 0xFFFFFF00);
        SetOption();
        state = STATE_SELECT_TO_OPTION;
    }
}

void clEzMenu::DrawSelect() {
    DrawRange(6, 12, -1.0f);
    DrawRange(12, 19, -1.0f);
}

void clEzMenu::TickSelectToOption() {
    unsigned char brightness = fade->Value();
    SetColorRange(12, 19, WithAlpha(0xFFFFFF00, (unsigned char)(255 - brightness)));
    SetAlphaRange(19, 26, brightness);
    fade->Step();
    if (fade->Done()) {
        SetColorRange(12, 26, 0xFFFFFFFF);
        state = STATE_OPTION;
    }
}

void clEzMenu::TickOptionToSelect() {
    unsigned char brightness = fade->Value();
    SetColorRange(12, 19, WithAlpha(0xFFFFFF00, brightness));
    SetAlphaRange(19, 26, 255 - brightness);
    fade->Step();
    if (fade->Done()) {
        SetColorRange(12, 26, 0xFFFFFFFF);
        state = STATE_SELECT;
    }
}

void clEzMenu::DrawSelectAndOption() {
    DrawOption();
    DrawRange(12, 19, -1.0f);
}

/* The option page: steering picks one of two options; button 2 goes back
 * to the choice page, the accelerator on to the level page. */
void clEzMenu::TickOption() {
    InputPlayer *input = GetInputManager()->GetPlayer(0);
    if (input->IsPressed(INPUT_STEER_MINUS) == 1) {
        option = 0;
    } else if (input->IsPressed(INPUT_STEER_PLUS) == 1) {
        option = 1;
    }
    SetOption();
    if (input->IsPressed(INPUT_BUTTON2) == 1) {
        fade->Set(0, 255, 22);
        SetColorRange(12, 19, 0xFFFFFF00);
        state = STATE_OPTION_TO_SELECT;
    }
    if (input->IsPressed(INPUT_ACCEL) == 1) {
        fade->Set(0, 255, 22);
        SetColorRange(26, 32, 0xFFFFFF00);
        SetColorRange(32, 35, 0xFFFFFF00);
        state = STATE_OPTION_TO_LEVEL;
    }
}

void clEzMenu::DrawOption() {
    DrawRange(6, 12, -1.0f);
    DrawRange(19, 26, -1.0f);
}

/* Fades the option page (sprites 6..26) out and the level page (26..35) in,
 * then waits on the level page. */
void clEzMenu::TickOptionToLevel() {
    unsigned int c;
    unsigned int c2;
    unsigned char brightness = fade->Value();
    c = 0xFFFFFF00 | (unsigned char)(255 - brightness);
    SetColorRange(6, 12, c);
    SetColorRange(19, 26, c);
    c2 = 0xFFFFFF00 | brightness;
    SetColorRange(26, 32, c2);
    SetColorRange(32, 35, c2);
    fade->Step();
    if (fade->Done()) {
        SetColorRange(6, 12, 0xFFFFFF00);
        SetColorRange(19, 26, 0xFFFFFF00);
        SetColorRange(26, 32, 0xFFFFFFFF);
        SetColorRange(32, 35, 0xFFFFFFFF);
        state = STATE_LEVEL;
    }
}

/* The reverse of TickOptionToLevel. */
void clEzMenu::TickLevelToOption() {
    unsigned int c;
    unsigned int c2;
    unsigned char brightness = fade->Value();
    c = 0xFFFFFF00 | brightness;
    SetColorRange(6, 12, c);
    SetColorRange(19, 26, c);
    c2 = 0xFFFFFF00 | (unsigned char)(255 - brightness);
    SetColorRange(26, 32, c2);
    SetColorRange(32, 35, c2);
    fade->Step();
    if (fade->Done()) {
        SetColorRange(6, 12, 0xFFFFFFFF);
        SetColorRange(19, 26, 0xFFFFFFFF);
        SetColorRange(26, 32, 0xFFFFFF00);
        SetColorRange(32, 35, 0xFFFFFF00);
        state = STATE_OPTION;
    }
}

void clEzMenu::DrawOptionAndLevel() {
    DrawOption();
    DrawLevel();
}

/* The steering wheel's position picks one of the six levels (each a sixth
 * of its travel); button 2 goes back to the options, the accelerator
 * confirms and fades out. */
void clEzMenu::TickLevel() {
    InputPlayer *input = GetInputManager()->GetPlayer(0);
    float steering = input->GetSteering();
    if (steering >= -1.0f && steering <= -0.6666f) {
        level = 0;
    } else if (steering > (-0.6666f) && steering <= -0.3333f) {
        level = 1;
    } else if (steering > (-0.3333f) && steering <= 0.0f) {
        level = 2;
    } else if (steering > 0.0f && steering <= 0.3333f) {
        level = 3;
    } else if (steering > 0.3333f && steering <= 0.6666f) {
        level = 4;
    } else if (steering > 0.6666f && steering <= 1.0f) {
        level = 5;
    }
    sprites[32].SetRect(&menuLevelLabel[level], 0, 0);
    sprites[33].SetPos((Vec2f *)&menuLevelGauge[level], 1.0f);
    sprites[34].SetRect(&menuLevelIcon[level], 0, 0);
    if (input->IsPressed(INPUT_BUTTON2) == 1) {
        fade->Set(0, 255, 22);
        SetColorRange(6, 12, 0xFFFFFF00);
        SetColorRange(19, 26, 0xFFFFFF00);
        state = STATE_LEVEL_TO_OPTION;
    }
    if (input->IsPressed(INPUT_ACCEL) == 1) {
        fade->Set(255, 0, 22);
        state = STATE_LEVEL_FADE_OUT;
    }
}

void clEzMenu::DrawLevel() {
    DrawRange(26, 32, -1.0f);
    DrawRange(32, 35, -1.0f);
}

/* The grey is written out in each call; a local holding the packed colour
 * changes which saved register the loop offset gets. */
void clEzMenu::TickLevelFadeOut() {
    unsigned int brightness = fade->Value();
    for (int i = 26; i < 32; ++i) {
        sprites[i].SetColor(Color_PackRGBA(brightness, brightness, brightness, 255));
    }
    for (int i = 32; i < 35; ++i) {
        sprites[i].SetColor(Color_PackRGBA(brightness, brightness, brightness, 255));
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
