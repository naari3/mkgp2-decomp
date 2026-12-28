#ifndef GAME_CARDRWRESULT_H
#define GAME_CARDRWRESULT_H

/* g_cardPrintErrorCode: the outcome of the last card R/W command. The
 * texts are CardRW_ErrorDisplay's and the card printer checker's. */
enum CardRwResult {
    CARDRW_PENDING = 0,            /* not determined yet */
    CARDRW_OK = 1,
    CARDRW_CARD_EMPTY = 2,         /* CARD R/W CARD EMPTY (the reader reports status 3 '5') */
    CARDRW_CARD_USED_UP = 3,       /* read, but no plays left or an unfinished update */
    CARDRW_CARD_UNREADABLE = 4,    /* PlayerData_LoadFromCard refused the track data */
    CARDRW_CARD_UNUSABLE = 5,      /* THIS CARD CAN NOT BE USED */
    CARDRW_NO_CARD = 6,            /* ERROR : NO CARD */
    CARDRW_CARD_INSIDE = 7,        /* ERROR : IN CARD */
    CARDRW_ERR_EJECT_JAM = 100,    /* shown as E53 */
    CARDRW_ERR_LINK = 101,         /* E51 CARD R/W LINK ERROR */
    CARDRW_ERR_WRITE = 102,        /* E52 CARD R/W DATA WRITE ERROR */
    CARDRW_ERR_UNUSABLE_CARD = 103, /* THIS CARD CAN NOT BE USED (status 2 '1') */
    CARDRW_ERR_JAM = 104,          /* E53 CARD R/W CARD JAM ERROR */
    CARDRW_ERR_PRINTER = 105,      /* E54 CARD R/W PRINTER ERROR */
    CARDRW_ERR_SYSTEM = 106,       /* E55 CARD R/W SYSTEM ERROR */
    /* Nothing in the image stores it, but the readers handle it: shown as
     * E55 by the card flows, "ERROR : ???" by CardCreate_Page. */
    CARDRW_ERR_UNKNOWN = 255
};

/* g_cardUnpackStatus (Sci2Card_GetUnpackStatusCode): what the last card
 * read or write left in g_playerData. */
enum CardReadStatus {
    CARDREAD_NONE = 0,
    CARDREAD_NEW_CARD = 1,       /* a new card was written (card_save_trigger(0)) */
    CARDREAD_VALID = 2,          /* read, plays left and no unfinished update */
    CARDREAD_REWRITTEN = 4,      /* an existing card was rewritten (card_save_trigger(1)) */
    CARDREAD_NO_PLAYS = 5,       /* read, but no plays left: offer a renewal */
    CARDREAD_UPDATE_PENDING = 6  /* read, but its last update did not finish */
};

/* g_cardErrorAction, what the CardErr_Check* functions (MnCardSys.cpp)
 * tell the card screens to do after a command. */
enum CardErrAction {
    CARDACT_NONE = 0,             /* the command succeeded */
    CARDACT_UNREADABLE = 1,       /* CARDRW_CARD_UNREADABLE */
    CARDACT_UPDATE_PENDING = 2,   /* the card's last update did not finish */
    CARDACT_UNUSABLE_STATUS = 3,  /* CARDRW_ERR_UNUSABLE_CARD */
    CARDACT_UNUSABLE = 4,         /* CARDRW_CARD_UNUSABLE */
    CARDACT_CARD_EMPTY = 5,       /* the reader is out of cards (error code E01) */
    CARDACT_ERROR_LINK = 6,       /* E51 link error or E53 card jam */
    CARDACT_ERROR_DEVICE = 7,     /* E52 write, E54 printer or E55 system error */
    CARDACT_RETRY = 9             /* the command was sent again */
};

/* g_cardCmdSubStep (card_rw_get_substate): where a card command is. The
 * card screens show "Saving game data." for WRITE and PRINT and "Take
 * card." for the eject steps. */
enum CardCmdSubStep {
    CARDCMD_WRITE = 0,
    CARDCMD_PRINT = 1,            /* a line on the card face */
    CARDCMD_EJECT_START = 2,
    CARDCMD_EJECT = 3,            /* the eject is under way */
    CARDCMD_DISPENSE = 4,         /* a new card is dispensed */
    CARDCMD_DONE = 5
};

/* g_cardRwSubState (CardRW_GetSubState): the card coming out after a
 * write. The screens show "Your old card will be ejected." while EJECTING. */
enum CardRwSubState {
    CARDRWSUB_IDLE = 0,
    CARDRWSUB_EJECTING = 1,
    CARDRWSUB_EJECTED = 2
};

/* g_cardCmdRetriesLeft at the start of a card command: the link retries
 * before the command gives up. */
enum CardCmdRetries {
    CARDCMD_RETRIES = 5
};

/* g_cardSaveStep: which half of the card save CardSave_Tick runs. */
enum CardSaveStep {
    CARDSAVE_START = 0,   /* CardSave_Tick_CaptureAndStart: snapshot the player and start the write */
    CARDSAVE_DISPENSE = 1 /* CardSave_Tick_PollDispenseResult: dispense the new card, then stock the next */
};

/* g_cardFaceMode (the mode Sci2Card_PrintCardFace_StartFlow takes): which
 * lines of the card face to print. The face can be printed in parts:
 * the name when the card is registered, the stats if the game is aborted,
 * and the rest when the card is saved. g_cardFacePartAtSave holds the part
 * still to print at the save. */
enum CardFacePart {
    CARDFACE_HEADER = 0,  /* lines 0-1: the name */
    CARDFACE_BODY = 1,    /* lines 2-8: title, mileage, wins, items, ranks */
    CARDFACE_RECORDS = 2, /* line 9 */
    CARDFACE_FULL = 3     /* lines 0-9 */
};

/* The error number the card screens show as E51..E55 (g_cardErrorCode,
 * the card flow's errCode), and the caption texture shown with it. */
enum CardErrorNo {
    CARDERRNO_NONE = 0,
    CARDERRNO_CARD_EMPTY = 1, /* CARDRW_CARD_EMPTY (clCardErrCheck) */
    CARDERRNO_LINK = 51,    /* CARDRW_ERR_LINK */
    CARDERRNO_WRITE = 52,   /* CARDRW_ERR_WRITE */
    CARDERRNO_JAM = 53,     /* CARDRW_ERR_JAM, CARDRW_ERR_EJECT_JAM */
    CARDERRNO_PRINTER = 54, /* CARDRW_ERR_PRINTER */
    CARDERRNO_SYSTEM = 55   /* CARDRW_ERR_SYSTEM */
};
/* Sci2Card_ClassifyStatusToCode: the boot check's reading of the reader
 * status, CARDERRNO_* - 50 (the row of g_printerErrorLabels, plus one). */
enum PrinterStatusCode {
    PRINTERSTAT_OK = 0,
    PRINTERSTAT_LINK = 1,    /* retries used up: E51 */
    PRINTERSTAT_WRITE = 2,   /* E52 */
    PRINTERSTAT_JAM = 3,     /* E53 */
    PRINTERSTAT_PRINTER = 4, /* E54 */
    PRINTERSTAT_SYSTEM = 5   /* anything else: E55 */
};
enum CardErrorTex {
    CARDERRTEX_JAM = 0x9A,
    CARDERRTEX_LINK = 0x9B,
    CARDERRTEX_SYSTEM = 0x9C,
    CARDERRTEX_WRITE = 0x9D,
    CARDERRTEX_PRINTER = 0x9E,
    CARDERRTEX_CARD_EMPTY = 0x9F /* shown with no number */
};

#endif /* GAME_CARDRWRESULT_H */
