#include "game/types/c_region.h"
C_REGION_BEGIN
#include "game/types/text_word.h"
/* --- owned .rodata 0x803134C0..0x80313648 (tools/own_data.py) --- */
/* [error code - 1][isJapanese() == 0 ? Japanese : English][line] */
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
 * is TextManager_Dtor in an earlier unit; this unit's weak copy is dropped at
 * link together with its extab entry). Plain source order gives the extab.
 */

C_REGION_END
#pragma cplusplus on
#pragma exceptions on

#include "game/types/va_list.h"

#define TEXTMANAGER_EXTERN_CTOR
#include "game/types/TextManager.h"
#include "game/BootDispatcher.h"

extern "C" {
extern const char *const g_printerErrorLabels[][2][2]; /* status error labels [code - 1][isJapanese][line] */

extern int OSDisableInterrupts(void);
extern void OSRestoreInterrupts(int);
extern int vsprintf(char *, const char *, va_list);
extern unsigned long strlen(const char *s);
void TexMgr_SetTexture(void *self, const char *text, ...);
void TexMgr_SetPos(void *self, float x, float y);
void *TextRenderer_GetInstance(void);
void TextRenderer_Draw(void *mgr, void *self, int flag);
void *Sci2Card_Singleton_Get(void);
unsigned char Sci2Card_IsStatusOkNonTerm(void *card);
unsigned char Sci2Card_IsRetryExhausted(void *card);
unsigned char Sci2Card_IsStatus2Two(void *card);
unsigned char Sci2Card_IsStatus2Three(void *card);
unsigned char Sci2Card_IsStatus2Five(void *card);
void TexMgr_DrawText_Format_Variant4(int mode, float x, float y, const char *fmt, ...);
}

extern "C" void TexMgr_DrawText_Format_Variant3(int mode, float x, float y, const char *fmt, ...)
{
    va_list args;
    char buf[0x200];
    TextManager tm;
    int enabled;

    tm.font = mode;
    tm.color = -1;
    TexMgr_SetPos(&tm, x, y);
    enabled = OSDisableInterrupts();
    va_start(args, fmt);
    vsprintf(buf, fmt, args);
    va_end(args);
    OSRestoreInterrupts(enabled);
    TexMgr_SetTexture(&tm, buf);
    TextRenderer_Draw(TextRenderer_GetInstance(), &tm, 0);
}

extern "C" void CardPrinterChecker_DrawStatusErrorLabel(int code)
{
    int x;
    const char *label;

    if (code != 0) {
        code--;
        x = (24 - strlen(g_printerErrorLabels[code][isJapanese()][0])) * 4 + 232;
        label = g_printerErrorLabels[code][isJapanese()][0];
        TexMgr_DrawText_Format_Variant4(0, x, 200.0f, "%s", label);
        TexMgr_DrawText_Format_Variant4(0, 308.0f, 296.0f, "%s", g_printerErrorLabels[code][isJapanese()][1]);
    }
}

extern "C" int Sci2Card_ClassifyStatusToCode(void)
{
    void *card = Sci2Card_Singleton_Get();

    if (Sci2Card_IsStatusOkNonTerm(card) == 1) {
        return 0;
    }
    if (Sci2Card_IsRetryExhausted(card) == 1) {
        return 1;
    }
    if (Sci2Card_IsStatus2Two(card) == 1) {
        return 2;
    }
    if (Sci2Card_IsStatus2Three(card) == 1) {
        return 3;
    }
    return Sci2Card_IsStatus2Five(card) == 1 ? 4 : 5;
}

extern "C" void CardPrinterChecker_DrawResponseStatusBytes(unsigned char s1, unsigned char s2, unsigned char s3)
{
    TexMgr_DrawText_Format_Variant4(0, 156.0f, 76.0f, "RPS:");
    TexMgr_DrawText_Format_Variant4(0, 284.0f, 76.0f, "%02x", s1);
    TexMgr_DrawText_Format_Variant4(0, 368.0f, 76.0f, "%02x", s2);
    TexMgr_DrawText_Format_Variant4(0, 452.0f, 76.0f, "%02x", s3);
}

extern "C" void TexMgr_DrawText_Format_Variant4(int mode, float x, float y, const char *fmt, ...)
{
    va_list args;
    char buf[0x200];
    TextManager tm;
    int enabled;

    tm.font = mode;
    tm.color = -1;
    TexMgr_SetPos(&tm, x, y);
    enabled = OSDisableInterrupts();
    va_start(args, fmt);
    vsprintf(buf, fmt, args);
    va_end(args);
    OSRestoreInterrupts(enabled);
    TexMgr_SetTexture(&tm, buf);
    TextRenderer_Draw(TextRenderer_GetInstance(), &tm, 0);
}
