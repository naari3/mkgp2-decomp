#ifndef GAME_CLMNPOPUPTEXT_H
#define GAME_CLMNPOPUPTEXT_H

/* The texts of the message popups (PopupMsg, game/clMnPopup.h) and the
 * yes/no windows (game/clMnPopupText.cpp). */
extern "C" {

const char *MsgPopup_GetText(int msg, int line);
int MsgPopup_GetBadge(int msg);
const char *YesNo_GetText(int msg, int line);
const char *YesNo_GetTextAlt(int msg, int line);
int YesNo_GetButtonRes(int msg);
int YesNo_GetButtonResAlt(int msg);

}

#endif /* GAME_CLMNPOPUPTEXT_H */
