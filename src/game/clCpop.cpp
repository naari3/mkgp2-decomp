/*
 * The card prompts of the challenge result (clCpopSuccess, clCpopFail,
 * clCpopFail1) and the text sprite row they draw (TextRow), 0x802170F0..
 * 0x80218B5C. Built with -inline deferred and -sym on: the functions are
 * generated in the reverse of this order, and those defined in the .inc
 * files get .text sections of their own after the main file's functions.
 */
#define GAME_FLOWFADERI_CTOR_OUT_OF_LINE
#include "game/CoinMilestone.h"
#include "game/FadeLogo.h"
#include "game/types/TextManager.h"
#include "game/types/PtrVec.h"
#include "game/types/TextRow.h"
#include "game/types/clYTaskInterface.h"
#include "game/types/clFloatCntScheduler.h"
#include "game/types/clCpop.h"

/* ---- TextRow_Layout.cpp ---- */

/* ---- text sprite row ---- */


extern "C" {
void TexMgr_SetScale(TextManager *t, float sx, float sy);
void *TextRenderer_GetInstance(void);
void TextRenderer_Draw(void *list, TextManager *t, int layer);
/* The TextRow part reads its own pool (.sdata2 0x806DAEC0..0x806DAED8,
 * padded to 8, with its own 0.0 and 1.0): it looks like a unit of its own,
 * so its constants stay in autodata while the rest of the file pools its
 * literals from 0x806DAED8. */
extern const float lbl_806DAEC0;
extern const float lbl_806DAEC4;
extern const float lbl_806DAEC8;
extern const float lbl_806DAECC;
extern const float lbl_806DAED0;
}

/* FlowScene.h declares these on TextManager; same object. */
static inline void SetText(TextManager *t, const char *s) {
    TexMgr_SetTexture((TextManager *)t, s);
}
static inline void SetPos(TextManager *t, float x, float y) {
    TexMgr_SetPos((TextManager *)t, x, y);
}
static inline void SetAlign(TextManager *t, int mode) {
    TexMgr_SetAlign((TextManager *)t, mode);
}


static inline unsigned int PackColor(int r, int g, int b, int a) {
    return ((r & 0xFF) << 24) | ((g & 0xFF) << 16) | ((b & 0xFF) << 8) | (a & 0xFF);
}


static inline float Advance(TextManager *t, float gap) {
    float delta = gap - t->cursorX;
    return delta + t->advance;
}


/* ---- TextRow_AddText.cpp ---- */

/* ---- text sprite row ---- */


/* FlowScene.h declares these on TextManager; same object. */




/* ---- TextRow_Draw.cpp ---- */

/* ---- text sprite row ---- */


/* FlowScene.h declares these on TextManager; same object. */




/* ---- clCpop.cpp ---- */
/* Deferred generation: out-of-line definitions follow reverse target order. */
/* ---- text sprite row ---- */





/* ---- "insert card" prompt ---- */


/* Where the prompt sprites sit: the unit's first .rodata object. */
static const float sPromptPos[6] = { 320.0f, 250.0f, 275.0f, 134.0f, 387.0f, 240.0f };

extern "C" {
#include "game/clGame.h"
#include "game/SpriteGroupCreate.h"
#include "game/SpriteHandle.h"
}

static inline unsigned int PackGray(unsigned char r, unsigned char g, unsigned char b, unsigned char a) {
    return (r << 24) | (g << 16) | (b << 8) | a;
}

static inline int PromptRes() {
    return IsCardValid() == 1 ? 0xB1A : 0xCD7;
}


/* Card logo bouncing in (vtable __vt__11clCpopFail1). */
struct clCpopFail1 : clCTaskInterface {
    int layer;
    VHolder<clFloatCntSchedule> key1;
    VHolder<clFloatCntScheduler> seq1;
    VHolder<clFloatCntSchedule> key2;
    VHolder<clFloatCntScheduler> seq2;
    VHolder<clFloatCntSchedule> key3;
    VHolder<clFloatCntScheduler> seq3;
    clCpopFail1(int layer_, int id_);
    ~clCpopFail1();
    void Finish();
    void Update();
    void Draw();
};

