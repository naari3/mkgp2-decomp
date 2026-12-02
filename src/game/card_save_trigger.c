/*
 * Card save trigger, 0x80093C28..0x8009450C.
 * Snapshots g_playerData into the card shadow (inlined card_force_backup_now)
 * and either starts the read/write state machine or a cleaning cycle.
 */
#pragma inline_max_size(10000)
#pragma cplusplus on
#pragma exceptions on
#pragma use_lmw_stmw on
extern "C" {
#include "game/types/PlayerData.h"

#include "game/types/BackupData.h"
extern PlayerData g_playerData;
extern BackupData g_backupData;


extern unsigned char g_cardCmdBusy, g_cardCmdResult, g_cardSaveMode, g_cardSaveCleaning;
extern unsigned char g_abortReceiptPending, g_cardEjected, lbl_806CF0D4;
extern unsigned int g_cardSaveStartTick;
extern int g_cardPrintErrorCode, g_cardCmdRetriesLeft, g_cardCmdStep, g_cardRwSubState;
extern int lbl_806D124C, g_cardCmdSubStep, g_receiptErrorSource;
unsigned int OSGetTick(void);
unsigned char ServiceLatch_CheckTriggered(void);
unsigned char card_rw_state_machine(void);
void card_backup(void);
void *Sci2Card_Singleton_Get(void);
unsigned char Sci2Card_SendCmdCleaning(void *card);
int rand(void);
void SoundMgr_PlaySE(int id);
void PlayerData_GrantSpecialItems(PlayerData *pd, unsigned char a, unsigned char b, unsigned char c, int d);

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
    void *card;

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
        lbl_806D124C = 0;
        lbl_806CF0D4 = 1;
    } else {
        unsigned char a, b, c;
        g_cardCmdResult = Sci2Card_SendCmdCleaning(card);
        lbl_806D124C = 1;
        g_cardCmdSubStep = 4;
        lbl_806CF0D4 = 1;
        a = (bool)OneIn(20);
        b = (bool)OneIn(20);
        c = (bool)OneIn(20);
        if (a == 1 || b == 1 || c == 1) {
            SoundMgr_PlaySE(0xab);
        }
        PlayerData_GrantSpecialItems(&g_playerData, a, b, c, 0);
        CaptureSnapshot();
    }
    g_receiptErrorSource = 3;
    return 1;
}
}
#pragma use_lmw_stmw reset
#pragma exceptions reset
#pragma cplusplus reset
