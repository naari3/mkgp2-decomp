#ifndef SPRITE_BROWSER_PRIVATE_H
#define SPRITE_BROWSER_PRIVATE_H
#include "game/types/clInputInterface.h"
#include "game/types/Sprite.h"
extern "C" {
void *GetInputManager();
clInputInterface *InputMgr_GetPlayer(void *, int);
void OverlayText(int, int, int, const char *, ...);
unsigned char SpriteAnim_IsLooping(Sprite *);
void SpriteAnim_Draw(Sprite *);
void SpriteHandle_DrawAllLayersThunk1();
}
#endif
