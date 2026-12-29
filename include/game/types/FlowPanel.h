#ifndef GAME_TYPES_FLOWPANEL_H
#define GAME_TYPES_FLOWPANEL_H

struct ResCtrl;
struct Sprite;
struct TextManager;

/* FlowPanelEntry::iconMode. */
enum FlowPanelIconMode {
    FLOWPANEL_ICON_SIDES = 0,
    FLOWPANEL_ICON_CENTER = 2, /* the left icon sits in the middle */
    FLOWPANEL_ICON_BUSY = 3    /* the animated busy icon (saving) is shown */
};

/* The text an open request shows (FlowPanel::Open); a request that comes in
 * while the panel is busy waits in FlowPanel::pending. */
typedef struct FlowPanelEntry {
    int resource[2];
    const char *text[3];
    int align;    /* text alignment (TextManager::SetAlign); 1 centres the rows */
    int iconMode; /* enum FlowPanelIconMode */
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
    /* 0x18 */ int align;    /* text alignment of the open entry */
    /* 0x1C */ int iconMode; /* the open entry's iconMode */
    /* 0x20 */ unsigned char showBg;
    /* 0x21 */ unsigned char autoClose;
    /* 0x24 */ FlowPanelEntry pending;
    /* 0x40 */ int nextLayout;
    /* 0x44 */ unsigned char queued;
    /* 0x48 */ struct Sprite *busyIcon; /* the saving animation (iconMode 3) */
    /* 0x4C */ struct Sprite *frame;    /* the panel frame: open / close animation */
    /* 0x50 */ struct ResCtrl *icons[3];
    /* 0x5C */ struct TextManager *texts[3];
    enum State {
        STATE_CLOSED = 0,
        STATE_OPENING = 1,   /* Open: until the frame animation ends */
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
    void SetLayout(int kind);
    void InitMembers();
    void SetTextColor(unsigned int c);
    void ClearPending();
    void ClosePanel();
    unsigned char IsClosed() const { return state == STATE_CLOSED; }
} FlowPanel;

#endif /* GAME_TYPES_FLOWPANEL_H */
