#ifndef GAME_MENU_DRAW_PRIVATE_H
#define GAME_MENU_DRAW_PRIVATE_H
#include "game/SpritePairOwner.h"
struct MenuChildView {
    virtual ~MenuChildView();
    virtual int Update();
    virtual void Draw();
};
struct MenuOwnerView {
    void *__vt__9clCGameKP;
    unsigned char finished;
    unsigned char padding[3];
    MenuChildView *child;
};
extern "C" {
extern Sprite *g_flowBgSprite, *g_flowBannerSprite, *g_flowGuideSprite, *g_flowCaptionSprite;
extern Sprite *g_flowCoinSprite, *g_flowHintSpriteA, *g_flowHintSpriteB;
extern Sprite *lbl_80679280[3], *lbl_8067928C[4];
extern unsigned char g_screenFadeIn, g_screenFadeOut;
extern signed char g_screenFadeLevel, lbl_806D181C, lbl_806D181D, g_flowHintVariant;
extern float g_screenFadeY, g_flowHintAlpha;
void SprSlot_Create(int, int, int, int, int);
void SprSlot_SetScale(float, float);
void SprSlot_SetPos(float, float);
void SprSlot_SetColor(float, float, float, float);
void SprSlot_Commit();
void SpriteHandle_DrawAllLayersThunk1();
}
#endif
