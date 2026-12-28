/* clMslDisp: the missile lock-on marker (RES_MISSILE_TARGET) @ 0x80245700..
 * 0x80245834. Draw is empty; Update places and draws the sprite. KartDriver
 * calls Draw in its render pass (KartItem.cpp). */
#include "game/FlowScene.h"
#include "game/GameIds.h"
#include "game/SpriteHandle.h"
#include "game/types/operator_new.h"
#include "game/types/clMslDisp.h"

#include <dolphin/gx/GXEnum.h>

clMslDisp::clMslDisp() {
    flag = 0;
    x = 0.0f;
    y = 0.0f;
    PreloadResource(RES_MISSILE_TARGET);
}

clMslDisp::~clMslDisp() { ReleaseResource(RES_MISSILE_TARGET); }

/* Draws the marker while flag is set: in this class Update does the
 * drawing and Draw is empty (clFAllDisp is the other way round). */
void clMslDisp::Update() {
    ResCtrl c;
    if (flag) {
        c.resId = RES_MISSILE_TARGET;
        float px = x;
        float py = y;
        c.Show(px, py, 1.0f);
        c.blendMode = GX_BM_BLEND;
        c.blendSrc = GX_BL_ONE;
        c.blendDst = GX_BL_ONE;
        c.DrawOnce(3);
    }
}

/* Empty: Update draws. */
void clMslDisp::Draw() {}
