#include "game/types/text_word.h"
#include "game/types/c_region.h"
/* PlayerData is a C++ struct: its copies are member by member. */
#pragma cplusplus on
#include "game/types/PlayerData.h"
#pragma cplusplus reset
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

/* ItemGet receipt tables (.data 0x803FFDF0): defined before the first function so they precede the switch tables. */
extern const char lbl_806D35D4[3];
extern const char lbl_806D35E4[4];
extern const char lbl_806D3594[];
extern const char lbl_806D3598[];
extern const char lbl_806D359C[];
extern const char lbl_806D35A0[];
extern const char lbl_806D35A4[];
extern const char lbl_806D35A8[];
extern const char lbl_806D35AC[];
extern const char lbl_806D35B0[];
extern const char lbl_806D35B4[];
extern const char lbl_806D35B8[];
extern const char *lbl_803FFDF0_p19[10] = {
lbl_806D3594, lbl_806D3598, lbl_806D359C, lbl_806D35A0, lbl_806D35A4, lbl_806D35A8, lbl_806D35AC, lbl_806D35B0, lbl_806D35B4, lbl_806D35B8
};
static const char *receiptEnglish[8] = {
(*(const char (*)[])&Sci2Card_BuildRetryReceiptLine_rodata_80317F3C), (*(const char (*)[])&Sci2Card_BuildRetryReceiptLine_rodata_80317F58), (*(const char (*)[])&Sci2Card_BuildRetryReceiptLine_rodata_80317F74), (*(const char (*)[])&Sci2Card_BuildRetryReceiptLine_rodata_80317F90), (*(const char (*)[])&Sci2Card_BuildRetryReceiptLine_rodata_80317FAC), (*(const char (*)[])&Sci2Card_BuildRetryReceiptLine_rodata_80317FC8), (*(const char (*)[])&Sci2Card_BuildRetryReceiptLine_rodata_80317FE4), (*(const char (*)[])&Sci2Card_BuildRetryReceiptLine_rodata_80318000)
};
static const char *receiptJapanese[8] = {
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
extern int g_cardPrintErrorCode;
extern int lbl_806CF0DC;
extern int lbl_806CF0E0;
extern int g_cardCmdRetriesLeft;
extern int lbl_806CF0E8;
extern int lbl_806CF0EC;
extern int g_cardUnpackStatus;
extern int lbl_806D1218;
extern unsigned char lbl_806D121C;
extern unsigned char lbl_806D1228;
extern unsigned char lbl_806D1229;
extern unsigned char g_cardCmdBusy;
extern unsigned char g_cardReceiptRetry;
extern int lbl_806D123C;
extern PlayerData g_playerData;
static inline void Sci2Card_SetFailCode(void)
{
void *card = Sci2Card_Singleton_Get();
unsigned char status1;
unsigned char status2;
unsigned char status3;
g_cardPrintErrorCode = 0;
if (Sci2Card_IsStatus3Five(card) == 1) {
g_cardPrintErrorCode = 2;
}
if (Sci2Card_IsRetryExhausted(card) == 1) {
g_cardPrintErrorCode = 101;
}
if (Sci2Card_IsStatus2Two(card) == 1) {
g_cardPrintErrorCode = 102;
}
if (Sci2Card_IsStatus2One(card) == 1) {
g_cardPrintErrorCode = 103;
}
if (Sci2Card_IsStatus2Three(card) == 1) {
g_cardPrintErrorCode = 104;
}
if (Sci2Card_IsStatus2Five(card) == 1) {
g_cardPrintErrorCode = 105;
}
if (Sci2Card_IsStatus2A(card) == 1) {
g_cardPrintErrorCode = 106;
}
if (g_cardPrintErrorCode == 0) {
Sci2Card_GetResponseStatus(card, &status1, &status2, &status3);
if (status3 == 50) {
g_cardPrintErrorCode = 100;
} else {
g_cardPrintErrorCode = 1;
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
if (g_cardReceiptRetry == 0) {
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
g_cardCmdBusy = 0;
g_cardPrintErrorCode = 1;
g_cardReceiptRetry = 0;
return 1;
}
Receipt_BuildLine(line);
return 0;
}
static inline unsigned char Receipt_StartFlow(int mode, unsigned char header, unsigned char retry)
{
g_cardReceiptRetry = retry;
if (!ServiceLatch_CheckTriggered()) {
g_cardCmdBusy = 1;
lbl_806D121C = 0;
g_cardCmdRetriesLeft = 5;
g_cardPrintErrorCode = 1;
return 1;
}
lbl_806CF0EC = mode;
g_cardPrintErrorCode = 0;
g_cardCmdBusy = 1;
lbl_806D121C = 0;
g_cardCmdRetriesLeft = 5;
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
g_cardPrintErrorCode = 1;
return 1;
}
if (g_cardPrintErrorCode != 0) {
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
g_cardCmdBusy = 0;
g_cardPrintErrorCode = 1;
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

extern const char *Sci2Card_BuildRetryReceiptLine_data_803FFDF0[26];
extern void *g_rankLog;
extern const char lbl_806D3580_p1[3], lbl_806D35BC[2], lbl_806D35C0[4];
extern const char lbl_806D35C4[3], lbl_806D35C8[7], lbl_806D35D0[4];
extern const char lbl_806D35D4[3], lbl_806D35D8[4], lbl_806D35DC[5];
extern const char lbl_806D35E4[4], lbl_806D35E8[5];

extern const float lbl_806D35F0;
extern unsigned char Sci2Card_SendCmdLedSet_p1(void *, unsigned char, unsigned char);
extern unsigned char Sci2Card_SendCmdRegister_p1(void *, char *, unsigned char, unsigned char, unsigned char);
extern char *Sci2Card_GetReceiptStringEntry(int);
extern int GetCoinMilage(PlayerData *);
extern char *get_title_name_global(void *);
extern char *Sci2Card_BuildItemGetReceiptLine(void);
extern void Sci2Card_PopulateRankRowByMode(int *, unsigned char *, unsigned char *);
extern void fn_8018CC64(void);
extern char *fn_8018B2E4(void);
extern char *fn_8018B300(void);
extern void fn_8018B31C(PlayerData *, int, int, int, int, int, int, int, int, int, int, int, float);
static inline void *Receipt_TitleTracker(void)
{
void *tracker = g_rankLog;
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
int wins = g_playerData.wins;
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
sprintf(output, Sci2Card_BuildScoreReceiptLine_rodata_80317DB0[line].format, &g_playerData);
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
if (g_playerData.update == 0) title = lbl_806D35E4;
else title = Sci2Card_BuildRetryReceiptLine_data_806CF0F0[isJapanese()];
sprintf(row, Sci2Card_BuildScoreReceiptLine_rodata_80317DB0[line].format, title);
}
strcat(output, row);
strcat(output, lbl_806D35BC);
line++;
case 3:
memset(row, 0, sizeof(row));
if (lbl_806D123C == line) highlight = 1;
sprintf(row, Sci2Card_BuildScoreReceiptLine_rodata_80317DB0[line].format, GetCoinMilage(&g_playerData));
strcat(output, row);
strcat(output, lbl_806D35BC);
line++;
case 4:
if (g_playerData.wins != 0) {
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
PlayerData *player;
char *record;
memset(row, 0, sizeof(row));
if (lbl_806D123C == line) highlight = 1;
player = &g_playerData;
fn_8018CC64();
record = fn_8018B2E4();
if (record == 0) {
fn_8018B31C(player, player->character, player->kart, player->ccClass,
player->cup, player->longRound, player->reverse, GetCoinMilage(player),
player->title, player->titleParam, player->titleName, 0, player->raceTime / lbl_806D35F0);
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
unsigned char Sci2Card_PrintReceipt_PollState(void);
unsigned char Sci2Card_PrintReceipt_StartFlow(int mode, unsigned char header, unsigned char retry);
extern int g_cardReceiptMode;
extern int g_cardReceiptLine;
extern unsigned char g_cardCmdResult;
static inline void Sci2Card_SetFailCode_p2(void)
{
void *card = Sci2Card_Singleton_Get();
unsigned char status1;
unsigned char status2;
unsigned char status3;
g_cardPrintErrorCode = 0;
if (Sci2Card_IsStatus3Five(card) == 1) {
g_cardPrintErrorCode = 2;
}
if (Sci2Card_IsRetryExhausted(card) == 1) {
g_cardPrintErrorCode = 101;
}
if (Sci2Card_IsStatus2Two(card) == 1) {
g_cardPrintErrorCode = 102;
}
if (Sci2Card_IsStatus2One(card) == 1) {
g_cardPrintErrorCode = 103;
}
if (Sci2Card_IsStatus2Three(card) == 1) {
g_cardPrintErrorCode = 104;
}
if (Sci2Card_IsStatus2Five(card) == 1) {
g_cardPrintErrorCode = 105;
}
if (Sci2Card_IsStatus2A(card) == 1) {
g_cardPrintErrorCode = 106;
}
if (g_cardPrintErrorCode == 0) {
Sci2Card_GetResponseStatus(card, &status1, &status2, &status3);
if (status3 == 50) {
g_cardPrintErrorCode = 100;
} else {
g_cardPrintErrorCode = 1;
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
if (g_cardReceiptRetry == 0) {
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
g_cardCmdBusy = 0;
g_cardPrintErrorCode = 1;
g_cardReceiptRetry = 0;
return 1;
}
Receipt_BuildLine_p2(line);
return 0;
}


extern void *card_pack(void *source, void *destination, int mode);
extern unsigned char card_send_track_data(void *card, void *data, int size, int flags);
extern unsigned char card_eject(void *card);
extern unsigned char card_eject_state_machine(void);
extern int g_cardCmdSubStep;
extern int g_cardRwSubState;
extern int g_cardCmdStep;
extern unsigned char g_cardEjected;
extern unsigned char lbl_806CF0D4;
extern unsigned char Sci2Card_BuildRetryReceiptLine_bss_805AC55C[];
unsigned char Sci2Card_WriteTrackData_PollState(void)
{
void *card;
if (!ServiceLatch_CheckTriggered()) {
g_cardPrintErrorCode = 1;
return 1;
}
if (g_cardPrintErrorCode != 0) {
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
g_cardCmdBusy = 0;
g_cardPrintErrorCode = 1;
g_cardReceiptRetry = 0;
return 1;
}
return 0;
}
unsigned char Sci2Card_WriteTrackData_StartFlow(void)
{
g_cardPrintErrorCode = 0;
g_cardCmdBusy = 1;
g_cardCmdResult = 0;
g_cardCmdRetriesLeft = 5;
if (!ServiceLatch_CheckTriggered()) {
g_cardPrintErrorCode = 1;
return 1;
}
card_pack(&g_playerData, Sci2Card_BuildRetryReceiptLine_bss_805AC55C, 1);
g_cardCmdResult = card_send_track_data(Sci2Card_Singleton_Get(), Sci2Card_BuildRetryReceiptLine_bss_805AC55C, 0x45, 0);
return 1;
}
static inline unsigned char Eject_IsPending(void)
{
return g_cardEjected != 0;
}
unsigned char Sci2Card_EjectAndFinalize_Step(void)
{
if (!ServiceLatch_CheckTriggered()) {
g_cardPrintErrorCode = 1;
return 1;
}
if (g_cardPrintErrorCode != 0) {
return 1;
}
switch (g_cardCmdStep) {
case 0:
case 1:
case 2:
case 3:
return 0;
case 4:
g_cardCmdSubStep = 2;
g_cardPrintErrorCode = 0;
g_cardCmdBusy = 1;
g_cardCmdResult = 0;
g_cardCmdRetriesLeft = 5;
if (!ServiceLatch_CheckTriggered()) {
g_cardPrintErrorCode = 1;
} else {
g_cardEjected = 0;
g_cardCmdResult = card_eject(Sci2Card_Singleton_Get());
lbl_806CF0D4 = 0;
}
g_cardRwSubState = 1;
g_cardCmdStep++;
case 5:
if (Eject_IsPending() == 1) {
g_cardCmdSubStep = 3;
}
if (card_eject_state_machine() == 1) {
if (g_cardPrintErrorCode != 0 && g_cardPrintErrorCode != 1) {
g_cardCmdStep--;
return 0;
}
lbl_806CF0E8 = 3;
g_cardCmdSubStep = 5;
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
#include "game/types/BackupData.h"
extern BackupData g_backupData;
extern void card_backup(void);

extern int Backup_PublishShadowCopy_Inline(void);

static inline unsigned char CardSM_ReceiptStart(int mode, bool header, unsigned char retry)
{
    g_cardReceiptRetry = retry;
    if (!ServiceLatch_CheckTriggered()) {
        g_cardCmdBusy = 1;
        g_cardCmdResult = 0;
        g_cardCmdRetriesLeft = 5;
        g_cardPrintErrorCode = 1;
        return 1;
    }
    g_cardReceiptMode = mode;
    g_cardPrintErrorCode = 0;
    g_cardCmdBusy = 1;
    g_cardCmdResult = 0;
    g_cardCmdRetriesLeft = 5;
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
        g_cardPrintErrorCode = 1;
        return 1;
    }
    if (g_cardPrintErrorCode != 0) {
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
                g_cardCmdBusy = 0;
                g_cardPrintErrorCode = 1;
                g_cardReceiptRetry = 0;
                return 1;
            }
        }
    }
    return 0;
}

static inline void CardSM_WriteStart(void)
{
    g_cardPrintErrorCode = 0;
    g_cardCmdBusy = 1;
    g_cardCmdResult = 0;
    g_cardCmdRetriesLeft = 5;
    if (!ServiceLatch_CheckTriggered()) {
        g_cardPrintErrorCode = 1;
        return;
    }
    card_pack(&g_playerData, Sci2Card_BuildRetryReceiptLine_bss_805AC55C, 1);
    g_cardCmdResult = card_send_track_data(Sci2Card_Singleton_Get(), Sci2Card_BuildRetryReceiptLine_bss_805AC55C, 0x45, 0);
}

static inline unsigned char CardSM_WritePoll(void)
{
    void *card;

    if (!ServiceLatch_CheckTriggered()) {
        g_cardPrintErrorCode = 1;
        return 1;
    }
    if (g_cardPrintErrorCode != 0) {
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
        g_cardCmdBusy = 0;
        g_cardPrintErrorCode = 1;
        g_cardReceiptRetry = 0;
        return 1;
    }
    return 0;
}

static inline void CardSM_SaveWrittenPlayer(BackupData *backup, PlayerData *player)
{
    player->b1A0 = 0;
    player->update = 0;
    player->playsLeft = 50;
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
        g_cardPrintErrorCode = 1;
        return 1;
    }
    if (g_cardPrintErrorCode != 0) {
        return 1;
    }
    switch (g_cardCmdStep) {
    case 0:
        CardSM_WriteStart();
        g_cardCmdSubStep = 0;
        g_cardCmdStep++;
        /* fall through */
    case 1:
        if (CardSM_WritePoll() != 1) {
            break;
        }
        if (g_cardPrintErrorCode != 1) {
            return 1;
        }
        g_cardCmdSubStep = 1;
        g_cardCmdStep++;
        /* fall through */
    case 2:
        CardSM_ReceiptStart(lbl_806CF0E8, lbl_806CF0D4 != 1, 0);
        g_cardCmdStep++;
        /* fall through */
    case 3:
        if (CardSM_ReceiptPoll() != 1) {
            break;
        }
        if (g_cardPrintErrorCode != 1) {
            return 1;
        }
        {
            BackupData *backup = &g_backupData;
            CardSM_CountReceipt(backup);
            if (lbl_806D1225 == 1) {
                CardSM_SaveWrittenPlayer(backup, &g_playerData);
            }
        }

        lbl_806CF0E8 = 3;
        g_cardCmdSubStep = 5;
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
        g_cardPrintErrorCode = 1;
        return 1;
    }
    if (g_cardPrintErrorCode != 0) {
        return 1;
    }
    switch (g_cardCmdStep) {

    case 0:
        CardSM_WriteStart();
        g_cardCmdSubStep = 0;
        g_cardCmdStep++;
        /* fall through */
    case 1:
        if (CardSM_WritePoll() != 1) {
            break;
        }
        if (g_cardPrintErrorCode != 1) {
            return 1;
        }
        g_cardCmdSubStep = 1;
        g_cardCmdStep++;
        /* fall through */
    case 2:
        CardSM_ReceiptStart(lbl_806CF0E8, lbl_806CF0D4 != 1, 0);
        g_cardCmdStep++;
        /* fall through */
    case 3:
        if (CardSM_ReceiptPoll() != 1) {
            break;
        }
        if (g_cardPrintErrorCode != 1) {
            return 1;
        }
        {
            BackupData *backup = &g_backupData;
            CardSM_CountReceipt(backup);
            if (lbl_806D1225 == 1) {
                CardSM_SaveWrittenPlayer(backup, &g_playerData);
            }
        }

            g_cardCmdSubStep = 2;
        g_cardCmdStep++;
        /* fall through */
    case 4:
        g_cardPrintErrorCode = 0;
        g_cardCmdBusy = 1;
        g_cardCmdResult = 0;
        g_cardCmdRetriesLeft = 5;
        if (!ServiceLatch_CheckTriggered()) {
            g_cardPrintErrorCode = 1;
        } else {
            g_cardEjected = 0;
            g_cardCmdResult = card_eject(Sci2Card_Singleton_Get());
            lbl_806CF0D4 = 0;
        }
        g_cardRwSubState = 1;
        g_cardCmdStep++;
        /* fall through */
    case 5:
        if (Eject_IsPending() == 1) {
            g_cardCmdSubStep = 3;
        }
        if (card_eject_state_machine() == 1) {
            if (g_cardPrintErrorCode != 0 && g_cardPrintErrorCode != 1) {
                g_cardCmdStep--;
                return 0;
            }
            lbl_806CF0E8 = 3;
            g_cardCmdSubStep = 5;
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
extern unsigned char card_rw_state_machine(void);
extern unsigned char card_read_state_machine(void);
extern unsigned char Sci2Card_SendCmdOptions(void *card, unsigned char read,
unsigned char option);
/* The tick stamp class of the card code (its destructor is the shared empty
 * one at 0x8002F978): two of this unit's globals are stopwatches, so the
 * unit has a static initializer that registers them for destruction. */
C_REGION_END
#pragma cplusplus on
class Stopwatch {
public:
    Stopwatch() {}
    ~Stopwatch(); /* inline and empty (StrPcbLifetimePrivate.h); only declared here so that this unit emits no second copy with its own exception table entry */
    void Start() { m_start = OSGetTick(); }
    unsigned int m_start;
};
#pragma cplusplus reset
C_REGION_BEGIN
extern struct Stopwatch g_cardSaveStartTick;
unsigned char card_rw_kick_state_machine(void)
{
if (lbl_806D1228 == 1) {
return 0;
}
g_cardSaveStartTick.m_start = OSGetTick();
g_cardPrintErrorCode = 0;
g_cardCmdBusy = 1;
g_cardCmdResult = 0;
g_cardCmdRetriesLeft = 5;
if (!ServiceLatch_CheckTriggered()) {
g_cardPrintErrorCode = 1;
return 1;
}
g_cardEjected = 0;
g_cardCmdStep = 0;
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
if (g_cardPrintErrorCode == 1 && g_cardUnpackStatus != 5) {
lbl_806CF0DC = 0;
}
return 1;
}
return 0;
}
unsigned char card_send_read_cmd_init(void)
{
g_cardPrintErrorCode = 0;
g_cardCmdBusy = 1;
g_cardCmdResult = 0;
g_cardCmdRetriesLeft = 5;
if (!ServiceLatch_CheckTriggered()) {
g_cardPrintErrorCode = 1;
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
extern unsigned char Sci2Card_IsIdleOrExhausted(void *);
extern void Sci2Card_IsRetryExhausted_p6();
extern void Sci2Card_IsStatus2A_p6();
extern void Sci2Card_IsStatus2Five_p6();
extern void Sci2Card_IsStatus2One_p6();
extern void Sci2Card_IsStatus2Three_p6();
extern void Sci2Card_IsStatus2Two_p6();
extern void Sci2Card_IsStatus3Five_p6();
extern unsigned char Sci2Card_IsStatusOkNonTerm(void *);
extern void Sci2Card_SendCmdOptions_p6();
extern void Sci2Card_Singleton_Get_p6();
extern void ServiceLatch_CheckTriggered_p6();
extern void __copy();
extern void card_backup();
extern void fn_801D4FF4_p6();
extern unsigned int lbl_806D1210_p6;
extern unsigned int lbl_806D1214_p6;
extern unsigned int lbl_806D121C_p6;
extern unsigned int lbl_806D1224_p6;
extern unsigned int lbl_806D122A_p6;
extern unsigned int lbl_806D122B_p6;
extern unsigned int lbl_80598A60_p6[];
extern unsigned int lbl_805AC55C[];
extern unsigned int lbl_805D275C[];
#pragma push
#pragma cplusplus on
#pragma exceptions on
#pragma use_lmw_stmw on
#pragma inline_max_size(10000)
extern "C" {
extern unsigned char lbl_806D1224;
extern PlayerData SetCourseParams_bss_805D275C;
extern void Sci2Card_GetResponsePayload(void *card, void *payload);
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
struct CardPackedWords {
    unsigned int word1BA, word1BE, word1C2, word1C6, word1CA, word1CE;
};
#pragma pack(pop)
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
        g_cardPrintErrorCode = 1;
        return 1;
    }
    if (g_cardPrintErrorCode != 0) {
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
            if (PlayerData_LoadFromCard(&g_playerData_p23, Sci2Card_BuildRetryReceiptLine_bss_805AC55C, 1) == 1) {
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
                    g_cardUnpackStatus = 2;
                    g_cardCmdBusy = 0;
                    g_cardPrintErrorCode = 1;
                    g_cardReceiptRetry = 0;
                    CardSM_Snapshot();
                } else {
                    g_cardCmdBusy = 0;
                    g_cardPrintErrorCode = 3;
                    g_cardReceiptRetry = 0;
                    if (g_playerData_p23.byte199 == 1) {
                        g_playerData_p23.byte198 = 0;
                        g_cardUnpackStatus = 6;
                    } else {
                        g_cardUnpackStatus = 5;
                        CardSM_Snapshot();
                    }
                }
            } else {
                PlayerData_ResetForFlow();
                g_cardCmdBusy = 0;
                g_cardPrintErrorCode = 4;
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
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/CardReadCommandUnused.c (0x80098320) ==== */
#pragma exceptions on
#pragma use_lmw_stmw off
extern unsigned char Sci2Card_SendCmdOptions(void *card, unsigned char read,
unsigned char option);
unsigned char card_send_read_cmd_init_dup_unused(void)
{
g_cardPrintErrorCode = 0;
g_cardCmdBusy = 1;
g_cardCmdResult = 0;
g_cardCmdRetriesLeft = 5;
if (!ServiceLatch_CheckTriggered()) {
g_cardPrintErrorCode = 1;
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
unsigned int card_is_ejected(void) {
return g_cardEjected != 0;
}
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/CardPingCommand.c (0x800983a0) ==== */
#pragma exceptions on
#pragma use_lmw_stmw off
extern unsigned char Sci2Card_SendCmdPing(void *card);
extern unsigned char Sci2Card_GetResponseStatus_p9(void *card,
unsigned char *status1,
unsigned char *status2,
unsigned char *status3);
extern unsigned char Sci2Card_BuildRetryReceiptLine_bss_806D1237;
static inline unsigned char CardPing_Begin(void)
{
g_cardPrintErrorCode = 0;
g_cardCmdBusy = 1;
g_cardCmdResult = 0;
g_cardCmdRetriesLeft = 5;
if (!ServiceLatch_CheckTriggered()) {
g_cardPrintErrorCode = 1;
return 1;
}
if (lbl_806D1224 == 1) {
return 1;
}
g_cardCmdStep = 0;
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
g_cardPrintErrorCode = 1;
lbl_806D1224 = 0;
return 1;
}
if (g_cardPrintErrorCode != 0) {
return 1;
}
card = Sci2Card_Singleton_Get();
if (g_cardCmdResult == 0) {
g_cardCmdResult = CardPing_Begin();
}
if (Sci2Card_IsIdleOrExhausted(card) == 1) {
if (!Sci2Card_IsStatusOkNonTerm(card)) {
card = Sci2Card_Singleton_Get();
g_cardPrintErrorCode = 0;
if (Sci2Card_IsStatus3Five(card) == 1) {
g_cardPrintErrorCode = 2;
}
if (Sci2Card_IsRetryExhausted(card) == 1) {
g_cardPrintErrorCode = 101;
}
if (Sci2Card_IsStatus2Two(card) == 1) {
g_cardPrintErrorCode = 102;
}
if (Sci2Card_IsStatus2One(card) == 1) {
g_cardPrintErrorCode = 103;
}
if (Sci2Card_IsStatus2Three(card) == 1) {
g_cardPrintErrorCode = 104;
}
if (Sci2Card_IsStatus2Five(card) == 1) {
g_cardPrintErrorCode = 105;
}
if (Sci2Card_IsStatus2A(card) == 1) {
g_cardPrintErrorCode = 106;
}
if (g_cardPrintErrorCode == 0) {
Sci2Card_GetResponseStatus_p9(card, &completedStatus1,
&completedStatus2, &completedStatus3);
if (completedStatus3 == 0x32) {
g_cardPrintErrorCode = 100;
} else {
g_cardPrintErrorCode = 1;
}
}
if (g_cardPrintErrorCode == 100) {
Sci2Card_BuildRetryReceiptLine_bss_806D1237 = 0;
}
return 1;
}
Sci2Card_BuildRetryReceiptLine_bss_806D1237 = 0;
g_cardCmdBusy = 0;
g_cardPrintErrorCode = 1;
g_cardReceiptRetry = 0;
return 1;
}
if (!Sci2Card_IsStatusOkNonTerm(card)) {
card = Sci2Card_Singleton_Get();
g_cardPrintErrorCode = 0;
if (Sci2Card_IsStatus3Five(card) == 1) {
g_cardPrintErrorCode = 2;
}
if (Sci2Card_IsRetryExhausted(card) == 1) {
g_cardPrintErrorCode = 101;
}
if (Sci2Card_IsStatus2Two(card) == 1) {
g_cardPrintErrorCode = 102;
}
if (Sci2Card_IsStatus2One(card) == 1) {
g_cardPrintErrorCode = 103;
}
if (Sci2Card_IsStatus2Three(card) == 1) {
g_cardPrintErrorCode = 104;
}
if (Sci2Card_IsStatus2Five(card) == 1) {
g_cardPrintErrorCode = 105;
}
if (Sci2Card_IsStatus2A(card) == 1) {
g_cardPrintErrorCode = 106;
}
if (g_cardPrintErrorCode == 0) {
Sci2Card_GetResponseStatus_p9(card, &activeStatus1,
&activeStatus2, &activeStatus3);
if (activeStatus3 == 0x32) {
g_cardPrintErrorCode = 100;
} else {
g_cardPrintErrorCode = 1;
}
}
}
return 0;
}
unsigned char card_send_ping_cmd_init(void)
{
g_cardPrintErrorCode = 0;
g_cardCmdBusy = 1;
g_cardCmdResult = 0;
g_cardCmdRetriesLeft = 5;
if (!ServiceLatch_CheckTriggered()) {
g_cardPrintErrorCode = 1;
return 1;
}
if (lbl_806D1224 == 1) {
return 1;
}
g_cardCmdStep = 0;
g_cardCmdResult = Sci2Card_SendCmdPing(Sci2Card_Singleton_Get());
return 1;
}
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/card_ping_clear_pending_flag.c (0x80098790) ==== */
#pragma exceptions off
#pragma use_lmw_stmw off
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
extern unsigned char Sci2Card_SendCmdOptions(void *card, unsigned char read,
unsigned char option);
extern unsigned char Sci2Card_ForceFailState(void *card);
extern unsigned char Sci2Card_BuildRetryReceiptLine_bss_806D1238;
extern unsigned char Sci2Card_IsStatusOk02(void *card);
extern unsigned char Sci2Card_IsStatus1OneTwoThree(void *card);
static inline unsigned char CardCleaning_Begin(void)
{
void *card;
Sci2Card_BuildRetryReceiptLine_bss_806D1238 = 1;
if (!ServiceLatch_CheckTriggered()) {
g_cardCmdBusy = 1;
g_cardCmdResult = 0;
g_cardCmdRetriesLeft = 5;
lbl_806D1224 = 0;
g_cardUnpackStatus = 0;
g_cardPrintErrorCode = 1;
return 1;
}
card = Sci2Card_Singleton_Get();
if (Sci2Card_BuildRetryReceiptLine_bss_806D1237 == 0) {
g_cardPrintErrorCode = 0;
g_cardCmdBusy = 1;
g_cardCmdResult = 0;
g_cardCmdResult = Sci2Card_SendCmdOptions(card, 0, 1);
} else {
g_cardPrintErrorCode = 0;
g_cardCmdBusy = 1;
g_cardCmdResult = 0;
g_cardCmdRetriesLeft = 5;
Sci2Card_ForceFailState(card);
}
return 1;
}
unsigned char card_cleaning_state_machine(void)
{
void *card;
if (!ServiceLatch_CheckTriggered()) {
lbl_806D1224 = 0;
g_cardUnpackStatus = 0;
g_cardPrintErrorCode = 1;
Sci2Card_BuildRetryReceiptLine_bss_806D1238 = 0;
return 1;
}
if (g_cardPrintErrorCode != 0) {
return 1;
}
card = Sci2Card_Singleton_Get();
if (g_cardCmdResult == 0) {
g_cardCmdResult = CardCleaning_Begin();
return 0;
}
if (Sci2Card_IsIdleOrExhausted(card) == 1) {
if (Sci2Card_IsStatusOk02(card) == 1) {
g_cardCmdBusy = 0;
g_cardPrintErrorCode = 6;
g_cardReceiptRetry = 0;
if (--g_cardCmdRetriesLeft <= 0) {
g_cardPrintErrorCode = 104;
}
Sci2Card_BuildRetryReceiptLine_bss_806D1237 = 0;
} else if (!Sci2Card_IsStatusOkNonTerm(card)) {
g_cardCmdBusy = 0;
g_cardPrintErrorCode = 6;
g_cardReceiptRetry = 0;
Sci2Card_BuildRetryReceiptLine_bss_806D1237 = 0;
if (--g_cardCmdRetriesLeft <= 0) {
g_cardPrintErrorCode = 104;
}
} else if (Sci2Card_IsStatus1OneTwoThree(card) == 1) {
lbl_806D1224 = 1;
Sci2Card_BuildRetryReceiptLine_bss_806D1237 = 0;
lbl_806CF0D4 = 0;
g_cardCmdBusy = 0;
g_cardPrintErrorCode = 1;
g_cardReceiptRetry = 0;
} else {
Sci2Card_BuildRetryReceiptLine_bss_806D1237 = 1;
g_cardCmdBusy = 0;
g_cardPrintErrorCode = 6;
g_cardReceiptRetry = 0;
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
g_cardCmdBusy = 1;
g_cardCmdResult = 0;
g_cardCmdRetriesLeft = 5;
lbl_806D1224 = 0;
g_cardUnpackStatus = 0;
g_cardPrintErrorCode = 1;
return 1;
}
card = Sci2Card_Singleton_Get();
if (Sci2Card_BuildRetryReceiptLine_bss_806D1237 == 0) {
g_cardPrintErrorCode = 0;
g_cardCmdBusy = 1;
g_cardCmdResult = 0;
g_cardCmdResult = Sci2Card_SendCmdOptions(card, 0, 1);
} else {
g_cardPrintErrorCode = 0;
g_cardCmdBusy = 1;
g_cardCmdResult = 0;
g_cardCmdRetriesLeft = 5;
Sci2Card_ForceFailState(card);
}
return 1;
}
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/CardEjectCommand.c (0x80098a90) ==== */
#pragma exceptions on
#pragma use_lmw_stmw off
extern unsigned int card_eject_p12(int *self);
extern unsigned int Sci2Card_SendCmdSpace(int *self);
extern unsigned char Sci2Card_IsStatus1OneTwoThree_p12(int *self);
extern unsigned char Sci2Card_IsStatus1Zero(int *self);
extern int card_eject_state_machine_data_806CF0F8[2];
static inline unsigned char CardEject_Begin(void)
{
g_cardPrintErrorCode = 0;
g_cardCmdBusy = 1;
g_cardCmdResult = 0;
g_cardCmdRetriesLeft = 5;
if (!ServiceLatch_CheckTriggered()) {
g_cardPrintErrorCode = 1;
return 1;
}
g_cardEjected = 0;
g_cardCmdResult = card_eject_p12((int *)Sci2Card_Singleton_Get());
lbl_806CF0D4 = 0;
return 1;
}
unsigned char card_eject_state_machine(void)
{
int *card;
if (!ServiceLatch_CheckTriggered()) {
g_cardPrintErrorCode = 1;
return 1;
}
if (g_cardPrintErrorCode != 0) {
return 1;
}
card = (int *)Sci2Card_Singleton_Get();
if (g_cardEjected == 0) {
if (g_cardCmdResult == 0) {
g_cardCmdResult = CardEject_Begin();
} else if (Sci2Card_IsIdleOrExhausted(card) == 1) {
if (!Sci2Card_IsStatusOkNonTerm(card)) {
if (--card_eject_state_machine_data_806CF0F8[0] > 0) {
g_cardReceiptRetry = 0;
CardEject_Begin();
return 0;
}
g_cardPrintErrorCode = 100;
return 1;
}
if (Sci2Card_IsStatus1OneTwoThree_p12(card) == 1) {
g_cardCmdResult = CardEject_Begin();
} else {
g_cardEjected = 1;
Sci2Card_SendCmdSpace(card);
}
}
} else if (Sci2Card_IsIdleOrExhausted(card) == 1) {
if (!Sci2Card_IsStatusOkNonTerm(card)) {
if (--card_eject_state_machine_data_806CF0F8[0] > 0) {
g_cardReceiptRetry = 0;
CardEject_Begin();
return 0;
}
g_cardPrintErrorCode = 100;
return 1;
}
if (Sci2Card_IsStatus1OneTwoThree_p12(card) == 1) {
g_cardEjected = 0;
g_cardReceiptRetry = 0;
CardEject_Begin();
return 0;
}
if (Sci2Card_IsStatus1Zero(card) == 1) {
lbl_806D1224 = 0;
g_cardUnpackStatus = 0;
card_eject_state_machine_data_806CF0F8[0] = 5;
g_cardCmdBusy = 0;
g_cardPrintErrorCode = 1;
g_cardReceiptRetry = 0;
return 1;
}
Sci2Card_SendCmdSpace(card);
}
return 0;
}
unsigned char card_eject_init(void)
{
g_cardPrintErrorCode = 0;
g_cardCmdBusy = 1;
g_cardCmdResult = 0;
g_cardCmdRetriesLeft = 5;
if (!ServiceLatch_CheckTriggered()) {
g_cardPrintErrorCode = 1;
return 1;
}
g_cardEjected = 0;
g_cardCmdResult = card_eject_p12((int *)Sci2Card_Singleton_Get());
lbl_806CF0D4 = 0;
return 1;
}
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/card_rw_get_substate.c (0x80098e48) ==== */
#pragma exceptions off
#pragma use_lmw_stmw off
int card_rw_get_substate(void)
{
return g_cardCmdSubStep;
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
    PlayerData *dst = &g_backupData.player;
    g_backupData.captured = 1;
    *dst = g_playerData;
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
unsigned char Sci2Card_GetByteFlag1224(void) {
return lbl_806D1224;
}
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/Sci2Card_PollResponseStatusTri.c (0x800991fc) ==== */
#pragma exceptions off
#pragma use_lmw_stmw off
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
int Sci2Card_GetPrintErrorCode(void)
{
return g_cardPrintErrorCode;
}
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/Sci2Card_ResetRetryAndStatus.c (0x80099284) ==== */
#pragma exceptions off
#pragma use_lmw_stmw off
extern void Sci2Card_ResetRetryCount(void *card);

#pragma exceptions on

void Sci2Card_ResetRetryAndStatus(void)
{
if (ServiceLatch_CheckTriggered()) {
Sci2Card_ResetRetryCount(Sci2Card_Singleton_Get());
g_cardPrintErrorCode = 0;
g_cardUnpackStatus = 0;
}
}

#pragma exceptions reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/Sci2Card_BuildItemGetReceiptLine.c (0x800992c0) ==== */
#pragma exceptions on
#pragma use_lmw_stmw on
extern const char *lbl_803FFDF0_p19[10];


extern char lbl_805AC5A4_p19[64];
extern int PlayerData_CountItems(PlayerData *);
extern int PlayerData_GetItemTotal(PlayerData *);
extern unsigned char PlayerData_HasExtraItem(PlayerData *);
extern int ItemAlias_DestToSource(int, unsigned char *);


static inline int Receipt_ItemClass(int item)
{
signed char alias;
int source = ItemAlias_DestToSource(item, (unsigned char *)&alias);
int i;
for (i = 0; i < 67; i++) {
if (source == (*(const int (*)[67])&Sci2Card_BuildItemGetReceiptLine_rodata_80317E00)[i]) return (signed char)alias;
}
if (alias == 1) return 2;
return -1;
}
static inline unsigned char Receipt_IsSpecialItem(int item)
{
int i;
for (i = 0; i < 12; i++) {
if (item == (*(const int (*)[12])&Sci2Card_BuildItemGetReceiptLine_rodata_80317F0C)[i]) return 1;
}
return 0;
}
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
count = PlayerData_CountItems(player);
if (count >= PlayerData_GetItemTotal(&g_playerData)) {
if (isJapanese() == 0) return (char *)receiptEnglish[6];
else return (char *)receiptJapanese[6];
}
extra = PlayerData_HasExtraItem(player);
ordinary = 0;
special = 0;
remaining = PlayerData_GetItemTotal(player) - count;
if (player->lastGetItem != 0x7F) {
int itemClass = Receipt_ItemClass(g_playerData.lastGetItem);
if (itemClass >= 0 && itemClass <= 1) ordinary = 1;
if (Receipt_IsSpecialItem(player->lastGetItem) == 1) special = 1;
}
memset(lbl_805AC5A4_p19, 0, 64);
if (count / 100 == 0) hundreds = lbl_806D35E4;
else hundreds = lbl_803FFDF0_p19[count / 100];
if (count < 10) tens = lbl_806D35D4;
else tens = lbl_803FFDF0_p19[(count / 10) % 10];
if (count <= 0) ones = lbl_806D35D4;
else ones = lbl_803FFDF0_p19[count % 10];
if (g_playerData.playsLeft >= 49 && extra == 1) {
if (isJapanese() == 0) {
sprintf(lbl_805AC5A4_p19, receiptEnglish[2], hundreds, tens, ones);
} else {
sprintf(lbl_805AC5A4_p19, receiptJapanese[2], hundreds, tens, ones);
}
}
else if (g_playerData.playsLeft >= 49 && count == 14) {
if (isJapanese() == 0) {
sprintf(lbl_805AC5A4_p19, receiptEnglish[1], hundreds, tens, ones);
} else {
sprintf(lbl_805AC5A4_p19, receiptJapanese[1], hundreds, tens, ones);
}
}
else if (ordinary == 1) {
if (isJapanese() == 0) {
sprintf(lbl_805AC5A4_p19, receiptEnglish[4], hundreds, tens, ones);
} else {
sprintf(lbl_805AC5A4_p19, receiptJapanese[4], hundreds, tens, ones);
}
}
else if (special == 1) {
if (isJapanese() == 0) {
sprintf(lbl_805AC5A4_p19, receiptEnglish[7], hundreds, tens, ones);
} else {
sprintf(lbl_805AC5A4_p19, receiptJapanese[7], hundreds, tens, ones);
}
}
else if (remaining <= 5) {
if (isJapanese() == 0) {
sprintf(lbl_805AC5A4_p19, receiptEnglish[5], hundreds, tens, ones, lbl_803FFDF0_p19[remaining]);
} else {
sprintf(lbl_805AC5A4_p19, receiptJapanese[5], hundreds, tens, ones, lbl_803FFDF0_p19[remaining]);
}
}
else {
if (isJapanese() == 0) {
sprintf(lbl_805AC5A4_p19, receiptEnglish[0], hundreds, tens, ones);
} else {
sprintf(lbl_805AC5A4_p19, receiptJapanese[0], hundreds, tens, ones);
}
}
return lbl_805AC5A4_p19;
}
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/Sci2Card_PopulateRankRowByMode.c (0x800997e4) ==== */
#pragma exceptions on
#pragma use_lmw_stmw on
extern unsigned char PlayerData_HasReachedRound(void *data, int key, int rank, int kind);
extern int g_gameMode;
void Sci2Card_PopulateRankRowByMode(int *key, unsigned char *ranks, unsigned char *mode)
{
PlayerData *alt = &SetCourseParams_bss_805D275C;
PlayerData *data = &g_playerData;
int i;
for (i = 0; i < 8; i++) {
ranks[i] = 0;
}
if (g_gameMode != 0) {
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
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== the unit's zero-initialized globals (.bss 0x805AC550, .sbss 0x806D122C) ==== */
C_REGION_END
#pragma cplusplus on
#pragma exceptions on
extern "C" {
unsigned char lbl_806D1228;
unsigned char lbl_806D1229;
unsigned char g_cardCmdBusy;
unsigned char g_cardReceiptRetry;
Stopwatch g_cardSaveStartTick;
unsigned char Sci2Card_BuildRetryReceiptLine_bss_805AC55C[0x48];
char Sci2Card_BuildRetryReceiptLine_bss_806D1230[7];
unsigned char Sci2Card_BuildRetryReceiptLine_bss_806D1237;
unsigned char Sci2Card_BuildRetryReceiptLine_bss_806D1238;
int lbl_806D123C;
int CardPrintJob_bss_806D1240;
char lbl_805AC5A4_p19[64];
Stopwatch g_cardFontTransferStartTick;
/* 0x805AC5F0: 16 bytes of .bss that nothing in the image reads or writes
 * (the next unit's .bss is only 8-aligned, so it is not padding). */
#pragma force_active on
unsigned char Sci2Card_bss_805AC5F0[0x10];
#pragma force_active reset
}
/* (exceptions stay on to the end of the file: the static initializer is
 * generated there and has an exception table entry in the original) */
#pragma cplusplus reset
C_REGION_BEGIN
C_REGION_END
