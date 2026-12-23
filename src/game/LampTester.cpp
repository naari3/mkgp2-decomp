/* ---- LampTester_Draw.c ---- */
extern "C" {
extern void SpriteHandle_DrawAllLayersThunk2(void);

void LampTester_Draw(void) {
    SpriteHandle_DrawAllLayersThunk2();
}

/* ---- LampTester_Update.cpp ---- */
#pragma push
} /* extern "C" */
#include "game/types/ResCtrl.h"

extern "C" {
void SpriteHandle_DrawOnce(ResCtrl *rc, int arg);
extern void *resourceIds[];
}

extern "C" void LampTester_Update(char *self) {
    ResCtrl rc;

    rc.resId = (int)resourceIds[*(int *)(self + 0x8)];
    rc.flag = 1;
    rc.x = 320.0f;
    rc.y = 240.0f;
    rc.z = 1.0f;
    SpriteHandle_DrawOnce(&rc, 0);
}
#pragma pop
extern "C" {

/* ---- LampTester_Select.c ---- */
#pragma push
#pragma exceptions off
/* Lamp test screen: the selected lamp; LampTester_Update indexes its
 * resource table with the int at 0x08. */
typedef struct LampTester {
    unsigned char pad_0[0x8];
    int selection; /* 0x08 */
} LampTester;

void LampTester_Select(LampTester *self, int value) {
    self->selection = value;
}
#pragma pop
} /* extern "C" */
