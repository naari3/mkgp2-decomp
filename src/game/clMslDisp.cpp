/* clMslDisp: the missile lock-on marker (resource 0x1CB6) @ 0x80245700..
 * 0x80245834. Draw is empty; Update places and draws the sprite. KartDriver
 * calls Draw in its render pass (KartItem.cpp). */
#include "game/HudSprite2454Private.h"
#include "game/types/clMslDisp.h"
#include "game/SpriteHandle.h"

void clMslDisp::Draw() {}

void clMslDisp::Update() {
    ResCtrl c;
    if (flag) {
        c.resId = 0x1CB6;
        float px = x;
        float py = y;
        c.Show(px, py, 1.0f);
        c.blendMode = 1;
        c.blendSrc = 1;
        c.blendDst = 1;
        SpriteHandle_DrawOnce(&c, 3);
    }
}

clMslDisp::~clMslDisp() { ReleaseResource(0x1CB6); }

clMslDisp::clMslDisp() {
    flag = 0;
    x = 0.0f;
    y = 0.0f;
    PreloadResource(0x1CB6);
}
