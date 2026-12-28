/*
 * 0x80231D4C..0x802321D4: clFAllDisp ("fall"), the pulsing drop-point mark
 * (0xC6F, tpl2_drop_point) that shows where the held item will land. The
 * local player's KartDriver shows it while it holds a pie, a dropped item or
 * the Killer 2 (KartItem.cpp).
 */
#include "game/FlowScene.h"
#include "game/SpriteHandle.h"
#include "game/clGame.h"
#include "game/types/clFAllDisp.h"

/* Called once per frame from the kart driver; empty. */
void clFAllDisp::Update() {}

void clFAllDisp::Draw() {
    if (g_firstPersonView == 1) {
        return;
    }
    if (visible) {
        ResCtrl r;
        float s = scale->Value();
        r.resId = 0xC6F;
        float px = x;
        float dy = -19.2f;
        r.Show(px, (y + dy) + slide->Value(), 1.0f);
        r.SetScale(s);
        r.DrawOnce(3);
        r.mode = RESCTRL_TEV_TINT;
        r.SetColor(fade->Value() | 0xFFFFFF00);
        r.DrawOnce(3);
    }
    fade->Step();
    slide->Step();
    scale->Step();
    if (slide->Done()) {
        if (32.0f == slide->Value()) {
            fade->Set(0xFF, 0, 15);
            slide->Set(32.0f, 0.0f, 15);
            scale->Set(1.08f, 0.6f, 15);
            return;
        }
        fade->Set(0, 0xFF, 15);
        slide->Set(0.0f, 32.0f, 15);
        scale->Set(0.6f, 1.08f, 15);
    }
}

clFAllDisp::~clFAllDisp() { ReleaseResource(0xC6F); }

clFAllDisp::clFAllDisp()
    : visible(0), x(0.0f), y(0.0f), fade(new clIntCounter), slide(new clFloatCounter),
      scale(new clFloatCounter) {
    PreloadResource(0xC6F);
    fade->Set(0, 0xFF, 15);
    slide->Set(0.0f, 32.0f, 15);
    scale->Set(0.6f, 1.08f, 15);
}
