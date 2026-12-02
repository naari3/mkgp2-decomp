#include "game/FlowScene.h"
extern "C" {
void SpriteHandle_DrawOnce(ResCtrl *, void *);
void Draw2D_SpriteScaledRotAlpha(void *dst, int id, float x, float y, float sx, float sy, float rotation, float alpha, unsigned int flags) {
    if (id < 0) return;
    ResCtrl r;
    r.resId = id;
    r.Show(x, y, 1.0f);
    r.SetScaleXY(sx, sy);
    r.rotation = rotation;
    r.SetColor(0xFFFFFF00 | (unsigned char)(int)(255.0f * alpha));
    if (flags & 1) { r.tail[0] = 1; r.tail[1] = 4; r.tail[2] = 1; }
    if (flags & 2) r.mode = 3;
    SpriteHandle_DrawOnce(&r, dst);
}
}
