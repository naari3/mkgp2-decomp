#include "game/Sci2CardReceipt.h"

/* 0x80094950: poll the receipt printer; returns 1 once the job is over. */
unsigned char Sci2Card_PrintReceipt_PollState(void)
{
    void *card;
    unsigned char status3;
    unsigned char status2;
    unsigned char status1;

    if (!ServiceLatch_CheckTriggered()) {
        g_cardPrintErrorCode = CARDRW_OK;
        return 1;
    }
    if (g_cardPrintErrorCode != CARDRW_PENDING) {
        return 1;
    }
    card = Sci2Card_Singleton_Get();
    Sci2Card_GetResponseStatus(Sci2Card_Singleton_Get(), &status1, &status2, &status3);
    if (Sci2Card_IsIdleOrExhausted(card) == 1) {
        if (!Sci2Card_IsReplyOk(card)) {
            Sci2Card_SetFailCode();
            return 1;
        }
        if (Sci2Card_IsCommandDone(card) == 1) {
            if (Receipt_Advance() == 1) {
                g_cardCmdBusy = 0;
                g_cardPrintErrorCode = CARDRW_OK;
                g_cardReceiptRetry = 0;
                return 1;
            }
        }
    }
    return 0;
}

/* 0x80094BCC: start a receipt print job of the given mode. */
unsigned char Sci2Card_PrintReceipt_StartFlow(int mode, unsigned char header, unsigned char retry)
{
    g_cardReceiptRetry = retry;
    if (!ServiceLatch_CheckTriggered()) {
        g_cardCmdBusy = 1;
        g_cardCmdResult = 0;
        g_cardCmdRetriesLeft = CARDCMD_RETRIES;
        g_cardPrintErrorCode = CARDRW_OK;
        return 1;
    }
    g_cardReceiptMode = mode;
    g_cardPrintErrorCode = CARDRW_PENDING;
    g_cardCmdBusy = 1;
    g_cardCmdResult = 0;
    g_cardCmdRetriesLeft = CARDCMD_RETRIES;
    g_cardReceiptLine = 0;
    g_receiptHighlightLine = 0;
    Sci2Card_Singleton_Get();
    if (g_cardReceiptMode == RECEIPT_HEADER || g_cardReceiptMode == RECEIPT_FULL) {
        if (header == 1) {
            Receipt_BuildLine(-3);
        } else {
            Receipt_BuildLine(0);
        }
    } else {
        g_cardReceiptLine = g_cardReceiptMode == RECEIPT_RECORDS ? 9 : 2;
        if (Receipt_Advance() == 1) {
            return 1;
        }
    }
    return 1;
}
