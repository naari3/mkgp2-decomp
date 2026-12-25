typedef struct Sci2Card Sci2Card; /* game/types/Sci2Card.h */
#include "game/Sci2Card.h"
extern unsigned char Sci2Card_SendCmdReset(Sci2Card *self);

#include "game/Sci2CardRW.h"

/* 0x80092D04: start a reset command and remember whether it was sent. */
unsigned char Sci2Card_BeginReset(void)
{
    g_cardPrintErrorCode = CARDRW_PENDING;
    g_cardCmdBusy = 1;
    g_cardCmdResult = 0;
    g_cardCmdRetriesLeft = CARDCMD_RETRIES;
    g_cardCmdResult = Sci2Card_SendCmdReset(Sci2Card_Singleton_Get());
    return g_cardCmdResult;
}
