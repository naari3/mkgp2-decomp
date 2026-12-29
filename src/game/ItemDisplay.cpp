/*
 * 0x8020AA98..0x8020AF08: the ItemDisplay singleton, the roulette sprite of
 * the item window (stop, hide, start, draw, per-frame update, destroy,
 * get-or-create).
 */

#include "game/SpriteAnimIds.h"
#include "game/GameIds.h"
#include "game/ItemDisplay.h"
#include "game/sprite/Sprite.h"
#include "game/types/operator_new.h"
#include "game/SafeDelete.h"

/* The roulette animation; its parameter is the item shown. */
enum { ITEM_DISPLAY_ANIM = SPR_ANI_TITLE_FONT_START };

extern "C" {
ItemDisplay *g_pItemDisplay;
}

inline ItemDisplay::ItemDisplay() : sprite(0), state(STATE_IDLE), styleId(4), currentItemId(0), pendingItemId(-1) {}

inline ItemDisplay::~ItemDisplay() {
    if (sprite) delete sprite;
}

extern "C" ItemDisplay *ItemDisplay_GetOrCreate(void) {
    if (g_pItemDisplay == 0) g_pItemDisplay = new ItemDisplay;
    return g_pItemDisplay;
}

extern "C" void ItemDisplay_Destroy(void) {
    SAFE_DELETE(g_pItemDisplay);
}

/* Plays the open animation, then shows currentItemId; a new item waiting in
 * pendingItemId closes the panel and opens it again with that item. */
void ItemDisplay::Update() {
    switch (state) {
    case STATE_IDLE:
        break;
    case STATE_OPEN:
        if (!sprite->IsPlaying()) {
            sprite->SetupAnim(SPR_TAB_TITLE_FONT_LOOP);
            sprite->SetAnimParam(RES_TITLE_CARD_QUESTION, currentItemId);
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
            if (pendingItemId >= 0) {
                Start(pendingItemId);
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

void ItemDisplay::Draw() {
    if (sprite != 0) {
        sprite->Draw();
    }
}

/* Opens the roulette on item, or keeps the item for later while the window
 * is busy. */
void ItemDisplay::Start(int item) {
    if (state != STATE_IDLE) {
        pendingItemId = item;
        return;
    }
    state = STATE_OPEN;
    if (sprite == 0) {
        sprite = new Sprite(ITEM_DISPLAY_ANIM, 0);
        sprite->SetAnimParam(RES_TITLE_CARD_QUESTION, item);
        sprite->Preload();
    } else {
        sprite->SetupAnim(ITEM_DISPLAY_ANIM);
        sprite->SetAnimParam(RES_TITLE_CARD_QUESTION, item);
    }
    currentItemId = item;
    pendingItemId = -1;
    sprite->SetPos(-26.0f, 45.0f);
    sprite->layer = styleId;
}

void ItemDisplay::Hide() {
    if (state == STATE_CLOSE || state == STATE_IDLE) {
        return;
    }
    state = STATE_CLOSE;
    sprite->SetupAnim(SPR_ANI_TITLE_FONT_END);
    sprite->SetAnimParam(RES_TITLE_CARD_QUESTION, currentItemId);
}

void ItemDisplay::Stop() {
    state = STATE_IDLE;
    pendingItemId = -1;
    if (sprite != 0) {
        sprite->Release();
    }
}
