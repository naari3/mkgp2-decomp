#ifndef GAME_FLOWPANELMSG_H
#define GAME_FLOWPANELMSG_H

/* The messages clFlowKart_SetupTextLayout shows on a FlowPanel: indexes
 * into sPanelTextsJP / sPanelTextsEN (FlowPanel.cpp), named after the
 * text. 13 and 14 have no text, only the picture of that texture id. */
enum FlowPanelMsg {
    FLOWMSG_BASIC_ITEM = 0,        /* "Basic Item Received!" */
    FLOWMSG_GOLD_ITEM = 1,         /* "Gold Item Received!" */
    FLOWMSG_TAKE_CARD = 2,         /* "Take card." */
    FLOWMSG_TAKE_OLD_CARD = 3,     /* "Your old card will be ejected." */
    FLOWMSG_INSERT_CARD = 4,       /* "Insert Mario card." */
    FLOWMSG_SAVING = 5,            /* "Saving game data." */
    FLOWMSG_CARDS_UNAVAILABLE = 6, /* "Card readers are not functional." */
    FLOWMSG_NO_NEW_CARDS = 7,      /* "New cards are not available" */
    FLOWMSG_RENEW_DUE = 8,         /* "Card can be renewed during the next game." */
    FLOWMSG_RENEW_NOT_SAVED = 9,   /* "Your card cannot be saved since it is not renewed." */
    FLOWMSG_RENEWED = 10,          /* "Your card has been updated." */
    FLOWMSG_TEST_CARD = 11,        /* "This is a test version card." */
    FLOWMSG_TEST_NOT_SAVED = 12,   /* "Data cannot be saved since this card is test version card." */
    FLOWMSG_PICTURE_18D1 = 13,
    FLOWMSG_PICTURE_18CF = 14,
    FLOWMSG_NO_CHALLENGER = 15,    /* "There was no challenging player." */
    FLOWMSG_TRY_OTHER_CARD = 16,   /* "Try again with a different card." */
    FLOWMSG_CARD_USED_UP = 17,     /* "This card is no longer valid." */
    FLOWMSG_CARD_INVALID = 18,     /* "This card is not valid." */
    FLOWMSG_DATA_CORRUPT = 19,     /* "Data may be corrupt." */
    FLOWMSG_READ_ERROR = 20,       /* "Card data load error." */
    FLOWMSG_CHECK_CARD_SIDE = 21,  /* "Check card position and try again." */
    FLOWMSG_OLD_GAME_CARD = 22,    /* JP: the previous game's cards cannot be used */
    FLOWMSG_CARD_NOT_PLAYABLE = 23, /* "This card cannot be used." */
    FLOWMSG_DATA_TRANSFERRED = 24, /* "Data transferred." */
    FLOWMSG_START_WITHOUT_CARD = 25, /* "Start game with out using card." */
    FLOWMSG_STAFF_GHOSTS = 26,     /* staff ghosts now appear */
    FLOWMSG_ERR_SAVE = 27,         /* "Please call an attendant. Data save failure." */
    FLOWMSG_ERR_JAM = 28,          /* "... Card jam." */
    FLOWMSG_ERR_PRINT = 29,        /* "... Card printing has failed." */
    FLOWMSG_ERR_WRITER = 30,       /* "... Card writer error." */
    FLOWMSG_ERR_LINK = 31          /* "... Please confirm card R/W connections." */
};

#endif /* GAME_FLOWPANELMSG_H */
