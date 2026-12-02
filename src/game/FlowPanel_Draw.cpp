#include "game/types/ResCtrl.h"

#include "game/types/FlowPanel.h"

extern "C" {
void SpriteHandle_DrawOnce(ResCtrl *rc, int layer);
void SpriteAnim_Draw(void *label);
void *TextRenderer_GetInstance(void);
void TextRenderer_Draw(void *mgr, void *text, int layer);
}

extern "C" void FlowPanel_Draw(FlowPanel *self) {
    int i;

    if (self->showBg == 1) {
        ResCtrl rc;
        unsigned int color;
        rc.mode = 2;
        rc.width = 640.0f;
        rc.height = 480.0f;
        rc.flag = 1;
        rc.x = 320.0f;
        rc.y = 240.0f;
        rc.z = 1.0f;
        color = (unsigned char)self->alpha;
        rc.colors[0] = color;
        rc.colors[1] = color;
        rc.colors[2] = color;
        rc.colors[3] = color;
        SpriteHandle_DrawOnce(&rc, self->layer);
    }
    if (self->labelA != 0) {
        SpriteAnim_Draw(self->labelA);
    }
    if (self->labelB != 0) {
        SpriteAnim_Draw(self->labelB);
    }
    for (i = 0; i < 3; i++) {
        ResCtrl *icon = self->icons[i];
        if (icon != 0 && self->state == 2 && (int)icon->resId != -1) {
            SpriteHandle_DrawOnce(icon, self->layer);
        }
    }
    {
        void *mgr = TextRenderer_GetInstance();
        for (i = 0; i < 3; i++) {
            TextRenderer_Draw(mgr, self->texts[i], self->layer);
        }
    }
}
