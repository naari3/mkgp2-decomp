#include "game/CardLoadShadowMatchPrivate.h"
#include "game/BootDispatcher.h"
extern "C" {
unsigned int OSGetTick(void);
#include "game/Sci2CardRW.h"

unsigned char CardSavedata_LoadShadow_TriggerUnused(void)
{
    /* Restore the saved fields, including both unlock flag arrays. */
    PlayerData *source = &g_backupData.card.player;
    g_playerData = *source;
    if (g_abortReceiptPending != 1) {
        g_cardSaveStartTick = OSGetTick();
        g_cardPrintErrorCode = CARDRW_PENDING;
        g_cardCmdBusy = 1;
        g_cardCmdResult = 0;
        g_cardCmdRetriesLeft = CARDCMD_RETRIES;
        if (!ServiceLatch_CheckTriggered()) {
            g_cardPrintErrorCode = CARDRW_OK;
        } else {
            g_cardEjected = 0;
            g_cardCmdStep = 0;
            g_cardRwSubState = CARDRWSUB_IDLE;
            card_rw_state_machine();
        }
    }
    return 1;
}
}
