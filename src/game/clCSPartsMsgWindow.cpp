#include "game/misc3d/Draw2D.h"
#include "game/types/c_region.h"
C_REGION_BEGIN
/* clCSPartsMsgWindow: real six-slot sprite-parts descendant with the
 * additional message callback. Compiler-emitted RTTI/vtable and original
 * text-buffer initializer belong to this unit. Deferred definitions are
 * in reverse address order. */
C_REGION_END
#include "game/Rumble.h"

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
/* MSL's <stdio.h> is not on the game units' include path */
extern int vsprintf(char *buf, const char *fmt, va_list args);
}

#include "game/types/InputPlayer.h"

extern "C" {
struct InputManager;
#include "game/InputMgr.h"
}

struct clCSPartsMsgWindow;

#include "game/types/clCSPartsMsgWindow.h"
#include "game/SpriteHandle.h"

#define LERP(a, b, t) ((a) + ((b) - (a)) * (t))

clCSPartsMsgWindow::clCSPartsMsgWindow() {
    state = STATE_OPEN;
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
    delete prompts;
}

void clCSPartsMsgWindow::Put(int id, int flag, float x, float y, float w, float h, float r, float g, float b, float a) {
    Draw2D_SpriteScaledRGBA(obj, x * sx + px, y * sy + py, w * sy, h * sy, r, g, b, a * fade, id, flag);
}

void clCSPartsMsgWindow::Print(float x, float y, float w, float h, float r, float g, float b, float a, const char *fmt, ...) {
    va_list args;
    TextBuf buf = {{0}};
    va_start(args, fmt);
    vsprintf(buf.c, fmt, args);
    Draw2D_TextF1ScaledRGBA(obj, x * sx + px, y * sy + py, w * sy, h * sy, r, g, b, a * fade, buf.c);
}

void clCSPartsMsgWindow::Update()
{
    float k;

    if (this->state == STATE_DONE) {
        return;
    }
    this->t += 1.0f;
    switch (this->state) {
    case STATE_OPEN:
        if (this->t < 10.0f) {
            k = 0.1f * this->t;
            this->px2 = 20.0f * k;
            this->py2 = 20.0f * k;
            this->px = 0.0f;
            this->py = 0.0f;
            this->sx2 = LERP(1.1f, 2.0f, k);
            this->sy2 = LERP(0.35f, 0.63f, k);
            this->sx = LERP(0.4f, 1.1f, k);
            this->sy = LERP(0.4f, 1.1f, k);
        } else {
            k = 0.2f * (this->t - 10.0f);
            this->px2 = 20.0f - 20.0f * k;
            this->py2 = 20.0f - 20.0f * k;
            this->px = 0.0f;
            this->py = 0.0f;
            this->sx2 = LERP(2.0f, 1.8f, k);
            this->sy2 = LERP(0.63f, 0.57f, k);
            this->sx = LERP(1.1f, 1.0f, k);
            this->sy = LERP(1.1f, 1.0f, k);
        }
        this->fade = 1.0f;
        if (this->t >= 15.0f) {
            this->state = STATE_SHOWN;
            this->t = 0.0f;
            this->prompts->ShowPedalAlt();
        }
        break;
    case STATE_SHOWN:
        this->px = 0.0f;
        this->py = 0.0f;
        this->px2 = 0.0f;
        this->py2 = 0.0f;
        this->sx2 = 1.8f;
        this->sy2 = 0.57f;
        this->sx = 1.0f;
        this->sy = 1.0f;
        this->fade = 1.0f;
        if (this->t >= 180.0f || InputMgr_GetPlayer(GetInputManager(), 0)->IsPressed(0x100) ||
            InputMgr_GetPlayer(GetInputManager(), 0)->IsPressed(0x2000)) {
            this->state = STATE_CLOSE;
            this->t = 0.0f;
            this->prompts->ClosePedal();
            SetRumbleMode(0, 1, 1);
        }
        break;
    case STATE_CLOSE:
        if (this->t < 5.0f) {
            k = 0.2f * this->t;
            this->px2 = 20.0f * k;
            this->py2 = 20.0f * k;
            this->px = 0.0f;
            this->py = 0.0f;
            this->sx2 = LERP(1.8f, 2.0f, k);
            this->sy2 = LERP(0.57f, 0.63f, k);
            this->sx = LERP(1.0f, 1.1f, k);
            this->sy = LERP(1.0f, 1.1f, k);
        } else {
            k = 0.1f * (this->t - 5.0f);
            this->px2 = 20.0f - 20.0f * k;
            this->py2 = 20.0f - 20.0f * k;
            this->px = 0.0f;
            this->py = 0.0f;
            this->sx2 = LERP(2.0f, 0.0f, k);
            this->sy2 = LERP(0.63f, 0.0f, k);
            this->sx = LERP(1.1f, 0.0f, k);
            this->sy = LERP(1.1f, 0.0f, k);
        }
        this->fade = 1.0f - (1.0f / 15.0f) * this->t;
        if (this->t >= 15.0f) {
            this->state = STATE_DONE;
            this->t = 0.0f;
            this->finished = 1;
        }
        break;
    }
    this->px += 320.0f;
    this->py += 262.0f;
    this->px2 += 320.0f;
    this->py2 += 262.0f;
}

void clCSPartsMsgWindow::Draw() {
    if (state != STATE_DONE) {
        Draw2D_SpriteScaledAlpha(obj, px, py, sx, sy, fade, 0x57F, 0);
        DrawMessage();
        prompts->Update();
    }
}

void clCSPartsMsgWindow::Render() {
    prompts->Draw();
}

void clCSPartsMsgWindow::DrawMessage() {
}
