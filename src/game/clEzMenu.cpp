#include "game/types/pmf.h"
#include "game/InputButtons.h"
/* The counters with every destructor inline, as in the other units that
 * own one (types/clCounters.h), and clSceneInterface without a key
 * function. This unit therefore writes weak tables for clIntCounter (the
 * first in link order, kept: 0x804E5284), clCounterInterface and
 * clSceneInterface (dropped by the linker: the zero bytes at the end of
 * the unit's .data), and weak destructors that go to their headers'
 * .text sections (-sym on).
 *
 * FAKEMATCH: tools/data_order.json moves the class data. The compiler
 * writes tables, records and names at the end of the unit, last referenced
 * first, which gives clCounterInterface, clIntCounter, clSceneInterface,
 * clEzMenu here; the target has clEzMenu's table, record and name first
 * and the two dropped tables last. What was tried is in
 * docs/thread_tips.md ("The order of class tables at the end of a unit"). */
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
static clEzMenuMethod liveA[14] = {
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
static clEzMenuMethod liveB[14] = {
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
static inline unsigned int WithAlpha(unsigned int color, unsigned char alpha) {
    return color | alpha;
}

/* Loops in a static inline: only an inlined loop gets the target's
 * `mr rOff, rI` strength-reduction init (see DrawTitle). */
static inline void SetColorRange(clEzMenu *self, int from, int to, unsigned int c) {
    for (int i = from; i < to; i++) self->sprites[i].SetColor(c);
}
static inline void SetAlphaRange(clEzMenu *self, int from, int to, unsigned char alpha) {
    int i;
    unsigned int c = 0xFFFFFF00 | alpha;
    for (i = from; i < to; ++i) self->sprites[i].SetColor(c);
}

static inline void SetAlpha2(clEzMenu *self, int from, int to, int nextFrom, int nextTo, unsigned char alpha) {
    unsigned int c;
    int offset;
    int i;
    c = 0xFFFFFF00 | alpha;
    i = from;
    offset = from * sizeof(G2DSprite);
    for (; i < to; ++i, offset += sizeof(G2DSprite)) ((G2DSprite *)((char *)self->sprites + offset))->SetColor(c);
    i = nextFrom;
    offset = nextFrom * sizeof(G2DSprite);
    for (; i < nextTo; ++i, offset += sizeof(G2DSprite)) ((G2DSprite *)((char *)self->sprites + offset))->SetColor(c);
}

static inline void DrawRange(clEzMenu *self, int from, int to, float z) {
    for (int i = from; i < to; i++) self->context->DrawAtZ(&self->sprites[i], z);
}
static inline void SetColor2(clEzMenu *self, int a, int b, int x, int y, unsigned int c) {
    SetColorRange(self, a, b, c);
    SetColorRange(self, x, y, c);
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

void clEzMenu::DrawNone() {}

void clEzMenu::TickFinish() {
    clEzMenu *self = this;
    if (!self->done) { DebugHook_EzMenuDone(self); DebugHook_Flush(); }
    self->done = 1;
}

/* The grey is written out in each call; a local holding the packed colour
 * changes which saved register the loop offset gets. */
void clEzMenu::TickLevelFadeOut() {
    clEzMenu *self = this;
    unsigned int v = self->fade->Value();
    for (int i = 26; i < 32; ++i) self->sprites[i].SetColor(MenuRGBA(v, v, v, 255));
    for (int i = 32; i < 35; ++i) self->sprites[i].SetColor(MenuRGBA(v, v, v, 255));
    self->fade->Step();
    if (self->fade->Done()) {
        for (int i = 26; i < 32; ++i) self->sprites[i].SetColor(255);
        for (int i = 32; i < 35; ++i) self->sprites[i].SetColor(255);
        self->state = 13;
    }
}

void clEzMenu::DrawLevel() {
    clEzMenu *self = this;
    DrawRange(self, 26, 32, (-1.0f));
    DrawRange(self, 32, 35, (-1.0f));
}

void clEzMenu::TickLevel() {
    clEzMenu *self = this;
    InputPlayer *input = InputMgr_GetPlayer(GetInputManager(), 0);
    float v = input->GetSteering();
    if (v >= (-1.0f) && v <= (-0.6666f)) self->level = 0;
    else if (v > (-0.6666f) && v <= (-0.3333f)) self->level = 1;
    else if (v > (-0.3333f) && v <= 0.0f) self->level = 2;
    else if (v > 0.0f && v <= 0.3333f) self->level = 3;
    else if (v > 0.3333f && v <= 0.6666f) self->level = 4;
    else if (v > 0.6666f && v <= 1.0f) self->level = 5;
    self->sprites[32].SetRect(&menuLevelLabel[self->level], 0, 0);
    self->sprites[33].SetPos((Vec2f *)&menuLevelGauge[self->level], 1.0f);
    self->sprites[34].SetRect(&menuLevelIcon[self->level], 0, 0);
    if (input->IsPressed(2) == 1) {
        self->fade->Set(0, 255, 22);
        SetColorRange(self, 6, 12, 0xFFFFFF00);
        SetColorRange(self, 19, 26, 0xFFFFFF00);
        self->state = 10;
    }
    if (input->IsPressed(INPUT_ACCEL) == 1) {
        self->fade->Set(255, 0, 22);
        self->state = 12;
    }
}

void clEzMenu::DrawOptionAndLevel() {
    clEzMenu *self = this;
    DrawRange(self, 6, 12, (-1.0f));
    DrawRange(self, 19, 26, (-1.0f));
    DrawRange(self, 26, 32, (-1.0f));
    DrawRange(self, 32, 35, (-1.0f));
}

void clEzMenu::TickLevelToOption() {
    clEzMenu *self = this;
    unsigned int c;
    unsigned int c2;
    int offset;
    int i;
    unsigned char v;
    v = self->fade->Value();
    c = 0xFFFFFF00 | v;
    i = 6;
    offset = 0x378;
    for (; i < 12; ++i, offset += 0x94) ((G2DSprite *)((char *)self->sprites + offset))->SetColor(c);
    i = 19;
    offset = 0xafc;
    for (; i < 26; ++i, offset += 0x94) ((G2DSprite *)((char *)self->sprites + offset))->SetColor(c);
    c2 = 0xFFFFFF00 | (unsigned char)(255 - v);
    i = 26;
    offset = 0xf08;
    for (; i < 32; ++i, offset += 0x94) ((G2DSprite *)((char *)self->sprites + offset))->SetColor(c2);
    i = 32;
    offset = 0x1280;
    for (; i < 35; ++i, offset += 0x94) ((G2DSprite *)((char *)self->sprites + offset))->SetColor(c2);
    self->fade->Step();
    if (self->fade->Done()) {
        i = 6;
        offset = 0x378;
        for (; i < 12; ++i, offset += 0x94) ((G2DSprite *)((char *)self->sprites + offset))->SetColor(0xFFFFFFFF);
        i = 19;
        offset = 0xafc;
        for (; i < 26; ++i, offset += 0x94) ((G2DSprite *)((char *)self->sprites + offset))->SetColor(0xFFFFFFFF);
        i = 26;
        offset = 0xf08;
        for (; i < 32; ++i, offset += 0x94) ((G2DSprite *)((char *)self->sprites + offset))->SetColor(0xFFFFFF00);
        i = 32;
        offset = 0x1280;
        for (; i < 35; ++i, offset += 0x94) ((G2DSprite *)((char *)self->sprites + offset))->SetColor(0xFFFFFF00);
        self->state = 8;
    }
}

void clEzMenu::TickOptionToLevel() {
    clEzMenu *self = this;
    unsigned int c;
    unsigned int c2;
    int offset;
    int i;
    unsigned char v;
    v = self->fade->Value();
    c = 0xFFFFFF00 | (unsigned char)(255 - v);
    i = 6;
    offset = 0x378;
    for (; i < 12; ++i, offset += 0x94) ((G2DSprite *)((char *)self->sprites + offset))->SetColor(c);
    i = 19;
    offset = 0xafc;
    for (; i < 26; ++i, offset += 0x94) ((G2DSprite *)((char *)self->sprites + offset))->SetColor(c);
    c2 = 0xFFFFFF00 | v;
    i = 26;
    offset = 0xf08;
    for (; i < 32; ++i, offset += 0x94) ((G2DSprite *)((char *)self->sprites + offset))->SetColor(c2);
    i = 32;
    offset = 0x1280;
    for (; i < 35; ++i, offset += 0x94) ((G2DSprite *)((char *)self->sprites + offset))->SetColor(c2);
    self->fade->Step();
    if (self->fade->Done()) {
        i = 6;
        offset = 0x378;
        for (; i < 12; ++i, offset += 0x94) ((G2DSprite *)((char *)self->sprites + offset))->SetColor(0xFFFFFF00);
        i = 19;
        offset = 0xafc;
        for (; i < 26; ++i, offset += 0x94) ((G2DSprite *)((char *)self->sprites + offset))->SetColor(0xFFFFFF00);
        i = 26;
        offset = 0xf08;
        for (; i < 32; ++i, offset += 0x94) ((G2DSprite *)((char *)self->sprites + offset))->SetColor(0xFFFFFFFF);
        i = 32;
        offset = 0x1280;
        for (; i < 35; ++i, offset += 0x94) ((G2DSprite *)((char *)self->sprites + offset))->SetColor(0xFFFFFFFF);
        self->state = 11;
    }
}

void clEzMenu::DrawOption() {
    clEzMenu *self = this;
    DrawRange(self, 6, 12, (-1.0f));
    DrawRange(self, 19, 26, (-1.0f));
}

void clEzMenu::TickOption() {
    clEzMenu *self = this;
    InputPlayer *input = InputMgr_GetPlayer(GetInputManager(), 0);
    if (input->IsPressed(INPUT_STEER_MINUS) == 1) self->option = 0;
    else if (input->IsPressed(INPUT_STEER_PLUS) == 1) self->option = 1;
    SetOption(self);
    if (input->IsPressed(2) == 1) {
        self->fade->Set(0, 255, 22);
        SetColorRange(self, 12, 19, 0xFFFFFF00);
        self->state = 7;
    }
    if (input->IsPressed(INPUT_ACCEL) == 1) {
        self->fade->Set(0, 255, 22);
        SetColorRange(self, 26, 32, 0xFFFFFF00);
        SetColorRange(self, 32, 35, 0xFFFFFF00);
        self->state = 9;
    }
}

void clEzMenu::DrawSelectAndOption() {
    clEzMenu *self = this;
    DrawRange(self, 6, 12, (-1.0f));
    DrawRange(self, 19, 26, (-1.0f));
    DrawRange(self, 12, 19, (-1.0f));
}

void clEzMenu::TickOptionToSelect() {
    clEzMenu *self = this;
    unsigned char v = self->fade->Value();
    unsigned int c = WithAlpha(0xFFFFFF00, v);
    SetColorRange(self, 12, 19, c);
    SetAlphaRange(self, 19, 26, (unsigned char)(255 - v));
    self->fade->Step();
    if (self->fade->Done()) {
        SetColorRange(self, 12, 26, 0xFFFFFFFF);
        self->state = 5;
    }
}

void clEzMenu::TickSelectToOption() {
    clEzMenu *self = this;
    unsigned char v = self->fade->Value();
    unsigned int c = WithAlpha(0xFFFFFF00, (unsigned char)(255 - v));
    SetColorRange(self, 12, 19, c);
    SetAlphaRange(self, 19, 26, v);
    self->fade->Step();
    if (self->fade->Done()) {
        SetColorRange(self, 12, 26, 0xFFFFFFFF);
        self->state = 8;
    }
}

void clEzMenu::DrawSelect() {
    clEzMenu *self = this;
    DrawRange(self, 6, 12, (-1.0f));
    DrawRange(self, 12, 19, (-1.0f));
}

void clEzMenu::TickSelect() {
    clEzMenu *self = this;
    InputPlayer *input = InputMgr_GetPlayer(GetInputManager(), 0);
    if (input->IsPressed(INPUT_STEER_MINUS) == 1) self->selection = 0;
    else if (input->IsPressed(INPUT_STEER_PLUS) == 1) self->selection = 1;
    self->sprites[18].SetCenter((Vec2f *)&menuSelectRects[self->selection], 1.0f);
    if (input->IsPressed(2) == 1) {
        self->fade->Set(255, 0, 22);
        SetColorRange(self, 0, 6, 0xFFFFFF00);
        self->state = 3;
    }
    if (input->IsPressed(INPUT_ACCEL) == 1) {
        self->fade->Set(0, 255, 22);
        SetColorRange(self, 19, 26, 0xFFFFFF00);
        SetOption(self);
        self->state = 6;
    }
}

void clEzMenu::TickSelectFadeIn() {
    clEzMenu *self = this;
    unsigned int c;
    int offset;
    int i;
    unsigned int v = self->fade->Value();
    c = (v << 24) | ((v & 255) << 16) | ((v & 255) << 8) | 255;
    i = 6;
    offset = 0x378;
    for (; i < 19; ++i, offset += 0x94) ((G2DSprite *)((char *)self->sprites + offset))->SetColor(c);
    self->fade->Step();
    if (self->fade->Done()) {
        i = 6;
        offset = 0x378;
        for (; i < 19; ++i, offset += 0x94) ((G2DSprite *)((char *)self->sprites + offset))->SetColor(0xFFFFFFFF);
        StrPcb_RunAndWaitIdle(StrPcb_GetInstance());
        StrPcb_ResetCommands_Neutral(StrPcb_GetInstance(), 1);
        self->state = 5;
        DebugHook_SetPhase(2);
    }
}

void clEzMenu::DrawTitleAndSelect() {
    clEzMenu *self = this;
    DrawRange(self, 6, 12, (-1.0f));
    DrawRange(self, 12, 19, (-1.0f));
    DrawRange(self, 0, 6, (-1.0f));
}

void clEzMenu::TickSelectToTitle() {
    clEzMenu *self = this;
    unsigned char v = self->fade->Value();
    unsigned int c = WithAlpha(0xFFFFFF00, (unsigned char)(255 - v));
    SetColorRange(self, 0, 6, c);
    SetAlphaRange(self, 12, 19, v);
    self->fade->Step();
    if (self->fade->Done()) {
        SetColorRange(self, 0, 6, 0xFFFFFFFF);
        SetColorRange(self, 12, 19, 0xFFFFFF00);
        self->state = 1;
    }
}

void clEzMenu::TickTitleToSelect() {
    clEzMenu *self = this;
    unsigned char v = self->fade->Value();
    unsigned int c = WithAlpha(0xFFFFFF00, v);
    SetColorRange(self, 0, 6, c);
    SetAlphaRange(self, 12, 19, (unsigned char)(255 - v));
    self->fade->Step();
    if (self->fade->Done()) {
        SetColorRange(self, 0, 6, 0xFFFFFF00);
        SetColorRange(self, 12, 19, 0xFFFFFFFF);
        StrPcb_RunAndWaitIdle(StrPcb_GetInstance());
        StrPcb_ResetCommands_Neutral(StrPcb_GetInstance(), 1);
        self->state = 5;
        DebugHook_SetPhase(2);
    }
}

static inline void DrawSprites6(clEzMenu *self) {
    for (int i = 0; i < 6; i++) self->context->DrawAtZ(&self->sprites[i], (-1.0f));
}
/* The loop sits in an inline helper: only an inlined loop gets the target's
 * `mr rOff, rI` strength-reduction init (see docs/archive/per_fn_matching_strategy.md). */
static inline void DrawFirstSprites(clEzMenu *self) {
    for (int i = 0; i < 6; i++) self->context->DrawAtZ(&self->sprites[i], (-1.0f));
}

void clEzMenu::DrawTitle() {
    clEzMenu *self = this;
    DrawFirstSprites(self);
}

void clEzMenu::TickTitleWait() {
    clEzMenu *self = this;
    if (InputMgr_GetPlayer(GetInputManager(), 0)->IsPressed(0x400)) {
        self->fade->Set(255, 0, 22);
        self->sprites[18].SetCenter((Vec2f *)&menuSelectRects[self->selection], 1.0f);
        self->state = 2;
    }
}

void clEzMenu::TickTitleFadeIn() {
    clEzMenu *self = this;
    unsigned int c;
    int offset;
    int i;
    unsigned int v = self->fade->Value();
    c = (v << 24) | ((v & 255) << 16) | ((v & 255) << 8) | 255;
    i = 0;
    offset = 0x0;
    for (; i < 6; ++i, offset += 0x94) ((G2DSprite *)((char *)self->sprites + offset))->SetColor(c);
    self->fade->Step();
    if (self->fade->Done()) {
        SetColorRange(self, 0, 6, 0xFFFFFFFF);
        self->state = 1;
    }
}

void clEzMenu::Draw() {
    clEzMenu *self = this;
    GX_EndDraw(0);
    PMF_CALL(self, clEzMenu_data_804E51A0[self->state % 14])();
    GX_BeginDraw();
}

void clEzMenu::Update() {
    clEzMenu *self = this;
    PMF_CALL(self, clEzMenu_data_804E5050[self->state % 14])();
}

clEzMenu::~clEzMenu() {
    delete[] sprites;
    TPLHolder_dtor(context, 1);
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
