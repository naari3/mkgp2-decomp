/*
 * The card reader flow, 0x80091FD4..0x80099958: the commands the card
 * pages start and poll (status, cancelling the wait for a card, taking in an
 * inserted card, reading, dispensing a new card, cleaning, eject, font
 * transfer), the write and print state machines, the save after a race, the
 * prints of the results and the name after it, and the text printed on the
 * card face (name, title, mileage, wins, ranks and records). All of it works
 * on one set of globals through the reader link Sci2Card.
 *
 * One file in the original: the callers carry whole copies of functions that
 * stand elsewhere in this range (Sci2Card_PrintCardFace_StartFlow, PollState,
 * card_send_cancel_cmd_init ...), which -inline deferred,auto makes from plain
 * calls. The functions are written last address first, because deferred
 * inlining emits them in reverse. The file name is a guess.
 */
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
#include "game/types/Stopwatch.h"
extern "C" {
#include "game/Sci2CardRW.h"
#include "game/BootDispatcher.h"
#include "game/Sci2Card.h"
#include "game/Backup.h"
#include "game/Sci2Card_CardFaceTables.h"
#include "game/GameIds.h"
#include "game/speed_curves.h" /* its tables open this unit's .rodata */
#include "game/types/teSingleton.h"
class clRankLog;
#include "game/PlayerData.h"
#include "game/RankLog.h"
#include "game/PlayerDataCard.h"
#include "game/ItemAlias.h"
int Sci2Card_BuildScoreCardFaceLine(int line);
int Sci2Card_BuildTestCardFaceLine(int line);
char *Sci2Card_BuildItemGetCardFaceLine(void);
void Sci2Card_PopulateRankRowByMode(int *, unsigned char *, unsigned char *);
unsigned char CardSave_Tick_CaptureAndStart(void);
unsigned char CardSave_Tick_PollDispenseResult(void);

/* The card face layout: one format string and its printer line per row. */
typedef struct ScoreCardFaceFormat {
    const char *format;
    unsigned char line;
    unsigned char reserved[3];
} ScoreCardFaceFormat;
static const ScoreCardFaceFormat sScoreCardFaceFormats[10] = {
    { "  \x11%-11s\x14", 0 },
    { "             %s %s", 0 },
    { "                    %s", 0 },
    { "              %5d", 0 },
    { "  %s %6s%s", 0 },
    { "  %s", 3 },
    { "  %s", 3 },
    { " %4s%2s%2s%2s%2s", 6 },
    { " %4s%2s%2s%2s%2s", 7 },
    { " %s", 9 }
};
/* element type read off the values (all small integers), not from code */
static const int sCardFaceClassedItems[67] = {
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
/* Items the card face lists apart (ItemId; 0x35 and 0x36 have no name). */
static const unsigned int sCardFaceSpecialItems[12] = {
    ITEM_JIGEN_BAKUDAN_SMALL, ITEM_HANDLE_KIN, ITEM_GOLD_BANANA, ITEM_JIGEN_BAKUDAN_BIG,
    ITEM_MEMAI_KIN, ITEM_BANANA, ITEM_JUMBO_BANANA, 0x35,
    0x36, ITEM_TARAI, ITEM_TARU, ITEM_GOROGOR_TAMAGO
};
/* .sdata 0x806CF0D0..0x806CF100: the card command settings, in this order. */
int g_cardCmdSubStep = CARDCMD_DONE;
unsigned char g_cardFaceSkipHeader = 1;
int g_cardRwSubState = CARDRWSUB_EJECTING;
int g_namePrintStep = -1;
int g_resultsPrintStep = -1;
int g_cardCmdRetriesLeft = 2;
int g_cardFacePartAtSave = CARDFACE_FULL;
int g_cardFaceMode = CARDFACE_FULL;
/* Printed on row 2 of a card marked as updated (PlayerData::update): the old
 * card of a renewal. */
const char *g_cardFaceUsedMark[2] = { "使用済", "[used]" };
int g_cardEjectRetriesLeft[2] = { 5, 0 };
/* ItemGet card-face tables (.data 0x803FFDF0): before the first function, so they precede the switch tables, and after the
 * retry title, whose strings come first in .sdata2. */
extern const char *g_cardFaceDigitGlyphs[10] = {
"０", "１", "２", "３", "４", "５", "６", "７", "８", "９"
};
static const char *sItemGetLinesJa[8] = {
"%s%s%s個                 ", "%s%s%s個 基本ｱｲﾃﾑｹﾞｯﾄ！  ", "%s%s%s個 ｺﾞｰﾙﾄﾞｱｲﾃﾑｹﾞｯﾄ！", "%s%s%s個 ﾌﾟﾗｽｱｲﾃﾑｹﾞｯﾄ！  ", "%s%s%s個 ｽﾍﾟｼｬﾙｱｲﾃﾑｹﾞｯﾄ！", "%s%s%s個 ☆残り%s個☆    ", "１１６個 ★ｱｲﾃﾑｺﾝﾌﾟﾘｰﾄ！ ", "%s%s%s個 ﾄﾘﾌﾟﾙｱｲﾃﾑｹﾞｯﾄ！ "
};
static const char *sItemGetLinesEn[8] = {
"%s%s%s                   ", "%s%s%s Basic Item Get!   ", "%s%s%s Gold Item Get!    ", "%s%s%s Plus Item Get!    ", "%s%s%s SP Item Get!      ", "%s%s%s %s more left      ", "１１６ item complete     ", "%s%s%s triple item get   "
};
/* The card state the card units share: this unit's .sbss runs from
 * 0x806D1210 to 0x806D1258 in this order. */
int g_cardPrintErrorCode;
int g_cardUnpackStatus;
int g_cardFaceLine;
unsigned char g_cardCmdResult;
int g_cardCmdStep;
unsigned char g_cardInReader;
unsigned char g_cardSaveRewrite;
unsigned char g_cardDispenserEmpty;
unsigned char g_cardEjected;
unsigned char g_resultsPrintPending;
unsigned char g_namePrintPending;
unsigned char g_cardCmdBusy;
unsigned char g_cardFaceTestPrint;
Stopwatch g_cardSaveStartTick;
unsigned char g_cardTrackBuf[0x48];
char g_cardFaceNumberText[7];
unsigned char g_cardInsertWaiting; /* the take-in command was answered with no card yet: the reader still waits, so the next try only asks for its reply again */
unsigned char g_cardInsertBusy;
int g_cardFaceHighlightLine;
int g_printFontPage;
char g_itemGetCardFaceText[64];
Stopwatch g_cardFontTransferStartTick;
unsigned char g_cardSaveRestock; /* the save sent its second dispense command, after the new card was in; its failure only marks the dispenser empty */
int g_cardSaveStep;
unsigned char g_namePrintWaitWrite;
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
    g_cardFaceTestPrint = 0;
}

/* Remembers across a power cycle that the dispenser is out of new cards
 * (the attract screen and the card menus then offer no new card). */
static inline void Dispenser_MarkEmpty(void)
{
    g_cardDispenserEmpty = 1;
    g_backupData.card.dispenserEmpty = 1;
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

/* Is this line past the part of the card face being printed? */
static inline unsigned char CardFace_IsDone(int line)
{
    unsigned char done = 0;
    if (line >= 9 && g_cardFaceMode == CARDFACE_BODY) {
        done = 1;
    } else if (line >= 10) {
        done = 1;
    } else if (line >= 2 && g_cardFaceMode == CARDFACE_HEADER) {
        done = 1;
    }
    return done;
}

/* Sends the next card-face line: the player's, or the test print's. */
static inline void CardFace_BuildLine(int line)
{
    int next;
    if (g_cardFaceTestPrint == 0) {
        next = Sci2Card_BuildScoreCardFaceLine(line);
    } else {
        next = Sci2Card_BuildTestCardFaceLine(line);
    }
    g_cardFaceLine = next;
}

/* Sends the next line, or ends the job (1) after the last one. */
static inline unsigned char CardFace_Advance(void)
{
    int line = g_cardFaceLine;
    if (CardFace_IsDone(line) == 1) {
        Command_Finish(CARDRW_OK);
        return 1;
    }
    CardFace_BuildLine(line);
    return 0;
}

static inline const char *CardFace_WinLabel(void) { if (isEnglishVersion() == 0) return "対戦レース"; return "VERSUS"; }
static inline const char *CardFace_String(int i) { return Sci2Card_GetCardFaceStringEntry(i); }

static inline struct clRankLog *CardFace_TitleTracker(void)
{
    struct clRankLog *tracker = teSingleton<clRankLog>::ms_instance;
    if (tracker == 0) return 0;
    return tracker;
}

/* The printer glyph of one cup round: blank until it is cleared. */
static inline const char *CardFace_RankText(unsigned char flag, unsigned char mode, int rank)
{
    int offset = 8;
    if (mode == 0) offset = 0;
    if (flag == 0) return "    ";
    return Sci2Card_GetCardFaceStringEntry(offset + rank);
}

/* A count of at most 999 in the printer's wide digits. */
static inline char *CardFace_Digits(int wins)
{
    char number[4];
    int i;
    memset(g_cardFaceNumberText, 0, 7);
    sprintf(number, "%3d", wins > 999 ? 999 : wins);
    for (i = 0; i < 3; i++) {
        if (number[i] != ' ')
            strcat(g_cardFaceNumberText, g_cardFaceDigitGlyphs[number[i] - '0']);
        else
            strcat(g_cardFaceNumberText, "  ");
    }
    return g_cardFaceNumberText;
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
static inline void CardSM_CountPrint(void)
{
    BackupData *backup = &g_backupData;
    ++backup->card.printCount;
    if (backup->card.printCount > 200) {
        backup->card.printCount = 200;
    }
    Backup_PublishShadowCopy_Inline();
}

/* No reader: the command counts as done, with no card inside. */
static inline void CardInsert_Skip(void)
{
    g_cardCmdBusy = 1;
    g_cardCmdResult = 0;
    g_cardCmdRetriesLeft = CARDCMD_RETRIES;
    g_cardInReader = 0;
    g_cardUnpackStatus = CARDREAD_NONE;
    g_cardPrintErrorCode = CARDRW_OK;
}

/* Sends the take-in command, or, while the reader still waits for a card
 * from the last one, asks for its reply again. */
static inline void CardInsert_Send(void)
{
    Sci2Card *card = Sci2Card_Singleton_Get();
    if (g_cardInsertWaiting == 0) {
        g_cardPrintErrorCode = CARDRW_PENDING;
        g_cardCmdBusy = 1;
        g_cardCmdResult = 0;
        g_cardCmdResult = card->SendCmdOptions(0, 1);
    } else {
        Command_Begin();
        card->AskReplyAgain();
    }
}

static inline unsigned char CardInsert_Begin(void)
{
    g_cardInsertBusy = 1;
    if (!CardRw_IsOn()) {
        CardInsert_Skip();
        return 1;
    }
    CardInsert_Send();
    return 1;
}

/* Which card-face line an item belongs to (-1: none). */
static inline int CardFace_ItemClass(int item)
{
    signed char alias;
    int source = ItemAlias_DestToSource(item, &alias);
    int i;
    for (i = 0; i < 67; i++) {
        if (source == sCardFaceClassedItems[i]) return alias;
    }
    if (alias == 1) return 2;
    return -1;
}

static inline unsigned char CardFace_IsSpecialItem(int item)
{
    int i;
    for (i = 0; i < 12; i++) {
        if (item == (int)sCardFaceSpecialItems[i]) return 1;
    }
    return 0;
}

/* The rounds of the last cup that the player has cleared. */
void Sci2Card_PopulateRankRowByMode(int *key, unsigned char *ranks, unsigned char *mode)
{
    PlayerData *alt = &g_playerDataBackup;
    PlayerData *data = &g_playerData;
    unsigned char *rank = ranks;
    for (int i = 0; i < 8; i++) *rank++ = 0;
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

/* The card-face line with the item count. */
char *Sci2Card_BuildItemGetCardFaceLine(void)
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
        int itemClass = CardFace_ItemClass(g_playerData.lastGetItem);
        if (itemClass >= 0 && itemClass <= 1) ordinary = 1;
        if (CardFace_IsSpecialItem(player->lastGetItem) == 1) special = 1;
    }
    memset(g_itemGetCardFaceText, 0, 64);
    if (count / 100 == 0)
        hundreds = "";
    else
        hundreds = g_cardFaceDigitGlyphs[count / 100];
    if (count < 10)
        tens = "  ";
    else
        tens = g_cardFaceDigitGlyphs[(count / 10) % 10];
    if (count <= 0)
        ones = "  ";
    else
        ones = g_cardFaceDigitGlyphs[count % 10];
    if (g_playerData.playsLeft >= 49 && extra == 1) {
        if (isEnglishVersion() == 0) {
            sprintf(g_itemGetCardFaceText, sItemGetLinesJa[2], hundreds, tens, ones);
        } else {
            sprintf(g_itemGetCardFaceText, sItemGetLinesEn[2], hundreds, tens, ones);
        }
    } else if (g_playerData.playsLeft >= 49 && count == 14) {
        if (isEnglishVersion() == 0) {
            sprintf(g_itemGetCardFaceText, sItemGetLinesJa[1], hundreds, tens, ones);
        } else {
            sprintf(g_itemGetCardFaceText, sItemGetLinesEn[1], hundreds, tens, ones);
        }
    } else if (ordinary == 1) {
        if (isEnglishVersion() == 0) {
            sprintf(g_itemGetCardFaceText, sItemGetLinesJa[4], hundreds, tens, ones);
        } else {
            sprintf(g_itemGetCardFaceText, sItemGetLinesEn[4], hundreds, tens, ones);
        }
    } else if (special == 1) {
        if (isEnglishVersion() == 0) {
            sprintf(g_itemGetCardFaceText, sItemGetLinesJa[7], hundreds, tens, ones);
        } else {
            sprintf(g_itemGetCardFaceText, sItemGetLinesEn[7], hundreds, tens, ones);
        }
    } else if (remaining <= 5) {
        if (isEnglishVersion() == 0) {
            sprintf(g_itemGetCardFaceText, sItemGetLinesJa[5], hundreds, tens, ones, g_cardFaceDigitGlyphs[remaining]);
        } else {
            sprintf(g_itemGetCardFaceText, sItemGetLinesEn[5], hundreds, tens, ones, g_cardFaceDigitGlyphs[remaining]);
        }
    } else {
        if (isEnglishVersion() == 0) {
            sprintf(g_itemGetCardFaceText, sItemGetLinesJa[0], hundreds, tens, ones);
        } else {
            sprintf(g_itemGetCardFaceText, sItemGetLinesEn[0], hundreds, tens, ones);
        }
    }
    return g_itemGetCardFaceText;
}

/* Before a new card job: a fresh retry count, the result back to
 * CARDRW_PENDING and no card data read yet. */
void Sci2Card_ResetRetryAndStatus(void)
{
    if (CardRw_IsOn()) {
        Sci2Card_Singleton_Get()->ResetRetryCount();
        g_cardPrintErrorCode = CARDRW_PENDING;
        g_cardUnpackStatus = CARDREAD_NONE;
    }
}

/* The last card job's result: CARDRW_PENDING while it runs, else a
 * CardRwResult (CardRwResult.h). */
int Sci2Card_GetPrintErrorCode(void)
{
    return g_cardPrintErrorCode;
}

/* 2 while a card command is under way, else 0 (see Sci2CardRW.h). */
int Sci2Card_GetCommandRunning(void)
{
    Sci2Card *card;
    unsigned char status1;
    unsigned char status2;
    unsigned char status3;
    if (!CardRw_IsOn()) {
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

unsigned char Sci2Card_IsDispenserEmpty(void)
{
    return g_cardDispenserEmpty;
}

void Sci2Card_SetDispenserEmpty(void)
{
    g_cardDispenserEmpty = 1;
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

/* Sends the eject (command 0x80). With the reader off the job ends at once
 * with CARDRW_OK, as in every job below. */
unsigned char card_eject_init(void)
{
    Command_Begin();
    if (!CardRw_IsOn()) {
        g_cardPrintErrorCode = CARDRW_OK;
        return 1;
    }
    g_cardEjected = 0;
    g_cardCmdResult = Sci2Card_Singleton_Get()->Eject();
    g_cardFaceSkipHeader = 0;
    return 1;
}

/* Polls the eject: sends it again while a card is still inside (5 tries,
 * then CARDRW_ERR_EJECT_JAM) and asks the status until the reader reports
 * no card. Returns 1 once the job is over, the result in
 * g_cardPrintErrorCode, as every poll below. */
unsigned char card_eject_state_machine(void)
{
    Sci2Card *card;
    if (!CardRw_IsOn()) {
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
                    g_cardFaceTestPrint = 0;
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
                card->SendCmdStatus();
            }
        }
    } else if (card->IsIdleOrExhausted() == 1) {
        if (!card->IsReplyOk()) {
            if (--g_cardEjectRetriesLeft[0] > 0) {
                g_cardFaceTestPrint = 0;
                card_eject_init();
                return 0;
            }
            g_cardPrintErrorCode = CARDRW_ERR_EJECT_JAM;
            return 1;
        }
        if (card->IsCardInside() == 1) {
            g_cardEjected = 0;
            g_cardFaceTestPrint = 0;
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
        card->SendCmdStatus();
    }
    return 0;
}

/* Starts the take-in of an inserted card (command 0x33 with options 0, 1),
 * or only asks for the reply again while the reader still waits for a
 * card (g_cardInsertWaiting). Does nothing while one is under way. */
unsigned char card_send_insert_cmd_init(void)
{
    if (g_cardInsertBusy == 1) {
        return 1;
    }
    g_cardInsertBusy = 1;
    if (!CardRw_IsOn()) {
        CardInsert_Skip();
        return 1;
    }
    CardInsert_Send();
    return 1;
}

/* Polls the take-in: CARDRW_OK with a card in, CARDRW_NO_CARD while the
 * reader waits for one (g_cardInsertWaiting), CARDRW_ERR_JAM after the
 * retries of a bad reply run out. */
unsigned char card_insert_state_machine(void)
{
    Sci2Card *card;
    if (!CardRw_IsOn()) {
        g_cardInReader = 0;
        g_cardUnpackStatus = CARDREAD_NONE;
        g_cardPrintErrorCode = CARDRW_OK;
        g_cardInsertBusy = 0;
        return 1;
    }
    if (g_cardPrintErrorCode != CARDRW_PENDING) {
        return 1;
    }
    card = Sci2Card_Singleton_Get();
    if (g_cardCmdResult == 0) {
        g_cardCmdResult = CardInsert_Begin();
        return 0;
    }
    if (card->IsIdleOrExhausted() == 1) {
        if (card->IsReplyNoCard() == 1) {
            Command_Finish(CARDRW_NO_CARD);
            if (--g_cardCmdRetriesLeft <= 0) {
                g_cardPrintErrorCode = CARDRW_ERR_JAM;
            }
            g_cardInsertWaiting = 0;
        } else if (!card->IsReplyOk()) {
            Command_Finish(CARDRW_NO_CARD);
            g_cardInsertWaiting = 0;
            if (--g_cardCmdRetriesLeft <= 0) {
                g_cardPrintErrorCode = CARDRW_ERR_JAM;
            }
        } else if (card->IsCardInside() == 1) {
            g_cardInReader = 1;
            g_cardInsertWaiting = 0;
            g_cardFaceSkipHeader = 0;
            Command_Finish(CARDRW_OK);
        } else {
            g_cardInsertWaiting = 1;
            Command_Finish(CARDRW_NO_CARD);
        }
        g_cardInsertBusy = 0;
        return 1;
    }
    return 0;
}

/* Forgets the waiting take-in command unless a card is in. */
void card_clear_insert_waiting(void)
{
    if (g_cardInReader == 0) {
        g_cardInsertWaiting = 0;
    }
}

/* Stops the reader waiting for a card (command 0x40); nothing to do when a
 * card is already in. */
unsigned char card_send_cancel_cmd_init(void)
{
    Command_Begin();
    if (!CardRw_IsOn()) {
        g_cardPrintErrorCode = CARDRW_OK;
        return 1;
    }
    if (g_cardInReader == 1) {
        return 1;
    }
    g_cardCmdStep = 0;
    g_cardCmdResult = Sci2Card_Singleton_Get()->SendCmdCancel();
    return 1;
}

/* Polls the cancel; with a card already in there is nothing to cancel. */
unsigned char card_cancel_state_machine(void)
{
    Sci2Card *card;
    if (!CardRw_IsOn() || g_cardInReader == 1) {
        g_cardPrintErrorCode = CARDRW_OK;
        g_cardInReader = 0;
        return 1;
    }
    if (g_cardPrintErrorCode != CARDRW_PENDING) {
        return 1;
    }
    card = Sci2Card_Singleton_Get();
    if (g_cardCmdResult == 0) {
        g_cardCmdResult = card_send_cancel_cmd_init();
    }
    if (card->IsIdleOrExhausted() == 1) {
        if (!card->IsReplyOk()) {
            Sci2Card_SetFailCode();
            if (g_cardPrintErrorCode == CARDRW_ERR_EJECT_JAM) {
                g_cardInsertWaiting = 0;
            }
            return 1;
        }
        g_cardInsertWaiting = 0;
        Command_Finish(CARDRW_OK);
        return 1;
    }
    if (!card->IsReplyOk()) {
        Sci2Card_SetFailCode();
    }
    return 0;
}

unsigned char card_is_ejected(void)
{
    return g_cardEjected != 0;
}

/* Sends the read (command 0x33 with options 1, 0). */
unsigned char card_send_read_cmd_start(void)
{
    Command_Begin();
    if (!CardRw_IsOn()) {
        g_cardPrintErrorCode = CARDRW_OK;
        return 1;
    }
    g_cardCmdResult = Sci2Card_Singleton_Get()->SendCmdOptions(1, 0);
    return 1;
}

/* Waits for the read, unpacks the track into g_playerData and sets
 * g_cardUnpackStatus; the result says whether the card can be played. */
unsigned char card_read_state_machine(void)
{
    Sci2Card *card;

    if (!CardRw_IsOn()) {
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

/* Sends the read like card_send_read_cmd_start and also drops a queued
 * name print. */
unsigned char card_send_read_cmd_init(void)
{
    Command_Begin();
    if (!CardRw_IsOn()) {
        g_cardPrintErrorCode = CARDRW_OK;
    } else {
        Sci2Card *card = Sci2Card_Singleton_Get();
        g_cardCmdResult = card->SendCmdOptions(1, 0);
    }
    g_namePrintStep = -1;
    return 1;
}

/* card_read_state_machine; a good read of a card with plays left lets the
 * name print start again. */
unsigned char card_read_tick(void)
{
    if (!CardRw_IsOn()) {
        return 1;
    }
    if (card_read_state_machine() == 1) {
        if (g_cardPrintErrorCode == CARDRW_OK && g_cardUnpackStatus != CARDREAD_NO_PLAYS) {
            g_namePrintStep = 0;
        }
        return 1;
    }
    return 0;
}

/* Starts card_rw_state_machine; not while the results print is queued. */
unsigned char card_rw_kick_state_machine(void)
{
    if (g_resultsPrintPending == 1) {
        return 0;
    }
    g_cardSaveStartTick.m_start = OSGetTick();
    Command_Begin();
    if (!CardRw_IsOn()) {
        g_cardPrintErrorCode = CARDRW_OK;
        return 1;
    }
    g_cardEjected = 0;
    g_cardCmdStep = 0;
    g_cardRwSubState = CARDRWSUB_IDLE;
    card_rw_state_machine();
    return 1;
}

/* Writes the card, prints its face and ejects it. */
unsigned char card_rw_state_machine(void)
{
    if (!CardRw_IsOn()) {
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
        Sci2Card_PrintCardFace_StartFlow(g_cardFacePartAtSave, g_cardFaceSkipHeader != 1, 0);
        g_cardCmdStep++;
        /* fall through */
    case 3:
        if (Sci2Card_PrintCardFace_PollState() != 1) {
            break;
        }
        if (g_cardPrintErrorCode != CARDRW_OK) {
            return 1;
        }
        {
            BackupData *backup = &g_backupData;
            CardSM_CountPrint();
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
            g_cardFacePartAtSave = CARDFACE_FULL;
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

/* Writes the card and prints its face; the card stays in. */
unsigned char card_rw_state_machine_short(void)
{
    if (!CardRw_IsOn()) {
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
        Sci2Card_PrintCardFace_StartFlow(g_cardFacePartAtSave, g_cardFaceSkipHeader != 1, 0);
        g_cardCmdStep++;
        /* fall through */
    case 3:
        if (Sci2Card_PrintCardFace_PollState() != 1) {
            break;
        }
        if (g_cardPrintErrorCode != CARDRW_OK) {
            return 1;
        }
        {
            BackupData *backup = &g_backupData;
            CardSM_CountPrint();
            if (g_cardSaveRewrite == 1) {
                CardSM_SaveWrittenPlayer(backup, &g_playerData);
            }
        }

        g_cardFacePartAtSave = CARDFACE_FULL;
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
    if (!CardRw_IsOn()) {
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
            g_cardFacePartAtSave = CARDFACE_FULL;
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

/* Packs g_playerData (card_pack) and sends it as the card's track data
 * (command 0x53). */
unsigned char Sci2Card_WriteTrackData_StartFlow(void)
{
    Command_Begin();
    if (!CardRw_IsOn()) {
        g_cardPrintErrorCode = CARDRW_OK;
        return 1;
    }
    card_pack(&g_playerData, g_cardTrackBuf, 1);
    g_cardCmdResult = Sci2Card_Singleton_Get()->SendTrackData(g_cardTrackBuf, CARD_TRACK_BYTES, 0);
    return 1;
}

/* Polls the track write. */
unsigned char Sci2Card_WriteTrackData_PollState(void)
{
    Sci2Card *card;
    if (!CardRw_IsOn()) {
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

/* Sends one line of the player's card face; returns the next line. */
int Sci2Card_BuildScoreCardFaceLine(int line)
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
        if (g_cardSaveRewrite == 0) card->SendCmdErase(12, 1);
        return line + 1;
    }
    memset(output, 0, sizeof(output));
    switch (line) {
    case 0:
        memset(row, 0, sizeof(row));
        sprintf(output, sScoreCardFaceFormats[line].format, &g_playerData);
        if (g_cardFaceHighlightLine == line) highlight = 1;
        strcat(output, "\r");
        line++;
        break;
    case 1:
        memset(row, 0, sizeof(row));
        sprintf(scratch, "   ");
        {
            const char *text;
            if (isEnglishVersion() == 0)
                text = Sci2Card_GetCardFaceStringEntry(22);
            else
                text = Sci2Card_GetCardFaceStringEntry(23);
            sprintf(row, sScoreCardFaceFormats[line].format, text, scratch);
        }
        if (g_cardFaceHighlightLine == line) highlight = 1;
        strcat(output, row);
        strcat(output, "\r\r");
        line++;
        break;
    case 2:
        memset(row, 0, sizeof(row));
        if (g_cardFaceHighlightLine == line) highlight = 1;
        {
            const char *title;
            if (g_playerData.update == 0)
                title = "";
            else
                title = g_cardFaceUsedMark[isEnglishVersion()];
            sprintf(row, sScoreCardFaceFormats[line].format, title);
        }
        strcat(output, row);
        strcat(output, "\r");
        line++;
    case 3:
        memset(row, 0, sizeof(row));
        if (g_cardFaceHighlightLine == line) highlight = 1;
        sprintf(row, sScoreCardFaceFormats[line].format, GetCoinMilage(&g_playerData));
        strcat(output, row);
        strcat(output, "\r");
        line++;
    case 4:
        if (g_playerData.wins != 0) {
            const char *label;
            const char *digits;
            const char *suffix;
            memset(row, 0, sizeof(row));
            label = CardFace_WinLabel();
            digits = CardFace_Digits(g_playerData.wins);
            suffix = isEnglishVersion() == 0 ? "勝" : "Wins";
            sprintf(row, sScoreCardFaceFormats[line].format, label, digits, suffix);
            if (g_cardFaceHighlightLine == line) highlight = 1;
            strcat(output, row);
            strcat(output, "\r");
        } else
            strcat(output, "\r");
        line++;
        break;
    case 5:
        memset(row, 0, sizeof(row));
        if (g_cardFaceHighlightLine == line) highlight = 1;
        {
            struct clRankLog *title = CardFace_TitleTracker();
            const char *text;
            if (title == 0)
                text = "";
            else
                text = title->GetTitleNameGlobal();
            sprintf(row, sScoreCardFaceFormats[line].format, text);
        }
        strcat(output, row);
        strcat(output, "\r");
        line++;
    case 6:
        memset(row, 0, sizeof(row));
        if (g_cardFaceHighlightLine == line) highlight = 1;
        sprintf(row, sScoreCardFaceFormats[line].format, Sci2Card_BuildItemGetCardFaceLine());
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
            a = CardFace_RankText(ranks[6], mode, 6);
            b = CardFace_RankText(ranks[0], mode, 0);
            c = CardFace_RankText(ranks[7], mode, 7);
            d = CardFace_RankText(ranks[1], mode, 1);
            sprintf(row, sScoreCardFaceFormats[line].format, Sci2Card_GetCardFaceStringEntry(key7 * 2 + 16), a, b, c, d);
        }
        if (g_cardFaceHighlightLine == line) highlight = 1;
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
            a = CardFace_RankText(ranks[2], mode, 2);
            b = CardFace_RankText(ranks[3], mode, 3);
            c = CardFace_RankText(ranks[4], mode, 4);
            d = CardFace_RankText(ranks[5], mode, 5);
            sprintf(row, sScoreCardFaceFormats[line].format, Sci2Card_GetCardFaceStringEntry(key8 * 2 + 17), a, b, c, d);
        }
        if (g_cardFaceHighlightLine == line) highlight = 1;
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
            if (g_cardFaceHighlightLine == line) highlight = 1;
            player = &g_playerData;
            TaPassword_Clear();
            record = TaPassword_GetSavedText();
            if (record == 0) {
                TaPassword_Build(player->name, player->character, player->kart, player->ccClass,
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
    card->SendCmdPrintLine(output, (unsigned char)(sScoreCardFaceFormats[line - 1].line + 1), final, highlight);
    return line;
}

/* Sends one line of the test print; returns the next line. */
int Sci2Card_BuildTestCardFaceLine(int line)
{
    char output[0x1400];
    char scratch[0x200];
    unsigned char finish = 0;
    unsigned char update = 0;
    Sci2Card *card = Sci2Card_Singleton_Get();
    if (line < 0) {
        if (g_cardSaveRewrite == 0) card->SendCmdErase(12, 1);
        return line + 1;
    }
    memset(output, 0, sizeof(output));
    switch (line) {
    case 0:
        memset(scratch, 0, sizeof(scratch));
        sprintf(output, sScoreCardFaceFormats[line].format, "ＮＡＭＣＯ");
        if (g_cardFaceHighlightLine == line) update = 1;
        strcat(output, "\r");
        ++line;
        break;
    case 1: {
        const char *text;
        memset(scratch, 0, sizeof(scratch));
        if (isEnglishVersion() == 0)
            text = Sci2Card_GetCardFaceStringEntry(22);
        else
            text = Sci2Card_GetCardFaceStringEntry(23);
        sprintf(scratch, sScoreCardFaceFormats[line].format, text, "   ");
        if (g_cardFaceHighlightLine == line) update = 1;
        strcat(output, scratch);
        strcat(output, "\r\r");
        ++line;
        break;
    }
    case 2:
        memset(scratch, 0, sizeof(scratch));
        if (g_cardFaceHighlightLine == line) update = 1;
        {
            const char *text = g_cardFaceUsedMark[isEnglishVersion()];
            sprintf(scratch, sScoreCardFaceFormats[line].format, text);
        }
        strcat(output, scratch);
        strcat(output, "\r");
        ++line;
    case 3:
        memset(scratch, 0, sizeof(scratch));
        if (g_cardFaceHighlightLine == line) update = 1;
        sprintf(scratch, sScoreCardFaceFormats[line].format, 99999);
        strcat(output, scratch);
        strcat(output, "\r");
        ++line;
    case 4: {
        const char *label;
        char *digits;
        const char *suffix;
        memset(scratch, 0, sizeof(scratch));
        label = CardFace_WinLabel();
        digits = CardFace_Digits(999);
        suffix = isEnglishVersion() == 0 ? "勝" : "Wins";
        sprintf(scratch, sScoreCardFaceFormats[line].format, label, digits, suffix);
        if (g_cardFaceHighlightLine == line) update = 1;
        strcat(output, scratch);
        strcat(output, "\r");
        ++line;
        break;
    }
    case 5:
        memset(scratch, 0, sizeof(scratch));
        if (g_cardFaceHighlightLine == line) update = 1;
        sprintf(scratch, sScoreCardFaceFormats[line].format, "TEST PRINT");
        strcat(output, scratch);
        strcat(output, "\r");
        ++line;
    case 6:
        memset(scratch, 0, sizeof(scratch));
        if (g_cardFaceHighlightLine == line) update = 1;
        sprintf(scratch, sScoreCardFaceFormats[line].format, "ＴＥＳＴ　ＰＲＩＮＴ");
        strcat(output, scratch);
        strcat(output, "\r\r");
        ++line;
        break;
    case 7: {
        const char *a, *b, *c, *d;
        memset(scratch, 0, sizeof(scratch));
        a = CardFace_String(6);
        b = CardFace_String(0);
        c = CardFace_String(7);
        d = CardFace_String(1);
        sprintf(scratch, sScoreCardFaceFormats[line].format, Sci2Card_GetCardFaceStringEntry(18), a, b, c, d);
        if (g_cardFaceHighlightLine == line) update = 1;
        strcat(output, scratch);
        strcat(output, "\r");
        ++line;
        break;
    }
    case 8: {
        const char *a, *b, *c, *d;
        memset(scratch, 0, sizeof(scratch));
        a = CardFace_String(2);
        b = CardFace_String(3);
        c = CardFace_String(4);
        d = CardFace_String(5);
        sprintf(scratch, sScoreCardFaceFormats[line].format, Sci2Card_GetCardFaceStringEntry(19), a, b, c, d);
        if (g_cardFaceHighlightLine == line) update = 1;
        strcat(output, scratch);
        strcat(output, "\r");
        ++line;
        break;
    }
    case 9: {
        finish = 1;
        memset(scratch, 0, sizeof(scratch));
        if (g_cardFaceHighlightLine == line) update = 1;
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
    card->SendCmdPrintLine(output,
        (unsigned char)(sScoreCardFaceFormats[line - 1].line + 1),
        finish, update);
    return line;
}

/* start a card-face print job of the given mode. */
unsigned char Sci2Card_PrintCardFace_StartFlow(int mode, bool header, unsigned char testPrint)
{
    g_cardFaceTestPrint = testPrint;
    if (!CardRw_IsOn()) {
        g_cardCmdBusy = 1;
        g_cardCmdResult = 0;
        g_cardCmdRetriesLeft = CARDCMD_RETRIES;
        g_cardPrintErrorCode = CARDRW_OK;
        return 1;
    }
    g_cardFaceMode = mode;
    Command_Begin();
    g_cardFaceLine = 0;
    g_cardFaceHighlightLine = 0;
    Sci2Card_Singleton_Get();
    if (g_cardFaceMode == CARDFACE_HEADER || g_cardFaceMode == CARDFACE_FULL) {
        if (header == 1) {
            CardFace_BuildLine(-3);
        } else {
            CardFace_BuildLine(0);
        }
    } else {
        g_cardFaceLine = g_cardFaceMode == CARDFACE_RECORDS ? 9 : 2;
        if (CardFace_Advance() == 1) {
            return 1;
        }
    }
    return 1;
}

/* poll the card printer; returns 1 once the job is over. */
unsigned char Sci2Card_PrintCardFace_PollState(void)
{
    Sci2Card *card;

    if (!CardRw_IsOn()) {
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
            if (CardFace_Advance() == 1) {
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
    if (!CardRw_IsOn()) {
        Command_Begin();
        g_cardPrintErrorCode = CARDRW_OK;
        return 1;
    }
    g_cardFacePartAtSave = CARDFACE_FULL;
    Command_Begin();
    g_cardCmdStep = 0;
    g_printFontPage = 0;
    return 1;
}

/* send the card-face font to the printer one page at a time. */
unsigned char CardPrintJob_TickFontTransfer(void)
{
    Sci2Card *card;
    void *payload;

    if (!CardRw_IsOn()) {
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
        card->SendCmdInit(0);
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
        card->SendCmdRegisterFont(g_printFontPage + 1, payload);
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

/* rewrite 1 renews the card in the reader: it is written marked as updated
 * (read again it is CARDREAD_UPDATE_PENDING) and ejected, then a new card
 * with the full plays is dispensed (CardSave_Tick_CaptureAndStart). 0 sells
 * a new card: it is dispensed at once, with a 1 in 20 chance of each gold
 * item. */
unsigned char card_save_trigger(unsigned char rewrite)
{
    Sci2Card *card;

    Command_Begin();
    if (!CardRw_IsOn()) {
        g_cardPrintErrorCode = CARDRW_OK;
        return 1;
    }
    card = Sci2Card_Singleton_Get();
    g_cardSaveRewrite = rewrite;
    g_cardSaveRestock = 0;
    if (rewrite == 1) {
        card_force_backup_now();
        g_playerData.update = 1;
        card_rw_kick_state_machine();
        g_cardSaveStep = CARDSAVE_START;
        g_cardFaceSkipHeader = 1;
    } else {
        unsigned char goldTarai, goldKoura, goldBanana;
        g_cardCmdResult = card->SendCmdDispense();
        g_cardSaveStep = CARDSAVE_DISPENSE;
        g_cardCmdSubStep = CARDCMD_DISPENSE;
        g_cardFaceSkipHeader = 1;
        goldTarai = OneIn(20);
        goldKoura = OneIn(20);
        goldBanana = OneIn(20);
        if (goldTarai == 1 || goldKoura == 1 || goldBanana == 1) {
            SoundMgr_PlaySE(0xab);
        }
        g_playerData.GrantSpecialItems(goldTarai, goldKoura, goldBanana, 0);
        card_force_backup_now();
    }
    g_cardFacePartAtSave = CARDFACE_FULL;
    return 1;
}

/* Finishes the running write, then takes a new card. */
unsigned char CardSave_Tick_CaptureAndStart(void)
{
    if (!CardRw_IsOn()) {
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
            g_cardSaveStep = CARDSAVE_DISPENSE;
            Sci2Card_BeginDispense();
            g_cardCmdSubStep = CARDCMD_DISPENSE;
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

/* Dispenses the new card (command 0xB0). Once it is out it counts as in
 * the reader, a new or a renewed card (CARDREAD_NEW_CARD / _REWRITTEN),
 * the name print is queued, and a second dispense goes out
 * (g_cardSaveRestock) whose failure only marks the dispenser empty. */
unsigned char CardSave_Tick_PollDispenseResult(void)
{
    Sci2Card *card;
    unsigned char status3;
    unsigned char status2;
    unsigned char status1;

    if (!CardRw_IsOn()) {
        g_cardPrintErrorCode = CARDRW_OK;
        return 1;
    }
    card = Sci2Card_Singleton_Get();
    if (g_cardPrintErrorCode != CARDRW_PENDING) {
        return 1;
    }
    if (g_cardCmdResult == 0) {
        g_cardCmdResult = card->SendCmdDispense();
        return 0;
    }
    if (!card->IsIdleOrExhausted()) {
        return 0;
    }
    Sci2Card_Singleton_Get()->GetResponseStatus(&status1, &status2, &status3);
    if (!card->IsReplyOk()) {
        if (g_cardSaveRestock == 0) {
            Sci2Card_SetFailCode();
            if (g_cardPrintErrorCode == CARDRW_CARD_EMPTY) {
                Dispenser_MarkEmpty();
            }
        } else {
            if (card->IsCardEmpty() == 1) {
                Dispenser_MarkEmpty();
            }
            card->ResetRetryCount();
            Command_Finish(CARDRW_OK);
        }
        g_cardCmdSubStep = CARDCMD_DONE;
        return 1;
    }
    if (card->IsCommandDone() == 1) {
        Command_Finish(CARDRW_OK);
        if (g_cardSaveRestock == 1) {
            return 1;
        }
        g_cardInReader = 1;
        g_cardUnpackStatus = g_cardSaveRewrite == 1 ? (int)CARDREAD_REWRITTEN : (int)CARDREAD_NEW_CARD;
        g_cardSaveRewrite = 0;
        g_cardCmdResult = card->SendCmdDispense();
        g_cardSaveRestock = 1;
        g_cardPrintErrorCode = CARDRW_PENDING;
        CardPrint_QueueName();
        g_namePrintStep = 0;
    }
    return 0;
}

/* Card save state machine tick: runs the current step and returns its
 * result (0 when idle). */
unsigned char CardSave_Tick(void)
{
    unsigned char ret = 0;

    if (g_cardSaveStep == CARDSAVE_START) {
        ret = CardSave_Tick_CaptureAndStart();
    } else if (g_cardSaveStep == CARDSAVE_DISPENSE) {
        ret = CardSave_Tick_PollDispenseResult();
    }
    return ret;
}

int CardRW_GetSubState(void)
{
    return g_cardRwSubState;
}

/* Takes the player record back from the backup and starts writing it to
 * the card (card_rw_kick_state_machine). Only g_cardRwTopSteps lists it, and
 * the service page that runs that table starts at its eject step, so
 * nothing reaches it. */
unsigned char card_rw_rewrite_from_backup(void)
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

/* start dispensing a new card (command 0xB0) and remember whether it was
 * sent. */
unsigned char Sci2Card_BeginDispense(void)
{
    Command_Begin();
    g_cardCmdResult = Sci2Card_Singleton_Get()->SendCmdDispense();
    return g_cardCmdResult;
}

/* wait for the dispense; on success the new card is in the reader and the
 * dispenser is not empty, otherwise mark it empty and record a failure
 * code. */
unsigned char Sci2Card_WaitDispenseComplete(void)
{
    Sci2Card *card = Sci2Card_Singleton_Get();

    if (!card->IsIdleOrExhausted()) {
        return 0;
    }
    if (card->IsReplyOk() == 1) {
        g_cardUnpackStatus = CARDREAD_NONE;
        g_cardInReader = 1;
        Command_Finish(CARDRW_OK);
        g_cardDispenserEmpty = 0;
        g_backupData.card.dispenserEmpty = 0;
        Backup_PublishShadowCopy_Inline();
        return 1;
    }
    Dispenser_MarkEmpty();
    Sci2Card_SetFailCode();
    return 1;
}

/* start a cleaning (command 0xA0, with the cleaning card inserted) and
 * remember whether it was sent. */
unsigned char Sci2Card_BeginClean(void)
{
    Command_Begin();
    g_cardCmdResult = Sci2Card_Singleton_Get()->SendCmdClean();
    return g_cardCmdResult;
}

/* wait for the cleaning; on success reset the count of prints since the
 * last cleaning, otherwise record a failure code. */
unsigned char Sci2Card_WaitCleanComplete(void)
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

/* start a status query (command 0x20) and remember whether it was sent. */
unsigned char Sci2Card_BeginStatus(void)
{
    Command_Begin();
    g_cardCmdResult = Sci2Card_Singleton_Get()->SendCmdStatus();
    return g_cardCmdResult;
}

/* wait for the status reply; on success note whether a card is
 * inserted, otherwise record a failure code. */
unsigned char Sci2Card_WaitStatus(void)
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

/* Queues the print of the name (lines 0-1) on the card face. */
void CardPrint_QueueName(void)
{
    if (CardRw_IsOn()) {
        g_namePrintPending = 1;
    }
}

/* Prints the queued name lines once the card write is over and the
 * results are not being printed. */
void CardPrint_TickName(void)
{
    if (!CardRw_IsOn() || g_resultsPrintPending == 1 ||
        g_namePrintStep < 0 || g_namePrintPending == 0) {
        return;
    }
    if (g_namePrintStep == 0) {
        g_namePrintWaitWrite = 1;
    }
    if (g_namePrintWaitWrite == 1 && !card_rw_state_machine_short()) {
        return;
    }
    if (g_playerData.cardState != CARDVER_CURRENT) {
        return;
    }
    if (++g_namePrintStep == 5) {
        int saved = g_cardUnpackStatus;
        bool flag = g_cardFaceSkipHeader != 1;
        Sci2Card_PrintCardFace_StartFlow(CARDFACE_HEADER, flag, 0);
        g_cardUnpackStatus = saved;
        g_namePrintWaitWrite = 0;
    } else if (g_namePrintStep > 5) {
        if (Sci2Card_PrintCardFace_PollState() == 1) {
            if (g_cardPrintErrorCode == CARDRW_OK) {
                g_cardFacePartAtSave = CARDFACE_BODY;
            }
            g_namePrintStep = 0;
            g_namePrintPending = 0;
        }
    }
}

/* Queues the print of the race results (lines 2-8) when a card is in. */
unsigned char CardPrint_QueueResults(void)
{
    if (!CardRw_IsOn()) {
        return 1;
    }
    if (g_cardInReader == 0) {
        return 1;
    }
    g_resultsPrintPending = 1;
    g_resultsPrintStep = 0;
    return 1;
}

/* Prints the queued results lines, then queues the name lines when the card
 * holds current, played data. */
void CardPrint_TickResults(void)
{
    if (CardRw_IsOn() && g_resultsPrintPending != 0) {
        if (++g_resultsPrintStep == 1) {
            Sci2Card_PrintCardFace_StartFlow(CARDFACE_BODY, 0, 0);
        } else if (g_resultsPrintStep > 1) {
            if (Sci2Card_PrintCardFace_PollState() == 1) {
                if (g_cardPrintErrorCode == CARDRW_OK) {
                    g_cardFacePartAtSave = CARDFACE_RECORDS;
                }
                g_resultsPrintStep = -1;
                g_resultsPrintPending = 0;
                if (g_cardUnpackStatus != CARDREAD_NO_PLAYS && g_playerData.cardState == CARDVER_CURRENT) {
                    g_namePrintStep = 0;
                    g_namePrintPending = 1;
                }
            }
        }
    }
}

} /* extern "C" */

