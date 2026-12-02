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
#pragma pack(push, 1)
/* PlayerData::cupRank occupies six words at 0x1BA. */
struct CardPackedWords {
    unsigned int word1BA, word1BE, word1C2, word1C6, word1CA, word1CE;
};
#pragma pack(pop)

/* fakematch (hand): the 0xA8 bytes of statistics are one flat struct that is
 * read through a const pointer (`T *const`), and the rest of the snapshot is assigned
 * member by member. A flat struct is copied field by field (a struct of
 * structs is copied as words), and the const pointer lets MWCC load all
 * 42 fields before `captured` and the destination are stored.
 * natural: lbl_80598A60.player = g_playerData; */
struct CardPlayerStats {
    unsigned int word000, word004, word008;
    unsigned char byte00C;
    unsigned char byte00D;
    unsigned short half00E;
    unsigned short half010;
    unsigned int word014;
    unsigned char byte018;
    unsigned char byte019;
    unsigned char byte01A;
    unsigned int word01C, word020, word024, word028, word02C;
    unsigned int word030, word034, word038, word03C;
    unsigned int word040, word044, word048, word04C, word050;
    unsigned int word054, word058, word05C, word060, word064;
    unsigned int word068, word06C, word070, word074, word078;
    unsigned int word07C, word080, word084, word088, word08C;
    unsigned int word090, word094, word098, word09C, word0A0;
    unsigned int word0A4;
};
struct CardUnlockFlags { unsigned char data[0x79]; };
struct CardBytes121 { unsigned char data[0x69]; };
struct CardPlayerInventory {
    unsigned int unlockIdx;
    unsigned int word190, word194;
    unsigned char byte198, byte199, byte19A, byte19B, byte19C;
    unsigned char byte19D, byte19E, byte19F, byte1A0;
    unsigned int word1A4;
    unsigned char byte1A8;
    unsigned int word1AC;
    unsigned char byte1B0, byte1B1;
    unsigned int word1B4;
    unsigned char byte1B8, byte1B9;
    struct CardPackedWords words1BA;
    unsigned int word1D4;
    unsigned char byte1D8, byte1D9, byte1DA;
};
struct CardPlayerSnapshot {
    CardPlayerStats stats;
    CardUnlockFlags unlockFlags;
    CardBytes121 bytes121;
    CardPlayerInventory inventory;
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
extern struct CardBackupSnapshot lbl_80598A60;


extern unsigned char lbl_806D122A, g_cardCmdResult, lbl_806D1225, lbl_806D1248;
extern unsigned char lbl_806D1228, lbl_806D1227, lbl_806CF0D4;
extern unsigned int g_cardSaveStartTick;
extern int lbl_806D1210, lbl_806CF0E4, lbl_806D1220, g_cardRwSubState;
extern int lbl_806D124C, lbl_806CF0D0, lbl_806CF0E8;
unsigned int OSGetTick(void);
unsigned char ServiceLatch_CheckTriggered(void);
unsigned char card_rw_state_machine(void);
void card_backup(void);
void *Sci2Card_Singleton_Get(void);
unsigned char Sci2Card_SendCmdCleaning(void *card);
int rand(void);
void SoundMgr_PlaySE(int id);
void fn_801D647C(struct CardPlayerSnapshot *pd, unsigned char a, unsigned char b, unsigned char c, int d);

static inline void CaptureSnapshot(void)
{
    CardPlayerSnapshot *dst = &lbl_80598A60.player;
    const CardPlayerStats *const stats = &g_playerData.stats;

    lbl_80598A60.captured = 1;
    dst->stats = *stats;
    dst->unlockFlags = g_playerData.unlockFlags;
    dst->bytes121 = g_playerData.bytes121;
    dst->inventory = g_playerData.inventory;
    card_backup();
}

static inline int OneIn(int n) { return (rand() % n == 0) ? 1 : 0; }

unsigned char card_save_trigger(unsigned char mode)
{
    void *card;

    lbl_806D1210 = 0;
    lbl_806D122A = 1;
    g_cardCmdResult = 0;
    lbl_806CF0E4 = 5;
    if (!ServiceLatch_CheckTriggered()) {
        lbl_806D1210 = 1;
        return 1;
    }
    card = Sci2Card_Singleton_Get();
    lbl_806D1225 = mode;
    lbl_806D1248 = 0;
    if (mode == 1) {
        CaptureSnapshot();
        g_playerData.inventory.byte199 = 1;
        if (lbl_806D1228 != 1) {
            g_cardSaveStartTick = OSGetTick();
            lbl_806D1210 = 0;
            lbl_806D122A = 1;
            g_cardCmdResult = 0;
            lbl_806CF0E4 = 5;
            if (!ServiceLatch_CheckTriggered()) {
                lbl_806D1210 = 1;
            } else {
                lbl_806D1227 = 0;
                lbl_806D1220 = 0;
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
        lbl_806CF0D0 = 4;
        lbl_806CF0D4 = 1;
        a = (bool)OneIn(20);
        b = (bool)OneIn(20);
        c = (bool)OneIn(20);
        if (a == 1 || b == 1 || c == 1) {
            SoundMgr_PlaySE(0xab);
        }
        fn_801D647C(&g_playerData, a, b, c, 0);
        CaptureSnapshot();
    }
    lbl_806CF0E8 = 3;
    return 1;
}
}
#pragma use_lmw_stmw reset
#pragma exceptions reset
#pragma cplusplus reset
