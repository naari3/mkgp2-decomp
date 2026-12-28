/* Its tables leave Finish/Update/Draw pure (null slots). */
/* The counters with the header's inline destructors: the unit constructs
 * them and so carries weak copies of their tables. The linker keeps another
 * unit's; the type names ("clFloatCounter", "clCounterInterface",
 * "clIntCounter") stay behind in this unit's .rodata. */
#include "game/types/clMnYesNo.h"
#include "game/types/ResCtrl.h"
#include "game/TextRenderer_Draw.h"
#include "game/shared_param_table.h"
#include "game/GameIds.h"
#include "game/types/BackupData.h"
#include "game/CreditMgr.h"
#include "game/clMnPopup.h"
#include "game/clMnYesNoWindow.h"
/* clMnCdAllow's start position, and the x / y offsets of the two button
 * sprites (RES_SEL3_SHADOW, then RES_SEL3_WINDOW): named objects, the head of the .sdata2 pool
 * (0x806DAAF8..0x806DAB10). */
const YesNoPos g_yesNoArrowStartPos = { 314.0f, 242.0f };
const float g_yesNoButtonSpriteX[2] = { 10.0f, 0.0f };
const float g_yesNoButtonSpriteY[2] = { 10.0f, 0.0f };
static inline clMnYesNoWindow *CastYesNoTask(clMnTaskInterface *task) { return dynamic_cast<clMnYesNoWindow *>(task); }
extern "C" {
extern const float kYesLabelOffsetX[3] = {
    -4.0f, -14.0f, 0.0f
};
extern const float kYesLabelOffsetY[3] = {
    52.0f, -94.0f, 7.0f
};
extern const float kNoLabelOffsetX[3] = {
    -14.0f, 0.0f, -107.0f
};
extern const float kNoLabelOffsetY[3] = {
    -94.0f, 7.0f, 90.0f
};
}
static inline clMnYesNoInterface *CastYesNoButton(clMnTaskInterface *task) {
    return dynamic_cast<clMnYesNoInterface *>(task);
}
static inline clMnCdAllow *CastYesNoCursor(clMnTaskInterface *task) { return dynamic_cast<clMnCdAllow *>(task); }
static inline clMnSelYes *CastYesNoButtonL(clMnTaskInterface *task) { return dynamic_cast<clMnSelYes *>(task); }
static inline clMnSelNo *CastYesNoButtonR(clMnTaskInterface *task) { return dynamic_cast<clMnSelNo *>(task); }

/* Not called, but it names clMnCdAllowDraw's constructor: without it the
 * unit's string pool loses three entries. */
inline void clMnTaskManager::SpawnSpark(int id, int layer, float x, float y, unsigned char toRight) {
    Add(new clMnCdAllowDraw(id, layer, x, y, toRight), 0);
}

/*
 * Selector sparkle and right-hand button drawing (0x802052E0..0x80205DCC).
 */

extern "C" {
}

inline float clMnYesNoInterface::ButtonX(float offset) const {
    return scaleX * offset + (x + slideX);
}

inline float clMnYesNoInterface::ButtonY(float offset) const {
    return scaleY * offset + (y + slideY);
}

inline void clMnYesNoInterface::PlaceButton(ResCtrl &c, unsigned int col, float ox, float oy) {
    c.SetColor(col);
    c.SetScaleXY(scaleX, scaleY);
    float px = ButtonX(ox);
    float py = ButtonY(oy);
    c.Show(px, py, 1.0f);
}


inline float clMnYesNoInterface::SpriteX(float offset) const {
    return offset * scaleX + (x + slideX);
}

inline float clMnYesNoInterface::SpriteY(float offset) const {
    return offset * scaleY + (y + slideY);
}

inline void clMnYesNoInterface::PlaceButtonSprite(ResCtrl &c, unsigned int col, float ox, float oy) {
    c.SetColor(col);
    c.SetScaleXY(scaleX, scaleY);
    float py;
    float px;
    px = SpriteX(ox);
    py = SpriteY(oy);
    c.Show(px, py, 1.0f);
}

