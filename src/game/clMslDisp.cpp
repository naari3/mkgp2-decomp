/* clMslDisp: the missile lock-on marker (resource 0x1CB6) @ 0x80245700..
 * 0x80245834. Draw is empty; Update places and draws the sprite. KartDriver
 * calls Draw in its render pass (KartItem.c). */
#include "game/HudSprite2454Private.h"
#include "game/types/clMslDisp.h"

extern "C" void ReleaseResource(int);
extern "C" void PreloadResource(int);
extern "C" const float lbl_806DBEDC;

void clMslDisp::Draw() {
}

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

clMslDisp::~clMslDisp() {
    ReleaseResource(0x1CB6);
}

clMslDisp::clMslDisp() {
    flag = 0;
    x = lbl_806DBEDC;
    y = lbl_806DBEDC;
    PreloadResource(0x1CB6);
}
