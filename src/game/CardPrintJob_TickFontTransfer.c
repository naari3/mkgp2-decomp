#include "game/Sci2CardReceipt.h"

extern void *CardPrintJob_GetFontPagePayload(int page);
#include "game/Sci2Card_Status.h"
extern unsigned char Sci2Card_SendCmdPrint(struct Sci2Card *card, int page, void *payload);
/* SDK, C library and runtime prototypes: this unit cannot include the dolphin
 * or MSL headers (they clash with the game's Vec/Mtx types or are not on its
 * include path), and no shared game header declares these. */
extern unsigned int OSGetTick(void);

#include "game/Sci2CardRW.h"
#include "game/CardPrintJob_TickFontTransfer.h"
extern unsigned int g_cardFontTransferStartTick;

/* 0x8009450C: send the receipt font to the printer one page at a time. */
unsigned char CardPrintJob_TickFontTransfer(void)
{
    void *card;
    void *payload;

    if (!ServiceLatch_CheckTriggered()) {
        g_cardPrintErrorCode = CARDRW_OK;
        return 1;
    }
    if (g_cardPrintErrorCode != CARDRW_PENDING) {
        return 1;
    }
    card = Sci2Card_Singleton_Get();
    payload = CardPrintJob_GetFontPagePayload(g_printFontPage);
    switch (g_cardCmdStep) {
    case 0:
        Sci2Card_SendCmdRetry(card, 0);
        g_cardCmdStep++;
        break;
    case 1:
        if (!Sci2Card_IsIdleOrExhausted(card)) {
            return 0;
        }
        if (Sci2Card_IsReplyOk(card) == 1) {
            g_cardCmdStep++;
            break;
        }
        Sci2Card_SetFailCode();
        return 1;
    case 2:
        if (payload == 0) {
            g_cardCmdBusy = 0;
            g_cardPrintErrorCode = CARDRW_OK;
            g_cardReceiptRetry = 0;
            return 1;
        }
        g_cardFontTransferStartTick = OSGetTick();
        Sci2Card_SendCmdPrint(card, g_printFontPage + 1, payload);
        g_cardCmdStep++;
        break;
    case 3:
        if (Sci2Card_IsIdleOrExhausted(card) == 1) {
            if (!Sci2Card_IsReplyOk(card)) {
                Sci2Card_SetFailCode();
                return 1;
            }
            if (Sci2Card_IsCommandDone(card) == 1) {
                g_printFontPage++;
            }
            g_cardCmdStep = 2;
        }
        break;
    }
    return 0;
}
