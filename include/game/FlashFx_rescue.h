#ifndef GAME_FLASHFX_RESCUE_H
#define GAME_FLASHFX_RESCUE_H
/*
 * 0x80219FF4..0x8021A430: fading two-sprite flash (singleton g_flashFx).
 */

#include "game/CreditHud.h"

/* The body sprite of each game mode: the unit's .rodata. */
static const int sFlashBodyRes[4] = { 407, 409, 408, 0 };

extern "C" {
extern int g_gameMode;
void Sprite_SetupAnim(Sprite *s, int res, int a, int b);
void SpriteAnim_SetFlag(Sprite *s, int loop);
unsigned char SpriteAnim_IsPlaying(Sprite *s);
void SpriteAnim_Draw(Sprite *s);
void Sprite_AdvanceAnim(Sprite *s, float step);
}

struct FlashFx {
    OwnPtr<Sprite> body;
    OwnPtr<Sprite> ring;
    int state;
    float alpha;
    float speed;
    FlashFx() : body(new Sprite(sFlashBodyRes[g_gameMode], 1, 0)), ring(new Sprite(0x4B, 1, 0)) {
        state = 0;
        alpha = 0.0f;
        speed = 0.0f;
        body.p->alpha = 0.0f;
        ring.p->alpha = 0.0f;
        body.p->layer = 0;
        ring.p->layer = 0;
    }
    ~FlashFx() {}
    void Restart();
    void Hide();
    void FadeOut();
    void Show();
    void Draw();
    void Update();
};

extern "C" FlashFx *g_flashFx;

#endif
