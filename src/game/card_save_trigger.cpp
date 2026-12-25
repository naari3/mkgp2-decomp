/*
 * Card save trigger, 0x80093C28..0x8009450C.
 * Snapshots g_playerData into the card shadow (inlined card_force_backup_now)
 * and either starts the read/write state machine or a cleaning cycle.
 */
#include "game/mapeffect/WeatherSystem.h"
extern "C" {
#include "game/types/PlayerData.h"

#include "game/CardBackupCapture.h"
#include "game/BootDispatcher.h"


extern int g_receiptPartAtSave;
/* SDK, C library and runtime prototypes: this unit cannot include the dolphin
 * or MSL headers (they clash with the game's Vec/Mtx types or are not on its
 * include path), and no shared game header declares these. */
unsigned int OSGetTick(void);
#include "game/Sci2CardRW.h"
#include "game/Backup.h"
typedef struct Sci2Card Sci2Card; /* game/types/Sci2Card.h */
#include "game/Sci2Card.h"
int rand(void);


static inline void CaptureSnapshot(void)
{
    CardBackup_Capture(&g_backupData.card, &g_playerData);
    card_backup();
}

static inline int OneIn(int n) { return (rand() % n == 0) ? 1 : 0; }

/* rewrite: 1 writes over the card in the reader (snapshot first, the card
 * marked as updating), 0 writes a new card. */
unsigned char card_save_trigger(unsigned char rewrite)
{
    Sci2Card *card;

    g_cardPrintErrorCode = CARDRW_PENDING;
    g_cardCmdBusy = 1;
    g_cardCmdResult = 0;
    g_cardCmdRetriesLeft = CARDCMD_RETRIES;
    if (!ServiceLatch_CheckTriggered()) {
        g_cardPrintErrorCode = CARDRW_OK;
        return 1;
    }
    card = Sci2Card_Singleton_Get();
    g_cardSaveRewrite = rewrite;
    g_cardSaveCleaning = 0;
    if (rewrite == 1) {
        CaptureSnapshot();
        g_playerData.update = 1;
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
        g_cardSaveStep = CARDSAVE_START;
        g_receiptSkipHeader = 1;
    } else {
        unsigned char goldTarai, goldKoura, goldBanana;
        g_cardCmdResult = Sci2Card_SendCmdCleaning(card);
        g_cardSaveStep = CARDSAVE_CLEANING;
        g_cardCmdSubStep = CARDCMD_CLEANING;
        g_receiptSkipHeader = 1;
        goldTarai = (bool)OneIn(20);
        goldKoura = (bool)OneIn(20);
        goldBanana = (bool)OneIn(20);
        if (goldTarai == 1 || goldKoura == 1 || goldBanana == 1) {
            SoundMgr_PlaySE(0xab);
        }
        g_playerData.GrantSpecialItems(goldTarai, goldKoura, goldBanana, 0);
        CaptureSnapshot();
    }
    g_receiptPartAtSave = RECEIPT_FULL;
    return 1;
}
}
