/*
 * The card reader and receipt printer flow, 0x80091FD4..0x80099958: the
 * commands the card pages start and poll (ping, space, cleaning, reset, eject,
 * font transfer), the write and print state machines, the save after a race,
 * and the text of the printed receipts. All of it works on one set of globals
 * through the reader link Sci2Card.
 *
 * One file in the original: the callers carry whole copies of functions that
 * stand elsewhere in this range (Sci2Card_PrintReceipt_StartFlow, PollState,
 * card_send_ping_cmd_init ...), which -inline deferred,auto makes from plain
 * calls. The functions are written last address first, because deferred
 * inlining emits them in reverse. The file name is a guess.
 */
#define SCI2CARDRW_OWNER
#include "game/CardTrack.h"
#include "game/bitread/TaPassword.h"
#include "game/types/PlayerData.h"
#include "game/types/BackupData.h"
#include "game/CardBackupCapture.h"
#include "game/mapeffect/WeatherSystem.h"
#include "game/clGame.h"
extern "C" {
/* SDK, C library and runtime prototypes: this unit cannot include the dolphin
 * or MSL headers (they clash with the game's Vec/Mtx types or are not on its
 * include path), and no shared game header declares these. */
unsigned int OSGetTick(void);
int sprintf(char *, const char *, ...);
char *strcat(char *, const char *);
int rand(void);
}
#include "game/types/Sci2Card.h"
/* The tick stamp class of the card code (its destructor is the shared empty
 * one at 0x8002F978): two of this unit's globals are stopwatches, so the
 * unit has a static initializer that registers them for destruction. */
