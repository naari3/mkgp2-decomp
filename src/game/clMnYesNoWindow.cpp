#pragma push
/* TextManager's out-of-line constructor (TextManager::TextManager) is not emitted here. */
#define TEXTMANAGER_EXTERN_CTOR
/* Its tables leave Finish/Update/Draw pure (null slots). */
#define CLYTASK_EMIT_VTABLES
#include "game/types/clMnYesNo.h"
/* The window's default position and the two button offset pairs: named
 * objects, the head of the .sdata2 pool (0x806DAAF8..0x806DAB10). */
const YesNoPos lbl_806DAAF8 = { 314.0f, 242.0f };
const float lbl_806DAB00[2] = { 10.0f, 0.0f };
const float lbl_806DAB08[2] = { 10.0f, 0.0f };
extern "C" {
extern const int clMnSelYes_DrawCredits_rodata_803C25A8[42]  = {
    96, 255, 0, 200, 64, 0, 0, 96,
    255, 0, 96, 255, 0, 96, 255, 0,
    96, 255, 0, 96, 255, 0, 96, 255,
    0, 96, 255, 0, 96, 255, 0, 96,
    255, 0, 96, 255, 0, 96, 255, 0,
    96, 255
};
#pragma pop
}
static inline clMnYesNoWindow *CastYesNoTask(clMnTaskInterface *task) {
    return dynamic_cast<clMnYesNoWindow *>(task);
}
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
    -94.0f, 7.0f, 9e+01f
};
}
static inline clMnYesNoInterface *CastYesNoButton(clMnTaskInterface *task) {
    return dynamic_cast<clMnYesNoInterface *>(task);
}
static inline clMnCdAllow *CastYesNoCursor(clMnTaskInterface *task) {
    return dynamic_cast<clMnCdAllow *>(task);
}
static inline clMnSelYes *CastYesNoButtonL(clMnTaskInterface *task) {
    return dynamic_cast<clMnSelYes *>(task);
}
static inline clMnSelNo *CastYesNoButtonR(clMnTaskInterface *task) {
    return dynamic_cast<clMnSelNo *>(task);
}

/* Use the original RTTI records through the CW cast runtime. */
extern "C" {
extern unsigned char FlowTask_RTTI_806D02A0[8];
extern unsigned char YesNoButtonL_RTTI_806D02C0[8];
extern unsigned char YesNoButtonR_RTTI_806D02C8[8];
extern unsigned char YesNoCursor_RTTI_806D02B8[8];
}

/* Use the original RTTI records through the CW cast runtime. */
extern "C" {
extern unsigned char FlowTask_RTTI_806D02A0[8];
extern unsigned char YesNoCursor_RTTI_806D02B8[8];
}

static inline void SpawnSpark(FlowSceneList *l, int id, int layer, float x, float y, unsigned char flag) {
    MnTaskManager_Add(l, new clMnCdAllowDraw(id, layer, x, y, flag), 0);
}

/*
 * Selector sparkle and right-hand button drawing (0x802052E0..0x80205DCC).
 */

extern "C" {
void SpriteHandle_DrawOnce(ResCtrl *ctrl, int layer);
void ResCtrl_Clear(ResCtrl *ctrl);
float Tween_GetValue(clCounterInterface *fader);
void *TextRenderer_GetInstance(void);
void TextRenderer_Draw(void *a, TextManager *tm, int layer);
void TexMgr_SetScale(TextManager *tm, float sx, float sy);
extern const float lbl_806DAB00[2];
extern const float lbl_806DAB08[2];
extern const float kNoLabelOffsetX[3];
extern const float kNoLabelOffsetY[3];
}

/*
 * Selector sparkle and right-hand button drawing (0x802052E0..0x80205DCC).
 */

extern "C" {
extern const float lbl_806DAB00[2];
extern const float lbl_806DAB08[2];
extern const float kNoLabelOffsetX[3];
extern const float kNoLabelOffsetY[3];
}

static inline float ButtonX(const clMnYesNoInterface *button, float offset) {
    return button->scaleX * offset + (button->x + button->slideX);
}

static inline float ButtonY(const clMnYesNoInterface *button, float offset) {
    return button->scaleY * offset + (button->y + button->slideY);
}

static inline void PlaceButton(clMnYesNoInterface *button, ResCtrl &c, unsigned int col, float ox, float oy) {
    c.SetColor(col);
    c.SetScaleXY(button->scaleX, button->scaleY);
    float px = ButtonX(button, ox);
    float py = ButtonY(button, oy);
    c.Show(px, py, 1.0f);
}

