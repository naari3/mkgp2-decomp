#include "game/FlowKartPosition_private.h"

static inline void SetPanelIconPosition(ResCtrl *icon, FKPosition position) {
    icon->flag = 1;
    icon->x = position.x;
    /* fakematch (permuter): keep this Y load in its own local register.
     * natural: icon->y = position.y. */
    float y = static_cast<const volatile float &>(position.y);
    icon->y = y;
    icon->z = 1.0f;
}

extern "C" void FlowPanel_SetPos(FlowPanel *self, float x, float y) {
    if (self->labelA) FKSetSpritePos(self->labelA,x,y);
    if (self->mode == 1) {
        FKPlaceText(self->texts[0],FKTextOffset(x,y,lbl_8039FC60[1]));
        FKPlaceText(self->texts[1],FKTextOffset(x,y,lbl_8039FC60[2]));
        FKPlaceText(self->texts[2], FKOffset(x,y,lbl_8039FC60[3]));
    } else {
        FKPlaceText(self->texts[0],FKTextOffset(x,y,lbl_8039FC60[4]));
        FKPlaceText(self->texts[1],FKTextOffset(x,y,lbl_8039FC60[5]));
        FKPlaceText(self->texts[2], FKOffset(x,y,lbl_8039FC60[6]));
    }
    SetPanelIconPosition(self->icons[1], FKOffset(x,y,lbl_8039FC60[7]));
    SetPanelIconPosition(self->icons[0], FKOffset(x,y,lbl_8039FC60[9]));
    FKShowIconAt(self->icons[2],FKOffset(x,y,lbl_8039FC60[8]));
    if (self->iconMode == 2) FKShowIconAt(self->icons[1],FKOffset(x,y,lbl_8039FC60[9]));
    if (self->iconMode == 3) FKSetSpritePos(self->labelB,FKOffset(x,y,lbl_8039FC60[7]));
}
