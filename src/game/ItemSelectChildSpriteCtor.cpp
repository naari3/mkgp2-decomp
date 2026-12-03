#include "game/ItemSelectChildSprite.h"
extern "C" {
extern unsigned char g_roundItemChoices[3];
extern int g_gameMode, g_cupId;
int Item_GetDescriptorField0(int, void *);
void PreloadResource(int);
}
inline ItemSelectChildEffect::ItemSelectChildEffect()
    : active(0), x(0.0f), y(0.0f), scale(1.0f), fade(new clFloatCounter(0.0f)) {
    Tween_Set(fade.p, 1, 1.0f, 1.0f);
    ResCtrl rc;
    ResCtrl_Clear(&rc);
    rc.resId = 0xb4f;
    handles[0] = SpriteHandle_CreateDefault(&rc, 3);
    SpriteHandle_SetActiveFlag(handles[0], 0);
    rc.resId = 0xb50;
    handles[1] = SpriteHandle_CreateDefault(&rc, 3);
    SpriteHandle_SetActiveFlag(handles[1], 0);
}
inline ItemSelectChildOverlay::ItemSelectChildOverlay()
    : active(0), x(0.0f), y(0.0f), scale(1.0f), fade(new clFloatCounter(0.0f)),
      alpha(new clIntCounter), pulse(new clIntCounter) {
    PreloadResource(0x13b7);
    Tween_Set(fade.p, 1, 0.0f, 0.0f);
    TweenI_Set(alpha.p, 0, 0, 1);
    TweenI_Set(pulse.p, 0, 255, 5);
    ResCtrl rc;
    ResCtrl_Clear(&rc);
    rc.resId = 0x13b7;
    handles[0] = SpriteHandle_CreateDefault(&rc, 3);
    SpriteHandle_SetActiveFlag(handles[0], 0);
    rc.mode = 3;
    handles[1] = SpriteHandle_CreateDefault(&rc, 3);
    SpriteHandle_SetActiveFlag(handles[1], 0);
}
ItemSelectChildSprite::ItemSelectChildSprite(int mode_)
    : item(0), effect(0), overlay(0), slide(new clFloatCounter(0.0f)), timer(new clIntCounter) {
    state = -1;
    phase = 0;
    y = 220.0f;
    scale = 1.0f;
    color = -1;
    handle = -1;
    x = 0.0f;
    baseY = 0.0f;
    PreloadResource(0xb4e);
    PreloadResource(0xb4f);
    PreloadResource(0xb50);
    for (int i=0; i<3; ++i) PreloadResource(Item_GetDescriptorField0(g_roundItemChoices[i], 0));
    Tween_Set(slide.p, 7, 220.0f, 0.0f);
    mode = mode_;
    countdown = 0;
    fade = new clFloatCounter(0.0f);
    item = new ItemAliasSprite(1, 3);
    effect = new ItemSelectChildEffect;
    ResCtrl rc;
    ResCtrl_Clear(&rc);
    rc.resId = 0xb4e;
    handle = SpriteHandle_CreateDefault(&rc, 3);
    SpriteHandle_SetActiveFlag(handle, 0);
    SpriteHandle_RecomputeCull(handle);
    overlay = new ItemSelectChildOverlay;
    variant = g_gameMode;
    if (g_cupId == 0x10) variant = 3;
}
