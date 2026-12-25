#include "game/BootDispatcher.h"

extern int g_receiptPartAtSave;
#include "game/Sci2CardRW.h"
#include "game/CardPrintJob_KickFontTransfer.h"

static inline void CardPrintJob_ResetCommand(void)
{
    g_cardPrintErrorCode = CARDRW_PENDING;
    g_cardCmdBusy = 1;
    g_cardCmdResult = 0;
    g_cardCmdRetriesLeft = CARDCMD_RETRIES;
}

/* 0x800948D4: start the font transfer of a print job. */
unsigned char CardPrintJob_KickFontTransfer(void)
{
    if (!ServiceLatch_CheckTriggered()) {
        CardPrintJob_ResetCommand();
        g_cardPrintErrorCode = CARDRW_OK;
        return 1;
    }
    g_receiptPartAtSave = RECEIPT_FULL;
    CardPrintJob_ResetCommand();
    g_cardCmdStep = 0;
    g_printFontPage = 0;
    return 1;
}
