#include "game/types/text_word.h"
#include "game/types/c_region.h"
C_REGION_BEGIN
/* 23 TUs merged by tools/merge_tus.py, .text 0x80094d80..0x80099994.
 * Each section is the preprocessed original TU with its names suffixed _pN
 * (tools/extab_user_renames.json maps the symbols back). */
/* ==== pool (tools/data2c.py) ==== */
extern char lbl_806D3578[];
extern char lbl_806D3580[];
/* element type read off the values (all floats), not from code */
static const float Sci2Card_BuildRetryReceiptLine_rodata_80317948[255] = {
    1.0f, 0.7f, 0.9f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f,
    66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f,
    66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f,
    66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f,
    0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f,
    66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f,
    66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f,
    66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f,
    66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f,
    66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f,
    66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f,
    0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f,
    66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f,
    66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f,
    66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f,
    66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f,
    66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f,
    66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f,
    0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f,
    66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f,
    66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f,
    66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 83.333336f, 1000.0f,
    83.333336f, 2000.0f, 83.333336f, 3000.0f, 83.333336f, 4000.0f, 83.333336f, 5000.0f,
    83.333336f, 0.0f, 0.0f, 500.0f, 83.333336f, 1000.0f, 83.333336f, 2000.0f,
    83.333336f, 3000.0f, 83.333336f, 4000.0f, 83.333336f, 5000.0f, 83.333336f, 0.0f,
    0.0f, 500.0f, 83.333336f, 1000.0f, 83.333336f, 2000.0f, 83.333336f, 3000.0f,
    83.333336f, 4000.0f, 83.333336f, 5000.0f, 83.333336f, 0.0f, 0.0f, 500.0f,
    83.333336f, 1000.0f, 83.333336f, 2000.0f, 83.333336f, 3000.0f, 83.333336f, 4000.0f,
    83.333336f, 5000.0f, 83.333336f, 0.0f, 0.0f, 500.0f, 83.333336f, 1000.0f,
    83.333336f, 2000.0f, 83.333336f, 3000.0f, 83.333336f, 4000.0f, 83.333336f, 5000.0f,
    83.333336f, 0.0f, 0.0f, 500.0f, 83.333336f, 1000.0f, 83.333336f, 2000.0f,
    83.333336f, 3000.0f, 83.333336f, 4000.0f, 83.333336f, 5000.0f, 83.333336f
};
static const unsigned char Sci2Card_BuildRetryReceiptLine_rodata_80317D44[12] = { 0x20, 0x20, 0x11, 0x25, 0x2D, 0x31, 0x31, 0x73, 0x14, 0x00, 0x00, 0x00 };
static const char lbl_80317D50[] = "             %s %s";
static const char lbl_80317D64[] = "                    %s";
static const char lbl_80317D7C[] = "              %5d";
static const char lbl_80317D90[] = "  %s %6s%s";
static const char lbl_80317D9C[] = " %4s%2s%2s%2s%2s";
/* The score receipt layout: one format string and its printer line per row. */
typedef struct ScoreReceiptFormat {
const char *format;
unsigned char line;
unsigned char reserved[3];
} ScoreReceiptFormat;
static const ScoreReceiptFormat Sci2Card_BuildScoreReceiptLine_rodata_80317DB0[10] = {
    { (const char *)&Sci2Card_BuildRetryReceiptLine_rodata_80317D44, 0 },
    { (const char *)&lbl_80317D50, 0 },
    { (const char *)&lbl_80317D64, 0 },
    { (const char *)&lbl_80317D7C, 0 },
    { (const char *)&lbl_80317D90, 0 },
    { (const char *)&lbl_806D3578, 3 },
    { (const char *)&lbl_806D3578, 3 },
    { (const char *)&lbl_80317D9C, 6 },
    { (const char *)&lbl_80317D9C, 7 },
    { (const char *)&lbl_806D3580, 9 }
};
/* element type read off the values (all small integers), not from code */
static const int Sci2Card_BuildItemGetReceiptLine_rodata_80317E00[67] = {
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
static const unsigned int Sci2Card_BuildItemGetReceiptLine_rodata_80317F0C[12] = { 0x0000002E, 0x00000030, 0x00000033, 0x0000002F, 0x00000031, 0x00000032, 0x00000034, 0x00000035, 0x00000036, 0x00000039, 0x00000037, 0x00000038 };
static const unsigned char Sci2Card_BuildRetryReceiptLine_rodata_80317F3C[28] = { 0x25, 0x73, 0x25, 0x73, 0x25, 0x73, 0x8C, 0xC2, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x00, 0x00, 0x00 };
static const unsigned char Sci2Card_BuildRetryReceiptLine_rodata_80317F58[28] = { 0x25, 0x73, 0x25, 0x73, 0x25, 0x73, 0x8C, 0xC2, 0x20, 0x8A, 0xEE, 0x96, 0x7B, 0xB1, 0xB2, 0xC3, 0xD1, 0xB9, 0xDE, 0xAF, 0xC4, 0x81, 0x49, 0x20, 0x20, 0x00, 0x00, 0x00 };
static const unsigned char Sci2Card_BuildRetryReceiptLine_rodata_80317F74[28] = { 0x25, 0x73, 0x25, 0x73, 0x25, 0x73, 0x8C, 0xC2, 0x20, 0xBA, 0xDE, 0xB0, 0xD9, 0xC4, 0xDE, 0xB1, 0xB2, 0xC3, 0xD1, 0xB9, 0xDE, 0xAF, 0xC4, 0x81, 0x49, 0x00, 0x00, 0x00 };
static const unsigned char Sci2Card_BuildRetryReceiptLine_rodata_80317F90[28] = { 0x25, 0x73, 0x25, 0x73, 0x25, 0x73, 0x8C, 0xC2, 0x20, 0xCC, 0xDF, 0xD7, 0xBD, 0xB1, 0xB2, 0xC3, 0xD1, 0xB9, 0xDE, 0xAF, 0xC4, 0x81, 0x49, 0x20, 0x20, 0x00, 0x00, 0x00 };
static const unsigned char Sci2Card_BuildRetryReceiptLine_rodata_80317FAC[28] = { 0x25, 0x73, 0x25, 0x73, 0x25, 0x73, 0x8C, 0xC2, 0x20, 0xBD, 0xCD, 0xDF, 0xBC, 0xAC, 0xD9, 0xB1, 0xB2, 0xC3, 0xD1, 0xB9, 0xDE, 0xAF, 0xC4, 0x81, 0x49, 0x00, 0x00, 0x00 };
static const unsigned char Sci2Card_BuildRetryReceiptLine_rodata_80317FC8[28] = { 0x25, 0x73, 0x25, 0x73, 0x25, 0x73, 0x8C, 0xC2, 0x20, 0x81, 0x99, 0x8E, 0x63, 0x82, 0xE8, 0x25, 0x73, 0x8C, 0xC2, 0x81, 0x99, 0x20, 0x20, 0x20, 0x20, 0x00, 0x00, 0x00 };
static const unsigned char Sci2Card_BuildRetryReceiptLine_rodata_80317FE4[28] = { 0x82, 0x50, 0x82, 0x50, 0x82, 0x55, 0x8C, 0xC2, 0x20, 0x81, 0x9A, 0xB1, 0xB2, 0xC3, 0xD1, 0xBA, 0xDD, 0xCC, 0xDF, 0xD8, 0xB0, 0xC4, 0x81, 0x49, 0x20, 0x00, 0x00, 0x00 };
static const unsigned char Sci2Card_BuildRetryReceiptLine_rodata_80318000[28] = { 0x25, 0x73, 0x25, 0x73, 0x25, 0x73, 0x8C, 0xC2, 0x20, 0xC4, 0xD8, 0xCC, 0xDF, 0xD9, 0xB1, 0xB2, 0xC3, 0xD1, 0xB9, 0xDE, 0xAF, 0xC4, 0x81, 0x49, 0x20, 0x00, 0x00, 0x00 };
static const char lbl_8031801C[] = "%s%s%s                   ";
static const char lbl_80318038[] = "%s%s%s Basic Item Get!   ";
static const char lbl_80318054[] = "%s%s%s Gold Item Get!    ";
static const char lbl_80318070[] = "%s%s%s Plus Item Get!    ";
static const char lbl_8031808C[] = "%s%s%s SP Item Get!      ";
static const char lbl_803180A8[] = "%s%s%s %s more left      ";
static const unsigned int Sci2Card_BuildRetryReceiptLine_rodata_803180C4[7] = { TEXT_WORD(0x82, 'P', 0x82, 'P'), TEXT_WORD(0x82, 'U', ' ', 'i'), TEXT_WORD('t', 'e', 'm', ' '), TEXT_WORD('c', 'o', 'm', 'p'), TEXT_WORD('l', 'e', 't', 'e'), TEXT_WORD(' ', ' ', ' ', ' '), TEXT_WORD(' ', 0, 0, 0) };
static const unsigned int lbl_803180E0[7] = { TEXT_WORD('%', 's', '%', 's'), TEXT_WORD('%', 's', ' ', 't'), TEXT_WORD('r', 'i', 'p', 'l'), TEXT_WORD('e', ' ', 'i', 't'), TEXT_WORD('e', 'm', ' ', 'g'), TEXT_WORD('e', 't', ' ', ' '), TEXT_WORD(' ', 0, 0, 0) };
static const unsigned int lbl_803180FC[3] = { TEXT_WORD(0x82, 'm', 0x82, '`'), TEXT_WORD(0x82, 'l', 0x82, 'b'), TEXT_WORD(0x82, 'n', 0, 0) };
static const unsigned int Sci2Card_BuildScoreReceiptLine_rodata_80318108[3] = { TEXT_WORD(0x91, 0xCE, 0x90, 0xED), TEXT_WORD(0x83, 0x8C, 0x81, '['), TEXT_WORD(0x83, 'X', 0, 0) };
static const unsigned int lbl_80318114[3] = { TEXT_WORD('T', 'E', 'S', 'T'), TEXT_WORD(' ', 'P', 'R', 'I'), TEXT_WORD('N', 'T', 0, 0) };
static const unsigned int lbl_80318120[6] = { TEXT_WORD(0x82, 's', 0x82, 'd'), TEXT_WORD(0x82, 'r', 0x82, 's'), TEXT_WORD(0x81, '@', 0x82, 'o'), TEXT_WORD(0x82, 'q', 0x82, 'h'), TEXT_WORD(0x82, 'm', 0x82, 's'), 0x00000000 };
static const unsigned char Sci2Card_GetReceiptStringEntry_rodata_80318138[312] = { 0x1B, 0x67, 0x01, 0x1B, 0x67, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1B, 0x67, 0x07, 0x1B, 0x67, 0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1B, 0x67, 0x09, 0x1B, 0x67, 0x0A, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1B, 0x67, 0x0B, 0x1B, 0x67, 0x0C, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1B, 0x67, 0x0D, 0x1B, 0x67, 0x0E, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1B, 0x67, 0x0F, 0x1B, 0x67, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1B, 0x67, 0x03, 0x1B, 0x67, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1B, 0x67, 0x05, 0x1B, 0x67, 0x06, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1B, 0x67, 0x11, 0x1B, 0x67, 0x12, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1B, 0x67, 0x17, 0x1B, 0x67, 0x18, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1B, 0x67, 0x19, 0x1B, 0x67, 0x1A, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1B, 0x67, 0x1B, 0x1B, 0x67, 0x1C, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1B, 0x67, 0x1D, 0x1B, 0x67, 0x1E, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1B, 0x67, 0x1F, 0x1B, 0x67, 0x20, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1B, 0x67, 0x13, 0x1B, 0x67, 0x14, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1B, 0x67, 0x15, 0x1B, 0x67, 0x16, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1B, 0x67, 0x21, 0x1B, 0x67, 0x22, 0x1B, 0x67, 0x23, 0x1B, 0x67, 0x24, 0x00, 0x1B, 0x67, 0x25, 0x1B, 0x67, 0x26, 0x1B, 0x67, 0x27, 0x1B, 0x67, 0x28, 0x00, 0x1B, 0x67, 0x29, 0x1B, 0x67, 0x2A, 0x1B, 0x67, 0x2B, 0x1B, 0x67, 0x2C, 0x00, 0x1B, 0x67, 0x2D, 0x1B, 0x67, 0x2E, 0x1B, 0x67, 0x2F, 0x1B, 0x67, 0x30, 0x00, 0x1B, 0x67, 0x31, 0x1B, 0x67, 0x32, 0x1B, 0x67, 0x33, 0x1B, 0x67, 0x34, 0x00, 0x1B, 0x67, 0x35, 0x1B, 0x67, 0x36, 0x1B, 0x67, 0x37, 0x1B, 0x67, 0x38, 0x00, 0x1B, 0x67, 0x39, 0x1B, 0x67, 0x3A, 0x1B, 0x67, 0x3B, 0x00, 0x00, 0x00, 0x00, 0x1B, 0x67, 0x3C, 0x1B, 0x67, 0x3D, 0x1B, 0x67, 0x3E, 0x00, 0x00, 0x00, 0x00 };

/* ItemGet receipt tables (.data 0x803FFDF0): defined before the first function so they precede the switch tables. */
extern const char lbl_806D35D4_p19[3];
extern const char lbl_806D35E4_p19[4];
extern const char lbl_806D3594_p19[];
extern const char lbl_806D3598_p19[];
extern const char lbl_806D359C_p19[];
extern const char lbl_806D35A0_p19[];
extern const char lbl_806D35A4_p19[];
extern const char lbl_806D35A8_p19[];
extern const char lbl_806D35AC_p19[];
extern const char lbl_806D35B0_p19[];
extern const char lbl_806D35B4_p19[];
extern const char lbl_806D35B8_p19[];
extern const char *lbl_803FFDF0_p19[10] = {
lbl_806D3594_p19, lbl_806D3598_p19, lbl_806D359C_p19, lbl_806D35A0_p19, lbl_806D35A4_p19, lbl_806D35A8_p19, lbl_806D35AC_p19, lbl_806D35B0_p19, lbl_806D35B4_p19, lbl_806D35B8_p19
};
static const char *receiptEnglish_p19[8] = {
(*(const char (*)[])&Sci2Card_BuildRetryReceiptLine_rodata_80317F3C), (*(const char (*)[])&Sci2Card_BuildRetryReceiptLine_rodata_80317F58), (*(const char (*)[])&Sci2Card_BuildRetryReceiptLine_rodata_80317F74), (*(const char (*)[])&Sci2Card_BuildRetryReceiptLine_rodata_80317F90), (*(const char (*)[])&Sci2Card_BuildRetryReceiptLine_rodata_80317FAC), (*(const char (*)[])&Sci2Card_BuildRetryReceiptLine_rodata_80317FC8), (*(const char (*)[])&Sci2Card_BuildRetryReceiptLine_rodata_80317FE4), (*(const char (*)[])&Sci2Card_BuildRetryReceiptLine_rodata_80318000)
};
static const char *receiptJapanese_p19[8] = {
(*(const char (*)[])&lbl_8031801C), (*(const char (*)[])&lbl_80318038), (*(const char (*)[])&lbl_80318054), (*(const char (*)[])&lbl_80318070), (*(const char (*)[])&lbl_8031808C), (*(const char (*)[])&lbl_803180A8), (*(const char (*)[])&Sci2Card_BuildRetryReceiptLine_rodata_803180C4), (*(const char (*)[])&lbl_803180E0)
};

/* ==== game/Sci2Card_BuildRetryReceiptLine.c (0x80094d80) ==== */
#pragma exceptions on
#pragma use_lmw_stmw on
extern void *Sci2Card_Singleton_Get(void);
extern unsigned char Sci2Card_IsIdleOrExhausted(void *card);
extern unsigned char Sci2Card_IsStatusOkNonTerm(void *card);
extern unsigned char Sci2Card_IsStatus3Five(void *card);
extern unsigned char Sci2Card_IsRetryExhausted(void *card);
extern unsigned char Sci2Card_IsStatus2Two(void *card);
extern unsigned char Sci2Card_IsStatus2One(void *card);
extern unsigned char Sci2Card_IsStatus2Three(void *card);
extern unsigned char Sci2Card_IsStatus2Five(void *card);
extern unsigned char Sci2Card_IsStatus2A(void *card);
extern void Sci2Card_GetResponseStatus(void *card, unsigned char *a, unsigned char *b, unsigned char *c);
extern unsigned char ServiceLatch_CheckTriggered(void);
extern unsigned char Sci2Card_IsStatus3Zero(void *card);
extern int Sci2Card_BuildScoreReceiptLine(int line);
extern int Sci2Card_BuildRetryReceiptLine(int line);
unsigned char Sci2Card_PrintReceipt_PollState(void);
unsigned char Sci2Card_PrintReceipt_StartFlow(int mode, unsigned char header, unsigned char retry);
extern int lbl_806D1210;
extern int lbl_806CF0DC;
extern int lbl_806CF0E0;
extern int lbl_806CF0E4;
extern int lbl_806CF0E8;
extern int lbl_806CF0EC;
extern int lbl_806D1214;
extern int lbl_806D1218;
extern unsigned char lbl_806D121C;
extern unsigned char lbl_806D1228;
extern unsigned char lbl_806D1229;
extern unsigned char lbl_806D122A;
extern unsigned char lbl_806D122B;
extern int lbl_806D123C;
extern signed char g_playerData[];
static inline void Sci2Card_SetFailCode(void)
{
void *card = Sci2Card_Singleton_Get();
unsigned char status1;
unsigned char status2;
unsigned char status3;
lbl_806D1210 = 0;
if (Sci2Card_IsStatus3Five(card) == 1) {
lbl_806D1210 = 2;
}
if (Sci2Card_IsRetryExhausted(card) == 1) {
lbl_806D1210 = 101;
}
if (Sci2Card_IsStatus2Two(card) == 1) {
lbl_806D1210 = 102;
}
if (Sci2Card_IsStatus2One(card) == 1) {
lbl_806D1210 = 103;
}
if (Sci2Card_IsStatus2Three(card) == 1) {
lbl_806D1210 = 104;
}
if (Sci2Card_IsStatus2Five(card) == 1) {
lbl_806D1210 = 105;
}
if (Sci2Card_IsStatus2A(card) == 1) {
lbl_806D1210 = 106;
}
if (lbl_806D1210 == 0) {
Sci2Card_GetResponseStatus(card, &status1, &status2, &status3);
if (status3 == 50) {
lbl_806D1210 = 100;
} else {
lbl_806D1210 = 1;
}
}
}
static inline unsigned char Receipt_IsDone(int line)
{
unsigned char done = 0;
if (line >= 9 && lbl_806CF0EC == 1) {
done = 1;
} else if (line >= 10) {
done = 1;
} else if (line >= 2 && lbl_806CF0EC == 0) {
done = 1;
}
return done;
}
static inline void Receipt_BuildLine(int line)
{
int next;
if (lbl_806D122B == 0) {
next = Sci2Card_BuildScoreReceiptLine(line);
} else {
next = Sci2Card_BuildRetryReceiptLine(line);
}
lbl_806D1218 = next;
}
static inline unsigned char Receipt_Advance(void)
{
int line = lbl_806D1218;
if (Receipt_IsDone(line) == 1) {
lbl_806D122A = 0;
lbl_806D1210 = 1;
lbl_806D122B = 0;
return 1;
}
Receipt_BuildLine(line);
return 0;
}
static inline unsigned char Receipt_StartFlow(int mode, unsigned char header, unsigned char retry)
{
lbl_806D122B = retry;
if (!ServiceLatch_CheckTriggered()) {
lbl_806D122A = 1;
lbl_806D121C = 0;
lbl_806CF0E4 = 5;
lbl_806D1210 = 1;
return 1;
}
lbl_806CF0EC = mode;
lbl_806D1210 = 0;
lbl_806D122A = 1;
lbl_806D121C = 0;
lbl_806CF0E4 = 5;
lbl_806D1218 = 0;
lbl_806D123C = 0;
Sci2Card_Singleton_Get();
if (lbl_806CF0EC == 0 || lbl_806CF0EC == 3) {
if (header == 1) {
Receipt_BuildLine(-3);
} else {
Receipt_BuildLine(0);
}
} else {
lbl_806D1218 = lbl_806CF0EC == 2 ? 9 : 2;
if (Receipt_Advance() == 1) {
return 1;
}
}
return 1;
}
static inline unsigned char Receipt_PollState(void)
{
void *card;
unsigned char status1;
unsigned char status2;
unsigned char status3;
if (!ServiceLatch_CheckTriggered()) {
lbl_806D1210 = 1;
return 1;
}
if (lbl_806D1210 != 0) {
return 1;
}
card = Sci2Card_Singleton_Get();
Sci2Card_GetResponseStatus(Sci2Card_Singleton_Get(), &status1, &status2, &status3);
if (Sci2Card_IsIdleOrExhausted(card) == 1) {
if (!Sci2Card_IsStatusOkNonTerm(card)) {
Sci2Card_SetFailCode();
return 1;
}
if (Sci2Card_IsStatus3Zero(card) == 1) {
if (Receipt_Advance() == 1) {
lbl_806D122A = 0;
lbl_806D1210 = 1;
lbl_806D122B = 0;
return 1;
}
}
}
return 0;
}
extern void *memset(void *, int, unsigned long);
extern int sprintf(char *, const char *, ...);
extern char *strcat(char *, const char *);
extern int isJapanese(void);
extern const char *Sci2Card_GetReceiptStringEntry_p0(int);
extern void Sci2Card_SendCmdLedSet(void *, int, int);
extern void Sci2Card_SendCmdRegister(void *, char *, unsigned char, unsigned char, unsigned char);

extern const char *Sci2Card_BuildRetryReceiptLine_data_803FFDF0[];
extern const char *Sci2Card_BuildRetryReceiptLine_data_806CF0F0[2];
extern unsigned char lbl_806D1225;
extern char Sci2Card_BuildRetryReceiptLine_bss_806D1230[7];
extern const char lbl_806D35BC[2], lbl_806D35C0[4], lbl_806D35C4[3];
extern const char lbl_806D35C8[7], lbl_806D35D0[4], lbl_806D35D4[3];
extern const char lbl_806D35D8[4], lbl_806D35DC[5];
typedef struct RetryReceiptFormat {
const char *format;
unsigned char rows;
unsigned char reserved[3];
} RetryReceiptFormat;
static inline const char *Retry_WinLabel(void) { if (isJapanese() == 0) return (const char *)Sci2Card_BuildScoreReceiptLine_rodata_80318108; return lbl_806D35C8; }
static inline char *Retry_WinDigits(void)
{
char number[4];
char *cursor;
int i;
memset(Sci2Card_BuildRetryReceiptLine_bss_806D1230, 0, 7);
sprintf(number, lbl_806D35D0, 999);

for (i = 0; i < 3; ++i) {
if (number[i] != ' ') strcat(Sci2Card_BuildRetryReceiptLine_bss_806D1230, Sci2Card_BuildRetryReceiptLine_data_803FFDF0[number[i] - '0']);
else strcat(Sci2Card_BuildRetryReceiptLine_bss_806D1230, lbl_806D35D4);
}
return Sci2Card_BuildRetryReceiptLine_bss_806D1230;
}
static inline const char *Retry_Text(int i) { return Sci2Card_GetReceiptStringEntry_p0(i); }
int Sci2Card_BuildRetryReceiptLine(int line)
{
char output[0x1400];
char scratch[0x200];
unsigned char finish = 0;
unsigned char update = 0;
void *card = Sci2Card_Singleton_Get();
if (line < 0) {
if (lbl_806D1225 == 0) Sci2Card_SendCmdLedSet(card, 12, 1);
return line + 1;
}
memset(output, 0, 0x1400);
switch (line) {
case 0:
memset(scratch, 0, 0x200) ;
sprintf(output, Sci2Card_BuildScoreReceiptLine_rodata_80317DB0[line].format , (const char *)lbl_803180FC);
if (lbl_806D123C == line) update = 1 ;
strcat(output, lbl_806D35BC) ;
++line;
break;
case 1: {
const char *text;
memset(scratch, 0, 0x200) ;
if (isJapanese() == 0) text = Sci2Card_GetReceiptStringEntry_p0(22);
else text = Sci2Card_GetReceiptStringEntry_p0(23);
sprintf(scratch, Sci2Card_BuildScoreReceiptLine_rodata_80317DB0[line].format , text, lbl_806D35C0);
if (lbl_806D123C == line) update = 1 ;
strcat(output, scratch) ;
strcat(output, lbl_806D35C4);
++line;
break;
}
case 2:
memset(scratch, 0, 0x200) ;
if (lbl_806D123C == line) update = 1 ;
{ const char *text = Sci2Card_BuildRetryReceiptLine_data_806CF0F0[isJapanese()];
sprintf(scratch, Sci2Card_BuildScoreReceiptLine_rodata_80317DB0[line].format , text); }
strcat(output, scratch) ;
strcat(output, lbl_806D35BC) ;
++line;
case 3:
memset(scratch, 0, 0x200) ;
if (lbl_806D123C == line) update = 1 ;
sprintf(scratch, Sci2Card_BuildScoreReceiptLine_rodata_80317DB0[line].format , 99999);
strcat(output, scratch) ;
strcat(output, lbl_806D35BC) ;
++line;
case 4: {
const char *label;
char *digits;
const char *suffix;
memset(scratch, 0, 0x200) ;
label = Retry_WinLabel();
digits = Retry_WinDigits();
suffix = isJapanese() == 0 ? lbl_806D35D8 : lbl_806D35DC;
sprintf(scratch, Sci2Card_BuildScoreReceiptLine_rodata_80317DB0[line].format , label, digits, suffix);
if (lbl_806D123C == line) update = 1 ;
strcat(output, scratch) ;
strcat(output, lbl_806D35BC) ;
++line;
break;
}
case 5:
memset(scratch, 0, 0x200) ;
if (lbl_806D123C == line) update = 1 ;
sprintf(scratch, Sci2Card_BuildScoreReceiptLine_rodata_80317DB0[line].format , (const char *)lbl_80318114);
strcat(output, scratch) ;
strcat(output, lbl_806D35BC) ;
++line;
case 6:
memset(scratch, 0, 0x200) ;
if (lbl_806D123C == line) update = 1 ;
sprintf(scratch, Sci2Card_BuildScoreReceiptLine_rodata_80317DB0[line].format , (const char *)lbl_80318120);
strcat(output, scratch) ;
strcat(output, lbl_806D35C4);
++line;
break;
case 7: {
const char *a, *b, *c, *d;
memset(scratch, 0, 0x200) ;
a = Retry_Text(6);
b = Retry_Text(0);
c = Retry_Text(7);
d = Retry_Text(1);
sprintf(scratch, Sci2Card_BuildScoreReceiptLine_rodata_80317DB0[line].format , Sci2Card_GetReceiptStringEntry_p0(18), a, b, c, d);
if (lbl_806D123C == line) update = 1 ;
strcat(output, scratch) ;
strcat(output, lbl_806D35BC) ;
++line;
break;
}
case 8: {
const char *a, *b, *c, *d;
memset(scratch, 0, 0x200) ;
a = Retry_Text(2);
b = Retry_Text(3);
c = Retry_Text(4);
d = Retry_Text(5);
sprintf(scratch, Sci2Card_BuildScoreReceiptLine_rodata_80317DB0[line].format , Sci2Card_GetReceiptStringEntry_p0(19), a, b, c, d);
if (lbl_806D123C == line) update = 1 ;
strcat(output, scratch) ;
strcat(output, lbl_806D35BC) ;
++line;
break;
}
case 9: {
finish = 1;
memset(scratch, 0, 0x200) ;
if (lbl_806D123C == line) update = 1 ;
{ int i; for (i = 0; i < 25; i++) scratch[i] = 'A'; scratch[i] = 0; }
strcat(output, scratch) ;
++line;
break;
}
default: return line;
}
Sci2Card_SendCmdRegister(card, output,
(unsigned char)(Sci2Card_BuildScoreReceiptLine_rodata_80317DB0[line - 1].line + 1),
finish, update);
return line;
}
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/Sci2Card_BuildScoreReceiptLine.c (0x80095388) ==== */
#pragma exceptions on
#pragma use_lmw_stmw on
typedef struct ScoreReceiptPlayer {
char name[13];
unsigned char item;
unsigned short wins;
unsigned char pad10[4];
unsigned int raceTime;
unsigned char cup, longRound, reverse;
unsigned char pad1B;
int ccClass, character, kart;
unsigned char pad28[0x199 - 0x28];
unsigned char hasTitle;
unsigned char pad19A;
unsigned char b19B, b19C;
unsigned char pad19D[0x1B1 - 0x19D];
unsigned char b1B1;
} ScoreReceiptPlayer;
extern ScoreReceiptPlayer g_playerData_p1;

extern const char *Sci2Card_BuildRetryReceiptLine_data_803FFDF0[26];
extern const char *Sci2Card_BuildRetryReceiptLine_data_806CF0F0[2];
extern unsigned char lbl_806D1225;
extern char Sci2Card_BuildRetryReceiptLine_bss_806D1230[7];
extern int lbl_806D123C;
extern void *lbl_806D10A0;
extern const char lbl_806D3580_p1[3], lbl_806D35BC[2], lbl_806D35C0[4];
extern const char lbl_806D35C4[3], lbl_806D35C8[7], lbl_806D35D0[4];
extern const char lbl_806D35D4[3], lbl_806D35D8[4], lbl_806D35DC[5];
extern const char lbl_806D35E4[4], lbl_806D35E8[5];

extern const float lbl_806D35F0;
extern void *Sci2Card_Singleton_Get(void);
extern unsigned char Sci2Card_SendCmdLedSet_p1(void *, unsigned char, unsigned char);
extern unsigned char Sci2Card_SendCmdRegister_p1(void *, char *, unsigned char, unsigned char, unsigned char);
extern void *memset(void *, int, unsigned long);
extern int sprintf(char *, const char *, ...);
extern char *strcat(char *, const char *);
extern int isJapanese(void);
extern char *Sci2Card_GetReceiptStringEntry(int);
extern int GetCoinMilage(ScoreReceiptPlayer *);
extern char *get_title_name_global(void *);
extern char *Sci2Card_BuildItemGetReceiptLine(void);
extern void Sci2Card_PopulateRankRowByMode(int *, unsigned char *, unsigned char *);
extern void fn_8018CC64(void);
extern char *fn_8018B2E4(void);
extern char *fn_8018B300(void);
extern void fn_8018B31C(ScoreReceiptPlayer *, int, int, int, int, int, int, int, int, int, int, int, float);
static inline void *Receipt_TitleTracker(void)
{
void *tracker = lbl_806D10A0;
if (tracker == 0) return 0;
return tracker;
}
static inline const char *Receipt_RankText(unsigned char flag, unsigned char mode, int rank)
{
int offset = 8;
if (mode == 0) offset = 0;
if (flag == 0) return lbl_806D35E8;
return Sci2Card_GetReceiptStringEntry(offset + rank);
}
static inline const char *Receipt_WinDigits(void)
{
char number[4];
char *numberCursor;
int i;
int wins = g_playerData_p1.wins;
memset(Sci2Card_BuildRetryReceiptLine_bss_806D1230, 0, 7);
sprintf(number, lbl_806D35D0, wins > 999 ? 999 : wins);
numberCursor = number;
for (i = 0; i < 3; i++, numberCursor++) {
if (*numberCursor != ' ') strcat(Sci2Card_BuildRetryReceiptLine_bss_806D1230, Sci2Card_BuildRetryReceiptLine_data_803FFDF0[*numberCursor - '0']);
else strcat(Sci2Card_BuildRetryReceiptLine_bss_806D1230, lbl_806D35D4);
}
return Sci2Card_BuildRetryReceiptLine_bss_806D1230;
}
int Sci2Card_BuildScoreReceiptLine(int line)
{
char output[0x1400];
char row[0x200];
char scratch[0x200];
int key7;
int key8;
unsigned char final = 0;
unsigned char highlight = 0;
void *card = Sci2Card_Singleton_Get();
if (line < 0) {
if (lbl_806D1225 == 0) Sci2Card_SendCmdLedSet_p1(card, 12, 1);
return line + 1;
}
memset(output, 0, sizeof(output));
switch (line) {
case 0:
memset(row, 0, sizeof(row));
sprintf(output, Sci2Card_BuildScoreReceiptLine_rodata_80317DB0[line].format, &g_playerData_p1);
if (lbl_806D123C == line) highlight = 1;
strcat(output, lbl_806D35BC);
line++;
break;
case 1:
memset(row, 0, sizeof(row));
sprintf(scratch, lbl_806D35C0);
{
const char *text;
if (isJapanese() == 0) text = Sci2Card_GetReceiptStringEntry(22);
else text = Sci2Card_GetReceiptStringEntry(23);
sprintf(row, Sci2Card_BuildScoreReceiptLine_rodata_80317DB0[line].format, text, scratch);
}
if (lbl_806D123C == line) highlight = 1;
strcat(output, row);
strcat(output, lbl_806D35C4);
line++;
break;
case 2:
memset(row, 0, sizeof(row));
if (lbl_806D123C == line) highlight = 1;
{
const char *title;
if (g_playerData_p1.hasTitle == 0) title = lbl_806D35E4;
else title = Sci2Card_BuildRetryReceiptLine_data_806CF0F0[isJapanese()];
sprintf(row, Sci2Card_BuildScoreReceiptLine_rodata_80317DB0[line].format, title);
}
strcat(output, row);
strcat(output, lbl_806D35BC);
line++;
case 3:
memset(row, 0, sizeof(row));
if (lbl_806D123C == line) highlight = 1;
sprintf(row, Sci2Card_BuildScoreReceiptLine_rodata_80317DB0[line].format, GetCoinMilage(&g_playerData_p1));
strcat(output, row);
strcat(output, lbl_806D35BC);
line++;
case 4:
if (g_playerData_p1.wins != 0) {
const char *label;
const char *digits;
const char *suffix;
memset(row, 0, sizeof(row));
label = isJapanese() == 0 ? (*(const char (*)[])&Sci2Card_BuildScoreReceiptLine_rodata_80318108) : lbl_806D35C8;
digits = Receipt_WinDigits();
suffix = isJapanese() == 0 ? lbl_806D35D8 : lbl_806D35DC;
sprintf(row, Sci2Card_BuildScoreReceiptLine_rodata_80317DB0[line].format, label, digits, suffix);
if (lbl_806D123C == line) highlight = 1;
strcat(output, row);
strcat(output, lbl_806D35BC);
} else strcat(output, lbl_806D35BC);
line++;
break;
case 5:
memset(row, 0, sizeof(row));
if (lbl_806D123C == line) highlight = 1;
{
void *title = Receipt_TitleTracker();
const char *text;
if (title == 0) text = lbl_806D35E4;
else text = get_title_name_global(title);
sprintf(row, Sci2Card_BuildScoreReceiptLine_rodata_80317DB0[line].format, text);
}
strcat(output, row);
strcat(output, lbl_806D35BC);
line++;
case 6:
memset(row, 0, sizeof(row));
if (lbl_806D123C == line) highlight = 1;
sprintf(row, Sci2Card_BuildScoreReceiptLine_rodata_80317DB0[line].format, Sci2Card_BuildItemGetReceiptLine());
strcat(output, row);
strcat(output, lbl_806D35C4);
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
sprintf(row, Sci2Card_BuildScoreReceiptLine_rodata_80317DB0[line].format, Sci2Card_GetReceiptStringEntry(key7 * 2 + 16), a, b, c, d);
}
if (lbl_806D123C == line) highlight = 1;
strcat(output, row);
strcat(output, lbl_806D35BC);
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
sprintf(row, Sci2Card_BuildScoreReceiptLine_rodata_80317DB0[line].format, Sci2Card_GetReceiptStringEntry(key8 * 2 + 17), a, b, c, d);
}
if (lbl_806D123C == line) highlight = 1;
strcat(output, row);
strcat(output, lbl_806D35BC);
line++;
break;
case 9:
final = 1;
if (lbl_806D1225 == 0) {
ScoreReceiptPlayer *player;
char *record;
memset(row, 0, sizeof(row));
if (lbl_806D123C == line) highlight = 1;
player = &g_playerData_p1;
fn_8018CC64();
record = fn_8018B2E4();
if (record == 0) {
fn_8018B31C(player, player->character, player->kart, player->ccClass,
player->cup, player->longRound, player->reverse, GetCoinMilage(player),
player->b19B, player->b19C, player->b1B1, 0, player->raceTime / lbl_806D35F0);
record = fn_8018B300();
}
if (record != 0) {
sprintf(row, lbl_806D3580_p1, record);
strcat(output, row);
}
line++;
} else line++;
break;
default:
return line;
}
Sci2Card_SendCmdRegister_p1(card, output, (unsigned char)(Sci2Card_BuildScoreReceiptLine_rodata_80317DB0[line - 1].line + 1), final, highlight);
return line;
}
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/Sci2Card_WriteTrackData.c (0x80095c5c) ==== */
#pragma exceptions on
#pragma use_lmw_stmw off
extern void *Sci2Card_Singleton_Get(void);
extern unsigned char Sci2Card_IsIdleOrExhausted(void *card);
extern unsigned char Sci2Card_IsStatusOkNonTerm(void *card);
extern unsigned char Sci2Card_IsStatus3Five(void *card);
extern unsigned char Sci2Card_IsRetryExhausted(void *card);
extern unsigned char Sci2Card_IsStatus2Two(void *card);
extern unsigned char Sci2Card_IsStatus2One(void *card);
extern unsigned char Sci2Card_IsStatus2Three(void *card);
extern unsigned char Sci2Card_IsStatus2Five(void *card);
extern unsigned char Sci2Card_IsStatus2A(void *card);
extern void Sci2Card_GetResponseStatus(void *card, unsigned char *a, unsigned char *b, unsigned char *c);
extern unsigned char ServiceLatch_CheckTriggered(void);
extern unsigned char Sci2Card_IsStatus3Zero(void *card);
extern int Sci2Card_BuildScoreReceiptLine(int line);
extern int Sci2Card_BuildRetryReceiptLine(int line);
unsigned char Sci2Card_PrintReceipt_PollState(void);
unsigned char Sci2Card_PrintReceipt_StartFlow(int mode, unsigned char header, unsigned char retry);
extern int lbl_806D1210;
extern int lbl_806CF0DC;
extern int lbl_806CF0E0;
extern int lbl_806CF0E4;
extern int lbl_806CF0E8;
extern int g_cardReceiptMode;
extern int lbl_806D1214;
extern int g_cardReceiptLine;
extern unsigned char g_cardCmdResult;
extern unsigned char lbl_806D1228;
extern unsigned char lbl_806D1229;
extern unsigned char lbl_806D122A;
extern unsigned char lbl_806D122B;
extern int lbl_806D123C;
extern signed char g_playerData[];
static inline void Sci2Card_SetFailCode_p2(void)
{
void *card = Sci2Card_Singleton_Get();
unsigned char status1;
unsigned char status2;
unsigned char status3;
lbl_806D1210 = 0;
if (Sci2Card_IsStatus3Five(card) == 1) {
lbl_806D1210 = 2;
}
if (Sci2Card_IsRetryExhausted(card) == 1) {
lbl_806D1210 = 101;
}
if (Sci2Card_IsStatus2Two(card) == 1) {
lbl_806D1210 = 102;
}
if (Sci2Card_IsStatus2One(card) == 1) {
lbl_806D1210 = 103;
}
if (Sci2Card_IsStatus2Three(card) == 1) {
lbl_806D1210 = 104;
}
if (Sci2Card_IsStatus2Five(card) == 1) {
lbl_806D1210 = 105;
}
if (Sci2Card_IsStatus2A(card) == 1) {
lbl_806D1210 = 106;
}
if (lbl_806D1210 == 0) {
Sci2Card_GetResponseStatus(card, &status1, &status2, &status3);
if (status3 == 50) {
lbl_806D1210 = 100;
} else {
lbl_806D1210 = 1;
}
}
}
static inline unsigned char Receipt_IsDone_p2(int line)
{
unsigned char done = 0;
if (line >= 9 && g_cardReceiptMode == 1) {
done = 1;
} else if (line >= 10) {
done = 1;
} else if (line >= 2 && g_cardReceiptMode == 0) {
done = 1;
}
return done;
}
static inline void Receipt_BuildLine_p2(int line)
{
int next;
if (lbl_806D122B == 0) {
next = Sci2Card_BuildScoreReceiptLine(line);
} else {
next = Sci2Card_BuildRetryReceiptLine(line);
}
g_cardReceiptLine = next;
}
static inline unsigned char Receipt_Advance_p2(void)
{
int line = g_cardReceiptLine;
if (Receipt_IsDone_p2(line) == 1) {
lbl_806D122A = 0;
lbl_806D1210 = 1;
lbl_806D122B = 0;
return 1;
}
Receipt_BuildLine_p2(line);
return 0;
}


