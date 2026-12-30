/* SpritePairOwner: a back and a front sprite (with their sprite handles)
 * drawn as one, positioned together and faded in or out. */
#include "game/SpritePairOwner.h"
#include "game/types/ResCtrl.h"
#include "game/types/SpritePairOwner.h"
#include "game/SafeDelete.h"
#include "game/sprite/OptionalSprite.h"

/* SpritePairOwner: alpha fade speed per tick. */

/* Two looping sprites and two resource handles on layer; a negative id
 * leaves that one out. */
SpritePairOwner::SpritePairOwner(int back, int front, int backHandle, int frontHandle, int layer) {
    alpha = 1.0f;
    speed = 0.0f;
    sprites[0] = 0;
    sprites[1] = 0;
    handles[0] = -1;
    handles[1] = -1;
    if (back >= 0) {
        sprites[1] = new Sprite(back);
        sprites[1]->SetLoop(1);
        sprites[1]->layer = layer;
    }
    if (front >= 0) {
        sprites[0] = new Sprite(front);
        sprites[0]->SetLoop(1);
        sprites[0]->layer = layer;
    }
    ResCtrl rc;
    if (backHandle >= 0) {
        rc.resId = backHandle;
        handles[1] = rc.CreateHandle(layer);
        resources[1] = backHandle;
    }
    rc.Clear();
    if (frontHandle >= 0) {
        rc.resId = frontHandle;
        handles[0] = rc.CreateHandle(layer);
        resources[0] = frontHandle;
    }
}

SpritePairOwner::~SpritePairOwner() {
    for (int i = 0; i < 2; ++i) {
        SAFE_DELETE(sprites[i]);
    }
    for (int i = 0; i < 2; ++i) {
        if (handles[i] >= 0) {
            SpriteHandle_Destroy(handles[i]);
        }
    }
}

void SpritePairOwner::FadeIn() { speed = 0.1f; }

void SpritePairOwner::FadeOut() { speed = -0.1f; }

void SpritePairOwner::Reset() {
    alpha = 0.0f;
    speed = 0.0f;
    Tick();
}

/* Moves the alpha by the fade speed (stopping at 0 and 1) and gives it to
 * both animations and both sprites, advancing the animations a frame. */
void SpritePairOwner::Tick() {
    alpha += speed;
    if (alpha > 1.0f) {
        alpha = 1.0f;
        speed = 0.0f;
    }
    if (alpha < 0.0f) {
        alpha = 0.0f;
        speed = 0.0f;
    }
    for (int i = 0; i < 2; ++i) {
        if (sprites[i]) {
            sprites[i]->alpha = alpha;
            sprites[i]->AdvanceAnim(0.0165f);
        }
    }
    for (int i = 0; i < 2; ++i) {
        if (handles[i] >= 0) {
            SpriteHandle_SetCornerAlpha(handles[i], 255.0f * alpha);
            SpriteHandle_RecomputeCull(handles[i]);
        }
    }
}

void SpritePairOwner::Draw() {
    for (int i = 0; i < 2; ++i) {
        DrawSprite(sprites[i]);
    }
}

void SpritePairOwner::SetFrontPos(float x, float y) {
    Sprite *sprite = sprites[1];
    if (sprite) {
        sprite->SetPos(x, y);
    }
}

void SpritePairOwner::SetBackPos(float x, float y) {
    Sprite *sprite = sprites[0];
    if (sprite) {
        sprite->SetPos(x, y);
    }
}

void SpritePairOwner::SetFrontHandlePos(float x, float y) {
    if (handles[1] >= 0) {
        SpriteHandle_SetPos(handles[1], x, y);
    }
}

void SpritePairOwner::SetBackHandlePos(float x, float y) {
    if (handles[0] >= 0) {
        SpriteHandle_SetPos(handles[0], x, y);
    }
}

void SpritePairOwner::SetFrontHandleActive(unsigned char on) {
    if (handles[1] >= 0) {
        SpriteHandle_SetActiveFlag(handles[1], on);
    }
}

void SpritePairOwner::SetBackHandleActive(unsigned char on) {
    if (handles[0] >= 0) {
        SpriteHandle_SetActiveFlag(handles[0], on);
    }
}
