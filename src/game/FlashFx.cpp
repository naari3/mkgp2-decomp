/* FlashFx (g_flashFx): the animated backdrop of the result screens, a body
 * sprite chosen by game mode and a ring (FLASH_RING_OPEN once, then
 * FLASH_RING_LOOP looping).
 * Show fades it in, FadeOut fades it out, Hide clears it at once. */
#include "game/SpriteAnimIds.h"
#include "game/clGame.h"
#include "game/types/FlashFx.h"
#include "game/SafeDelete.h"

/* The ring's animations: the opening, played once, then the loop. */
enum { FLASH_RING_OPEN = SPR_ANI_HBG_001, FLASH_RING_LOOP = SPR_ANI_HBG_002 };

/* FlashFx::state: which of the two the ring plays. */
enum { FLASH_STATE_OPENING = 0, FLASH_STATE_LOOPING = 1 };

/* The body sprite of each game mode: the unit's .rodata. */
static const int sFlashBodyRes[4] = { SPR_TAB_HBG, SPR_TAB_HBG3, SPR_TAB_HBG2, 0 };

inline FlashFx::FlashFx() : body(new Sprite(sFlashBodyRes[g_gameMode])), ring(new Sprite(FLASH_RING_OPEN)) {
    state = FLASH_STATE_OPENING;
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

FlashFx *FlashFx_GetInstance(void) {
    if (g_flashFx == 0) {
        g_flashFx = new FlashFx;
    }
    return g_flashFx;
}

void FlashFx_Destroy(void) {
    SAFE_DELETE(g_flashFx);
}

/* Starts the ring's loop once its opening has played, moves the alpha by
 * the fade speed (stopping at 0 and 1) and advances both sprites while
 * visible. */
void FlashFx::Update() {
    if (state == FLASH_STATE_OPENING && !ring->IsPlaying()) {
        ring->SetupAnim(FLASH_RING_LOOP);
        ring->SetLoop(1);
        state = FLASH_STATE_LOOPING;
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
    if (speed > 0.0f || alpha == 1.0f) {
        return;
    }
    speed = 0.025f;
    state = FLASH_STATE_OPENING;
    ring->SetupAnim(FLASH_RING_OPEN);
    ring->SetLoop(0);
    body->SetupAnim(sFlashBodyRes[g_gameMode]);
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
