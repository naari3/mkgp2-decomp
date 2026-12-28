/* clCSPartsMsgWindow (0x80141A6C..0x8014219C): the result screens' message
 * window (sprite 0x57F). It pops open, stays until the pedal, button 0x2000
 * or 180 frames, and closes; a subclass draws the message in DrawMessage
 * (clCSPartsAppearGhost). The unit emits the class's RTTI and vtable.
 * Deferred definitions are in reverse address order. px2/py2/sx2/sy2 are
 * animated but nothing draws with them. */
#include "game/InputButtons.h"
#include "game/misc3d/Draw2D.h"
#include "game/Rumble.h"

typedef struct { char c[256]; } TextBuf;
#include "game/types/va_list.h"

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

static inline float Lerp(float a, float b, float t) {
    float d = b - a;
    return a + d * t;
}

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

void clCSPartsMsgWindow::Put(int id, int flags, float x, float y, float scaleX, float scaleY, float red, float green, float blue,
                             float alpha) {
    Draw2D_SpriteScaledRGBA(obj, x * sx + px, y * sy + py, scaleX * sy, scaleY * sy, red, green, blue, alpha * fade, id, flags);
}

void clCSPartsMsgWindow::Print(float x, float y, float scaleX, float scaleY, float red, float green, float blue, float alpha,
                               const char *fmt, ...) {
    va_list args;
    TextBuf buf = { { 0 } };
    va_start(args, fmt);
    vsprintf(buf.c, fmt, args);
    Draw2D_TextF1ScaledRGBA(obj, x * sx + px, y * sy + py, scaleX * sy, scaleY * sy, red, green, blue, alpha * fade, buf.c);
}

/* Opens in 15 frames (to 1.1 times size by frame 10, then back to 1) and
 * shows the pedal prompt. On the pedal, button 0x2000 or after 180 frames
 * it flashes lamp 0 and closes in 15 frames, swelling for 5 and shrinking
 * to nothing while it fades, then sets finished. Positions are offsets
 * from the window centre (320, 262). */
void clCSPartsMsgWindow::Update() {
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
            this->sx2 = Lerp(1.1f, 2.0f, k);
            this->sy2 = Lerp(0.35f, 0.63f, k);
            this->sx = Lerp(0.4f, 1.1f, k);
            this->sy = Lerp(0.4f, 1.1f, k);
        } else {
            k = 0.2f * (this->t - 10.0f);
            this->px2 = 20.0f - 20.0f * k;
            this->py2 = 20.0f - 20.0f * k;
            this->px = 0.0f;
            this->py = 0.0f;
            this->sx2 = Lerp(2.0f, 1.8f, k);
            this->sy2 = Lerp(0.63f, 0.57f, k);
            this->sx = Lerp(1.1f, 1.0f, k);
            this->sy = Lerp(1.1f, 1.0f, k);
        }
        this->fade = 1.0f;
        if (this->t >= 15.0f) {
            this->state = STATE_SHOWN;
            this->t = 0.0f;
            this->prompts->ShowPedalForMessage();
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
        if (this->t >= 180.0f || GetInputManager()->GetPlayer(0)->IsPressed(INPUT_ACCEL) ||
            GetInputManager()->GetPlayer(0)->IsPressed(INPUT_ITEM)) {
            this->state = STATE_CLOSE;
            this->t = 0.0f;
            this->prompts->ClosePedal();
            SetRumbleMode(0, RUMBLE_FLASH, 1);
        }
        break;
    case STATE_CLOSE:
        if (this->t < 5.0f) {
            k = 0.2f * this->t;
            this->px2 = 20.0f * k;
            this->py2 = 20.0f * k;
            this->px = 0.0f;
            this->py = 0.0f;
            this->sx2 = Lerp(1.8f, 2.0f, k);
            this->sy2 = Lerp(0.57f, 0.63f, k);
            this->sx = Lerp(1.0f, 1.1f, k);
            this->sy = Lerp(1.0f, 1.1f, k);
        } else {
            k = 0.1f * (this->t - 5.0f);
            this->px2 = 20.0f - 20.0f * k;
            this->py2 = 20.0f - 20.0f * k;
            this->px = 0.0f;
            this->py = 0.0f;
            this->sx2 = Lerp(2.0f, 0.0f, k);
            this->sy2 = Lerp(0.63f, 0.0f, k);
            this->sx = Lerp(1.1f, 0.0f, k);
            this->sy = Lerp(1.1f, 0.0f, k);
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

void clCSPartsMsgWindow::DrawMessage() {}
