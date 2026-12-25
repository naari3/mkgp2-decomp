#ifndef GAME_SCI2CARDFAILCODE_H
#define GAME_SCI2CARDFAILCODE_H
/* The card session ticks and the receipt flow inline this when the reader
 * reports a failure. */
#include "game/Sci2Card_Status.h"
#include "game/Sci2CardRW.h"

extern struct Sci2Card *Sci2Card_Singleton_Get(void);
extern int g_cardPrintErrorCode;

/* Map the card's failure status to an error code (0 = not determined). */
static inline void Sci2Card_SetFailCode(void)
{
    struct Sci2Card *card = Sci2Card_Singleton_Get();
    unsigned char status1;
    unsigned char status2;
    unsigned char status3;

    g_cardPrintErrorCode = CARDRW_PENDING;
    if (Sci2Card_IsCardEmpty(card) == 1) {
        g_cardPrintErrorCode = CARDRW_CARD_EMPTY;
    }
    if (Sci2Card_IsRetryExhausted(card) == 1) {
        g_cardPrintErrorCode = CARDRW_ERR_LINK;
    }
    if (Sci2Card_IsWriteError(card) == 1) {
        g_cardPrintErrorCode = CARDRW_ERR_WRITE;
    }
    if (Sci2Card_IsCardUnusable(card) == 1) {
        g_cardPrintErrorCode = CARDRW_ERR_UNUSABLE_CARD;
    }
    if (Sci2Card_IsCardJam(card) == 1) {
        g_cardPrintErrorCode = CARDRW_ERR_JAM;
    }
    if (Sci2Card_IsPrinterError(card) == 1) {
        g_cardPrintErrorCode = CARDRW_ERR_PRINTER;
    }
    if (Sci2Card_IsSystemError(card) == 1) {
        g_cardPrintErrorCode = CARDRW_ERR_SYSTEM;
    }
    if (g_cardPrintErrorCode == CARDRW_PENDING) {
        Sci2Card_GetResponseStatus(card, &status1, &status2, &status3);
        if (status3 == 50) {
            g_cardPrintErrorCode = CARDRW_ERR_EJECT_JAM;
        } else {
            g_cardPrintErrorCode = CARDRW_OK;
        }
    }
}

#endif
