#include "game/HudSprite2454Private.h"
#include "game/types/clMslDisp.h"

void clMslDisp::Update() {
    /* Reading the fields through a copy of this keeps the target's register use. */
    clMslDisp *self = this;
    ResCtrl c;
    if (self->flag) {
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