#define PUT_BUTTON(c, res, col, ox, oy, lay) \
    ResCtrl_Clear(&c); \
    c.resId = res; \
    PlaceButton(this, c, col, ox, oy); \
    SpriteHandle_DrawOnce(&c, lay)

static inline float SpriteX(const clMnYesNoInterface *button, float offset) {
    return offset * button->scaleX + (button->x + button->slideX);
}

static inline float SpriteY(const clMnYesNoInterface *button, float offset) {
    return offset * button->scaleY + (button->y + button->slideY);
}

static inline void PlaceButtonSprite(clMnYesNoInterface *button, ResCtrl &c, unsigned int col, float ox, float oy) {
    c.SetColor(col);
    c.SetScaleXY(button->scaleX, button->scaleY);
    float py;
    float px;
    px = SpriteX(button, ox);
    py = SpriteY(button, oy);
    c.Show(px, py, 1.0f);
}

static inline void DrawButtonSprites(clMnSelNo *button) {
    ResCtrl c;
    int lay = button->layer;
    unsigned int col = button->Color();
    float f = Tween_GetValue(button->fade.p);
    ResCtrl_Clear(&c);
    c.resId = 0x72F;
    PlaceButtonSprite(button, c, col, lbl_806DAB00[0], lbl_806DAB08[0]);
    SpriteHandle_DrawOnce(&c, lay);
    ResCtrl_Clear(&c);
    c.resId = 0x72E;
    c.SetColor(col);
    c.SetScaleXY(button->scaleX, button->scaleY);
    float px = ButtonX(button, lbl_806DAB00[1] + f);
    float py = SpriteY(button, lbl_806DAB08[1]);
    c.Show(px, py, 1.0f);
    SpriteHandle_DrawOnce(&c, lay);
}

static inline float TextRow(float row, float origin) {
    return row + origin;
}

/*
 * Selector sparkle and right-hand button drawing (0x802052E0..0x80205DCC).
 */

/*
 * Left-hand selector button background and update (0x80205DCC..0x8020615C).
 */

#include "game/types/BackupData.h"
extern "C" {
int CreditMgr_GetPlayState(int slot);
int CreditMgr_GetCreditCount(int slot);
extern BackupData g_backupData;
extern const int clMnSelYes_DrawCredits_rodata_803C25A8[42];
extern const float lbl_806DAB00[2];
extern const float lbl_806DAB08[2];
extern const float kYesLabelOffsetX[3];
extern const float kYesLabelOffsetY[3];
}

static inline float LocalX(const clMnYesNoInterface *button, float offset) {
    return offset * button->scaleX + (button->x + button->slideX);
}

static inline float LocalY(const clMnYesNoInterface *button, float offset) {
    return offset * button->scaleY + (button->y + button->slideY);
}

static inline float SlidingX(const clMnYesNoInterface *button, float offset, float slide) {
    return button->scaleX * (offset + slide) + (button->x + button->slideX);
}

static inline void DrawBackground(clMnSelYes *button) {
    ResCtrl c;
    int lay = button->layer;
    unsigned int col = button->Color();
    float f = -Tween_GetValue(button->fade.p);
    ResCtrl_Clear(&c);
    c.resId = 0x72F;
    c.SetColor(col);
    c.SetScaleXY(button->scaleX, button->scaleY);
    float px = LocalX(button, lbl_806DAB00[0]);
    float py = LocalY(button, lbl_806DAB08[0]);
    c.Show(px, py, 1.0f);
    SpriteHandle_DrawOnce(&c, lay);
    ResCtrl_Clear(&c);
    c.resId = 0x72E;
    c.SetColor(col);
    c.SetScaleXY(button->scaleX, button->scaleY);
    float px2 = SlidingX(button, lbl_806DAB00[1], f);
    float py2 = LocalY(button, lbl_806DAB08[1]);
    c.Show(px2, py2, 1.0f);
    SpriteHandle_DrawOnce(&c, lay);
}

/*
 * Left-hand selector credit display (0x8020615C..0x802064D8).
 */

extern "C" {
extern const int clMnSelYes_DrawCredits_rodata_803C25A8[42];
extern const float lbl_806DAB00[2];
extern const float lbl_806DAB08[2];
extern const float kYesLabelOffsetX[3];
extern const float kYesLabelOffsetY[3];
}

/*
 * Left-hand selector button and the shared button animation
 * (0x80205DCC..0x80207324).
 */

