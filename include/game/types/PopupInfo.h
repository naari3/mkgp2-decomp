#ifndef GAME_TYPES_POPUPINFO_H
#define GAME_TYPES_POPUPINFO_H

/* The animations of a yes/no popup's button, one row per number of text
 * lines (PopupInfo::linesA / linesB), for the button the cursor is on and for
 * the other one: how it comes in, its loop while the choice is open, and how it
 * goes out. */
typedef struct {
    int chosenIn;
    int chosenLoop;
    int chosenOut;    /* after the decision, once the other one has gone */
    int chosenDecide; /* the press */
    int otherIn;
    int otherLoop;
    int otherOut;
} PopupAnim;

/* One yes/no popup: for each of the two buttons, how many text lines it has,
 * its picture, and the two lines. */
typedef struct {
    int linesA;
    int pictureA; /* the resource shown for 0x1CFB */
    const char *textA;
    const char *textB;
    int linesB;
    int pictureB;
    const char *textC;
    const char *textD;
} PopupInfo;

#endif
