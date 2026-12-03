#pragma cplusplus on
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
#pragma cplusplus reset
#ifdef __MWERKS__
#pragma cplusplus reset
#endif

#pragma push
#pragma exceptions off
/* SpritePairOwner: alpha fade speed per tick. */
#pragma cplusplus on
#include "game/types/SpritePairOwner.h"

extern "C" {
extern const float lbl_806DB9E8;
extern const float lbl_806DB9EC;

void SpritePairOwner_FadeOut(SpritePairOwner *self) {
    self->speed = lbl_806DB9E8;
}

void SpritePairOwner_FadeIn(SpritePairOwner *self) {
    self->speed = lbl_806DB9EC;
}
}
#pragma pop
#ifdef __MWERKS__
#pragma cplusplus reset
#endif

#pragma cplusplus on
#pragma use_lmw_stmw on
SpritePairOwner::~SpritePairOwner() {
    for (int i=0; i<2; ++i) {
        if (sprites[i]) { delete sprites[i]; sprites[i]=0; }
    }
    for (int i=0; i<2; ++i) if (handles[i]>=0) SpriteHandle_Destroy(handles[i]);
}
SpritePairOwner::SpritePairOwner(int back, int front, int backHandle, int frontHandle, int layer) {
    alpha=lbl_806DB9D8;
    speed=lbl_806DB9DC;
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
#pragma cplusplus reset
#ifdef __MWERKS__
#pragma cplusplus reset
#endif

