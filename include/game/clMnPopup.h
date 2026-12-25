#ifndef GAME_CLMNPOPUP_H
#define GAME_CLMNPOPUP_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

#include "game/types/FlowSceneList.h"

/* The messages MsgPopup_Open shows: indexes into g_popupTextJp /
 * g_popupTextEn (clMnPopup.cpp), four lines each, named after the text.
 * The A..D sets are the same texts for different card errors. */
enum PopupMsg {
    POPUP_CARD_OUT = 0,             /* the card is dispensed */
    POPUP_TAKE_CARD = 1,
    POPUP_INSERT_CARD = 2,
    POPUP_INSERT_COINS = 3,
    POPUP_BOUGHT_BASIC = 4,
    POPUP_RENEW_DUE = 5,
    POPUP_RENEW_NOT_SAVED = 6,
    POPUP_RENEW_TIME = 7,           /* the card is due for renewal */
    POPUP_RENEWED = 8,
    POPUP_CARDS_UNAVAILABLE = 9,
    POPUP_NO_NEW_CARDS = 10,
    POPUP_EJECT_NO_CARD_A = 11,     /* the card comes out, the game starts without it */
    POPUP_CHECK_CARD_SIDE = 12,
    POPUP_NO_CARD_A = 13,           /* the game starts without the card */
    POPUP_EJECT_NO_CARD_B = 14,
    POPUP_TRY_OTHER_CARD_B = 15,
    POPUP_NO_CARD_B = 16,
    POPUP_EJECT_NO_CARD_C = 17,
    POPUP_TRY_OTHER_CARD_C = 18,
    POPUP_NO_CARD_C = 19,
    POPUP_RENEWED_CARD_OUT = 20,    /* the renewed card comes out */
    POPUP_TRY_OTHER_CARD_D = 21,
    POPUP_NO_CARD_D = 22,
    POPUP_OWN_ITEMS = 23,           /* this round uses the items you chose */
    POPUP_SAVING = 24,
    POPUP_BOUGHT_GOLD = 25,
    POPUP_TEST_CARD = 26,           /* a location test card */
    POPUP_TEST_NOT_SAVED = 27,      /* a location test card: data is not saved */
    POPUP_INSERT_N_COINS = 28,      /* clMnPopupCoin: "%d" coins */
    POPUP_INSERT_N_YEN = 29         /* "%d00 yen" */
};

#ifdef __cplusplus
extern "C" {
#endif

int MsgPopup_GetCurrent(void);
int MsgPopup_Close(void);
int MsgPopup_Finish(void);
void clMnPopupManager_Free(void);
void clMnPopupManager_Draw(void);
void clMnPopupManager_Update(void);
int MsgPopup_Open(int id);
void clMnTaskManager_Kill(FlowSceneList *, int);

#ifdef __cplusplus
}
#endif

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

int YesNo_GetButtonRes(int msg);
int YesNo_GetButtonResAlt(int msg);
const char *YesNo_GetText(int msg, int line);
const char *YesNo_GetTextAlt(int msg, int line);
void clMnPopupManager_Load(int);

#ifdef __cplusplus
}
#endif

#endif /* GAME_CLMNPOPUP_H */
