/* The item info panel (types/KartInfoPanel.h). */
#include "game/types/KartInfoPanel.h"

void KartInfoPanel_SetAlpha(KartInfoPanel *self, float v) {
    self->sprite->alpha = v;
    self->alpha = v;
}

static inline void SetChildPos(Sprite *child, float x, float y) {
    child->x = x;
    child->y = y;
}

void KartInfoPanel_SetPos(KartInfoPanel *self, float x, float y) {
    self->x = x;
    self->y = y;
    SetChildPos(self->sprite, self->x, self->y);
}
