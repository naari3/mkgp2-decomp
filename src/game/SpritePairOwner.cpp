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
