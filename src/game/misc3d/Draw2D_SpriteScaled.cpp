#include "game/types/ResCtrl.h"

extern "C" {
extern const float lbl_806D8A0C;
extern void SpriteHandle_DrawOnce(ResCtrl *r, void *dst);
}

extern "C" void Draw2D_SpriteScaled(void *dst, float x, float y, float w2, float w3, int id, unsigned int flags) {
    if (id < 0) {
        return;
    }
    ResCtrl r;
    r.resId = id;
    r.flag = 1;
    r.x = x;
    r.y = y;
    r.z = lbl_806D8A0C;
    r.scaleX = w2;
    r.scaleY = w3;
    if (flags & 1) {
        r.blendMode = 1;
        r.blendSrc = 4;
        r.blendDst = 1;
    }
    if (flags & 2) {
        r.mode = 3;
    }
    SpriteHandle_DrawOnce(&r, dst);
}
