/*
 * 0x8020AAD4..0x8020AE50: ItemDisplay roulette sprite state machine
 * (hide, start, draw, per-frame update).
 */

#include "game/ItemDisplay.h"

#include "game/types/Sprite.h"

extern "C" {
void Sprite_SetupAnim(Sprite *sprite, int anim, int loop, int arg);
void Sprite_SetAnimParam(Sprite *sprite, int id, short value);
void Sprite_AdvanceAnim(Sprite *sprite, float dt);
unsigned char SpriteAnim_IsPlaying(Sprite *sprite);
void SpriteAnim_Draw(Sprite *sprite);
int SpriteAnim_Release(Sprite *sprite);
void SpriteAnim_Preload(Sprite *sprite);
extern const float lbl_806DABF8;
extern const float lbl_806DABFC;
extern const float lbl_806DAC00;
}

static inline void Sprite_SetPos(Sprite *sprite, float x, float y) {
    sprite->x = x;
    sprite->y = y;
}

static inline void ItemDisplay_Hide(ItemDisplay *self) {
    if (self->state != 3 && self->state != 0) {
        self->state = 3;
        Sprite_SetupAnim(self->sprite, 0xC7, 1, 0);
        Sprite_SetAnimParam(self->sprite, 0x1AD4, self->currentItemId);
    }
}

extern "C" void ItemDisplay_Start(ItemDisplay *self, int item) {
    if (self->state != 0) {
        self->pendingItemId = item;
        return;
    }
    self->state = 1;
    if (self->sprite == 0) {
        self->sprite = new Sprite(0xC8, 0, 0);
        Sprite_SetAnimParam(self->sprite, 0x1AD4, item);
        SpriteAnim_Preload(self->sprite);
    } else {
        Sprite_SetupAnim(self->sprite, 0xC8, 1, 0);
        Sprite_SetAnimParam(self->sprite, 0x1AD4, item);
    }
    self->currentItemId = item;
    self->pendingItemId = -1;
    Sprite_SetPos(self->sprite, lbl_806DABF8, lbl_806DABFC);
    self->sprite->layer = self->styleId;
}

extern "C" void ItemDisplay_Draw(ItemDisplay *self) {
    if (self->sprite != 0) {
        SpriteAnim_Draw(self->sprite);
    }
}

extern "C" void ItemDisplay_Update(ItemDisplay *self) {
    switch (self->state) {
    case 0:
        break;
    case 1:
        if (!SpriteAnim_IsPlaying(self->sprite)) {
            Sprite_SetupAnim(self->sprite, 0x1DD, 1, 0);
            Sprite_SetAnimParam(self->sprite, 0x1AD4, self->currentItemId);
            self->state = 2;
        }
        break;
    case 2:
        if (self->pendingItemId >= 0) {
            ItemDisplay_Hide(self);
        }
        break;
    case 3:
        if (!SpriteAnim_IsPlaying(self->sprite)) {
            self->state = 0;
            int item = self->pendingItemId;
            if (item >= 0) {
                ItemDisplay_Start(self, item);
            } else {
                SpriteAnim_Release(self->sprite);
            }
        }
        break;
    }
    if (self->sprite != 0) {
        Sprite_AdvanceAnim(self->sprite, lbl_806DAC00);
    }
}
