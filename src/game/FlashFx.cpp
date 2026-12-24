#include "game/FlashFx_rescue.h"

/* ---- FlashFx.cpp ---- */

void FlashFx::Restart() {
    speed = 0.0f;
    alpha = 0.0f;
    body.p->alpha = 0.0f;
    ring.p->alpha = 0.0f;
    if (!(speed > 0.0f) && 1.0f != alpha) {
        speed = 0.025f;
        state = 0;
        ring.p->SetupAnim(0x4B, 1, 0);
        ring.p->SetFlag(0);
        body.p->SetupAnim(sFlashBodyRes[g_gameMode], 1, 0);
    }
    alpha = 1.0f;
}

void FlashFx::Hide() {
    speed = 0.0f;
    alpha = 0.0f;
    body.p->alpha = 0.0f;
    ring.p->alpha = 0.0f;
}

void FlashFx::FadeOut() {
    speed = (-0.025f);
}

void FlashFx::Show() {
    if (speed > 0.0f || 1.0f == alpha) {
        return;
    }
    speed = 0.025f;
    state = 0;
    ring.p->SetupAnim(0x4B, 1, 0);
    ring.p->SetFlag(0);
    body.p->SetupAnim(sFlashBodyRes[g_gameMode], 1, 0);
}

void FlashFx::Draw() {
    if (alpha > 0.0f) {
        body.p->Draw();
        ring.p->Draw();
    }
}

/* ---- FlashFx_nm1.cpp ---- */

void FlashFx::Update() {
    if (state == 0 && !ring.p->IsPlaying()) {
        ring.p->SetupAnim(0x4C, 1, 0);
        ring.p->SetFlag(1);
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
    body.p->alpha = alpha;
    ring.p->alpha = alpha;
    if (alpha > 0.0f) {
        body.p->AdvanceAnim(0.0165f);
        ring.p->AdvanceAnim(0.0165f);
    }
}

extern "C" {
FlashFx *g_flashFx;
}

extern "C" void FlashFx_Destroy(void) {
    if (g_flashFx != 0) {
        delete g_flashFx;
        g_flashFx = 0;
    }
}

/* ---- FlashFx_m1.cpp ---- */

extern "C" FlashFx *FlashFx_GetInstance(void) {
    if (g_flashFx == 0) {
        g_flashFx = new FlashFx;
    }
    return g_flashFx;
}

