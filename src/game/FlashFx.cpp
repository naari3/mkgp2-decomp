#include "game/FlashFx_rescue.h"

/* ---- FlashFx.cpp ---- */

void FlashFx::Restart() {
    speed = lbl_806DAF60;
    alpha = lbl_806DAF60;
    body.p->alpha = lbl_806DAF60;
    ring.p->alpha = lbl_806DAF60;
    if (!(speed > lbl_806DAF60) && lbl_806DAF64 != alpha) {
        speed = lbl_806DAF68;
        state = 0;
        Sprite_SetupAnim(ring.p, 0x4B, 1, 0);
        SpriteAnim_SetFlag(ring.p, 0);
        Sprite_SetupAnim(body.p, lbl_803C4E50[g_gameMode], 1, 0);
    }
    alpha = lbl_806DAF64;
}

void FlashFx::Hide() {
    speed = lbl_806DAF60;
    alpha = lbl_806DAF60;
    body.p->alpha = lbl_806DAF60;
    ring.p->alpha = lbl_806DAF60;
}

void FlashFx::FadeOut() {
    speed = lbl_806DAF6C;
}

void FlashFx::Show() {
    if (speed > lbl_806DAF60 || lbl_806DAF64 == alpha) {
        return;
    }
    speed = lbl_806DAF68;
    state = 0;
    Sprite_SetupAnim(ring.p, 0x4B, 1, 0);
    SpriteAnim_SetFlag(ring.p, 0);
    Sprite_SetupAnim(body.p, lbl_803C4E50[g_gameMode], 1, 0);
}

void FlashFx::Draw() {
    if (alpha > lbl_806DAF60) {
        SpriteAnim_Draw(body.p);
        SpriteAnim_Draw(ring.p);
    }
}

/* ---- FlashFx_nm1.cpp ---- */

void FlashFx::Update() {
    if (state == 0 && !SpriteAnim_IsPlaying(ring.p)) {
        Sprite_SetupAnim(ring.p, 0x4C, 1, 0);
        SpriteAnim_SetFlag(ring.p, 1);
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
        Sprite_AdvanceAnim(body.p, 0.0165f);
        Sprite_AdvanceAnim(ring.p, 0.0165f);
    }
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