inline void clMnSelNo::DrawButtonSprites() {
    ResCtrl c;
    int lay = layer;
    unsigned int col = Color();
    float f = fade->Value();
    c.Clear();
    c.resId = RES_SEL3_SHADOW;
    PlaceButtonSprite(c, col, g_yesNoButtonSpriteX[0], g_yesNoButtonSpriteY[0]);
    c.DrawOnce(lay);
    c.Clear();
    c.resId = RES_SEL3_WINDOW;
    c.SetColor(col);
    c.SetScaleXY(scaleX, scaleY);
    float px = ButtonX(g_yesNoButtonSpriteX[1] + f);
    float py = SpriteY(g_yesNoButtonSpriteY[1]);
    c.Show(px, py, 1.0f);
    c.DrawOnce(lay);
}

static inline float TextRow(float row, float origin) { return row + origin; }

/*
 * Left-hand selector button background and update (0x80205DCC..0x8020615C).
 */

inline float clMnYesNoInterface::SlidingX(float offset, float slide) const {
    return scaleX * (offset + slide) + (x + slideX);
}

inline void clMnSelYes::DrawBackground() {
    ResCtrl c;
    int lay = layer;
    unsigned int col = Color();
    float f = -fade->Value();
    c.Clear();
    c.resId = RES_SEL3_SHADOW;
    c.SetColor(col);
    c.SetScaleXY(scaleX, scaleY);
    float px = SpriteX(g_yesNoButtonSpriteX[0]);
    float py = SpriteY(g_yesNoButtonSpriteY[0]);
    c.Show(px, py, 1.0f);
    c.DrawOnce(lay);
    c.Clear();
    c.resId = RES_SEL3_WINDOW;
    c.SetColor(col);
    c.SetScaleXY(scaleX, scaleY);
    float px2 = SlidingX(g_yesNoButtonSpriteX[1], f);
    float py2 = SpriteY(g_yesNoButtonSpriteY[1]);
    c.Show(px2, py2, 1.0f);
    c.DrawOnce(lay);
}

/*
 * clMnYesNoInterface base ctor and the yes/no popup service (0x80207324..0x80207E3C):
 * open/close entry points, option queries and service init/shutdown.
 */

extern "C" {
#include "game/Debug.h"
clMnYesNoWindow *clMnYesNoWindow_Create(int kind, unsigned char defYes, int layer, int id);

}

/* The closing animation: the chosen button pops, the other shrinks away. */
static inline void CloseButton(clMnYesNoInterface *b) {
    if (b && b->state <= 1) {
        if (b->selected) {
            b->appear->Set(1.0f, 0.8f, 5);
            b->offX->Set(0.0f, 0.0f, 0xA);
            b->offY->Set(0.0f, 0.0f, 0xA);
            b->alphaF->Set(0xFF, 0xFF, 0xA);
        } else {
            b->appear->Set(1.0f, 0.0f, 0xA);
        }
        b->state = 2;
    }
}

/* The yes/no popup service. -inline deferred emits the functions in
 * reverse order of definition. */

extern "C" {
clMnTaskManager *g_yesNoTasks;
int g_yesNoLayer;

}

void clMnYesNoManager_Load(int layer) {
    DebugPrintf("clMnYesNoManager::load()\n");
    if (g_yesNoTasks == 0) {
        g_yesNoTasks = new clMnTaskManager;
    }
    g_yesNoLayer = layer;
    PreloadResource(RES_SEL3_WINDOW);
    PreloadResource(RES_SEL_HAVE_IT);
}

void clMnYesNoManager_Free(void) {
    if (g_yesNoTasks) {
        delete g_yesNoTasks;
        g_yesNoTasks = 0;
    }
    g_yesNoLayer = 0;
    ReleaseResource(RES_SEL3_WINDOW);
    ReleaseResource(RES_SEL_HAVE_IT);
    DebugPrintf("clMnYesNoManager::free()\n");
}

