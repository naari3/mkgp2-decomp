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
extern Sprite *lbl_806D1820, *lbl_806D1840, *lbl_806D1844;
extern Sprite *lbl_80679280[3], *lbl_8067928C[4];
extern unsigned char lbl_806D184F, lbl_806D1850;
extern signed char lbl_806D1858, lbl_806D181C, lbl_806D181D, lbl_806D184D;
extern float lbl_806D1854, lbl_806D1848;
void SprSlot_Create(int, int, int, int, int);
void SprSlot_SetScale(float, float);
void SprSlot_SetPos(float, float);
void SprSlot_SetColor(float, float, float, float);
void SprSlot_Commit();
void SpriteHandle_DrawAllLayersThunk1();
}
#endif
