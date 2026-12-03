/* clNameDisp and clNoDisp: the race HUD's player-name and card-number
 * panels (0x80245834..0x80246460), both `clCDispInterface`. One TU; in
 * address order clNameDisp Start/Draw/Update/factory/destructor/constructor,
 * then the same six for clNoDisp. Was HudSelectionStep.c,
 * HudSelectionUpdate.cpp (clNameDisp = HudFlow24/HudSelection),
 * FlowAdvance10.c, HudFlow20Update.cpp, HudFlow20Factory.cpp,
 * HudFlow20Dtor.cpp and AdvanceCardCtor.cpp (clNoDisp = HudFlow20/AdvanceCard).
 *
 * GC/2.6 `-inline deferred`: the definitions below are written highest
 * address first (code comes out in the reverse of definition order), which
 * also puts clNameDisp's table into .data before the constructor is
 * generated, so the constructor reaches the table and the two label tables
 * through one section base (r31 + 0x74), as in the target. The weak
 * clCDispInterface table this unit emits (keyed copy in anon_8021550C) is
 * the 12 zero bytes at 0x804EE88C: mwld drops it and zero-fills its space.
 * No data or text reorder is needed. */
/* FAKEMATCH: this unit declares its own clCounterInterface below (the class
 * whose table, record and name it must emit); the counter base of the
 * included headers is spelled FlowFader here so the two do not collide. */
#define clCounterInterface FlowFader
#include "game/RaceDigitGapPrivate.h"
#include "game/types/PlayerData.h"
#include "game/types/clCDispInterface.h"
#include "game/types/HudPosition.h"
#include "game/types/HudSelectionPosition.h"
#undef clCounterInterface

extern "C" {
extern const float lbl_806DBF18, lbl_806DBF1C, lbl_806DBF20, lbl_806DBF24;
extern PlayerData g_playerData;
extern int g_characterId;
void CardName_ReleaseTexture();
void MemoryManager_TimedFree(void *);
int TextRenderer_GetInstance();
void TexMgr_SetTextureW(TextManager *, const char *, ...);
void TexMgr_SetScale(TextManager *, float, float);
void TextRenderer_Draw(int, TextManager *, int);
void TexMgr_Apply(TextManager *);
void ReleaseResource(int);
void SpriteHandle_SetScale(void *, float, float);
void SpriteHandle_SetPos(void *, float, float);

/* Short labels sit in .sdata2. */
extern const char lbl_806DBEE0[], lbl_806DBEE8[], lbl_806DBEF0[], lbl_806DBEF8[];
extern const char lbl_806DBF00[], lbl_806DBF08[], lbl_806DBF10[];

/* .rodata 0x803EF668..: the character names (Shift-JIS), then the panel positions. */
extern const char HudSelectionUpdate_rodata_803EF668[12] __attribute__((aligned(8))) = {
    -125, -117, -125, 67, -127, 91, -125, 87, 0, 0, 0, 0
};
extern const char HudSelectionUpdate_rodata_803EF674[12] = {
    -125, 76, -125, 109, -125, 115, -125, 73, 0, 0, 0, 0
};
extern const char HudSelectionUpdate_rodata_803EF680[12] = {
    -125, 104, -125, -109, -125, 76, -127, 91, 0, 0, 0, 0
};
extern const char HudSelectionUpdate_rodata_803EF68C[12] = {
    -125, -120, -125, 98, -125, 86, -127, 91, 0, 0, 0, 0
};
extern const char HudSelectionUpdate_rodata_803EF698[12] = {
    -125, 112, -125, 98, -125, 78, -125, 125, -125, -109, 0, 0
};
extern const char HudSelectionUpdate_rodata_803EF6A4[12] = {
    -125, 126, -125, 89, -125, 112, -125, 98, -125, 78, 0, 0
};
extern const char HudSelectionUpdate_rodata_803EF6B0[12] = {
    -125, 65, -125, 74, -125, 120, -125, 67, 0, 0, 0, 0
};
extern const char HudSelectionUpdate_rodata_803EF6BC[12] = {
    -125, -113, -125, -117, -125, 67, -127, 91, -125, 87, 0, 0
};
extern const char HudSelectionUpdate_rodata_803EF6C8[12] = {
    -126, -36, -126, -33, -126, -63, -126, -65, 0, 0, 0, 0
};
extern const char HudSelectionUpdate_rodata_803EF6D4[12] = {
    -126, 108, -126, 96, -126, 113, -126, 104, -126, 110, 0, 0
};
extern const char HudSelectionUpdate_rodata_803EF6E0[12] = {
    -126, 107, -126, 116, -126, 104, -126, 102, -126, 104, 0, 0
};
extern const char HudSelectionUpdate_rodata_803EF6EC[12] = {
    -126, 118, -126, 96, -126, 113, -126, 104, -126, 110, 0, 0
};
extern const char HudSelectionUpdate_rodata_803EF6F8[12] = {
    -126, 111, -126, 100, -126, 96, -126, 98, -126, 103, 0, 0
};
extern const char HudSelectionUpdate_rodata_803EF704[12] = {
    -126, 106, -126, 104, -126, 109, -126, 102, 0, 0, 0, 0
};
extern const char HudSelectionUpdate_rodata_803EF710[12] = {
    -126, 115, -126, 110, -126, 96, -126, 99, 0, 0, 0, 0
};
extern const char HudSelectionUpdate_rodata_803EF71C[12] = {
    -126, 120, -126, 110, -126, 114, -126, 103, -126, 104, 0, 0
};
extern const char HudSelectionUpdate_rodata_803EF728[12] = {
    -126, 108, -126, -109, -127, 68, -126, 111, 0, 0, 0, 0
};
extern const char HudSelectionUpdate_rodata_803EF734[12] = {
    -126, 118, -126, 96, -126, 107, -126, 116, 0, 0, 0, 0
};
extern const char HudSelectionUpdate_rodata_803EF740[12] = {
    -126, 108, -126, 96, -126, 108, -126, 100, 0, 0, 0, 0
};
extern const HudPosition HudFlow20Update_rodata_803EF74C[2] = {
    { 20.0f, 303.6f },
    { 20.0f, 339.0f }
};
extern const HudSelectionPosition HudSelectionUpdate_rodata_803EF75C[4] = {
    { 64.399994f, 303.6f },
    { 64.399994f, 339.0f },
    { 48.0f, 303.6f },
    { 48.0f, 339.0f }
};
}