/* choice: 0 yes, 1 no. Returns 0 when no window is open. */
int YesNo_SetChoice(int choice) {
    if (g_yesNoTasks == 0) {
        return 0;
    }
    clMnTaskInterface *t = g_yesNoTasks->Find(0);
    if (t) {
        CastYesNoTask(t)->choice = choice;
        return 1;
    }
    return 0;
}

/* Whether the yes button's glowing prompt is shown (see SetButtonPrompt). */
unsigned char YesNo_GetPromptActive(void) {
    if (g_yesNoTasks == 0) {
        return 0;
    }
    clMnTaskInterface *t = g_yesNoTasks->Find(0);
    if (t) {
        return CastYesNoTask(t)->promptActive;
    }
    return 0;
}

static void SetButtonPrompt(clMnSelYes *l, unsigned char v);

/* Turns the "yes" side's highlight of the open yes/no window on or off.
 * Returns 0 when no window is open. */
int YesNo_SetPromptActive(unsigned char v) {
    if (g_yesNoTasks == 0) {
        return 0;
    }
    clMnTaskInterface *t = g_yesNoTasks->Find(0);
    if (t) {
        clMnYesNoWindow *task = CastYesNoTask(t);
        task->promptActive = v;
        clMnSelYes *l = CastYesNoButtonL(task->list->Find(0));
        if (l) {
            if (l->promptActive != v) {
                SetButtonPrompt(l, v);
            }
            l->promptActive = v;
        }
        return 1;
    }
    return 0;
}

int YesNo_Open(int kind, unsigned char defYes) {
    if (g_yesNoTasks == 0) {
        return 0;
    }
    g_yesNoTasks->Add(clMnYesNoWindow_Create(kind, defYes, g_yesNoLayer, 0), 0);
    return 1;
}

/* Plays the closing animation; the window goes 10 frames later. */
int YesNo_Close(void) {
    clMnTaskInterface *t = g_yesNoTasks->Find(0);
    if (t) {
        clMnYesNoWindow *task = CastYesNoTask(t);
        clMnSelYes *l = CastYesNoButtonL(task->list->Find(0));
        clMnSelNo *r = CastYesNoButtonR(task->list->Find(1));
        CloseButton(l);
        CloseButton(r);
        task->list.get()->Kill(0xA);
        return 1;
    }
    return 0;
}

/* Ends the window at once. */
int YesNo_Finish(void) {
    clMnTaskInterface *t = g_yesNoTasks->Find(0);
    if (t) {
        t->finishState = 1;
        return 1;
    }
    return 0;
}

unsigned char YesNo_IsOpen(void) { return g_yesNoTasks->Find(0) != 0; }

void clMnYesNoManager_Update(void) {
    if (g_yesNoTasks) {
        g_yesNoTasks->Update();
    }
}

void clMnYesNoManager_Draw(void) {
    if (g_yesNoTasks) {
        g_yesNoTasks->Draw();
    }
}

/* Shows or hides the two lines under the buttons (and the coin count). */
void YesNo_ShowButtonText(bool show) {
    clMnTaskInterface *t = g_yesNoTasks->Find(0);
    if (t) {
        clMnYesNoWindow *task = CastYesNoTask(t);
        clMnSelYes *l = CastYesNoButtonL(task->list->Find(0));
        clMnSelNo *r = CastYesNoButtonR(task->list->Find(1));
        l->showText = show;
        r->showText = show;
    }
}

