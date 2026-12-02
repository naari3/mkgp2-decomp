#include "game/DrawEffectSpin.h"

extern "C" {
extern const float lbl_806D5770;
DrawEffect *DrawEffect_SpawnDirect(void (*)(DrawEffect *));
void DrawEffect_NoopUpdate(DrawEffect *);
void DrawEffect_Free(DrawEffect *);
void VfxSlot_BindResourceEx(void *, int, int);

void Effect_TwoChild_Res3C_3D_Init(DrawEffect *effect) {
    unsigned char *cursor;
    unsigned char *group = DRAW_EFFECT_SPIN_WORK(effect);
    int i;
    switch (effect->state) {
    case 0:
        for (i = 0, cursor = group; i < 2; ++i, cursor += sizeof(effect->children[0])) {
            DrawEffect **child = DrawEffectSpin_Children(cursor);
            *child = DrawEffect_SpawnDirect(DrawEffect_NoopUpdate);
            if (*child) {
                if (i == 0)
                    VfxSlot_BindResourceEx(&(*child)->slot, 0x3C, 0);
                else
                    VfxSlot_BindResourceEx(&(*child)->slot, 0x3D, 0);
                (*child)->slot.visible = 0;
            }
        }
        DrawEffectSpin_Angles(group)[0] = lbl_806D5770;
        DrawEffectSpin_Angles(group)[1] = lbl_806D5770;
        *DrawEffectSpin_SoundChannel(group) = 0;
        ++effect->state;
        break;
    case 1: break;
    }
    if (effect->finished) {
        DrawEffect_Free(DrawEffectSpin_Children(group)[0]);
        DrawEffect_Free(DrawEffectSpin_Children(group)[1]);
        DrawEffectSpin_Children(group)[0] = 0;
        DrawEffectSpin_Children(group)[1] = 0;
        DrawEffect_Free(effect);
    }
}
}