static const char *internationalLabels[13] = {
    lbl_806DBEE0, HudSelectionUpdate_rodata_803EF668, lbl_806DBEE8, lbl_806DBEF0,
    lbl_806DBEF8, HudSelectionUpdate_rodata_803EF674, HudSelectionUpdate_rodata_803EF680,
    HudSelectionUpdate_rodata_803EF68C, HudSelectionUpdate_rodata_803EF698,
    HudSelectionUpdate_rodata_803EF6A4, HudSelectionUpdate_rodata_803EF6B0,
    HudSelectionUpdate_rodata_803EF6BC, HudSelectionUpdate_rodata_803EF6C8
};
static const char *japaneseLabels[13] = {
    HudSelectionUpdate_rodata_803EF6D4, HudSelectionUpdate_rodata_803EF6E0,
    HudSelectionUpdate_rodata_803EF6EC, HudSelectionUpdate_rodata_803EF6F8,
    HudSelectionUpdate_rodata_803EF704, HudSelectionUpdate_rodata_803EF710, lbl_806DBF00,
    HudSelectionUpdate_rodata_803EF71C, lbl_806DBF08, HudSelectionUpdate_rodata_803EF728,
    lbl_806DBF10, HudSelectionUpdate_rodata_803EF734, HudSelectionUpdate_rodata_803EF740
};

/* A counter interface with ten pure virtual functions. Nothing in the
 * target uses it; its weak table (0x804EE898, slots all zero), record and
 * name sit between clCDispInterface's and clNoDisp's, see ProbeCounter. */
class clCounterInterface {
public:
    clCounterInterface() {}
    virtual void f0() = 0; virtual void f1() = 0; virtual void f2() = 0; virtual void f3() = 0;
    virtual void f4() = 0; virtual void f5() = 0; virtual void f6() = 0; virtual void f7() = 0;
    virtual void f8() = 0; virtual void f9() = 0;
};
/* A counter keyed in some other unit (no table emitted here). */
class clCounter : public clCounterInterface {
public:
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4();
    virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9();
};

