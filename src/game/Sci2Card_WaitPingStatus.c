#include "game/Sci2Card.h"
#include "game/Sci2Card_Status.h"

#include "game/Sci2CardRW.h"

#include "game/Sci2CardFailCode.h"

/* 0x80092948: wait for the ping reply; on success note whether a card is
 * inserted, otherwise record a failure code. */
unsigned char Sci2Card_WaitPingStatus(void)
{
    struct Sci2Card *card = Sci2Card_Singleton_Get();

    if (!Sci2Card_IsIdleOrExhausted(card)) {
        return 0;
    }
    if (Sci2Card_IsStatusOkNonTerm(card) == 1) {
        g_cardPrintErrorCode = CARDRW_OK;
        g_cardUnpackStatus = CARDREAD_NONE;
        if (Sci2Card_IsNoCard(card) == 1) {
            g_cardInReader = 0;
        } else if (Sci2Card_IsCardInside(card) == 1) {
            g_cardInReader = 1;
        }
        g_cardCmdBusy = 0;
        g_cardPrintErrorCode = CARDRW_OK;
        g_cardReceiptRetry = 0;
        return 1;
    }
    Sci2Card_SetFailCode();
    return 1;
}
