/* Item info panel (FKDrawView, game/FlowKartDraw_private.h): layer setters. */
typedef struct PanelSprite {
    int field0;
    int layer;
} PanelSprite;

typedef struct FKDrawView {
    int index;
    PanelSprite *sprite;
    int layer;
} FKDrawView;

void fn_801D8A98(FKDrawView *self, int v) {
    self->layer = v;
}

void fn_801D8AA0(FKDrawView *self, int v) {
    self->layer = v;
    self->sprite->layer = self->layer;
}
