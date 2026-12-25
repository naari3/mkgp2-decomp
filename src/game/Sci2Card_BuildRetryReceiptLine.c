#define SCI2CARDRW_OWNER
#include "game/Sci2CardRW.h"
#include "game/CardTrack.h"
extern "C" {
#include "game/types/text_word.h"
#include "game/GameIds.h"
typedef struct Sci2Card Sci2Card; /* game/types/Sci2Card.h; only pointers here */
/* PlayerData is a C++ struct: its copies are member by member. */
} /* extern "C" */
#include "game/bitread/TaPassword.h"
#include "game/types/PlayerData.h"
extern "C" {
/* 23 TUs merged by tools/merge_tus.py, .text 0x80094d80..0x80099994.
 * Each section is the preprocessed original TU with its names suffixed _pN
 * (tools/extab_user_renames.json maps the symbols back). */
/* ==== pool (tools/data2c.py) ==== */
#include "game/speed_curves.h"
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
/* The two titles of g_receiptRetryTitle (still in autodata .sdata). */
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
extern const char *lbl_803FFDF0_p19[10] = {
"０", "１", "２", "３", "４", "５", "６", "７", "８", "９"
};
static const char *sItemGetLinesJa[8] = {
sItemGetJa_Count, sItemGetJa_Basic, sItemGetJa_Gold, sItemGetJa_Plus, sItemGetJa_Special, sItemGetJa_Left, sItemGetJa_Complete, sItemGetJa_Triple
};
static const char *sItemGetLinesEn[8] = {
sItemGetEn_Count, sItemGetEn_Basic, sItemGetEn_Gold, sItemGetEn_Plus, sItemGetEn_Special, sItemGetEn_Left, sItemGetEn_Complete, sItemGetEn_Triple
};

/* ==== game/Sci2Card_BuildRetryReceiptLine.c (0x80094d80) ==== */
#include "game/Sci2Card.h"
extern unsigned char Sci2Card_IsIdleOrExhausted(Sci2Card *card);
extern unsigned char Sci2Card_IsReplyOk(Sci2Card *card);
extern unsigned char Sci2Card_IsCardEmpty(Sci2Card *card);
extern unsigned char Sci2Card_IsRetryExhausted(Sci2Card *card);
extern unsigned char Sci2Card_IsWriteError(Sci2Card *card);
extern unsigned char Sci2Card_IsCardUnusable(Sci2Card *card);
extern unsigned char Sci2Card_IsCardJam(Sci2Card *card);
extern unsigned char Sci2Card_IsPrinterError(Sci2Card *card);
extern unsigned char Sci2Card_IsSystemError(Sci2Card *card);
extern unsigned char Sci2Card_GetResponseStatus(Sci2Card *card, unsigned char *a, unsigned char *b, unsigned char *c);
#include "game/BootDispatcher.h"
extern unsigned char Sci2Card_IsCommandDone(Sci2Card *card);
extern int Sci2Card_BuildScoreReceiptLine(int line);
extern int Sci2Card_BuildRetryReceiptLine(int line);
#include "game/Sci2Card_PrintReceipt.h"
extern int g_cardPrintErrorCode;
extern int g_registerReceiptStep;
extern int g_cardCmdRetriesLeft;
extern int g_receiptPartAtSave;
extern int g_cardReceiptMode;
extern int g_cardUnpackStatus;
extern int g_cardReceiptLine;
extern unsigned char g_cardCmdResult;
extern unsigned char g_abortReceiptPending;
extern unsigned char g_registerReceiptPending;
extern unsigned char g_cardCmdBusy;
extern unsigned char g_cardReceiptRetry;
extern int g_receiptHighlightLine;
static inline void Sci2Card_SetFailCode(void) {
    Sci2Card *card = Sci2Card_Singleton_Get();
    unsigned char status1;
    unsigned char status2;
    unsigned char status3;
    g_cardPrintErrorCode = CARDRW_PENDING;
    if (Sci2Card_IsCardEmpty(card) == 1) {
        g_cardPrintErrorCode = CARDRW_CARD_EMPTY;
    }
    if (Sci2Card_IsRetryExhausted(card) == 1) {
        g_cardPrintErrorCode = CARDRW_ERR_LINK;
    }
    if (Sci2Card_IsWriteError(card) == 1) {
        g_cardPrintErrorCode = CARDRW_ERR_WRITE;
    }
    if (Sci2Card_IsCardUnusable(card) == 1) {
        g_cardPrintErrorCode = CARDRW_ERR_UNUSABLE_CARD;
    }
    if (Sci2Card_IsCardJam(card) == 1) {
        g_cardPrintErrorCode = CARDRW_ERR_JAM;
    }
    if (Sci2Card_IsPrinterError(card) == 1) {
        g_cardPrintErrorCode = CARDRW_ERR_PRINTER;
    }
    if (Sci2Card_IsSystemError(card) == 1) {
        g_cardPrintErrorCode = CARDRW_ERR_SYSTEM;
    }
    if (g_cardPrintErrorCode == CARDRW_PENDING) {
        Sci2Card_GetResponseStatus(card, &status1, &status2, &status3);
        if (status3 == 50) {
            g_cardPrintErrorCode = CARDRW_ERR_EJECT_JAM;
        } else {
            g_cardPrintErrorCode = CARDRW_OK;
        }
    }
}
static inline unsigned char Receipt_IsDone(int line) {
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
static inline void Receipt_BuildLine(int line) {
    int next;
    if (g_cardReceiptRetry == 0) {
        next = Sci2Card_BuildScoreReceiptLine(line);
    } else {
        next = Sci2Card_BuildRetryReceiptLine(line);
    }
    g_cardReceiptLine = next;
}
static inline unsigned char Receipt_Advance(void) {
    int line = g_cardReceiptLine;
    if (Receipt_IsDone(line) == 1) {
        g_cardCmdBusy = 0;
        g_cardPrintErrorCode = CARDRW_OK;
        g_cardReceiptRetry = 0;
        return 1;
    }
    Receipt_BuildLine(line);
    return 0;
}
static inline unsigned char Receipt_StartFlow(int mode, unsigned char header, unsigned char retry) {
    g_cardReceiptRetry = retry;
    if (!ServiceLatch_CheckTriggered()) {
        g_cardCmdBusy = 1;
        g_cardCmdResult = 0;
        g_cardCmdRetriesLeft = CARDCMD_RETRIES;
        g_cardPrintErrorCode = CARDRW_OK;
        return 1;
    }
    g_cardReceiptMode = mode;
    g_cardPrintErrorCode = CARDRW_PENDING;
    g_cardCmdBusy = 1;
    g_cardCmdResult = 0;
    g_cardCmdRetriesLeft = CARDCMD_RETRIES;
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
static inline unsigned char Receipt_PollState(void) {
    Sci2Card *card;
    unsigned char status1;
    unsigned char status2;
    unsigned char status3;
    if (!ServiceLatch_CheckTriggered()) {
        g_cardPrintErrorCode = CARDRW_OK;
        return 1;
    }
    if (g_cardPrintErrorCode != CARDRW_PENDING) {
        return 1;
    }
    card = Sci2Card_Singleton_Get();
    Sci2Card_GetResponseStatus(Sci2Card_Singleton_Get(), &status1, &status2, &status3);
    if (Sci2Card_IsIdleOrExhausted(card) == 1) {
        if (!Sci2Card_IsReplyOk(card)) {
            Sci2Card_SetFailCode();
            return 1;
        }
        if (Sci2Card_IsCommandDone(card) == 1) {
            if (Receipt_Advance() == 1) {
                g_cardCmdBusy = 0;
                g_cardPrintErrorCode = CARDRW_OK;
                g_cardReceiptRetry = 0;
                return 1;
            }
        }
    }
    return 0;
}
extern void *memset(void *, int, unsigned long);
extern int sprintf(char *, const char *, ...);
extern char *strcat(char *, const char *);
extern const char *Sci2Card_GetReceiptStringEntry_p0(int);
extern void Sci2Card_SendCmdLedSet(Sci2Card *, int, int);
extern void Sci2Card_SendCmdRegister(Sci2Card *, char *, unsigned char, unsigned char, unsigned char);

extern const char *g_receiptDigitGlyphs[];
extern const char *g_receiptRetryTitle[2];
extern unsigned char g_cardSaveRewrite;
extern char g_receiptNumberText[7];
typedef struct RetryReceiptFormat {
    const char *format;
    unsigned char rows;
    unsigned char reserved[3];
} RetryReceiptFormat;
static inline const char *Retry_WinLabel(void) { if (isJapanese() == 0) return sReceiptVsRace; return "VERSUS"; }
static inline char *Retry_WinDigits(void) {
    char number[4];
    char *cursor;
    int i;
    memset(g_receiptNumberText, 0, 7);
    sprintf(number, "%3d", 999);

    for (i = 0; i < 3; ++i) {
        if (number[i] != ' ')
            strcat(g_receiptNumberText, g_receiptDigitGlyphs[number[i] - '0']);
        else
            strcat(g_receiptNumberText, "  ");
    }
    return g_receiptNumberText;
}
static inline const char *Retry_Text(int i) { return Sci2Card_GetReceiptStringEntry_p0(i); }
int Sci2Card_BuildRetryReceiptLine(int line) {
    char output[0x1400];
    char scratch[0x200];
    unsigned char finish = 0;
    unsigned char update = 0;
    Sci2Card *card = Sci2Card_Singleton_Get();
    if (line < 0) {
        if (g_cardSaveRewrite == 0) Sci2Card_SendCmdLedSet(card, 12, 1);
        return line + 1;
    }
    memset(output, 0, 0x1400);
    switch (line) {
    case 0:
        memset(scratch, 0, 0x200);
        sprintf(output, sScoreReceiptFormats[line].format, sReceiptNamco);
        if (g_receiptHighlightLine == line) update = 1;
        strcat(output, "\r");
        ++line;
        break;
    case 1: {
        const char *text;
        memset(scratch, 0, 0x200);
        if (isJapanese() == 0)
            text = Sci2Card_GetReceiptStringEntry_p0(22);
        else
            text = Sci2Card_GetReceiptStringEntry_p0(23);
        sprintf(scratch, sScoreReceiptFormats[line].format, text, "   ");
        if (g_receiptHighlightLine == line) update = 1;
        strcat(output, scratch);
        strcat(output, "\r\r");
        ++line;
        break;
    }
    case 2:
        memset(scratch, 0, 0x200);
        if (g_receiptHighlightLine == line) update = 1;
        {
            const char *text = g_receiptRetryTitle[isJapanese()];
            sprintf(scratch, sScoreReceiptFormats[line].format, text);
        }
        strcat(output, scratch);
        strcat(output, "\r");
        ++line;
    case 3:
        memset(scratch, 0, 0x200);
        if (g_receiptHighlightLine == line) update = 1;
        sprintf(scratch, sScoreReceiptFormats[line].format, 99999);
        strcat(output, scratch);
        strcat(output, "\r");
        ++line;
    case 4: {
        const char *label;
        char *digits;
        const char *suffix;
        memset(scratch, 0, 0x200);
        label = Retry_WinLabel();
        digits = Retry_WinDigits();
        suffix = isJapanese() == 0 ? "勝" : "Wins";
        sprintf(scratch, sScoreReceiptFormats[line].format, label, digits, suffix);
        if (g_receiptHighlightLine == line) update = 1;
        strcat(output, scratch);
        strcat(output, "\r");
        ++line;
        break;
    }
    case 5:
        memset(scratch, 0, 0x200);
        if (g_receiptHighlightLine == line) update = 1;
        sprintf(scratch, sScoreReceiptFormats[line].format, sReceiptTestPrint);
        strcat(output, scratch);
        strcat(output, "\r");
        ++line;
    case 6:
        memset(scratch, 0, 0x200);
        if (g_receiptHighlightLine == line) update = 1;
        sprintf(scratch, sScoreReceiptFormats[line].format, sReceiptTestPrintJa);
        strcat(output, scratch);
        strcat(output, "\r\r");
        ++line;
        break;
    case 7: {
        const char *a, *b, *c, *d;
        memset(scratch, 0, 0x200);
        a = Retry_Text(6);
        b = Retry_Text(0);
        c = Retry_Text(7);
        d = Retry_Text(1);
        sprintf(scratch, sScoreReceiptFormats[line].format, Sci2Card_GetReceiptStringEntry_p0(18), a, b, c, d);
        if (g_receiptHighlightLine == line) update = 1;
        strcat(output, scratch);
        strcat(output, "\r");
        ++line;
        break;
    }
    case 8: {
        const char *a, *b, *c, *d;
        memset(scratch, 0, 0x200);
        a = Retry_Text(2);
        b = Retry_Text(3);
        c = Retry_Text(4);
        d = Retry_Text(5);
        sprintf(scratch, sScoreReceiptFormats[line].format, Sci2Card_GetReceiptStringEntry_p0(19), a, b, c, d);
        if (g_receiptHighlightLine == line) update = 1;
        strcat(output, scratch);
        strcat(output, "\r");
        ++line;
        break;
    }
    case 9: {
        finish = 1;
        memset(scratch, 0, 0x200);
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
    Sci2Card_SendCmdRegister(card, output,
        (unsigned char)(sScoreReceiptFormats[line - 1].line + 1),
        finish, update);
    return line;
}

/* ==== game/Sci2Card_BuildScoreReceiptLine.c (0x80095388) ==== */

extern const char *g_receiptDigitGlyphs[26];
struct clRankLog;
#include "game/singleton/RankLog.h"

extern unsigned char Sci2Card_SendCmdLedSet_p1(Sci2Card *, unsigned char, unsigned char);
extern unsigned char Sci2Card_SendCmdRegister_p1(Sci2Card *, char *, unsigned char, unsigned char, unsigned char);
extern char *Sci2Card_GetReceiptStringEntry(int);
extern int GetCoinMilage(PlayerData *);
#include "game/RankLog.h"
extern char *Sci2Card_BuildItemGetReceiptLine(void);
extern void Sci2Card_PopulateRankRowByMode(int *, unsigned char *, unsigned char *);
static inline struct clRankLog *Receipt_TitleTracker(void) {
    struct clRankLog *tracker = g_rankLog;
    if (tracker == 0) return 0;
    return tracker;
}
static inline const char *Receipt_RankText(unsigned char flag, unsigned char mode, int rank) {
    int offset = 8;
    if (mode == 0) offset = 0;
    if (flag == 0) return "    ";
    return Sci2Card_GetReceiptStringEntry(offset + rank);
}
static inline const char *Receipt_WinDigits(void) {
    char number[4];
    char *numberCursor;
    int i;
    int wins = g_playerData.wins;
    memset(g_receiptNumberText, 0, 7);
    sprintf(number, "%3d", wins > 999 ? 999 : wins);
    numberCursor = number;
    for (i = 0; i < 3; i++, numberCursor++) {
        if (*numberCursor != ' ')
            strcat(g_receiptNumberText, g_receiptDigitGlyphs[*numberCursor - '0']);
        else
            strcat(g_receiptNumberText, "  ");
    }
    return g_receiptNumberText;
}
int Sci2Card_BuildScoreReceiptLine(int line) {
    char output[0x1400];
    char row[0x200];
    char scratch[0x200];
    int key7;
    int key8;
    unsigned char final = 0;
    unsigned char highlight = 0;
    Sci2Card *card = Sci2Card_Singleton_Get();
    if (line < 0) {
        if (g_cardSaveRewrite == 0) Sci2Card_SendCmdLedSet_p1(card, 12, 1);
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
            if (isJapanese() == 0)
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
                title = g_receiptRetryTitle[isJapanese()];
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
            label = isJapanese() == 0 ? sReceiptVsRace : "VERSUS";
            digits = Receipt_WinDigits();
            suffix = isJapanese() == 0 ? "勝" : "Wins";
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
    Sci2Card_SendCmdRegister_p1(card, output, (unsigned char)(sScoreReceiptFormats[line - 1].line + 1), final, highlight);
    return line;
}

/* ==== game/Sci2Card_WriteTrackData.c (0x80095c5c) ==== */
static inline void Sci2Card_SetFailCode_p2(void) {
    Sci2Card *card = Sci2Card_Singleton_Get();
    unsigned char status1;
    unsigned char status2;
    unsigned char status3;
    g_cardPrintErrorCode = CARDRW_PENDING;
    if (Sci2Card_IsCardEmpty(card) == 1) {
        g_cardPrintErrorCode = CARDRW_CARD_EMPTY;
    }
    if (Sci2Card_IsRetryExhausted(card) == 1) {
        g_cardPrintErrorCode = CARDRW_ERR_LINK;
    }
    if (Sci2Card_IsWriteError(card) == 1) {
        g_cardPrintErrorCode = CARDRW_ERR_WRITE;
    }
    if (Sci2Card_IsCardUnusable(card) == 1) {
        g_cardPrintErrorCode = CARDRW_ERR_UNUSABLE_CARD;
    }
    if (Sci2Card_IsCardJam(card) == 1) {
        g_cardPrintErrorCode = CARDRW_ERR_JAM;
    }
    if (Sci2Card_IsPrinterError(card) == 1) {
        g_cardPrintErrorCode = CARDRW_ERR_PRINTER;
    }
    if (Sci2Card_IsSystemError(card) == 1) {
        g_cardPrintErrorCode = CARDRW_ERR_SYSTEM;
    }
    if (g_cardPrintErrorCode == CARDRW_PENDING) {
        Sci2Card_GetResponseStatus(card, &status1, &status2, &status3);
        if (status3 == 50) {
            g_cardPrintErrorCode = CARDRW_ERR_EJECT_JAM;
        } else {
            g_cardPrintErrorCode = CARDRW_OK;
        }
    }
}
static inline unsigned char Receipt_IsDone_p2(int line) {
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
static inline void Receipt_BuildLine_p2(int line) {
    int next;
    if (g_cardReceiptRetry == 0) {
        next = Sci2Card_BuildScoreReceiptLine(line);
    } else {
        next = Sci2Card_BuildRetryReceiptLine(line);
    }
    g_cardReceiptLine = next;
}
static inline unsigned char Receipt_Advance_p2(void) {
    int line = g_cardReceiptLine;
    if (Receipt_IsDone_p2(line) == 1) {
        g_cardCmdBusy = 0;
        g_cardPrintErrorCode = CARDRW_OK;
        g_cardReceiptRetry = 0;
        return 1;
    }
    Receipt_BuildLine_p2(line);
    return 0;
}


#include "game/PlayerDataCard.h"
extern unsigned char card_send_track_data(Sci2Card *card, void *data, int size, int flags);
extern unsigned char card_eject(Sci2Card *card);
extern int g_cardCmdSubStep;
extern int g_cardRwSubState;
extern int g_cardCmdStep;
extern unsigned char g_cardEjected;
extern unsigned char g_receiptSkipHeader;
extern unsigned char g_cardTrackBuf[];
unsigned char Sci2Card_WriteTrackData_PollState(void) {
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
        g_cardCmdResult = card_send_track_data(card, g_cardTrackBuf, CARD_TRACK_BYTES, 0);
        return 0;
    }
    if (Sci2Card_IsIdleOrExhausted(card) == 1) {
        if (!Sci2Card_IsReplyOk(card)) {
            Sci2Card_SetFailCode_p2();
            return 1;
        }
        g_cardCmdBusy = 0;
        g_cardPrintErrorCode = CARDRW_OK;
        g_cardReceiptRetry = 0;
        return 1;
    }
    return 0;
}
unsigned char Sci2Card_WriteTrackData_StartFlow(void) {
    g_cardPrintErrorCode = CARDRW_PENDING;
    g_cardCmdBusy = 1;
    g_cardCmdResult = 0;
    g_cardCmdRetriesLeft = CARDCMD_RETRIES;
    if (!ServiceLatch_CheckTriggered()) {
        g_cardPrintErrorCode = CARDRW_OK;
        return 1;
    }
    card_pack(&g_playerData, g_cardTrackBuf, 1);
    g_cardCmdResult = card_send_track_data(Sci2Card_Singleton_Get(), g_cardTrackBuf, CARD_TRACK_BYTES, 0);
    return 1;
}
static inline unsigned char Eject_IsPending(void) {
    return g_cardEjected != 0;
}
unsigned char Sci2Card_EjectAndFinalize_Step(void) {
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
        g_cardPrintErrorCode = CARDRW_PENDING;
        g_cardCmdBusy = 1;
        g_cardCmdResult = 0;
        g_cardCmdRetriesLeft = CARDCMD_RETRIES;
        if (!ServiceLatch_CheckTriggered()) {
            g_cardPrintErrorCode = CARDRW_OK;
        } else {
            g_cardEjected = 0;
            g_cardCmdResult = card_eject(Sci2Card_Singleton_Get());
            g_receiptSkipHeader = 0;
        }
        g_cardRwSubState = CARDRWSUB_EJECTING;
        g_cardCmdStep++;
    case 5:
        if (Eject_IsPending() == 1) {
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

/* ==== card write and print state machines (0x80096034..0x8009755C) ==== */
} /* extern "C" */
extern "C" {
#include "game/types/BackupData.h"
#include "game/Backup.h"


static inline unsigned char CardSM_ReceiptStart(int mode, bool header, unsigned char retry)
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
    g_cardPrintErrorCode = CARDRW_PENDING;
    g_cardCmdBusy = 1;
    g_cardCmdResult = 0;
    g_cardCmdRetriesLeft = CARDCMD_RETRIES;
    g_cardReceiptLine = 0;
    g_receiptHighlightLine = 0;
    Sci2Card_Singleton_Get();
    if (g_cardReceiptMode == RECEIPT_HEADER || g_cardReceiptMode == RECEIPT_FULL) {
        if (header == 1) {
            Receipt_BuildLine_p2(-3);
        } else {
            Receipt_BuildLine_p2(0);
        }
    } else {
        g_cardReceiptLine = g_cardReceiptMode == RECEIPT_RECORDS ? 9 : 2;
        if (Receipt_Advance_p2() == 1) {
            return 1;
        }
    }
    return 1;
}

static inline void CardSM_GetPrintStatus(void)
{
    unsigned char status1;
    unsigned char status2;
    unsigned char status3;
    Sci2Card_GetResponseStatus(Sci2Card_Singleton_Get(), &status1, &status2, &status3);
}

static inline unsigned char CardSM_ReceiptPoll(void)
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
    if (Sci2Card_IsIdleOrExhausted(card) == 1) {
        if (!Sci2Card_IsReplyOk(card)) {
            Sci2Card_SetFailCode_p2();
            return 1;
        }
        if (Sci2Card_IsCommandDone(card) == 1) {
            if (Receipt_Advance_p2() == 1) {
                g_cardCmdBusy = 0;
                g_cardPrintErrorCode = CARDRW_OK;
                g_cardReceiptRetry = 0;
                return 1;
            }
        }
    }
    return 0;
}

static inline void CardSM_WriteStart(void)
{
    g_cardPrintErrorCode = CARDRW_PENDING;
    g_cardCmdBusy = 1;
    g_cardCmdResult = 0;
    g_cardCmdRetriesLeft = CARDCMD_RETRIES;
    if (!ServiceLatch_CheckTriggered()) {
        g_cardPrintErrorCode = CARDRW_OK;
        return;
    }
    card_pack(&g_playerData, g_cardTrackBuf, 1);
    g_cardCmdResult = card_send_track_data(Sci2Card_Singleton_Get(), g_cardTrackBuf, CARD_TRACK_BYTES, 0);
}

static inline unsigned char CardSM_WritePoll(void)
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
        g_cardCmdResult = card_send_track_data(card, g_cardTrackBuf, CARD_TRACK_BYTES, 0);
        return 0;
    }
    if (Sci2Card_IsIdleOrExhausted(card) == 1) {
        if (!Sci2Card_IsReplyOk(card)) {
            Sci2Card_SetFailCode_p2();
            return 1;
        }
        g_cardCmdBusy = 0;
        g_cardPrintErrorCode = CARDRW_OK;
        g_cardReceiptRetry = 0;
        return 1;
    }
    return 0;
}

static inline void CardSM_SaveWrittenPlayer(BackupData *backup, PlayerData *player)
{
    player->locTestCard = 0;
    player->update = 0;
    player->playsLeft = PLAYERDATA_CARD_PLAYS;
    backup->captured = 1;
    backup->player = *player;
    card_backup();
}

static inline void CardSM_CountReceipt(BackupData *backup)
{
    ++backup->printCount;
    if (backup->printCount > 200) {
        backup->printCount = 200;
    }
    Backup_PublishShadowCopy_Inline();
}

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
        CardSM_WriteStart();
        g_cardCmdSubStep = CARDCMD_WRITE;
        g_cardCmdStep++;
        /* fall through */
    case 1:
        if (CardSM_WritePoll() != 1) {
            break;
        }
        if (g_cardPrintErrorCode != CARDRW_OK) {
            return 1;
        }
        g_cardCmdSubStep = CARDCMD_PRINT;
        g_cardCmdStep++;
        /* fall through */
    case 2:
        CardSM_ReceiptStart(g_receiptPartAtSave, g_receiptSkipHeader != 1, 0);
        g_cardCmdStep++;
        /* fall through */
    case 3:
        if (CardSM_ReceiptPoll() != 1) {
            break;
        }
        if (g_cardPrintErrorCode != CARDRW_OK) {
            return 1;
        }
        {
            BackupData *backup = &g_backupData;
            CardSM_CountReceipt(backup);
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
        CardSM_WriteStart();
        g_cardCmdSubStep = CARDCMD_WRITE;
        g_cardCmdStep++;
        /* fall through */
    case 1:
        if (CardSM_WritePoll() != 1) {
            break;
        }
        if (g_cardPrintErrorCode != CARDRW_OK) {
            return 1;
        }
        g_cardCmdSubStep = CARDCMD_PRINT;
        g_cardCmdStep++;
        /* fall through */
    case 2:
        CardSM_ReceiptStart(g_receiptPartAtSave, g_receiptSkipHeader != 1, 0);
        g_cardCmdStep++;
        /* fall through */
    case 3:
        if (CardSM_ReceiptPoll() != 1) {
            break;
        }
        if (g_cardPrintErrorCode != CARDRW_OK) {
            return 1;
        }
        {
            BackupData *backup = &g_backupData;
            CardSM_CountReceipt(backup);
            if (g_cardSaveRewrite == 1) {
                CardSM_SaveWrittenPlayer(backup, &g_playerData);
            }
        }

            g_cardCmdSubStep = CARDCMD_EJECT_START;
        g_cardCmdStep++;
        /* fall through */
    case 4:
        g_cardPrintErrorCode = CARDRW_PENDING;
        g_cardCmdBusy = 1;
        g_cardCmdResult = 0;
        g_cardCmdRetriesLeft = CARDCMD_RETRIES;
        if (!ServiceLatch_CheckTriggered()) {
            g_cardPrintErrorCode = CARDRW_OK;
        } else {
            g_cardEjected = 0;
            g_cardCmdResult = card_eject(Sci2Card_Singleton_Get());
            g_receiptSkipHeader = 0;
        }
        g_cardRwSubState = CARDRWSUB_EJECTING;
        g_cardCmdStep++;
        /* fall through */
    case 5:
        if (Eject_IsPending() == 1) {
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
}
extern "C" {

/* ==== game/CardReadCommand.c (0x8009755c) ==== */
extern unsigned int OSGetTick(void);
extern unsigned char card_read_state_machine(void);
extern unsigned char Sci2Card_SendCmdOptions(Sci2Card *card, unsigned char read,
unsigned char option);
/* The tick stamp class of the card code (its destructor is the shared empty
 * one at 0x8002F978): two of this unit's globals are stopwatches, so the
 * unit has a static initializer that registers them for destruction. */
} /* extern "C" */
#define STOPWATCH_DTOR_EXTERN
#include "game/types/Stopwatch.h"
extern "C" {
extern struct Stopwatch g_cardSaveStartTick;
unsigned char card_rw_kick_state_machine(void) {
    if (g_abortReceiptPending == 1) {
        return 0;
    }
    g_cardSaveStartTick.m_start = OSGetTick();
    g_cardPrintErrorCode = CARDRW_PENDING;
    g_cardCmdBusy = 1;
    g_cardCmdResult = 0;
    g_cardCmdRetriesLeft = CARDCMD_RETRIES;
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
unsigned char card_read_tick(void) {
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
unsigned char card_send_read_cmd_init(void) {
    g_cardPrintErrorCode = CARDRW_PENDING;
    g_cardCmdBusy = 1;
    g_cardCmdResult = 0;
    g_cardCmdRetriesLeft = CARDCMD_RETRIES;
    if (!ServiceLatch_CheckTriggered()) {
        g_cardPrintErrorCode = CARDRW_OK;
    } else {
        Sci2Card *card = Sci2Card_Singleton_Get();
        g_cardCmdResult = Sci2Card_SendCmdOptions(card, 1, 0);
    }
    g_registerReceiptStep = -1;
    return 1;
}

/* ==== game/card_read_state_machine.c (0x800976c0) ==== */
#pragma push
} /* extern "C" */
#pragma inline_max_size(10000)
extern "C" {
extern unsigned char g_cardInReader;
extern void Sci2Card_GetResponsePayload(Sci2Card *card, void *payload);
extern unsigned char PlayerData_LoadFromCard(void *player, const void *raw, unsigned char publish);
extern void PlayerData_ResetForFlow(void);
/* The player data as this function's copies show it
 * (docs/regalloc_patterns.md sections 122 and 128):
 * - words 0/4/8 and 0x18C/0x190/0x194 are 12-byte structs: they are moved as
 *   blocks (destination address first, source read through a freshly made
 *   &g_playerData), every other scalar is its own statement of the implicit
 *   operator=;
 * - the conditions read the same typed object so that they reuse the bytes
 *   the copy loaded;
 * - the cast on the snapshot destination keeps it in a pointer temporary.
 * The base classes only exist so that the first copy can be written in
 * pieces (see the fakematch note in the function). */
#pragma pack(push, 1)
/* PlayerData::cupRank occupies six words at 0x1BA. */
#include "game/types/CardPackedWords.h"
#pragma pack(pop)
#pragma pack(push, 4)
struct CardReadT3 { unsigned int a, b, c; };
struct CardReadHead { CardReadT3 t; };
struct CardReadRest {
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
struct CardReadH8 { unsigned int v[8]; };
struct CardReadRec {
    unsigned int rec[16];
};
struct CardReadArr {
    unsigned char unlockFlags[PLAYERDATA_ITEM_COUNT];
};
struct CardReadArr2 {
    unsigned char extraFlags[PLAYERDATA_EXTRA_COUNT];
};
struct CardReadInv {
    CardReadT3 t18C;
    signed char playsLeft; unsigned char update, missGp, title, titleParam;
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
struct CardReadPlayer : CardReadHead, CardReadRest, CardReadRec, CardReadArr, CardReadArr2, CardReadInv {};
#pragma pack(pop)
typedef char CheckCardReadPlayer[sizeof(CardReadPlayer) == 0x1DC ? 1 : -1];

extern CardReadPlayer g_playerData_p23;
extern CardReadPlayer SetCourseParams_bss_805D275C_p23;
static inline void CardSM_Snapshot(void)
{
    g_backupData.captured = 1;
    *(CardReadPlayer *)&g_backupData.player = g_playerData_p23;
    card_backup();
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
        g_cardCmdResult = Sci2Card_SendCmdOptions(card, 1, 0);
        return 0;
    }
    if (Sci2Card_IsIdleOrExhausted(card) == 1) {
        if (!Sci2Card_IsReplyOk(card)) {
            Sci2Card_SetFailCode_p2();
            return 1;
        }
        if (Sci2Card_IsReplyOk(card) == 1) {
            g_cardInReader = 1;
            memset(g_cardTrackBuf, 0, CARD_TRACK_BYTES);
            Sci2Card_GetResponsePayload(card, g_cardTrackBuf);
            if (PlayerData_LoadFromCard(&g_playerData_p23, g_cardTrackBuf, 1) == 1) {
                /* fakematch (hand): the copy is written base by base, and the 16
                 * record words go through `rs` in two halves. `rs` has two uses, so
                 * its address is made in a statement of its own; those three raw
                 * instructions push the block past 100 and the code generator starts
                 * a new block exactly at the record words, as in the target
                 * (docs/regalloc_patterns.md 128).
                 * natural: g_playerDataBackup = g_playerData; */
                (CardReadHead &)SetCourseParams_bss_805D275C_p23 = g_playerData_p23;
                (CardReadRest &)SetCourseParams_bss_805D275C_p23 = g_playerData_p23;
                { const unsigned int *rs = g_playerData_p23.rec; *(CardReadH8 *)&SetCourseParams_bss_805D275C_p23.rec[0] = *(const CardReadH8 *)rs; *(CardReadH8 *)&SetCourseParams_bss_805D275C_p23.rec[8] = *(const CardReadH8 *)(rs + 8); }
                (CardReadArr &)SetCourseParams_bss_805D275C_p23 = g_playerData_p23;
                (CardReadArr2 &)SetCourseParams_bss_805D275C_p23 = g_playerData_p23;
                (CardReadInv &)SetCourseParams_bss_805D275C_p23 = g_playerData_p23;
                if (g_playerData_p23.playsLeft > 0 && g_playerData_p23.update == 0) {
                    g_cardUnpackStatus = CARDREAD_VALID;
                    g_cardCmdBusy = 0;
                    g_cardPrintErrorCode = CARDRW_OK;
                    g_cardReceiptRetry = 0;
                    CardSM_Snapshot();
                } else {
                    g_cardCmdBusy = 0;
                    g_cardPrintErrorCode = CARDRW_CARD_USED_UP;
                    g_cardReceiptRetry = 0;
                    if (g_playerData_p23.update == 1) {
                        g_playerData_p23.playsLeft = 0;
                        g_cardUnpackStatus = CARDREAD_UPDATE_PENDING;
                    } else {
                        g_cardUnpackStatus = CARDREAD_NO_PLAYS;
                        CardSM_Snapshot();
                    }
                }
            } else {
                PlayerData_ResetForFlow();
                g_cardCmdBusy = 0;
                g_cardPrintErrorCode = CARDRW_CARD_UNREADABLE;
                g_cardReceiptRetry = 0;
            }
            return 1;
        }
        Sci2Card_SendCmdOptions(card, 1, 0);
    }
    return 0;
}
}
#pragma pop
extern "C" {

/* ==== game/CardReadCommandUnused.c (0x80098320) ==== */
extern unsigned char Sci2Card_SendCmdOptions(Sci2Card *card, unsigned char read,
unsigned char option);
unsigned char card_send_read_cmd_init_dup_unused(void) {
    g_cardPrintErrorCode = CARDRW_PENDING;
    g_cardCmdBusy = 1;
    g_cardCmdResult = 0;
    g_cardCmdRetriesLeft = CARDCMD_RETRIES;
    if (!ServiceLatch_CheckTriggered()) {
        g_cardPrintErrorCode = CARDRW_OK;
        return 1;
    }
    g_cardCmdResult = Sci2Card_SendCmdOptions(Sci2Card_Singleton_Get(), 1, 0);
    return 1;
}

/* ==== game/card_is_ejected.c (0x8009838c) ==== */
unsigned int card_is_ejected(void) {
    return g_cardEjected != 0;
}

/* ==== game/CardPingCommand.c (0x800983a0) ==== */
extern unsigned char Sci2Card_SendCmdPing(Sci2Card *card);
extern unsigned char Sci2Card_GetResponseStatus_p9(Sci2Card *card,
unsigned char *status1,
unsigned char *status2,
unsigned char *status3);
extern unsigned char g_cleaningForceReset;
static inline unsigned char CardPing_Begin(void) {
    g_cardPrintErrorCode = CARDRW_PENDING;
    g_cardCmdBusy = 1;
    g_cardCmdResult = 0;
    g_cardCmdRetriesLeft = CARDCMD_RETRIES;
    if (!ServiceLatch_CheckTriggered()) {
        g_cardPrintErrorCode = CARDRW_OK;
        return 1;
    }
    if (g_cardInReader == 1) {
        return 1;
    }
    g_cardCmdStep = 0;
    g_cardCmdResult = Sci2Card_SendCmdPing(Sci2Card_Singleton_Get());
    return 1;
}
unsigned char card_ping_state_machine(void) {
    Sci2Card *card;
    unsigned char completedStatus3;
    unsigned char completedStatus2;
    unsigned char completedStatus1;
    unsigned char activeStatus3;
    unsigned char activeStatus2;
    unsigned char activeStatus1;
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
        g_cardCmdResult = CardPing_Begin();
    }
    if (Sci2Card_IsIdleOrExhausted(card) == 1) {
        if (!Sci2Card_IsReplyOk(card)) {
            card = Sci2Card_Singleton_Get();
            g_cardPrintErrorCode = CARDRW_PENDING;
            if (Sci2Card_IsCardEmpty(card) == 1) {
                g_cardPrintErrorCode = CARDRW_CARD_EMPTY;
            }
            if (Sci2Card_IsRetryExhausted(card) == 1) {
                g_cardPrintErrorCode = CARDRW_ERR_LINK;
            }
            if (Sci2Card_IsWriteError(card) == 1) {
                g_cardPrintErrorCode = CARDRW_ERR_WRITE;
            }
            if (Sci2Card_IsCardUnusable(card) == 1) {
                g_cardPrintErrorCode = CARDRW_ERR_UNUSABLE_CARD;
            }
            if (Sci2Card_IsCardJam(card) == 1) {
                g_cardPrintErrorCode = CARDRW_ERR_JAM;
            }
            if (Sci2Card_IsPrinterError(card) == 1) {
                g_cardPrintErrorCode = CARDRW_ERR_PRINTER;
            }
            if (Sci2Card_IsSystemError(card) == 1) {
                g_cardPrintErrorCode = CARDRW_ERR_SYSTEM;
            }
            if (g_cardPrintErrorCode == CARDRW_PENDING) {
                Sci2Card_GetResponseStatus_p9(card, &completedStatus1,
                    &completedStatus2, &completedStatus3);
                if (completedStatus3 == 0x32) {
                    g_cardPrintErrorCode = CARDRW_ERR_EJECT_JAM;
                } else {
                    g_cardPrintErrorCode = CARDRW_OK;
                }
            }
            if (g_cardPrintErrorCode == CARDRW_ERR_EJECT_JAM) {
                g_cleaningForceReset = 0;
            }
            return 1;
        }
        g_cleaningForceReset = 0;
        g_cardCmdBusy = 0;
        g_cardPrintErrorCode = CARDRW_OK;
        g_cardReceiptRetry = 0;
        return 1;
    }
    if (!Sci2Card_IsReplyOk(card)) {
        card = Sci2Card_Singleton_Get();
        g_cardPrintErrorCode = CARDRW_PENDING;
        if (Sci2Card_IsCardEmpty(card) == 1) {
            g_cardPrintErrorCode = CARDRW_CARD_EMPTY;
        }
        if (Sci2Card_IsRetryExhausted(card) == 1) {
            g_cardPrintErrorCode = CARDRW_ERR_LINK;
        }
        if (Sci2Card_IsWriteError(card) == 1) {
            g_cardPrintErrorCode = CARDRW_ERR_WRITE;
        }
        if (Sci2Card_IsCardUnusable(card) == 1) {
            g_cardPrintErrorCode = CARDRW_ERR_UNUSABLE_CARD;
        }
        if (Sci2Card_IsCardJam(card) == 1) {
            g_cardPrintErrorCode = CARDRW_ERR_JAM;
        }
        if (Sci2Card_IsPrinterError(card) == 1) {
            g_cardPrintErrorCode = CARDRW_ERR_PRINTER;
        }
        if (Sci2Card_IsSystemError(card) == 1) {
            g_cardPrintErrorCode = CARDRW_ERR_SYSTEM;
        }
        if (g_cardPrintErrorCode == CARDRW_PENDING) {
            Sci2Card_GetResponseStatus_p9(card, &activeStatus1,
                &activeStatus2, &activeStatus3);
            if (activeStatus3 == 0x32) {
                g_cardPrintErrorCode = CARDRW_ERR_EJECT_JAM;
            } else {
                g_cardPrintErrorCode = CARDRW_OK;
            }
        }
    }
    return 0;
}
unsigned char card_send_ping_cmd_init(void) {
    g_cardPrintErrorCode = CARDRW_PENDING;
    g_cardCmdBusy = 1;
    g_cardCmdResult = 0;
    g_cardCmdRetriesLeft = CARDCMD_RETRIES;
    if (!ServiceLatch_CheckTriggered()) {
        g_cardPrintErrorCode = CARDRW_OK;
        return 1;
    }
    if (g_cardInReader == 1) {
        return 1;
    }
    g_cardCmdStep = 0;
    g_cardCmdResult = Sci2Card_SendCmdPing(Sci2Card_Singleton_Get());
    return 1;
}

/* ==== game/card_ping_clear_pending_flag.c (0x80098790) ==== */
void card_ping_clear_pending_flag(void) {
    if (g_cardInReader == 0) {
        g_cleaningForceReset = 0;
    }
}

/* ==== game/CardCleaningCommand.c (0x800987a8) ==== */
extern unsigned char Sci2Card_SendCmdOptions(Sci2Card *card, unsigned char read,
unsigned char option);
extern unsigned char Sci2Card_ForceFailState(Sci2Card *card);
extern unsigned char g_cleaningBusy;
extern unsigned char Sci2Card_IsReplyNoCard(Sci2Card *card);
extern unsigned char Sci2Card_IsCardInside(Sci2Card *card);
static inline unsigned char CardCleaning_Begin(void) {
    Sci2Card *card;
    g_cleaningBusy = 1;
    if (!ServiceLatch_CheckTriggered()) {
        g_cardCmdBusy = 1;
        g_cardCmdResult = 0;
        g_cardCmdRetriesLeft = CARDCMD_RETRIES;
        g_cardInReader = 0;
        g_cardUnpackStatus = CARDREAD_NONE;
        g_cardPrintErrorCode = CARDRW_OK;
        return 1;
    }
    card = Sci2Card_Singleton_Get();
    if (g_cleaningForceReset == 0) {
        g_cardPrintErrorCode = CARDRW_PENDING;
        g_cardCmdBusy = 1;
        g_cardCmdResult = 0;
        g_cardCmdResult = Sci2Card_SendCmdOptions(card, 0, 1);
    } else {
        g_cardPrintErrorCode = CARDRW_PENDING;
        g_cardCmdBusy = 1;
        g_cardCmdResult = 0;
        g_cardCmdRetriesLeft = CARDCMD_RETRIES;
        Sci2Card_ForceFailState(card);
    }
    return 1;
}
unsigned char card_cleaning_state_machine(void) {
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
    if (Sci2Card_IsIdleOrExhausted(card) == 1) {
        if (Sci2Card_IsReplyNoCard(card) == 1) {
            g_cardCmdBusy = 0;
            g_cardPrintErrorCode = CARDRW_NO_CARD;
            g_cardReceiptRetry = 0;
            if (--g_cardCmdRetriesLeft <= 0) {
                g_cardPrintErrorCode = CARDRW_ERR_JAM;
            }
            g_cleaningForceReset = 0;
        } else if (!Sci2Card_IsReplyOk(card)) {
            g_cardCmdBusy = 0;
            g_cardPrintErrorCode = CARDRW_NO_CARD;
            g_cardReceiptRetry = 0;
            g_cleaningForceReset = 0;
            if (--g_cardCmdRetriesLeft <= 0) {
                g_cardPrintErrorCode = CARDRW_ERR_JAM;
            }
        } else if (Sci2Card_IsCardInside(card) == 1) {
            g_cardInReader = 1;
            g_cleaningForceReset = 0;
            g_receiptSkipHeader = 0;
            g_cardCmdBusy = 0;
            g_cardPrintErrorCode = CARDRW_OK;
            g_cardReceiptRetry = 0;
        } else {
            g_cleaningForceReset = 1;
            g_cardCmdBusy = 0;
            g_cardPrintErrorCode = CARDRW_NO_CARD;
            g_cardReceiptRetry = 0;
        }
        g_cleaningBusy = 0;
        return 1;
    }
    return 0;
}
unsigned char card_send_cleaning_cmd_init(void) {
    Sci2Card *card;
    if (g_cleaningBusy == 1) {
        return 1;
    }
    g_cleaningBusy = 1;
    if (!ServiceLatch_CheckTriggered()) {
        g_cardCmdBusy = 1;
        g_cardCmdResult = 0;
        g_cardCmdRetriesLeft = CARDCMD_RETRIES;
        g_cardInReader = 0;
        g_cardUnpackStatus = CARDREAD_NONE;
        g_cardPrintErrorCode = CARDRW_OK;
        return 1;
    }
    card = Sci2Card_Singleton_Get();
    if (g_cleaningForceReset == 0) {
        g_cardPrintErrorCode = CARDRW_PENDING;
        g_cardCmdBusy = 1;
        g_cardCmdResult = 0;
        g_cardCmdResult = Sci2Card_SendCmdOptions(card, 0, 1);
    } else {
        g_cardPrintErrorCode = CARDRW_PENDING;
        g_cardCmdBusy = 1;
        g_cardCmdResult = 0;
        g_cardCmdRetriesLeft = CARDCMD_RETRIES;
        Sci2Card_ForceFailState(card);
    }
    return 1;
}

/* ==== game/CardEjectCommand.c (0x80098a90) ==== */
extern unsigned int card_eject_p12(Sci2Card *card);
extern unsigned int Sci2Card_SendCmdSpace(Sci2Card *card);
extern unsigned char Sci2Card_IsCardInside_p12(Sci2Card *card);
extern unsigned char Sci2Card_IsNoCard(Sci2Card *card);
extern int g_cardEjectRetriesLeft[2];
static inline unsigned char CardEject_Begin(void) {
    g_cardPrintErrorCode = CARDRW_PENDING;
    g_cardCmdBusy = 1;
    g_cardCmdResult = 0;
    g_cardCmdRetriesLeft = CARDCMD_RETRIES;
    if (!ServiceLatch_CheckTriggered()) {
        g_cardPrintErrorCode = CARDRW_OK;
        return 1;
    }
    g_cardEjected = 0;
    g_cardCmdResult = card_eject_p12(Sci2Card_Singleton_Get());
    g_receiptSkipHeader = 0;
    return 1;
}
unsigned char card_eject_state_machine(void) {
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
            g_cardCmdResult = CardEject_Begin();
        } else if (Sci2Card_IsIdleOrExhausted(card) == 1) {
            if (!Sci2Card_IsReplyOk(card)) {
                if (--g_cardEjectRetriesLeft[0] > 0) {
                    g_cardReceiptRetry = 0;
                    CardEject_Begin();
                    return 0;
                }
                g_cardPrintErrorCode = CARDRW_ERR_EJECT_JAM;
                return 1;
            }
            if (Sci2Card_IsCardInside_p12(card) == 1) {
                g_cardCmdResult = CardEject_Begin();
            } else {
                g_cardEjected = 1;
                Sci2Card_SendCmdSpace(card);
            }
        }
    } else if (Sci2Card_IsIdleOrExhausted(card) == 1) {
        if (!Sci2Card_IsReplyOk(card)) {
            if (--g_cardEjectRetriesLeft[0] > 0) {
                g_cardReceiptRetry = 0;
                CardEject_Begin();
                return 0;
            }
            g_cardPrintErrorCode = CARDRW_ERR_EJECT_JAM;
            return 1;
        }
        if (Sci2Card_IsCardInside_p12(card) == 1) {
            g_cardEjected = 0;
            g_cardReceiptRetry = 0;
            CardEject_Begin();
            return 0;
        }
        if (Sci2Card_IsNoCard(card) == 1) {
            g_cardInReader = 0;
            g_cardUnpackStatus = CARDREAD_NONE;
            g_cardEjectRetriesLeft[0] = 5;
            g_cardCmdBusy = 0;
            g_cardPrintErrorCode = CARDRW_OK;
            g_cardReceiptRetry = 0;
            return 1;
        }
        Sci2Card_SendCmdSpace(card);
    }
    return 0;
}
unsigned char card_eject_init(void) {
    g_cardPrintErrorCode = CARDRW_PENDING;
    g_cardCmdBusy = 1;
    g_cardCmdResult = 0;
    g_cardCmdRetriesLeft = CARDCMD_RETRIES;
    if (!ServiceLatch_CheckTriggered()) {
        g_cardPrintErrorCode = CARDRW_OK;
        return 1;
    }
    g_cardEjected = 0;
    g_cardCmdResult = card_eject_p12(Sci2Card_Singleton_Get());
    g_receiptSkipHeader = 0;
    return 1;
}

/* ==== game/card_rw_get_substate.c (0x80098e48) ==== */
int card_rw_get_substate(void) {
    return g_cardCmdSubStep;
}

/* ==== game/CardForceBackup.c (0x80098e50) ==== */


} /* extern "C" */

extern "C"{
void card_force_backup_now(void)
{
    PlayerData *dst = &g_backupData.player;
    g_backupData.captured = 1;
    *dst = g_playerData;
    card_backup();
}
}

extern "C" {

/* ==== game/Sci2Card_FlagReceiptTestEnable.c (0x800991d8) ==== */
extern unsigned char g_cardReceiptTestFlag;
void Sci2Card_FlagReceiptTestEnable(void) {
    g_cardReceiptTestFlag = 1;
}
unsigned char Sci2Card_GetReceiptTestFlag(void) {
    return g_cardReceiptTestFlag;
}
int Sci2Card_GetUnpackStatusCode(void) {
    return g_cardUnpackStatus;
}
unsigned char Sci2Card_IsCardInReader(void) {
    return g_cardInReader;
}

/* ==== game/Sci2Card_PollResponseStatusTri.c (0x800991fc) ==== */
extern unsigned char Sci2Card_GetResponseStatus_p16(Sci2Card *card, unsigned char *status1,
unsigned char *status2, unsigned char *status3);


int Sci2Card_PollResponseStatusTri(void) {
    Sci2Card *card;
    unsigned char status1;
    unsigned char status2;
    unsigned char status3;
    if (!ServiceLatch_CheckTriggered()) {
        return 0;
    }
    card = Sci2Card_Singleton_Get();
    if (Sci2Card_IsIdleOrExhausted(card) == 1) {
        return 0;
    }
    return -(unsigned char)(Sci2Card_GetResponseStatus_p16(card, &status1, &status2, &status3) == 0) + 2;
}


/* ==== game/Sci2Card_GetPrintErrorCode.c (0x8009927c) ==== */
int Sci2Card_GetPrintErrorCode(void) {
    return g_cardPrintErrorCode;
}

/* ==== game/Sci2Card_ResetRetryAndStatus.c (0x80099284) ==== */
extern void Sci2Card_ResetRetryCount(Sci2Card *card);


void Sci2Card_ResetRetryAndStatus(void) {
    if (ServiceLatch_CheckTriggered()) {
        Sci2Card_ResetRetryCount(Sci2Card_Singleton_Get());
        g_cardPrintErrorCode = CARDRW_PENDING;
        g_cardUnpackStatus = CARDREAD_NONE;
    }
}


/* ==== game/Sci2Card_BuildItemGetReceiptLine.c (0x800992c0) ==== */
extern const char *lbl_803FFDF0_p19[10];


extern char g_itemGetReceiptText[64];
#include "game/ItemAlias.h"


static inline int Receipt_ItemClass(int item) {
    signed char alias;
    int source = ItemAlias_DestToSource(item, (unsigned char *)&alias);
    int i;
    for (i = 0; i < 67; i++) {
        if (source == (*(const int(*)[67]) & sReceiptClassedItems)[i]) return (signed char)alias;
    }
    if (alias == 1) return 2;
    return -1;
}
static inline unsigned char Receipt_IsSpecialItem(int item) {
    int i;
    for (i = 0; i < 12; i++) {
        if (item == (*(const int(*)[12]) & sReceiptSpecialItems)[i]) return 1;
    }
    return 0;
}
char *Sci2Card_BuildItemGetReceiptLine(void) {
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
        if (isJapanese() == 0)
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
        hundreds = lbl_803FFDF0_p19[count / 100];
    if (count < 10)
        tens = "  ";
    else
        tens = lbl_803FFDF0_p19[(count / 10) % 10];
    if (count <= 0)
        ones = "  ";
    else
        ones = lbl_803FFDF0_p19[count % 10];
    if (g_playerData.playsLeft >= 49 && extra == 1) {
        if (isJapanese() == 0) {
            sprintf(g_itemGetReceiptText, sItemGetLinesJa[2], hundreds, tens, ones);
        } else {
            sprintf(g_itemGetReceiptText, sItemGetLinesEn[2], hundreds, tens, ones);
        }
    } else if (g_playerData.playsLeft >= 49 && count == 14) {
        if (isJapanese() == 0) {
            sprintf(g_itemGetReceiptText, sItemGetLinesJa[1], hundreds, tens, ones);
        } else {
            sprintf(g_itemGetReceiptText, sItemGetLinesEn[1], hundreds, tens, ones);
        }
    } else if (ordinary == 1) {
        if (isJapanese() == 0) {
            sprintf(g_itemGetReceiptText, sItemGetLinesJa[4], hundreds, tens, ones);
        } else {
            sprintf(g_itemGetReceiptText, sItemGetLinesEn[4], hundreds, tens, ones);
        }
    } else if (special == 1) {
        if (isJapanese() == 0) {
            sprintf(g_itemGetReceiptText, sItemGetLinesJa[7], hundreds, tens, ones);
        } else {
            sprintf(g_itemGetReceiptText, sItemGetLinesEn[7], hundreds, tens, ones);
        }
    } else if (remaining <= 5) {
        if (isJapanese() == 0) {
            sprintf(g_itemGetReceiptText, sItemGetLinesJa[5], hundreds, tens, ones, lbl_803FFDF0_p19[remaining]);
        } else {
            sprintf(g_itemGetReceiptText, sItemGetLinesEn[5], hundreds, tens, ones, lbl_803FFDF0_p19[remaining]);
        }
    } else {
        if (isJapanese() == 0) {
            sprintf(g_itemGetReceiptText, sItemGetLinesJa[0], hundreds, tens, ones);
        } else {
            sprintf(g_itemGetReceiptText, sItemGetLinesEn[0], hundreds, tens, ones);
        }
    }
    return g_itemGetReceiptText;
}

/* ==== game/Sci2Card_PopulateRankRowByMode.c (0x800997e4) ==== */
#include "game/clGame.h"
void Sci2Card_PopulateRankRowByMode(int *key, unsigned char *ranks, unsigned char *mode) {
    PlayerData *alt = &g_playerDataBackup;
    PlayerData *data = &g_playerData;
    int i;
    for (i = 0; i < 8; i++) {
        ranks[i] = 0;
    }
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

/* ==== the unit's zero-initialized globals (.bss 0x805AC550, .sbss 0x806D122C) ==== */
} /* extern "C" */
extern "C" {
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
/* 0x805AC5F0: 16 bytes of .bss that nothing in the image reads or writes
 * (the next unit's .bss is only 8-aligned, so it is not padding). */
#pragma force_active on
unsigned char Sci2Card_bss_805AC5F0[0x10];
#pragma force_active reset
}
/* (exceptions stay on to the end of the file: the static initializer is
 * generated there and has an exception table entry in the original) */
