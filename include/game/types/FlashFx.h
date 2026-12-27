#ifndef GAME_TYPES_FLASHFX_H
#define GAME_TYPES_FLASHFX_H

/* The fading two-sprite flash of the result screens (FlashFx.cpp); one
 * instance, g_flashFx. */
#include "game/CreditHud.h"

struct FlashFx {
    OwnPtr<Sprite> body;
    OwnPtr<Sprite> ring;
    int state;
    float alpha;
    float speed;
    FlashFx();
    ~FlashFx() {}
    void Restart();
    void Hide();
    void FadeOut();
    void Show();
    void Draw();
    void Update();
};

extern "C" FlashFx *g_flashFx;
extern "C" void FlashFx_Destroy(void);

#endif /* GAME_TYPES_FLASHFX_H */
