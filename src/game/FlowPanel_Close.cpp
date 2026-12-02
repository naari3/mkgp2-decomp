#include "game/types/size_t.h"
void *operator new(size_t size);
void operator delete(void *p) throw();

struct Sprite {
    int pad_0;
    int layer;
    char pad08[0x28];
    Sprite(int anim, int loop, int flags);
};

struct TexMgr {
    char pad000[0x20];
    int color;
};

#include "game/types/FlowPanel.h"

extern "C" {
void Sprite_SetupAnim(Sprite *sprite, int anim, int loop, int flags);
void Sprite_SetAnimTime(Sprite *sprite, float time);
void TexMgr_SetTexture(TexMgr *tex, const char *fmt, ...);
void ResCtrl_Clear(void *icon);
void SpriteAnim_Release(void *label);
void fn_801FE1D0(void);
extern const char lbl_806DA1AC[4];
}

extern "C" void FlowPanel_Close(FlowPanel *self) {
    int i;

    if (self->state == 0 || self->state == 3) {
        return;
    }
    self->state = 3;
    self->field8 = 0;
    self->alpha = 0x80;
    self->field4 = -1;
    if (self->labelA != 0) {
        Sprite_SetupAnim(self->labelA, 0xF, 1, 0);
    } else {
        self->labelA = new Sprite(0xF, 1, 0);
    }
    Sprite_SetAnimTime(self->labelA, 0.0f);
    self->labelA->layer = self->layer;
    for (i = 0; i < 3; i++) {
        TexMgr_SetTexture(self->texts[i], lbl_806DA1AC);
        self->texts[i]->color = -0x100;
    }
    ResCtrl_Clear(self->icons[1]);
    ResCtrl_Clear(self->icons[0]);
    ResCtrl_Clear(self->icons[2]);
    if (self->labelB != 0) {
        SpriteAnim_Release(self->labelB);
    }
    fn_801FE1D0();
}