clMnYesNoInterface::clMnYesNoInterface(int kind_, bool yes, int layer_, int id)
    : clMnTaskInterface(id), layer(layer_), kind(kind_), state(0), fade(new clFloatCounter), x(0.0f), y(-10.0f),
      slideX(0.0f), slideY(0.0f), scale(1.0f), scaleX(1.0f), scaleY(1.0f), alpha(0xFF), selected(0),
      appear(new clFloatCounter), offX(new clFloatCounter), offY(new clFloatCounter),
      alphaF(new clIntCounter), pulse(new clFloatCounter), zoomX(new clFloatCounter),
      zoomY(new clFloatCounter) {
    PreloadResource(RES_SEL3_SHADOW);
    PreloadResource(RES_SEL3_WINDOW);
    /* The yes button (clMnSelYes) and the no button (clMnSelNo) each have
     * their own label and two lines of text per window kind. */
    if (yes) {
        buttonRes = YesNo_GetYesButtonRes(kind_);
        text0 = YesNo_GetYesText(kind_, 0);
        text1 = YesNo_GetYesText(kind_, 1);
    } else {
        buttonRes = YesNo_GetNoButtonRes(kind_);
        text0 = YesNo_GetNoText(kind_, 0);
        text1 = YesNo_GetNoText(kind_, 1);
    }
    scale = 0.0f;
    scaleX = scale;
    scaleY = scale;
    alpha = 0xFF;
    fade->Set(0.0f, 0.0f, 1);
    appear->Set(0.0f, 1.1f, 0xF);
    offX->Set(0.0f, 0.0f, 1);
    offY->Set(0.0f, 0.0f, 1);
    alphaF->Set(0xFF, 0xFF, 1);
    if (selected) {
        pulse->Set(1.0f, 1.0f, 1);
    } else {
        pulse->Set(0.8f, 0.8f, 1);
    }
    zoomX->Set(1.0f, 1.0f, 1);
    zoomY->Set(1.0f, 1.0f, 1);
}

clMnYesNoInterface::~clMnYesNoInterface() {}

/* Steps the button's counters (appear, pulse, zoom, slide, alpha) into the
 * values its draw functions use. */
void clMnYesNoInterface::Animate() {
    bool sel = selected;
    slideX = offX->Value();
    slideY = offY->Value();
    clFloatCounter *ap = appear.get();
    float p = pulse->Value();
    float a = ap->Value();
    a *= p;
    scale = 0.8f * a;
    scaleX = scale * zoomX->Value();
    scaleY = scale * zoomY->Value();
    alpha = alphaF->Value();
    fade->Step();
    pulse->Step();
    if (pulse->Done()) {
        float v = pulse->Value();
        if (1.06f == v) {
            if (sel) {
                fade->Set(30.0f, 20.0f, 5);
                pulse->Set(1.06f, 1.0f, 5);
            } else {
                fade->Set(30.0f, -1.0f, 5);
                pulse->Set(1.06f, 0.73f, 5);
            }
        } else if (0.73f == v) {
            if (sel) {
                fade->Set(-1.0f, 30.0f, 5);
                pulse->Set(0.73f, 1.06f, 5);
            } else {
                fade->Set(-1.0f, 0.0f, 5);
                pulse->Set(0.73f, 0.8f, 5);
            }
        }
    }
    zoomX->Step();
    zoomY->Step();
    if (sel) {
        if (zoomX->Done()) {
            float v = zoomX->Value();
            if (1.06f == v) {
                zoomX->Set(1.06f, 1.04f, 5);
                zoomY->Set(1.04f, 1.06f, 5);
            } else if (1.04f == v) {
                zoomX->Set(1.04f, 0.96f, 0xF);
                zoomY->Set(1.06f, 0.94f, 0xF);
            } else if (0.96f == v) {
                zoomX->Set(0.96f, 0.94f, 5);
                zoomY->Set(0.94f, 0.96f, 5);
            } else if (0.94f == v) {
                zoomX->Set(0.94f, 1.0f, 0xA);
                zoomY->Set(0.96f, 1.0f, 0xA);
            } else {
                zoomX->Set(1.0f, 1.06f, 0xF);
                zoomY->Set(1.0f, 1.04f, 0xF);
            }
        }
    }
    appear->Step();
    offX->Step();
    offY->Step();
    alphaF->Step();
    if (appear->Done()) {
        float v = appear->Value();
        switch (state) {
        case 0:
            if (1.1f == v) {
                appear->Set(1.1f, 1.0f, 5);
                return;
            }
            appear->Set(1.0f, 1.0f, 1);
            state = 1;
            return;
        case 2:
            if (0.8f == v) {
                appear->Set(0.8f, 0.75f, 5);
                return;
            }
            if (0.75f == v) {
                appear->Set(0.75f, 2.5f, 0xF);
                offX->Set(0.0f, 320.0f - x, 0xF);
                offY->Set(0.0f, 262.0f - y, 0xF);
                alphaF->Set(0xFF, 0, 0xF);
                return;
            }
            state = 3;
            return;
        case 3:
            finishState = 1;
            state = -1;
            break;
        }
    }
}

