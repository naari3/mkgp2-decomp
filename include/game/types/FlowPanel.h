#ifndef GAME_TYPES_FLOWPANEL_H
#define GAME_TYPES_FLOWPANEL_H

struct ResCtrl;
struct Sprite;
struct TextManager;

/* The text an open request shows (FlowPanel_Open); a request that comes in
 * while the panel is busy waits in FlowPanel::pending. */
struct FlowPanelEntry {
    int resource[2];
    const char *text[3];
    int mode;  /* text alignment (TexMgr_SetAlign) */
    int state; /* icon mode */
};

/* The 0x68-byte message panel of the flow screens (also the coin window,
 * the card texts and the print messages): ctor FlowPanel::FlowPanel
 * (FlowPanelCtor.cpp), FlowPanel_Open / _Update / _Close / _Draw. */
struct FlowPanel {
    /* 0x00 */ int state;  /* 0 closed, 1 opening, ..., 3 closing */
    /* 0x04 */ int layout;
    /* 0x08 */ int timer;
    /* 0x0C */ int field0C;
    /* 0x10 */ int alpha;
    /* 0x14 */ int layer;
    /* 0x18 */ int mode;     /* text alignment of the open entry */
    /* 0x1C */ int iconMode; /* the open entry's state */
    /* 0x20 */ unsigned char showBg;
    /* 0x21 */ unsigned char autoClose;
    /* 0x24 */ FlowPanelEntry pending;
    /* 0x40 */ int nextLayout;
    /* 0x44 */ unsigned char queued;
    /* 0x48 */ Sprite *labelB;
    /* 0x4C */ Sprite *labelA;
    /* 0x50 */ ResCtrl *icons[3];
    /* 0x5C */ TextManager *texts[3];
    FlowPanel();
    ~FlowPanel(); /* FlowPanel_Destroy */
};

#endif /* GAME_TYPES_FLOWPANEL_H */