/*
 * Left-hand selector button and the shared button animation
 * (0x80205DCC..0x80207324).
 */

/*
 * Left-hand selector button and the shared button animation
 * (0x80205DCC..0x80207324).
 */

/* Reuse the original RTTI records through the CW cast runtime. */
extern "C" {
extern unsigned char FlowTask_RTTI_806D02A0[8];
extern unsigned char YesNoButtonL_RTTI_806D02C0[8];
extern unsigned char YesNoButtonR_RTTI_806D02C8[8];
}

/*
 * clMnYesNoInterface base ctor and the yes/no popup service (0x80207324..0x80207E3C):
 * open/close entry points, option queries and service init/shutdown.
 */

extern "C" {
void DebugPrintf(const char *fmt, ...);
int YesNo_GetButtonRes(int msg);
int YesNo_GetButtonResAlt(int msg);
const char *YesNo_GetText(int msg, int line);
const char *YesNo_GetTextAlt(int msg, int line);
clMnYesNoWindow *clMnYesNoWindow_Create(int kind, unsigned char defYes, int layer, int id);

}

static inline void CloseButton(clMnYesNoInterface *b) {
    if (b && b->state <= 1) {
        if (b->selected) {
            Tween_Set(b->appear.p, 5, 1.0f, 0.8f);
            Tween_Set(b->offX.p, 0xA, 0.0f, 0.0f);
            Tween_Set(b->offY.p, 0xA, 0.0f, 0.0f);
            TweenI_Set(b->alphaF.p, 0xFF, 0xFF, 0xA);
        } else {
            Tween_Set(b->appear.p, 0xA, 1.0f, 0.0f);
        }
        b->state = 2;
    }
}

/* ---- the yes/no popup service (formerly clMnYesNoManager.cpp) ---- */
/* -inline deferred emits the functions in reverse order of definition. */
/*
 * clMnYesNoInterface base ctor and the yes/no popup service (0x80207324..0x80207E3C):
 * open/close entry points, option queries and service init/shutdown.
 */

extern "C" {
void DebugPrintf(const char *fmt, ...);
clMnYesNoWindow *clMnYesNoWindow_Create(int kind, unsigned char defYes, int layer, int id);
FlowSceneList *g_yesNoTasks;
int g_yesNoLayer;

void YesNo_ShowButtonText(bool show);
void clMnYesNoManager_Draw(void);
void clMnYesNoManager_Update(void);
int YesNo_IsOpen(void);
int YesNo_Finish(void);
int YesNo_Close(void);
int YesNo_Open(int kind, unsigned char defYes);
int YesNo_SetPromptActive(unsigned char v);
unsigned char YesNo_GetPromptActive(void);
int YesNo_SetChoice(int choice);
void clMnYesNoManager_Free(void);
void clMnYesNoManager_Load(int layer);
}

void clMnYesNoManager_Load(int layer) {
    DebugPrintf("clMnYesNoManager::load()\n");
    if (g_yesNoTasks == 0) {
        g_yesNoTasks = new clMnTaskManager;
    }
    g_yesNoLayer = layer;
    PreloadResource(0x72E);
    PreloadResource(0x74C);
}

void clMnYesNoManager_Free(void) {
    if (g_yesNoTasks) {
        delete g_yesNoTasks;
        g_yesNoTasks = 0;
    }
    g_yesNoLayer = 0;
    ReleaseResource(0x72E);
    ReleaseResource(0x74C);
    DebugPrintf("clMnYesNoManager::free()\n");
}

int YesNo_SetChoice(int choice) {
    if (g_yesNoTasks == 0) {
        return 0;
    }
    clMnTaskInterface *t = MnTaskManager_Find(g_yesNoTasks, 0);
    if (t) {
        CastYesNoTask(t)->choice = choice;
        return 1;
    }
    return 0;
}

unsigned char YesNo_GetPromptActive(void) {
    if (g_yesNoTasks == 0) {
        return 0;
    }
    clMnTaskInterface *t = MnTaskManager_Find(g_yesNoTasks, 0);
    if (t) {
        return CastYesNoTask(t)->promptActive;
    }
    return 0;
}

static void SetButtonPrompt(clMnSelYes *l, unsigned char v);

