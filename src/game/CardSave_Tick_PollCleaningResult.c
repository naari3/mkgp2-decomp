#include "game/Sci2CardReceipt.h"

extern unsigned char Sci2Card_SendCmdCleaning(void *card);
extern void Sci2Card_ResetRetryCount(void *card);
extern void Backup_PublishShadowCopy_Inline(void);
extern int g_cardCmdSubStep;
extern unsigned char g_cardInReader;
extern unsigned char g_cardSaveMode;
extern unsigned char g_cardReceiptTestFlag;
extern unsigned char g_cardSaveCleaning;
#include "game/types/BackupData.h"
extern BackupData g_backupData;

static inline void Cleaning_MarkFailed(void)
{
    g_cardReceiptTestFlag = 1;
    g_backupData.b270 = 1;
    Backup_PublishShadowCopy_Inline();
}

#pragma exceptions on
int CardSave_Tick_PollCleaningResult(void)
{
    void *card;
    unsigned char status3;
    unsigned char status2;
    unsigned char status1;

    if (!ServiceLatch_CheckTriggered()) {
        g_cardPrintErrorCode = 1;
        return 1;
    }
    card = Sci2Card_Singleton_Get();
    if (g_cardPrintErrorCode != 0) {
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
    if (!Sci2Card_IsStatusOkNonTerm(card)) {
        if (g_cardSaveCleaning == 0) {
            Sci2Card_SetFailCode();
            if (g_cardPrintErrorCode == 2) {
                Cleaning_MarkFailed();
            }
        } else {
            if (Sci2Card_IsStatus3Five(card) == 1) {
                Cleaning_MarkFailed();
            }
            Sci2Card_ResetRetryCount(card);
            g_cardCmdBusy = 0;
            g_cardPrintErrorCode = 1;
            g_cardReceiptRetry = 0;
        }
        g_cardCmdSubStep = 5;
        return 1;
    }
    if (Sci2Card_IsStatus3Zero(card) == 1) {
        g_cardCmdBusy = 0;
        g_cardPrintErrorCode = 1;
        g_cardReceiptRetry = 0;
        if (g_cardSaveCleaning == 1) {
            return 1;
        }
        g_cardInReader = 1;
        g_cardUnpackStatus = g_cardSaveMode == 1 ? 4 : 1;
        g_cardSaveMode = 0;
        g_cardCmdResult = Sci2Card_SendCmdCleaning(card);
        g_cardSaveCleaning = 1;
        g_cardPrintErrorCode = 0;
        if (ServiceLatch_CheckTriggered()) {
            g_registerReceiptPending = 1;
        }
        g_registerReceiptStep = 0;
    }
    return 0;
}
#pragma exceptions reset
