#include "game/FlashFx_rescue.h"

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
