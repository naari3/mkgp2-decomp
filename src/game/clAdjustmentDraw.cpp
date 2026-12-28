/* clAdjustment's Draw, Update and Select (the test menu's monitor test, its
 * full-screen patterns from adjust.tpl): a file of their own behind
 * clAdjustment.cpp. */
#include "game/types/clAdjustment.h"
#include "game/types/ResCtrl.h"

extern "C" {
#include "game/SpriteHandle.h"
} /* extern "C" */

extern "C" {
#include "game/clAdjustment.h"
}

/* The selected pattern (g_monitorTestItems' order: gradation, crosshatch,
 * view angle, full white): Update shows its resource. */
void clAdjustment::Select(int p) { pattern = p; }

void clAdjustment::Update() {
    ResCtrl rc;

    rc.resId = (int)g_adjustPatternRes[pattern];
    rc.Show(320.0f, 240.0f, 1.0f);
    rc.DrawOnce(0);
}

void clAdjustment::Draw() { SpriteHandle_DrawAllLayersThunk2(); }
