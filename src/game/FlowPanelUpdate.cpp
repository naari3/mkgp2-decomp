#include "game/FlowPanelNative.h"
extern "C" {
extern const float lbl_806DA1C0, lbl_806DA1C4, lbl_806DA1C8;
extern const float lbl_806DA1E0, lbl_806DA1E4, lbl_806DA1E8, lbl_806DA1EC;
extern const float lbl_806DA1F0, lbl_806DA1F4;
unsigned char SpriteAnim_IsPlaying(PanelSprite *);
void SpriteAnim_Release(PanelSprite *);
void Sprite_SetupAnim(PanelSprite *, int, int, int);
void Sprite_SetAnimTime(PanelSprite *, float);
unsigned char Sprite_AdvanceAnim(PanelSprite *, float);
void fn_801FE1D0();
void FlowPanel_Open(FlowPanel *, int *);
}
static inline void ClosePanel(FlowPanel *self) {
    if (self->state != 0 && self->state != 3) {
        self->state = 3;
        self->timer = 0;
        self->alpha = 128;
        self->layout = -1;
        if (self->labelA) Sprite_SetupAnim(self->labelA, 15, 1, 0);
        else self->labelA = new PanelSprite(15, 1, 0);
        Sprite_SetAnimTime(self->labelA, lbl_806DA1C4);
        self->labelA->layer = self->layer;
        for (int i = 0; i < 3; i++) {
            TexMgr_SetTexture(self->texts[i]->tm(), lbl_806DA1AC);
            self->texts[i]->tm()->color = 0xFFFFFF00;
        }
        ResCtrl_Clear(self->icons[1]);
        ResCtrl_Clear(self->icons[0]);
        ResCtrl_Clear(self->icons[2]);
        if (self->labelB) SpriteAnim_Release(self->labelB);
        fn_801FE1D0();
    }
}
extern "C" void FlowPanel_Update(FlowPanel *self, unsigned char pressed) {
    switch (self->state) {
    case 0: self->timer = 0; break;
    case 1:
        if (self->timer <= 10) {
            self->alpha = (int)(lbl_806DA1E0 * (self->timer / lbl_806DA1C8));
        }
        if (self->timer >= 8) {
            float t = ((float)self->timer - 8.0f) * lbl_806DA1E8;
            if (t > 1.0f) t = 1.0f;
            unsigned int c = __rlwimi(0xFFFFFF00, (int)(lbl_806DA1EC * t), 0, 24, 31);
            self->texts[0]->tm()->color = c;
            self->texts[1]->tm()->color = c;
            self->texts[2]->tm()->color = c;
        }
        if (!SpriteAnim_IsPlaying(self->labelA)) {
            self->state = 2;
            self->timer = 0;
            SpriteAnim_Release(self->labelA);
            self->icons[0]->resId = 0x1E86;
            self->texts[0]->tm()->color = -1;
            self->texts[1]->tm()->color = -1;
            self->texts[2]->tm()->color = -1;
        }
        break;
    case 2:
        if ((self->timer >= 180 || pressed) && self->autoClose == 1) ClosePanel(self);
        break;
    case 3:
        if (self->timer <= 15) {
            self->alpha = (int)(lbl_806DA1E0 * (lbl_806DA1C0 - self->timer / lbl_806DA1F0));
        }
        {
            float t = 1.0f - self->timer / lbl_806DA1F0;
            if (t < 0.0f) t = 0.0f;
            unsigned int c = __rlwimi(0xFFFFFF00, (int)(lbl_806DA1EC * t), 0, 24, 31);
            self->texts[0]->tm()->color = c;
            self->texts[1]->tm()->color = c;
            self->texts[2]->tm()->color = c;
        }
        if (!SpriteAnim_IsPlaying(self->labelA) || self->timer >= 20) {
            self->state = 0;
            self->timer = 0;
            SpriteAnim_Release(self->labelA);
            if (self->queued == 1) {
                FlowPanel_Open(self, &self->pendingResource0);
                self->layout = self->nextLayout;
                self->nextLayout = -1;
                self->queued = 0;
                self->pendingResource0 = 0;
                self->pendingResource1 = 0;
                self->strings[0] = lbl_806DA1AC;
                self->strings[1] = lbl_806DA1AC;
                self->strings[2] = lbl_806DA1AC;
                self->pendingMode = 0;
                self->pendingState = -1;
            }
        }
        break;
    }
    if (self->labelA) Sprite_AdvanceAnim(self->labelA, lbl_806DA1F4);
    if (self->labelB) Sprite_AdvanceAnim(self->labelB, lbl_806DA1F4);
    self->timer++;
}
