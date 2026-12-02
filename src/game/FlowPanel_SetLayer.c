/* FlowPanel (game/FlowPanelNative.h): set the layer of the panel and of its
 * label sprite. */
typedef struct PanelSprite {
    int resource;
    int layer;
} PanelSprite;

typedef struct FlowPanel {
    int state, layout, timer, field0C, alpha, layer;
    char pad18[0x48 - 0x18];
    PanelSprite *labelB, *labelA;
} FlowPanel;

void FlowPanel_SetLayer(FlowPanel *self, int v) {
    PanelSprite *p;
    self->layer = v;
    p = self->labelA;
    if (p != 0) {
        p->layer = self->layer;
    }
}
