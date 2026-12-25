#ifndef GAME_SCI2CARDRW_H
#define GAME_SCI2CARDRW_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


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
    CARDRW_ERR_SYSTEM = 106        /* E55 CARD R/W SYSTEM ERROR */
};

#ifdef __cplusplus
extern "C" {
#endif

int Sci2Card_GetPrintErrorCode(void);
unsigned char Sci2Card_GetReceiptTestFlag(void);
int Sci2Card_GetUnpackStatusCode(void);
unsigned char Sci2Card_IsCardInReader(void);
void Sci2Card_ResetRetryAndStatus(void);
unsigned char card_cleaning_state_machine(void);
unsigned char card_eject_init(void);
unsigned char card_eject_state_machine(void);
unsigned char card_ping_state_machine(void);
unsigned char card_read_tick(void);
int card_rw_get_substate(void);
unsigned char card_rw_kick_state_machine(void);
unsigned char card_rw_state_machine(void);
unsigned char card_rw_state_machine_short(void);
unsigned char card_send_cleaning_cmd_init(void);
unsigned char card_send_ping_cmd_init(void);
unsigned char card_send_read_cmd_init(void);

#ifdef __cplusplus
}
#endif

/* Data of this unit that other units use (tools/data_header.py, from the
 * users' own declarations). */
#ifdef __cplusplus
extern "C" {
#endif
extern unsigned char g_cardCmdBusy;
extern unsigned char g_cardReceiptRetry;
#ifndef SCI2CARDRW_OWNER /* the users' view; Sci2Card_BuildRetryReceiptLine.c defines it as a Stopwatch (its m_start word) */
extern unsigned int g_cardSaveStartTick;
#endif
extern int g_printFontPage;
#ifdef __cplusplus
}
#endif

/* Data of this unit that other units use (tools/data_header.py, from the
 * users' own declarations). */
#ifdef __cplusplus
extern "C" {
#endif
extern unsigned char g_cardCmdResult;
extern int g_cardCmdRetriesLeft;
extern int g_cardCmdStep;
extern unsigned char g_cardInReader;
extern int g_cardPrintErrorCode;
extern unsigned char g_cardReceiptTestFlag;
extern int g_cardUnpackStatus;
extern int g_cardRwSubState;
extern unsigned char g_cardEjected;
extern unsigned char g_abortReceiptPending;
extern int g_cardSaveStep;
extern int g_cardCmdSubStep;
extern unsigned char g_cardSaveMode;
extern unsigned char g_cardSaveCleaning;
extern unsigned char g_receiptSkipHeader;
#ifdef __cplusplus
}
#endif

#endif /* GAME_SCI2CARDRW_H */
