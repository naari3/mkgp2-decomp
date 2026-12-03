#include "game/FlowPanelNative.h"
extern "C" {
extern const float lbl_806DA1B0, lbl_806DA1B4, lbl_806DA1B8, lbl_806DA1BC;
}
static inline void InitIcons(FlowPanel *panel) {
    FlowPanel *cursor = panel;
    panel->state = 0;
    panel->layout = 0;
    panel->timer = 0;
    panel->alpha = 0;
    panel->layer = 5;
    panel->showBg = 0;
    panel->autoClose = 1;
    panel->labelB = 0;
    panel->labelA = 0;
    for (int i = 0; i < 3; i++) {
        cursor->icons[0] = new ResCtrl;
        cursor = (FlowPanel *)((char *)cursor + sizeof(ResCtrl *));
    }
}

FlowPanel::FlowPanel() {
    InitIcons(this);
    float scale;
    float spacing;
    spacing = lbl_806DA1B0;
    scale = lbl_806DA1B4;
    if (isJapanese()) {
        scale = lbl_806DA1B8;
        spacing = lbl_806DA1BC;
    }
    for (int i = 0; i < 3; i++) {
        texts[i] = new TextManager;
        TexMgr_SetTexture(texts[i], lbl_806DA1AC);
        texts[i]->advance = scale;
        texts[i]->font = 1;
        TexMgr_SetScale(texts[i], spacing, spacing);
    }
    nextLayout = -1;
    queued = 0;
    pending.resource[0] = 0;
    pending.resource[1] = 0;
    pending.text[0] = lbl_806DA1AC;
    pending.text[1] = lbl_806DA1AC;
    pending.text[2] = lbl_806DA1AC;
    pending.mode = 0;
    pending.state = -1;
}
