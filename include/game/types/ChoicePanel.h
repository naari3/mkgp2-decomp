#ifndef GAME_TYPES_CHOICEPANEL_H
#define GAME_TYPES_CHOICEPANEL_H

/*
 * The two-button yes/no panel of the card, continue and result screens
 * (ChoicePanel_ctor / ChoicePanel_dtor, keyed in
 * game/resultscene/resultscene_nm1.cpp). 0x8C bytes.
 *
 * The panel owns two button sprites (A on the left at ax/ay, B on the right
 * at bx/by), four labels (two per button, placed at the button plus offs[i]),
 * a frame, a cursor drawn between the buttons that points at the selected
 * one, and two prompt sprites shown once the panel is open.
 *
 * The lists are pointer vectors { capacity, count, data }. A unit may define
 * before the include how it sees them:
 *   CHOICEPANEL_SPRITE_LIST  the button list (default ChoicePanelList);
 *   CHOICEPANEL_TEXT_LIST    the label list (default ChoicePanelList);
 *   CHOICEPANEL_PART         the frame/cursor/prompt slots (default Sprite *;
 *                            the defining unit uses its owning SpriteHolder).
 */
struct Sprite;

struct ChoicePanelList {
    unsigned long capacity;
    unsigned long count;
    void **data;
};
#ifndef CHOICEPANEL_SPRITE_LIST
#define CHOICEPANEL_SPRITE_LIST ChoicePanelList
#endif
#ifndef CHOICEPANEL_TEXT_LIST
#define CHOICEPANEL_TEXT_LIST ChoicePanelList
#endif
#ifndef CHOICEPANEL_PART
#define CHOICEPANEL_PART Sprite *
#endif

struct ChoicePanel {
    /* mode: the button selected at first (0 = A, 1 = B); active: input is
     * taken; index: the PopupInfo entry giving the button art and texts. */
    ChoicePanel(int mode, int active, int index);
    ~ChoicePanel();

    unsigned char active;            /* 0x00 plays the decide sound on confirm */
    char pad1[3];
    CHOICEPANEL_SPRITE_LIST sprites; /* 0x04 the two buttons */
    int state;                       /* 0x10 0 opening, 1 choosing, 2-3 confirming,
                                      * 4 hiding, 5 fading out, 6 closed */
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
    CHOICEPANEL_TEXT_LIST labels;    /* 0x50 four labels */
    CHOICEPANEL_PART frame;          /* 0x5C */
    CHOICEPANEL_PART cursor;         /* 0x60 */
    CHOICEPANEL_PART prompt0;        /* 0x64 */
    CHOICEPANEL_PART prompt1;        /* 0x68 */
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
    /* Move both buttons, their labels and the cursor; the units that call
     * it define it inline (game/anon_8021BC44Types.h,
     * game/BattleContinueScene.cpp). */
    void SetRect(float x0, float y0, float x1, float y1);
};

#endif /* GAME_TYPES_CHOICEPANEL_H */
