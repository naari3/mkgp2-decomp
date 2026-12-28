/* The card printer check's text (0x8008F5D4..0x8008FA2C): the error labels
 * E51..E55 and the reader's status bytes. */
extern "C" {
#include "game/CardPrinterChecker_Draw.h"
#include "game/TextRenderer_Draw.h"
/* --- owned .rodata 0x803134C0..0x80313648 (tools/own_data.py) --- */
/* [error code - 1][isEnglishVersion() == 0 ? Japanese : English][line] */
const char *const g_printerErrorLabels[6][2][2] = {
    { { "リーダライタの接続を確認してください", "E５１" }, { "Please confirm card R/W connections.", "E５１" } },
    { { "データを正しく保存できませんでした", "E５２" }, { "Data save failure", "E５２" } },
    { { "カードが詰まりました", "E５３" }, { "Card jam.", "E５３" } },
    { { "データを正しくプリントできませんでした", "E５４" }, { "Card printing has failed", "E５４" } },
    { { "リーダライタに異常が発生しました", "E５５" }, { "Card writer error", "E５５" } },
    { { 0, 0 }, { 0, 0 } },
};
/*
 * Formatted text helpers and CardPrinterChecker status drawing,
 * 0x8008F5D4..0x8008FA2C.
 *
 * C++ with exceptions: the TextManager local has an empty inline destructor, so the
 * normal path calls nothing and only the unwind action names it (the kept copy
 * is in an earlier unit; this unit's weak copy is dropped at
 * link together with its extab entry). Plain source order gives the extab.
 */
} /* extern "C" */

#include "game/types/va_list.h"

#include "game/types/TextManager.h"
#include "game/BootDispatcher.h"

extern "C" {
extern const char *const g_printerErrorLabels[][2][2]; /* status error labels [code - 1][isEnglishVersion][line] */

/* Not from dolphin/os.h or the MSL headers: with dolphin/os.h this unit
 * declares __va_list twice (game/types/va_list.h), and the MSL headers are
 * not on the game units' include path. */
extern int OSDisableInterrupts(void);
extern void OSRestoreInterrupts(int);
extern int vsprintf(char *, const char *, va_list);
#include "libc/string.h"
#include "game/Sci2Card.h"
#include "game/Sci2Card_Status.h"
#include "game/CardRwResult.h"
#include "game/types/Sci2Card.h"
void TexMgr_DrawText_Format_Variant4(int mode, float x, float y, const char *fmt, ...);
}

extern "C" void TexMgr_DrawText_Format_Variant4(int mode, float x, float y, const char *fmt, ...)
{
    va_list args;
    char buf[0x200];
    TextManager tm;
    int enabled;

    tm.font = mode;
    tm.color = -1;
    tm.SetPos(x, y);
    enabled = OSDisableInterrupts();
    va_start(args, fmt);
    vsprintf(buf, fmt, args);
    va_end(args);
    OSRestoreInterrupts(enabled);
    tm.SetTexture(buf);
    TextRenderer_Draw(TextRenderer_GetInstance(), &tm, 0);
}

extern "C" void CardPrinterChecker_DrawResponseStatusBytes(unsigned char s1, unsigned char s2, unsigned char s3)
{
    TexMgr_DrawText_Format_Variant4(0, 156.0f, 76.0f, "RPS:");
    TexMgr_DrawText_Format_Variant4(0, 284.0f, 76.0f, "%02x", s1);
    TexMgr_DrawText_Format_Variant4(0, 368.0f, 76.0f, "%02x", s2);
    TexMgr_DrawText_Format_Variant4(0, 452.0f, 76.0f, "%02x", s3);
}

extern "C" int Sci2Card_ClassifyStatusToCode(void)
{
    struct Sci2Card *card = Sci2Card_Singleton_Get();

    if (card->IsReplyOk() == 1) {
        return PRINTERSTAT_OK;
    }
    if (card->IsRetryExhausted() == 1) {
        return PRINTERSTAT_LINK;
    }
    if (card->IsWriteError() == 1) {
        return PRINTERSTAT_WRITE;
    }
    if (card->IsCardJam() == 1) {
        return PRINTERSTAT_JAM;
    }
    return card->IsPrinterError() == 1 ? (int)PRINTERSTAT_PRINTER : (int)PRINTERSTAT_SYSTEM;
}

extern "C" void CardPrinterChecker_DrawStatusErrorLabel(int code)
{
    int x;
    const char *label;

    if (code != PRINTERSTAT_OK) {
        code--;
        x = (24 - strlen(g_printerErrorLabels[code][isEnglishVersion()][0])) * 4 + 232;
        label = g_printerErrorLabels[code][isEnglishVersion()][0];
        TexMgr_DrawText_Format_Variant4(0, x, 200.0f, "%s", label);
        TexMgr_DrawText_Format_Variant4(0, 308.0f, 296.0f, "%s", g_printerErrorLabels[code][isEnglishVersion()][1]);
    }
}

extern "C" void TexMgr_DrawText_Format_Variant3(int mode, float x, float y, const char *fmt, ...)
{
    va_list args;
    char buf[0x200];
    TextManager tm;
    int enabled;

    tm.font = mode;
    tm.color = -1;
    tm.SetPos(x, y);
    enabled = OSDisableInterrupts();
    va_start(args, fmt);
    vsprintf(buf, fmt, args);
    va_end(args);
    OSRestoreInterrupts(enabled);
    tm.SetTexture(buf);
    TextRenderer_Draw(TextRenderer_GetInstance(), &tm, 0);
}
