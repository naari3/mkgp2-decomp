/* FlowPanel (types/FlowPanel.h): set the layer of the panel and of its
 * label sprite. */
#include "game/types/FlowPanel.h"
#include "game/types/Sprite.h"

void FlowPanel_SetLayer(FlowPanel *self, int v) {
    Sprite *p;
    self->layer = v;
    p = self->labelA;
    if (p != 0) {
        p->layer = self->layer;
    }
}
