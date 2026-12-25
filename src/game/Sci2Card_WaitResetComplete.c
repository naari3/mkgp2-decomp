#include "game/Sci2Card.h"
#include "game/Sci2Card_Status.h"
/* Backup.cpp defines it without parameters; this unit was compiled passing
 * &g_backupData (loaded into r3), so it keeps an unprototyped declaration */
extern void Backup_PublishShadowCopy_Inline();

#include "game/Sci2CardRW.h"
#include "game/Sci2Card_WaitResetComplete.h"
#include "game/types/BackupData.h"

#include "game/Sci2CardFailCode.h"

/* 0x80092D4C: wait for the reset command; on success clear the card state,
 * otherwise flag the error and record a failure code. */
unsigned char Sci2Card_WaitResetComplete(void)
{
    struct Sci2Card *card = Sci2Card_Singleton_Get();

    if (!Sci2Card_IsIdleOrExhausted(card)) {
        return 0;
    }
    if (Sci2Card_IsReplyOk(card) == 1) {
        g_cardUnpackStatus = CARDREAD_NONE;
        g_cardInReader = 1;
        g_cardCmdBusy = 0;
        g_cardPrintErrorCode = CARDRW_OK;
        g_cardReceiptRetry = 0;
        g_cardReceiptTestFlag = 0;
        g_backupData.card.receiptTest = 0;
        Backup_PublishShadowCopy_Inline(&g_backupData);
        return 1;
    }
    g_cardReceiptTestFlag = 1;
    g_backupData.card.receiptTest = 1;
    Backup_PublishShadowCopy_Inline(&g_backupData);
    Sci2Card_SetFailCode();
    return 1;
}