int YesNo_SetPromptActive(unsigned char v) {
    if (g_yesNoTasks == 0) {
        return 0;
    }
    clMnTaskInterface *t = MnTaskManager_Find(g_yesNoTasks, 0);
    if (t) {
        clMnYesNoWindow *task = CastYesNoTask(t);
        task->promptActive = v;
        clMnSelYes *l = CastYesNoButtonL(MnTaskManager_Find(task->list.p, 0));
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
    MnTaskManager_Add(g_yesNoTasks, clMnYesNoWindow_Create(kind, defYes, g_yesNoLayer, 0), 0);
    return 1;
}

int YesNo_Close(void) {
    clMnTaskInterface *t = MnTaskManager_Find(g_yesNoTasks, 0);
    if (t) {
        clMnYesNoWindow *task = CastYesNoTask(t);
        clMnSelYes *l = CastYesNoButtonL(MnTaskManager_Find(task->list.p, 0));
        clMnSelNo *r = CastYesNoButtonR(MnTaskManager_Find(task->list.p, 1));
        CloseButton(l);
        CloseButton(r);
        ((clMnTaskManager *)task->list.p)->Kill(0xA);
        return 1;
    }
    return 0;
}

int YesNo_Finish(void) {
    clMnTaskInterface *t = MnTaskManager_Find(g_yesNoTasks, 0);
    if (t) {
        t->finishState = 1;
        return 1;
    }
    return 0;
}

int YesNo_IsOpen(void) {
    return MnTaskManager_Find(g_yesNoTasks, 0) != 0;
}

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

void YesNo_ShowButtonText(bool show) {
    clMnTaskInterface *t = MnTaskManager_Find(g_yesNoTasks, 0);
    if (t) {
        clMnYesNoWindow *task = CastYesNoTask(t);
        clMnSelYes *l = CastYesNoButtonL(MnTaskManager_Find(task->list.p, 0));
        clMnSelNo *r = CastYesNoButtonR(MnTaskManager_Find(task->list.p, 1));
        l->showText = show;
        r->showText = show;
    }
}

clMnYesNoInterface::clMnYesNoInterface(int kind_, bool flag, int layer_, int id)
    : clMnTaskInterface(id), layer(layer_), kind(kind_), state(0), fade(new clFloatCounter(0.0f)), x(0.0f),
      y((-10.0f)), slideX(0.0f), slideY(0.0f), scale(1.0f), scaleX(1.0f),
      scaleY(1.0f), alpha(0xFF), selected(0), appear(new clFloatCounter(0.0f)),
      offX(new clFloatCounter(0.0f)), offY(new clFloatCounter(0.0f)), alphaF(new clIntCounter),
      pulse(new clFloatCounter(0.0f)), zoomX(new clFloatCounter(0.0f)), zoomY(new clFloatCounter(0.0f)) {
    PreloadResource(0x72F);
    PreloadResource(0x72E);
    if (flag) {
        buttonRes = YesNo_GetButtonRes(kind_);
        text0 = YesNo_GetText(kind_, 0);
        text1 = YesNo_GetText(kind_, 1);
    } else {
        buttonRes = YesNo_GetButtonResAlt(kind_);
        text0 = YesNo_GetTextAlt(kind_, 0);
        text1 = YesNo_GetTextAlt(kind_, 1);
    }
    scale = 0.0f;
    scaleX = scale;
    scaleY = scale;
    alpha = 0xFF;
    Tween_Set(fade.p, 1, 0.0f, 0.0f);
    Tween_Set(appear.p, 0xF, 0.0f, 1.1f);
    Tween_Set(offX.p, 1, 0.0f, 0.0f);
    Tween_Set(offY.p, 1, 0.0f, 0.0f);
    TweenI_Set(alphaF.p, 0xFF, 0xFF, 1);
    if (selected) {
        Tween_Set(pulse.p, 1, 1.0f, 1.0f);
    } else {
        Tween_Set(pulse.p, 1, 0.8f, 0.8f);
    }
    Tween_Set(zoomX.p, 1, 1.0f, 1.0f);
    Tween_Set(zoomY.p, 1, 1.0f, 1.0f);
}

clMnYesNoInterface::~clMnYesNoInterface() {}

void clMnYesNoInterface::Animate() {
    bool sel = selected;
    slideX = Tween_GetValue(offX.p);
    slideY = Tween_GetValue(offY.p);
    clFloatCounter *ap = appear.p;
    float p = Tween_GetValue(pulse.p);
    float a = Tween_GetValue(ap);
    a *= p;
    scale = 0.8f * a;
    scaleX = scale * Tween_GetValue(zoomX.p);
    scaleY = scale * Tween_GetValue(zoomY.p);
    alpha = TweenI_GetValue(alphaF.p);
    fade.p->Step();
    pulse.p->Step();
    if (pulse.p->Done()) {
        float v = Tween_GetValue(pulse.p);
        if (1.06f == v) {
            if (sel) {
                Tween_Set(fade.p, 5, 30.0f, 20.0f);
                Tween_Set(pulse.p, 5, 1.06f, 1.0f);
            } else {
                Tween_Set(fade.p, 5, 30.0f, (-1.0f));
                Tween_Set(pulse.p, 5, 1.06f, 0.73f);
            }
        } else if (0.73f == v) {
            if (sel) {
                Tween_Set(fade.p, 5, (-1.0f), 30.0f);
                Tween_Set(pulse.p, 5, 0.73f, 1.06f);
            } else {
                Tween_Set(fade.p, 5, (-1.0f), 0.0f);
                Tween_Set(pulse.p, 5, 0.73f, 0.8f);
            }
        }
    }
    zoomX.p->Step();
    zoomY.p->Step();
    if (sel) {
        if (zoomX.p->Done()) {
            float v = Tween_GetValue(zoomX.p);
            if (1.06f == v) {
                Tween_Set(zoomX.p, 5, 1.06f, 1.04f);
                Tween_Set(zoomY.p, 5, 1.04f, 1.06f);
            } else if (1.04f == v) {
                Tween_Set(zoomX.p, 0xF, 1.04f, 0.96f);
                Tween_Set(zoomY.p, 0xF, 1.06f, 0.94f);
            } else if (0.96f == v) {
                Tween_Set(zoomX.p, 5, 0.96f, 0.94f);
                Tween_Set(zoomY.p, 5, 0.94f, 0.96f);
            } else if (0.94f == v) {
                Tween_Set(zoomX.p, 0xA, 0.94f, 1.0f);
                Tween_Set(zoomY.p, 0xA, 0.96f, 1.0f);
            } else {
                Tween_Set(zoomX.p, 0xF, 1.0f, 1.06f);
                Tween_Set(zoomY.p, 0xF, 1.0f, 1.04f);
            }
        }
    }
    appear.p->Step();
    offX.p->Step();
    offY.p->Step();
    alphaF.p->Step();
    if (appear.p->Done()) {
        float v = Tween_GetValue(appear.p);
        switch (state) {
        case 0:
            if (1.1f == v) {
                Tween_Set(appear.p, 5, 1.1f, 1.0f);
                return;
            }
            Tween_Set(appear.p, 1, 1.0f, 1.0f);
            state = 1;
            return;
        case 2:
            if (0.8f == v) {
                Tween_Set(appear.p, 5, 0.8f, 0.75f);
                return;
            }
            if (0.75f == v) {
                Tween_Set(appear.p, 0xF, 0.75f, 2.5f);
                Tween_Set(offX.p, 0xF, 0.0f, 320.0f - x);
                Tween_Set(offY.p, 0xF, 0.0f, 262.0f - y);
                TweenI_Set(alphaF.p, 0xFF, 0, 0xF);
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

clMnSelYes::~clMnSelYes() {
    delete[] texts;
}

void clMnSelYes::Finish() {
    delete this;
}

void clMnSelYes::DrawLabel() {
    ResCtrl c;
    int lay = layer;
    float f = -Tween_GetValue(fade.p);
    float oy = 0.0f;
    unsigned int col = Color();
    if (kind == 1) {
        oy = 16.0f;
    }
    if (promptActive && state <= 1) {
        ResCtrl_Clear(&c);
        c.resId = 0x730;
        c.SetColor((col & ~0xFF) | TweenI_GetValue(fader70.p));
        float sy = scaleY * Tween_GetValue(fader78.p);
        float sx = scaleX * Tween_GetValue(fader74.p);
        c.SetScaleXY(sx, sy);
        float px = scaleX * (kYesLabelOffsetX[0] + f) + (x + slideX);
        float py = scaleY * (kYesLabelOffsetY[0] + oy) + (y + slideY);
        c.Show(px, py, 1.0f);
        SpriteHandle_DrawOnce(&c, lay);
    }
    if (!isJapanese()) {
        int res = 0x729;
        float px;
        float py;
        px = scaleX * (kYesLabelOffsetX[1] + f) + (x + slideX);
        py = scaleY * (kYesLabelOffsetY[1] + oy) + (y + slideY);
        if (kind == 0) {
            res = 0x74C;
            px += 14.0f * scaleX;
        } else if (kind == 1) {
            res = 0x74E;
            px += 14.0f * scaleX;
        }
        PutAbs(c, res, col, px, py, lay);
    } else {
        float py;
        float px;
        px = scaleX * (kYesLabelOffsetX[1] + f) + (x + slideX);
        py = scaleY * (kYesLabelOffsetY[1] + oy) + (y + slideY);
        PutAbs(c, 0x729, col, px, py, lay);
    }
    ResCtrl_Clear(&c);
    c.resId = buttonRes;
    c.SetColor(col);
    c.SetScaleXY(scaleX, scaleY);
    float px = ButtonX(this, kYesLabelOffsetX[2] + f);
    float py = ButtonY(this, kYesLabelOffsetY[2] + oy);
    c.Show(px, py, 1.0f);
    SpriteHandle_DrawOnce(&c, lay);
}

void clMnSelYes::DrawCredits() {
    const char *pool = (const char *)clMnSelYes_DrawCredits_rodata_803C25A8;
    int lay = layer;
    float oy;
    float f = -Tween_GetValue(fade.p);
    oy = 0.0f;
    unsigned int col = Color();
    if (kind == 1) {
        oy = 8.0f;
    }
    bool show = 0;
    int credits = 0;
    if (kind == 1) {
        if (CreditMgr_GetPlayState(2) == 3) {
            show = 0;
        } else {
            show = 1;
            credits = CreditMgr_GetCreditCount(2);
        }
    } else if (kind == 2 || kind == 10) {
        if (CreditMgr_GetPlayState(3) == 3) {
            show = 0;
        } else {
            show = 1;
            credits = CreditMgr_GetCreditCount(3);
        }
    } else if (kind == 11 || kind == 12) {
        if (CreditMgr_GetPlayState(4) == 3) {
            show = 0;
        } else {
            show = 1;
            credits = CreditMgr_GetCreditCount(4);
        }
    } else if (kind == 3 || kind == 4) {
        if (CreditMgr_GetPlayState(1) == 3) {
            show = 0;
        } else {
            show = 1;
            credits = CreditMgr_GetCreditCount(1);
        }
    }
    if (credits <= 0) {
        noCredits = 1;
    }
    if (show) {
        if (!noCredits) {
            if (!isJapanese()) {
                if (g_backupData.coin == 0) {
                    if (CreditMgr_GetCoinCount(0, -1) == 0) {
                        TexMgr_SetTexture(&texts[0], pool + 0x148, credits);
                    } else {
                        TexMgr_SetTexture(&texts[0], pool + 0x158, credits);
                    }
                } else if (CreditMgr_GetCoinCount(0, -1) == 0) {
                    TexMgr_SetTexture(&texts[0], pool + 0x16C, credits);
                } else {
                    TexMgr_SetTexture(&texts[0], pool + 0x178, credits);
                }
                TexMgr_SetTexture(&texts[1], pool + 0x188);
            } else {
                TexMgr_SetTexture(&texts[0], pool + 0x19C);
                TexMgr_SetTexture(&texts[1], pool + 0x1AC, credits);
            }
        } else {
            TexMgr_SetTexture(&texts[0], text0);
            TexMgr_SetTexture(&texts[1], text1);
        }
    }
    oy = 82.0f + oy;
    float tx = (-107.0f) + f;
    for (int i = 0; i < 2; i++) {
        float dy = (float)(i * 0x1C);
        texts[i].color = col;
        TexMgr_SetPos(&texts[i], scaleX * tx + (x + slideX), scaleY * (dy + oy) + (y + slideY));
        TexMgr_SetScale(&texts[i], scaleX, scaleY);
        TextRenderer_Draw(TextRenderer_GetInstance(), &texts[i], lay);
    }
}

void clMnSelYes::Update() {
    DrawBackground(this);
    DrawLabel();
    if (showText) {
        DrawCredits();
    }
    Animate();
    if (promptActive) {
        fader70.p->Step();
        fader74.p->Step();
        fader78.p->Step();
        if (fader74.p->Done()) {
            float v = Tween_GetValue(fader74.p);
            if (2.65f == v) {
                Tween_Set(fader74.p, 5, 2.65f, 2.6f);
                Tween_Set(fader78.p, 5, 2.6f, 2.65f);
                return;
            }
            if (2.6f == v) {
                Tween_Set(fader74.p, 0xF, 2.6f, 2.4f);
                Tween_Set(fader78.p, 0xF, 2.65f, 2.35f);
                return;
            }
            if (2.4f == v) {
                TweenI_Set(fader70.p, 0xFF, 0, 0xF);
                Tween_Set(fader74.p, 5, 2.4f, 2.35f);
                Tween_Set(fader78.p, 5, 2.35f, 2.4f);
                return;
            }
            if (2.35f == v) {
                TweenI_Set(fader70.p, 0xFF, 0, 0xF);
                Tween_Set(fader74.p, 0xA, 2.35f, 2.47f);
                Tween_Set(fader78.p, 0xA, 2.4f, 2.47f);
                return;
            }
            TweenI_Set(fader70.p, 0, 0xFF, 0x14);
            Tween_Set(fader74.p, 0xF, 2.5f, 2.65f);
            Tween_Set(fader78.p, 0xF, 2.5f, 2.6f);
        }
    }
}

void clMnSelYes::Draw() {}

clMnSelNo::~clMnSelNo() {
    delete[] texts;
}

void clMnSelNo::Finish() {
    delete this;
}

void clMnSelNo::DrawLabel() {
    ResCtrl c;
    int lay = layer;
    float f = Tween_GetValue(fade.p);
    float oy = 0.0f;
    float tx;
    unsigned int col = Color();
    if (kind == 1) {
        oy = 8.0f;
    }
    if (!isJapanese()) {
        int res = 0x72A;
        float py;
        float px = scaleX * (kNoLabelOffsetX[0] + f) + (x + slideX);
        py = scaleY * (kNoLabelOffsetY[0] + oy) + (y + slideY);
        if (kind == 0) {
            res = 0x74D;
            px += 22.0f * scaleX;
        } else if (kind == 1) {
            res = 0x74F;
            px += 14.0f * scaleX;
        }
        PutAbs(c, res, col, px, py, lay);
    } else {
        float py;
        float px;
        px = scaleX * (kNoLabelOffsetX[0] + f) + (x + slideX);
        py = scaleY * (kNoLabelOffsetY[0] + oy) + (y + slideY);
        PutAbs(c, 0x72A, col, px, py, lay);
    }
    PUT_BUTTON(c, buttonRes, col, kNoLabelOffsetX[1] + f, kNoLabelOffsetY[1] + oy, lay);
    if (showText) {
        tx = kNoLabelOffsetX[2] + f;
        oy = kNoLabelOffsetY[2] + oy;
        for (int i = 0; i < 2; i++) {
            texts[i].color = col;
            TexMgr_SetPos(&texts[i], scaleX * tx + (x + slideX), scaleY * TextRow((float)(i * 0x1C), oy) + (y + slideY));
            TexMgr_SetScale(&texts[i], scaleX, scaleY);
            TextRenderer_Draw(TextRenderer_GetInstance(), &texts[i], lay);
        }
    }
}

void clMnSelNo::Update() {
    DrawButtonSprites(this);
    DrawLabel();
    Animate();
}

void clMnSelNo::Draw() {}

clMnCdAllowDraw::~clMnCdAllowDraw() {}

void clMnCdAllowDraw::Finish() {
    delete this;
}

void clMnCdAllowDraw::Update() {
    ResCtrl c;
    float off = Tween_GetValue(offset.p);
    float s = Tween_GetValue(scale.p);
    unsigned int col = (unsigned int)(255.0f * Tween_GetValue(alpha.p)) | ~0xFF;
    float px;
    if (flag) {
        px = x + off;
    } else {
        px = x - off;
    }
    c.resId = 0x8A3;
    c.Show(px, y, 1.0f);
    c.SetColor(col);
    c.SetScale(s);
    c.flipX = flag == 0;
    c.flipY = 0;
    SpriteHandle_DrawOnce(&c, layer);
    offset.p->Step();
    scale.p->Step();
    alpha.p->Step();
    if (alpha.p->Done()) {
        if (1.0f == Tween_GetValue(alpha.p)) {
            Tween_Set(alpha.p, 0xA, 1.0f, 0.3f);
            return;
        }
        finishState = 1;
    }
}

void clMnCdAllowDraw::Draw() {}

clMnCdAllow::~clMnCdAllow() {
    MnTaskManager_KillAll(list.p);
    ReleaseResource(0x8A3);
}

void clMnCdAllow::Finish() {
    delete this;
}

void clMnCdAllow::Update() {
    int t = TweenI_GetValue(timer.p);
    if (t % 15 == 0) {
        int id = (t / 15) * 2;
        FlowSceneList *l;
        bool f;
        int lay;
        float px;
        float py;
        l = list.p;
        lay = layer;
        f = visible;
        py = y;
        px = x;
        MnTaskManager_Add(l, new clMnCdAllowDraw(id, lay, px, py, f), 0);
    }
    list.p->Update();
    timer.p->Step();
    if (timer.p->Done()) {
        timer.p->frame = 0;
    }
}

void clMnCdAllow::Draw() {
    list.p->Draw();
}

clMnYesNoWindow::clMnYesNoWindow(int kind_, unsigned char defYes, int layer_, int id)
    : clMnTaskInterface(id), list(new clMnTaskManager), layer(layer_), kind(kind_), choice(defYes ? 0 : 1), promptActive(0) {
    {
        FlowSceneList *l = list.p;
        MnTaskManager_Add(l, new clMnSelYes(kind_, layer_), 0);
    }
    {
        FlowSceneList *l = list.p;
        MnTaskManager_Add(l, new clMnSelNo(kind_, layer_), 0);
    }
    {
        clMnYesNoInterface *b = CastYesNoButton(MnTaskManager_Find(list.p, 0));
        if (b) {
            if (kind_ == 0xD) {
                b->x = 216.0f;
                b->y = 242.0f;
            } else {
                b->x = 216.0f;
                b->y = 262.0f;
            }
            b->SetSelected(choice == 0);
        }
    }
    {
        clMnYesNoInterface *b = CastYesNoButton(MnTaskManager_Find(list.p, 1));
        if (b) {
            if (kind_ == 0xD) {
                b->x = 442.0f;
                b->y = 242.0f;
            } else {
                b->x = 442.0f;
                b->y = 262.0f;
            }
            b->SetSelected(choice != 0);
        }
    }
    {
        FlowSceneList *l = list.p;
        MnTaskManager_Add(l, new clMnCdAllow(layer_), 0x14);
    }
    clMnTaskInterface *c = MnTaskManager_Find(list.p, 0xA);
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
        TweenI_Set(l->fader70.p, 0, 0xFF, 0x14);
        Tween_Set(l->fader74.p, 0xF, 2.5f, 2.65f);
        Tween_Set(l->fader78.p, 0xF, 2.5f, 2.6f);
    } else {
        TweenI_Set(l->fader70.p, 0, 0, 1);
        Tween_Set(l->fader74.p, 1, 0.5f, 0.5f);
        Tween_Set(l->fader78.p, 1, 0.5f, 0.5f);
    }
}

clMnYesNoWindow::~clMnYesNoWindow() {}

/* fakematch (pragma): YesNo_Open calls this, the deferred inliner would inline it.
 * natural: no pragma; the joined unit then inlines the call (YesNo_Open 0x94 bytes). */
#pragma push
#pragma auto_inline off
extern "C" clMnYesNoWindow *clMnYesNoWindow_Create(int kind, unsigned char defYes, int layer, int id) {
    return new clMnYesNoWindow(kind, defYes, layer, id);
}
#pragma pop

void clMnYesNoWindow::Finish() {
    delete this;
}

void clMnYesNoWindow::Update() {
    clMnTaskInterface *t0 = MnTaskManager_Find(list.p, 0);
    clMnSelYes *l = CastYesNoButtonL(t0);
    clMnTaskInterface *t1 = MnTaskManager_Find(list.p, 1);
    clMnSelNo *r = CastYesNoButtonR(t1);
    int sel = choice;
    if (l && r) {
        YESNO_SET_SELECTED(l, sel == 0);
        YESNO_SET_SELECTED(r, sel != 0);
    }
    clMnTaskInterface *c = MnTaskManager_Find(list.p, 0xA);
    if (c) {
        clMnCdAllow *cur = CastYesNoCursor(c);
        cur->visible = sel == 0;
    }
    if (list.p->entries.count <= 0) {
        finishState = 1;
    }
    list.p->Update();
}

void clMnYesNoWindow::Draw() {
    list.p->Draw();
}

/* Uncalled pool-order member, as clLineManager::PrintLines (layout fakematch).
 * These are the original selector formats and inline helper RTTI names. */
void clMnYesNoWindow::PrintPoolStrings() {
    DebugPrintf("　コインを%d枚");
    DebugPrintf("　コインをあと%d枚");
    DebugPrintf("　%d00円");
    DebugPrintf("　あと%d00円");
    DebugPrintf("　 入れてください");
    DebugPrintf("　Please insert");
    DebugPrintf("　 %d coin(s)");
    DebugPrintf("clMnYesNoManager::free()\n");
    DebugPrintf("clMnYesNoManager::load()\n");
    DebugPrintf("clFloatCounter");
    DebugPrintf("clCounterInterface");
    DebugPrintf("clIntCounter");
    DebugPrintf("clYTaskManager<clMnTaskInterface>");
}
