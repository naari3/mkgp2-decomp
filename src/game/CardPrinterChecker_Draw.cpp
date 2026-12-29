#include "dolphin/os.h"
#include "libc/stdio.h"
#include "game/types/va_list.h"
#include "game/types/TextManager.h"
#include "game/BootDispatcher.h"
#include "game/CardPrinterChecker_Draw.h"
/* The card printer check's text (0x8008F5D4..0x8008FA2C): formatted text
 * helpers and the status drawing, with the error labels E51..E55 and the
 * reader's status bytes.
 *
 * C++ with exceptions: the TextManager local has an empty inline destructor,
 * so the normal path calls nothing and only the unwind action names it (the
 * kept copy is in an earlier unit; this unit's weak copy is dropped at link
 * together with its extab entry). Plain source order gives the extab. */
#include "game/TextRenderer_Draw.h"
extern "C" {
/* This unit's .rodata, 0x803134C0..0x80313648. */
/* [error code - 1][isEnglishVersion() == 0 ? Japanese : English][line] */
const char *const g_printerErrorLabels[6][2][2] = {
    { { "リーダライタの接続を確認してください", "E５１" }, { "Please confirm card R/W connections.", "E５１" } },
    { { "データを正しく保存できませんでした", "E５２" }, { "Data save failure", "E５２" } },
    { { "カードが詰まりました", "E５３" }, { "Card jam.", "E５３" } },
    { { "データを正しくプリントできませんでした", "E５４" }, { "Card printing has failed", "E５４" } },
    { { "リーダライタに異常が発生しました", "E５５" }, { "Card writer error", "E５５" } },
    { { 0, 0 }, { 0, 0 } },
};
} /* extern "C" */

#include "game/Sci2Card.h"
#include "game/Sci2Card_Status.h"
#include "game/CardRwResult.h"
#include "game/types/Sci2Card.h"
extern "C" {
extern const char *const g_printerErrorLabels[][2][2]; /* status error labels [code - 1][isEnglishVersion][line] */

#include "libc/string.h"
void TexMgr_DrawText_Format_Variant4(int mode, float x, float y, const char *fmt, ...);
}

/* printf-style text at (x, y) in font `mode`, white. */
extern "C" void TexMgr_DrawText_Format_Variant4(int mode, float x, float y, const char *fmt, ...)
{
    va_list args;
    char buf[0x200];
    TextManager tm;

    tm.font = mode;
    tm.color = -1;
    tm.SetPos(x, y);
    int enabled = OSDisableInterrupts();
    va_start(args, fmt);
    vsprintf(buf, fmt, args);
    va_end(args);
    OSRestoreInterrupts(enabled);
    tm.SetTexture(buf);
    TextRenderer::GetInstance()->Draw(&tm, 0);
}

extern "C" void CardPrinterChecker_DrawResponseStatusBytes(unsigned char s1, unsigned char s2, unsigned char s3)
{
    TexMgr_DrawText_Format_Variant4(0, 156.0f, 76.0f, "RPS:");
    TexMgr_DrawText_Format_Variant4(0, 284.0f, 76.0f, "%02x", s1);
    TexMgr_DrawText_Format_Variant4(0, 368.0f, 76.0f, "%02x", s2);
    TexMgr_DrawText_Format_Variant4(0, 452.0f, 76.0f, "%02x", s3);
}

/* The printer's state as a PRINTERSTAT code, first match wins: OK, link
 * (retries used up), write error, card jam, printer error, else system. */
extern "C" int Sci2Card_ClassifyStatusToCode(void)
{
    Sci2Card *card = Sci2Card_Singleton_Get();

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
    return card->IsPrinterError() == 1 ? (int)PRINTERSTAT_PRINTER : PRINTERSTAT_SYSTEM;
}

extern "C" void CardPrinterChecker_DrawStatusErrorLabel(int code)
{
    if (code != PRINTERSTAT_OK) {
        code--;
        int x = (24 - strlen(g_printerErrorLabels[code][isEnglishVersion()][0])) * 4 + 232;
        const char *label = g_printerErrorLabels[code][isEnglishVersion()][0];
        TexMgr_DrawText_Format_Variant4(0, x, 200.0f, "%s", label);
        TexMgr_DrawText_Format_Variant4(0, 308.0f, 296.0f, "%s", g_printerErrorLabels[code][isEnglishVersion()][1]);
    }
}

/* The same as TexMgr_DrawText_Format_Variant4, a second copy. */
extern "C" void TexMgr_DrawText_Format_Variant3(int mode, float x, float y, const char *fmt, ...)
{
    va_list args;
    char buf[0x200];
    TextManager tm;

    tm.font = mode;
    tm.color = -1;
    tm.SetPos(x, y);
    int enabled = OSDisableInterrupts();
    va_start(args, fmt);
    vsprintf(buf, fmt, args);
    va_end(args);
    OSRestoreInterrupts(enabled);
    tm.SetTexture(buf);
    TextRenderer::GetInstance()->Draw(&tm, 0);
}
