#include "game/Sci2CardReceipt.h"

#include "game/Sci2Card.h"
#include "game/Sci2Card_Status.h"
#include "game/Backup.h"
#include "game/Sci2CardRW.h"
#include "game/types/BackupData.h"

static inline void Cleaning_MarkFailed(void)
{
    g_cardReceiptTestFlag = 1;
    g_backupData.card.receiptTest = 1;
    Backup_PublishShadowCopy_Inline();
}

int CardSave_Tick_PollCleaningResult(void)
{
    void *card;
    unsigned char status3;
    unsigned char status2;
    unsigned char status1;

    if (!ServiceLatch_CheckTriggered()) {
        g_cardPrintErrorCode = CARDRW_OK;
        return 1;
    }
    card = Sci2Card_Singleton_Get();
    if (g_cardPrintErrorCode != CARDRW_PENDING) {
        return 1;
    }
    if (g_cardCmdResult == 0) {
        g_cardCmdResult = Sci2Card_SendCmdCleaning(card);
        return 0;
    }
    if (!Sci2Card_IsIdleOrExhausted(card)) {
        return 0;
    }
    Sci2Card_GetResponseStatus(Sci2Card_Singleton_Get(), &status1, &status2, &status3);
    if (!Sci2Card_IsReplyOk(card)) {
        if (g_cardSaveCleaning == 0) {
            Sci2Card_SetFailCode();
            if (g_cardPrintErrorCode == CARDRW_CARD_EMPTY) {
                Cleaning_MarkFailed();
            }
        } else {
            if (Sci2Card_IsCardEmpty(card) == 1) {
                Cleaning_MarkFailed();
            }
            Sci2Card_ResetRetryCount(card);
            g_cardCmdBusy = 0;
            g_cardPrintErrorCode = CARDRW_OK;
            g_cardReceiptRetry = 0;
        }
        g_cardCmdSubStep = CARDCMD_DONE;
        return 1;
    }
    if (Sci2Card_IsCommandDone(card) == 1) {
        g_cardCmdBusy = 0;
        g_cardPrintErrorCode = CARDRW_OK;
        g_cardReceiptRetry = 0;
        if (g_cardSaveCleaning == 1) {
            return 1;
        }
        g_cardInReader = 1;
        g_cardUnpackStatus = g_cardSaveRewrite == 1 ? (int)CARDREAD_REWRITTEN : (int)CARDREAD_NEW_CARD;
        g_cardSaveRewrite = 0;
        g_cardCmdResult = Sci2Card_SendCmdCleaning(card);
        g_cardSaveCleaning = 1;
        g_cardPrintErrorCode = CARDRW_PENDING;
        if (ServiceLatch_CheckTriggered()) {
            g_registerReceiptPending = 1;
        }
        g_registerReceiptStep = 0;
    }
    return 0;
}
