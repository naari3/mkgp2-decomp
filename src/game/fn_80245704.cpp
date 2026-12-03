#include "game/HudSprite2454Private.h"
extern "C" void RenderOverlay_Draw(HudSprite2457 *self) {
    ResCtrl c;
    if (self->visible) {
        c.resId=0x1CB6;
        float x=self->x;
        float y=self->y;
        c.Show(x,y,lbl_806DBED8);
        c.blendMode=1;
        c.blendSrc=1;
        c.blendDst=1;
        SpriteHandle_DrawOnce(&c,3);
    }
}
