#pragma inline_max_size(10000)
#include "game/CardLoadShadowMatchPrivate.h"
extern "C" {
extern unsigned char g_abortReceiptPending, g_cardCmdBusy, g_cardCmdResult, g_cardEjected;
extern unsigned int g_cardSaveStartTick;
extern int g_cardPrintErrorCode, g_cardCmdRetriesLeft, g_cardCmdStep, g_cardRwSubState;
unsigned int OSGetTick(void);
unsigned char ServiceLatch_CheckTriggered(void);
unsigned char card_rw_state_machine(void);

unsigned char CardSavedata_LoadShadow_TriggerUnused(void)
{
    /* Restore the saved fields, including both unlock flag arrays. */
    PlayerData *source = &g_backupData.player;
    g_playerData = *source;
    if (g_abortReceiptPending != 1) {
        g_cardSaveStartTick = OSGetTick();
        g_cardPrintErrorCode = 0;
        g_cardCmdBusy = 1;
        g_cardCmdResult = 0;
        g_cardCmdRetriesLeft = 5;
        if (!ServiceLatch_CheckTriggered()) {
            g_cardPrintErrorCode = 1;
        } else {
            g_cardEjected = 0;
            g_cardCmdStep = 0;
            g_cardRwSubState = 0;
            card_rw_state_machine();
        }
    }
    return 1;
}
}
