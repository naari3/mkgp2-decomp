#ifndef GAME_TYPES_FLOWPANEL_H
#define GAME_TYPES_FLOWPANEL_H

struct ResCtrl;
struct Sprite;
struct TextManager;

/* The text an open request shows (FlowPanel::Open); a request that comes in
 * while the panel is busy waits in FlowPanel::pending. */
typedef struct FlowPanelEntry {
    int resource[2];
    const char *text[3];
    int mode;  /* text alignment (TexMgr_SetAlign) */
    int state; /* icon mode */
} FlowPanelEntry;

/* The 0x68-byte message panel of the flow screens (also the coin window,
 * the card texts and the print messages): ctor FlowPanel::FlowPanel
 * (FlowPanel.cpp) with its members Open, Update, Close and Draw. */
typedef struct FlowPanel {
    /* 0x00 */ int state;  /* State */
    /* 0x04 */ int layout;
    /* 0x08 */ int timer;
    /* 0x0C */ int pad0C;
    /* 0x10 */ int alpha;
    /* 0x14 */ int layer;
    /* 0x18 */ int mode;     /* text alignment of the open entry */
    /* 0x1C */ int iconMode; /* the open entry's state */
    /* 0x20 */ unsigned char showBg;
    /* 0x21 */ unsigned char autoClose;
    /* 0x24 */ FlowPanelEntry pending;
    /* 0x40 */ int nextLayout;
    /* 0x44 */ unsigned char queued;
    /* 0x48 */ struct Sprite *labelB;
    /* 0x4C */ struct Sprite *labelA;
    /* 0x50 */ struct ResCtrl *icons[3];
    /* 0x5C */ struct TextManager *texts[3];
#ifdef __cplusplus
    enum State {
        STATE_CLOSED = 0,
        STATE_OPENING = 1,   /* Open: until the label animation ends */
        STATE_OPEN = 2,
        STATE_CLOSING = 3    /* Close */
    };
    FlowPanel();
    ~FlowPanel();
    void Update(bool pressed);
    void Draw();
    unsigned char Open(const FlowPanelEntry *entry);
    void Close();
    void SetLayer(int v);
    void SetPos(float x, float y);
    void SetText(const char *text, int idx);
#endif
} FlowPanel;

#endif /* GAME_TYPES_FLOWPANEL_H */
