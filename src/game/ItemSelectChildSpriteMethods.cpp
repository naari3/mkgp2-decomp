#include "game/ItemSelectChildSprite.h"

extern "C" void ItemSelectChildSprite_OnItemDecided(ItemSelectChildSprite *self) {
    self->countdown = 30;
    float value = Tween_GetValue(self->fade);
    Tween_Set(self->fade, 10, value, 0.0f);
}
extern "C" void ItemSelectChildSprite_OnRouletteStart(ItemSelectChildSprite *self) {
    self->countdown = 10;
    float value = Tween_GetValue(self->fade);
    Tween_Set(self->fade, 5, value, 0.8f);
}
extern "C" void ItemSelectChildSprite_SetItem(ItemSelectChildSprite *self, int item, unsigned char changed) {
    if (!((item > 0 && item < 0x115) || (item > 0x115 && item < 0x130))) {
        ItemSelectChildEffect *effect = self->effect;
        if (effect->active) {
            float value = Tween_GetValue(effect->fade.p);
            if (1.0f == value || 0.0f == value)
                Tween_Set(effect->fade.p, 5, 0.0f, 1.0f);
        }
    } else {
        if (changed) {
            self->phase = 1;
            TweenI_Set(self->timer.p, 0, 25, 25);
        }
        ItemSelectChildEffect *effect = self->effect;
        if (effect->active != 1) {
            float value = Tween_GetValue(effect->fade.p);
            if (1.0f == value || 0.0f == value)
                Tween_Set(effect->fade.p, 5, 1.0f, 0.0f);
        }
        ItemAliasSprite_SetItem(self->item, item);
    }
}
extern "C" void ItemSelectChildSprite_Draw(ItemSelectChildSprite *self) {
    ItemAliasSprite_Render(self->item);
    SpriteHandle_DrawSingleLayer(3);
}