#include "src/game/clCpop_counterctor.inc"
#include "src/game/clCpop_failfinish.inc"


clCpopFail1::clCpopFail1(int layer_, int id_) : clCTaskInterface(id_), layer(layer_) {
    key1.Reset(new clFloatCntSchedule(11, -5.0f, 310.0f));
    key1.p->Append(8, 280.0f);
    key1.p->Append(7, 310.0f);
    key1.p->Append(0x5A, 310.0f);
    key2.Reset(new clFloatCntSchedule(11, 1.0f, 1.2f));
    key2.p->Append(8, 0.8f);
    key2.p->Append(7, 1.0f);
    key2.p->Append(0x5A, 1.0f);
    key3.Reset(new clFloatCntSchedule(11, 1.0f, 0.6f));
    key3.p->Append(8, 1.25f);
    key3.p->Append(7, 1.0f);
    key3.p->Append(0x5A, 1.0f);
    seq1.Reset(new clFloatCntScheduler(key1.p, false));
    seq2.Reset(new clFloatCntScheduler(key2.p, false));
    seq3.Reset(new clFloatCntScheduler(key3.p, false));
}

clCpopFail1::~clCpopFail1() {
}

void clCpopFail1::Finish() {
    delete this;
}

void clCpopFail1::Update() {
    ResCtrl rc;
    if (g_cupId == 14) {
        rc.resId = 0x14B6;
    } else if (IsCardValid() == 1) {
        rc.resId = 0xB1B;
    } else {
        rc.resId = 0xCD8;
    }
    rc.Show(320.0f, seq1.p->tween.p->Value(), 1.0f);
    rc.SetScaleXY(seq2.p->tween.p->Value(), seq3.p->tween.p->Value());
    SpriteHandle_DrawOnce(&rc, layer);
    seq1.p->Update();
    seq2.p->Update();
    seq3.p->Update();
    if (seq1.p->Done()) {
        finishState = 1;
    }
}

void clCpopFail1::Draw() {
}

clCpopFail::clCpopFail(int layer_, int id_) : clCTaskInterface(id_), list(new TaskListImpl) {
    TaskListImpl *l = list.p;
    l->Add(new clCpopFail1(layer_, 0), 0);
}

clCpopFail::~clCpopFail() {
}

extern "C" void clCpopFail_Preload(void) {
    if (g_cupId == 14) {
        PreloadResource(0x14B6);
    } else if (IsCardValid() == 1) {
        PreloadResource(0xB1B);
    } else {
        PreloadResource(0xCD8);
    }
}

void clCpopFail::Update() {
    if (list.p->entries.count <= 0) {
        finishState = 1;
    }
    list.p->Update();
    list.p->Draw();
}

void clCpopFail::Draw() {
}

clCpopSuccess::clCpopSuccess(int layer_, int id_) : clCTaskInterface(id_), layer(layer_), state(0) {
    alpha = new clIntCounter[4];
    scale = new clFloatCounter[5];
    alpha[0].Set(0, 0, 6);
    alpha[1].Set(0xFF, 0xFF, 6);
    scale[0].Set(0.3f, 0.3f, 6);
    scale[1].Set(0.3f, 0.3f, 6);
    alpha[2].Set(0, 0xFF, 12);
    scale[2].Set(0.3f, 1.1f, 12);
    alpha[3].Set(0, 0, 1);
    scale[3].Set(1.0f, 1.0f, 1);
    scale[4].Set(0.0f, 0.0f, 1);
}

clCpopSuccess::~clCpopSuccess() {
    delete[] scale;
    delete[] alpha;
}

extern "C" void clCpopSuccess_Preload(void) {
    if (IsCardValid() == 1) {
        PreloadResource(0xB1A);
    } else {
        PreloadResource(0xCD7);
    }
}

