typedef struct Sci2Card Sci2Card; /* game/types/Sci2Card.h */
#include "game/Sci2Card.h"

#include "game/Sci2CardRW.h"
#include "game/Sci2Card_BeginCleaning.h"

/* 0x80092F04: start a cleaning command and remember whether it was sent. */
unsigned char Sci2Card_BeginCleaning(void)
{
    g_cardPrintErrorCode = CARDRW_PENDING;
    g_cardCmdBusy = 1;
    g_cardCmdResult = 0;
    g_cardCmdRetriesLeft = CARDCMD_RETRIES;
    g_cardCmdResult = Sci2Card_SendCmdCleaning(Sci2Card_Singleton_Get());
    return g_cardCmdResult;
}
