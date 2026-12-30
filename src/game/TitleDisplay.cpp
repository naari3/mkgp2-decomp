/* The TitleDisplay singleton: the title caption of the menu screens (a
 * RES_TITLE_* picture: item select, roulette, continue, make a card ...). */

#include "game/SpriteAnimIds.h"
#include "game/GameIds.h"
#include "game/TitleDisplay.h"
#include "game/sprite/Sprite.h"
#include "game/types/operator_new.h"
#include "game/SafeDelete.h"
#include "game/sprite/OptionalSprite.h"

/* The opening animation; its parameter is the title shown. */
enum { TITLE_ANIM = SPR_ANI_TITLE_FONT_START };

TitleDisplay *g_pTitleDisplay;

inline TitleDisplay::TitleDisplay() : sprite(0), state(STATE_IDLE), layer(4), title(0), pendingTitle(-1) {}

inline TitleDisplay::~TitleDisplay() {
    if (sprite) delete sprite;
}

TitleDisplay *TitleDisplay_GetOrCreate(void) {
    if (g_pTitleDisplay == 0) g_pTitleDisplay = new TitleDisplay;
    return g_pTitleDisplay;
}

void TitleDisplay_Destroy(void) {
    SAFE_DELETE(g_pTitleDisplay);
}

/* Plays the open animation, then shows title; a new one waiting in pendingTitle
 * closes the caption and opens it again with that title. */
void TitleDisplay::Update() {
    switch (state) {
    case STATE_IDLE:
        break;
    case STATE_OPEN:
        if (!sprite->IsPlaying()) {
            sprite->SetupAnim(SPR_TAB_TITLE_FONT_LOOP);
            sprite->SetAnimParam(RES_TITLE_CARD_QUESTION, title);
            state = STATE_SHOWN;
        }
        break;
    case STATE_SHOWN:
        if (pendingTitle >= 0) {
            Hide();
        }
        break;
    case STATE_CLOSE:
        if (!sprite->IsPlaying()) {
            state = STATE_IDLE;
            if (pendingTitle >= 0) {
                Start(pendingTitle);
            } else {
                sprite->Release();
            }
        }
        break;
    }
    AdvanceSprite(sprite);
}

void TitleDisplay::Draw() {
    DrawSprite(sprite);
}

/* Opens the caption with title, or keeps the title for later while the caption
 * is up. */
void TitleDisplay::Start(int title) {
    if (state != STATE_IDLE) {
        pendingTitle = title;
        return;
    }
    state = STATE_OPEN;
    if (sprite == 0) {
        sprite = new Sprite(TITLE_ANIM, 0);
        sprite->SetAnimParam(RES_TITLE_CARD_QUESTION, title);
        sprite->Preload();
    } else {
        sprite->SetupAnim(TITLE_ANIM);
        sprite->SetAnimParam(RES_TITLE_CARD_QUESTION, title);
    }
    this->title = title;
    pendingTitle = -1;
    sprite->SetPos(-26.0f, 45.0f);
    sprite->layer = layer;
}

void TitleDisplay::Hide() {
    if (state == STATE_CLOSE || state == STATE_IDLE) {
        return;
    }
    state = STATE_CLOSE;
    sprite->SetupAnim(SPR_ANI_TITLE_FONT_END);
    sprite->SetAnimParam(RES_TITLE_CARD_QUESTION, title);
}

void TitleDisplay::Stop() {
    state = STATE_IDLE;
    pendingTitle = -1;
    if (sprite != 0) {
        sprite->Release();
    }
}
