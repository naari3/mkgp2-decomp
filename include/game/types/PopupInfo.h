#ifndef GAME_TYPES_POPUPINFO_H
#define GAME_TYPES_POPUPINFO_H

/* A yes/no popup's sprite set (one row of four, picked by PopupInfo::a / b). */
typedef struct {
    int pad0;
    int pad4;
    int anim8;
    int animC;
    int anim10;
    int anim14;
    int anim18;
} PopupAnim;

/* One yes/no popup: for each of the two buttons, how many text lines it has,
 * its sprite id, and the two lines. */
typedef struct {
    int a;
    int a4;
    const char *textA;
    const char *textB;
    int b;
    int b14;
    const char *textC;
    const char *textD;
} PopupInfo;

#endif
