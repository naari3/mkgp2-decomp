#ifndef GAME_TYPES_CHOICEPANEL_H
#define GAME_TYPES_CHOICEPANEL_H

/*
 * The two-button yes/no panel of the card, continue and result screens
 * (ChoicePanel::ChoicePanel / ChoicePanel::~ChoicePanel, keyed in
 * game/resultscene/resultscene_nm1.cpp). 0x8C bytes.
 *
 * The panel owns two button sprites (A on the left at ax/ay, B on the right
 * at bx/by), four labels (two per button, placed at the button plus offs[i]),
 * a frame, a cursor drawn between the buttons that points at the selected
 * one, and two prompt sprites shown once the panel is open.
 */
#include <memory>
#include <vector>

struct Sprite;
struct TextManager;

struct ChoicePanel {
    enum {
        STATE_OPENING = 0,
        STATE_CHOOSING,
        STATE_START_CONFIRM,
        STATE_CONFIRM,
        STATE_HIDING,       /* the button that was not chosen leaves */
        STATE_FADING_OUT,
        STATE_CLOSED
    };
    /* mode: the button selected at first (0 = A, 1 = B); active: input is
     * taken; index: the PopupInfo entry giving the button art and texts. */
    ChoicePanel(int mode, int active, int index);
    ~ChoicePanel();

    unsigned char active;            /* 0x00 plays the decide sound on confirm */
    char pad1[3];
    std::vector<Sprite *> sprites;   /* 0x04 the two buttons */
    int state;                       /* 0x10 STATE_* */
    int shownMode;                   /* 0x14 the mode the art shows; -1 forces a refresh */
    int mode;                        /* 0x18 the selected button, 0 = A, 1 = B */
    float ax, ay;                    /* 0x1C button A */
    float bx, by;                    /* 0x24 button B */
    int idxA;                        /* 0x2C PopupInfo entry of button A */
    int idxB;                        /* 0x30 PopupInfo entry of button B */
    int credits;                     /* 0x34 last credit count shown */
    unsigned char creditOn;          /* 0x38 the panel waits for credits */
    unsigned char showFrame;         /* 0x39 draw the frame */
    unsigned char showPrompts;       /* 0x3A draw prompt0/prompt1 (set once open) */
    char pad3b;
    int nextIdx;                     /* 0x3C PopupInfo entry once paid */
    int fadeAlpha;                   /* 0x40 */
    int fadeFrame;                   /* 0x44 */
    int creditMgr;                   /* 0x48 CreditMgr slot, -1 none */
    unsigned char changed;           /* 0x4C relayout needed */
    char pad4d[3];
    std::vector<TextManager *> labels; /* 0x50 four labels */
    std::auto_ptr<Sprite> frame;          /* 0x5C */
    std::auto_ptr<Sprite> cursor;         /* 0x60 */
    std::auto_ptr<Sprite> prompt0;        /* 0x64 */
    std::auto_ptr<Sprite> prompt1;        /* 0x68 */
    float offs[4][2];                /* 0x6C label offsets from their button */

    /* 2 while nothing is chosen yet, else the chosen button. */
    int Choice() {
        if (state < 2) {
            return 2;
        }
        return mode;
    }
    unsigned char IsOpen() { return state == 1; }
    unsigned char Closed() { return state == 6; }
    /* Move both buttons, their labels and the cursor
     * (game/ChoicePanelInline.h). */
    void SetRect(float x0, float y0, float x1, float y1);

    /* One frame: step moves the cursor (-1 / 1), confirm is the button. */
    void Update(int step, bool confirm);
    void Draw();
    /* Select a button and refresh; 0 while the panel is still opening. */
    int Choose(int button, bool unused);
    /* Confirm the selected button from outside. */
    void Close();

    void StartConfirm();   /* state 2: play the press */
    void TickConfirm();    /* state 3: the other button leaves */
    void TickHide();       /* state 4: the chosen one leaves once both stand */
    void UpdateCredits();  /* the coins still needed, or the real question */
    void RefreshLayout();  /* positions, sizes and colours by the selection */
    void PlaceTexts();     /* the labels follow their joints in the buttons */
    int CountIdle();       /* how many of the button sprites stand still */
};

#endif /* GAME_TYPES_CHOICEPANEL_H */
