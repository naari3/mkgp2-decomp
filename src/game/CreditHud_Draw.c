#pragma cplusplus on
#include "game/CreditHud.h"

extern "C" {
extern void SpriteAnim_Draw(Sprite *);

void CreditHud_Draw(CreditHud *self) {
    SpriteAnim_Draw(self->sprite.p);
}
}
