#include "game/types/ResCtrl.h"

extern "C" {
void SpriteHandle_DrawOnce(ResCtrl *rc, int arg);
extern void *lbl_8039FCD0[];
extern const float lbl_806DA250;
extern const float lbl_806DA254;
extern const float lbl_806DA258;
}

extern "C" void LampTester_Update(char *self) {
    ResCtrl rc;

    rc.resId = (int)lbl_8039FCD0[*(int *)(self + 0x8)];
    rc.flag = 1;
    rc.x = lbl_806DA250;
    rc.y = lbl_806DA254;
    rc.z = lbl_806DA258;
    SpriteHandle_DrawOnce(&rc, 0);
}
