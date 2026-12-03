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
