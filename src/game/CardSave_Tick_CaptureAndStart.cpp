/* Card save tick: captures g_playerData into the backup shadow and starts the save. */
extern "C" {
#pragma pack(push, 1)
/* PlayerData::cupRank occupies six words at 0x1BA. */
#include "game/types/CardPackedWords.h"
#pragma pack(pop)

struct CardStatsHead {
    unsigned int word000, word004, word008;
    unsigned char volume;
    unsigned char lastGetItem;
    unsigned short wins;
    unsigned short losses;
    unsigned int raceTime;
    unsigned char cup;
    unsigned char longRound;
    unsigned char reverse;
    unsigned int ccClass, character, kart, word028, word02C;
    unsigned int word030, word034, word038, word03C;
    unsigned int word040, word044, word048, word04C, word050;
    unsigned int word054, word058, word05C, word060, word064;
};
struct CardStatsRecordsA {
    unsigned int word068, word06C, word070, word074, word078, word07C, word080, word084;
};
struct CardStatsRecordsB {
    unsigned int word088, word08C, word090, word094, word098, word09C, word0A0, word0A4;
};
struct CardStatsRecords {
    CardStatsRecordsA a;
    CardStatsRecordsB b;
};
struct CardPlayerStats {
    CardStatsHead head;
    CardStatsRecords records;
};
struct CardUnlockFlags { unsigned char data[0x79]; };
struct CardExtraFlags { unsigned char data[0x69]; };
struct CardPlayerInventory {
    unsigned int selected0; /* PlayerData::selected, ITEMPACK-1 */
    unsigned int selected1, selected2;
    unsigned char playsLeft, update, missGp, title, titleParam;
    unsigned char camera, live, volumeFlag, locTestCard;
    unsigned int country;
    unsigned char allItems;
    unsigned int playCount;
    unsigned char special, titleName;
    unsigned int coinMilage;
    unsigned char variant, kartVariant;
    struct CardPackedWords cupRank;
    unsigned int lastClearCupClass;
    unsigned char lastClearCupUra, cardState, streak;
};
struct CardPlayerSnapshot {
    CardPlayerStats stats;
    CardUnlockFlags unlockFlags;
    CardExtraFlags extraFlags;
    CardPlayerInventory inventory;

    CardPlayerSnapshot &operator=(const CardPlayerSnapshot &other) {
        stats.head = other.stats.head;
        stats.records = other.stats.records;
        unlockFlags = other.unlockFlags;
        extraFlags = other.extraFlags;
        inventory = other.inventory;
        return *this;
    }
};
struct CardBackupSnapshot {
    unsigned char prefix000[0x64];
    unsigned char captured;
    unsigned char prefix065[0x90 - 0x65];
    struct CardPlayerSnapshot player;
    int receiptCount;
};
typedef char CheckSnapshotSize[sizeof(struct CardPlayerSnapshot) == 0x1DC ? 1 : -1];
typedef char CheckPackedSize[sizeof(struct CardPackedWords) == 0x18 ? 1 : -1];
extern struct CardPlayerSnapshot g_playerData;
extern struct CardBackupSnapshot g_backupData;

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
            {
                /* fakematch (hand): the snapshot copy is written in the pieces the target's
                 * code shows. `dst` is derived from &captured in two steps so that it stays a
                 * register of its own (`addi r31, r28, 0x90`), and the records go through four
                 * half pointers so that the code generator starts its third block exactly at
                 * the first record word (docs/regalloc_patterns.md 126).
                 * natural: g_backupData.captured = 1; g_backupData.player = g_playerData; */
                CardBackupSnapshot *bk = &g_backupData;
                CardPlayerSnapshot *dst;
                g_playerData.inventory.update = 0;
                g_playerData.inventory.playsLeft = 50; /* PLAYERDATA_CARD_PLAYS */
                dst = (CardPlayerSnapshot *)((char *)&bk->captured + 0x2C);
                bk->captured = 1;
                {
                    CardStatsRecordsA *da = &dst->stats.records.a;
                    CardStatsRecordsB *db = &dst->stats.records.b;
                    CardPlayerInventory *di = &dst->inventory;
                    const CardStatsRecordsA *sa = &g_playerData.stats.records.a;
                    const CardStatsRecordsB *sb = &g_playerData.stats.records.b;
                    bk->player.stats.head = g_playerData.stats.head;
                    *da = *sa;
                    *db = *sb;
                    dst->unlockFlags = g_playerData.unlockFlags;
                    dst->extraFlags = g_playerData.extraFlags;
                    *di = g_playerData.inventory;
                }
            }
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