clMnSelYes::~clMnSelYes() { delete[] texts; }

void clMnSelYes::Finish() { delete this; }

/* The "yes" side: a glow while it is the selected answer, the label (in
 * Japanese "I have it" / "make one" for those two questions instead of a
 * plain yes) and the button picture of this kind. */
void clMnSelYes::DrawLabel() {
    ResCtrl c;
    int lay = layer;
    float f = -fade->Value();
    float oy = 0.0f;
    unsigned int col = Color();
    if (kind == YESNO_MAKE_CARD) {
        oy = 16.0f;
    }
    if (promptActive && state <= 1) {
        c.Clear();
        c.resId = RES_SEL3_GLOW;
        c.SetColor((col & ~0xFF) | fader70->Value());
        float sy = scaleY * fader78->Value();
        float sx = scaleX * fader74->Value();
        c.SetScaleXY(sx, sy);
        float px = scaleX * (kYesLabelOffsetX[0] + f) + (x + slideX);
        float py = scaleY * (kYesLabelOffsetY[0] + oy) + (y + slideY);
        c.Show(px, py, 1.0f);
        c.DrawOnce(lay);
    }
    if (!isEnglishVersion()) {
        int res = RES_SEL3_YES;
        float px;
        float py;
        px = scaleX * (kYesLabelOffsetX[1] + f) + (x + slideX);
        py = scaleY * (kYesLabelOffsetY[1] + oy) + (y + slideY);
        if (kind == YESNO_HAVE_CARD) {
            res = RES_SEL_HAVE_IT;
            px += 14.0f * scaleX;
        } else if (kind == YESNO_MAKE_CARD) {
            res = RES_SEL_MAKE;
            px += 14.0f * scaleX;
        }
        PutAbs(c, res, col, px, py, lay);
    } else {
        float py;
        float px;
        px = scaleX * (kYesLabelOffsetX[1] + f) + (x + slideX);
        py = scaleY * (kYesLabelOffsetY[1] + oy) + (y + slideY);
        PutAbs(c, RES_SEL3_YES, col, px, py, lay);
    }
    c.Clear();
    c.resId = buttonRes;
    c.SetColor(col);
    c.SetScaleXY(scaleX, scaleY);
    float px = ButtonX(kYesLabelOffsetX[2] + f);
    float py = ButtonY(kYesLabelOffsetY[2] + oy);
    c.Show(px, py, 1.0f);
    c.DrawOnce(lay);
}

/* The coins still needed for the paid kinds (buy, renew, rewrite, continue),
 * unless that credit slot is on free play. */