void clCpopSuccess::Intro() {
    float sx = scale[0].Value();
    float sy = scale[1].Value();
    int a0 = alpha[0].Value();
    int a1 = alpha[1].Value();
    ResCtrl rc;
    rc.resId = PromptRes();
    rc.SetScaleXY(sx, sy);
    rc.Show(sPromptPos[0], sPromptPos[1], 1.0f);
    rc.SetColor(a0 | 0xFFFFFF00);
    SpriteHandle_DrawOnce(&rc, layer);
    rc.mode = 3;
    rc.SetColor(a1 | 0xFFFFFF00);
    SpriteHandle_DrawOnce(&rc, layer);
    float gs = scale[2].Value();
    unsigned char g = alpha[2].Value();
    ResCtrl_Clear(&rc);
    rc.resId = PromptRes();
    rc.SetScaleXY(gs, gs);
    rc.blendMode = 1;
    rc.blendSrc = 1;
    rc.blendDst = 1;
    rc.Show(sPromptPos[0], sPromptPos[1], 1.0f);
    rc.SetColor(PackGray(g, g, g, 0xFF));
    SpriteHandle_DrawOnce(&rc, layer);
    alpha[2].Step();
    scale[2].Step();
    if (scale[2].Done()) {
        float v = scale[2].Value();
        if (1.1f == v) {
            alpha[2].Set(0xFF, 0x7F, 6);
            scale[2].Set(1.1f, 1.25f, 6);
        } else if (1.25f == v) {
            alpha[2].Set(0x7F, 0, 5);
            scale[2].Set(1.25f, 1.5f, 5);
        }
    }
    alpha[0].Step();
    alpha[1].Step();
    scale[0].Step();
    scale[1].Step();
    if (scale[0].Done()) {
        float v = scale[0].Value();
        if (0.3f == v) {
            scale[0].Set(0.3f, 0.99f, 9);
            scale[1].Set(0.3f, 0.99f, 9);
            alpha[0].Set(0, 0xFF, 9);
        } else if (0.99f == v) {
            scale[0].Set(1.0f, 1.08f, 3);
            scale[1].Set(1.0f, 1.08f, 3);
        } else if (1.08f == v) {
            scale[0].Set(1.08f, 1.0f, 3);
            scale[1].Set(1.08f, 1.0f, 3);
        } else if (1.0f == v) {
            scale[0].Set(1.0f, 1.01f, 0x4F);
            scale[1].Set(1.0f, 1.01f, 0x4F);
            alpha[1].Set(0xFF, 0, 14);
        } else {
            scale[0].Set(1.0f, 0.95f, 5);
            scale[1].Set(1.0f, 1.15f, 5);
            alpha[1].Set(0, 0xFF, 5);
            alpha[2].Set(0, 0, 5);
            scale[2].Set(0.95f, 0.95f, 5);
            scale[3].Set(1.15f, 1.15f, 5);
            scale[4].Set(0.0f, 0.0f, 5);
            state = 1;
        }
    }
}

void clCpopSuccess::Hold() {
    float sx = scale[0].Value();
    float sy = scale[1].Value();
    int a0 = alpha[0].Value();
    int a1 = alpha[1].Value();
    ResCtrl rc;
    rc.resId = PromptRes();
    rc.SetScaleXY(sx, sy);
    rc.Show(sPromptPos[0], sPromptPos[1], 1.0f);
    rc.SetColor(a0 | 0xFFFFFF00);
    SpriteHandle_DrawOnce(&rc, layer);
    rc.mode = 3;
    rc.SetColor(a1 | 0xFFFFFF00);
    SpriteHandle_DrawOnce(&rc, layer);
    float gx = scale[2].Value();
    float gy = scale[3].Value();
    float off = scale[4].Value();
    unsigned char g = alpha[2].Value();
    ResCtrl_Clear(&rc);
    rc.resId = PromptRes();
    rc.SetScaleXY(gx, gy);
    rc.blendMode = 1;
    rc.blendSrc = 1;
    rc.blendDst = 1;
    rc.Show(sPromptPos[0] + off, sPromptPos[1], 1.0f);
    rc.SetColor(PackGray(g, g, g, 0xFF));
    SpriteHandle_DrawOnce(&rc, layer);
    rc.Show(sPromptPos[0] - off, sPromptPos[1], 1.0f);
    SpriteHandle_DrawOnce(&rc, layer);
    alpha[0].Step();
    alpha[1].Step();
    scale[0].Step();
    scale[1].Step();
    alpha[2].Step();
    scale[2].Step();
    scale[3].Step();
    scale[4].Step();
    if (scale[2].Done()) {
        if (scale[2].Value() == 0.95f) {
            alpha[0].Set(0, 0, 1);
            alpha[1].Set(0, 0, 1);
            alpha[2].Set(0, 0xFF, 10);
            scale[2].Set(0.95f, 1.8f, 10);
            scale[3].Set(1.15f, 0.4f, 10);
            scale[4].Set(0.0f, 106.0f, 10);
        } else {
            finishState = 1;
        }
    }
}

