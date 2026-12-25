/*
 * Card save trigger, 0x80093C28..0x8009450C.
 * Snapshots g_playerData into the card shadow (inlined card_force_backup_now)
 * and either starts the read/write state machine or a cleaning cycle.
 */
#include "game/mapeffect/WeatherSystem.h"
extern "C" {
#include "game/types/PlayerData.h"

#include "game/types/BackupData.h"
#include "game/BootDispatcher.h"
extern PlayerData g_playerData;
extern BackupData g_backupData;


extern unsigned char g_cardCmdBusy, g_cardCmdResult, g_cardSaveMode, g_cardSaveCleaning;
extern unsigned char g_abortReceiptPending, g_cardEjected, g_receiptSkipHeader;
extern int g_cardPrintErrorCode, g_cardCmdRetriesLeft, g_cardCmdStep, g_cardRwSubState;
extern int g_cardSaveStep, g_cardCmdSubStep, g_receiptErrorSource;
unsigned int OSGetTick(void);
#include "game/Sci2CardRW.h"
#include "game/Backup.h"
typedef struct Sci2Card Sci2Card; /* game/types/Sci2Card.h */
#include "game/Sci2Card.h"
int rand(void);


static inline void CaptureSnapshot(void)
{
    PlayerData *dst = &g_backupData.player;
    g_backupData.captured = 1;
    *dst = g_playerData;
    card_backup();
}

static inline int OneIn(int n) { return (rand() % n == 0) ? 1 : 0; }

unsigned char card_save_trigger(unsigned char mode)
{
    Sci2Card *card;

    g_cardPrintErrorCode = 0;
    g_cardCmdBusy = 1;
    g_cardCmdResult = 0;
    g_cardCmdRetriesLeft = 5;
    if (!ServiceLatch_CheckTriggered()) {
        g_cardPrintErrorCode = 1;
        return 1;
    }
    card = Sci2Card_Singleton_Get();
    g_cardSaveMode = mode;
    g_cardSaveCleaning = 0;
    if (mode == 1) {
        CaptureSnapshot();
        g_playerData.update = 1;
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
        g_cardSaveStep = 0;
        g_receiptSkipHeader = 1;
    } else {
        unsigned char goldTarai, goldKoura, goldBanana;
        g_cardCmdResult = Sci2Card_SendCmdCleaning(card);
        g_cardSaveStep = 1;
        g_cardCmdSubStep = 4;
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
    g_receiptErrorSource = 3;
    return 1;
}
}
