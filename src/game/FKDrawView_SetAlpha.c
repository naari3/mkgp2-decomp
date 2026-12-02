/* The item info panel (FKDrawView in game/FlowKartDraw_private.h). */
typedef struct PanelSprite { /* the C view of Sprite (game/types/Sprite.h) */
    int field0;
    int layer;
    float time;
    float x, y, scaleX, scaleY, rot, alpha;
} PanelSprite;

typedef struct Obj801D895C {
    int index;
    PanelSprite *child;       /* 0x04 */
    int layer;
    float x;
    float y;
    char pad14[0x15C - 0x14];
    float alpha;              /* 0x15C */
} Obj801D895C;

void FKDrawView_SetAlpha(Obj801D895C *self, float v) {
    self->child->alpha = v;
    self->alpha = v;
}

static inline void SetChildPos(PanelSprite *child, float x, float y) {
    child->x = x;
    child->y = y;
}

void FKDrawView_SetPos(Obj801D895C *self, float x, float y) {
    self->x = x;
    self->y = y;
    SetChildPos(self->child, self->x, self->y);
}
