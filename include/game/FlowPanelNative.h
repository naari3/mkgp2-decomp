#ifndef GAME_FLOWPANEL_NATIVE_H
#define GAME_FLOWPANEL_NATIVE_H
#include "game/TitleNameHud.h"
struct PanelSprite {
    int resource, layer;
    char pad08[0x28];
    PanelSprite(int anim, int loop, int arg);
};
struct FlowPanel {
    int state, layout, timer, field0C, alpha, layer;
    float x, y;
    unsigned char showBg, autoClose;
    char pad22[2];
    /* 0x24..0x3F: the queued FKPanelEntry, opened when the current panel closes */
    int pendingResource0, pendingResource1;
    const char *strings[3];   /* pending entry text */
    int pendingMode, pendingState, nextLayout;
    unsigned char queued;
    char pad45[3];
    PanelSprite *labelB, *labelA;
    ResCtrl *icons[3];
    TextManager *texts[3];
    FlowPanel();
};
extern "C" {
extern const char lbl_806DA1AC[1];
void TexMgr_SetScale(TextManager *, float, float);
}
#endif
