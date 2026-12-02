/* The item info panel (FKDrawView in game/FlowKartDraw_private.h). */
typedef struct Obj801D895C {
    int index;
    char *child;              /* 0x04: sprite */
    int layer;
    float x;
    float y;
    char pad14[0x15C - 0x14];
    float alpha;              /* 0x15C */
} Obj801D895C;

void fn_801D895C(Obj801D895C *self, float v) {
    *(float *)(self->child + 0x20) = v;
    self->alpha = v;
}

static inline void SetChildPos(char *child, float x, float y) {
    *(float *)(child + 0xC) = x;
    *(float *)(child + 0x10) = y;
}

void fn_801D896C(Obj801D895C *self, float x, float y) {
    self->x = x;
    self->y = y;
    SetChildPos(self->child, self->x, self->y);
}
