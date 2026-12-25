/*
 * 0x8020AA98..0x8020AF08: the ItemDisplay singleton, the roulette sprite of
 * the item window (stop, hide, start, draw, per-frame update, destroy,
 * get-or-create). Joined from ItemDisplay::Stop.c, ItemDisplay.cpp,
 * ItemDisplay_m1.cpp, ItemDisplay_Destroy.c and ItemDisplay_GetOrCreate.c.
 */

#include "game/sprite/Sprite.h"
#include "game/ItemDisplay.h"

#include "game/types/Sprite.h"

extern "C" {
ItemDisplay *g_pItemDisplay;
#include "game/MemoryManager_Alloc.h"
}

static inline void Sprite_SetPos(Sprite *sprite, float x, float y) {
    sprite->x = x;
    sprite->y = y;
}

void ItemDisplay::Stop() {
    state = STATE_IDLE;
    pendingItemId = -1;
    if (sprite != 0) {
        sprite->Release();
    }
}

void ItemDisplay::Hide() {
    if (state == STATE_CLOSE || state == STATE_IDLE) {
        return;
    }
    state = STATE_CLOSE;
    sprite->SetupAnim(0xC7, 1, 0);
    Sprite_SetAnimParam(sprite, 0x1AD4, currentItemId);
}

void ItemDisplay::Start(int item) {
    if (state != STATE_IDLE) {
        pendingItemId = item;
        return;
    }
    state = STATE_OPEN;
    if (sprite == 0) {
        sprite = new Sprite(0xC8, 0, 0);
        Sprite_SetAnimParam(sprite, 0x1AD4, item);
        sprite->Preload();
    } else {
        sprite->SetupAnim(0xC8, 1, 0);
        Sprite_SetAnimParam(sprite, 0x1AD4, item);
    }
    currentItemId = item;
    pendingItemId = -1;
    Sprite_SetPos(sprite, (-26.0f), 45.0f);
    sprite->layer = styleId;
}

void ItemDisplay::Draw() {
    if (sprite != 0) {
        sprite->Draw();
    }
}

void ItemDisplay::Update() {
    switch (state) {
    case STATE_IDLE:
        break;
    case STATE_OPEN:
        if (!sprite->IsPlaying()) {
            sprite->SetupAnim(0x1DD, 1, 0);
            Sprite_SetAnimParam(sprite, 0x1AD4, currentItemId);
            state = STATE_SHOWN;
        }
        break;
    case STATE_SHOWN:
        if (pendingItemId >= 0) {
            Hide();
        }
        break;
    case STATE_CLOSE:
        if (!sprite->IsPlaying()) {
            state = STATE_IDLE;
            int item = pendingItemId;
            if (item >= 0) {
                Start(item);
            } else {
                sprite->Release();
            }
        }
        break;
    }
    if (sprite != 0) {
        sprite->AdvanceAnim(0.0165f);
    }
}

/* The local must be declared inside the outer `if`: then the global is
 * loaded straight into r31 (see the deleting-destructor `if (self)` idiom). */
extern "C" void ItemDisplay_Destroy(void) {
    if (g_pItemDisplay) {
        ItemDisplay *self = g_pItemDisplay;
        if (self) {
            if (self->sprite) {
                Sprite_Destroy(self->sprite, 1);
            }
            MemoryManager_TimedFree(self);
        }
        g_pItemDisplay = 0;
    }
}

extern "C" ItemDisplay *ItemDisplay_GetOrCreate(void) {
    ItemDisplay *self;
    if (g_pItemDisplay == 0) {
        self = (ItemDisplay *)Alloc(0x14);
        if (self != 0) {
            self->sprite = 0;
            self->state = ItemDisplay::STATE_IDLE;
            self->styleId = 4;
            self->currentItemId = 0;
            self->pendingItemId = -1;
        }
        g_pItemDisplay = self;
    }
    return g_pItemDisplay;
}