void clCpopSuccess::Update() {
    switch (state) {
    case 0:
        Intro();
        break;
    case 1:
        Hold();
        break;
    }
}

void clCpopSuccess::Draw() {
}

extern "C" TextRow *TextRow_ctor(TextRow *row) {
    row->sprites.cap = 0;
    row->sprites.count = 0;
    row->sprites.data = 0;
    row->layer = 6;
    row->align = 0;
    row->font = 1;
    row->alpha = 0xFF;
    row->dirty = 0;
    row->x = row->y = lbl_806DAEC0;
    row->sx = row->sy = lbl_806DAED0;
    return row;
}

#include "src/game/clCpop_successfinish.inc"


/* FlowScene.h declares the destructor out of line; here it is inlined. */
inline TextManager::~TextManager() {}

TextRow::~TextRow() {
    for (TextManager **it = sprites.begin(); it != sprites.end(); it++) {
        delete *it;
    }
}



/* Text sprite row (TextRow_Layout, _AddText, _Draw come first in the target;
   deferred generation emits them in reverse, so they go last here). */

extern "C" void TextRow_Draw(TextRow *row) {
    void *list = TextRenderer_GetInstance();
    for (TextManager **it = row->sprites.begin(); it != row->sprites.end(); it++) {
        TextRenderer_Draw(list, *it, row->layer);
    }
}

extern "C" void TextRow_AddText(TextRow *row, const char *text, unsigned char r, unsigned char g, unsigned char b, float spacing) {
    row->dirty = 1;
    TextManager *t = new TextManager;
    SetText(t, text);
    t->color = PackColor(r, g, b, row->alpha);
    SetPos(t, row->x, row->y);
    TexMgr_SetScale(t, row->sx, row->sy);
    t->font = row->font;
    SetAlign(t, row->align);
    t->advance = spacing;
    row->sprites.push_back(t);
}

extern "C" void TextRow_Layout(TextRow *row) {
    float gap;
    float width = lbl_806DAEC0;
    float x = row->x;
    TextManager **it;
    if (row->font == 0) {
        gap = lbl_806DAEC4;
    } else {
        gap = lbl_806DAEC8;
    }
    row->dirty = 0;
    for (it = row->sprites.begin(); it != row->sprites.end(); it++) {
        (*it)->font = row->font;
        SetAlign(*it, 2);
        TexMgr_ApplyAlign(*it);
        width += (*it)->cursorX;
    }
    if (row->align == 1) {
        x -= lbl_806DAECC * width;
    } else if (row->align == 2) {
        x -= width;
    }
    for (it = row->sprites.begin(); it != row->sprites.end(); it++) {
        SetAlign(*it, 0);
        SetPos(*it, x, row->y);
        x += Advance(*it, gap);
        TexMgr_ApplyAlign(*it);
    }
}

static inline unsigned int PackColorB(unsigned char r, unsigned char g, unsigned char b, unsigned char a) {
    return ((r & 0xFF) << 24) | ((g & 0xFF) << 16) | ((b & 0xFF) << 8) | (a & 0xFF);
}

extern "C" void TextRow_SetAlpha(TextRow *row, unsigned char alpha) {
    TextManager *sprite;
    row->alpha = alpha;
    for (TextManager **it = row->sprites.begin(); it != row->sprites.end(); it++) {
        unsigned char a;
        unsigned int color;
        sprite = *it;
        a = row->alpha;
        color = sprite->color;
        sprite->color = PackColorB(color >> 24, color >> 16, color >> 8, a);
    }
}
