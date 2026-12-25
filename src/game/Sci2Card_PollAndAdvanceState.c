#include "game/Sci2Card_PollAndAdvanceState.h"
#include "game/Sci2CardReceipt.h"
#include "game/types/PlayerData.h"


/* 0x80091FD4: drive the receipt print job: start it on the first tick, then
 * poll the printer and emit receipt lines until the job is finished. */
void Sci2Card_PollAndAdvanceState(void)
{
    if (ServiceLatch_CheckTriggered() && g_abortReceiptPending != 0) {
        if (++g_abortReceiptStep == 1) {
            Receipt_StartFlow(RECEIPT_BODY, 0, 0);
        } else if (g_abortReceiptStep > 1) {
            if (Receipt_PollState() == 1) {
                if (g_cardPrintErrorCode == CARDRW_OK) {
                    g_receiptPartAtSave = RECEIPT_RECORDS;
                }
                g_abortReceiptStep = -1;
                g_abortReceiptPending = 0;
                if (g_cardUnpackStatus != CARDREAD_NO_PLAYS && g_playerData.cardState == CARDVER_CURRENT) {
                    g_registerReceiptStep = 0;
                    g_registerReceiptPending = 1;
                }
            }
        }
    }
}
