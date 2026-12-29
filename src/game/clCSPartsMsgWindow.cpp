/* clCSPartsMsgWindow (0x80141A6C..0x8014219C): the result screens' message
 * window (sprite 0x57F). It pops open, stays until the pedal, button 0x2000
 * or 180 frames, and closes; a subclass draws the message in DrawMessage
 * (clCSPartsAppearGhost). The unit emits the class's RTTI and vtable.
 * Deferred definitions are in reverse address order. px2/py2/sx2/sy2 are
 * animated but nothing draws with them. */
#include "game/GameIds.h"
#include "game/InputButtons.h"
#include "game/misc3d/Draw2D.h"
#include "game/Rumble.h"
#include "game/types/va_list.h"
#include "game/types/InputPlayer.h"
#include "game/InputMgr.h"
#include "game/types/clCSPartsMsgWindow.h"
#include "game/SpriteHandle.h"
#include "libc/stdio.h"

typedef struct { char c[256]; } TextBuf;

extern "C" {

struct InputManager;
}

struct clCSPartsMsgWindow;

static float Lerp(float a, float b, float t) {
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
    ReleaseResource(RES_MSG_WINDOW);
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

inline void clCSPartsMsgWindow::SetOffset(float offset) {
    px2 = offset;
    py2 = offset;
    px = 0.0f;
    py = 0.0f;
}

inline void clCSPartsMsgWindow::Scale(float sx2From, float sx2To, float sy2From, float sy2To, float from, float to, float k) {
    sx2 = Lerp(sx2From, sx2To, k);
    sy2 = Lerp(sy2From, sy2To, k);
    sx = Lerp(from, to, k);
    sy = Lerp(from, to, k);
}

/* Opens in 15 frames (to 1.1 times size by frame 10, then back to 1) and
 * shows the pedal prompt. On the pedal, button 0x2000 or after 180 frames
 * it flashes lamp 0 and closes in 15 frames, swelling for 5 and shrinking
 * to nothing while it fades, then sets finished. Positions are offsets
 * from the window centre (320, 262). */
void clCSPartsMsgWindow::Update() {
    float k;

    if (state == STATE_DONE) {
        return;
    }
    t += 1.0f;
    switch (state) {
    case STATE_OPEN:
        if (t < 10.0f) {
            k = 0.1f * t;
            SetOffset(20.0f * k);
            Scale(1.1f, 2.0f, 0.35f, 0.63f, 0.4f, 1.1f, k);
        } else {
            k = 0.2f * (t - 10.0f);
            SetOffset(20.0f - 20.0f * k);
            Scale(2.0f, 1.8f, 0.63f, 0.57f, 1.1f, 1.0f, k);
        }
        fade = 1.0f;
        if (t >= 15.0f) {
            state = STATE_SHOWN;
            t = 0.0f;
            prompts->ShowPedalForMessage();
        }
        break;
    case STATE_SHOWN:
        px = 0.0f;
        py = 0.0f;
        px2 = 0.0f;
        py2 = 0.0f;
        sx2 = 1.8f;
        sy2 = 0.57f;
        sx = 1.0f;
        sy = 1.0f;
        fade = 1.0f;
        if (t >= 180.0f || GetInputManager()->GetPlayer(0)->IsPressed(INPUT_ACCEL) ||
            GetInputManager()->GetPlayer(0)->IsPressed(INPUT_ITEM)) {
            state = STATE_CLOSE;
            t = 0.0f;
            prompts->ClosePedal();
            SetRumbleMode(0, RUMBLE_FLASH, 1);
        }
        break;
    case STATE_CLOSE:
        if (t < 5.0f) {
            k = 0.2f * t;
            SetOffset(20.0f * k);
            Scale(1.8f, 2.0f, 0.57f, 0.63f, 1.0f, 1.1f, k);
        } else {
            k = 0.1f * (t - 5.0f);
            SetOffset(20.0f - 20.0f * k);
            Scale(2.0f, 0.0f, 0.63f, 0.0f, 1.1f, 0.0f, k);
        }
        fade = 1.0f - (1.0f / 15.0f) * t;
        if (t >= 15.0f) {
            state = STATE_DONE;
            t = 0.0f;
            finished = 1;
        }
        break;
    }
    px += 320.0f;
    py += 262.0f;
    px2 += 320.0f;
    py2 += 262.0f;
}

void clCSPartsMsgWindow::Draw() {
    if (state != STATE_DONE) {
        Draw2D_SpriteScaledAlpha(obj, px, py, sx, sy, fade, RES_MSG_WINDOW, 0);
        DrawMessage();
        prompts->Update();
    }
}

void clCSPartsMsgWindow::Render() {
    prompts->Draw();
}

void clCSPartsMsgWindow::DrawMessage() {}