void clMnSelYes::DrawCredits() {
    int lay = layer;
    float oy;
    float f = -fade->Value();
    oy = 0.0f;
    unsigned int col = Color();
    if (kind == YESNO_MAKE_CARD) {
        oy = 8.0f;
    }
    bool show = 0;
    int coinsNeeded = 0;
    if (kind == YESNO_MAKE_CARD) {
        if (CreditMgr_GetPlayState(CREDIT_SLOT_CARD_BUY) == PLAYSTATE_FREE_PLAY) {
            show = 0;
        } else {
            show = 1;
            coinsNeeded = CreditMgr_GetCoinsNeeded(CREDIT_SLOT_CARD_BUY);
        }
    } else if (kind == YESNO_RENEW_CARD_END || kind == YESNO_RENEW_CARD_START) {
        if (CreditMgr_GetPlayState(CREDIT_SLOT_CARD_RENEW) == PLAYSTATE_FREE_PLAY) {
            show = 0;
        } else {
            show = 1;
            coinsNeeded = CreditMgr_GetCoinsNeeded(CREDIT_SLOT_CARD_RENEW);
        }
    } else if (kind == YESNO_REWRITE_CARD_END || kind == YESNO_REWRITE_CARD_START) {
        if (CreditMgr_GetPlayState(CREDIT_SLOT_CARD_REWRITE) == PLAYSTATE_FREE_PLAY) {
            show = 0;
        } else {
            show = 1;
            coinsNeeded = CreditMgr_GetCoinsNeeded(CREDIT_SLOT_CARD_REWRITE);
        }
    } else if (kind == YESNO_CONTINUE || kind == YESNO_CONTINUE_TITLE) {
        if (CreditMgr_GetPlayState(CREDIT_SLOT_NEXT_RACE) == PLAYSTATE_FREE_PLAY) {
            show = 0;
        } else {
            show = 1;
            coinsNeeded = CreditMgr_GetCoinsNeeded(CREDIT_SLOT_NEXT_RACE);
        }
    }
    if (coinsNeeded <= 0) {
        creditReady = 1;
    }
    if (show) {
        if (!creditReady) {
            if (!isEnglishVersion()) {
                if (g_backupData.options.coin == 0) {
                    if (CreditMgr_GetCoinCount(0, -1) == 0) {
                        texts[0].SetTexture("　コインを%d枚", coinsNeeded);
                    } else {
                        texts[0].SetTexture("　コインをあと%d枚", coinsNeeded);
                    }
                } else if (CreditMgr_GetCoinCount(0, -1) == 0) {
                    texts[0].SetTexture("　%d00円", coinsNeeded);
                } else {
                    texts[0].SetTexture("　あと%d00円", coinsNeeded);
                }
                texts[1].SetTexture("　 入れてください");
            } else {
                texts[0].SetTexture("　Please insert");
                texts[1].SetTexture("　 %d coin(s)", coinsNeeded);
            }
        } else {
            texts[0].SetTexture(text0);
            texts[1].SetTexture(text1);
        }
    }
    oy = 82.0f + oy;
    float tx = -107.0f + f;
    for (int i = 0; i < 2; i++) {
        float dy = (float)(i * 0x1C);
        texts[i].color = col;
        texts[i].SetPos(scaleX * tx + (x + slideX), scaleY * (dy + oy) + (y + slideY));
        texts[i].SetScale(scaleX, scaleY);
        TextRenderer_Draw(TextRenderer_GetInstance(), &texts[i], lay);
    }
}

/* Draws the yes button; while its prompt is active the glow pulses in a fixed
 * cycle of sizes and fades. */
void clMnSelYes::Update() {
    DrawBackground();
    DrawLabel();
    if (showText) {
        DrawCredits();
    }
    Animate();
    if (promptActive) {
        fader70->Step();
        fader74->Step();
        fader78->Step();
        if (fader74->Done()) {
            float v = fader74->Value();
            if (2.65f == v) {
                fader74->Set(2.65f, 2.6f, 5);
                fader78->Set(2.6f, 2.65f, 5);
                return;
            }
            if (2.6f == v) {
                fader74->Set(2.6f, 2.4f, 0xF);
                fader78->Set(2.65f, 2.35f, 0xF);
                return;
            }
            if (2.4f == v) {
                fader70->Set(0xFF, 0, 0xF);
                fader74->Set(2.4f, 2.35f, 5);
                fader78->Set(2.35f, 2.4f, 5);
                return;
            }
            if (2.35f == v) {
                fader70->Set(0xFF, 0, 0xF);
                fader74->Set(2.35f, 2.47f, 0xA);
                fader78->Set(2.4f, 2.47f, 0xA);
                return;
            }
            fader70->Set(0, 0xFF, 0x14);
            fader74->Set(2.5f, 2.65f, 0xF);
            fader78->Set(2.5f, 2.6f, 0xF);
        }
    }
}

