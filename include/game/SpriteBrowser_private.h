#ifndef SPRITE_BROWSER_PRIVATE_H
#define SPRITE_BROWSER_PRIVATE_H
#include "game/types/clInputInterface.h"
struct BrowserSprite {
    char pad0[0xC];
    float x, y;
    void SetPos(float px, float py) { x = px; y = py; }
};
struct SpriteBrowser {
    void *vtable;
    int animation;
    int repeat;
    int pad_C;
    BrowserSprite *sprite;
};
extern "C" {
void *GetInputManager();
clInputInterface *InputMgr_GetPlayer(void *, int);
void OverlayText(int, int, int, const char *, ...);
unsigned char SpriteAnim_IsLooping(BrowserSprite *);
void SpriteAnim_Draw(BrowserSprite *);
void SpriteHandle_DrawAllLayersThunk1();
}
#endif