/* The player's name over the kart. */
class clNameDisp : public clCDispInterface {
public:
    int layer;
    int state;
    int index;
    VHolder<clFloatCounter> slide;
    VHolder<clFloatCounter> fade;
    TextManager *text;
    int context;
    clNameDisp(int layer_);
    virtual ~clNameDisp();
    virtual void Update();
    virtual void Draw();
    virtual void Start(int delay);
};

/* The card number panel. */
class clNoDisp : public clCDispInterface {
public:
    int layer;
    void *sprite;
    int state;
    int index;
    VHolder<clFloatCounter> slide;
    VHolder<clFloatCounter> scale;
    clNoDisp(int layer_);
    virtual ~clNoDisp();
    virtual void Update();
    virtual void Draw();
    virtual void Start(int delay);
};

clNoDisp::clNoDisp(int layer_)
    : layer(layer_), sprite(0), state(-1), index(1),
      slide(new clFloatCounter(lbl_806DBF18)), scale(new clFloatCounter(lbl_806DBF18)) {
    PreloadResource(0xC29);
    slide.p->Set(lbl_806DBF24, lbl_806DBF18, 7);
    scale.p->Set(lbl_806DBF1C, lbl_806DBF1C, 1);
    int resource = 0xC29;
    int idx = GetDisplayBufferIndex();
    if (idx >= 0 && idx <= 3) resource = idx + 0xC29;
    else state = 5;
    if (ServiceEnable_Get() && !ServiceValue_Get() && Sci2Card_GetByteFlag1224()) index = 0;
    ResCtrl ctrl;
    ctrl.resId = resource;
    sprite = SpriteHandle_CreateDefault(&ctrl, layer);
    SpriteHandle_SetActiveFlag(sprite, 0);
    SpriteHandle_RecomputeCull(sprite);
    if (g_gameMode != 2) state = 5;
}

clNoDisp::~clNoDisp() {
    ReleaseResource(0xc29);
    SpriteHandle_Destroy(sprite);
}

extern "C" clNoDisp *clNoDisp_Create(int layer) { return new clNoDisp(layer); }

void clNoDisp::Update() {
    switch (state) {
    case -1:
        if (g_countdownPhase <= 3) {
            state = 0;
            SpriteHandle_SetActiveFlag(sprite, 1);
        }
        return;
    case 0:
        slide.p->Step();
        if (slide.p->Done()) {
            state = 1;
            slide.p->Set(lbl_806DBF18, lbl_806DBF18, 1);
        }
        break;
    case 1:
        if (g_countdownPhase <= 2) {
            scale.p->Set(lbl_806DBF1C, lbl_806DBF20, 4);
            state = 2;
        }
        break;
    case 2:
        if (scale.p->Done() && scale.p->Value() == lbl_806DBF1C)
            state = 3;
        break;
    case 3: break;
    case 4:
        slide.p->Step();
        if (slide.p->Done()) {
            state = 5;
            SpriteHandle_SetActiveFlag(sprite, 0);
            SpriteHandle_RecomputeCull(sprite);
            return;
        }
        break;
    case 5: return;
    default: return;
    }
    if (id > 0 && --id <= 0) {
        id = 0;
        state = 4;
        slide.p->Set(lbl_806DBF18, lbl_806DBF24, 7);
    }
    /* fakematch (permuter): the redundant sign-bit mask triggers a second
     * schedule of the table-address and Y-fader loads.
     * natural: index the two positions directly with index. */
    float offset = HudFlow20Update_rodata_803EF74C[(unsigned)index & 0x7FFFFFFFu].x
                 - slide.p->Value();
    clFloatCounter *y = scale.p;
    SpriteHandle_SetScale(sprite, y->Value(), y->Value());
    SpriteHandle_SetPos(sprite, offset, HudFlow20Update_rodata_803EF74C[index].y);
    SpriteHandle_SetActiveFlag(sprite, 1);
    SpriteHandle_RecomputeCull(sprite);
    scale.p->Step();
    if (scale.p->Done()) {
        float value = scale.p->Value();
        if (lbl_806DBF20 == value)
            scale.p->Set(lbl_806DBF20, lbl_806DBF1C, 4);
        else if (lbl_806DBF1C == value)
            scale.p->Set(lbl_806DBF1C, lbl_806DBF1C, 1);
    }
}

