#include "game/types/ResCtrl.h"

extern "C" {
void SpriteHandle_DrawOnce(ResCtrl *rc, int arg);
extern void *lbl_8039FCD0[];
}

extern "C" void LampTester_Update(char *self) {
    ResCtrl rc;

    rc.resId = (int)lbl_8039FCD0[*(int *)(self + 0x8)];
    rc.flag = 1;
    rc.x = 320.0f;
    rc.y = 240.0f;
    rc.z = 1.0f;
    SpriteHandle_DrawOnce(&rc, 0);
}
