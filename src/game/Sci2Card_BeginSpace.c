#include "game/Sci2Card.h"
#include "game/Sci2Card_Status.h"

#include "game/Sci2CardRW.h"

/* 0x80092B18: start a space command and remember whether it was sent. */
unsigned char Sci2Card_BeginSpace(void)
{
    g_cardPrintErrorCode = CARDRW_PENDING;
    g_cardCmdBusy = 1;
    g_cardCmdResult = 0;
    g_cardCmdRetriesLeft = CARDCMD_RETRIES;
    g_cardCmdResult = Sci2Card_SendCmdSpace(Sci2Card_Singleton_Get());
    return g_cardCmdResult;
}