#define STOPWATCH_DTOR_EXTERN
#include "game/types/Stopwatch.h"
extern "C" {
#include "game/Sci2CardRW.h"
#include "game/BootDispatcher.h"
#include "game/Sci2Card.h"
#include "game/Backup.h"
#include "game/Sci2Card_ReceiptTables.h"
#include "game/GameIds.h"
#include "game/speed_curves.h" /* its tables open this unit's .rodata */
#include "game/singleton/RankLog.h"
#include "game/PlayerData.h"
#include "game/RankLog.h"
#include "game/PlayerDataCard.h"
#include "game/ItemAlias.h"
unsigned char PlayerData_LoadFromCard(void *player, const void *raw, unsigned char publish);
int Sci2Card_BuildScoreReceiptLine(int line);
int Sci2Card_BuildRetryReceiptLine(int line);
char *Sci2Card_BuildItemGetReceiptLine(void);
void Sci2Card_PopulateRankRowByMode(int *, unsigned char *, unsigned char *);
int CardSave_Tick_CaptureAndStart(void);
int CardSave_Tick_PollCleaningResult(void);

static const char sScoreReceiptTitleFormat[12] = "  \x11%-11s\x14";
static const char sScoreReceiptCaptionFormat[] = "             %s %s";
static const char sScoreReceiptRetryFormat[] = "                    %s";
static const char sScoreReceiptCountFormat[] = "              %5d";
static const char sScoreReceiptWinsFormat[] = "  %s %6s%s";
static const char sScoreReceiptRowFormat[] = " %4s%2s%2s%2s%2s";
/* The score receipt layout: one format string and its printer line per row. */
typedef struct ScoreReceiptFormat {
    const char *format;
    unsigned char line;
    unsigned char reserved[3];
} ScoreReceiptFormat;
static const ScoreReceiptFormat sScoreReceiptFormats[10] = {
    { sScoreReceiptTitleFormat, 0 },
    { sScoreReceiptCaptionFormat, 0 },
    { sScoreReceiptRetryFormat, 0 },
    { sScoreReceiptCountFormat, 0 },
    { sScoreReceiptWinsFormat, 0 },
    { "  %s", 3 },
    { "  %s", 3 },
    { sScoreReceiptRowFormat, 6 },
    { sScoreReceiptRowFormat, 7 },
    { " %s", 9 }
};
/* The two titles of g_receiptRetryTitle. */
extern const char g_receiptRetryTitleJa[] = "使用済";
extern const char g_receiptRetryTitleEn[] = "[used]";
/* element type read off the values (all small integers), not from code */
static const int sReceiptClassedItems[67] = {
    60, 60, 61, 62, 70, 75, 80, 85,
    90, 95, 100, 101, 106, 63, 64, 71,
    76, 81, 86, 91, 96, 102, 102, 107,
    65, 66, 72, 77, 82, 87, 92, 97,
    103, 103, 108, 67, 68, 73, 78, 83,
    88, 93, 98, 104, 104, 109, 69, 69,
    74, 79, 84, 89, 94, 99, 105, 105,
    110, 111, 112, 113, 114, 115, 116, 117,
    118, 119, 120
};
/* Items the receipt lists apart (ItemId; 0x35 and 0x36 have no name). */
static const unsigned int sReceiptSpecialItems[12] = {
    ITEM_JIGEN_BAKUDAN_SMALL, ITEM_HANDLE_KIN, ITEM_GOLD_BANANA, ITEM_JIGEN_BAKUDAN_BIG,
    ITEM_MEMAI_KIN, ITEM_BANANA, ITEM_JUMBO_BANANA, 0x35,
    0x36, ITEM_TARAI, ITEM_TARU, ITEM_GOROGOR_TAMAGO
};
static const char sItemGetJa_Count[28] = "%s%s%s個                 ";
static const char sItemGetJa_Basic[28] = "%s%s%s個 基本ｱｲﾃﾑｹﾞｯﾄ！  ";
static const char sItemGetJa_Gold[28] = "%s%s%s個 ｺﾞｰﾙﾄﾞｱｲﾃﾑｹﾞｯﾄ！";
static const char sItemGetJa_Plus[28] = "%s%s%s個 ﾌﾟﾗｽｱｲﾃﾑｹﾞｯﾄ！  ";
static const char sItemGetJa_Special[28] = "%s%s%s個 ｽﾍﾟｼｬﾙｱｲﾃﾑｹﾞｯﾄ！";
static const char sItemGetJa_Left[28] = "%s%s%s個 ☆残り%s個☆    ";
static const char sItemGetJa_Complete[28] = "１１６個 ★ｱｲﾃﾑｺﾝﾌﾟﾘｰﾄ！ ";
static const char sItemGetJa_Triple[28] = "%s%s%s個 ﾄﾘﾌﾟﾙｱｲﾃﾑｹﾞｯﾄ！ ";
static const char sItemGetEn_Count[] = "%s%s%s                   ";
static const char sItemGetEn_Basic[] = "%s%s%s Basic Item Get!   ";
static const char sItemGetEn_Gold[] = "%s%s%s Gold Item Get!    ";
static const char sItemGetEn_Plus[] = "%s%s%s Plus Item Get!    ";
static const char sItemGetEn_Special[] = "%s%s%s SP Item Get!      ";
static const char sItemGetEn_Left[] = "%s%s%s %s more left      ";
static const char sItemGetEn_Complete[28] = "１１６ item complete     ";
static const char sItemGetEn_Triple[28] = "%s%s%s triple item get   ";
static const char sReceiptNamco[12] = "ＮＡＭＣＯ";
static const char sReceiptVsRace[12] = "対戦レース";
static const char sReceiptTestPrint[12] = "TEST PRINT";
static const char sReceiptTestPrintJa[24] = "ＴＥＳＴ　ＰＲＩＮＴ";
/* ItemGet receipt tables (.data 0x803FFDF0): defined before the first function so they precede the switch tables. */
extern const char *g_receiptDigitGlyphs[10] = {
"０", "１", "２", "３", "４", "５", "６", "７", "８", "９"
};
static const char *sItemGetLinesJa[8] = {
sItemGetJa_Count, sItemGetJa_Basic, sItemGetJa_Gold, sItemGetJa_Plus, sItemGetJa_Special, sItemGetJa_Left, sItemGetJa_Complete, sItemGetJa_Triple
};
static const char *sItemGetLinesEn[8] = {
sItemGetEn_Count, sItemGetEn_Basic, sItemGetEn_Gold, sItemGetEn_Plus, sItemGetEn_Special, sItemGetEn_Left, sItemGetEn_Complete, sItemGetEn_Triple
};
/* .sdata 0x806CF0D0..0x806CF100: the card command settings, in this order. */
int g_cardCmdSubStep = CARDCMD_DONE;
unsigned char g_receiptSkipHeader = 1;
int g_cardRwSubState = CARDRWSUB_EJECTING;
int g_registerReceiptStep = -1;
int g_abortReceiptStep = -1;
int g_cardCmdRetriesLeft = 2;
int g_receiptPartAtSave = RECEIPT_FULL;
int g_cardReceiptMode = RECEIPT_FULL;
const char *g_receiptRetryTitle[2] = { g_receiptRetryTitleJa, g_receiptRetryTitleEn };
int g_cardEjectRetriesLeft[2] = { 5, 0 };
/* The card state the card units share: this unit's .sbss runs from
 * 0x806D1210 to 0x806D1258 in this order. */
int g_cardPrintErrorCode;
int g_cardUnpackStatus;
int g_cardReceiptLine;
unsigned char g_cardCmdResult;
int g_cardCmdStep;
unsigned char g_cardInReader;
unsigned char g_cardSaveRewrite;
unsigned char g_cardReceiptTestFlag;
unsigned char g_cardEjected;
unsigned char g_abortReceiptPending;
unsigned char g_registerReceiptPending;
unsigned char g_cardCmdBusy;
unsigned char g_cardReceiptRetry;
Stopwatch g_cardSaveStartTick;
unsigned char g_cardTrackBuf[0x48];
char g_receiptNumberText[7];
unsigned char g_cleaningForceReset;
unsigned char g_cleaningBusy;
int g_receiptHighlightLine;
int g_printFontPage;
char g_itemGetReceiptText[64];
Stopwatch g_cardFontTransferStartTick;
unsigned char g_cardSaveCleaning;
int g_cardSaveStep;
unsigned char g_cardRegisterWaitRw;
/* 16 bytes of .bss that nothing in the image reads or writes
 * (the next unit's .bss is only 8-aligned, so it is not padding). */
#pragma force_active on
unsigned char Sci2Card_bss_805AC5F0[0x10];
#pragma force_active reset

/* A new command: pending, nothing sent yet, all retries left. */
static inline void Command_Begin(void)
{
    g_cardPrintErrorCode = CARDRW_PENDING;
    g_cardCmdBusy = 1;
    g_cardCmdResult = 0;
    g_cardCmdRetriesLeft = CARDCMD_RETRIES;
}

/* The command is over with the given result. */
static inline void Command_Finish(int result)
{
    g_cardCmdBusy = 0;
    g_cardPrintErrorCode = result;
    g_cardReceiptRetry = 0;
}

/* Remembers across a power cycle that the printer needs a test. */
static inline void Cleaning_MarkFailed(void)
{
    g_cardReceiptTestFlag = 1;
    g_backupData.card.receiptTest = 1;
    Backup_PublishShadowCopy_Inline();
}

/* True once in n calls on average. */
static inline bool OneIn(int n) { return (rand() % n == 0) ? 1 : 0; }

/* Turns the reader's last reply into a result code. */
static inline void Sci2Card_SetFailCode(void)
{
    Sci2Card *card = Sci2Card_Singleton_Get();
    unsigned char status1;
    unsigned char status2;
    unsigned char status3;
    g_cardPrintErrorCode = CARDRW_PENDING;
    if (card->IsCardEmpty() == 1) {
        g_cardPrintErrorCode = CARDRW_CARD_EMPTY;
    }
    if (card->IsRetryExhausted() == 1) {
        g_cardPrintErrorCode = CARDRW_ERR_LINK;
    }
    if (card->IsWriteError() == 1) {
        g_cardPrintErrorCode = CARDRW_ERR_WRITE;
    }
    if (card->IsCardUnusable() == 1) {
        g_cardPrintErrorCode = CARDRW_ERR_UNUSABLE_CARD;
    }
    if (card->IsCardJam() == 1) {
        g_cardPrintErrorCode = CARDRW_ERR_JAM;
    }
    if (card->IsPrinterError() == 1) {
        g_cardPrintErrorCode = CARDRW_ERR_PRINTER;
    }
    if (card->IsSystemError() == 1) {
        g_cardPrintErrorCode = CARDRW_ERR_SYSTEM;
    }
    if (g_cardPrintErrorCode == CARDRW_PENDING) {
        card->GetResponseStatus(&status1, &status2, &status3);
        if (status3 == 50) {
            g_cardPrintErrorCode = CARDRW_ERR_EJECT_JAM;
        } else {
            g_cardPrintErrorCode = CARDRW_OK;
        }
    }
}

/* Is this line past the part of the receipt being printed? */
static inline unsigned char Receipt_IsDone(int line)
{
    unsigned char done = 0;
    if (line >= 9 && g_cardReceiptMode == RECEIPT_BODY) {
        done = 1;
    } else if (line >= 10) {
        done = 1;
    } else if (line >= 2 && g_cardReceiptMode == RECEIPT_HEADER) {
        done = 1;
    }
    return done;
}

/* Sends the next receipt line: the player's, or the test print's. */
static inline void Receipt_BuildLine(int line)
{
    int next;
    if (g_cardReceiptRetry == 0) {
        next = Sci2Card_BuildScoreReceiptLine(line);
    } else {
        next = Sci2Card_BuildRetryReceiptLine(line);
    }
    g_cardReceiptLine = next;
}

/* Sends the next line, or ends the job (1) after the last one. */
static inline unsigned char Receipt_Advance(void)
{
    int line = g_cardReceiptLine;
    if (Receipt_IsDone(line) == 1) {
        Command_Finish(CARDRW_OK);
        return 1;
    }
    Receipt_BuildLine(line);
    return 0;
}

static inline const char *Retry_WinLabel(void) { if (isEnglishVersion() == 0) return sReceiptVsRace; return "VERSUS"; }
static inline const char *Retry_Text(int i) { return Sci2Card_GetReceiptStringEntry(i); }

static inline struct clRankLog *Receipt_TitleTracker(void)
{
    struct clRankLog *tracker = g_rankLog;
    if (tracker == 0) return 0;
    return tracker;
}

/* The printer glyph of one cup round: blank until it is cleared. */
static inline const char *Receipt_RankText(unsigned char flag, unsigned char mode, int rank)
{
    int offset = 8;
    if (mode == 0) offset = 0;
    if (flag == 0) return "    ";
    return Sci2Card_GetReceiptStringEntry(offset + rank);
}

/* A count of at most 999 in the printer's wide digits. */
static inline char *Receipt_Digits(int wins)
{
    char number[4];
    int i;
    memset(g_receiptNumberText, 0, 7);
    sprintf(number, "%3d", wins > 999 ? 999 : wins);
    for (i = 0; i < 3; i++) {
        if (number[i] != ' ')
            strcat(g_receiptNumberText, g_receiptDigitGlyphs[number[i] - '0']);
        else
            strcat(g_receiptNumberText, "  ");
    }
    return g_receiptNumberText;
}

static inline void CardSM_GetPrintStatus(void)
{
    unsigned char status1;
    unsigned char status2;
    unsigned char status3;
    Sci2Card_Singleton_Get()->GetResponseStatus(&status1, &status2, &status3);
}

/* The written card is good again: keeps its record in the backup. */
static inline void CardSM_SaveWrittenPlayer(BackupData *backup, PlayerData *player)
{
    player->locTestCard = 0;
    player->update = 0;
    player->playsLeft = PLAYERDATA_CARD_PLAYS;
    backup->card.captured = 1;
    backup->card.player = *player;
    card_backup();
}

/* Counts the prints since the last printer cleaning. */
static inline void CardSM_CountReceipt(void)
{
    BackupData *backup = &g_backupData;
    ++backup->card.printCount;
    if (backup->card.printCount > 200) {
        backup->card.printCount = 200;
    }
    Backup_PublishShadowCopy_Inline();
}

/* No reader: the command counts as done, with no card inside. */
static inline void CardCleaning_Skip(void)
{
    g_cardCmdBusy = 1;
    g_cardCmdResult = 0;
    g_cardCmdRetriesLeft = CARDCMD_RETRIES;
    g_cardInReader = 0;
    g_cardUnpackStatus = CARDREAD_NONE;
    g_cardPrintErrorCode = CARDRW_OK;
}

/* Asks for a card, or forces a reset of the link after a failure. */
static inline void CardCleaning_Send(void)
{
    Sci2Card *card = Sci2Card_Singleton_Get();
    if (g_cleaningForceReset == 0) {
        g_cardPrintErrorCode = CARDRW_PENDING;
        g_cardCmdBusy = 1;
        g_cardCmdResult = 0;
        g_cardCmdResult = card->SendCmdOptions(0, 1);
    } else {
        Command_Begin();
        card->ForceFailState();
    }
}

static inline unsigned char CardCleaning_Begin(void)
{
    g_cleaningBusy = 1;
    if (!ServiceLatch_CheckTriggered()) {
        CardCleaning_Skip();
        return 1;
    }
    CardCleaning_Send();
    return 1;
}

/* Which receipt line an item belongs to (-1: none). */
static inline int Receipt_ItemClass(int item)
{
    signed char alias;
    int source = ItemAlias_DestToSource(item, (unsigned char *)&alias);
    int i;
    for (i = 0; i < 67; i++) {
        if (source == sReceiptClassedItems[i]) return alias;
    }
    if (alias == 1) return 2;
    return -1;
}

static inline unsigned char Receipt_IsSpecialItem(int item)
{
    int i;
    for (i = 0; i < 12; i++) {
        if (item == (int)sReceiptSpecialItems[i]) return 1;
    }
    return 0;
}

/* The rounds of the last cup that the player has cleared. */
void Sci2Card_PopulateRankRowByMode(int *key, unsigned char *ranks, unsigned char *mode)
{
    PlayerData *alt = &g_playerDataBackup;
    PlayerData *data = &g_playerData;
    /* fakematch (unrolled): a loop gives different code.
     * natural: `for (i = 0; i < 8; i++) ranks[i] = 0;` */
    ranks[0] = 0;
    ranks[1] = 0;
    ranks[2] = 0;
    ranks[3] = 0;
    ranks[4] = 0;
    ranks[5] = 0;
    ranks[6] = 0;
    ranks[7] = 0;
    if (g_gameMode != GAMEMODE_GP) {
        int k = alt->lastClearCupClass;
        unsigned char m = alt->lastClearCupUra;
        int r;
        *key = k;
        for (r = 1; r <= 8; r++) {
            if (PlayerData_HasReachedRound(alt, k, r, m == 0 ? 3 : 7) == 1) {
                ranks[r - 1] = 1;
            }
        }
        *mode = m;
    } else {
        int k = data->lastClearCupClass;
        unsigned char m = data->lastClearCupUra;
        int r;
        *key = k;
        for (r = 1; r <= 8; r++) {
            if (PlayerData_HasReachedRound(data, k, r, m == 0 ? 3 : 7) == 1) {
                ranks[r - 1] = 1;
            }
        }
        *mode = m;
    }
}

/* The receipt line with the item count. */
char *Sci2Card_BuildItemGetReceiptLine(void)
{
    int count;
    unsigned char extra;
    unsigned char ordinary;
    unsigned char special;
    int remaining;
    PlayerData *player;
    const char *hundreds;
    const char *tens;
    const char *ones;
    player = &g_playerData;
    count = player->CountItems();
    if (count >= g_playerData.GetItemTotal()) {
        if (isEnglishVersion() == 0)
            return (char *)sItemGetLinesJa[6];
        else
            return (char *)sItemGetLinesEn[6];
    }
    extra = player->HasExtraItem();
    ordinary = 0;
    special = 0;
    remaining = player->GetItemTotal() - count;
    if (player->lastGetItem != PLAYERDATA_NO_LAST_ITEM) {
        int itemClass = Receipt_ItemClass(g_playerData.lastGetItem);
        if (itemClass >= 0 && itemClass <= 1) ordinary = 1;
        if (Receipt_IsSpecialItem(player->lastGetItem) == 1) special = 1;
    }
    memset(g_itemGetReceiptText, 0, 64);
    if (count / 100 == 0)
        hundreds = "";
    else
        hundreds = g_receiptDigitGlyphs[count / 100];
    if (count < 10)
        tens = "  ";
    else
        tens = g_receiptDigitGlyphs[(count / 10) % 10];
    if (count <= 0)
        ones = "  ";
    else
        ones = g_receiptDigitGlyphs[count % 10];
    if (g_playerData.playsLeft >= 49 && extra == 1) {
        if (isEnglishVersion() == 0) {
            sprintf(g_itemGetReceiptText, sItemGetLinesJa[2], hundreds, tens, ones);
        } else {
            sprintf(g_itemGetReceiptText, sItemGetLinesEn[2], hundreds, tens, ones);
        }
    } else if (g_playerData.playsLeft >= 49 && count == 14) {
        if (isEnglishVersion() == 0) {
            sprintf(g_itemGetReceiptText, sItemGetLinesJa[1], hundreds, tens, ones);
        } else {
            sprintf(g_itemGetReceiptText, sItemGetLinesEn[1], hundreds, tens, ones);
        }
    } else if (ordinary == 1) {
        if (isEnglishVersion() == 0) {
            sprintf(g_itemGetReceiptText, sItemGetLinesJa[4], hundreds, tens, ones);
        } else {
            sprintf(g_itemGetReceiptText, sItemGetLinesEn[4], hundreds, tens, ones);
        }
    } else if (special == 1) {
        if (isEnglishVersion() == 0) {
            sprintf(g_itemGetReceiptText, sItemGetLinesJa[7], hundreds, tens, ones);
        } else {
            sprintf(g_itemGetReceiptText, sItemGetLinesEn[7], hundreds, tens, ones);
        }
    } else if (remaining <= 5) {
        if (isEnglishVersion() == 0) {
            sprintf(g_itemGetReceiptText, sItemGetLinesJa[5], hundreds, tens, ones, g_receiptDigitGlyphs[remaining]);
        } else {
            sprintf(g_itemGetReceiptText, sItemGetLinesEn[5], hundreds, tens, ones, g_receiptDigitGlyphs[remaining]);
        }
    } else {
        if (isEnglishVersion() == 0) {
            sprintf(g_itemGetReceiptText, sItemGetLinesJa[0], hundreds, tens, ones);
        } else {
            sprintf(g_itemGetReceiptText, sItemGetLinesEn[0], hundreds, tens, ones);
        }
    }
    return g_itemGetReceiptText;
}

void Sci2Card_ResetRetryAndStatus(void)
{
    if (ServiceLatch_CheckTriggered()) {
        Sci2Card_Singleton_Get()->ResetRetryCount();
        g_cardPrintErrorCode = CARDRW_PENDING;
        g_cardUnpackStatus = CARDREAD_NONE;
    }
}

int Sci2Card_GetPrintErrorCode(void)
{
    return g_cardPrintErrorCode;
}

/* 0: no command running, 1: no reply yet, 2: a reply came in. */
int Sci2Card_PollResponseStatusTri(void)
{
    Sci2Card *card;
    unsigned char status1;
    unsigned char status2;
    unsigned char status3;
    if (!ServiceLatch_CheckTriggered()) {
        return 0;
    }
    card = Sci2Card_Singleton_Get();
    if (card->IsIdleOrExhausted() == 1) {
        return 0;
    }
    return -(unsigned char)(card->GetResponseStatus(&status1, &status2, &status3) == 0) + 2;
}

unsigned char Sci2Card_IsCardInReader(void)
{
    return g_cardInReader;
}

int Sci2Card_GetUnpackStatusCode(void)
{
    return g_cardUnpackStatus;
}

unsigned char Sci2Card_GetReceiptTestFlag(void)
{
    return g_cardReceiptTestFlag;
}

void Sci2Card_FlagReceiptTestEnable(void)
{
    g_cardReceiptTestFlag = 1;
}

/* Keeps the player record in the card part of the backup. */
void card_force_backup_now(void)
{
    PlayerData *dst = &g_backupData.card.player;
    g_backupData.card.captured = 1;
    *dst = g_playerData;
    card_backup();
}

int card_rw_get_substate(void)
{
    return g_cardCmdSubStep;
}

unsigned char card_eject_init(void)
{
    Command_Begin();
    if (!ServiceLatch_CheckTriggered()) {
        g_cardPrintErrorCode = CARDRW_OK;
        return 1;
    }
    g_cardEjected = 0;
    g_cardCmdResult = Sci2Card_Singleton_Get()->Eject();
    g_receiptSkipHeader = 0;
    return 1;
}

unsigned char card_eject_state_machine(void)
{
    Sci2Card *card;
    if (!ServiceLatch_CheckTriggered()) {
        g_cardPrintErrorCode = CARDRW_OK;
        return 1;
    }
    if (g_cardPrintErrorCode != CARDRW_PENDING) {
        return 1;
    }
    card = Sci2Card_Singleton_Get();
    if (g_cardEjected == 0) {
        if (g_cardCmdResult == 0) {
            g_cardCmdResult = card_eject_init();
        } else if (card->IsIdleOrExhausted() == 1) {
            if (!card->IsReplyOk()) {
                if (--g_cardEjectRetriesLeft[0] > 0) {
                    g_cardReceiptRetry = 0;
                    card_eject_init();
                    return 0;
                }
                g_cardPrintErrorCode = CARDRW_ERR_EJECT_JAM;
                return 1;
            }
            if (card->IsCardInside() == 1) {
                g_cardCmdResult = card_eject_init();
            } else {
                g_cardEjected = 1;
                card->SendCmdSpace();
            }
        }
    } else if (card->IsIdleOrExhausted() == 1) {
        if (!card->IsReplyOk()) {
            if (--g_cardEjectRetriesLeft[0] > 0) {
                g_cardReceiptRetry = 0;
                card_eject_init();
                return 0;
            }
            g_cardPrintErrorCode = CARDRW_ERR_EJECT_JAM;
            return 1;
        }
        if (card->IsCardInside() == 1) {
            g_cardEjected = 0;
            g_cardReceiptRetry = 0;
            card_eject_init();
            return 0;
        }
        if (card->IsNoCard() == 1) {
            g_cardInReader = 0;
            g_cardUnpackStatus = CARDREAD_NONE;
            g_cardEjectRetriesLeft[0] = 5;
            Command_Finish(CARDRW_OK);
            return 1;
        }
        card->SendCmdSpace();
    }
    return 0;
}

unsigned char card_send_cleaning_cmd_init(void)
{
    if (g_cleaningBusy == 1) {
        return 1;
    }
    g_cleaningBusy = 1;
    if (!ServiceLatch_CheckTriggered()) {
        CardCleaning_Skip();
        return 1;
    }
    CardCleaning_Send();
    return 1;
}

unsigned char card_cleaning_state_machine(void)
{
    Sci2Card *card;
    if (!ServiceLatch_CheckTriggered()) {
        g_cardInReader = 0;
        g_cardUnpackStatus = CARDREAD_NONE;
        g_cardPrintErrorCode = CARDRW_OK;
        g_cleaningBusy = 0;
        return 1;
    }
    if (g_cardPrintErrorCode != CARDRW_PENDING) {
        return 1;
    }
    card = Sci2Card_Singleton_Get();
    if (g_cardCmdResult == 0) {
        g_cardCmdResult = CardCleaning_Begin();
        return 0;
    }
    if (card->IsIdleOrExhausted() == 1) {
        if (card->IsReplyNoCard() == 1) {
            Command_Finish(CARDRW_NO_CARD);
            if (--g_cardCmdRetriesLeft <= 0) {
                g_cardPrintErrorCode = CARDRW_ERR_JAM;
            }
            g_cleaningForceReset = 0;
        } else if (!card->IsReplyOk()) {
            Command_Finish(CARDRW_NO_CARD);
            g_cleaningForceReset = 0;
            if (--g_cardCmdRetriesLeft <= 0) {
                g_cardPrintErrorCode = CARDRW_ERR_JAM;
            }
        } else if (card->IsCardInside() == 1) {
            g_cardInReader = 1;
            g_cleaningForceReset = 0;
            g_receiptSkipHeader = 0;
            Command_Finish(CARDRW_OK);
        } else {
            g_cleaningForceReset = 1;
            Command_Finish(CARDRW_NO_CARD);
        }
        g_cleaningBusy = 0;
        return 1;
    }
    return 0;
}

void card_ping_clear_pending_flag(void)
{
    if (g_cardInReader == 0) {
        g_cleaningForceReset = 0;
    }
}

unsigned char card_send_ping_cmd_init(void)
{
    Command_Begin();
    if (!ServiceLatch_CheckTriggered()) {
        g_cardPrintErrorCode = CARDRW_OK;
        return 1;
    }
    if (g_cardInReader == 1) {
        return 1;
    }
    g_cardCmdStep = 0;
    g_cardCmdResult = Sci2Card_Singleton_Get()->SendCmdPing();
    return 1;
}

unsigned char card_ping_state_machine(void)
{
    Sci2Card *card;
    if (!ServiceLatch_CheckTriggered() || g_cardInReader == 1) {
        g_cardPrintErrorCode = CARDRW_OK;
        g_cardInReader = 0;
        return 1;
    }
    if (g_cardPrintErrorCode != CARDRW_PENDING) {
        return 1;
    }
    card = Sci2Card_Singleton_Get();
    if (g_cardCmdResult == 0) {
        g_cardCmdResult = card_send_ping_cmd_init();
    }
    if (card->IsIdleOrExhausted() == 1) {
        if (!card->IsReplyOk()) {
            Sci2Card_SetFailCode();
            if (g_cardPrintErrorCode == CARDRW_ERR_EJECT_JAM) {
                g_cleaningForceReset = 0;
            }
            return 1;
        }
        g_cleaningForceReset = 0;
        Command_Finish(CARDRW_OK);
        return 1;
    }
    if (!card->IsReplyOk()) {
        Sci2Card_SetFailCode();
    }
    return 0;
}

unsigned int card_is_ejected(void)
{
    return g_cardEjected != 0;
}

unsigned char card_send_read_cmd_init_dup_unused(void)
{
    Command_Begin();
    if (!ServiceLatch_CheckTriggered()) {
        g_cardPrintErrorCode = CARDRW_OK;
        return 1;
    }
    g_cardCmdResult = Sci2Card_Singleton_Get()->SendCmdOptions(1, 0);
    return 1;
}

unsigned char card_read_state_machine(void)
{
    Sci2Card *card;

    if (!ServiceLatch_CheckTriggered()) {
        g_cardPrintErrorCode = CARDRW_OK;
        return 1;
    }
    if (g_cardPrintErrorCode != CARDRW_PENDING) {
        return 1;
    }
    card = Sci2Card_Singleton_Get();
    if (g_cardCmdResult == 0) {
        g_cardCmdResult = card->SendCmdOptions(1, 0);
        return 0;
    }
    if (card->IsIdleOrExhausted() == 1) {
        if (!card->IsReplyOk()) {
            Sci2Card_SetFailCode();
            return 1;
        }
        if (card->IsReplyOk() == 1) {
            g_cardInReader = 1;
            memset(g_cardTrackBuf, 0, CARD_TRACK_BYTES);
            card->GetResponsePayload(g_cardTrackBuf);
            if (PlayerData_LoadFromCard(&g_playerData, g_cardTrackBuf, 1) == 1) {
                g_playerDataBackup = g_playerData;
                if (g_playerData.playsLeft > 0 && g_playerData.update == 0) {
                    g_cardUnpackStatus = CARDREAD_VALID;
                    Command_Finish(CARDRW_OK);
                    card_force_backup_now();
                } else {
                    Command_Finish(CARDRW_CARD_USED_UP);
                    if (g_playerData.update == 1) {
                        g_playerData.playsLeft = 0;
                        g_cardUnpackStatus = CARDREAD_UPDATE_PENDING;
                    } else {
                        g_cardUnpackStatus = CARDREAD_NO_PLAYS;
                        card_force_backup_now();
                    }
                }
            } else {
                PlayerData_ResetForFlow();
                Command_Finish(CARDRW_CARD_UNREADABLE);
            }
            return 1;
        }
        card->SendCmdOptions(1, 0);
    }
    return 0;
}

unsigned char card_send_read_cmd_init(void)
{
    Command_Begin();
    if (!ServiceLatch_CheckTriggered()) {
        g_cardPrintErrorCode = CARDRW_OK;
    } else {
        Sci2Card *card = Sci2Card_Singleton_Get();
        g_cardCmdResult = card->SendCmdOptions(1, 0);
    }
    g_registerReceiptStep = -1;
    return 1;
}

unsigned char card_read_tick(void)
{
    if (!ServiceLatch_CheckTriggered()) {
        return 1;
    }
    if (card_read_state_machine() == 1) {
        if (g_cardPrintErrorCode == CARDRW_OK && g_cardUnpackStatus != CARDREAD_NO_PLAYS) {
            g_registerReceiptStep = 0;
        }
        return 1;
    }
    return 0;
}

unsigned char card_rw_kick_state_machine(void)
{
    if (g_abortReceiptPending == 1) {
        return 0;
    }
    g_cardSaveStartTick.m_start = OSGetTick();
    Command_Begin();
    if (!ServiceLatch_CheckTriggered()) {
        g_cardPrintErrorCode = CARDRW_OK;
        return 1;
    }
    g_cardEjected = 0;
    g_cardCmdStep = 0;
    g_cardRwSubState = CARDRWSUB_IDLE;
    card_rw_state_machine();
    return 1;
}

/* Writes the card, prints the receipt and ejects the card. */
unsigned char card_rw_state_machine(void)
{
    if (!ServiceLatch_CheckTriggered()) {
        g_cardPrintErrorCode = CARDRW_OK;
        return 1;
    }
    if (g_cardPrintErrorCode != CARDRW_PENDING) {
        return 1;
    }
    switch (g_cardCmdStep) {

    case 0:
        Sci2Card_WriteTrackData_StartFlow();
        g_cardCmdSubStep = CARDCMD_WRITE;
        g_cardCmdStep++;
        /* fall through */
    case 1:
        if (Sci2Card_WriteTrackData_PollState() != 1) {
            break;
        }
        if (g_cardPrintErrorCode != CARDRW_OK) {
            return 1;
        }
        g_cardCmdSubStep = CARDCMD_PRINT;
        g_cardCmdStep++;
        /* fall through */
    case 2:
        Sci2Card_PrintReceipt_StartFlow(g_receiptPartAtSave, g_receiptSkipHeader != 1, 0);
        g_cardCmdStep++;
        /* fall through */
    case 3:
        if (Sci2Card_PrintReceipt_PollState() != 1) {
            break;
        }
        if (g_cardPrintErrorCode != CARDRW_OK) {
            return 1;
        }
        {
            BackupData *backup = &g_backupData;
            CardSM_CountReceipt();
            if (g_cardSaveRewrite == 1) {
                CardSM_SaveWrittenPlayer(backup, &g_playerData);
            }
        }

        g_cardCmdSubStep = CARDCMD_EJECT_START;
        g_cardCmdStep++;
        /* fall through */
    case 4:
        card_eject_init();
        g_cardRwSubState = CARDRWSUB_EJECTING;
        g_cardCmdStep++;
        /* fall through */
    case 5:
        if (card_is_ejected() == 1) {
            g_cardCmdSubStep = CARDCMD_EJECT;
        }
        if (card_eject_state_machine() == 1) {
            if (g_cardPrintErrorCode != CARDRW_PENDING && g_cardPrintErrorCode != CARDRW_OK) {
                g_cardCmdStep--;
                return 0;
            }
            g_receiptPartAtSave = RECEIPT_FULL;
            g_cardCmdSubStep = CARDCMD_DONE;
            g_cardRwSubState = CARDRWSUB_EJECTED;
            return 1;
        }
        break;
    default:
        return 1;
    }
    return 0;
}

/* Writes the card and prints the receipt; the card stays in. */
unsigned char card_rw_state_machine_short(void)
{
    if (!ServiceLatch_CheckTriggered()) {
        g_cardPrintErrorCode = CARDRW_OK;
        return 1;
    }
    if (g_cardPrintErrorCode != CARDRW_PENDING) {
        return 1;
    }
    switch (g_cardCmdStep) {
    case 0:
        Sci2Card_WriteTrackData_StartFlow();
        g_cardCmdSubStep = CARDCMD_WRITE;
        g_cardCmdStep++;
        /* fall through */
    case 1:
        if (Sci2Card_WriteTrackData_PollState() != 1) {
            break;
        }
        if (g_cardPrintErrorCode != CARDRW_OK) {
            return 1;
        }
        g_cardCmdSubStep = CARDCMD_PRINT;
        g_cardCmdStep++;
        /* fall through */
    case 2:
        Sci2Card_PrintReceipt_StartFlow(g_receiptPartAtSave, g_receiptSkipHeader != 1, 0);
        g_cardCmdStep++;
        /* fall through */
    case 3:
        if (Sci2Card_PrintReceipt_PollState() != 1) {
            break;
        }
        if (g_cardPrintErrorCode != CARDRW_OK) {
            return 1;
        }
        {
            BackupData *backup = &g_backupData;
            CardSM_CountReceipt();
            if (g_cardSaveRewrite == 1) {
                CardSM_SaveWrittenPlayer(backup, &g_playerData);
            }
        }

        g_receiptPartAtSave = RECEIPT_FULL;
        g_cardCmdSubStep = CARDCMD_DONE;
        g_cardCmdStep++;
        return 1;
    default:
        return 1;
    }
    return 0;
}

/* The eject steps of card_rw_state_machine alone. */
unsigned char Sci2Card_EjectAndFinalize_Step(void)
{
    if (!ServiceLatch_CheckTriggered()) {
        g_cardPrintErrorCode = CARDRW_OK;
        return 1;
    }
    if (g_cardPrintErrorCode != CARDRW_PENDING) {
        return 1;
    }
    switch (g_cardCmdStep) {
    case 0:
    case 1:
    case 2:
    case 3:
        return 0;
    case 4:
        g_cardCmdSubStep = CARDCMD_EJECT_START;
        card_eject_init();
        g_cardRwSubState = CARDRWSUB_EJECTING;
        g_cardCmdStep++;
    case 5:
        if (card_is_ejected() == 1) {
            g_cardCmdSubStep = CARDCMD_EJECT;
        }
        if (card_eject_state_machine() == 1) {
            if (g_cardPrintErrorCode != CARDRW_PENDING && g_cardPrintErrorCode != CARDRW_OK) {
                g_cardCmdStep--;
                return 0;
            }
            g_receiptPartAtSave = RECEIPT_FULL;
            g_cardCmdSubStep = CARDCMD_DONE;
            g_cardRwSubState = CARDRWSUB_EJECTED;
            return 1;
        }
        break;
    default:
        return 1;
    }
    return 0;
}

unsigned char Sci2Card_WriteTrackData_StartFlow(void)
{
    Command_Begin();
    if (!ServiceLatch_CheckTriggered()) {
        g_cardPrintErrorCode = CARDRW_OK;
        return 1;
    }
    card_pack(&g_playerData, g_cardTrackBuf, 1);
    g_cardCmdResult = Sci2Card_Singleton_Get()->SendTrackData(g_cardTrackBuf, CARD_TRACK_BYTES, 0);
    return 1;
}

unsigned char Sci2Card_WriteTrackData_PollState(void)
{
    Sci2Card *card;
    if (!ServiceLatch_CheckTriggered()) {
        g_cardPrintErrorCode = CARDRW_OK;
        return 1;
    }
    if (g_cardPrintErrorCode != CARDRW_PENDING) {
        return 1;
    }
    card = Sci2Card_Singleton_Get();
    if (g_cardCmdResult == 0) {
        g_cardCmdResult = card->SendTrackData(g_cardTrackBuf, CARD_TRACK_BYTES, 0);
        return 0;
    }
    if (card->IsIdleOrExhausted() == 1) {
        if (!card->IsReplyOk()) {
            Sci2Card_SetFailCode();
            return 1;
        }
        Command_Finish(CARDRW_OK);
        return 1;
    }
    return 0;
}

/* Sends one line of the player's receipt; returns the next line. */
int Sci2Card_BuildScoreReceiptLine(int line)
{
    char output[0x1400];
    char row[0x200];
    char scratch[0x200];
    int key7;
    int key8;
    unsigned char final = 0;
    unsigned char highlight = 0;
    Sci2Card *card = Sci2Card_Singleton_Get();
    if (line < 0) {
        if (g_cardSaveRewrite == 0) card->SendCmdLedSet(12, 1);
        return line + 1;
    }
    memset(output, 0, sizeof(output));
    switch (line) {
    case 0:
        memset(row, 0, sizeof(row));
        sprintf(output, sScoreReceiptFormats[line].format, &g_playerData);
        if (g_receiptHighlightLine == line) highlight = 1;
        strcat(output, "\r");
        line++;
        break;
    case 1:
        memset(row, 0, sizeof(row));
        sprintf(scratch, "   ");
        {
            const char *text;
            if (isEnglishVersion() == 0)
                text = Sci2Card_GetReceiptStringEntry(22);
            else
                text = Sci2Card_GetReceiptStringEntry(23);
            sprintf(row, sScoreReceiptFormats[line].format, text, scratch);
        }
        if (g_receiptHighlightLine == line) highlight = 1;
        strcat(output, row);
        strcat(output, "\r\r");
        line++;
        break;
    case 2:
        memset(row, 0, sizeof(row));
        if (g_receiptHighlightLine == line) highlight = 1;
        {
            const char *title;
            if (g_playerData.update == 0)
                title = "";
            else
                title = g_receiptRetryTitle[isEnglishVersion()];
            sprintf(row, sScoreReceiptFormats[line].format, title);
        }
        strcat(output, row);
        strcat(output, "\r");
        line++;
    case 3:
        memset(row, 0, sizeof(row));
        if (g_receiptHighlightLine == line) highlight = 1;
        sprintf(row, sScoreReceiptFormats[line].format, GetCoinMilage(&g_playerData));
        strcat(output, row);
        strcat(output, "\r");
        line++;
    case 4:
        if (g_playerData.wins != 0) {
            const char *label;
            const char *digits;
            const char *suffix;
            memset(row, 0, sizeof(row));
            label = Retry_WinLabel();
            digits = Receipt_Digits(g_playerData.wins);
            suffix = isEnglishVersion() == 0 ? "勝" : "Wins";
            sprintf(row, sScoreReceiptFormats[line].format, label, digits, suffix);
            if (g_receiptHighlightLine == line) highlight = 1;
            strcat(output, row);
            strcat(output, "\r");
        } else
            strcat(output, "\r");
        line++;
        break;
    case 5:
        memset(row, 0, sizeof(row));
        if (g_receiptHighlightLine == line) highlight = 1;
        {
            struct clRankLog *title = Receipt_TitleTracker();
            const char *text;
            if (title == 0)
                text = "";
            else
                text = get_title_name_global(title);
            sprintf(row, sScoreReceiptFormats[line].format, text);
        }
        strcat(output, row);
        strcat(output, "\r");
        line++;
    case 6:
        memset(row, 0, sizeof(row));
        if (g_receiptHighlightLine == line) highlight = 1;
        sprintf(row, sScoreReceiptFormats[line].format, Sci2Card_BuildItemGetReceiptLine());
        strcat(output, row);
        strcat(output, "\r\r");
        line++;
        break;
    case 7:
        memset(row, 0, sizeof(row));
        {
            unsigned char mode;
            unsigned char ranks[8];
            const char *a;
            const char *b;
            const char *c;
            const char *d;
            int i;
            key7 = 0;
            mode = 0;
            for (i = 0; i < 8; i++) ranks[i] = 0;
            Sci2Card_PopulateRankRowByMode(&key7, ranks, &mode);
            a = Receipt_RankText(ranks[6], mode, 6);
            b = Receipt_RankText(ranks[0], mode, 0);
            c = Receipt_RankText(ranks[7], mode, 7);
            d = Receipt_RankText(ranks[1], mode, 1);
            sprintf(row, sScoreReceiptFormats[line].format, Sci2Card_GetReceiptStringEntry(key7 * 2 + 16), a, b, c, d);
        }
        if (g_receiptHighlightLine == line) highlight = 1;
        strcat(output, row);
        strcat(output, "\r");
        line++;
        break;
    case 8:
        memset(row, 0, sizeof(row));
        {
            unsigned char mode;
            unsigned char ranks[8];
            const char *a;
            const char *b;
            const char *c;
            const char *d;
            int i;
            key8 = 0;
            mode = 0;
            for (i = 0; i < 8; i++) ranks[i] = 0;
            Sci2Card_PopulateRankRowByMode(&key8, ranks, &mode);
            a = Receipt_RankText(ranks[2], mode, 2);
            b = Receipt_RankText(ranks[3], mode, 3);
            c = Receipt_RankText(ranks[4], mode, 4);
            d = Receipt_RankText(ranks[5], mode, 5);
            sprintf(row, sScoreReceiptFormats[line].format, Sci2Card_GetReceiptStringEntry(key8 * 2 + 17), a, b, c, d);
        }
        if (g_receiptHighlightLine == line) highlight = 1;
        strcat(output, row);
        strcat(output, "\r");
        line++;
        break;
    case 9:
        final = 1;
        if (g_cardSaveRewrite == 0) {
            PlayerData *player;
            char *record;
            memset(row, 0, sizeof(row));
            if (g_receiptHighlightLine == line) highlight = 1;
            player = &g_playerData;
            TaPassword_Clear();
            record = TaPassword_GetSavedText();
            if (record == 0) {
                TaPassword_Build(player, player->character, player->kart, player->ccClass,
                    player->cup, player->longRound, player->reverse, GetCoinMilage(player),
                    player->title, player->titleParam, player->titleName, 0, player->raceTime / 1000.0f);
                record = TaPassword_GetText();
            }
            if (record != 0) {
                sprintf(row, " %s", record);
                strcat(output, row);
            }
            line++;
        } else
            line++;
        break;
    default:
        return line;
    }
    card->SendCmdRegister(output, (unsigned char)(sScoreReceiptFormats[line - 1].line + 1), final, highlight);
    return line;
}

/* Sends one line of the test print; returns the next line. */
int Sci2Card_BuildRetryReceiptLine(int line)
{
    char output[0x1400];
    char scratch[0x200];
    unsigned char finish = 0;
    unsigned char update = 0;
    Sci2Card *card = Sci2Card_Singleton_Get();
    if (line < 0) {
        if (g_cardSaveRewrite == 0) card->SendCmdLedSet(12, 1);
        return line + 1;
    }
    memset(output, 0, sizeof(output));
    switch (line) {
    case 0:
        memset(scratch, 0, sizeof(scratch));
        sprintf(output, sScoreReceiptFormats[line].format, sReceiptNamco);
        if (g_receiptHighlightLine == line) update = 1;
        strcat(output, "\r");
        ++line;
        break;
    case 1: {
        const char *text;
        memset(scratch, 0, sizeof(scratch));
        if (isEnglishVersion() == 0)
            text = Sci2Card_GetReceiptStringEntry(22);
        else
            text = Sci2Card_GetReceiptStringEntry(23);
        sprintf(scratch, sScoreReceiptFormats[line].format, text, "   ");
        if (g_receiptHighlightLine == line) update = 1;
        strcat(output, scratch);
        strcat(output, "\r\r");
        ++line;
        break;
    }
    case 2:
        memset(scratch, 0, sizeof(scratch));
        if (g_receiptHighlightLine == line) update = 1;
        {
            const char *text = g_receiptRetryTitle[isEnglishVersion()];
            sprintf(scratch, sScoreReceiptFormats[line].format, text);
        }
        strcat(output, scratch);
        strcat(output, "\r");
        ++line;
    case 3:
        memset(scratch, 0, sizeof(scratch));
        if (g_receiptHighlightLine == line) update = 1;
        sprintf(scratch, sScoreReceiptFormats[line].format, 99999);
        strcat(output, scratch);
        strcat(output, "\r");
        ++line;
    case 4: {
        const char *label;
        char *digits;
        const char *suffix;
        memset(scratch, 0, sizeof(scratch));
        label = Retry_WinLabel();
        digits = Receipt_Digits(999);
        suffix = isEnglishVersion() == 0 ? "勝" : "Wins";
        sprintf(scratch, sScoreReceiptFormats[line].format, label, digits, suffix);
        if (g_receiptHighlightLine == line) update = 1;
        strcat(output, scratch);
        strcat(output, "\r");
        ++line;
        break;
    }
    case 5:
        memset(scratch, 0, sizeof(scratch));
        if (g_receiptHighlightLine == line) update = 1;
        sprintf(scratch, sScoreReceiptFormats[line].format, sReceiptTestPrint);
        strcat(output, scratch);
        strcat(output, "\r");
        ++line;
    case 6:
        memset(scratch, 0, sizeof(scratch));
        if (g_receiptHighlightLine == line) update = 1;
        sprintf(scratch, sScoreReceiptFormats[line].format, sReceiptTestPrintJa);
        strcat(output, scratch);
        strcat(output, "\r\r");
        ++line;
        break;
    case 7: {
        const char *a, *b, *c, *d;
        memset(scratch, 0, sizeof(scratch));
        a = Retry_Text(6);
        b = Retry_Text(0);
        c = Retry_Text(7);
        d = Retry_Text(1);
        sprintf(scratch, sScoreReceiptFormats[line].format, Sci2Card_GetReceiptStringEntry(18), a, b, c, d);
        if (g_receiptHighlightLine == line) update = 1;
        strcat(output, scratch);
        strcat(output, "\r");
        ++line;
        break;
    }
    case 8: {
        const char *a, *b, *c, *d;
        memset(scratch, 0, sizeof(scratch));
        a = Retry_Text(2);
        b = Retry_Text(3);
        c = Retry_Text(4);
        d = Retry_Text(5);
        sprintf(scratch, sScoreReceiptFormats[line].format, Sci2Card_GetReceiptStringEntry(19), a, b, c, d);
        if (g_receiptHighlightLine == line) update = 1;
        strcat(output, scratch);
        strcat(output, "\r");
        ++line;
        break;
    }
    case 9: {
        finish = 1;
        memset(scratch, 0, sizeof(scratch));
        if (g_receiptHighlightLine == line) update = 1;
        {
            int i;
            for (i = 0; i < 25; i++) scratch[i] = 'A';
            scratch[i] = 0;
        }
        strcat(output, scratch);
        ++line;
        break;
    }
    default: return line;
    }
    card->SendCmdRegister(output,
        (unsigned char)(sScoreReceiptFormats[line - 1].line + 1),
        finish, update);
    return line;
}

/* start a receipt print job of the given mode. */
unsigned char Sci2Card_PrintReceipt_StartFlow(int mode, bool header, unsigned char retry)
{
    g_cardReceiptRetry = retry;
    if (!ServiceLatch_CheckTriggered()) {
        g_cardCmdBusy = 1;
        g_cardCmdResult = 0;
        g_cardCmdRetriesLeft = CARDCMD_RETRIES;
        g_cardPrintErrorCode = CARDRW_OK;
        return 1;
    }
    g_cardReceiptMode = mode;
    Command_Begin();
    g_cardReceiptLine = 0;
    g_receiptHighlightLine = 0;
    Sci2Card_Singleton_Get();
    if (g_cardReceiptMode == RECEIPT_HEADER || g_cardReceiptMode == RECEIPT_FULL) {
        if (header == 1) {
            Receipt_BuildLine(-3);
        } else {
            Receipt_BuildLine(0);
        }
    } else {
        g_cardReceiptLine = g_cardReceiptMode == RECEIPT_RECORDS ? 9 : 2;
        if (Receipt_Advance() == 1) {
            return 1;
        }
    }
    return 1;
}

/* poll the receipt printer; returns 1 once the job is over. */
unsigned char Sci2Card_PrintReceipt_PollState(void)
{
    Sci2Card *card;

    if (!ServiceLatch_CheckTriggered()) {
        g_cardPrintErrorCode = CARDRW_OK;
        return 1;
    }
    if (g_cardPrintErrorCode != CARDRW_PENDING) {
        return 1;
    }
    card = Sci2Card_Singleton_Get();
    CardSM_GetPrintStatus();
    if (card->IsIdleOrExhausted() == 1) {
        if (!card->IsReplyOk()) {
            Sci2Card_SetFailCode();
            return 1;
        }
        if (card->IsCommandDone() == 1) {
            if (Receipt_Advance() == 1) {
                Command_Finish(CARDRW_OK);
                return 1;
            }
        }
    }
    return 0;
}

/* start the font transfer of a print job. */
unsigned char CardPrintJob_KickFontTransfer(void)
{
    if (!ServiceLatch_CheckTriggered()) {
        Command_Begin();
        g_cardPrintErrorCode = CARDRW_OK;
        return 1;
    }
    g_receiptPartAtSave = RECEIPT_FULL;
    Command_Begin();
    g_cardCmdStep = 0;
    g_printFontPage = 0;
    return 1;
}

/* send the receipt font to the printer one page at a time. */
unsigned char CardPrintJob_TickFontTransfer(void)
{
    Sci2Card *card;
    void *payload;

    if (!ServiceLatch_CheckTriggered()) {
        g_cardPrintErrorCode = CARDRW_OK;
        return 1;
    }
    if (g_cardPrintErrorCode != CARDRW_PENDING) {
        return 1;
    }
    card = Sci2Card_Singleton_Get();
    payload = CardPrintJob_GetFontPagePayload(g_printFontPage);
    switch (g_cardCmdStep) {
    case 0:
        card->SendCmdRetry(0);
        g_cardCmdStep++;
        break;
    case 1:
        if (!card->IsIdleOrExhausted()) {
            return 0;
        }
        if (card->IsReplyOk() == 1) {
            g_cardCmdStep++;
            break;
        }
        Sci2Card_SetFailCode();
        return 1;
    case 2:
        if (payload == 0) {
            Command_Finish(CARDRW_OK);
            return 1;
        }
        g_cardFontTransferStartTick.m_start = OSGetTick();
        card->SendCmdPrint(g_printFontPage + 1, payload);
        g_cardCmdStep++;
        break;
    case 3:
        if (card->IsIdleOrExhausted() == 1) {
            if (!card->IsReplyOk()) {
                Sci2Card_SetFailCode();
                return 1;
            }
            if (card->IsCommandDone() == 1) {
                g_printFontPage++;
            }
            g_cardCmdStep = 2;
        }
        break;
    }
    return 0;
}

/* rewrite: 1 writes over the card in the reader (snapshot first, the card
 * marked as updating), 0 writes a new card. */
unsigned char card_save_trigger(unsigned char rewrite)
{
    Sci2Card *card;

    Command_Begin();
    if (!ServiceLatch_CheckTriggered()) {
        g_cardPrintErrorCode = CARDRW_OK;
        return 1;
    }
    card = Sci2Card_Singleton_Get();
    g_cardSaveRewrite = rewrite;
    g_cardSaveCleaning = 0;
    if (rewrite == 1) {
        card_force_backup_now();
        g_playerData.update = 1;
        card_rw_kick_state_machine();
        g_cardSaveStep = CARDSAVE_START;
        g_receiptSkipHeader = 1;
    } else {
        unsigned char goldTarai, goldKoura, goldBanana;
        g_cardCmdResult = card->SendCmdCleaning();
        g_cardSaveStep = CARDSAVE_CLEANING;
        g_cardCmdSubStep = CARDCMD_CLEANING;
        g_receiptSkipHeader = 1;
        goldTarai = OneIn(20);
        goldKoura = OneIn(20);
        goldBanana = OneIn(20);
        if (goldTarai == 1 || goldKoura == 1 || goldBanana == 1) {
            SoundMgr_PlaySE(0xab);
        }
        g_playerData.GrantSpecialItems(goldTarai, goldKoura, goldBanana, 0);
        card_force_backup_now();
    }
    g_receiptPartAtSave = RECEIPT_FULL;
    return 1;
}

/* Finishes the running write, then takes a new card. */
int CardSave_Tick_CaptureAndStart(void)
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
            card_rw_kick_state_machine();
            break;
        case CARDRW_OK:
        case CARDRW_CARD_USED_UP:
            g_playerData.update = 0;
            g_playerData.playsLeft = PLAYERDATA_CARD_PLAYS;
            CardBackup_Capture(&g_backupData.card, &g_playerData);
            card_backup();
            g_cardSaveStep = CARDSAVE_CLEANING;
            Sci2Card_BeginCleaning();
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

int CardSave_Tick_PollCleaningResult(void)
{
    Sci2Card *card;
    unsigned char status3;
    unsigned char status2;
    unsigned char status1;

    if (!ServiceLatch_CheckTriggered()) {
        g_cardPrintErrorCode = CARDRW_OK;
        return 1;
    }
    card = Sci2Card_Singleton_Get();
    if (g_cardPrintErrorCode != CARDRW_PENDING) {
        return 1;
    }
    if (g_cardCmdResult == 0) {
        g_cardCmdResult = card->SendCmdCleaning();
        return 0;
    }
    if (!card->IsIdleOrExhausted()) {
        return 0;
    }
    Sci2Card_Singleton_Get()->GetResponseStatus(&status1, &status2, &status3);
    if (!card->IsReplyOk()) {
        if (g_cardSaveCleaning == 0) {
            Sci2Card_SetFailCode();
            if (g_cardPrintErrorCode == CARDRW_CARD_EMPTY) {
                Cleaning_MarkFailed();
            }
        } else {
            if (card->IsCardEmpty() == 1) {
                Cleaning_MarkFailed();
            }
            card->ResetRetryCount();
            Command_Finish(CARDRW_OK);
        }
        g_cardCmdSubStep = CARDCMD_DONE;
        return 1;
    }
    if (card->IsCommandDone() == 1) {
        Command_Finish(CARDRW_OK);
        if (g_cardSaveCleaning == 1) {
            return 1;
        }
        g_cardInReader = 1;
        g_cardUnpackStatus = g_cardSaveRewrite == 1 ? (int)CARDREAD_REWRITTEN : (int)CARDREAD_NEW_CARD;
        g_cardSaveRewrite = 0;
        g_cardCmdResult = card->SendCmdCleaning();
        g_cardSaveCleaning = 1;
        g_cardPrintErrorCode = CARDRW_PENDING;
        CardRegister_KickoffArm();
        g_registerReceiptStep = 0;
    }
    return 0;
}

/* Card save state machine tick: runs the current step and returns its
 * result (0 when idle). */
int CardSave_Tick(void)
{
    int ret = 0;

    if (g_cardSaveStep == CARDSAVE_START) {
        ret = CardSave_Tick_CaptureAndStart();
    } else if (g_cardSaveStep == CARDSAVE_CLEANING) {
        ret = CardSave_Tick_PollCleaningResult();
    }
    return ret;
}

int CardRW_GetSubState(void)
{
    return g_cardRwSubState;
}

unsigned char CardSavedata_LoadShadow_TriggerUnused(void)
{
    /* Restore the saved fields, including both unlock flag arrays. */
    PlayerData *source = &g_backupData.card.player;
    g_playerData = *source;
    card_rw_kick_state_machine();
    return 1;
}

/* step the card read/write state machine; once it finishes,
 * keep a success code or record the failure code. */
unsigned char CardSession_PollFsmStatus(void)
{
    if (!card_rw_state_machine()) {
        return 0;
    }
    if (g_cardPrintErrorCode == CARDRW_OK) {
        g_cardPrintErrorCode = CARDRW_OK;
        return 1;
    }
    Sci2Card_SetFailCode();
    return 1;
}

/* start a cleaning command and remember whether it was sent. */
unsigned char Sci2Card_BeginCleaning(void)
{
    Command_Begin();
    g_cardCmdResult = Sci2Card_Singleton_Get()->SendCmdCleaning();
    return g_cardCmdResult;
}

/* wait for the reset command; on success clear the card state,
 * otherwise flag the error and record a failure code. */
unsigned char Sci2Card_WaitResetComplete(void)
{
    Sci2Card *card = Sci2Card_Singleton_Get();

    if (!card->IsIdleOrExhausted()) {
        return 0;
    }
    if (card->IsReplyOk() == 1) {
        g_cardUnpackStatus = CARDREAD_NONE;
        g_cardInReader = 1;
        Command_Finish(CARDRW_OK);
        g_cardReceiptTestFlag = 0;
        g_backupData.card.receiptTest = 0;
        Backup_PublishShadowCopy_Inline();
        return 1;
    }
    Cleaning_MarkFailed();
    Sci2Card_SetFailCode();
    return 1;
}

/* start a reset command and remember whether it was sent. */
unsigned char Sci2Card_BeginReset(void)
{
    Command_Begin();
    g_cardCmdResult = Sci2Card_Singleton_Get()->SendCmdReset();
    return g_cardCmdResult;
}

/* wait for the cleaning command; on success reset the cleaning
 * counter, otherwise record a failure code. */
unsigned char Sci2Card_WaitCleaningComplete(void)
{
    Sci2Card *card = Sci2Card_Singleton_Get();

    if (!card->IsIdleOrExhausted()) {
        return 0;
    }
    if (card->IsReplyOk() == 1) {
        g_cardPrintErrorCode = CARDRW_OK;
        g_backupData.card.printCount = 0;
        Backup_PublishShadowCopy();
        Backup_PublishShadowCopy_Inline();
        Command_Finish(CARDRW_OK);
        return 1;
    }
    Sci2Card_SetFailCode();
    return 1;
}

/* start a space command and remember whether it was sent. */
unsigned char Sci2Card_BeginSpace(void)
{
    Command_Begin();
    g_cardCmdResult = Sci2Card_Singleton_Get()->SendCmdSpace();
    return g_cardCmdResult;
}

/* wait for the ping reply; on success note whether a card is
 * inserted, otherwise record a failure code. */
unsigned char Sci2Card_WaitPingStatus(void)
{
    Sci2Card *card = Sci2Card_Singleton_Get();

    if (!card->IsIdleOrExhausted()) {
        return 0;
    }
    if (card->IsReplyOk() == 1) {
        g_cardPrintErrorCode = CARDRW_OK;
        g_cardUnpackStatus = CARDREAD_NONE;
        if (card->IsNoCard() == 1) {
            g_cardInReader = 0;
        } else if (card->IsCardInside() == 1) {
            g_cardInReader = 1;
        }
        Command_Finish(CARDRW_OK);
        return 1;
    }
    Sci2Card_SetFailCode();
    return 1;
}

/* arm the card registration once the service latch fires. */
void CardRegister_KickoffArm(void)
{
    if (ServiceLatch_CheckTriggered()) {
        g_registerReceiptPending = 1;
    }
}

/* print the registration receipt after a card session. */
void CardRegister_Session_Tick(void)
{
    if (!ServiceLatch_CheckTriggered() || g_abortReceiptPending == 1 ||
        g_registerReceiptStep < 0 || g_registerReceiptPending == 0) {
        return;
    }
    if (g_registerReceiptStep == 0) {
        g_cardRegisterWaitRw = 1;
    }
    if (g_cardRegisterWaitRw == 1 && !card_rw_state_machine_short()) {
        return;
    }
    if (g_playerData.cardState != CARDVER_CURRENT) {
        return;
    }
    if (++g_registerReceiptStep == 5) {
        int saved = g_cardUnpackStatus;
        bool flag = g_receiptSkipHeader != 1;
        Sci2Card_PrintReceipt_StartFlow(RECEIPT_HEADER, flag, 0);
        g_cardUnpackStatus = saved;
        g_cardRegisterWaitRw = 0;
    } else if (g_registerReceiptStep > 5) {
        if (Sci2Card_PrintReceipt_PollState() == 1) {
            if (g_cardPrintErrorCode == CARDRW_OK) {
                g_receiptPartAtSave = RECEIPT_BODY;
            }
            g_registerReceiptStep = 0;
            g_registerReceiptPending = 0;
        }
    }
}

/* abort a pending card session when the service latch fires. */
unsigned char CardSession_OnServiceTriggerAbort(void)
{
    if (!ServiceLatch_CheckTriggered()) {
        return 1;
    }
    if (g_cardInReader == 0) {
        return 1;
    }
    g_abortReceiptPending = 1;
    g_abortReceiptStep = 0;
    return 1;
}

/* drive the receipt print job: start it on the first tick, then
 * poll the printer and emit receipt lines until the job is finished. */
void Sci2Card_PollAndAdvanceState(void)
{
    if (ServiceLatch_CheckTriggered() && g_abortReceiptPending != 0) {
        if (++g_abortReceiptStep == 1) {
            Sci2Card_PrintReceipt_StartFlow(RECEIPT_BODY, 0, 0);
        } else if (g_abortReceiptStep > 1) {
            if (Sci2Card_PrintReceipt_PollState() == 1) {
                if (g_cardPrintErrorCode == CARDRW_OK) {
                    g_receiptPartAtSave = RECEIPT_RECORDS;
                }
                g_abortReceiptStep = -1;
                g_abortReceiptPending = 0;
                if (g_cardUnpackStatus != CARDREAD_NO_PLAYS && g_playerData.cardState == CARDVER_CURRENT) {
                    g_registerReceiptStep = 0;
                    g_registerReceiptPending = 1;
                }
            }
        }
    }
}

} /* extern "C" */

