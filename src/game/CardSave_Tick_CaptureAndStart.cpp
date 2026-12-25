/* Card save tick: captures g_playerData into the backup shadow and starts the save. */
#include "game/CardBackupCapture.h"

extern "C" {
/* SDK, C library and runtime prototypes: this unit cannot include the dolphin
 * or MSL headers (they clash with the game's Vec/Mtx types or are not on its
 * include path), and no shared game header declares these. */
unsigned int OSGetTick(void);
#include "game/BootDispatcher.h"
#include "game/Sci2CardRW.h"
#include "game/Backup.h"
typedef struct Sci2Card Sci2Card; /* game/types/Sci2Card.h */
#include "game/Sci2Card.h"

unsigned char CardSave_Tick_CaptureAndStart(void)
{
    if (!ServiceLatch_CheckTriggered()) {
        g_cardPrintErrorCode = CARDRW_OK;
        return 1;
    }
    if (card_rw_state_machine() == 1) {
        unsigned char result = 0;
        switch (g_cardPrintErrorCode) {
        case CARDRW_PENDING:
        case CARDRW_CARD_INSIDE:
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
            break;
        case CARDRW_OK:
        case CARDRW_CARD_USED_UP:
            g_playerData.update = 0;
            g_playerData.playsLeft = PLAYERDATA_CARD_PLAYS;
            CardBackup_Capture(&g_backupData.card, &g_playerData);
            card_backup();
            g_cardSaveStep = CARDSAVE_CLEANING;
            g_cardPrintErrorCode = CARDRW_PENDING;
            g_cardCmdBusy = 1;
            g_cardCmdResult = 0;
            g_cardCmdRetriesLeft = CARDCMD_RETRIES;
            g_cardCmdResult = Sci2Card_SendCmdCleaning(Sci2Card_Singleton_Get());
            g_cardCmdSubStep = CARDCMD_CLEANING;
            break;
        case CARDRW_CARD_EMPTY:
        case CARDRW_CARD_UNUSABLE:
        case CARDRW_ERR_EJECT_JAM:
        case CARDRW_ERR_LINK:
        default:
            result = 1;
            break;
        }
        return result;
    }
    return 0;
}
}