extern void *card_pack(void *source, void *destination, int mode);
extern unsigned char card_send_track_data(void *card, void *data, int size, int flags);
extern unsigned char card_eject(void *card);
extern unsigned char card_eject_state_machine(void);
extern int lbl_806CF0D0;
extern int g_cardRwSubState;
extern int lbl_806D1220;
extern unsigned char lbl_806D1227;
extern unsigned char lbl_806CF0D4;
extern unsigned char Sci2Card_BuildRetryReceiptLine_bss_805AC55C[];
unsigned char Sci2Card_WriteTrackData_PollState(void)
{
void *card;
if (!ServiceLatch_CheckTriggered()) {
lbl_806D1210 = 1;
return 1;
}
if (lbl_806D1210 != 0) {
return 1;
}
card = Sci2Card_Singleton_Get();
if (g_cardCmdResult == 0) {
g_cardCmdResult = card_send_track_data(card, Sci2Card_BuildRetryReceiptLine_bss_805AC55C, 0x45, 0);
return 0;
}
if (Sci2Card_IsIdleOrExhausted(card) == 1) {
if (!Sci2Card_IsStatusOkNonTerm(card)) {
Sci2Card_SetFailCode_p2();
return 1;
}
lbl_806D122A = 0;
lbl_806D1210 = 1;
lbl_806D122B = 0;
return 1;
}
return 0;
}
unsigned char Sci2Card_WriteTrackData_StartFlow(void)
{
lbl_806D1210 = 0;
lbl_806D122A = 1;
g_cardCmdResult = 0;
lbl_806CF0E4 = 5;
if (!ServiceLatch_CheckTriggered()) {
lbl_806D1210 = 1;
return 1;
}
card_pack(g_playerData, Sci2Card_BuildRetryReceiptLine_bss_805AC55C, 1);
g_cardCmdResult = card_send_track_data(Sci2Card_Singleton_Get(), Sci2Card_BuildRetryReceiptLine_bss_805AC55C, 0x45, 0);
return 1;
}
static inline unsigned char Eject_IsPending(void)
{
return lbl_806D1227 != 0;
}
unsigned char Sci2Card_EjectAndFinalize_Step(void)
{
if (!ServiceLatch_CheckTriggered()) {
lbl_806D1210 = 1;
return 1;
}
if (lbl_806D1210 != 0) {
return 1;
}
switch (lbl_806D1220) {
case 0:
case 1:
case 2:
case 3:
return 0;
case 4:
lbl_806CF0D0 = 2;
lbl_806D1210 = 0;
lbl_806D122A = 1;
g_cardCmdResult = 0;
lbl_806CF0E4 = 5;
if (!ServiceLatch_CheckTriggered()) {
lbl_806D1210 = 1;
} else {
lbl_806D1227 = 0;
g_cardCmdResult = card_eject(Sci2Card_Singleton_Get());
lbl_806CF0D4 = 0;
}
g_cardRwSubState = 1;
lbl_806D1220++;
case 5:
if (Eject_IsPending() == 1) {
lbl_806CF0D0 = 3;
}
if (card_eject_state_machine() == 1) {
if (lbl_806D1210 != 0 && lbl_806D1210 != 1) {
lbl_806D1220--;
return 0;
}
lbl_806CF0E8 = 3;
lbl_806CF0D0 = 5;
g_cardRwSubState = 2;
return 1;
}
break;
default:
return 1;
}
return 0;
}
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== card write and print state machines (0x80096034..0x8009755C) ==== */
C_REGION_END
#pragma push
#pragma cplusplus on
#pragma exceptions on
#pragma use_lmw_stmw on
#pragma inline_max_size(10000)
extern "C" {
#pragma pack(push, 1)
/* PlayerData::cupRank occupies six words at 0x1BA. */
struct CardPackedWords {
    unsigned int word1BA, word1BE, word1C2, word1C6, word1CA, word1CE;
};
#pragma pack(pop)

/* fakematch (hand): the snapshot assignment uses the player statistics in
 * three ranges. The const pointer (`T *const`) for the first 0x40 bytes lets MWCC
 * schedule the inventory updates with the copy without spilling offset 0x68.
 * The natural operation is copying the player snapshot. */
struct CardStatsPrefix {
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
};
struct CardStatsProgress {
    unsigned int word040, word044, word048, word04C, word050;
    unsigned int word054, word058, word05C, word060, word064;
};
struct CardStatsRecords {
    unsigned int word068, word06C, word070, word074, word078;
    unsigned int word07C, word080, word084, word088, word08C;
    unsigned int word090, word094, word098, word09C, word0A0;
    unsigned int word0A4;
};
struct CardPlayerStats {
    CardStatsPrefix prefix;
    CardStatsProgress progress;
    CardStatsRecords records;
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

    CardPlayerSnapshot &operator=(const CardPlayerSnapshot &other) {
        stats.prefix = other.stats.prefix;
        stats.progress = other.stats.progress;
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
extern struct CardPlayerSnapshot g_playerData_p14;
extern struct CardBackupSnapshot lbl_80598A60;
extern void card_backup(void);

extern unsigned char lbl_806D1225;
extern int Backup_PublishShadowCopy_Inline(void);

static inline unsigned char CardSM_ReceiptStart(int mode, bool header, unsigned char retry)
{
    lbl_806D122B = retry;
    if (!ServiceLatch_CheckTriggered()) {
        lbl_806D122A = 1;
        g_cardCmdResult = 0;
        lbl_806CF0E4 = 5;
        lbl_806D1210 = 1;
        return 1;
    }
    g_cardReceiptMode = mode;
    lbl_806D1210 = 0;
    lbl_806D122A = 1;
    g_cardCmdResult = 0;
    lbl_806CF0E4 = 5;
    g_cardReceiptLine = 0;
    lbl_806D123C = 0;
    Sci2Card_Singleton_Get();
    if (g_cardReceiptMode == 0 || g_cardReceiptMode == 3) {
        if (header == 1) {
            Receipt_BuildLine_p2(-3);
        } else {
            Receipt_BuildLine_p2(0);
        }
    } else {
        g_cardReceiptLine = g_cardReceiptMode == 2 ? 9 : 2;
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
    void *card;

    if (!ServiceLatch_CheckTriggered()) {
        lbl_806D1210 = 1;
        return 1;
    }
    if (lbl_806D1210 != 0) {
        return 1;
    }
    card = Sci2Card_Singleton_Get();
    CardSM_GetPrintStatus();
    if (Sci2Card_IsIdleOrExhausted(card) == 1) {
        if (!Sci2Card_IsStatusOkNonTerm(card)) {
            Sci2Card_SetFailCode_p2();
            return 1;
        }
        if (Sci2Card_IsStatus3Zero(card) == 1) {
            if (Receipt_Advance_p2() == 1) {
                lbl_806D122A = 0;
                lbl_806D1210 = 1;
                lbl_806D122B = 0;
                return 1;
            }
        }
    }
    return 0;
}

static inline void CardSM_WriteStart(void)
{
    lbl_806D1210 = 0;
    lbl_806D122A = 1;
    g_cardCmdResult = 0;
    lbl_806CF0E4 = 5;
    if (!ServiceLatch_CheckTriggered()) {
        lbl_806D1210 = 1;
        return;
    }
    card_pack(g_playerData, Sci2Card_BuildRetryReceiptLine_bss_805AC55C, 1);
    g_cardCmdResult = card_send_track_data(Sci2Card_Singleton_Get(), Sci2Card_BuildRetryReceiptLine_bss_805AC55C, 0x45, 0);
}

static inline unsigned char CardSM_WritePoll(void)
{
    void *card;

    if (!ServiceLatch_CheckTriggered()) {
        lbl_806D1210 = 1;
        return 1;
    }
    if (lbl_806D1210 != 0) {
        return 1;
    }
    card = Sci2Card_Singleton_Get();
    if (g_cardCmdResult == 0) {
        g_cardCmdResult = card_send_track_data(card, Sci2Card_BuildRetryReceiptLine_bss_805AC55C, 0x45, 0);
        return 0;
    }
    if (Sci2Card_IsIdleOrExhausted(card) == 1) {
        if (!Sci2Card_IsStatusOkNonTerm(card)) {
            Sci2Card_SetFailCode_p2();
            return 1;
        }
        lbl_806D122A = 0;
        lbl_806D1210 = 1;
        lbl_806D122B = 0;
        return 1;
    }
    return 0;
}

static inline void CardSM_SaveWrittenPlayer(CardBackupSnapshot *backup, CardPlayerSnapshot *player)
{
    player->inventory.byte1A0 = 0;
    player->inventory.byte199 = 0;
    player->inventory.byte198 = 50;
    backup->captured = 1;
    CardPlayerSnapshot *dest = &backup->player;
    const CardStatsPrefix *const statsPrefix = &player->stats.prefix;

    dest->stats.prefix = *statsPrefix;
    dest->stats.progress = player->stats.progress;
    dest->stats.records = player->stats.records;
    dest->unlockFlags = player->unlockFlags;
    dest->bytes121 = player->bytes121;
    dest->inventory = player->inventory;
    card_backup();
}

static inline void CardSM_CountReceipt(CardBackupSnapshot *backup)
{
    ++backup->receiptCount;
    if (backup->receiptCount > 200) {
        backup->receiptCount = 200;
    }
    Backup_PublishShadowCopy_Inline();
}

unsigned char card_rw_state_machine_short(void)
{
    if (!ServiceLatch_CheckTriggered()) {
        lbl_806D1210 = 1;
        return 1;
    }
    if (lbl_806D1210 != 0) {
        return 1;
    }
    switch (lbl_806D1220) {
    case 0:
        CardSM_WriteStart();
        lbl_806CF0D0 = 0;
        lbl_806D1220++;
        /* fall through */
    case 1:
        if (CardSM_WritePoll() != 1) {
            break;
        }
        if (lbl_806D1210 != 1) {
            return 1;
        }
        lbl_806CF0D0 = 1;
        lbl_806D1220++;
        /* fall through */
    case 2:
        CardSM_ReceiptStart(lbl_806CF0E8, lbl_806CF0D4 != 1, 0);
        lbl_806D1220++;
        /* fall through */
    case 3:
        if (CardSM_ReceiptPoll() != 1) {
            break;
        }
        if (lbl_806D1210 != 1) {
            return 1;
        }
        {
            CardBackupSnapshot *backup = &lbl_80598A60;
            CardSM_CountReceipt(backup);
            if (lbl_806D1225 == 1) {
                CardSM_SaveWrittenPlayer(backup, &g_playerData_p14);
            }
        }

        lbl_806CF0E8 = 3;
        lbl_806CF0D0 = 5;
        lbl_806D1220++;
        return 1;
    default:
        return 1;
    }
    return 0;
}

unsigned char card_rw_state_machine(void)
{
    if (!ServiceLatch_CheckTriggered()) {
        lbl_806D1210 = 1;
        return 1;
    }
    if (lbl_806D1210 != 0) {
        return 1;
    }
    switch (lbl_806D1220) {

    case 0:
        CardSM_WriteStart();
        lbl_806CF0D0 = 0;
        lbl_806D1220++;
        /* fall through */
    case 1:
        if (CardSM_WritePoll() != 1) {
            break;
        }
        if (lbl_806D1210 != 1) {
            return 1;
        }
        lbl_806CF0D0 = 1;
        lbl_806D1220++;
        /* fall through */
    case 2:
        CardSM_ReceiptStart(lbl_806CF0E8, lbl_806CF0D4 != 1, 0);
        lbl_806D1220++;
        /* fall through */
    case 3:
        if (CardSM_ReceiptPoll() != 1) {
            break;
        }
        if (lbl_806D1210 != 1) {
            return 1;
        }
        {
            CardBackupSnapshot *backup = &lbl_80598A60;
            CardSM_CountReceipt(backup);
            if (lbl_806D1225 == 1) {
                CardSM_SaveWrittenPlayer(backup, &g_playerData_p14);
            }
        }

            lbl_806CF0D0 = 2;
        lbl_806D1220++;
        /* fall through */
    case 4:
        lbl_806D1210 = 0;
        lbl_806D122A = 1;
        g_cardCmdResult = 0;
        lbl_806CF0E4 = 5;
        if (!ServiceLatch_CheckTriggered()) {
            lbl_806D1210 = 1;
        } else {
            lbl_806D1227 = 0;
            g_cardCmdResult = card_eject(Sci2Card_Singleton_Get());
            lbl_806CF0D4 = 0;
        }
        g_cardRwSubState = 1;
        lbl_806D1220++;
        /* fall through */
    case 5:
        if (Eject_IsPending() == 1) {
            lbl_806CF0D0 = 3;
        }
        if (card_eject_state_machine() == 1) {
            if (lbl_806D1210 != 0 && lbl_806D1210 != 1) {
                lbl_806D1220--;
                return 0;
            }
            lbl_806CF0E8 = 3;
            lbl_806CF0D0 = 5;
            g_cardRwSubState = 2;
            return 1;
        }
        break;
    default:
        return 1;
    }
    return 0;
}
}
#pragma pop
C_REGION_BEGIN

/* ==== game/CardReadCommand.c (0x8009755c) ==== */
#pragma exceptions on
#pragma use_lmw_stmw off
extern unsigned int OSGetTick(void);
extern unsigned char ServiceLatch_CheckTriggered(void);
extern unsigned char card_rw_state_machine(void);
extern unsigned char card_read_state_machine(void);
extern void *Sci2Card_Singleton_Get(void);
extern unsigned char Sci2Card_SendCmdOptions(void *card, unsigned char read,
unsigned char option);
extern int g_cardRwSubState;
extern int lbl_806CF0DC;
extern int lbl_806CF0E4;
extern int lbl_806D1210;
extern int lbl_806D1214;
extern unsigned char g_cardCmdResult;
extern int lbl_806D1220;
extern unsigned char lbl_806D1227;
extern unsigned char lbl_806D1228;
extern unsigned char lbl_806D122A;
extern unsigned int g_cardSaveStartTick;
unsigned char card_rw_kick_state_machine(void)
{
if (lbl_806D1228 == 1) {
return 0;
}
g_cardSaveStartTick = OSGetTick();
lbl_806D1210 = 0;
lbl_806D122A = 1;
g_cardCmdResult = 0;
lbl_806CF0E4 = 5;
if (!ServiceLatch_CheckTriggered()) {
lbl_806D1210 = 1;
return 1;
}
lbl_806D1227 = 0;
lbl_806D1220 = 0;
g_cardRwSubState = 0;
card_rw_state_machine();
return 1;
}
unsigned char card_read_tick(void)
{
if (!ServiceLatch_CheckTriggered()) {
return 1;
}
if (card_read_state_machine() == 1) {
if (lbl_806D1210 == 1 && lbl_806D1214 != 5) {
lbl_806CF0DC = 0;
}
return 1;
}
return 0;
}
unsigned char card_send_read_cmd_init(void)
{
lbl_806D1210 = 0;
lbl_806D122A = 1;
g_cardCmdResult = 0;
lbl_806CF0E4 = 5;
if (!ServiceLatch_CheckTriggered()) {
lbl_806D1210 = 1;
} else {
void *card = Sci2Card_Singleton_Get();
g_cardCmdResult = Sci2Card_SendCmdOptions(card, 1, 0);
}
lbl_806CF0DC = -1;
return 1;
}
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/card_read_state_machine.c (0x800976c0) ==== */
#pragma exceptions off
#pragma use_lmw_stmw off
extern void PlayerData_ResetForFlow_p6();
extern void Sci2Card_GetResponsePayload_p6();
extern void Sci2Card_GetResponseStatus_p6();
extern void Sci2Card_IsIdleOrExhausted_p6();
extern void Sci2Card_IsRetryExhausted_p6();
extern void Sci2Card_IsStatus2A_p6();
extern void Sci2Card_IsStatus2Five_p6();
extern void Sci2Card_IsStatus2One_p6();
extern void Sci2Card_IsStatus2Three_p6();
extern void Sci2Card_IsStatus2Two_p6();
extern void Sci2Card_IsStatus3Five_p6();
extern void Sci2Card_IsStatusOkNonTerm_p6();
extern void Sci2Card_SendCmdOptions_p6();
extern void Sci2Card_Singleton_Get_p6();
extern void ServiceLatch_CheckTriggered_p6();
extern void __copy();
extern void card_backup_p6();
extern void fn_801D4FF4_p6();
extern void memset_p6();
extern unsigned int lbl_806D1210_p6;
extern unsigned int lbl_806D1214_p6;
extern unsigned int lbl_806D121C_p6;
extern unsigned int lbl_806D1224_p6;
extern unsigned int lbl_806D122A_p6;
extern unsigned int lbl_806D122B_p6;
extern unsigned int g_playerData_p6[];
extern unsigned int lbl_80598A60_p6[];
extern unsigned int lbl_805AC55C_p6[];
extern unsigned int lbl_805D275C_p6[];
#pragma push
#pragma cplusplus on
#pragma exceptions on
#pragma use_lmw_stmw on
#pragma inline_max_size(10000)
extern "C" {
extern unsigned char lbl_806D1224;
extern struct CardPlayerSnapshot SetCourseParams_bss_805D275C;
extern void Sci2Card_GetResponsePayload(void *card, void *payload);
extern unsigned char fn_801D4FF4(void *player, const void *raw, unsigned char publish);
extern void PlayerData_ResetForFlow(void);
extern int lbl_806D1214;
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
#pragma pack(push, 4)
struct CardReadT3 { unsigned int a, b, c; };
struct CardReadHead { CardReadT3 t; };
struct CardReadRest {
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
};
struct CardReadH8 { unsigned int v[8]; };
struct CardReadRec {
    unsigned int rec[16];
};
struct CardReadArr {
    unsigned char unlockFlags[0x79];
};
struct CardReadArr2 {
    unsigned char bytes121[0x69];
};
struct CardReadInv {
    CardReadT3 t18C;
    signed char byte198; unsigned char byte199, byte19A, byte19B, byte19C;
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
struct CardReadPlayer : CardReadHead, CardReadRest, CardReadRec, CardReadArr, CardReadArr2, CardReadInv {};
#pragma pack(pop)
typedef char CheckCardReadPlayer[sizeof(CardReadPlayer) == 0x1DC ? 1 : -1];

struct CardReadBackup {
    unsigned char prefix000[0x64];
    unsigned char captured;
    unsigned char prefix065[0x90 - 0x65];
    CardReadPlayer player;
    int receiptCount;
};
extern CardReadPlayer g_playerData_p23;
extern CardReadPlayer SetCourseParams_bss_805D275C_p23;
extern CardReadBackup lbl_80598A60_p23;
static inline void CardSM_Snapshot(void)
{
    lbl_80598A60_p23.captured = 1;
    *(CardReadPlayer *)&lbl_80598A60_p23.player = g_playerData_p23;
    card_backup();
}

unsigned char card_read_state_machine(void)
{
    void *card;

    if (!ServiceLatch_CheckTriggered()) {
        lbl_806D1210 = 1;
        return 1;
    }
    if (lbl_806D1210 != 0) {
        return 1;
    }
    card = Sci2Card_Singleton_Get();
    if (g_cardCmdResult == 0) {
        g_cardCmdResult = Sci2Card_SendCmdOptions(card, 1, 0);
        return 0;
    }
    if (Sci2Card_IsIdleOrExhausted(card) == 1) {
        if (!Sci2Card_IsStatusOkNonTerm(card)) {
            Sci2Card_SetFailCode_p2();
            return 1;
        }
        if (Sci2Card_IsStatusOkNonTerm(card) == 1) {
            lbl_806D1224 = 1;
            memset(Sci2Card_BuildRetryReceiptLine_bss_805AC55C, 0, 0x45);
            Sci2Card_GetResponsePayload(card, Sci2Card_BuildRetryReceiptLine_bss_805AC55C);
            if (fn_801D4FF4(&g_playerData_p23, Sci2Card_BuildRetryReceiptLine_bss_805AC55C, 1) == 1) {
                /* fakematch (hand): the copy is written base by base, and the 16
                 * record words go through `rs` in two halves. `rs` has two uses, so
                 * its address is made in a statement of its own; those three raw
                 * instructions push the block past 100 and the code generator starts
                 * a new block exactly at the record words, as in the target
                 * (docs/regalloc_patterns.md 128).
                 * natural: SetCourseParams_bss_805D275C = g_playerData; */
                (CardReadHead &)SetCourseParams_bss_805D275C_p23 = g_playerData_p23;
                (CardReadRest &)SetCourseParams_bss_805D275C_p23 = g_playerData_p23;
                { const unsigned int *rs = g_playerData_p23.rec; *(CardReadH8 *)&SetCourseParams_bss_805D275C_p23.rec[0] = *(const CardReadH8 *)rs; *(CardReadH8 *)&SetCourseParams_bss_805D275C_p23.rec[8] = *(const CardReadH8 *)(rs + 8); }
                (CardReadArr &)SetCourseParams_bss_805D275C_p23 = g_playerData_p23;
                (CardReadArr2 &)SetCourseParams_bss_805D275C_p23 = g_playerData_p23;
                (CardReadInv &)SetCourseParams_bss_805D275C_p23 = g_playerData_p23;
                if (g_playerData_p23.byte198 > 0 && g_playerData_p23.byte199 == 0) {
                    lbl_806D1214 = 2;
                    lbl_806D122A = 0;
                    lbl_806D1210 = 1;
                    lbl_806D122B = 0;
                    CardSM_Snapshot();
                } else {
                    lbl_806D122A = 0;
                    lbl_806D1210 = 3;
                    lbl_806D122B = 0;
                    if (g_playerData_p23.byte199 == 1) {
                        g_playerData_p23.byte198 = 0;
                        lbl_806D1214 = 6;
                    } else {
                        lbl_806D1214 = 5;
                        CardSM_Snapshot();
                    }
                }
            } else {
                PlayerData_ResetForFlow();
                lbl_806D122A = 0;
                lbl_806D1210 = 4;
                lbl_806D122B = 0;
            }
            return 1;
        }
        Sci2Card_SendCmdOptions(card, 1, 0);
    }
    return 0;
}
}
#pragma pop
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/CardReadCommandUnused.c (0x80098320) ==== */
#pragma exceptions on
#pragma use_lmw_stmw off
extern unsigned char ServiceLatch_CheckTriggered(void);
extern void *Sci2Card_Singleton_Get(void);
extern unsigned char Sci2Card_SendCmdOptions(void *card, unsigned char read,
unsigned char option);
extern int lbl_806CF0E4;
extern int lbl_806D1210;
extern unsigned char g_cardCmdResult;
extern unsigned char lbl_806D122A;
unsigned char card_send_read_cmd_init_dup_unused(void)
{
lbl_806D1210 = 0;
lbl_806D122A = 1;
g_cardCmdResult = 0;
lbl_806CF0E4 = 5;
if (!ServiceLatch_CheckTriggered()) {
lbl_806D1210 = 1;
return 1;
}
g_cardCmdResult = Sci2Card_SendCmdOptions(Sci2Card_Singleton_Get(), 1, 0);
return 1;
}
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/card_is_ejected.c (0x8009838c) ==== */
#pragma exceptions off
#pragma use_lmw_stmw off
extern unsigned char lbl_806D1227;
unsigned int card_is_ejected(void) {
return lbl_806D1227 != 0;
}
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/CardPingCommand.c (0x800983a0) ==== */
#pragma exceptions on
#pragma use_lmw_stmw off
extern unsigned char ServiceLatch_CheckTriggered(void);
extern void *Sci2Card_Singleton_Get(void);
extern unsigned char Sci2Card_SendCmdPing(void *card);
extern unsigned char Sci2Card_IsIdleOrExhausted(void *card);
extern unsigned char Sci2Card_IsStatusOkNonTerm(void *card);
extern unsigned char Sci2Card_IsStatus3Five(void *card);
extern unsigned char Sci2Card_IsRetryExhausted(void *card);
extern unsigned char Sci2Card_IsStatus2Two(void *card);
extern unsigned char Sci2Card_IsStatus2One(void *card);
extern unsigned char Sci2Card_IsStatus2Three(void *card);
extern unsigned char Sci2Card_IsStatus2Five(void *card);
extern unsigned char Sci2Card_IsStatus2A(void *card);
extern unsigned char Sci2Card_GetResponseStatus_p9(void *card,
unsigned char *status1,
unsigned char *status2,
unsigned char *status3);
extern int lbl_806CF0E4;
extern int lbl_806D1210;
extern unsigned char g_cardCmdResult;
extern int lbl_806D1220;
extern unsigned char lbl_806D1224;
extern unsigned char lbl_806D122A;
extern unsigned char lbl_806D122B;
extern unsigned char Sci2Card_BuildRetryReceiptLine_bss_806D1237;
static inline unsigned char CardPing_Begin(void)
{
lbl_806D1210 = 0;
lbl_806D122A = 1;
g_cardCmdResult = 0;
lbl_806CF0E4 = 5;
if (!ServiceLatch_CheckTriggered()) {
lbl_806D1210 = 1;
return 1;
}
if (lbl_806D1224 == 1) {
return 1;
}
lbl_806D1220 = 0;
g_cardCmdResult = Sci2Card_SendCmdPing(Sci2Card_Singleton_Get());
return 1;
}
unsigned char card_ping_state_machine(void)
{
void *card;
unsigned char completedStatus3;
unsigned char completedStatus2;
unsigned char completedStatus1;
unsigned char activeStatus3;
unsigned char activeStatus2;
unsigned char activeStatus1;
if (!ServiceLatch_CheckTriggered() || lbl_806D1224 == 1) {
lbl_806D1210 = 1;
lbl_806D1224 = 0;
return 1;
}
if (lbl_806D1210 != 0) {
return 1;
}
card = Sci2Card_Singleton_Get();
if (g_cardCmdResult == 0) {
g_cardCmdResult = CardPing_Begin();
}
if (Sci2Card_IsIdleOrExhausted(card) == 1) {
if (!Sci2Card_IsStatusOkNonTerm(card)) {
card = Sci2Card_Singleton_Get();
lbl_806D1210 = 0;
if (Sci2Card_IsStatus3Five(card) == 1) {
lbl_806D1210 = 2;
}
if (Sci2Card_IsRetryExhausted(card) == 1) {
lbl_806D1210 = 101;
}
if (Sci2Card_IsStatus2Two(card) == 1) {
lbl_806D1210 = 102;
}
if (Sci2Card_IsStatus2One(card) == 1) {
lbl_806D1210 = 103;
}
if (Sci2Card_IsStatus2Three(card) == 1) {
lbl_806D1210 = 104;
}
if (Sci2Card_IsStatus2Five(card) == 1) {
lbl_806D1210 = 105;
}
if (Sci2Card_IsStatus2A(card) == 1) {
lbl_806D1210 = 106;
}
if (lbl_806D1210 == 0) {
Sci2Card_GetResponseStatus_p9(card, &completedStatus1,
&completedStatus2, &completedStatus3);
if (completedStatus3 == 0x32) {
lbl_806D1210 = 100;
} else {
lbl_806D1210 = 1;
}
}
if (lbl_806D1210 == 100) {
Sci2Card_BuildRetryReceiptLine_bss_806D1237 = 0;
}
return 1;
}
Sci2Card_BuildRetryReceiptLine_bss_806D1237 = 0;
lbl_806D122A = 0;
lbl_806D1210 = 1;
lbl_806D122B = 0;
return 1;
}
if (!Sci2Card_IsStatusOkNonTerm(card)) {
card = Sci2Card_Singleton_Get();
lbl_806D1210 = 0;
if (Sci2Card_IsStatus3Five(card) == 1) {
lbl_806D1210 = 2;
}
if (Sci2Card_IsRetryExhausted(card) == 1) {
lbl_806D1210 = 101;
}
if (Sci2Card_IsStatus2Two(card) == 1) {
lbl_806D1210 = 102;
}
if (Sci2Card_IsStatus2One(card) == 1) {
lbl_806D1210 = 103;
}
if (Sci2Card_IsStatus2Three(card) == 1) {
lbl_806D1210 = 104;
}
if (Sci2Card_IsStatus2Five(card) == 1) {
lbl_806D1210 = 105;
}
if (Sci2Card_IsStatus2A(card) == 1) {
lbl_806D1210 = 106;
}
if (lbl_806D1210 == 0) {
Sci2Card_GetResponseStatus_p9(card, &activeStatus1,
&activeStatus2, &activeStatus3);
if (activeStatus3 == 0x32) {
lbl_806D1210 = 100;
} else {
lbl_806D1210 = 1;
}
}
}
return 0;
}
unsigned char card_send_ping_cmd_init(void)
{
lbl_806D1210 = 0;
lbl_806D122A = 1;
g_cardCmdResult = 0;
lbl_806CF0E4 = 5;
if (!ServiceLatch_CheckTriggered()) {
lbl_806D1210 = 1;
return 1;
}
if (lbl_806D1224 == 1) {
return 1;
}
lbl_806D1220 = 0;
g_cardCmdResult = Sci2Card_SendCmdPing(Sci2Card_Singleton_Get());
return 1;
}
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/card_ping_clear_pending_flag.c (0x80098790) ==== */
#pragma exceptions off
#pragma use_lmw_stmw off
extern unsigned char lbl_806D1224;
extern unsigned char Sci2Card_BuildRetryReceiptLine_bss_806D1237;
void card_ping_clear_pending_flag(void) {
if (lbl_806D1224 == 0) {
Sci2Card_BuildRetryReceiptLine_bss_806D1237 = 0;
}
}
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/CardCleaningCommand.c (0x800987a8) ==== */
#pragma exceptions on
#pragma use_lmw_stmw off
extern unsigned char ServiceLatch_CheckTriggered(void);
extern void *Sci2Card_Singleton_Get(void);
extern unsigned char Sci2Card_SendCmdOptions(void *card, unsigned char read,
unsigned char option);
extern unsigned char Sci2Card_ForceFailState(void *card);
extern int lbl_806CF0E4;
extern int lbl_806D1210;
extern int lbl_806D1214;
extern unsigned char g_cardCmdResult;
extern unsigned char lbl_806D1224;
extern unsigned char lbl_806D122A;
extern unsigned char Sci2Card_BuildRetryReceiptLine_bss_806D1237;
extern unsigned char Sci2Card_BuildRetryReceiptLine_bss_806D1238;
extern unsigned char Sci2Card_IsIdleOrExhausted(void *card);
extern unsigned char Sci2Card_IsStatusOk02(void *card);
extern unsigned char Sci2Card_IsStatusOkNonTerm(void *card);
extern unsigned char Sci2Card_IsStatus1OneTwoThree(void *card);
extern unsigned char lbl_806CF0D4;
extern unsigned char lbl_806D122B;
static inline unsigned char CardCleaning_Begin(void)
{
void *card;
Sci2Card_BuildRetryReceiptLine_bss_806D1238 = 1;
if (!ServiceLatch_CheckTriggered()) {
lbl_806D122A = 1;
g_cardCmdResult = 0;
lbl_806CF0E4 = 5;
lbl_806D1224 = 0;
lbl_806D1214 = 0;
lbl_806D1210 = 1;
return 1;
}
card = Sci2Card_Singleton_Get();
if (Sci2Card_BuildRetryReceiptLine_bss_806D1237 == 0) {
lbl_806D1210 = 0;
lbl_806D122A = 1;
g_cardCmdResult = 0;
g_cardCmdResult = Sci2Card_SendCmdOptions(card, 0, 1);
} else {
lbl_806D1210 = 0;
lbl_806D122A = 1;
g_cardCmdResult = 0;
lbl_806CF0E4 = 5;
Sci2Card_ForceFailState(card);
}
return 1;
}
unsigned char card_cleaning_state_machine(void)
{
void *card;
if (!ServiceLatch_CheckTriggered()) {
lbl_806D1224 = 0;
lbl_806D1214 = 0;
lbl_806D1210 = 1;
Sci2Card_BuildRetryReceiptLine_bss_806D1238 = 0;
return 1;
}
if (lbl_806D1210 != 0) {
return 1;
}
card = Sci2Card_Singleton_Get();
if (g_cardCmdResult == 0) {
g_cardCmdResult = CardCleaning_Begin();
return 0;
}
if (Sci2Card_IsIdleOrExhausted(card) == 1) {
if (Sci2Card_IsStatusOk02(card) == 1) {
lbl_806D122A = 0;
lbl_806D1210 = 6;
lbl_806D122B = 0;
if (--lbl_806CF0E4 <= 0) {
lbl_806D1210 = 104;
}
Sci2Card_BuildRetryReceiptLine_bss_806D1237 = 0;
} else if (!Sci2Card_IsStatusOkNonTerm(card)) {
lbl_806D122A = 0;
lbl_806D1210 = 6;
lbl_806D122B = 0;
Sci2Card_BuildRetryReceiptLine_bss_806D1237 = 0;
if (--lbl_806CF0E4 <= 0) {
lbl_806D1210 = 104;
}
} else if (Sci2Card_IsStatus1OneTwoThree(card) == 1) {
lbl_806D1224 = 1;
Sci2Card_BuildRetryReceiptLine_bss_806D1237 = 0;
lbl_806CF0D4 = 0;
lbl_806D122A = 0;
lbl_806D1210 = 1;
lbl_806D122B = 0;
} else {
Sci2Card_BuildRetryReceiptLine_bss_806D1237 = 1;
lbl_806D122A = 0;
lbl_806D1210 = 6;
lbl_806D122B = 0;
}
Sci2Card_BuildRetryReceiptLine_bss_806D1238 = 0;
return 1;
}
return 0;
}
unsigned char card_send_cleaning_cmd_init(void)
{
void *card;
if (Sci2Card_BuildRetryReceiptLine_bss_806D1238 == 1) {
return 1;
}
Sci2Card_BuildRetryReceiptLine_bss_806D1238 = 1;
if (!ServiceLatch_CheckTriggered()) {
lbl_806D122A = 1;
g_cardCmdResult = 0;
lbl_806CF0E4 = 5;
lbl_806D1224 = 0;
lbl_806D1214 = 0;
lbl_806D1210 = 1;
return 1;
}
card = Sci2Card_Singleton_Get();
if (Sci2Card_BuildRetryReceiptLine_bss_806D1237 == 0) {
lbl_806D1210 = 0;
lbl_806D122A = 1;
g_cardCmdResult = 0;
g_cardCmdResult = Sci2Card_SendCmdOptions(card, 0, 1);
} else {
lbl_806D1210 = 0;
lbl_806D122A = 1;
g_cardCmdResult = 0;
lbl_806CF0E4 = 5;
Sci2Card_ForceFailState(card);
}
return 1;
}
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/CardEjectCommand.c (0x80098a90) ==== */
#pragma exceptions on
#pragma use_lmw_stmw off
extern unsigned char ServiceLatch_CheckTriggered(void);
extern void *Sci2Card_Singleton_Get(void);
extern unsigned int card_eject_p12(int *self);
extern unsigned int Sci2Card_SendCmdSpace(int *self);
extern unsigned char Sci2Card_IsIdleOrExhausted_p12(int *self);
extern unsigned char Sci2Card_IsStatusOkNonTerm_p12(int *self);
extern unsigned char Sci2Card_IsStatus1OneTwoThree_p12(int *self);
extern unsigned char Sci2Card_IsStatus1Zero(int *self);
extern unsigned char lbl_806CF0D4;
extern int lbl_806CF0E4;
extern int card_eject_state_machine_data_806CF0F8[2];
extern int lbl_806D1210;
extern int lbl_806D1214;
extern unsigned char g_cardCmdResult;
extern unsigned char lbl_806D1224;
extern unsigned char lbl_806D1227;
extern unsigned char lbl_806D122A;
extern unsigned char lbl_806D122B;
static inline unsigned char CardEject_Begin(void)
{
lbl_806D1210 = 0;
lbl_806D122A = 1;
g_cardCmdResult = 0;
lbl_806CF0E4 = 5;
if (!ServiceLatch_CheckTriggered()) {
lbl_806D1210 = 1;
return 1;
}
lbl_806D1227 = 0;
g_cardCmdResult = card_eject_p12((int *)Sci2Card_Singleton_Get());
lbl_806CF0D4 = 0;
return 1;
}
unsigned char card_eject_state_machine(void)
{
int *card;
if (!ServiceLatch_CheckTriggered()) {
lbl_806D1210 = 1;
return 1;
}
if (lbl_806D1210 != 0) {
return 1;
}
card = (int *)Sci2Card_Singleton_Get();
if (lbl_806D1227 == 0) {
if (g_cardCmdResult == 0) {
g_cardCmdResult = CardEject_Begin();
} else if (Sci2Card_IsIdleOrExhausted_p12(card) == 1) {
if (!Sci2Card_IsStatusOkNonTerm_p12(card)) {
if (--card_eject_state_machine_data_806CF0F8[0] > 0) {
lbl_806D122B = 0;
CardEject_Begin();
return 0;
}
lbl_806D1210 = 100;
return 1;
}
if (Sci2Card_IsStatus1OneTwoThree_p12(card) == 1) {
g_cardCmdResult = CardEject_Begin();
} else {
lbl_806D1227 = 1;
Sci2Card_SendCmdSpace(card);
}
}
} else if (Sci2Card_IsIdleOrExhausted_p12(card) == 1) {
if (!Sci2Card_IsStatusOkNonTerm_p12(card)) {
if (--card_eject_state_machine_data_806CF0F8[0] > 0) {
lbl_806D122B = 0;
CardEject_Begin();
return 0;
}
lbl_806D1210 = 100;
return 1;
}
if (Sci2Card_IsStatus1OneTwoThree_p12(card) == 1) {
lbl_806D1227 = 0;
lbl_806D122B = 0;
CardEject_Begin();
return 0;
}
if (Sci2Card_IsStatus1Zero(card) == 1) {
lbl_806D1224 = 0;
lbl_806D1214 = 0;
card_eject_state_machine_data_806CF0F8[0] = 5;
lbl_806D122A = 0;
lbl_806D1210 = 1;
lbl_806D122B = 0;
return 1;
}
Sci2Card_SendCmdSpace(card);
}
return 0;
}
unsigned char card_eject_init(void)
{
lbl_806D1210 = 0;
lbl_806D122A = 1;
g_cardCmdResult = 0;
lbl_806CF0E4 = 5;
if (!ServiceLatch_CheckTriggered()) {
lbl_806D1210 = 1;
return 1;
}
lbl_806D1227 = 0;
g_cardCmdResult = card_eject_p12((int *)Sci2Card_Singleton_Get());
lbl_806CF0D4 = 0;
return 1;
}
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/card_rw_get_substate.c (0x80098e48) ==== */
#pragma exceptions off
#pragma use_lmw_stmw off
extern int lbl_806CF0D0;
int card_rw_get_substate(void)
{
return lbl_806CF0D0;
}
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/CardForceBackup.c (0x80098e50) ==== */
#pragma exceptions on
#pragma use_lmw_stmw on


C_REGION_END
#pragma cplusplus on

extern "C"{
void card_force_backup_now(void)
{
    CardPlayerSnapshot *dst = &lbl_80598A60.player;
    const CardPlayerStats *const stats = &g_playerData_p14.stats;

    lbl_80598A60.captured = 1;
    dst->stats.prefix = stats->prefix;
    dst->stats.progress = stats->progress;
    dst->stats.records = stats->records;
    dst->unlockFlags = g_playerData_p14.unlockFlags;
    dst->bytes121 = g_playerData_p14.bytes121;
    dst->inventory = g_playerData_p14.inventory;
    card_backup();
}
}

#pragma cplusplus reset
C_REGION_BEGIN
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/Sci2Card_FlagReceiptTestEnable.c (0x800991d8) ==== */
#pragma exceptions off
#pragma use_lmw_stmw off
extern int lbl_806D1214;
extern unsigned char lbl_806D1224;
extern unsigned char g_cardReceiptTestFlag;
void Sci2Card_FlagReceiptTestEnable(void) {
g_cardReceiptTestFlag = 1;
}
unsigned char Sci2Card_GetReceiptTestFlag(void) {
return g_cardReceiptTestFlag;
}
int Sci2Card_GetUnpackStatusCode(void) {
return lbl_806D1214;
}
unsigned char Sci2Card_GetByteFlag1224(void) {
return lbl_806D1224;
}
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/Sci2Card_PollResponseStatusTri.c (0x800991fc) ==== */
#pragma exceptions off
#pragma use_lmw_stmw off
extern unsigned char ServiceLatch_CheckTriggered(void);
extern void *Sci2Card_Singleton_Get(void);
extern unsigned char Sci2Card_IsIdleOrExhausted(void *card);
extern unsigned char Sci2Card_GetResponseStatus_p16(void *card, unsigned char *status1,
unsigned char *status2, unsigned char *status3);

#pragma exceptions on

int Sci2Card_PollResponseStatusTri(void)
{
void *card;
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

#pragma exceptions reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/Sci2Card_GetPrintErrorCode.c (0x8009927c) ==== */
#pragma exceptions off
#pragma use_lmw_stmw off
extern int lbl_806D1210;
int Sci2Card_GetPrintErrorCode(void)
{
return lbl_806D1210;
}
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/Sci2Card_ResetRetryAndStatus.c (0x80099284) ==== */
#pragma exceptions off
#pragma use_lmw_stmw off
extern unsigned char ServiceLatch_CheckTriggered(void);
extern void *Sci2Card_Singleton_Get(void);
extern void Sci2Card_ResetRetryCount(void *card);
extern int lbl_806D1210;
extern int lbl_806D1214;

#pragma exceptions on

void Sci2Card_ResetRetryAndStatus(void)
{
if (ServiceLatch_CheckTriggered()) {
Sci2Card_ResetRetryCount(Sci2Card_Singleton_Get());
lbl_806D1210 = 0;
lbl_806D1214 = 0;
}
}

#pragma exceptions reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/Sci2Card_BuildItemGetReceiptLine.c (0x800992c0) ==== */
#pragma exceptions on
#pragma use_lmw_stmw on
typedef struct ReceiptPlayer_p19 {
unsigned char pad0_p19[0xD];
unsigned char item_p19;
unsigned char padE_p19[0x198 - 0xE];
signed char cardVersion_p19;
} ReceiptPlayer_p19;
extern ReceiptPlayer_p19 g_playerData_p19;
extern const char *lbl_803FFDF0_p19[10];


extern char lbl_805AC5A4_p19[64];
extern const char lbl_806D35D4_p19[3];
extern const char lbl_806D35E4_p19[4];
extern int fn_801D5E80_p19(ReceiptPlayer_p19 *);
extern int fn_801D5DE8_p19(ReceiptPlayer_p19 *);
extern unsigned char fn_801D5F40_p19(ReceiptPlayer_p19 *);
extern int ItemAlias_DestToSource_p19(int, unsigned char *);
extern int isJapanese_p19(void);
extern void *memset_p19(void *, int, unsigned long);
extern int sprintf_p19(char *, const char *, ...);
extern const char lbl_806D3594_p19[];
extern const char lbl_806D3598_p19[];
extern const char lbl_806D359C_p19[];
extern const char lbl_806D35A0_p19[];
extern const char lbl_806D35A4_p19[];
extern const char lbl_806D35A8_p19[];
extern const char lbl_806D35AC_p19[];
extern const char lbl_806D35B0_p19[];
extern const char lbl_806D35B4_p19[];
extern const char lbl_806D35B8_p19[];


static inline int Receipt_ItemClass_p19(int item_p19)
{
signed char alias_p19;
int source_p19 = ItemAlias_DestToSource_p19(item_p19, (unsigned char *)&alias_p19);
int i_p19;
for (i_p19 = 0; i_p19 < 67; i_p19++) {
if (source_p19 == (*(const int (*)[67])&Sci2Card_BuildItemGetReceiptLine_rodata_80317E00)[i_p19]) return (signed char)alias_p19;
}
if (alias_p19 == 1) return 2;
return -1;
}
static inline unsigned char Receipt_IsSpecialItem_p19(int item_p19)
{
int i_p19;
for (i_p19 = 0; i_p19 < 12; i_p19++) {
if (item_p19 == (*(const int (*)[12])&Sci2Card_BuildItemGetReceiptLine_rodata_80317F0C)[i_p19]) return 1;
}
return 0;
}
char *Sci2Card_BuildItemGetReceiptLine(void)
{
int count_p19;
unsigned char extra_p19;
unsigned char ordinary_p19;
unsigned char special_p19;
int remaining_p19;
ReceiptPlayer_p19 *player_p19;
const char *hundreds_p19;
const char *tens_p19;
const char *ones_p19;
player_p19 = &g_playerData_p19;
count_p19 = fn_801D5E80_p19(player_p19);
if (count_p19 >= fn_801D5DE8_p19(&g_playerData_p19)) {
if (isJapanese_p19() == 0) return (char *)receiptEnglish_p19[6];
else return (char *)receiptJapanese_p19[6];
}
extra_p19 = fn_801D5F40_p19(player_p19);
ordinary_p19 = 0;
special_p19 = 0;
remaining_p19 = fn_801D5DE8_p19(player_p19) - count_p19;
if (player_p19->item_p19 != 0x7F) {
int itemClass_p19 = Receipt_ItemClass_p19(g_playerData_p19.item_p19);
if (itemClass_p19 >= 0 && itemClass_p19 <= 1) ordinary_p19 = 1;
if (Receipt_IsSpecialItem_p19(player_p19->item_p19) == 1) special_p19 = 1;
}
memset_p19(lbl_805AC5A4_p19, 0, 64);
if (count_p19 / 100 == 0) hundreds_p19 = lbl_806D35E4_p19;
else hundreds_p19 = lbl_803FFDF0_p19[count_p19 / 100];
if (count_p19 < 10) tens_p19 = lbl_806D35D4_p19;
else tens_p19 = lbl_803FFDF0_p19[(count_p19 / 10) % 10];
if (count_p19 <= 0) ones_p19 = lbl_806D35D4_p19;
else ones_p19 = lbl_803FFDF0_p19[count_p19 % 10];
if (g_playerData_p19.cardVersion_p19 >= 49 && extra_p19 == 1) {
if (isJapanese_p19() == 0) {
sprintf_p19(lbl_805AC5A4_p19, receiptEnglish_p19[2], hundreds_p19, tens_p19, ones_p19);
} else {
sprintf_p19(lbl_805AC5A4_p19, receiptJapanese_p19[2], hundreds_p19, tens_p19, ones_p19);
}
}
else if (g_playerData_p19.cardVersion_p19 >= 49 && count_p19 == 14) {
if (isJapanese_p19() == 0) {
sprintf_p19(lbl_805AC5A4_p19, receiptEnglish_p19[1], hundreds_p19, tens_p19, ones_p19);
} else {
sprintf_p19(lbl_805AC5A4_p19, receiptJapanese_p19[1], hundreds_p19, tens_p19, ones_p19);
}
}
else if (ordinary_p19 == 1) {
if (isJapanese_p19() == 0) {
sprintf_p19(lbl_805AC5A4_p19, receiptEnglish_p19[4], hundreds_p19, tens_p19, ones_p19);
} else {
sprintf_p19(lbl_805AC5A4_p19, receiptJapanese_p19[4], hundreds_p19, tens_p19, ones_p19);
}
}
else if (special_p19 == 1) {
if (isJapanese_p19() == 0) {
sprintf_p19(lbl_805AC5A4_p19, receiptEnglish_p19[7], hundreds_p19, tens_p19, ones_p19);
} else {
sprintf_p19(lbl_805AC5A4_p19, receiptJapanese_p19[7], hundreds_p19, tens_p19, ones_p19);
}
}
else if (remaining_p19 <= 5) {
if (isJapanese_p19() == 0) {
sprintf_p19(lbl_805AC5A4_p19, receiptEnglish_p19[5], hundreds_p19, tens_p19, ones_p19, lbl_803FFDF0_p19[remaining_p19]);
} else {
sprintf_p19(lbl_805AC5A4_p19, receiptJapanese_p19[5], hundreds_p19, tens_p19, ones_p19, lbl_803FFDF0_p19[remaining_p19]);
}
}
else {
if (isJapanese_p19() == 0) {
sprintf_p19(lbl_805AC5A4_p19, receiptEnglish_p19[0], hundreds_p19, tens_p19, ones_p19);
} else {
sprintf_p19(lbl_805AC5A4_p19, receiptJapanese_p19[0], hundreds_p19, tens_p19, ones_p19);
}
}
return lbl_805AC5A4_p19;
}
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/Sci2Card_PopulateRankRowByMode.c (0x800997e4) ==== */
#pragma exceptions on
#pragma use_lmw_stmw on
extern unsigned char fn_801D5B8C_p20(void *data_p20, int key_p20, int rank_p20, int kind_p20);
extern int g_gameMode_p20;
extern unsigned char g_playerData_p20[];
extern unsigned char lbl_805D275C_p20[];
void Sci2Card_PopulateRankRowByMode(int *key_p20, unsigned char *ranks_p20, unsigned char *mode_p20)
{
unsigned char *alt_p20 = lbl_805D275C_p20;
unsigned char *data_p20 = g_playerData_p20;
int i_p20;
for (i_p20 = 0; i_p20 < 8; i_p20++) {
ranks_p20[i_p20] = 0;
}
if (g_gameMode_p20 != 0) {
int k_p20 = *(int *)(alt_p20 + 0x1D4);
unsigned char m_p20 = alt_p20[0x1D8];
int r_p20;
*key_p20 = k_p20;
for (r_p20 = 1; r_p20 <= 8; r_p20++) {
if (fn_801D5B8C_p20(alt_p20, k_p20, r_p20, m_p20 == 0 ? 3 : 7) == 1) {
ranks_p20[r_p20 - 1] = 1;
}
}
*mode_p20 = m_p20;
} else {
int k_p20 = *(int *)(data_p20 + 0x1D4);
unsigned char m_p20 = data_p20[0x1D8];
int r_p20;
*key_p20 = k_p20;
for (r_p20 = 1; r_p20 <= 8; r_p20++) {
if (fn_801D5B8C_p20(data_p20, k_p20, r_p20, m_p20 == 0 ? 3 : 7) == 1) {
ranks_p20[r_p20 - 1] = 1;
}
}
*mode_p20 = m_p20;
}
}
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/Sci2Card_RegisterReceiptBuffersCleanup.c (0x8009990c) ==== */
#pragma exceptions on
#pragma use_lmw_stmw off
extern void __register_global_object(void *object_p21, void *dtor_p21, void *block_p21);
extern void dtor_8002F978_p21(void *self_p21, int flag_p21);
extern int lbl_806D122C_p21;
extern int lbl_806D1244_p21;
extern unsigned char lbl_805AC550_p21[];
extern unsigned char lbl_805AC5E4_p21[];
void Sci2Card_RegisterReceiptBuffersCleanup(void)
{
__register_global_object(&lbl_806D122C_p21, (void *)dtor_8002F978_p21, lbl_805AC550_p21);
__register_global_object(&lbl_806D1244_p21, (void *)dtor_8002F978_p21, lbl_805AC5E4_p21);
}
__declspec(section ".ctors") static void (*const s_Sci2Card_RegisterReceiptBuffersCleanup_ctor_p21)(void) = Sci2Card_RegisterReceiptBuffersCleanup;
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/Sci2Card_ReceiptTables.c (0x80099958) ==== */
#pragma exceptions off
#pragma use_lmw_stmw off
#pragma force_active on

unsigned char Sci2Card_BuildRetryReceiptLine_data_803FFEA8[72] = { 0x00, 0xF0, 0x00, 0x01, 0xF0, 0x00, 0x03, 0xF0, 0x00, 0x03, 0xF1, 0xFF, 0x03, 0xF1, 0xFF, 0x03, 0xF9, 0xF3, 0x01, 0xFF, 0xE3, 0x03, 0xFD, 0xE3, 0x03, 0xFD, 0xC9, 0x03, 0xFD, 0xC9, 0x03, 0xFD, 0x9C, 0x01, 0xFD, 0x9C, 0x00, 0x7D, 0x3E, 0x00, 0x7F, 0x3E, 0x00, 0x7F, 0xFF, 0x00, 0x3F, 0xFF, 0x00, 0x1E, 0xFF, 0x00, 0x00, 0x3F, 0x00, 0x00, 0x02, 0x00, 0x00, 0x02, 0x00, 0x00, 0x1F, 0x00, 0x00, 0x73, 0x00, 0x00, 0xCF, 0x00, 0x00, 0xFF };
unsigned char Sci2Card_BuildRetryReceiptLine_data_803FFEF0[72] = { 0x00, 0x0F, 0x00, 0x00, 0x0F, 0x80, 0x00, 0x0F, 0xC0, 0xFF, 0x8F, 0xC0, 0xFF, 0x8F, 0xC0, 0xCF, 0x9F, 0xC0, 0xC7, 0xFF, 0x80, 0xC7, 0xBF, 0xC0, 0x93, 0xBF, 0xC0, 0x93, 0xBF, 0xC0, 0x39, 0xBF, 0xC0, 0x39, 0xBF, 0x80, 0x7C, 0xBE, 0x00, 0x7C, 0xFE, 0x00, 0xFF, 0xFE, 0x00, 0xFF, 0x7C, 0x00, 0xFE, 0x78, 0x00, 0xFC, 0x00, 0x00, 0xE0, 0x00, 0x00, 0xE0, 0x00, 0x00, 0xFC, 0x00, 0x00, 0x77, 0x00, 0x00, 0x7B, 0x80, 0x00, 0xFF, 0x80, 0x00 };
unsigned char Sci2Card_BuildRetryReceiptLine_data_803FFF38[72] = { 0x00, 0x00, 0x00, 0x00, 0x80, 0x80, 0x00, 0xC1, 0xC1, 0x00, 0xE3, 0x77, 0x38, 0xF6, 0x1C, 0x7E, 0xFE, 0x08, 0x3F, 0xFE, 0x07, 0x31, 0xFE, 0x0F, 0x30, 0xFE, 0x1F, 0x30, 0xFC, 0x3F, 0x10, 0xF8, 0x3F, 0x18, 0x40, 0x3F, 0x08, 0x60, 0x3F, 0x04, 0x20, 0x3F, 0x02, 0x30, 0x1F, 0x01, 0x6C, 0x0F, 0x00, 0xE6, 0x07, 0x00, 0x63, 0xC0, 0x06, 0xE0, 0x7F, 0x07, 0xC0, 0x02, 0x03, 0x80, 0x3F, 0x00, 0x00, 0xEF, 0x00, 0x01, 0x9F, 0x00, 0x07, 0xFF };
unsigned char Sci2Card_BuildRetryReceiptLine_data_803FFF80[72] = { 0x00, 0x00, 0x00, 0x80, 0x81, 0x00, 0xC1, 0xC3, 0x00, 0x77, 0x63, 0x00, 0x1C, 0x37, 0x1C, 0x08, 0x7F, 0x7E, 0xE0, 0x7F, 0xFC, 0xF0, 0x7F, 0x8C, 0xF8, 0x7F, 0x0C, 0xFC, 0x3F, 0x0C, 0xFC, 0x1F, 0x08, 0xFC, 0x02, 0x18, 0xFC, 0x06, 0x10, 0xFC, 0x04, 0x20, 0xF8, 0x0C, 0x40, 0xF0, 0x36, 0x80, 0xE0, 0x67, 0x00, 0x03, 0xC6, 0x00, 0xFE, 0x07, 0x60, 0xE0, 0x03, 0xE0, 0xFE, 0x01, 0xC0, 0x77, 0x80, 0x00, 0x7B, 0xC0, 0x00, 0xFF, 0xF0, 0x00 };
unsigned char Sci2Card_BuildRetryReceiptLine_data_803FFFC8[72] = { 0x00, 0x00, 0x00, 0x01, 0xF0, 0xFF, 0x01, 0xFC, 0xAA, 0x00, 0xDE, 0xFF, 0x00, 0xC7, 0xFF, 0x00, 0xC3, 0xF8, 0x00, 0x61, 0xF8, 0x00, 0x60, 0xF9, 0x00, 0x30, 0xF9, 0x00, 0x18, 0x79, 0x00, 0x8C, 0x79, 0x00, 0x86, 0x39, 0x00, 0x83, 0x39, 0x00, 0x83, 0xF9, 0x00, 0xC1, 0xF9, 0x00, 0x60, 0x3F, 0x00, 0x30, 0x1F, 0x00, 0x3F, 0xDF, 0x00, 0x1F, 0xCF, 0x00, 0x0F, 0xEF, 0x00, 0x00, 0x07, 0x00, 0x00, 0x03, 0x00, 0x00, 0x36, 0x00, 0x00, 0xEE };
unsigned char Sci2Card_BuildRetryReceiptLine_data_80400010[72] = { 0x00, 0x00, 0x00, 0xFF, 0x87, 0xC0, 0xAA, 0x9F, 0xC0, 0xFF, 0xBD, 0x80, 0xFF, 0xF1, 0x80, 0x0F, 0xE1, 0x80, 0x0F, 0xC3, 0x00, 0xFF, 0x83, 0x00, 0xFF, 0x86, 0x00, 0xFF, 0x0C, 0x00, 0xFF, 0x18, 0x00, 0xFE, 0x30, 0x80, 0xFE, 0x60, 0x80, 0xFF, 0xE0, 0x80, 0xFF, 0xC1, 0x80, 0xFC, 0x03, 0x00, 0xF8, 0x06, 0x00, 0xFB, 0xFE, 0x00, 0xF3, 0xFC, 0x00, 0xF7, 0xF8, 0x00, 0xE0, 0x00, 0x00, 0x40, 0x00, 0x00, 0xFC, 0x00, 0x00, 0xFF, 0x00, 0x00 };
unsigned char Sci2Card_BuildRetryReceiptLine_data_80400058[72] = { 0x00, 0x00, 0x00, 0x00, 0xE0, 0xFF, 0x00, 0xF9, 0x80, 0x00, 0x65, 0x00, 0x00, 0x23, 0xFF, 0x00, 0x29, 0xC3, 0x00, 0x15, 0xC1, 0x00, 0x15, 0xEC, 0x00, 0x15, 0xEC, 0x00, 0x14, 0x2C, 0x00, 0x14, 0x2C, 0x00, 0x25, 0xEC, 0x00, 0x45, 0xC1, 0x01, 0x99, 0xC3, 0x02, 0x23, 0xFF, 0x04, 0xC6, 0x80, 0x05, 0x0C, 0xC0, 0x04, 0x30, 0x7F, 0x03, 0xC0, 0x01, 0x00, 0x00, 0x01, 0x00, 0x00, 0xFF, 0x00, 0x00, 0xE0, 0x00, 0x01, 0xE0, 0x00, 0x01, 0xFF };
unsigned char Sci2Card_BuildRetryReceiptLine_data_804000A0[72] = { 0x00, 0x00, 0x00, 0xFF, 0x83, 0x80, 0x00, 0xCF, 0x80, 0x00, 0x53, 0x00, 0xFF, 0xE2, 0x00, 0x9C, 0xCA, 0x00, 0x99, 0xD4, 0x00, 0xD3, 0xD4, 0x00, 0xC7, 0xD4, 0x00, 0xC6, 0x14, 0x00, 0xC6, 0x14, 0x00, 0xD3, 0xD2, 0x00, 0x99, 0xD1, 0x00, 0x9C, 0xCC, 0xC0, 0xFF, 0xE2, 0x20, 0x00, 0xB1, 0x90, 0x01, 0x98, 0x50, 0xFF, 0x06, 0x10, 0x60, 0x01, 0xE0, 0x60, 0x00, 0x00, 0xFF, 0xC0, 0x00, 0x01, 0xC0, 0x00, 0x01, 0xE0, 0x00, 0xFF, 0xE0, 0x00 };
unsigned char Sci2Card_BuildRetryReceiptLine_data_804000E8[72] = { 0x00, 0x00, 0x00, 0x01, 0xE3, 0xFF, 0x01, 0xF3, 0xFF, 0x01, 0xDB, 0xFF, 0x00, 0xCF, 0xFF, 0x00, 0xC7, 0x3E, 0x00, 0xC3, 0x3E, 0x00, 0x63, 0x9C, 0x00, 0x63, 0x9C, 0x00, 0x33, 0xC9, 0x00, 0x1B, 0xC9, 0x00, 0x07, 0xE3, 0x00, 0x03, 0xE3, 0x00, 0x01, 0xF3, 0x08, 0x44, 0xFF, 0x0E, 0xEE, 0x7F, 0x07, 0xFF, 0x1F, 0x03, 0xBB, 0x82, 0x01, 0x11, 0x02, 0x00, 0x00, 0x1F, 0x00, 0x00, 0x7B, 0x00, 0x00, 0xE6, 0x00, 0x03, 0xCE, 0x00, 0x03, 0xFF };
unsigned char Sci2Card_BuildRetryReceiptLine_data_80400130[72] = { 0x00, 0x00, 0x00, 0xFF, 0xC7, 0x80, 0xFF, 0xCF, 0x80, 0xFF, 0xDB, 0x80, 0xFF, 0xF3, 0x80, 0x7C, 0xE3, 0x00, 0x7C, 0xC3, 0x00, 0x39, 0xC6, 0x00, 0x39, 0xC6, 0x00, 0x93, 0xCC, 0x00, 0x93, 0xD8, 0x00, 0xC7, 0xE0, 0x00, 0xC7, 0xC0, 0x00, 0xCF, 0x80, 0x00, 0xFF, 0x22, 0x10, 0xFE, 0x77, 0x70, 0xFC, 0xFF, 0xE0, 0xC1, 0xDD, 0xC0, 0xC0, 0x88, 0x80, 0xF8, 0x00, 0x00, 0x7E, 0x00, 0x00, 0x77, 0x00, 0x00, 0x7B, 0xC0, 0x00, 0xFF, 0xC0, 0x00 };
unsigned char Sci2Card_BuildRetryReceiptLine_data_80400178[72] = { 0x00, 0x00, 0x00, 0x07, 0x9F, 0xFF, 0x0F, 0xDF, 0xF8, 0x1F, 0xFF, 0xF0, 0x3F, 0xFF, 0xC0, 0x3F, 0xDF, 0x80, 0x3F, 0x1F, 0x80, 0x3E, 0x1F, 0xF0, 0x3F, 0x1F, 0xFC, 0x3F, 0xD2, 0x7F, 0x1F, 0xF2, 0x7F, 0x0F, 0xDF, 0xFC, 0x07, 0x9F, 0xF0, 0x00, 0x1F, 0x80, 0x00, 0x1F, 0xC0, 0x00, 0x1F, 0xE0, 0x00, 0x07, 0xF8, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x02, 0x00, 0x00, 0x07, 0x00, 0x03, 0xFF, 0x00, 0x03, 0x80, 0x00, 0x07, 0x80, 0x00, 0x07, 0xFF };
unsigned char Sci2Card_BuildRetryReceiptLine_data_804001C0[72] = { 0x00, 0x00, 0x00, 0xFF, 0xFC, 0xF0, 0x3F, 0xFD, 0xF8, 0x0F, 0xFF, 0xFC, 0x07, 0xFF, 0xFE, 0x03, 0xFD, 0xFE, 0x03, 0xFC, 0x7E, 0x01, 0xFC, 0x3E, 0x01, 0xFC, 0x7E, 0x81, 0x25, 0xFE, 0x81, 0x27, 0xFC, 0x01, 0xFD, 0xF8, 0x01, 0xFC, 0xF0, 0x03, 0xFC, 0x00, 0x07, 0xFC, 0x00, 0x0F, 0xFC, 0x00, 0x3F, 0xE0, 0x00, 0xFF, 0x00, 0x00, 0xC0, 0x00, 0x00, 0xE0, 0x00, 0x00, 0xFF, 0xC0, 0x00, 0x01, 0xC0, 0x00, 0x01, 0xE0, 0x00, 0xFF, 0xE0, 0x00 };
unsigned char Sci2Card_BuildRetryReceiptLine_data_80400208[72] = { 0x00, 0x00, 0x00, 0x00, 0xFF, 0xFF, 0x01, 0x80, 0x00, 0x03, 0x38, 0x00, 0x02, 0x7F, 0xC3, 0x03, 0x00, 0x00, 0x01, 0xFF, 0xFF, 0x01, 0xFE, 0x7F, 0x00, 0xFC, 0xBF, 0x00, 0xF8, 0xDF, 0x00, 0x7C, 0x3F, 0x00, 0x5E, 0x7E, 0x00, 0xCF, 0xFC, 0x00, 0x9F, 0xF8, 0x01, 0xBF, 0xFC, 0x01, 0x7D, 0xFE, 0x03, 0xF8, 0x7F, 0x03, 0xE0, 0x0F, 0x07, 0x80, 0x06, 0x06, 0x00, 0x1F, 0x00, 0x00, 0xF3, 0x00, 0x01, 0xCF, 0x00, 0x03, 0x9F, 0x00, 0x03, 0xFF };
unsigned char Sci2Card_BuildRetryReceiptLine_data_80400250[72] = { 0x00, 0x00, 0x00, 0xFF, 0xFF, 0x00, 0x00, 0x01, 0x80, 0x00, 0x00, 0x40, 0xF0, 0x1E, 0x40, 0x00, 0x00, 0xC0, 0xFF, 0xFF, 0x80, 0xFE, 0x7F, 0x80, 0xFC, 0xBF, 0x00, 0xF8, 0xDF, 0x00, 0xFC, 0x3E, 0x00, 0x7E, 0x7B, 0x00, 0xBF, 0xF3, 0x00, 0xDF, 0xF9, 0x80, 0x3F, 0xFD, 0x80, 0x7F, 0xBE, 0x80, 0xFE, 0x1F, 0xC0, 0xF0, 0x07, 0xC0, 0x60, 0x01, 0xE0, 0xF8, 0x00, 0x60, 0x7F, 0x00, 0x00, 0x7B, 0x80, 0x00, 0x7D, 0xC0, 0x00, 0xFF, 0xC0, 0x00 };
unsigned char Sci2Card_BuildRetryReceiptLine_data_80400298[72] = { 0x00, 0x00, 0x61, 0x00, 0x00, 0x73, 0x01, 0xFC, 0x6E, 0x00, 0x82, 0x75, 0x08, 0x4D, 0x40, 0x08, 0x52, 0xD8, 0x36, 0x51, 0x50, 0x08, 0x50, 0xC1, 0x08, 0x50, 0x42, 0x08, 0x50, 0x52, 0x00, 0x68, 0x43, 0x00, 0x14, 0x53, 0x00, 0x0A, 0x43, 0x00, 0x05, 0x41, 0x00, 0x02, 0xD0, 0x00, 0x1A, 0x58, 0x00, 0x16, 0xA0, 0x00, 0x11, 0x11, 0x01, 0x0E, 0x0C, 0x01, 0x00, 0x02, 0x06, 0xC0, 0x02, 0x01, 0x00, 0x7F, 0x01, 0x00, 0x60, 0x01, 0x00, 0xFF };
unsigned char Sci2Card_BuildRetryReceiptLine_data_804002E0[72] = { 0xC3, 0x00, 0x00, 0xE7, 0x00, 0x00, 0xBB, 0x1F, 0xC0, 0x57, 0x20, 0x80, 0x81, 0x59, 0x00, 0x0D, 0xA5, 0x00, 0x85, 0x45, 0x00, 0xC1, 0x85, 0x00, 0x61, 0x05, 0x00, 0xE5, 0x05, 0x10, 0xE1, 0x0B, 0x10, 0xE5, 0x14, 0x6C, 0xE1, 0x28, 0x10, 0xC1, 0x50, 0x10, 0x85, 0xA0, 0x10, 0x0D, 0x2C, 0x00, 0x83, 0xB4, 0x00, 0xC4, 0x44, 0x00, 0x98, 0x38, 0x00, 0x20, 0x00, 0x00, 0x20, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x03, 0x00, 0x00, 0xFF, 0x80, 0x00 };
unsigned char Sci2Card_BuildRetryReceiptLine_data_80400328[72] = { 0x0F, 0x0F, 0xFF, 0x1E, 0x0F, 0xFF, 0x1C, 0x0F, 0xFF, 0x3C, 0x0E, 0x00, 0x3C, 0x0E, 0x00, 0x3C, 0x06, 0x0C, 0x3E, 0x00, 0x1C, 0x3C, 0x02, 0x1C, 0x3C, 0x02, 0x36, 0x3C, 0x02, 0x36, 0x3C, 0x02, 0x63, 0x3E, 0x02, 0x63, 0x3F, 0x82, 0xC1, 0x3F, 0x80, 0xC1, 0x3F, 0x80, 0x00, 0x3F, 0xC0, 0x00, 0x3F, 0xE1, 0x00, 0x3F, 0xFF, 0xC0, 0x3F, 0xFF, 0xFD, 0x3F, 0xFF, 0xFD, 0x1F, 0xFF, 0xE0, 0x1F, 0xFF, 0x8C, 0x07, 0xFF, 0x30, 0x03, 0xFF, 0x00 };
unsigned char Sci2Card_BuildRetryReceiptLine_data_80400370[72] = { 0xFF, 0xF0, 0xE0, 0xFF, 0xF0, 0x78, 0xFF, 0xF0, 0x3C, 0x00, 0x70, 0x3E, 0x00, 0x70, 0x3E, 0x30, 0x60, 0x3E, 0x38, 0x00, 0x7E, 0x38, 0x40, 0x3E, 0x6C, 0x40, 0x3E, 0x6C, 0x40, 0x3E, 0xC6, 0x40, 0x3E, 0xC6, 0x40, 0x7E, 0x83, 0x41, 0xFE, 0x83, 0x01, 0xFE, 0x00, 0x01, 0xFE, 0x00, 0x83, 0xFE, 0x01, 0x87, 0xFE, 0x03, 0xFF, 0xFE, 0x1F, 0xFF, 0xFE, 0x1F, 0xFF, 0xFE, 0x03, 0xFF, 0xFE, 0x88, 0xFF, 0xFC, 0x84, 0x7F, 0xFC, 0x00, 0x7F, 0xF0 };
unsigned char Sci2Card_BuildRetryReceiptLine_data_804003B8[72] = { 0x0F, 0xFF, 0xFF, 0x1F, 0x7F, 0x7F, 0x1F, 0x3E, 0x3E, 0x3F, 0x1C, 0x88, 0x07, 0x09, 0xE3, 0x01, 0x01, 0xF7, 0x00, 0x01, 0xF8, 0x0E, 0x01, 0xF0, 0x0F, 0x01, 0xE0, 0x0F, 0x03, 0xC0, 0x2F, 0x07, 0xC0, 0x27, 0xBF, 0xC0, 0x37, 0x9F, 0xC0, 0x3B, 0xDF, 0xC0, 0x3D, 0xCF, 0xE0, 0x3E, 0x93, 0xF0, 0x3F, 0x19, 0xF8, 0x3F, 0x9C, 0x3F, 0x39, 0x1F, 0x80, 0x38, 0x3F, 0xFD, 0x3C, 0x7F, 0xC0, 0x1F, 0xFF, 0x10, 0x07, 0xFE, 0x60, 0x03, 0xF8, 0x00 };
unsigned char Sci2Card_BuildRetryReceiptLine_data_80400400[72] = { 0xFF, 0xFF, 0xE0, 0x7F, 0x7E, 0xF8, 0x3E, 0x3C, 0xFC, 0x88, 0x9C, 0xFE, 0xE3, 0xC8, 0xE2, 0xF7, 0x80, 0x80, 0x1F, 0x80, 0x02, 0x0F, 0x80, 0x72, 0x07, 0x80, 0xF2, 0x03, 0xC0, 0xF2, 0x03, 0xE0, 0xF6, 0x03, 0xFD, 0xE6, 0x03, 0xF9, 0xEE, 0x03, 0xFB, 0xDE, 0x07, 0xF3, 0xBE, 0x0F, 0xC9, 0x7E, 0x1F, 0x98, 0xFE, 0xFC, 0x39, 0xFE, 0x01, 0xF8, 0x9E, 0x1F, 0xFC, 0x1E, 0x01, 0xFE, 0x3E, 0x88, 0x7F, 0xFC, 0x84, 0x3F, 0xFC, 0x00, 0x0F, 0xF0 };
unsigned char Sci2Card_BuildRetryReceiptLine_data_80400448[72] = { 0xFF, 0xFF, 0xFF, 0xFE, 0x0F, 0x00, 0xFE, 0x03, 0x55, 0xFF, 0x21, 0x00, 0xFF, 0x38, 0x00, 0xFF, 0x3C, 0x07, 0xFF, 0x9E, 0x07, 0xFF, 0x9F, 0x06, 0xFF, 0xCF, 0x06, 0xFF, 0xE7, 0x86, 0xFF, 0x73, 0x86, 0xFF, 0x79, 0xC6, 0xFF, 0x7C, 0xC6, 0xFF, 0x7C, 0x06, 0xFF, 0x3E, 0x06, 0xFF, 0x9F, 0xC0, 0xFF, 0xCF, 0xE0, 0xFF, 0xC0, 0x20, 0xFF, 0xE0, 0x30, 0xFF, 0xF0, 0x10, 0xFF, 0xFF, 0xF8, 0xFF, 0xFF, 0xFC, 0xFF, 0xFF, 0xC9, 0xFF, 0xFF, 0x11 };
unsigned char Sci2Card_BuildRetryReceiptLine_data_80400490[72] = { 0xFF, 0xFF, 0xFF, 0x00, 0x78, 0x3F, 0x55, 0x60, 0x3F, 0x00, 0x42, 0x7F, 0x00, 0x0E, 0x7F, 0xF0, 0x1E, 0x7F, 0xF0, 0x3C, 0xFF, 0x00, 0x7C, 0xFF, 0x00, 0x79, 0xFF, 0x00, 0xF3, 0xFF, 0x00, 0xE7, 0xFF, 0x01, 0xCF, 0x7F, 0x01, 0x9F, 0x7F, 0x00, 0x1F, 0x7F, 0x00, 0x3E, 0x7F, 0x03, 0xFC, 0xFF, 0x07, 0xF9, 0xFF, 0x04, 0x01, 0xFF, 0x0C, 0x03, 0xFF, 0x08, 0x07, 0xFF, 0x1F, 0xFF, 0xFF, 0xBF, 0xFF, 0xFF, 0x03, 0xFF, 0xFF, 0x00, 0xFF, 0xFF };
unsigned char Sci2Card_BuildRetryReceiptLine_data_804004D8[72] = { 0x07, 0xFF, 0xFF, 0x1F, 0x1F, 0x00, 0x1F, 0x06, 0x7F, 0x3F, 0x9A, 0xFF, 0x3F, 0xDC, 0x00, 0x3F, 0xD6, 0x3C, 0x3F, 0xEA, 0x3E, 0x3F, 0xEA, 0x13, 0x3F, 0xEA, 0x13, 0x3F, 0xEB, 0xD3, 0x3F, 0xEB, 0xD3, 0x3F, 0xDA, 0x13, 0x3F, 0xBA, 0x3E, 0x3E, 0x66, 0x3C, 0x3D, 0xDC, 0x00, 0x3B, 0x39, 0x7F, 0x3A, 0xF3, 0x3F, 0x3B, 0xCF, 0x80, 0x3C, 0x3F, 0xFE, 0x3F, 0xFF, 0xFE, 0x1F, 0xFF, 0x00, 0x1F, 0xFF, 0x1F, 0x07, 0xFE, 0x1F, 0x03, 0xFE, 0x00 };
unsigned char Sci2Card_BuildRetryReceiptLine_data_80400520[72] = { 0xFF, 0xFF, 0xE0, 0x00, 0x7C, 0x78, 0xFF, 0x30, 0x7C, 0xFF, 0xAC, 0xFE, 0x00, 0x1D, 0xFE, 0x63, 0x35, 0xFE, 0x66, 0x2B, 0xFE, 0x2C, 0x2B, 0xFE, 0x38, 0x2B, 0xFE, 0x39, 0xEB, 0xFE, 0x39, 0xEB, 0xFE, 0x2C, 0x2D, 0xFE, 0x66, 0x2E, 0xFE, 0x63, 0x33, 0x3E, 0x00, 0x1D, 0xDE, 0xFF, 0x4E, 0x6E, 0xFE, 0x67, 0xAE, 0x00, 0xF9, 0xEE, 0x1F, 0xFE, 0x1E, 0x1F, 0xFF, 0xFE, 0x00, 0x3F, 0xFE, 0xFE, 0x3F, 0xFC, 0xFE, 0x1F, 0xFC, 0x00, 0x1F, 0xF0 };
unsigned char Sci2Card_BuildRetryReceiptLine_data_80400568[72] = { 0x07, 0xFF, 0xFF, 0x1E, 0x1C, 0x00, 0x1E, 0x0C, 0x00, 0x3E, 0x24, 0x00, 0x3F, 0x30, 0x00, 0x3F, 0x38, 0xC1, 0x3F, 0x3C, 0xC1, 0x3F, 0x9C, 0x63, 0x3F, 0x9C, 0x63, 0x3F, 0xCC, 0x36, 0x3F, 0xE4, 0x36, 0x3F, 0xF8, 0x1C, 0x3F, 0xFC, 0x1C, 0x3F, 0xFE, 0x0C, 0x37, 0xBB, 0x00, 0x31, 0x11, 0x80, 0x38, 0x00, 0xE0, 0x3C, 0x44, 0x7D, 0x3E, 0xEE, 0xFD, 0x3F, 0xFF, 0xE0, 0x1F, 0xFF, 0x84, 0x1F, 0xFF, 0x19, 0x07, 0xFC, 0x31, 0x03, 0xFC, 0x00 };
unsigned char Sci2Card_BuildRetryReceiptLine_data_804005B0[72] = { 0xFF, 0xFF, 0xE0, 0x00, 0x38, 0x78, 0x00, 0x30, 0x7C, 0x00, 0x24, 0x7E, 0x00, 0x0C, 0x7E, 0x83, 0x1C, 0xFE, 0x83, 0x3C, 0xFE, 0xC6, 0x39, 0xFE, 0xC6, 0x39, 0xFE, 0x6C, 0x33, 0xFE, 0x6C, 0x27, 0xFE, 0x38, 0x1F, 0xFE, 0x38, 0x3F, 0xFE, 0x30, 0x7F, 0xFE, 0x00, 0xDD, 0xEE, 0x01, 0x88, 0x8E, 0x03, 0x00, 0x1E, 0x3E, 0x22, 0x3E, 0x3F, 0x77, 0x7E, 0x07, 0xFF, 0xFE, 0x81, 0xFF, 0xFE, 0x88, 0xFF, 0xFC, 0x84, 0x3F, 0xFC, 0x00, 0x3F, 0xF0 };
unsigned char Sci2Card_BuildRetryReceiptLine_data_804005F8[72] = { 0x1F, 0xFF, 0xFF, 0x38, 0x60, 0x00, 0x30, 0x20, 0x07, 0x60, 0x00, 0x0F, 0x40, 0x00, 0x3F, 0x40, 0x20, 0x7F, 0x00, 0xE0, 0x7F, 0x01, 0xE0, 0x0F, 0x00, 0xE0, 0x03, 0x00, 0x2D, 0x80, 0x20, 0x0D, 0x80, 0x30, 0x20, 0x03, 0x38, 0x60, 0x0F, 0x3F, 0xE0, 0x7F, 0x3F, 0xE0, 0x3F, 0x3F, 0xE0, 0x1F, 0x3F, 0xF8, 0x07, 0x3F, 0xFF, 0x00, 0x3F, 0xFF, 0xFD, 0x3F, 0xFF, 0xF8, 0x1F, 0xFC, 0x00, 0x1F, 0xFC, 0x7F, 0x07, 0xF8, 0x7F, 0x07, 0xF8, 0x00 };
unsigned char Sci2Card_BuildRetryReceiptLine_data_80400640[72] = { 0xFF, 0xFF, 0xE0, 0x00, 0x03, 0x08, 0xC0, 0x02, 0x04, 0xF0, 0x00, 0x02, 0xF8, 0x00, 0x00, 0xFC, 0x02, 0x00, 0xFC, 0x03, 0x80, 0xFE, 0x03, 0xC0, 0xFE, 0x03, 0x80, 0x7E, 0xDA, 0x00, 0x7E, 0xD8, 0x02, 0xFE, 0x02, 0x06, 0xFE, 0x03, 0x0E, 0xFC, 0x03, 0xFE, 0xF8, 0x03, 0xFE, 0xF0, 0x03, 0xFE, 0xC0, 0x1F, 0xFE, 0x00, 0xFF, 0xFE, 0x3F, 0xFF, 0xFE, 0x1F, 0xFF, 0xFE, 0x00, 0x3F, 0xFE, 0xFE, 0x3F, 0xFC, 0xFE, 0x1F, 0xFC, 0x00, 0x1F, 0xF0 };
unsigned char Sci2Card_BuildRetryReceiptLine_data_80400688[72] = { 0x07, 0xFF, 0xFF, 0x1F, 0x00, 0x00, 0x1E, 0x7F, 0xFF, 0x3C, 0xC7, 0xFF, 0x3D, 0x80, 0x3C, 0x3C, 0xFF, 0xFF, 0x3E, 0x00, 0x00, 0x3E, 0x01, 0x80, 0x3F, 0x03, 0x40, 0x3F, 0x07, 0x20, 0x3F, 0x83, 0xC0, 0x3F, 0xA1, 0x81, 0x3F, 0x30, 0x03, 0x3F, 0x60, 0x07, 0x3E, 0x40, 0x03, 0x3E, 0x82, 0x01, 0x3C, 0x07, 0x80, 0x3C, 0x1F, 0xF0, 0x38, 0x7F, 0xF9, 0x39, 0xFF, 0xE0, 0x1F, 0xFF, 0x0C, 0x1F, 0xFE, 0x30, 0x07, 0xFC, 0x60, 0x03, 0xFC, 0x00 };
unsigned char Sci2Card_BuildRetryReceiptLine_data_804006D0[72] = { 0xFF, 0xFF, 0xE0, 0x00, 0x00, 0xF8, 0xFF, 0xFE, 0x7C, 0xFF, 0xFF, 0xBE, 0x0F, 0xE1, 0xBE, 0xFF, 0xFF, 0x3E, 0x00, 0x00, 0x7E, 0x01, 0x80, 0x7E, 0x03, 0x40, 0xFE, 0x07, 0x20, 0xFE, 0x03, 0xC1, 0xFE, 0x81, 0x84, 0xFE, 0x40, 0x0C, 0xFE, 0x20, 0x06, 0x7E, 0xC0, 0x02, 0x7E, 0x80, 0x41, 0x7E, 0x01, 0xE0, 0x3E, 0x0F, 0xF8, 0x3E, 0x9F, 0xFE, 0x1E, 0x07, 0xFF, 0x9E, 0x80, 0xFF, 0xFE, 0x84, 0x7F, 0xFC, 0x82, 0x3F, 0xFC, 0x00, 0x3F, 0xF0 };
unsigned char Sci2Card_BuildRetryReceiptLine_data_80400718[72] = { 0x07, 0xFF, 0x9E, 0x1F, 0xFF, 0x8C, 0x1E, 0x03, 0x91, 0x3F, 0x7D, 0x8A, 0x37, 0xB2, 0xBF, 0x37, 0xAD, 0x27, 0x09, 0xAE, 0xAF, 0x37, 0xAF, 0x3E, 0x37, 0xAF, 0xBD, 0x37, 0xAF, 0xAD, 0x3F, 0x97, 0xBC, 0x3F, 0xEB, 0xAC, 0x3F, 0xF5, 0xBC, 0x3F, 0xFA, 0xBE, 0x3F, 0xFD, 0x2F, 0x3F, 0xE5, 0xA7, 0x3F, 0xE9, 0x5F, 0x3F, 0xEE, 0xEE, 0x3E, 0xF1, 0xF3, 0x3E, 0xFF, 0xFD, 0x19, 0x3F, 0xFD, 0x1E, 0xFF, 0x80, 0x06, 0xFF, 0x9F, 0x02, 0xFF, 0x00 };
unsigned char Sci2Card_BuildRetryReceiptLine_data_80400760[72] = { 0x3C, 0xFF, 0xE0, 0x18, 0xFF, 0xF8, 0x44, 0xE0, 0x3C, 0xA8, 0xDF, 0x7E, 0x7E, 0xA6, 0xFE, 0xF2, 0x5A, 0xFE, 0x7A, 0xBA, 0xFE, 0x3E, 0x7A, 0xFE, 0x9E, 0xFA, 0xFE, 0x1A, 0xFA, 0xEE, 0x1E, 0xF4, 0xEE, 0x1A, 0xEB, 0x92, 0x1E, 0xD7, 0xEE, 0x3E, 0xAF, 0xEE, 0x7A, 0x5F, 0xEE, 0xF2, 0xD3, 0xFE, 0x7C, 0x4B, 0xFE, 0x3B, 0xBB, 0xFE, 0x67, 0xC7, 0xFE, 0xDF, 0xFF, 0xFE, 0xDF, 0xFF, 0xFE, 0x00, 0xFF, 0xFC, 0xFC, 0xFF, 0xFC, 0x00, 0x7F, 0xF0 };
unsigned char Sci2Card_BuildRetryReceiptLine_data_804007A8[72] = { 0xFF, 0xE0, 0x00, 0x80, 0x20, 0x7F, 0xBF, 0xA0, 0x40, 0xA0, 0x20, 0x5F, 0xAF, 0xE0, 0x5F, 0xA8, 0x00, 0x5F, 0xA8, 0x00, 0x5E, 0xA8, 0x00, 0x5E, 0xA8, 0x00, 0x5E, 0x88, 0x00, 0x5E, 0xF8, 0x00, 0x5E, 0x00, 0x00, 0x5F, 0x00, 0x00, 0x5F, 0x00, 0x00, 0x5F, 0x00, 0x00, 0x40, 0x00, 0x00, 0x7F, 0x00, 0x00, 0x00, 0x00, 0x00, 0x7F, 0x00, 0x00, 0x40, 0x00, 0x00, 0x5F, 0x00, 0x00, 0x5F, 0x00, 0x00, 0x5F, 0x00, 0x00, 0x40, 0x00, 0x00, 0x7F };
unsigned char Sci2Card_BuildRetryReceiptLine_data_804007F0[72] = { 0x00, 0x00, 0x00, 0xFF, 0xC7, 0xFF, 0x00, 0x4C, 0x00, 0xFF, 0x59, 0xFF, 0xFF, 0x53, 0xFF, 0xFF, 0x57, 0xFF, 0x00, 0x57, 0x01, 0xFF, 0xD7, 0x7D, 0x80, 0x17, 0x45, 0xFF, 0x17, 0x45, 0x01, 0x97, 0x45, 0xFC, 0xD7, 0x45, 0xFE, 0x57, 0x45, 0xFF, 0x57, 0x45, 0x0F, 0x57, 0x45, 0xEF, 0x57, 0x45, 0x2F, 0x57, 0x45, 0xEF, 0x57, 0x7D, 0x0F, 0x57, 0x01, 0xFF, 0x57, 0xFF, 0xFE, 0x53, 0xFF, 0xFC, 0xD9, 0xFF, 0x01, 0x8C, 0x00, 0xFF, 0x07, 0xFF };
unsigned char Sci2Card_BuildRetryReceiptLine_data_80400838[72] = { 0x00, 0x00, 0x00, 0xC0, 0x00, 0x00, 0x60, 0x00, 0x00, 0x30, 0x00, 0x00, 0x90, 0x00, 0x00, 0xD1, 0xFF, 0x07, 0xD3, 0x01, 0x8C, 0xD6, 0x7C, 0xD9, 0xD4, 0xFE, 0x53, 0xD5, 0xFF, 0x57, 0xD5, 0xC7, 0x57, 0xD5, 0xD7, 0x57, 0xD5, 0xD0, 0x57, 0xD5, 0xDF, 0xD7, 0xD5, 0xD0, 0x17, 0xD5, 0xDF, 0xD7, 0xD5, 0xD0, 0x57, 0xD5, 0xD7, 0x57, 0xD5, 0xC7, 0x57, 0xD5, 0xFF, 0x57, 0x94, 0xFE, 0x53, 0x36, 0x7C, 0xD9, 0x63, 0x01, 0x8C, 0xC1, 0xFF, 0x07 };
unsigned char Sci2Card_BuildRetryReceiptLine_data_80400880[72] = { 0x00, 0x07, 0xFF, 0x00, 0x04, 0x01, 0x00, 0x05, 0xFD, 0x00, 0x04, 0x05, 0x00, 0x07, 0xF5, 0xFC, 0x00, 0x15, 0x06, 0x00, 0x15, 0xF3, 0x00, 0x15, 0xF9, 0x00, 0x15, 0xFD, 0x00, 0x11, 0x1D, 0x00, 0x1F, 0x5D, 0x00, 0x00, 0x41, 0x00, 0x00, 0x7F, 0x00, 0x00, 0x40, 0x00, 0x00, 0x7F, 0x00, 0x00, 0x41, 0x00, 0x00, 0x5D, 0x00, 0x00, 0x1D, 0x00, 0x00, 0xFD, 0x00, 0x00, 0xF9, 0x00, 0x00, 0xF3, 0x00, 0x00, 0x06, 0x00, 0x00, 0xFC, 0x00, 0x00 };
unsigned char Sci2Card_BuildRetryReceiptLine_data_804008C8[72] = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x7F, 0x00, 0x00, 0xC0, 0x00, 0x01, 0x9F, 0x00, 0x01, 0x3F, 0x00, 0x01, 0x7F, 0x00, 0x01, 0x71, 0x00, 0x01, 0x75, 0x00, 0x01, 0x74, 0x00, 0x01, 0x77, 0x00, 0x01, 0x74, 0xF8, 0x01, 0x77, 0x88, 0x01, 0x74, 0xA8, 0x01, 0x75, 0xA8, 0x01, 0x71, 0xA8, 0x01, 0x7F, 0xA8, 0x01, 0x3F, 0xAF, 0xE1, 0x9F, 0xA0, 0x20, 0xC0, 0xBF, 0xA0, 0x7F, 0x80, 0x20, 0x00, 0xFF, 0xE0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
unsigned char Sci2Card_BuildRetryReceiptLine_data_80400910[72] = { 0x00, 0x00, 0x00, 0xC7, 0xF0, 0x1F, 0x64, 0x10, 0x30, 0x35, 0xD0, 0x67, 0x95, 0xD0, 0x4F, 0xD5, 0xD0, 0x5F, 0xD5, 0xD0, 0x5C, 0xD5, 0xD0, 0x5D, 0x15, 0xD0, 0x5D, 0xF5, 0xD0, 0x5D, 0x05, 0xD0, 0x5C, 0xF5, 0xD0, 0x5F, 0x15, 0xD0, 0x5F, 0xD5, 0xDF, 0x5F, 0xD5, 0xC1, 0x5C, 0xD5, 0xFD, 0x5D, 0x95, 0xFD, 0x5D, 0x35, 0xFD, 0x5D, 0x64, 0x01, 0x41, 0xC7, 0xFF, 0x7F, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
unsigned char Sci2Card_BuildRetryReceiptLine_data_80400958[72] = { 0x00, 0x00, 0x00, 0xF0, 0x7F, 0xF1, 0x18, 0xC0, 0x13, 0xCD, 0x9F, 0xD6, 0xE5, 0x3F, 0xD4, 0xF5, 0x7F, 0xD5, 0x75, 0x70, 0x15, 0x75, 0x77, 0xF5, 0x75, 0x70, 0x65, 0x75, 0x7F, 0x35, 0x75, 0x3F, 0x94, 0xF5, 0x9F, 0xD6, 0xF4, 0xC1, 0xD3, 0xF5, 0xFD, 0xD7, 0x75, 0x01, 0xD4, 0x75, 0x7F, 0xD5, 0x75, 0x7F, 0x95, 0x75, 0x7F, 0x35, 0x05, 0x00, 0x64, 0xFD, 0xFF, 0xC7, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
unsigned char Sci2Card_BuildRetryReceiptLine_data_804009A0[72] = { 0x00, 0x00, 0x00, 0xFF, 0xC0, 0x00, 0x00, 0x40, 0x00, 0x7F, 0x40, 0x00, 0xFF, 0x40, 0x00, 0xFF, 0x40, 0x00, 0xC0, 0x40, 0x00, 0xDF, 0xC0, 0x00, 0xC1, 0x80, 0x00, 0xFC, 0xC0, 0x00, 0xFE, 0x40, 0x00, 0x7F, 0x40, 0x1F, 0x07, 0x40, 0x11, 0xF7, 0x40, 0x15, 0x07, 0x40, 0x15, 0xFF, 0x40, 0x15, 0xFE, 0x40, 0x15, 0xFC, 0xC7, 0xF5, 0x01, 0x84, 0x05, 0xFF, 0x05, 0xFD, 0x00, 0x04, 0x01, 0x00, 0x07, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
unsigned char Sci2Card_BuildRetryReceiptLine_data_804009E8[72] = { 0xFF, 0xE0, 0x00, 0x80, 0x21, 0xFC, 0xBF, 0xA3, 0x04, 0xA0, 0x26, 0x75, 0xAF, 0xE4, 0xF5, 0xA8, 0x05, 0xF5, 0xA8, 0x05, 0xF5, 0xA8, 0x05, 0xF5, 0xA8, 0x04, 0x75, 0x88, 0x07, 0x75, 0xF8, 0x01, 0x75, 0x00, 0x01, 0x75, 0x00, 0x01, 0x75, 0x00, 0x01, 0x75, 0x00, 0x01, 0x75, 0x00, 0x01, 0x75, 0x00, 0x01, 0x75, 0x00, 0x01, 0x75, 0x00, 0x01, 0x75, 0x00, 0x01, 0x75, 0x00, 0x01, 0x75, 0x00, 0x01, 0x75, 0x00, 0x01, 0x04, 0x00, 0x01, 0xFC };
unsigned char Sci2Card_BuildRetryReceiptLine_data_80400A30[72] = { 0x00, 0x00, 0x00, 0x7F, 0xF8, 0x3F, 0xC0, 0x0C, 0x60, 0x9F, 0xE6, 0xCF, 0x3F, 0xF2, 0x9F, 0x7F, 0xFA, 0xBF, 0x70, 0x3A, 0xB8, 0x77, 0xBA, 0xBB, 0x74, 0xBA, 0xBA, 0x74, 0xBA, 0xBA, 0x74, 0xBA, 0xBA, 0x74, 0xBA, 0xBA, 0x74, 0xBA, 0xBA, 0x74, 0xBA, 0xBA, 0x74, 0xBA, 0xBA, 0x74, 0xBA, 0xBA, 0x74, 0xBA, 0xBA, 0x77, 0xBA, 0xBB, 0x70, 0x3A, 0xB8, 0x7F, 0xFA, 0xBF, 0x3F, 0xF2, 0x9F, 0x9F, 0xE6, 0xCF, 0xC0, 0x0C, 0x60, 0x7F, 0xF8, 0x3F };
unsigned char Sci2Card_BuildRetryReceiptLine_data_80400A78[72] = { 0x00, 0x00, 0x00, 0xFC, 0x00, 0x00, 0x06, 0x00, 0x00, 0xF3, 0x00, 0x00, 0xF9, 0x00, 0x00, 0xFD, 0x1F, 0xF0, 0x1D, 0x30, 0x18, 0xDD, 0x67, 0xCD, 0x5D, 0x4F, 0xE5, 0x5D, 0x5F, 0xF5, 0x5D, 0x5C, 0x75, 0x5D, 0x5D, 0x75, 0x5D, 0x5D, 0x05, 0x5D, 0x5D, 0xFD, 0x5D, 0x5D, 0x01, 0x5D, 0x5D, 0xFD, 0x5D, 0x5D, 0x05, 0xDD, 0x5D, 0x75, 0x1D, 0x5C, 0x75, 0xFD, 0x5F, 0xF5, 0xF9, 0x4F, 0xE5, 0xF3, 0x67, 0xCD, 0x06, 0x30, 0x18, 0xFC, 0x1F, 0xF0 };
unsigned char Sci2Card_BuildRetryReceiptLine_data_80400AC0[72] = { 0x00, 0x07, 0xFF, 0x00, 0x04, 0x01, 0x00, 0x05, 0xFD, 0x00, 0x04, 0x05, 0x00, 0x07, 0xF5, 0x7F, 0xC0, 0x15, 0xC0, 0x60, 0x15, 0x9F, 0x30, 0x15, 0x3F, 0x90, 0x15, 0x7F, 0xD0, 0x11, 0x71, 0xD0, 0x1F, 0x75, 0xD0, 0x00, 0x74, 0x10, 0x00, 0x77, 0xF0, 0x00, 0x74, 0x00, 0x00, 0x77, 0xF0, 0x00, 0x74, 0x10, 0x00, 0x75, 0xD0, 0x00, 0x71, 0xD0, 0x00, 0x7F, 0xD0, 0x00, 0x3F, 0x90, 0x00, 0x9F, 0x30, 0x00, 0xC0, 0x60, 0x00, 0x7F, 0xC0, 0x00 };
unsigned char Sci2Card_BuildRetryReceiptLine_data_80400B08[72] = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x7F, 0x00, 0x00, 0xC0, 0x00, 0x01, 0x9F, 0x00, 0x01, 0x3F, 0x00, 0x01, 0x7F, 0x00, 0x01, 0x71, 0x00, 0x01, 0x75, 0x00, 0x01, 0x74, 0x00, 0x01, 0x77, 0x00, 0x01, 0x74, 0xF8, 0x01, 0x77, 0x88, 0x01, 0x74, 0xA8, 0x01, 0x75, 0xA8, 0x01, 0x71, 0xA8, 0x01, 0x7F, 0xA8, 0x01, 0x3F, 0xAF, 0xE1, 0x9F, 0xA0, 0x20, 0xC0, 0xBF, 0xA0, 0x7F, 0x80, 0x20, 0x00, 0xFF, 0xE0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
unsigned char Sci2Card_BuildRetryReceiptLine_data_80400B50[72] = { 0x00, 0x00, 0x00, 0xC7, 0xF0, 0x1F, 0x64, 0x10, 0x30, 0x35, 0xD0, 0x67, 0x95, 0xD0, 0x4F, 0xD5, 0xD0, 0x5F, 0xD5, 0xD0, 0x5C, 0xD5, 0xD0, 0x5D, 0x15, 0xD0, 0x5D, 0xF5, 0xD0, 0x5D, 0x05, 0xD0, 0x5C, 0xF5, 0xD0, 0x5F, 0x15, 0xD0, 0x5F, 0xD5, 0xDF, 0x5F, 0xD5, 0xC1, 0x5C, 0xD5, 0xFD, 0x5D, 0x95, 0xFD, 0x5D, 0x35, 0xFD, 0x5D, 0x64, 0x01, 0x41, 0xC7, 0xFF, 0x7F, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
unsigned char Sci2Card_BuildRetryReceiptLine_data_80400B98[72] = { 0x00, 0x00, 0x00, 0xF0, 0x7F, 0xF1, 0x18, 0xC0, 0x13, 0xCD, 0x9F, 0xD6, 0xE5, 0x3F, 0xD4, 0xF5, 0x7F, 0xD5, 0x75, 0x70, 0x15, 0x75, 0x77, 0xF5, 0x75, 0x70, 0x65, 0x75, 0x7F, 0x35, 0x75, 0x3F, 0x94, 0xF5, 0x9F, 0xD6, 0xF4, 0xC1, 0xD3, 0xF5, 0xFD, 0xD7, 0x75, 0x01, 0xD4, 0x75, 0x7F, 0xD5, 0x75, 0x7F, 0x95, 0x75, 0x7F, 0x35, 0x05, 0x00, 0x64, 0xFD, 0xFF, 0xC7, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
unsigned char Sci2Card_BuildRetryReceiptLine_data_80400BE0[72] = { 0x00, 0x00, 0x00, 0xFF, 0xC0, 0x00, 0x00, 0x40, 0x00, 0x7F, 0x40, 0x00, 0xFF, 0x40, 0x00, 0xFF, 0x40, 0x00, 0xC0, 0x40, 0x00, 0xDF, 0xC0, 0x00, 0xC1, 0x80, 0x00, 0xFC, 0xC0, 0x00, 0xFE, 0x40, 0x00, 0x7F, 0x40, 0x1F, 0x07, 0x40, 0x11, 0xF7, 0x40, 0x15, 0x07, 0x40, 0x15, 0xFF, 0x40, 0x15, 0xFE, 0x40, 0x15, 0xFC, 0xC7, 0xF5, 0x01, 0x84, 0x05, 0xFF, 0x05, 0xFD, 0x00, 0x04, 0x01, 0x00, 0x07, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
unsigned char Sci2Card_BuildRetryReceiptLine_data_80400C28[72] = { 0xFF, 0xE0, 0x00, 0x80, 0x21, 0xFD, 0xBF, 0xA3, 0x05, 0xA0, 0x26, 0x75, 0xAF, 0xE4, 0xF5, 0xA8, 0x05, 0xF5, 0xA8, 0x05, 0xF5, 0xA8, 0x05, 0xF5, 0xA8, 0x04, 0x75, 0x88, 0x07, 0x75, 0xF8, 0x01, 0x75, 0x00, 0x01, 0x75, 0x00, 0x01, 0x75, 0x00, 0x01, 0x75, 0x00, 0x01, 0x75, 0x00, 0x01, 0x75, 0x00, 0x01, 0x74, 0x00, 0x01, 0x75, 0x00, 0x01, 0x75, 0x00, 0x01, 0x75, 0x00, 0x01, 0x75, 0x00, 0x01, 0x75, 0x00, 0x01, 0x05, 0x00, 0x01, 0xFD };
unsigned char Sci2Card_BuildRetryReceiptLine_data_80400C70[72] = { 0x00, 0x00, 0x00, 0xFF, 0xFE, 0x3F, 0x00, 0x02, 0x60, 0x7F, 0xFA, 0xCF, 0x7F, 0xFA, 0x9F, 0x7F, 0xFA, 0xBF, 0x78, 0x02, 0xB8, 0x7B, 0xFE, 0xBB, 0x7A, 0x00, 0xBA, 0x7B, 0xF8, 0xBA, 0x78, 0x0C, 0xBA, 0x7F, 0xE6, 0xBA, 0x7F, 0xF2, 0xBA, 0x7F, 0xFA, 0xBA, 0x00, 0x7A, 0xBA, 0xFF, 0x7A, 0xBA, 0x01, 0x7A, 0xBA, 0xFF, 0x7A, 0xBB, 0x00, 0x7A, 0xB8, 0x7F, 0xFA, 0xBF, 0x7F, 0xF2, 0x9F, 0x7F, 0xE6, 0xCF, 0x00, 0x0C, 0x60, 0xFF, 0xF8, 0x3F };
unsigned char Sci2Card_BuildRetryReceiptLine_data_80400CB8[72] = { 0x00, 0x00, 0x00, 0xFC, 0x00, 0x00, 0x06, 0x00, 0x00, 0xF3, 0x00, 0x00, 0xF9, 0x00, 0x00, 0xFD, 0x1F, 0xF0, 0x1D, 0x30, 0x18, 0xDD, 0x67, 0xCD, 0x5D, 0x4F, 0xE5, 0x5D, 0x5F, 0xF5, 0x5D, 0x5C, 0x75, 0x5D, 0x5D, 0x75, 0x5D, 0x5D, 0x05, 0x5D, 0x5D, 0xFD, 0x5D, 0x5D, 0x01, 0x5D, 0x5D, 0xFD, 0x5D, 0x5D, 0x05, 0xDD, 0x5D, 0x75, 0x1D, 0x5C, 0x75, 0xFD, 0x5F, 0xF5, 0xF9, 0x4F, 0xE5, 0xF3, 0x67, 0xCD, 0x06, 0x30, 0x18, 0xFC, 0x1F, 0xF0 };
unsigned char Sci2Card_BuildRetryReceiptLine_data_80400D00[72] = { 0x00, 0x07, 0xFF, 0x00, 0x04, 0x01, 0x00, 0x05, 0xFD, 0x00, 0x04, 0x05, 0x00, 0x07, 0xF5, 0x7F, 0xC0, 0x15, 0xC0, 0x60, 0x15, 0x9F, 0x30, 0x15, 0x3F, 0x90, 0x15, 0x7F, 0xD0, 0x11, 0x71, 0xD0, 0x1F, 0x75, 0xD0, 0x00, 0x74, 0x10, 0x00, 0x77, 0xF0, 0x00, 0x74, 0x00, 0x00, 0x77, 0xF0, 0x00, 0x74, 0x10, 0x00, 0x75, 0xD0, 0x00, 0x71, 0xD0, 0x00, 0x7F, 0xD0, 0x00, 0x3F, 0x90, 0x00, 0x9F, 0x30, 0x00, 0xC0, 0x60, 0x00, 0x7F, 0xC0, 0x00 };
unsigned char Sci2Card_BuildRetryReceiptLine_data_80400D48[72] = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x7F, 0x00, 0x00, 0xC0, 0x00, 0x01, 0x9F, 0x00, 0x01, 0x3F, 0x00, 0x01, 0x7F, 0x00, 0x01, 0x71, 0x00, 0x01, 0x75, 0x00, 0x01, 0x74, 0x00, 0x01, 0x77, 0x00, 0x01, 0x74, 0xF8, 0x01, 0x77, 0x88, 0x01, 0x74, 0xA8, 0x01, 0x75, 0xA8, 0x01, 0x71, 0xA8, 0x01, 0x7F, 0xA8, 0x01, 0x3F, 0xAF, 0xE1, 0x9F, 0xA0, 0x20, 0xC0, 0xBF, 0xA0, 0x7F, 0x80, 0x20, 0x00, 0xFF, 0xE0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
unsigned char Sci2Card_BuildRetryReceiptLine_data_80400D90[72] = { 0x00, 0x00, 0x00, 0xC7, 0xF0, 0x1F, 0x64, 0x10, 0x30, 0x35, 0xD0, 0x67, 0x95, 0xD0, 0x4F, 0xD5, 0xD0, 0x5F, 0xD5, 0xD0, 0x5C, 0xD5, 0xD0, 0x5D, 0x15, 0xD0, 0x5D, 0xF5, 0xD0, 0x5D, 0x05, 0xD0, 0x5C, 0xF5, 0xD0, 0x5F, 0x15, 0xD0, 0x5F, 0xD5, 0xDF, 0x5F, 0xD5, 0xC1, 0x5C, 0xD5, 0xFD, 0x5D, 0x95, 0xFD, 0x5D, 0x35, 0xFD, 0x5D, 0x64, 0x01, 0x41, 0xC7, 0xFF, 0x7F, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
unsigned char Sci2Card_BuildRetryReceiptLine_data_80400DD8[72] = { 0x00, 0x00, 0x00, 0xF0, 0x7F, 0xF1, 0x18, 0xC0, 0x13, 0xCD, 0x9F, 0xD6, 0xE5, 0x3F, 0xD4, 0xF5, 0x7F, 0xD5, 0x75, 0x70, 0x15, 0x75, 0x77, 0xF5, 0x75, 0x70, 0x65, 0x75, 0x7F, 0x35, 0x75, 0x3F, 0x94, 0xF5, 0x9F, 0xD6, 0xF4, 0xC1, 0xD3, 0xF5, 0xFD, 0xD7, 0x75, 0x01, 0xD4, 0x75, 0x7F, 0xD5, 0x75, 0x7F, 0x95, 0x75, 0x7F, 0x35, 0x05, 0x00, 0x64, 0xFD, 0xFF, 0xC7, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
unsigned char Sci2Card_BuildRetryReceiptLine_data_80400E20[72] = { 0x00, 0x00, 0x00, 0xFF, 0xC0, 0x00, 0x00, 0x40, 0x00, 0x7F, 0x40, 0x00, 0xFF, 0x40, 0x00, 0xFF, 0x40, 0x00, 0xC0, 0x40, 0x00, 0xDF, 0xC0, 0x00, 0xC1, 0x80, 0x00, 0xFC, 0xC0, 0x00, 0xFE, 0x40, 0x00, 0x7F, 0x40, 0x1F, 0x07, 0x40, 0x11, 0xF7, 0x40, 0x15, 0x07, 0x40, 0x15, 0xFF, 0x40, 0x15, 0xFE, 0x40, 0x15, 0xFC, 0xC7, 0xF5, 0x01, 0x84, 0x05, 0xFF, 0x05, 0xFD, 0x00, 0x04, 0x01, 0x00, 0x07, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
unsigned char Sci2Card_BuildRetryReceiptLine_data_80400E68[72] = { 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xF3, 0x80, 0x1F, 0xF3, 0x80, 0x1F, 0xE3, 0xFF, 0x9F, 0xE7, 0xFF, 0x9F, 0xC7, 0xFF, 0x9F, 0x8C, 0xFF, 0x9F, 0x1C, 0xFF, 0x9E, 0x1F, 0xFF, 0x9C, 0x1F, 0xFF, 0x98, 0x9F, 0xFF, 0x91, 0x9F, 0xFF, 0x93, 0x9F, 0xFF, 0x97, 0x9F, 0xFF, 0x9F, 0x9F, 0xFF, 0x9F, 0x9F, 0xFF, 0x9F, 0x9F, 0xFF, 0x9F, 0x9F, 0xFF, 0x9F, 0x9F, 0x80, 0x1F, 0x9E, 0x80, 0x1F, 0x9E, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF };
unsigned char Sci2Card_BuildRetryReceiptLine_data_80400EB0[72] = { 0xFF, 0xFF, 0xFF, 0xFF, 0xFC, 0xE7, 0xFF, 0xFC, 0xE7, 0xFF, 0xFC, 0xE7, 0xFF, 0xC0, 0x20, 0xFE, 0x40, 0x20, 0xFE, 0x78, 0x67, 0x1E, 0x78, 0x67, 0x06, 0x70, 0x27, 0x86, 0x70, 0x27, 0xFE, 0x70, 0x9F, 0xFE, 0x70, 0x99, 0xFE, 0x64, 0x99, 0xFE, 0x64, 0xC9, 0xFE, 0x64, 0xC9, 0xFE, 0x64, 0xF8, 0xFE, 0x64, 0xF8, 0xFC, 0x44, 0xFC, 0xF8, 0xCC, 0xFC, 0xF1, 0xCC, 0xF8, 0x03, 0xCC, 0xE1, 0x07, 0xCC, 0xE3, 0xFF, 0xFC, 0xE7, 0xFF, 0xFF, 0xFF };
unsigned char Sci2Card_BuildRetryReceiptLine_data_80400EF8[72] = { 0xFF, 0xFF, 0xFF, 0xF9, 0x24, 0xFF, 0xF9, 0x24, 0xFF, 0xF9, 0x24, 0xFF, 0x0F, 0x3C, 0x01, 0x00, 0x00, 0x01, 0x30, 0x00, 0xE7, 0x3F, 0x3C, 0xE7, 0x39, 0x24, 0xE7, 0x39, 0x24, 0xE7, 0x39, 0x27, 0xE7, 0x3F, 0xFF, 0x27, 0x3C, 0xFF, 0x27, 0x30, 0x01, 0x27, 0x30, 0x01, 0x27, 0x3C, 0xE7, 0x07, 0x3C, 0xE7, 0x07, 0x7C, 0xE7, 0x8F, 0x3C, 0x47, 0x87, 0x1E, 0x0F, 0x03, 0x8F, 0x0C, 0x31, 0xCC, 0x00, 0x79, 0xEC, 0x60, 0xFD, 0xFF, 0xFF, 0xFF };
unsigned char Sci2Card_BuildRetryReceiptLine_data_80400F40[72] = { 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFC, 0x3F, 0xFC, 0xF1, 0x8F, 0xF1, 0xE7, 0xE7, 0xE7, 0xCF, 0xF3, 0xCF, 0xCF, 0xF1, 0xCF, 0x8F, 0xF1, 0x8F, 0x8F, 0xFF, 0x8F, 0x8F, 0xFF, 0x8F, 0x8F, 0xFF, 0x8F, 0x8F, 0xFF, 0x8F, 0x8F, 0xFF, 0x8F, 0x8F, 0xFF, 0x8F, 0x8F, 0xFF, 0x8F, 0x8F, 0xF1, 0x8F, 0x8F, 0xF1, 0x8F, 0xCF, 0xF3, 0xCF, 0xCF, 0xF3, 0xCF, 0xE7, 0xE7, 0xE7, 0xF1, 0x8F, 0xF1, 0xFC, 0x3F, 0xFC, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF };
unsigned char Sci2Card_BuildRetryReceiptLine_data_80400F88[72] = { 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0x3F, 0xC7, 0x1F, 0x8F, 0xC7, 0x0F, 0xE7, 0xC7, 0x07, 0xF3, 0xC7, 0x07, 0xF3, 0xC7, 0x13, 0xF1, 0xC7, 0x13, 0xF1, 0xC7, 0x19, 0xF1, 0xC7, 0x19, 0xF1, 0xC7, 0x1C, 0xF1, 0xC7, 0x1C, 0xF1, 0xC7, 0x1E, 0xF1, 0xC7, 0x1E, 0xF1, 0xC7, 0x1F, 0xF1, 0xC7, 0x1F, 0xF1, 0xC7, 0x1F, 0xF3, 0xC7, 0x1F, 0xF3, 0xC7, 0x1F, 0xE7, 0xC7, 0x1F, 0x8F, 0xC7, 0x1F, 0x3F, 0xC7, 0x1F, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF };
unsigned char Sci2Card_BuildRetryReceiptLine_data_80400FD0[72] = { 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xF1, 0xF8, 0x1F, 0xF1, 0xE3, 0xC7, 0xF1, 0xCF, 0xF3, 0xF1, 0x8F, 0xF1, 0xF1, 0x8F, 0xF1, 0xF1, 0x8F, 0xF1, 0xF1, 0x8F, 0xFF, 0xF1, 0xC7, 0xFF, 0xF1, 0xE0, 0xFF, 0xF1, 0xFC, 0x3F, 0x71, 0xFF, 0x8F, 0x71, 0xFF, 0xE3, 0x31, 0xFF, 0xF1, 0x31, 0x8F, 0xF1, 0x91, 0x8F, 0xF1, 0x81, 0x8F, 0xF1, 0xC1, 0xCF, 0xF1, 0xC1, 0xCF, 0xF3, 0xE1, 0xE3, 0xC7, 0xF1, 0xF8, 0x1F, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF };
void * CardPrintJob_GetFontPagePayload_data_80401018[64] = { 0, (void *)&Sci2Card_BuildRetryReceiptLine_data_803FFEA8, (void *)&Sci2Card_BuildRetryReceiptLine_data_803FFEF0, (void *)&Sci2Card_BuildRetryReceiptLine_data_803FFF38, (void *)&Sci2Card_BuildRetryReceiptLine_data_803FFF80, (void *)&Sci2Card_BuildRetryReceiptLine_data_803FFFC8, (void *)&Sci2Card_BuildRetryReceiptLine_data_80400010, (void *)&Sci2Card_BuildRetryReceiptLine_data_80400058, (void *)&Sci2Card_BuildRetryReceiptLine_data_804000A0, (void *)&Sci2Card_BuildRetryReceiptLine_data_804000E8, (void *)&Sci2Card_BuildRetryReceiptLine_data_80400130, (void *)&Sci2Card_BuildRetryReceiptLine_data_80400178, (void *)&Sci2Card_BuildRetryReceiptLine_data_804001C0, (void *)&Sci2Card_BuildRetryReceiptLine_data_80400208, (void *)&Sci2Card_BuildRetryReceiptLine_data_80400250, (void *)&Sci2Card_BuildRetryReceiptLine_data_80400298, (void *)&Sci2Card_BuildRetryReceiptLine_data_804002E0, (void *)&Sci2Card_BuildRetryReceiptLine_data_80400328, (void *)&Sci2Card_BuildRetryReceiptLine_data_80400370, (void *)&Sci2Card_BuildRetryReceiptLine_data_804003B8, (void *)&Sci2Card_BuildRetryReceiptLine_data_80400400, (void *)&Sci2Card_BuildRetryReceiptLine_data_80400448, (void *)&Sci2Card_BuildRetryReceiptLine_data_80400490, (void *)&Sci2Card_BuildRetryReceiptLine_data_804004D8, (void *)&Sci2Card_BuildRetryReceiptLine_data_80400520, (void *)&Sci2Card_BuildRetryReceiptLine_data_80400568, (void *)&Sci2Card_BuildRetryReceiptLine_data_804005B0, (void *)&Sci2Card_BuildRetryReceiptLine_data_804005F8, (void *)&Sci2Card_BuildRetryReceiptLine_data_80400640, (void *)&Sci2Card_BuildRetryReceiptLine_data_80400688, (void *)&Sci2Card_BuildRetryReceiptLine_data_804006D0, (void *)&Sci2Card_BuildRetryReceiptLine_data_80400718, (void *)&Sci2Card_BuildRetryReceiptLine_data_80400760, (void *)&Sci2Card_BuildRetryReceiptLine_data_804007A8, (void *)&Sci2Card_BuildRetryReceiptLine_data_804007F0, (void *)&Sci2Card_BuildRetryReceiptLine_data_80400838, (void *)&Sci2Card_BuildRetryReceiptLine_data_80400880, (void *)&Sci2Card_BuildRetryReceiptLine_data_804008C8, (void *)&Sci2Card_BuildRetryReceiptLine_data_80400910, (void *)&Sci2Card_BuildRetryReceiptLine_data_80400958, (void *)&Sci2Card_BuildRetryReceiptLine_data_804009A0, (void *)&Sci2Card_BuildRetryReceiptLine_data_804009E8, (void *)&Sci2Card_BuildRetryReceiptLine_data_80400A30, (void *)&Sci2Card_BuildRetryReceiptLine_data_80400A78, (void *)&Sci2Card_BuildRetryReceiptLine_data_80400AC0, (void *)&Sci2Card_BuildRetryReceiptLine_data_80400B08, (void *)&Sci2Card_BuildRetryReceiptLine_data_80400B50, (void *)&Sci2Card_BuildRetryReceiptLine_data_80400B98, (void *)&Sci2Card_BuildRetryReceiptLine_data_80400BE0, (void *)&Sci2Card_BuildRetryReceiptLine_data_80400C28, (void *)&Sci2Card_BuildRetryReceiptLine_data_80400C70, (void *)&Sci2Card_BuildRetryReceiptLine_data_80400CB8, (void *)&Sci2Card_BuildRetryReceiptLine_data_80400D00, (void *)&Sci2Card_BuildRetryReceiptLine_data_80400D48, (void *)&Sci2Card_BuildRetryReceiptLine_data_80400D90, (void *)&Sci2Card_BuildRetryReceiptLine_data_80400DD8, (void *)&Sci2Card_BuildRetryReceiptLine_data_80400E20, (void *)&Sci2Card_BuildRetryReceiptLine_data_80400E68, (void *)&Sci2Card_BuildRetryReceiptLine_data_80400EB0, (void *)&Sci2Card_BuildRetryReceiptLine_data_80400EF8, (void *)&Sci2Card_BuildRetryReceiptLine_data_80400F40, (void *)&Sci2Card_BuildRetryReceiptLine_data_80400F88, (void *)&Sci2Card_BuildRetryReceiptLine_data_80400FD0, 0 };

#pragma force_active reset

char *Sci2Card_GetReceiptStringEntry(int index)
{
return (*(char (*)[24][0xD])&Sci2Card_GetReceiptStringEntry_rodata_80318138)[index];
}
void *CardPrintJob_GetFontPagePayload(int page)
{
page++;
if (page >= 0x3F) {
return 0;
}
return CardPrintJob_GetFontPagePayload_data_80401018[page];
}
#pragma use_lmw_stmw reset
#pragma exceptions reset

C_REGION_END
