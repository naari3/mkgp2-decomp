#include "game/types/BackupData.h"
#include "game/Sci2Card.h"
#include "game/Sci2Card_Status.h"
/* Backup.cpp defines these without parameters; this unit was compiled
 * passing &g_backupData (loaded into r3), so it keeps its own declarations */
extern void Backup_PublishShadowCopy(void *backup);
extern void Backup_PublishShadowCopy_Inline();

#include "game/Sci2CardRW.h"

#include "game/Sci2CardFailCode.h"

/* 0x80092B60: wait for the cleaning command; on success reset the cleaning
 * counter, otherwise record a failure code. */
unsigned char Sci2Card_WaitCleaningComplete(void)
{
    struct Sci2Card *card = Sci2Card_Singleton_Get();

    if (!Sci2Card_IsIdleOrExhausted(card)) {
        return 0;
    }
    if (Sci2Card_IsReplyOk(card) == 1) {
        g_cardPrintErrorCode = CARDRW_OK;
        g_backupData.card.printCount = 0;
        Backup_PublishShadowCopy(&g_backupData);
        Backup_PublishShadowCopy_Inline();
        g_cardCmdBusy = 0;
        g_cardPrintErrorCode = CARDRW_OK;
        g_cardReceiptRetry = 0;
        return 1;
    }
    Sci2Card_SetFailCode();
    return 1;
}