void clMnSelYes::Draw() {}

clMnSelNo::~clMnSelNo() { delete[] texts; }

void clMnSelNo::Finish() { delete this; }

/* The "no" side as clMnSelYes::DrawLabel (in Japanese "I don't have it" /
 * "don't make one"), plus its two text lines when showText. */
void clMnSelNo::DrawLabel() {
    ResCtrl c;
    int lay = layer;
    float f = fade->Value();
    float oy = 0.0f;
    float tx;
    unsigned int col = Color();
    if (kind == YESNO_MAKE_CARD) {
        oy = 8.0f;
    }
    if (!isEnglishVersion()) {
        int res = RES_SEL3_NO;
        float py;
        float px = scaleX * (kNoLabelOffsetX[0] + f) + (x + slideX);
        py = scaleY * (kNoLabelOffsetY[0] + oy) + (y + slideY);
        if (kind == YESNO_HAVE_CARD) {
            res = RES_SEL_DONT_HAVE_IT;
            px += 22.0f * scaleX;
        } else if (kind == YESNO_MAKE_CARD) {
            res = RES_SEL_DONT_MAKE;
            px += 14.0f * scaleX;
        }
        PutAbs(c, res, col, px, py, lay);
    } else {
        float py;
        float px;
        px = scaleX * (kNoLabelOffsetX[0] + f) + (x + slideX);
        py = scaleY * (kNoLabelOffsetY[0] + oy) + (y + slideY);
        PutAbs(c, RES_SEL3_NO, col, px, py, lay);
    }
    c.Clear();
    c.resId = buttonRes;
    PlaceButton(c, col, kNoLabelOffsetX[1] + f, kNoLabelOffsetY[1] + oy);
    c.DrawOnce(lay);
    if (showText) {
        tx = kNoLabelOffsetX[2] + f;
        oy = kNoLabelOffsetY[2] + oy;
        for (int i = 0; i < 2; i++) {
            texts[i].color = col;
            texts[i].SetPos(scaleX * tx + (x + slideX),
                          scaleY * TextRow((float)(i * 0x1C), oy) + (y + slideY));
            texts[i].SetScale(scaleX, scaleY);
            TextRenderer_Draw(TextRenderer_GetInstance(), &texts[i], lay);
        }
    }
}

void clMnSelNo::Update() {
    DrawButtonSprites();
    DrawLabel();
    Animate();
}

void clMnSelNo::Draw() {}

clMnCdAllowDraw::~clMnCdAllowDraw() {}

void clMnCdAllowDraw::Finish() { delete this; }

/* One arrow moving off to the side; it fades to 0.3 and is gone. */
void clMnCdAllowDraw::Update() {
    ResCtrl c;
    float off = offset->Value();
    float s = scale->Value();
    unsigned int col = (unsigned int)(255.0f * alpha->Value()) | ~0xFF;
    float px;
    if (toRight) {
        px = x + off;
    } else {
        px = x - off;
    }
    c.resId = RES_SEL_ARROW_RIGHT_ORANGE;
    c.Show(px, y, 1.0f);
    c.SetColor(col);
    c.SetScale(s);
    c.flipX = toRight == 0;
    c.flipY = 0;
    c.DrawOnce(layer);
    offset->Step();
    scale->Step();
    alpha->Step();
    if (alpha->Done()) {
        if (1.0f == alpha->Value()) {
            alpha->Set(1.0f, 0.3f, 0xA);
            return;
        }
        finishState = 1;
    }
}

void clMnCdAllowDraw::Draw() {}

clMnCdAllow::~clMnCdAllow() {
    list->KillAll();
    ReleaseResource(RES_SEL_ARROW_RIGHT_ORANGE);
}

void clMnCdAllow::Finish() { delete this; }

