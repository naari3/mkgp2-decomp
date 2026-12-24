#ifndef SPRITE_BROWSER_PRIVATE_H
#define SPRITE_BROWSER_PRIVATE_H

#include "game/sprite/Sprite.h"
#include "game/types/clInputInterface.h"
#include "game/types/Sprite.h"
extern "C" {
struct InputManager;
struct InputManager *GetInputManager(void);
clInputInterface *InputMgr_GetPlayer(struct InputManager *, int);
void OverlayText(int, int, int, const char *, ...);
void SpriteHandle_DrawAllLayersThunk1();
}
#endif
