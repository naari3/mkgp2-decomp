#include "game/types/c_region.h"
C_REGION_BEGIN
/* clCSPartsMsgWindow: real six-slot sprite-parts descendant with the
 * additional message callback. Compiler-emitted RTTI/vtable and original
 * text-buffer initializer belong to this unit. Deferred definitions are
 * in reverse address order. */
C_REGION_END
#pragma cplusplus on

typedef struct { char c[256]; } TextBuf;
#ifdef __MWERKS__
typedef struct {
    char gpr;
    char fpr;
    char reserved[2];
    char *input_arg_area;
    char *reg_save_area;
} __va_list[1];
typedef __va_list va_list;
extern "C" void *__va_arg(va_list v_list, int type);
#define va_start(ap, fmt) ((void)fmt, __builtin_va_info(&ap))
#else
#include <stdarg.h>
#endif

extern "C" {
extern char __vt__17clCSPartsInerface[];
extern char __vt__18clCSPartsMsgWindow[];
extern const TextBuf PushPrompt_rodata_803607A8 = { {0} };
extern void Draw2D_SpriteScaledRGBA(void *obj, float x, float y, float sx, float sy, float r, float g, float b, float a, int id, int flag);
extern void Draw2D_SpriteScaledAlpha(void *obj, float x, float y, float sx, float sy, float a, int id, int flag);
extern void Draw2D_TextF1ScaledRGBA(void *obj, const char *text, float x, float y, float sx, float sy, float r, float g, float b, float a, ...);
extern int vsprintf(char *buf, const char *fmt, va_list args);
extern void ReleaseResource(int id);
extern void SetRumbleMode(unsigned int ch, unsigned int mode, int duration);
}

#include "game/types/InputPlayer.h"

extern "C" {
extern void *GetInputManager(void);
extern InputPlayer *InputMgr_GetPlayer(void *, int);
}

struct clCSPartsMsgWindow;

#include "game/types/clCSPartsMsgWindow.h"

#define LERP(a, b, t) ((a) + ((b) - (a)) * (t))

clCSPartsMsgWindow::clCSPartsMsgWindow() {
    state = 0;
    t = 0.0f;
    prompts = new MnPromptPair(0);
    px = 320.0f;
    py = 262.0f;
    sx = 0.0f;
    sy = 0.0f;
    px2 = 320.0f;
    py2 = 262.0f;
    sx2 = 0.0f;
    sy2 = 0.0f;
    fade = 0.0f;
}

clCSPartsMsgWindow::~clCSPartsMsgWindow() {
    ReleaseResource(0x57F);
    MnPromptPair_dtor(prompts, 1);
}

void clCSPartsMsgWindow::Put(int id, int flag, float x, float y, float w, float h, float r, float g, float b, float a) {
    Draw2D_SpriteScaledRGBA((void *)obj, x * sx + px, y * sy + py, w * sy, h * sy, r, g, b, a * fade, id, flag);
}

void clCSPartsMsgWindow::Print(float x, float y, float w, float h, float r, float g, float b, float a, const char *fmt, ...) {
    va_list args;
    TextBuf buf = PushPrompt_rodata_803607A8;
    va_start(args, fmt);
    vsprintf(buf.c, fmt, args);
    Draw2D_TextF1ScaledRGBA((void *)obj, buf.c, x * sx + px, y * sy + py, w * sy, h * sy, r, g, b, a * fade);
}

void clCSPartsMsgWindow::Update()
{
    clCSPartsMsgWindow *self = this;
    float k;

    if (self->state == 3) {
        return;
    }
    self->t += 1.0f;
    switch (self->state) {
    case 0:
        if (self->t < 10.0f) {
            k = 0.1f * self->t;
            self->px2 = 20.0f * k;
            self->py2 = 20.0f * k;
            self->px = 0.0f;
            self->py = 0.0f;
            self->sx2 = LERP(1.1f, 2.0f, k);
            self->sy2 = LERP(0.35f, 0.63f, k);
            self->sx = LERP(0.4f, 1.1f, k);
            self->sy = LERP(0.4f, 1.1f, k);
        } else {
            k = 0.2f * (self->t - 10.0f);
            self->px2 = 20.0f - 20.0f * k;
            self->py2 = 20.0f - 20.0f * k;
            self->px = 0.0f;
            self->py = 0.0f;
            self->sx2 = LERP(2.0f, 1.8f, k);
            self->sy2 = LERP(0.63f, 0.57f, k);
            self->sx = LERP(1.1f, 1.0f, k);
            self->sy = LERP(1.1f, 1.0f, k);
        }
        self->fade = 1.0f;
        if (self->t >= 15.0f) {
            self->state = 1;
            self->t = 0.0f;
            MnPromptPair_ShowPedalAlt(self->prompts);
        }
        break;
    case 1:
        self->px = 0.0f;
        self->py = 0.0f;
        self->px2 = 0.0f;
        self->py2 = 0.0f;
        self->sx2 = 1.8f;
        self->sy2 = 0.57f;
        self->sx = 1.0f;
        self->sy = 1.0f;
        self->fade = 1.0f;
        if (self->t >= 180.0f || InputMgr_GetPlayer(GetInputManager(), 0)->IsPressed(0x100) ||
            InputMgr_GetPlayer(GetInputManager(), 0)->IsPressed(0x2000)) {
            self->state = 2;
            self->t = 0.0f;
            MnPromptPair_ClosePedal(self->prompts);
            SetRumbleMode(0, 1, 1);
        }
        break;
    case 2:
        if (self->t < 5.0f) {
            k = 0.2f * self->t;
            self->px2 = 20.0f * k;
            self->py2 = 20.0f * k;
            self->px = 0.0f;
            self->py = 0.0f;
            self->sx2 = LERP(1.8f, 2.0f, k);
            self->sy2 = LERP(0.57f, 0.63f, k);
            self->sx = LERP(1.0f, 1.1f, k);
            self->sy = LERP(1.0f, 1.1f, k);
        } else {
            k = 0.1f * (self->t - 5.0f);
            self->px2 = 20.0f - 20.0f * k;
            self->py2 = 20.0f - 20.0f * k;
            self->px = 0.0f;
            self->py = 0.0f;
            self->sx2 = LERP(2.0f, 0.0f, k);
            self->sy2 = LERP(0.63f, 0.0f, k);
            self->sx = LERP(1.1f, 0.0f, k);
            self->sy = LERP(1.1f, 0.0f, k);
        }
        self->fade = 1.0f - (1.0f / 15.0f) * self->t;
        if (self->t >= 15.0f) {
            self->state = 3;
            self->t = 0.0f;
            self->finished = 1;
        }
        break;
    }
    self->px += 320.0f;
    self->py += 262.0f;
    self->px2 += 320.0f;
    self->py2 += 262.0f;
}

void clCSPartsMsgWindow::Draw() {
    if (state != 3) {
        Draw2D_SpriteScaledAlpha((void *)obj, px, py, sx, sy, fade, 0x57F, 0);
        DrawMessage();
        MnPromptPair_Update(prompts);
    }
}

void clCSPartsMsgWindow::Render() {
    MnPromptPair_Draw(prompts);
}

void clCSPartsMsgWindow::DrawMessage() {
}