/* The arrows beside the yes button: a new one every 15 frames. */
void clMnCdAllow::Update() {
    int t = timer->Value();
    if (t % 15 == 0) {
        int id = (t / 15) * 2;
        clMnTaskManager *l;
        bool f;
        int lay;
        float px;
        float py;
        l = list.get();
        lay = layer;
        f = visible;
        py = y;
        px = x;
        l->SpawnSpark(id, lay, px, py, f);
    }
    list->Update();
    timer->Step();
    if (timer->Done()) {
        timer->frame = 0;
    }
}

void clMnCdAllow::Draw() { list->Draw(); }

/* Puts the two buttons in place and shows the preset choice. */
inline void clMnYesNoWindow::InitButtons(int kind_) {
    {
        clMnYesNoInterface *b = CastYesNoButton(list->Find(0));
        if (b) {
            b->Place(kind_, 216.0f);
            b->SetSelected(choice == 0);
        }
    }
    {
        clMnYesNoInterface *b = CastYesNoButton(list->Find(1));
        if (b) {
            b->Place(kind_, 442.0f);
            b->SetSelected(choice != 0);
        }
    }
}

clMnYesNoWindow::clMnYesNoWindow(int kind_, unsigned char defYes, int layer_, int id)
    : clMnTaskInterface(id), list(new clMnTaskManager), layer(layer_), kind(kind_), choice(defYes ? 0 : 1),
      promptActive(0) {
    {
        clMnTaskManager *l = list.get();
        l->Add(new clMnSelYes(kind_, layer_), 0);
    }
    {
        clMnTaskManager *l = list.get();
        l->Add(new clMnSelNo(kind_, layer_), 0);
    }
    InitButtons(kind_);
    {
        clMnTaskManager *l = list.get();
        l->Add(new clMnCdAllow(layer_), 0x14);
    }
    clMnTaskInterface *c = list->Find(0xA);
    if (c) {
        bool v = choice == 0;
        CastYesNoCursor(c)->visible = v;
    }
}

/* Fades the yes button's "insert card" prompt in or out (YesNo_SetPromptActive).
 * A plain static defined here, between the constructor and the destructor:
 * -inline deferred generates it just before the constructor, which is where
 * the target pools its 2.5 / 2.65 / 2.6 / 0.5; it is inlined and the
 * out-of-line copy is dropped at link. */
static void SetButtonPrompt(clMnSelYes *l, unsigned char v) {
    if (v) {
        l->fader70->Set(0, 0xFF, 0x14);
        l->fader74->Set(2.5f, 2.65f, 0xF);
        l->fader78->Set(2.5f, 2.6f, 0xF);
    } else {
        l->fader70->Set(0, 0, 1);
        l->fader74->Set(0.5f, 0.5f, 1);
        l->fader78->Set(0.5f, 0.5f, 1);
    }
}

clMnYesNoWindow::~clMnYesNoWindow() {}

extern "C" clMnYesNoWindow *clMnYesNoWindow_Create(int kind, unsigned char defYes, int layer, int id) {
    return new clMnYesNoWindow(kind, defYes, layer, id);
}

void clMnYesNoWindow::Finish() { delete this; }

/* Keeps the buttons' selection and the arrows in step with choice; the window
 * finishes once its buttons have gone. */
void clMnYesNoWindow::Update() {
    clMnTaskInterface *t0 = list->Find(0);
    clMnSelYes *l = CastYesNoButtonL(t0);
    clMnTaskInterface *t1 = list->Find(1);
    clMnSelNo *r = CastYesNoButtonR(t1);
    int sel = choice;
    if (l && r) {
        YESNO_SET_SELECTED(l, sel == 0);
        YESNO_SET_SELECTED(r, sel != 0);
    }
    clMnTaskInterface *c = list->Find(0xA);
    if (c) {
        clMnCdAllow *cur = CastYesNoCursor(c);
        cur->visible = sel == 0;
    }
    if (list->Count() <= 0) {
        finishState = 1;
    }
    list->Update();
}

void clMnYesNoWindow::Draw() { list->Draw(); }
