/* Item info panel (KartInfoPanel, game/FlowKartDraw_private.h): layer setters. */
#include "game/types/KartInfoPanel.h"

void KartInfoPanel_SetLayer(KartInfoPanel *self, int v) {
    self->layer = v;
}

void KartInfoPanel_SetLayerAndSprite(KartInfoPanel *self, int v) {
    self->layer = v;
    self->sprite->layer = self->layer;
}
