#include "game/types/c_region.h"
C_REGION_BEGIN
/* Card save tick: captures g_playerData into the backup shadow and starts the save. */
C_REGION_END
#pragma cplusplus on
#pragma exceptions on
extern "C" {
#pragma use_lmw_stmw on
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
struct CardBytes121 { unsigned char data[0x69]; };
struct CardPlayerInventory {
    unsigned int unlockIdx;
    unsigned int word190, word194;
    unsigned char playsLeft, update, missGp, title, titleParam;
    unsigned char camera, live, volumeFlag, legacyCard;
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
    CardBytes121 bytes121;
    CardPlayerInventory inventory;

    CardPlayerSnapshot &operator=(const CardPlayerSnapshot &other) {
        stats.head = other.stats.head;
        stats.records = other.stats.records;
        unlockFlags = other.unlockFlags;
        bytes121 = other.bytes121;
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

extern unsigned char g_abortReceiptPending, g_cardCmdBusy, g_cardCmdResult, g_cardEjected;
extern unsigned int g_cardSaveStartTick;
extern int g_cardPrintErrorCode, g_cardCmdRetriesLeft, g_cardCmdStep, g_cardRwSubState;
extern int g_cardSaveStep, g_cardCmdSubStep;
unsigned int OSGetTick(void);
unsigned char ServiceLatch_CheckTriggered(void);
unsigned char card_rw_state_machine(void);
void card_backup(void);
void *Sci2Card_Singleton_Get(void);
unsigned char Sci2Card_SendCmdCleaning(void *);

unsigned char CardSave_Tick_CaptureAndStart(void)
{
    if (!ServiceLatch_CheckTriggered()) {
        g_cardPrintErrorCode = 1;
        return 1;
    }
    if (card_rw_state_machine() == 1) {
        unsigned char result = 0;
        switch (g_cardPrintErrorCode) {
        case 0:
        case 7:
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
            break;
        case 1:
        case 3:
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
                g_playerData.inventory.playsLeft = 50;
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
                    dst->bytes121 = g_playerData.bytes121;
                    *di = g_playerData.inventory;
                }
            }
            card_backup();
            g_cardSaveStep = 1;
            g_cardPrintErrorCode = 0;
            g_cardCmdBusy = 1;
            g_cardCmdResult = 0;
            g_cardCmdRetriesLeft = 5;
            g_cardCmdResult = Sci2Card_SendCmdCleaning(Sci2Card_Singleton_Get());
            g_cardCmdSubStep = 4;
            break;
        case 2:
        case 5:
        case 100:
        case 101:
        default:
            result = 1;
            break;
        }
        return result;
    }
    return 0;
}
}
