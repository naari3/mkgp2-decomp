#ifndef GAME_CLMNPOPUPTEXT_H
#define GAME_CLMNPOPUPTEXT_H

/* The texts of the message popups (PopupMsg, game/clMnPopup.h) and the
 * yes/no windows (game/clMnPopupText.cpp); each yes/no window kind has a
 * label and two lines for its yes button and for its no button. */
const char *MsgPopup_GetText(int msg, int line);
int MsgPopup_GetPicture(int msg);
const char *YesNo_GetYesText(int msg, int line);
const char *YesNo_GetNoText(int msg, int line);
int YesNo_GetYesButtonRes(int msg);
int YesNo_GetNoButtonRes(int msg);
extern "C" {


}

#endif /* GAME_CLMNPOPUPTEXT_H */
