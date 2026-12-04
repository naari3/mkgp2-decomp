/* ---- SpritePairOwner.cpp ---- */
#include "game/SpritePairOwner.h"
extern "C" {
void SpritePairOwner_SetBackHandleActive(SpritePairOwner *self, int on) {
    if (self->handles[0] >= 0) SpriteHandle_SetActiveFlag(self->handles[0], on);
}
void SpritePairOwner_SetFrontHandleActive(SpritePairOwner *self, int on) {
    if (self->handles[1] >= 0) SpriteHandle_SetActiveFlag(self->handles[1], on);
}
void SpritePairOwner_SetBackHandlePos(SpritePairOwner *self, float x, float y) {
    if (self->handles[0] >= 0) SpriteHandle_SetPos(self->handles[0], x, y);
}
void SpritePairOwner_SetFrontHandlePos(SpritePairOwner *self, float x, float y) {
    if (self->handles[1] >= 0) SpriteHandle_SetPos(self->handles[1], x, y);
}
void SpritePairOwner_SetBackPos(SpritePairOwner *self, float x, float y) {
    Sprite *sprite=self->sprites[0];
    if (sprite) { sprite->x=x; sprite->y=y; }
}
void SpritePairOwner_SetFrontPos(SpritePairOwner *self, float x, float y) {
    Sprite *sprite=self->sprites[1];
    if (sprite) { sprite->x=x; sprite->y=y; }
}
void SpritePairOwner_Draw(SpritePairOwner *self) {
    for (int i=0; i<2; ++i) if (self->sprites[i]) SpriteAnim_Draw(self->sprites[i]);
}
}

/* ---- SpritePairOwnerState.cpp ---- */
#include "game/SpritePairOwner.h"
void SpritePairOwner::Tick() {
    alpha += speed;
    if (alpha > 1.0f) { alpha=1.0f; speed=0.0f; }
    if (alpha < 0.0f) { alpha=0.0f; speed=0.0f; }
    for (int i=0; i<2; ++i) {
        if (sprites[i]) {
            sprites[i]->alpha=alpha;
            Sprite_AdvanceAnim(sprites[i],0.0165f);
        }
    }
    for (int i=0; i<2; ++i) {
        if (handles[i] >= 0) {
            SpriteHandle_SetCornerAlpha(handles[i],(int)(255.0f*alpha));
            SpriteHandle_RecomputeCull(handles[i]);
        }
    }
}
void SpritePairOwner::Reset() {
    alpha=0.0f; speed=0.0f;
    Tick();
}

/* SpritePairOwner: alpha fade speed per tick. */
#include "game/types/SpritePairOwner.h"

extern "C" {

void SpritePairOwner_FadeOut(SpritePairOwner *self) {
    self->speed = (-0.1f);
}

void SpritePairOwner_FadeIn(SpritePairOwner *self) {
    self->speed = 0.1f;
}
}

#pragma use_lmw_stmw on
SpritePairOwner::~SpritePairOwner() {
    for (int i=0; i<2; ++i) {
        if (sprites[i]) { delete sprites[i]; sprites[i]=0; }
    }
    for (int i=0; i<2; ++i) if (handles[i]>=0) SpriteHandle_Destroy(handles[i]);
}
SpritePairOwner::SpritePairOwner(int back, int front, int backHandle, int frontHandle, int layer) {
    alpha=1.0f;
    speed=0.0f;
    sprites[0]=0; sprites[1]=0;
    handles[0]=-1; handles[1]=-1;
    if (back>=0) {
        sprites[1]=new Sprite(back,1,0);
        SpriteAnim_SetFlag(sprites[1],1);
        sprites[1]->layer=layer;
    }
    if (front>=0) {
        sprites[0]=new Sprite(front,1,0);
        SpriteAnim_SetFlag(sprites[0],1);
        sprites[0]->layer=layer;
    }
    ResCtrl rc;
    if (backHandle>=0) {
        rc.resId=backHandle;
        handles[1]=SpriteHandle_CreateDefault(&rc,layer);
        resources[1]=backHandle;
    }
    ResCtrl_Clear(&rc);
    if (frontHandle>=0) {
        rc.resId=frontHandle;
        handles[0]=SpriteHandle_CreateDefault(&rc,layer);
        resources[0]=frontHandle;
    }
}