void clNoDisp::Draw() {}

void clNoDisp::Start(int delay) {
    if (state < 4) id = delay + 1;
}

clNameDisp::clNameDisp(int layer_)
    : layer(layer_), state(-1), index(1), slide(new clFloatCounter(lbl_806DBF18)),
      fade(new clFloatCounter(lbl_806DBF18)) {
    text = new TextManager;
    context = TextRenderer_GetInstance();
    slide.p->Set(lbl_806DBF24, lbl_806DBF18, 7);
    fade.p->Set(lbl_806DBF1C, lbl_806DBF1C, 1);
    if (Sci2Card_GetByteFlag1224() == 1) {
        TexMgr_SetTextureW(text, (const char *)&g_playerData);
    } else {
        int character = g_characterId;
        const char *s = isJapanese() == 0 ? internationalLabels[character] : japaneseLabels[character];
        TexMgr_SetTexture(text, s);
    }
    if (ServiceEnable_Get() && !ServiceValue_Get() && Sci2Card_GetByteFlag1224())
        index = 0;
    if (g_gameMode == 2) {
        index += 2;
        TexMgr_SetAlign(text, 0);
    } else {
        TexMgr_SetAlign(text, 1);
    }
    text->font = 0;
    TexMgr_SetScale(text, lbl_806DBF1C, lbl_806DBF1C);
    TexMgr_ApplyAlign(text);
    TexMgr_Apply(text);
}

clNameDisp::~clNameDisp() {
    if (text) MemoryManager_TimedFree(text);
    CardName_ReleaseTexture();
    context = 0;
}

extern "C" clNameDisp *clNameDisp_Create(int layer) { return new clNameDisp(layer); }

void clNameDisp::Update() {
    switch (state) {
    case -1:
        if (g_countdownPhase <= 3) state = 0;
        return;
    case 0:
        slide.p->Step();
        if (slide.p->Done()) {
            state = 1;
            slide.p->Set(lbl_806DBF18, lbl_806DBF18, 1);
        }
        break;
    case 1:
        if (g_countdownPhase <= 2) {
            fade.p->Set(lbl_806DBF1C, lbl_806DBF20, 4);
            state = 2;
        }
        break;
    case 2:
        if (fade.p->Done() && fade.p->Value() == lbl_806DBF1C) state = 3;
        break;
    case 4:
        slide.p->Step();
        if (slide.p->Done()) {
            state = 5;
            return;
        }
        break;
    case 5:
        return;
    default:
        return;
    case 3:
        break;
    }
    if (id > 0) {
        if (--id <= 0) {
            id = 0;
            state = 4;
            slide.p->Set(lbl_806DBF18, lbl_806DBF24, 7);
        }
    }
    float value = slide.p->Value();
    TexMgr_SetPos(text, HudSelectionUpdate_rodata_803EF75C[index].x - value,
                HudSelectionUpdate_rodata_803EF75C[index].y);
    float alpha = fade.p->Value();
    TexMgr_SetScale(text, alpha, alpha);
    TextRenderer_Draw(context, text, layer);
    fade.p->Step();
    if (fade.p->Done()) {
        float v = fade.p->Value();
        if (lbl_806DBF20 == v) fade.p->Set(lbl_806DBF20, lbl_806DBF1C, 4);
        else if (lbl_806DBF1C == v) fade.p->Set(lbl_806DBF1C, lbl_806DBF1C, 1);
    }
}

void clNameDisp::Draw() {}

/* ASSUMED, not in the target (matching_rules §0, dead-stripped user rule):
 * the only way the compiler emits clCounterInterface's table, record and
 * name, in the target places, is an inline use of its constructor here. The
 * linker strips this function, and with it the only reference to clCounter's
 * table (renamed onto clNoDisp's in tools/extab_user_renames.json so the
 * link resolves). The original was some user of a counter that the linker
 * dropped; which one is unknown. */
static void *ProbeCounter() { return new clCounter; }

void clNameDisp::Start(int delay) {
    if (state < 4) id = delay + 1;
}
