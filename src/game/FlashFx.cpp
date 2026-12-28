/* FlashFx (g_flashFx): the animated backdrop of the result screens, a body
 * sprite chosen by game mode and a ring (0x4B once, then 0x4C looping).
 * Show fades it in, FadeOut fades it out, Hide clears it at once. */
#include "game/sprite/Sprite.h"
#include "game/clGame.h"
#include "game/types/FlashFx.h"

/*
 * 0x80219FF4..0x8021A430: fading two-sprite flash (singleton g_flashFx).
 */

/* The body sprite of each game mode: the unit's .rodata. */
static const int sFlashBodyRes[4] = { 407, 409, 408, 0 };

inline FlashFx::FlashFx() : body(new Sprite(sFlashBodyRes[g_gameMode], 1, 0)), ring(new Sprite(0x4B, 1, 0)) {
    state = 0;
    alpha = 0.0f;
    speed = 0.0f;
    body->alpha = 0.0f;
    ring->alpha = 0.0f;
    body->layer = 0;
    ring->layer = 0;
}

extern "C" {
FlashFx *g_flashFx;
}

extern "C" FlashFx *FlashFx_GetInstance(void) {
    if (g_flashFx == 0) {
        g_flashFx = new FlashFx;
    }
    return g_flashFx;
}

extern "C" void FlashFx_Destroy(void) {
    if (g_flashFx != 0) {
        delete g_flashFx;
        g_flashFx = 0;
    }
}

void FlashFx::Update() {
    if (state == 0 && !ring->IsPlaying()) {
        ring->SetupAnim(0x4C, 1, 0);
        ring->SetLoop(1);
        state = 1;
    }
    alpha += speed;
    if (alpha > 1.0f) {
        alpha = 1.0f;
        speed = 0.0f;
    }
    if (alpha < 0.0f) {
        alpha = 0.0f;
        speed = 0.0f;
    }
    body->alpha = alpha;
    ring->alpha = alpha;
    if (alpha > 0.0f) {
        body->AdvanceAnim(0.0165f);
        ring->AdvanceAnim(0.0165f);
    }
}

void FlashFx::Draw() {
    if (alpha > 0.0f) {
        body->Draw();
        ring->Draw();
    }
}

void FlashFx::Show() {
    if (speed > 0.0f || 1.0f == alpha) {
        return;
    }
    speed = 0.025f;
    state = 0;
    ring->SetupAnim(0x4B, 1, 0);
    ring->SetLoop(0);
    body->SetupAnim(sFlashBodyRes[g_gameMode], 1, 0);
}

void FlashFx::FadeOut() { speed = -0.025f; }

void FlashFx::Hide() {
    speed = 0.0f;
    alpha = 0.0f;
    body->alpha = 0.0f;
    ring->alpha = 0.0f;
}

void FlashFx::Restart() {
    Hide();
    Show();
    alpha = 1.0f;
}
