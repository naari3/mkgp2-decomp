/* clAdjustment's Draw, Update and Select (the test menu's lamp tester): a
 * file of their own behind clAdjustment.cpp. */
#include "game/types/clAdjustment.h"

/* ---- LampTester_Draw.c ---- */
extern "C" {
extern void SpriteHandle_DrawAllLayersThunk2(void);
} /* extern "C" */

void clAdjustment::Draw() {
    SpriteHandle_DrawAllLayersThunk2();
}

/* ---- LampTester_Update.cpp ---- */
#pragma push
#include "game/types/ResCtrl.h"

extern "C" {
void SpriteHandle_DrawOnce(ResCtrl *rc, int arg);
extern void *resourceIds[];
}

void clAdjustment::Update() {
    ResCtrl rc;

    rc.resId = (int)resourceIds[arg];
    rc.flag = 1;
    rc.x = 320.0f;
    rc.y = 240.0f;
    rc.z = 1.0f;
    SpriteHandle_DrawOnce(&rc, 0);
}
#pragma pop

/* ---- LampTester_Select.c ---- */
#pragma push
#pragma exceptions off
/* The selected lamp: Update indexes its resource table with it. */
void clAdjustment::Select(int group) {
    arg = group;
}
#pragma pop
