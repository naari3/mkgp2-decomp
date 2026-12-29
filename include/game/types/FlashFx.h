#ifndef GAME_TYPES_FLASHFX_H
#define GAME_TYPES_FLASHFX_H

#include <memory>

/* The fading two-sprite flash of the result screens (FlashFx.cpp); one
 * instance, g_flashFx. */
#include "game/CreditHud.h"

struct FlashFx {
    std::auto_ptr<Sprite> body;
    std::auto_ptr<Sprite> ring;
    int state;
    float alpha;
    float speed;
    FlashFx();
    void Restart();
    void Hide();
    void FadeOut();
    void Show();
    void Draw();
    void Update();
};

extern "C" FlashFx *g_flashFx;
extern "C" void FlashFx_Destroy(void);
extern "C" FlashFx *FlashFx_GetInstance(void);

#endif /* GAME_TYPES_FLASHFX_H */
