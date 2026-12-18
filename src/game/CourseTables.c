/*
 * Static course/texture parameter tables and their lookups
 * (0x8013BE98..0x8013C2D4). The unit owns its .rodata (0x8035C6B8..0x803600E0:
 * the course, cup and challenge names, the texture name rows and the
 * parameter tables), so the row tables are addressed from the section base
 * as in the target. Sits right before GetTextureByIdAndLang, which uses the
 * same tables.
 */

#include "game/types/text_word.h"
#include "game/autodata.h"

extern char lbl_806D74C0[];

#include "game/types/Entry1C.h"
#include "game/types/Entry10.h"

/* One row of the course texture tables: an id and five texture names. */
typedef struct CourseTexRow {
    int id;
    void *tex[5];
} CourseTexRow;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035C6E0_Pool {
    char s_000[12];
} lbl_8035C6E0_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035C6EC_Pool {
    char s_000[12];
} lbl_8035C6EC_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035C6F8_Pool {
    char s_000[12];
} lbl_8035C6F8_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035C704_Pool {
    char s_000[12];
} lbl_8035C704_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035C710_Pool {
    char s_000[12];
} lbl_8035C710_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035C71C_Pool {
    char s_000[12];
} lbl_8035C71C_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035C728_Pool {
    char s_000[16];
} lbl_8035C728_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035C744_Pool {
    char s_000[12];
} lbl_8035C744_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035C750_Pool {
    char s_000[12];
} lbl_8035C750_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035C75C_Pool {
    char s_000[16];
} lbl_8035C75C_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035C778_Pool {
    char s_000[12];
} lbl_8035C778_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035C784_Pool {
    char s_000[12];
} lbl_8035C784_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035C790_Pool {
    char s_000[12];
} lbl_8035C790_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035C7A8_Pool {
    char s_000[12];
} lbl_8035C7A8_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035C7B4_Pool {
    char s_000[12];
} lbl_8035C7B4_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035C7C0_Pool {
    char s_000[12];
} lbl_8035C7C0_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035C7CC_Pool {
    char s_000[12];
} lbl_8035C7CC_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035C7D8_Pool {
    char s_000[16];
} lbl_8035C7D8_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035C800_Pool {
    char s_000[16];
} lbl_8035C800_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035C81C_Pool {
    char s_000[20];
} lbl_8035C81C_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035C83C_Pool {
    char s_000[16];
} lbl_8035C83C_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035C858_Pool {
    char s_000[20];
} lbl_8035C858_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035C878_Pool {
    char s_000[16];
} lbl_8035C878_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035C894_Pool {
    char s_000[20];
} lbl_8035C894_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035C8B4_Pool {
    char s_000[16];
} lbl_8035C8B4_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035C8E8_Pool {
    char s_000[16];
} lbl_8035C8E8_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035C904_Pool {
    char s_000[20];
} lbl_8035C904_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035C928_Pool {
    char s_000[16];
} lbl_8035C928_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035C948_Pool {
    char s_000[20];
} lbl_8035C948_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035C96C_Pool {
    char s_000[20];
} lbl_8035C96C_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035C98C_Pool {
    char s_000[20];
} lbl_8035C98C_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035C9B0_Pool {
    char s_000[20];
} lbl_8035C9B0_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035C9D4_Pool {
    char s_000[16];
} lbl_8035C9D4_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035C9F0_Pool {
    char s_000[20];
} lbl_8035C9F0_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035CA14_Pool {
    char s_000[20];
} lbl_8035CA14_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035CA38_Pool {
    char s_000[20];
} lbl_8035CA38_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035CA5C_Pool {
    char s_000[24];
} lbl_8035CA5C_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035CA84_Pool {
    char s_000[20];
} lbl_8035CA84_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035CAA8_Pool {
    char s_000[20];
} lbl_8035CAA8_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035CACC_Pool {
    char s_000[16];
} lbl_8035CACC_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035CAE8_Pool {
    char s_000[16];
} lbl_8035CAE8_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035CB08_Pool {
    char s_000[16];
} lbl_8035CB08_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035CB24_Pool {
    char s_000[20];
} lbl_8035CB24_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035CB48_Pool {
    char s_000[20];
} lbl_8035CB48_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035CB68_Pool {
    char s_000[24];
} lbl_8035CB68_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035CB94_Pool {
    char s_000[20];
} lbl_8035CB94_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035CBB8_Pool {
    char s_000[24];
} lbl_8035CBB8_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035CBEC_Pool {
    char s_000[20];
} lbl_8035CBEC_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035CC14_Pool {
    char s_000[36];
} lbl_8035CC14_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035CC4C_Pool {
    char s_000[12];
} lbl_8035CC4C_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035CC64_Pool {
    char s_000[16];
} lbl_8035CC64_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035CC88_Pool {
    char s_000[36];
} lbl_8035CC88_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035CCC4_Pool {
    char s_000[24];
} lbl_8035CCC4_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035CCF0_Pool {
    char s_000[48];
} lbl_8035CCF0_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035CD40_Pool {
    char s_000[16];
} lbl_8035CD40_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035CD5C_Pool {
    char s_000[12];
} lbl_8035CD5C_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035CD68_Pool {
    char s_000[16];
} lbl_8035CD68_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035CD84_Pool {
    char s_000[12];
} lbl_8035CD84_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035CDA8_Pool {
    char s_000[24];
} lbl_8035CDA8_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035CDD4_Pool {
    char s_000[12];
} lbl_8035CDD4_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035CDF0_Pool {
    char s_000[36];
} lbl_8035CDF0_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035CE2C_Pool {
    char s_000[36];
} lbl_8035CE2C_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035CE68_Pool {
    char s_000[12];
} lbl_8035CE68_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035CE74_Pool {
    char s_000[12];
} lbl_8035CE74_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035CE80_Pool {
    char s_000[32];
} lbl_8035CE80_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035CEC8_Pool {
    char s_000[12];
} lbl_8035CEC8_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035CEE4_Pool {
    char s_000[28];
} lbl_8035CEE4_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035CF18_Pool {
    char s_000[20];
} lbl_8035CF18_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035CF5C_Pool {
    char s_000[28];
} lbl_8035CF5C_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035CF88_Pool {
    char s_000[16];
} lbl_8035CF88_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035CFC8_Pool {
    char s_000[20];
} lbl_8035CFC8_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035CFEC_Pool {
    char s_000[28];
} lbl_8035CFEC_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035D018_Pool {
    char s_000[28];
} lbl_8035D018_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035D044_Pool {
    char s_000[24];
} lbl_8035D044_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035D06C_Pool {
    char s_000[32];
} lbl_8035D06C_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035D0C4_Pool {
    char s_000[24];
} lbl_8035D0C4_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035D0DC_Pool {
    char s_000[20];
} lbl_8035D0DC_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035D108_Pool {
    char s_000[28];
} lbl_8035D108_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035D124_Pool {
    char s_000[28];
} lbl_8035D124_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035D160_Pool {
    char s_000[36];
} lbl_8035D160_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035D19C_Pool {
    char s_000[16];
} lbl_8035D19C_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035D1BC_Pool {
    char s_000[16];
} lbl_8035D1BC_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035D1CC_Pool {
    char s_000[20];
} lbl_8035D1CC_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035D1E0_Pool {
    char s_000[12];
} lbl_8035D1E0_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035D1EC_Pool {
    char s_000[12];
} lbl_8035D1EC_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035D1F8_Pool {
    char s_000[20];
} lbl_8035D1F8_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035D20C_Pool {
    char s_000[32];
} lbl_8035D20C_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035D22C_Pool {
    char s_000[40];
} lbl_8035D22C_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035D254_Pool {
    char s_000[24];
} lbl_8035D254_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035D280_Pool {
    char s_000[24];
} lbl_8035D280_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035D2A4_Pool {
    char s_000[16];
} lbl_8035D2A4_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035D2C4_Pool {
    char s_000[28];
} lbl_8035D2C4_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035D2F8_Pool {
    char s_000[16];
} lbl_8035D2F8_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035D314_Pool {
    char s_000[24];
} lbl_8035D314_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035D340_Pool {
    char s_000[16];
} lbl_8035D340_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035D350_Pool {
    char s_000[52];
} lbl_8035D350_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035D3B0_Pool {
    char s_000[44];
} lbl_8035D3B0_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035D404_Pool {
    char s_000[12];
} lbl_8035D404_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035D410_Pool {
    char s_000[12];
} lbl_8035D410_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035D428_Pool {
    char s_000[16];
} lbl_8035D428_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035D444_Pool {
    char s_000[16];
} lbl_8035D444_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035D470_Pool {
    char s_000[12];
} lbl_8035D470_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035D47C_Pool {
    char s_000[28];
} lbl_8035D47C_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035D498_Pool {
    char s_000[20];
} lbl_8035D498_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035D4BC_Pool {
    char s_000[16];
} lbl_8035D4BC_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035D4E0_Pool {
    char s_000[16];
} lbl_8035D4E0_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035D504_Pool {
    char s_000[12];
} lbl_8035D504_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035D510_Pool {
    char s_000[12];
} lbl_8035D510_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035D52C_Pool {
    char s_000[60];
} lbl_8035D52C_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035D594_Pool {
    char s_000[76];
} lbl_8035D594_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035D624_Pool {
    char s_000[68];
} lbl_8035D624_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035D6A8_Pool {
    char s_000[12];
} lbl_8035D6A8_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035D6C0_Pool {
    char s_000[16];
} lbl_8035D6C0_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035D6E0_Pool {
    char s_000[12];
} lbl_8035D6E0_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035D700_Pool {
    char s_000[12];
} lbl_8035D700_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035D718_Pool {
    char s_000[16];
} lbl_8035D718_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035D734_Pool {
    char s_000[12];
} lbl_8035D734_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035D740_Pool {
    char s_000[36];
} lbl_8035D740_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035D778_Pool {
    char s_000[32];
} lbl_8035D778_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035D7B4_Pool {
    char s_000[36];
} lbl_8035D7B4_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035D7E8_Pool {
    char s_000[36];
} lbl_8035D7E8_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035D83C_Pool {
    char s_000[24];
} lbl_8035D83C_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035D870_Pool {
    char s_000[24];
} lbl_8035D870_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035D894_Pool {
    char s_000[40];
} lbl_8035D894_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035D8E4_Pool {
    char s_000[36];
} lbl_8035D8E4_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035D91C_Pool {
    char s_000[40];
} lbl_8035D91C_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035D958_Pool {
    char s_000[40];
} lbl_8035D958_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035D99C_Pool {
    char s_000[24];
} lbl_8035D99C_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035D9C0_Pool {
    char s_000[32];
} lbl_8035D9C0_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035D9E0_Pool {
    char s_000[36];
} lbl_8035D9E0_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035DA04_Pool {
    char s_000[36];
} lbl_8035DA04_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035DA28_Pool {
    char s_000[40];
} lbl_8035DA28_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035DA50_Pool {
    char s_000[32];
} lbl_8035DA50_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035DA70_Pool {
    char s_000[40];
} lbl_8035DA70_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035DA98_Pool {
    char s_000[40];
} lbl_8035DA98_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035DAC0_Pool {
    char s_000[24];
} lbl_8035DAC0_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035DAD8_Pool {
    char s_000[28];
} lbl_8035DAD8_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035DAF4_Pool {
    char s_000[32];
} lbl_8035DAF4_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035DB14_Pool {
    char s_000[40];
} lbl_8035DB14_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035DB3C_Pool {
    char s_000[32];
} lbl_8035DB3C_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8035DB5C_Pool {
    char s_000[36];
} lbl_8035DB5C_Pool;


/* decl: CourseTexTables */
/* element type read off the values (all small integers), not from code */
const int CourseTables_rodata_8035C6B8[3] = {
    0, 0, 0
};
const Entry1C CourseTables_rodata_8035C6C4[1] = {
    { { 0, 0, 0, 0, 0, 0, 1065353216 } }
};
const lbl_8035C6E0_Pool lbl_8035C6E0 = {
    "\203v\203\214\203C\203\204\201[1"
};
const lbl_8035C6EC_Pool lbl_8035C6EC = {
    "\203v\203\214\203C\203\204\201[2"
};
const lbl_8035C6F8_Pool lbl_8035C6F8 = {
    "\203v\203\214\203C\203\204\201[3"
};
const lbl_8035C704_Pool lbl_8035C704 = {
    "\203v\203\214\203C\203\204\201[4"
};
const lbl_8035C710_Pool lbl_8035C710 = {
    "\203\213\203C\201[\203W"
};
const lbl_8035C71C_Pool lbl_8035C71C = {
    "\203L\203m\203s\203I"
};
const lbl_8035C728_Pool lbl_8035C728 = {
    "\203h\203\223\203L\201[\203R\203\223\203O"
};
const char lbl_8035C738[] = "DONKEY KONG";
const lbl_8035C744_Pool lbl_8035C744 = {
    "\203\210\203b\203V\201["
};
const lbl_8035C750_Pool lbl_8035C750 = {
    "\203p\203b\203N\203}\203\223"
};
const lbl_8035C75C_Pool lbl_8035C75C = {
    "\203~\203Y\203p\203b\203N\203}\203\223"
};
const char lbl_8035C76C[] = "Ms.PAC-MAN";
const lbl_8035C778_Pool lbl_8035C778 = {
    "\203A\203J\203x\203C"
};
const lbl_8035C784_Pool lbl_8035C784 = {
    "\203\217\203\213\203C\201[\203W"
};
const lbl_8035C790_Pool lbl_8035C790 = {
    "\202\334\202\337\202\301\202\277"
};
const char lbl_8035C79C[] = "MAMETCHI";
const lbl_8035C7A8_Pool lbl_8035C7A8 = {
    "\203\211\203E\203\223\203h\202P"
};
const lbl_8035C7B4_Pool lbl_8035C7B4 = {
    "\203\211\203E\203\223\203h\202Q"
};
const lbl_8035C7C0_Pool lbl_8035C7C0 = {
    "\203\211\203E\203\223\203h\202R"
};
const lbl_8035C7CC_Pool lbl_8035C7CC = {
    "\203\211\203E\203\223\203h\202S"
};
const lbl_8035C7D8_Pool lbl_8035C7D8 = {
    "\203}\203\212\203I\203J\203b\203v"
};
const char lbl_8035C7E8[] = "MARIO CUP";
/* text only: a string pool (strings back to back, the code points into it) */
const char lbl_8035C7F4[12] =
    "DK\203J\203b\203v";
const lbl_8035C800_Pool lbl_8035C800 = {
    "\203\217\203\212\203I\203J\203b\203v"
};
const char lbl_8035C810[] = "WARIO CUP";
const lbl_8035C81C_Pool lbl_8035C81C = {
    "\203p\203b\203N\203}\203\223\203J\203b\203v"
};
const char lbl_8035C830[] = "PAC-MAN CUP";
const lbl_8035C83C_Pool lbl_8035C83C = {
    "\203N\203b\203p\203J\203b\203v"
};
const char lbl_8035C84C[] = "BOWSER CUP";
const lbl_8035C858_Pool lbl_8035C858 = {
    "\203\214\203C\203\223\203{\201[\203J\203b\203v"
};
const char lbl_8035C86C[] = "RAINBOW CUP";
const lbl_8035C878_Pool lbl_8035C878 = {
    "\203\210\203b\203V\201[\203J\203b\203v"
};
const char lbl_8035C888[] = "YOSHI CUP";
const lbl_8035C894_Pool lbl_8035C894 = {
    "\203\217\203\213\203C\201[\203W\203J\203b\203v"
};
const char lbl_8035C8A8[] = "WALUIGI CUP";
const lbl_8035C8B4_Pool lbl_8035C8B4 = {
    "\203}\203\212\203I\203X\203e\201[\203W"
};
const char lbl_8035C8C4[] = "MARIO STAGE";
/* text only: a string pool (strings back to back, the code points into it) */
const char lbl_8035C8D0[12] =
    "DK\203X\203e\201[\203W";
const char lbl_8035C8DC[] = "DK STAGE";
const lbl_8035C8E8_Pool lbl_8035C8E8 = {
    "\203\217\203\212\203I\203X\203e\201[\203W"
};
const char lbl_8035C8F8[] = "WARIO STAGE";
const lbl_8035C904_Pool lbl_8035C904 = {
    "\203p\203b\203N\203}\203\223\203X\203e\201[\203W"
};
const char lbl_8035C918[] = "PAC-MAN STAGE";
const lbl_8035C928_Pool lbl_8035C928 = {
    "\203N\203b\203p\203X\203e\201[\203W"
};
const char lbl_8035C938[] = "BOWSER STAGE";
const lbl_8035C948_Pool lbl_8035C948 = {
    "\203\214\203C\203\223\203{\201[\203X\203e\201[\203W"
};
const char lbl_8035C95C[] = "RAINBOW STAGE";
const lbl_8035C96C_Pool lbl_8035C96C = {
    "\203\210\203b\203V\201[\203X\203e\201[\203W"
};
const char lbl_8035C980[] = "YOSHI STAGE";
const lbl_8035C98C_Pool lbl_8035C98C = {
    "\203\217\203\213\203C\201[\203W\203X\203e\201[\203W"
};
const char lbl_8035C9A0[] = "WALUIGI STAGE";
const lbl_8035C9B0_Pool lbl_8035C9B0 = {
    "\203}\203\212\203I\203n\203C\203E\203F\203C"
};
const char lbl_8035C9C4[] = "MARIO HIGHWAY";
const lbl_8035C9D4_Pool lbl_8035C9D4 = {
    "DK\203W\203\203\203\223\203O\203\213"
};
const char lbl_8035C9E4[] = "DK JUNGLE";
const lbl_8035C9F0_Pool lbl_8035C9F0 = {
    "\203_\203C\203\204\203\202\203\223\203h\203V\203e\203B"
};
const char lbl_8035CA04[] = "DIAMOND CITY";
const lbl_8035CA14_Pool lbl_8035CA14 = {
    "\203p\203b\203N\203}\203E\203\223\203e\203\223"
};
const char lbl_8035CA28[] = "PAC MOUNTAIN";
const lbl_8035CA38_Pool lbl_8035CA38 = {
    "\203N\203b\203p\203L\203\203\203b\203X\203\213"
};
const char lbl_8035CA4C[] = "BOWSER'S CASTLE";
const lbl_8035CA5C_Pool lbl_8035CA5C = {
    "\203\214\203C\203\223\203{\201[\203R\201[\203X\203^\201["
};
const char lbl_8035CA74[] = "RAINBOW COASTER";
const lbl_8035CA84_Pool lbl_8035CA84 = {
    "\203\210\203b\203V\201[\203p\201[\203N\201@\202P"
};
const char lbl_8035CA98[] = "YOSHI PARK 1";
const lbl_8035CAA8_Pool lbl_8035CAA8 = {
    "\203X\203^\203W\203A\203\200\203A\203\212\201[\203i"
};
const char lbl_8035CABC[] = "ARENA STADIUM";
const lbl_8035CACC_Pool lbl_8035CACC = {
    "\203}\203\212\203I\203r\201[\203`"
};
const char lbl_8035CADC[] = "MARIO BEACH";
const lbl_8035CAE8_Pool lbl_8035CAE8 = {
    "\203o\203i\203i\203\223\210\342\220\325"
};
const char lbl_8035CAF8[] = "BANANAN RUINS";
const lbl_8035CB08_Pool lbl_8035CB08 = {
    "\203X\203m\201[\203p\203j\203b\203N"
};
const char lbl_8035CB18[] = "SNOW PANIC";
const lbl_8035CB24_Pool lbl_8035CB24 = {
    "\203p\203b\203N\203\211\203r\203\212\203\223\203X"
};
const char lbl_8035CB38[] = "PAC LABYRINTH";
const lbl_8035CB48_Pool lbl_8035CB48 = {
    "\203L\203\203\203b\203X\203\213\203E\203H\201[\203\213"
};
const char lbl_8035CB5C[] = "CASTLE WALL";
const lbl_8035CB68_Pool lbl_8035CB68 = {
    "\203\214\203C\203\223\203{\201[\203_\203E\203\223\203q\203\213"
};
const char lbl_8035CB80[] = "RAINBOW DOWNHILL";
const lbl_8035CB94_Pool lbl_8035CB94 = {
    "\203\210\203b\203V\201[\203p\201[\203N\201@\202Q"
};
const char lbl_8035CBA8[] = "YOSHI PARK 2";
const lbl_8035CBB8_Pool lbl_8035CBB8 = {
    "\203\217\203\213\203C\201[\203W\203X\203^\203W\203A\203\200"
};
const char lbl_8035CBD0[] = "WALUIGI STADIUM";
/* text only: a string pool (strings back to back, the code points into it) */
const char lbl_8035CBE0[12] =
    "%2d\210\312/50\210\312";
const lbl_8035CBEC_Pool lbl_8035CBEC = {
    "\342\236\221\314\203\214\203R\201[\203h\203^\203C\203\200"
};
const char lbl_8035CC00[] = "Cabinet Record Time";
const lbl_8035CC14_Pool lbl_8035CC14 = {
    "\342\236\221\314\203\214\203R\201[\203h\203^\203C\203\200\202\360\215X\220V\202\265\202\334\202\265\202\275\201I"
};
const char lbl_8035CC38[] = "A new game record !";
const lbl_8035CC4C_Pool lbl_8035CC4C = {
    "\216\251\214\310\203^\203C\203\200"
};
const char lbl_8035CC58[] = "Your Time";
const lbl_8035CC64_Pool lbl_8035CC64 = {
    "\216\251\214\310\203\214\203R\201[\203h"
};
const char lbl_8035CC74[] = "Your Record Time";
const lbl_8035CC88_Pool lbl_8035CC88 = {
    "\216\251\214\310\203\214\203R\201[\203h\203^\203C\203\200\202\360\215X\220V\202\265\202\334\202\265\202\275\201I"
};
const char lbl_8035CCAC[] = "A new player record !";
const lbl_8035CCC4_Pool lbl_8035CCC4 = {
    "\203\211\203\223\203L\203\223\203O\203p\203X\203\217\201[\203h"
};
const char lbl_8035CCDC[] = "Ranking Password";
const lbl_8035CCF0_Pool lbl_8035CCF0 = {
    "\203X\203^\203b\203t\203S\201[\203X\203g\202\252\217o\214\273\202\267\202\351\202\346\202\244\202\311\202\310\202\350\202\334\202\265\202\275\201I"
};
const char lbl_8035CD20[] = "Staff ghost car is available !";
const lbl_8035CD40_Pool lbl_8035CD40 = {
    "\203L\203\203\203\211\203N\203^\201["
};
const char lbl_8035CD50[] = "Character";
const lbl_8035CD5C_Pool lbl_8035CD5C = {
    "\203h\203\211\203C\203o\201["
};
const lbl_8035CD68_Pool lbl_8035CD68 = {
    "\203J\201[\203h\215X\220V\202\334\202\305"
};
const char lbl_8035CD78[] = "Card Life";
const lbl_8035CD84_Pool lbl_8035CD84 = {
    "\216c\202\350%02d\211\361"
};
const char lbl_8035CD90[] = "%02dgames";
const char lbl_8035CD9C[] = "BGM volume";
const lbl_8035CDA8_Pool lbl_8035CDA8 = {
    "\220\335\222\350\202\360\225\317\215X\202\265\202\334\202\265\202\275\201I"
};
const char lbl_8035CDC0[] = "Setting adjusted !";
const lbl_8035CDD4_Pool lbl_8035CDD4 = {
    "\227D\217\237\217\334\225i"
};
const char lbl_8035CDE0[] = "Winner's prize";
const lbl_8035CDF0_Pool lbl_8035CDF0 = {
    "\220V\202\265\202\242\203A\203C\203e\203\200\202\360\216\350\202\311\223\374\202\352\202\334\202\265\202\275\201I"
};
const char lbl_8035CE14[] = "You've got a new item !";
const lbl_8035CE2C_Pool lbl_8035CE2C = {
    "\227D\217\237\202\265\202\275%s\202\311\202\315\217\334\225i\202\252\221\241\202\347\202\352\202\334\202\265\202\275\201I"
};
const char lbl_8035CE50[] = "Winner %s got a prize !";
const lbl_8035CE68_Pool lbl_8035CE68 = {
    "\222\247\220\355\202\267\202\351"
};
const lbl_8035CE74_Pool lbl_8035CE74 = {
    "\222\247\220\355\202\265\202\310\202\242"
};
const lbl_8035CE80_Pool lbl_8035CE80 = {
    "\220V\202\265\202\242\217\314\215\206\202\311\217\221\202\253\202\251\202\246\202\334\202\267\202\251\201H"
};
const char lbl_8035CEA0[] = "Do you want to rewrite the new rank?";
const lbl_8035CEC8_Pool lbl_8035CEC8 = {
    "\214\273\215\335\202\314\217\314\215\206"
};
const char lbl_8035CED4[] = "Current rank";
const lbl_8035CEE4_Pool lbl_8035CEE4 = {
    "%s\202\360\221S\202\304\203N\203\212\203A\202\265\202\275\202\240\202\310\202\275\202\311"
};
const char lbl_8035CF00[] = "You have cleared %s !";
const lbl_8035CF18_Pool lbl_8035CF18 = {
    "\221\345\211\357\211^\211c\210\317\210\365\211\357\202\251\202\347"
};
const char lbl_8035CF2C[] = "The GP committee formally invites you to the";
const lbl_8035CF5C_Pool lbl_8035CF5C = {
    "\203`\203\203\203\214\203\223\203W\203Q\201[\203\200\202\326\202\314\217\265\221\322\217\363"
};
const char lbl_8035CF78[] = "Challenge stage";
const lbl_8035CF88_Pool lbl_8035CF88 = {
    "\202\252\223\315\202\253\202\334\202\265\202\275\201I"
};
const char lbl_8035CF98[] = "The GP committee formally";
const char lbl_8035CFB4[] = "invites you to the ";
const lbl_8035CFC8_Pool lbl_8035CFC8 = {
    "%s\202\360\220\247\224e\202\265\202\334\202\265\202\275\201I"
};
const char lbl_8035CFDC[] = "%s completed !";
const lbl_8035CFEC_Pool lbl_8035CFEC = {
    "%s\220\352\227p\203A\203C\203e\203\200\202\360\203Q\203b\203g\201I"
};
const char lbl_8035D008[] = "Get %s item! ";
const lbl_8035D018_Pool lbl_8035D018 = {
    "\220V\202\265\202\242\203A\203C\203e\203\200\202\360\203Q\203b\203g\201I"
};
const char lbl_8035D034[] = "Get new item!";
const lbl_8035D044_Pool lbl_8035D044 = {
    "%s\202\314\203t\203\214\201[\203\200\202\360\203Q\203b\203g\201I"
};
const char lbl_8035D05C[] = "Get %s Frame!";
const lbl_8035D06C_Pool lbl_8035D06C = {
    "\216\312\220^\216B\211e\202\314\202\306\202\253\202\311\221I\221\360\202\305\202\253\202\334\202\267\201B"
};
const char lbl_8035D08C[] = "Selectable during photography";
const char lbl_8035D0AC[] = "Get %s original kart!";
const lbl_8035D0C4_Pool lbl_8035D0C4 = {
    "\220\352\227p\203J\201[\203g\202\360\203Q\203b\203g\201I"
};
const lbl_8035D0DC_Pool lbl_8035D0DC = {
    "%s\202\314\220\352\227p\203J\201[\203g\202\360"
};
const char lbl_8035D0F0[] = "Get %s power up parts!";
const lbl_8035D108_Pool lbl_8035D108 = {
    "\203`\203\205\201[\203\223\203i\203b\203v\202\265\202\334\202\265\202\275\201I"
};
const lbl_8035D124_Pool lbl_8035D124 = {
    "\221\316\220\355\203L\203\203\203\223\203Z\203\213\203{\203^\203\223\202\305\201A"
};
const char lbl_8035D140[] = "Hold the Versus Cancel button";
const lbl_8035D160_Pool lbl_8035D160 = {
    "\216\213\223_\225\317\215X\202\305\202\253\202\351\202\346\202\244\202\311\202\310\202\350\202\334\202\265\202\275\201B"
};
const char lbl_8035D184[] = "to change view point.";
const lbl_8035D19C_Pool lbl_8035D19C = {
    "%d\203R\203C\203\223\212l\223\276\201I"
};
const char lbl_8035D1AC[] = "Get %d coin(s)!";
const lbl_8035D1BC_Pool lbl_8035D1BC = {
    "\216\237\202\314\217\334\225i\202\334\202\305"
};
const lbl_8035D1CC_Pool lbl_8035D1CC = {
    "(\211p\214\352)\216\237\202\314\217\334\225i\202\334\202\305"
};
const lbl_8035D1E0_Pool lbl_8035D1E0 = {
    "(\211p\214\352)\202\240\202\306"
};
const lbl_8035D1EC_Pool lbl_8035D1EC = {
    "%d\203R\203C\203\223\201I"
};
const lbl_8035D1F8_Pool lbl_8035D1F8 = {
    "(\211p\214\352)%d\203R\203C\203\223\201I"
};
const lbl_8035D20C_Pool lbl_8035D20C = {
    "\221S\202\304\202\314\203A\203C\203e\203\200\202\360\216\346\223\276\202\265\202\334\202\265\202\275\201B"
};
const lbl_8035D22C_Pool lbl_8035D22C = {
    "(\211p\214\352)\221S\202\304\202\314\203A\203C\203e\203\200\202\360\216\346\223\276\202\265\202\334\202\265\202\275\201B"
};
const lbl_8035D254_Pool lbl_8035D254 = {
    "\203}\203\212\203I\203R\203C\203\223\202\251\202\255\202\306\202\255\220\224"
};
const char lbl_8035D26C[] = "MARIO COIN received";
const lbl_8035D280_Pool lbl_8035D280 = {
    "\203p\201[\203t\203F\203N\203g\203{\201[\203i\203X"
};
const char lbl_8035D298[] = "Perfect!";
const lbl_8035D2A4_Pool lbl_8035D2A4 = {
    "\217\207\210\312\203{\201[\203i\203X"
};
const char lbl_8035D2B4[] = "Ranking bonus";
const lbl_8035D2C4_Pool lbl_8035D2C4 = {
    "\203`\203\203\203\214\203\223\203W\203Q\201[\203\200\203{\201[\203i\203X"
};
const char lbl_8035D2E0[] = "Challenge game bonus";
const lbl_8035D2F8_Pool lbl_8035D2F8 = {
    "\203^\203C\203\200\203{\201[\203i\203X"
};
const char lbl_8035D308[] = "Time bonus";
const lbl_8035D314_Pool lbl_8035D314 = {
    "\203S\201[\203X\203g\203N\203\212\203A\203{\201[\203i\203X"
};
const char lbl_8035D32C[] = "Ghost clear bonus";
const lbl_8035D340_Pool lbl_8035D340 = {
    "\203p\201[\203t\203F\203N\203g\201I"
};
const lbl_8035D350_Pool lbl_8035D350 = {
    "\221\274\202\314\216Q\211\301\216\322\202\360\221\322\202\301\202\304\202\242\202\334\202\267\201B\202\265\202\316\202\347\202\255\202\250\221\322\202\277\202\255\202\276\202\263\202\242\201B"
};
const char lbl_8035D384[] = "Waiting for other challenger.Please wait!";
const lbl_8035D3B0_Pool lbl_8035D3B0 = {
    "\215\241\211\361\202\314\203^\203C\203\200\202\314\203p\203X\203\217\201[\203h\202\360\213L\230^\202\265\202\334\202\267\202\251\201H"
};
const char lbl_8035D3DC[] = "Do you want to save your time record?";
const lbl_8035D404_Pool lbl_8035D404 = {
    "\212\356\226{\203f\201[\203^"
};
const lbl_8035D410_Pool lbl_8035D410 = {
    "%d\203v\203\214\203C"
};
const char lbl_8035D41C[] = "Card life";
const lbl_8035D428_Pool lbl_8035D428 = {
    "\203}\203\212\203I\203R\203C\203\223"
};
const char lbl_8035D438[] = "MARIO COIN";
const lbl_8035D444_Pool lbl_8035D444 = {
    "\203A\203C\203e\203\200\212l\223\276\220\224"
};
const char lbl_8035D454[] = "Number of items received";
const lbl_8035D470_Pool lbl_8035D470 = {
    "%d/%d\214\302\222\206"
};
const lbl_8035D47C_Pool lbl_8035D47C = {
    "\203X\203y\203V\203\203\203\213\203A\203C\203e\203\200\212l\223\276\220\224"
};
const lbl_8035D498_Pool lbl_8035D498 = {
    "\203O\203\211\203\223\203v\203\212\203\202\201[\203h"
};
const char lbl_8035D4AC[] = "Grand Prix Mode";
const lbl_8035D4BC_Pool lbl_8035D4BC = {
    "\221\316\220\355\203\214\201[\203X\220\254\220\321"
};
const char lbl_8035D4CC[] = "Versus race results";
const lbl_8035D4E0_Pool lbl_8035D4E0 = {
    "\221\316\220\355\203\214\201[\203X\220\224"
};
const char lbl_8035D4F0[] = "Versus race count";
const lbl_8035D504_Pool lbl_8035D504 = {
    "%d\203\214\201[\203X"
};
const lbl_8035D510_Pool lbl_8035D510 = {
    "\227D\217\237\211\361\220\224"
};
const char lbl_8035D51C[] = "Number of Wins";
const lbl_8035D52C_Pool lbl_8035D52C = {
    "\202\261\202\314\203J\201[\203h\202\315\203}\203\212\203I\203J\201[\203g\203A\201[\203P\201[\203h\203O\203\211\203\223\203v\203\212""1\202\314\203J\201[\203h\202\305\202\267\201B"
};
const char lbl_8035D568[] = "This card is a MARIOKART ARCADE GP card.";
const lbl_8035D594_Pool lbl_8035D594 = {
    "\203}\203\212\203I\203J\201[\203g\203A\201[\203P\201[\203h\203O\203\211\203\223\203v\203\212""2\202\314\203f\201[\203^\202\311\217\221\202\253\202\251\202\246\202\334\202\267\202\251\201H\217\221\202\253\202\251\202\246\202\275\217\352\215\207"
};
const char lbl_8035D5E0[] = "Do you want to rewrite this card to MARIOKART ARCADE GP2? If you ";
const lbl_8035D624_Pool lbl_8035D624 = {
    "\203}\203\212\203I\203J\201[\203g\203A\201[\203P\201[\203h\203O\203\211\203\223\203v\203\212""1\202\305\202\261\202\314\203J\201[\203h\202\315\216g\202\246\202\310\202\255\202\310\202\350\202\334\202\267\201B"
};
const char lbl_8035D668[] = "rewrite this card, you cannot play MARIOKART ARCADE GP with it.";
const lbl_8035D6A8_Pool lbl_8035D6A8 = {
    "\215\207\214v\203R\203C\203\223"
};
const char lbl_8035D6B4[] = "Total coin";
const lbl_8035D6C0_Pool lbl_8035D6C0 = {
    "\224\362\202\361\202\276\202\253\202\345\202\350"
};
const char lbl_8035D6D0[] = "Total length";
const lbl_8035D6E0_Pool lbl_8035D6E0 = {
    "\221\336\216\241\202\265\202\275\220\224"
};
const char lbl_8035D6EC[] = "Number of beat down";
const lbl_8035D700_Pool lbl_8035D700 = {
    "\202\314\202\261\202\350\216\236\212\324"
};
const char lbl_8035D70C[] = "Time left";
const lbl_8035D718_Pool lbl_8035D718 = {
    "\202\261\202\355\202\265\202\275\222\214\202\314\220\224"
};
const char lbl_8035D728[] = "Destroyed";
const lbl_8035D734_Pool lbl_8035D734 = {
    "\203\201\201[\203g\203\213"
};
const lbl_8035D740_Pool lbl_8035D740 = {
    "\202\306\202\311\202\251\202\255\221\226\202\350\202\342\202\267\202\242\217\211\220S\216\322\214\374\202\257\203J\201[\203g"
};
const char lbl_8035D764[] = "Easy control kart";
const lbl_8035D778_Pool lbl_8035D778 = {
    "\211\301\221\254\203o\203c\203O\203\223\202\314\217\211\213\211\216\322\214\374\202\257\203J\201[\203g"
};
const char lbl_8035D798[] = "Strong acceleration kart";
const lbl_8035D7B4_Pool lbl_8035D7B4 = {
    "\203o\203\211\203\223\203X\202\311\227D\202\352\202\275\222\206\213\211\216\322\214\374\202\257\203J\201[\203g"
};
const char lbl_8035D7D8[] = "Balanced kart";
const lbl_8035D7E8_Pool lbl_8035D7E8 = {
    "\221\254\202\242\202\257\202\307\203N\203Z\202\314\202\240\202\351\217\343\213\211\216\322\214\374\202\257\203J\201[\203g"
};
const char lbl_8035D80C[] = "High speed,yet tricky advanced player's kart";
const lbl_8035D83C_Pool lbl_8035D83C = {
    "\214W\210\365\202\360\214\304\202\361\202\305\202\255\202\276\202\263\202\242\201B"
};
const char lbl_8035D854[] = "Please call an attendant.";
const lbl_8035D870_Pool lbl_8035D870 = {
    "\203J\201[\203h\202\252\213l\202\334\202\350\202\334\202\265\202\275\201B"
};
const char lbl_8035D888[] = "Card jam.";
const lbl_8035D894_Pool lbl_8035D894 = {
    "\203\212\201[\203_\203\211\203C\203^\202\314\220\332\221\261\202\360\212m\224F\202\265\202\304\202\255\202\276\202\263\202\242\201B"
};
const char lbl_8035D8BC[] = "Please confirm card R/W connections.";
const lbl_8035D8E4_Pool lbl_8035D8E4 = {
    "\203\212\201[\203_\203\211\203C\203^\202\311\210\331\217\355\202\252\224\255\220\266\202\265\202\334\202\265\202\275\201B"
};
const char lbl_8035D908[] = "Card writer error.";
const lbl_8035D91C_Pool lbl_8035D91C = {
    "\203f\201[\203^\202\360\220\263\202\265\202\255\225\333\221\266\202\305\202\253\202\334\202\271\202\361\202\305\202\265\202\275\201B"
};
const char lbl_8035D944[] = "Data save failure";
const lbl_8035D958_Pool lbl_8035D958 = {
    "\203f\201[\203^\202\360\220\263\202\265\202\255\210\363\216\232\202\305\202\253\202\334\202\271\202\361\202\305\202\265\202\275\201B"
};
const char lbl_8035D980[] = "Card printing has failed";
const lbl_8035D99C_Pool lbl_8035D99C = {
    "\203J\201[\203h\202\252\202\240\202\350\202\334\202\271\202\361\201B"
};
const char lbl_8035D9B4[] = "Card Empty";
const lbl_8035D9C0_Pool lbl_8035D9C0 = {
    "\213\220\221\345\203X\203C\203J\202\360\203S\201[\203\213\202\334\202\305\211^\202\332\202\244\201I"
};
const lbl_8035D9E0_Pool lbl_8035D9E0 = {
    "\213\227\227\243\202\311\211\236\202\266\202\304\203}\203\212\203I\203R\203C\203\223\202\360\203Q\203b\203g\201I"
};
const lbl_8035DA04_Pool lbl_8035DA04 = {
    "\203m\203R\203m\203R\202\360\203n\203\223\203}\201[\202\305\221\336\216\241\202\265\202\346\202\244\201I"
};
const lbl_8035DA28_Pool lbl_8035DA28 = {
    "\221\336\216\241\202\265\202\275\220\224\202\276\202\257\203}\203\212\203I\203R\203C\203\223\202\360\203Q\203b\203g\201I"
};
const lbl_8035DA50_Pool lbl_8035DA50 = {
    "\203o\203b\203N\221\226\215s\202\305\203S\201[\203\213\202\360\202\337\202\264\202\273\202\244\201I"
};
const lbl_8035DA70_Pool lbl_8035DA70 = {
    "\203^\203C\203\200\202\311\211\236\202\266\202\304\203}\203\212\203I\203R\203C\203\223\202\360\203Q\203b\203g\201I"
};
const lbl_8035DA98_Pool lbl_8035DA98 = {
    "\203\217\203i\202\360\203W\203\203\203\223\203v\202\305\202\346\202\257\202\304\203S\201[\203\213\202\360\202\337\202\264\202\271\201I"
};
const lbl_8035DAC0_Pool lbl_8035DAC0 = {
    "\211\212\202\360\203W\203\203\203\223\203v\202\305\202\346\202\257\201A"
};
const lbl_8035DAD8_Pool lbl_8035DAD8 = {
    "4\226{\202\314\222\214\202\360\203~\203T\203C\203\213\202\305\211\363\202\273\202\244\201I"
};
const lbl_8035DAF4_Pool lbl_8035DAF4 = {
    "\203\215\203{\203}\203\212\203I\202\346\202\350\220\346\202\311\203S\201[\203\213\202\265\202\353\201I"
};
const lbl_8035DB14_Pool lbl_8035DB14 = {
    "\203\215\203{\203}\203\212\203I\202\311\217\237\202\304\202\316\203}\203\212\203I\203R\203C\203\223\203Q\203b\203g\201I"
};
const lbl_8035DB3C_Pool lbl_8035DB3C = {
    "\203R\203C\203\223\202\360\202\275\202\255\202\263\202\361\202\240\202\302\202\337\202\346\202\244\201I"
};
const lbl_8035DB5C_Pool lbl_8035DB5C = {
    "\203R\203C\203\223""5\226\207\202\305\203}\203\212\203I\203R\203C\203\223""1\226\207\203Q\203b\203g\201I"
};
const CourseTexRow lbl_8035DBA0[8] = {
    { 0x1, { (void *)&lbl_8035D9C0, (void *)&lbl_8035D9E0, 0, 0, 0 } },
    { 0x1, { (void *)&lbl_8035DA04, (void *)&lbl_8035DA28, 0, 0, 0 } },
    { 0x1, { (void *)&lbl_8035DA50, (void *)&lbl_8035DA70, 0, 0, 0 } },
    { 0x1, { (void *)&lbl_8035DA98, (void *)&lbl_8035DA70, 0, 0, 0 } },
    { 0x1, { (void *)&lbl_8035DAC0, (void *)&lbl_8035DAD8, 0, 0, 0 } },
    { 0x2, { (void *)&lbl_8035DAF4, (void *)&lbl_8035DB14, 0, 0, 0 } },
    { 0x1, { (void *)&lbl_8035DB3C, (void *)&lbl_8035DB5C, 0, 0, 0 } },
    { 0x1, { (void *)"\203W\203\203\203\223\203v\221\344\202\305\220\250\202\242\202\346\202\255\203W\203\203\203\223\203v\201I", (void *)&lbl_8035D9E0, 0, 0, 0 } }
};
const CourseTexRow lbl_8035DE44[8] = {
    { 0x3, { (void *)"Roll giant watermelon", (void *)"to the goal! Get Mario", (void *)"coin by the distance!", 0, 0 } },
    { 0x3, { (void *)"Beat down KOOPAS using", (void *)"a hammer! Get Mario", (void *)"coin by Number of KO!", 0, 0 } },
    { 0x2, { (void *)"Reach the Goal driving", (void *)"backward! Get Mario", (void *)"coin by time record.", 0, 0 } },
    { 0x3, { (void *)"Jump over traps to", (void *)"goal! Get Mario", (void *)"coin by time record.", 0, 0 } },
    { 0x3, { (void *)"Leap the flames", (void *)"and destroy the poles", (void *)"4 times with missiles.", 0, 0 } },
    { 0x4, { (void *)"Reach the goal faster", (void *)"than Robo Mario! Win", (void *)"and get Mario coin!", 0, 0 } },
    { 0x5, { (void *)"Collect coins!", (void *)"Get 1 Mario coin", (void *)"for 5 coins!", 0, 0 } },
    { 0x6, { (void *)"Run up and jump!", (void *)"Get Mario coin", (void *)"by the distance!", 0, 0 } }
};
const CourseTexRow lbl_8035E020[8] = {
    { 0x3, { (void *)"Roll the giant", (void *)"watermelon to goal", (void *)"within %d seconds!", 0, 0 } },
    { 0x3, { (void *)"Beat down %d KOOPAS", (void *)"using a hammer within", (void *)"%d seconds.", 0, 0 } },
    { 0x2, { (void *)"Reach the Goal", (void *)"driving backward ", (void *)"within %d seconds.", 0, 0 } },
    { 0x3, { (void *)"Jump over MONSTERS", (void *)"within %d seconds.", (void *)&lbl_806D74C0, 0, 0 } },
    { 0x3, { (void *)"Leap the flames", (void *)"and destroy the poles", (void *)"4 times with missiles.", 0, 0 } },
    { 0x4, { (void *)"Reach the goal faster", (void *)"than Robo Mario! Watch", (void *)"for missile attacks.", 0, 0 } },
    { 0x5, { (void *)"Collect %d coins", (void *)"within %d seconds.", (void *)&lbl_806D74C0, 0, 0 } },
    { 0x6, { (void *)"Run up and jump", (void *)"%d meters!", (void *)&lbl_806D74C0, 0, 0 } }
};
const int CourseTables_rodata_8035E0E0[8][2] = {
    { -1, -1 },
    { -1, -1 },
    { -1, -1 },
    { -1, -1 },
    { -1, -1 },
    { -1, -1 },
    { -1, -1 },
    { -1, -1 }
};
const int CourseTables_rodata_8035E120[8][2][4] = {
    { { 2360, 2361, 2362, -1 }, { 2363, 2364, 2365, -1 } },
    { { 2368, 2369, 2370, -1 }, { 2371, 2372, 2373, -1 } },
    { { 2376, 2377, 2378, -1 }, { 2379, 2380, 2381, -1 } },
    { { 2384, 2385, 2385, 2385 }, { 2386, 2387, 2387, 2387 } },
    { { 2390, 2391, 2391, 2391 }, { 2392, 2393, 2393, 2393 } },
    { { 2396, 2398, 2397, 2399 }, { 2400, 2402, 2401, 2403 } },
    { { 2360, 2361, 2362, -1 }, { 2363, 2364, 2365, -1 } },
    { { 2360, 2361, 2362, -1 }, { 2363, 2364, 2365, -1 } }
};
const Entry10 g_itemClassColors[4] = {
    { { 1065353216, 1056964608, 1056964608, 1065353216 } },
    { { 1056964608, 1056964608, 1065353216, 1065353216 } },
    { { 1056964608, 1065353216, 1056964608, 1065353216 } },
    { { 1065353216, 1065353216, 1056964608, 1065353216 } }
};
const Entry1C CourseTables_rodata_8035E260[277] = {
    { { 0, 0, 0, 0, 0, 0, 1065353216 } },
    { { -1084647014, -1067450368, -1084647014, 0, 1124532224, 1135476736, 1061997773 } },
    { { -1084647014, -1067450368, -1084647014, 0, 1124532224, 1135476736, 1061997773 } },
    { { -1082969293, -1067450368, -1082969293, 0, 1105461248, 1135476736, 1061158912 } },
    { { -1082969293, -1067450368, -1082969293, 0, 1107034112, 1135476736, 1061158912 } },
    { { -1082969293, -1067450368, -1082969293, 0, 1107034112, 1135476736, 1061158912 } },
    { { -1083808154, -1068079514, -1083808154, 0, 1123942400, 1135476736, 1055286886 } },
    { { -1071434957, -1064409493, -1071434957, 1133051904, 1127481344, 1134837766, 1057803469 } },
    { { -1073741824, -1066821227, -1073741824, 1135738880, 1135329280, 1134870528, 1061997773 } },
    { { -1069547520, -1068079514, -1069547520, 1135607808, 1125548032, 1134460928, 1069547520 } },
    { { -1072064107, -1068289229, -1072064107, 1135493120, 1134313472, 1135034368, 1062836634 } },
    { { 1067030938, -1068498944, 1067030938, 1126760448, 1105723392, 1129250816, 1063675494 } },
    { { -1088841318, -1075419546, -1088841318, 1102577664, 1134673920, 0, 1071225242 } },
    { { -2147483648, -1071854387, -2147483648, 1101791232, 1134723072, 1135542272, 1061997773 } },
    { { 0, 1041865114, 0, 0, 0, 0, 1069547520 } },
    { { 0, 1045220557, 0, 0, 0, 0, 1069547520 } },
    { { 1041865114, -1068918374, 1041865114, 1084227584, 1134395392, 0, 1063675494 } },
    { { -1102263091, -1068498944, -1102263091, 1135738880, 1134755840, 1135788032, 1067030938 } },
    { { 1028443341, -1072273818, 1028443341, 1056964608, 1135738880, 1089470464, 1065353216 } },
    { { -1083808154, -1069337805, -1083808154, 1095761920, 1130332160, 1135034368, 1061997773 } },
    { { -1110651699, -1102263091, -1110651699, 1108213760, 1109917696, 1098907648, 1055286886 } },
    { { -1080872141, -1068708659, -1080872141, 1135788032, 1135031116, 1135280128, 1067030938 } },
    { { 0, -1069547520, 0, 0, 0, 0, 1066192077 } },
    { { 0, -1068708659, 0, 0, 0, 0, 1066192077 } },
    { { 0, -1068708659, 0, 0, 1093140480, 1135329280, 1066611507 } },
    { { 0, -1068708659, 0, 0, 0, 0, 1066192077 } },
    { { 0, -1068708659, 0, 0, 0, 0, 1066192077 } },
    { { 0, -1068708659, 0, 0, 0, 0, 1066192077 } },
    { { 0, -1068708659, 0, 0, 0, 0, 1066192077 } },
    { { 0, -1068708659, 0, 0, 0, 0, 1066192077 } },
    { { 0, -1082130432, 0, 1102315520, 1111097344, 1135722496, 1068289229 } },
    { { 0, 1048576000, 0, 1102053376, 1113980928, 1135394816, 1065772646 } },
    { { -1098907648, -1073741824, -1098907648, 1100480512, 1110704128, 0, 1058642330 } },
    { { 0, -1073322389, 0, 0, 1135034368, 0, 1075419546 } },
    { { 0, -1071225242, 0, 0, 0, 0, 1061997773 } },
    { { 0, -1071225242, 0, 0, 0, 0, 1061997773 } },
    { { 0, -1069547520, 0, 0, 1134886912, 0, 1065353216 } },
    { { -1080033280, -1070805811, -1080033280, 1135460352, 1134247936, 1135362048, 1066611507 } },
    { { -1079194419, -1070805811, -1079194419, 1135460352, 1134247936, 1135362048, 1066611507 } },
    { { -1098907648, -1070386381, -1098907648, 1089470464, 1134673920, 1083598438, 1073322394 } },
    { { -1105618534, -1071015526, -1105618534, 0, 1135034368, 0, 1075419546 } },
    { { 1060320051, -1070596096, 1060320051, 0, 1125318656, 0, 1064514355 } },
    { { 1036831949, -1076258406, 1036831949, 1105461248, 1134968832, 1135837184, 1067030938 } },
    { { 1041865114, -1066192077, 1041865114, 1135853568, 1127383040, 1056964608, 1056964608 } },
    { { 1077097267, 1028443341, 1077097267, 1100480512, 1108869120, 0, 1063675494 } },
    { { 1059481190, -1072483533, 1059481190, 1103101952, 1134067712, 1077936128, 1059481190 } },
    { { 0, -1098907648, 0, 1093664768, 1065353216, 0, 1065353216 } },
    { { 1041865114, -1102263091, 1041865114, 1096810496, 1135738880, 0, 1065353216 } },
    { { -1098907648, -1078774989, -1098907648, 0, 0, 0, 1065353216 } },
    { { -1092196762, -1076677837, -1092196762, 1135640576, 1056964608, 1135230976, 1057803469 } },
    { { -1098907648, -1072064102, -1098907648, 1092091904, 1135230976, 1135804416, 1065353216 } },
    { { -1110651699, -1073112678, -1110651699, 1096286208, 1126170624, 1135804416, 1065353216 } },
    { { 0, -1069337805, 0, 1094713344, 1125744640, 1135820800, 1067450368 } },
    { { -1083808154, -1073322394, -1083808154, 1069547520, 1134444544, 1073741824, 1063675494 } },
    { { -1093874483, -1072273818, -1093874483, 1135755264, 1134280704, 0, 1061997773 } },
    { { -1077516698, -1073532109, -1077516698, 1135837184, 1135443968, 1134575616, 1068708659 } },
    { { 1036831949, 1050253722, 1036831949, 1135853568, 1127579648, 1135263744, 1062836634 } },
    { { 0, -1086324736, 0, 1107558400, 0, 0, 1070805811 } },
    { { 0, -1086324736, 0, 1107689472, 0, 0, 1070805811 } },
    { { -1110651699, -1071015526, -1110651699, 1135427584, 1135132672, 0, 1061158912 } },
    { { 0, -1082130432, 0, 0, 1134575616, 1135738880, 1063675494 } },
    { { 0, -1092196762, 0, 1099694080, 1134002176, 0, 1065353216 } },
    { { 0, -1092196762, 0, 1099694080, 1134002176, 0, 1065353216 } },
    { { 0, -1092196762, 0, 1099694080, 1134002176, 0, 1065353216 } },
    { { -1072483533, -1070386381, -1072483533, 1136754688, 0, 1134444544, 1065772646 } },
    { { 0, -1082130432, 0, 1098907648, 1134690304, 1135378432, 1065856532 } },
    { { 0, -1063675494, 0, 0, 1075838976, 0, 1063675494 } },
    { { 1043878380, -1071225242, 1043878380, 1104412672, -1039925248, -1051721728, 1062836634 } },
    { { 1043878380, -1071225242, 1043878380, 1104412672, -1039925248, -1051721728, 1062836634 } },
    { { 0, -1068918374, 0, 0, 1134460928, 0, 1061997773 } },
    { { -1079613850, -1071225242, -1079613850, 1100480512, 1134952448, -1061158912, 1060320051 } },
    { { 0, -1088841318, 0, 0, 0, 0, 1067869798 } },
    { { 0, -1088841318, 0, 0, 0, 0, 1067869798 } },
    { { 0, -1075838976, 0, 1135853568, 1134149632, 0, 1061997773 } },
    { { 0, -1090519040, 0, -1051721728, 1127546880, -1047003136, 1073322394 } },
    { { 0, -1090519040, 0, -1051721728, 1127546880, -1047003136, 1073322394 } },
    { { -1091190129, -1064912814, -1091190129, 0, 1134788608, -1054867456, 1065688760 } },
    { { -1090519040, -1066401792, -1090519040, 1096810496, 1134690304, 1135738880, 1045220557 } },
    { { -1094210028, -1065017672, -1094210028, 1073741824, 0, 0, 1068289229 } },
    { { -1094210028, -1065017672, -1094210028, 1073741824, 0, 0, 1068289229 } },
    { { -1110651699, -1090519040, -1110651699, 1104150528, -1082130432, 1100480512, 1065520988 } },
    { { 1060320051, -1105618534, 1060320051, 1073741824, 1134411776, 1069547520, 1067869798 } },
    { { 1060320051, -1081543229, 1060320051, 0, 1134559232, 1135149056, 1068205343 } },
    { { 1060320051, -1081543229, 1060320051, 0, 1134559232, 1135149056, 1068205343 } },
    { { 1075629257, -1080033272, 1075629257, 1134247936, 1110704128, 1107427328, 1068708659 } },
    { { 1065772655, 1069966950, 1065772655, 1132806144, 1091043328, 1135001600, 1055286886 } },
    { { 1051931443, -1066569564, 1051931443, 1136148480, 1135869952, -1082130432, 1066611507 } },
    { { 1051931443, -1066569564, 1051931443, 1136148480, 1135869952, -1082130432, 1066611507 } },
    { { -1093874483, -1066192077, -1093874483, -1077936128, 1134854144, -1055916032, 1068708659 } },
    { { 1061158912, -1082465976, 1061158912, 1122566144, 1111582308, 1124892672, 1065688760 } },
    { { -1080452710, 1070386381, -1080452710, 1118502912, 1134804992, 1128792064, 1058642330 } },
    { { -1103605268, -1086492508, -1103605268, 1136115712, 1125842944, 1135083520, 1070554153 } },
    { { 0, -1088841318, 0, 1089470464, 1134788608, 1065353216, 1069547520 } },
    { { 0, -1110651699, 0, 1100218368, 1134903296, 1135542272, 1066611507 } },
    { { 0, -1065353216, 0, 1084227584, 1143930880, 0, 1058642330 } },
    { { 0, -1087163597, 0, 0, 0, 0, 1062501089 } },
    { { 0, -1087163597, 0, 0, 0, 0, 1062501089 } },
    { { 1050253722, -1079613850, 1050253722, 1109917696, -1039400960, -1045954560, 1063675494 } },
    { { 0, 0, 0, 0, 1134886912, 0, 1057803469 } },
    { { 0, -1075838976, 0, 1135853568, 1134149632, 0, 1061997773 } },
    { { 0, -1075838976, 0, 1135853568, 1134149632, 0, 1061997773 } },
    { { 0, -1075838976, 0, 1135853568, 1134149632, 0, 1061997773 } },
    { { 0, -1075838976, 0, 1135853568, 1134149632, 0, 1061997773 } },
    { { 0, -1075838976, 0, 1135853568, 1134149632, 0, 1061997773 } },
    { { 0, -1075838976, 0, 1099431936, 1135083520, 1069547520, 1065353216 } },
    { { 1055286886, -1073322394, 1055286886, 1100480512, 1135869952, 1144209408, 1061158912 } },
    { { -1092867850, -1067450368, -1092867850, 0, 1135034368, 0, 1077768356 } },
    { { -1096894382, -1082801521, -1096894382, 1117126656, 1134952448, -1039663104, 1070554153 } },
    { { -1096558838, -1068792545, -1096558838, -1090519040, 1134444544, 1073741824, 1063675494 } },
    { { -1096558838, -1068792545, -1096558838, -1090519040, 1134444544, 1073741824, 1063675494 } },
    { { -1096558838, -1068792545, -1096558838, -1090519040, 1134444544, 1073741824, 1063675494 } },
    { { -1096558838, -1068792545, -1096558838, -1090519040, 1134444544, 1073741824, 1063675494 } },
    { { 0, 0, 0, 0, 0, 0, 1065353216 } },
    { { 0, -1067030938, 0, 0, 1127481344, 0, 1069128090 } },
    { { 0, -1067030938, 0, 0, 1127481344, 0, 1069128090 } },
    { { 0, -1067030938, 0, 0, 1127481344, 0, 1069128090 } },
    { { -1086828052, -1068331172, -1086828052, 0, 1134936064, 1135689728, 1056964608 } },
    { { 1045220557, -1086324736, 1045220557, 0, 0, 0, 1065353216 } },
    { { 1045220557, -1081627116, 1045220557, 1082130432, 1134870528, 1135689728, 1066192077 } },
    { { 0, -1090183496, 0, 1135853568, 1127579648, 1135263744, 1065353216 } },
    { { -1105618534, -1082298204, -1105618534, 1134952448, 1133949748, 1099694080, 1066527621 } },
    { { -1104276357, -1068205343, -1104276357, 1095761920, 1135280128, 1135542272, 1069463634 } },
    { { -1119040307, -1078439436, -1119040307, 1100218368, 1135411200, 1135771648, 1067618140 } },
    { { -1085150331, -1073490166, -1085150331, 1104150528, 1134264320, -1064304640, 1060320051 } },
    { { 0, -1068498944, 0, -1054867456, 1126105088, -1069547520, 1064514355 } },
    { { 0, -1069757235, 0, 0, 1135378432, 0, 1067869798 } },
    { { 1036831949, -1069715292, 1036831949, 1102577664, 1082130432, 1083179008, 1061158912 } },
    { { -1104947446, -1070847754, -1104947446, 1101004800, 1135427584, 1135771648, 1062836634 } },
    { { -1095552205, -1073699881, -1095552205, 1101529088, 1135443968, 1134133248, 1061158912 } },
    { { 1059145646, -1068830294, 1059145646, -1059061758, -1065353166, -1061158912, 1056964608 } },
    { { -1076593951, -1071980212, -1076593951, 1107820544, 1134823015, 1135247360, 1058642330 } },
    { { -1105618534, -1076677837, -1105618534, 1107558400, 1134788608, 1069547520, 1061997773 } },
    { { -1095552205, -1068498952, -1095552205, 1084227584, 1134488782, 1069547520, 1057803469 } },
    { { -1093538939, -1069086147, -1093538939, 1102577664, 1135640576, -1077936128, 1061158912 } },
    { { -1081123799, -1066024305, -1081123799, 0, -1047527424, 0, 1056964608 } },
    { { 1051260355, -1073070735, 1051260355, 1088421888, -1061158912, 1088421888, 1061997773 } },
    { { 0, -1082130432, 0, 0, 1110704128, 0, 1069547520 } },
    { { -1073741824, -1065353216, -1073741824, -1026818048, 1132822528, 1115422720, 1065353216 } },
    { { 0, -1069547520, 0, -1054867456, 1137180672, 1073741824, 1056964608 } },
    { { 1065353216, 1065353216, 1065353216, 1088421888, 1135738880, 1135050752, 1066192077 } },
    { { 0, -1090519040, 0, 1128726528, 1111490560, 1124401152, 1056964608 } },
    { { 0, -1090519040, 0, 1128726528, 1111490560, 1124401152, 1056964608 } },
    { { 0, -1102263091, 0, 1105461248, 1106771968, 0, 1077306982 } },
    { { -1097229926, -1064094925, -1097229926, 1102839808, 1135214592, 1135706112, 1066192077 } },
    { { 1039516303, -1066527621, 1039516303, 1088421888, 1135411200, 1135804416, 1068708659 } },
    { { 1028443341, -1065353216, 1028443341, 1103364096, 1135591424, 1135640576, 1066192077 } },
    { { 0, -1078355558, 0, 0, 0, 0, 1069547520 } },
    { { 1064514355, 1057803469, 1064514355, 1088421888, 1135427584, 1135804416, 1070386381 } },
    { { -1119040307, -1062941491, -1119040307, 1083179008, 1135362048, 1073741824, 1067030938 } },
    { { 0, -1087163597, 0, 1096286208, 1065353216, 1135493120, 1069966950 } },
    { { -1092196762, -1071015526, -1092196762, 1098383360, 1134034944, 1135738880, 1070805811 } },
    { { 0, -1087163597, 0, 1095761920, 1135312896, 0, 1053609165 } },
    { { -1110651699, -1065562931, -1110651699, 0, 1135493120, 1135706112, 1069966950 } },
    { { 1050253722, -1069547520, 1050253722, 1090519040, 1135050752, 1135853568, 1069966950 } },
    { { 0, -1064514355, 0, 1103626240, 1104150528, 0, 1067030938 } },
    { { -1083808154, -1069337805, -1083808154, 1099956224, 1135394816, 1135820800, 1069128090 } },
    { { -1083808154, -1069337805, -1083808154, 1099956224, 1135394816, 1135820800, 1069128090 } },
    { { 0, -1065982362, 0, 0, 1109262336, 1065353216, 1065353216 } },
    { { 0, -1065982362, 0, 0, 1109262336, 1065353216, 1065353216 } },
    { { -1098907648, -1089680179, -1098907648, 1056964608, 1133674496, 0, 1065353216 } },
    { { -1098907648, -1089680162, -1098907648, 906377149, 1135230976, 0, 1065772646 } },
    { { -1093874483, -1079613833, -1093874483, 1073741824, 0, 0, 1065353216 } },
    { { 0, -1093874483, 0, 923154365, 1133772800, 0, 1065353216 } },
    { { -1093874483, -1082969276, -1093874483, 1135755264, 1134280704, 0, 1061997773 } },
    { { 0, -1092196762, 0, 1099694080, 1134002176, 0, 1065353216 } },
    { { -1110651699, -1073112678, -1110651699, 1096286208, 1126170624, 1135804416, 1063675494 } },
    { { -1105618534, -1081710993, -1105618534, 0, 1134444544, 0, 1063675494 } },
    { { 1056964608, -1088841318, 1056964608, 0, 1134559232, 0, 1065353216 } },
    { { 0, -1093874483, 0, 923154365, 0, 0, 1065353216 } },
    { { 0, -1086324736, 0, 1108082688, 0, 0, 1065353224 } },
    { { -1110651565, -1090519040, -1110651565, 0, 0, 0, 1063675494 } },
    { { 0, -1086324736, 0, 1107689472, 0, 0, 1070805811 } },
    { { -1119040307, -1097229859, -1119040307, 1028407370, 0, 0, 1063675494 } },
    { { -1097229926, -1089680179, -1097229926, 1101266944, 1134903296, 1135542272, 1065353216 } },
    { { -1092196762, -1095552205, -1092196762, 0, 1134788608, 0, 1065353216 } },
    { { -1097229926, -1088002458, -1097229926, 0, 0, 1036831949, 1066611507 } },
    { { -1089680179, -1086324719, -1089680179, 0, 1135214592, 0, 1065353216 } },
    { { 1041865114, -1095552205, 1041865114, 0, 1091410368, 0, 1063675494 } },
    { { -1077936128, -1078355558, -1077936128, 0, 1135443968, 0, 1066192077 } },
    { { -1110651699, -1092196762, -1110651699, 0, 1126825984, 0, 1066192085 } },
    { { -1098907648, -1081711002, -1098907648, 0, 0, 0, 1065353216 } },
    { { 0, -1084646981, 0, 0, 0, 0, 1065353216 } },
    { { -1110651699, -1088841285, -1110651699, 0, 0, 0, 1065353216 } },
    { { -1087163597, -1081711002, -1087163597, 0, 1129578496, 0, 1060320051 } },
    { { -1078774989, -1080452710, -1078774989, 0, 1135509504, 0, 1065353216 } },
    { { 0, -1098907648, 0, 0, 0, 0, 1065353216 } },
    { { 0, -1090519040, 0, 0, 0, 0, 1065353216 } },
    { { -1093874483, -1077936128, -1093874483, 0, 0, 0, 1065353216 } },
    { { 1028443341, -1078355558, 1028443341, 1135640576, 1056964608, 0, 1065353216 } },
    { { -1089680179, -1081710993, -1089680179, 0, 1134739456, 0, 1065353216 } },
    { { -1083808154, -1082130424, -1083808154, 0, 0, 0, 1066192077 } },
    { { 0, -1080452702, 0, 0, 1134149632, 0, 1063675494 } },
    { { -1105618534, -1086324702, -1105618534, 0, 0, 0, 1065353216 } },
    { { 1053609165, -1102263024, 1053609165, 0, 1135411200, 0, 1065353216 } },
    { { -1088002458, -1084647014, -1088002458, 0, 0, 0, 1065353216 } },
    { { 0, -1249495107, 0, 0, 0, 0, 1050253722 } },
    { { 0, -1088841302, 0, 0, 0, 0, 1066192077 } },
    { { 0, -1088002441, 0, 0, 0, 0, 1066192077 } },
    { { 0, -1090519023, 0, 0, 0, 0, 1066192077 } },
    { { 0, -1090519023, 0, 0, 0, 0, 1066192077 } },
    { { 0, -1090519023, 0, 0, 0, 0, 1066192077 } },
    { { 0, -1090519023, 0, 0, 0, 0, 1066192077 } },
    { { 0, -1087163580, 0, 0, 0, 0, 1066192077 } },
    { { -1098907648, -1105618534, -1098907648, 0, 1092616192, 0, 1065353216 } },
    { { -1098907648, -1083808120, -1098907648, 0, 0, 0, 1065353216 } },
    { { 0, -1082130432, 0, 0, 0, 0, 1065353216 } },
    { { -1102263091, -1069547520, -1102263091, 0, 0, 0, 1066611507 } },
    { { 0, -1066821231, 0, 0, 0, 0, 1065353216 } },
    { { 0, -1066821231, 0, 0, 0, 0, 1065353216 } },
    { { -1110651699, -1065562931, -1110651699, 0, 0, 0, 1065353216 } },
    { { -1110651699, -1065562931, -1110651699, 0, 0, 0, 1065353216 } },
    { { 0, -1085485858, 0, 0, 1104150528, 0, 1061997773 } },
    { { 0, -1085485858, 0, 0, 1104150528, 0, 1061997773 } },
    { { -1092196762, -1070805811, -1092196762, 0, 0, 0, 1065353216 } },
    { { -1092196762, -1070805811, -1092196762, 0, 0, 0, 1065353216 } },
    { { -1093874483, -1068289233, -1093874483, 0, 0, 0, 1063675494 } },
    { { 1053609165, -1068079514, 1053609165, 0, 0, 0, 1066192077 } },
    { { -1119040307, -1067240661, -1119040307, 0, 0, 0, 1063675494 } },
    { { -1097229926, -1067030942, -1097229926, 0, 0, 0, 1066192077 } },
    { { 1051931443, -1069547520, 1051931443, 0, 0, 0, 1065353216 } },
    { { -1088841318, -1077097267, -1088841318, 0, 1103626240, 0, 1066192077 } },
    { { 0, -1070176661, 0, 0, 1075838976, 0, 1066192077 } },
    { { 0, -1072483537, 0, 0, 0, 0, 1065353216 } },
    { { 1041865114, -1070805820, 1041865114, 0, 0, 0, 1065353216 } },
    { { 1028443341, -1072273818, 1028443341, 0, 0, 0, 1065353216 } },
    { { -1105618534, -1071225242, -1105618534, 0, 0, 0, 1065353216 } },
    { { -1092196762, -1071015531, -1092196762, 0, 0, 0, 1065353216 } },
    { { -1119040307, -1071015526, -1119040307, 0, 1135067136, 0, 1065353216 } },
    { { 0, -1071854391, 0, 0, 0, 0, 1067030938 } },
    { { 1050253722, -1067030946, 1050253722, 0, 0, 0, 1065353216 } },
    { { 1036831949, -1068708663, 1036831949, 0, 0, 0, 1065353216 } },
    { { -2147483648, -1064828932, -2147483648, 0, 0, 0, 1065353216 } },
    { { 1028443341, -1069757239, 1028443341, 0, 1134952448, 0, 1061997773 } },
    { { -1093874483, -1072693244, -1093874483, 0, 1135378432, 0, 1065353216 } },
    { { -1097229926, -1073322394, -1097229926, 0, 0, 0, 1066192077 } },
    { { -1110651699, -1069128098, -1110651699, 0, 0, 0, 1065353216 } },
    { { -1105618400, -1066821222, -1105618400, 0, 0, 0, 1067030938 } },
    { { 0, -1069757244, 0, 0, 0, 0, 1065353216 } },
    { { -1098907648, -1068498944, -1098907648, 0, 1134755840, 0, 1065353216 } },
    { { -1092196762, -1066192085, -1092196762, 0, 0, 0, 1065353216 } },
    { { 0, -1068918374, 0, 0, 0, 0, 1066192077 } },
    { { 0, -1069966959, 0, 0, 0, 0, 1066192077 } },
    { { 1050253722, -1070386377, 1050253722, 0, 0, 0, 1065353216 } },
    { { 1045220557, -1070176666, 1045220557, 0, 0, 0, 1066192077 } },
    { { 0, -1070386381, 0, 0, 0, 0, 1066192077 } },
    { { 0, -1069757244, 0, 0, 0, 0, 1066192077 } },
    { { 1058642330, -1068918374, 1058642330, 0, 0, 0, 1065353216 } },
    { { -1105618534, -1067660087, -1105618534, 0, 0, 0, 1067030938 } },
    { { 1055286886, -1069547520, 1055286886, 0, 0, 0, 1065353216 } },
    { { 0, -1069337805, 0, 0, 0, 0, 1065353216 } },
    { { 0, -1069337805, 0, 0, 0, 0, 1065353216 } },
    { { -1102263091, -1071644676, -1102263091, 0, 0, 0, 1065353216 } },
    { { 0, -1073741832, 0, 0, 0, 0, 1066192077 } },
    { { -1110651699, -1069337809, -1110651699, 0, 1135558656, 0, 1064514355 } },
    { { -1095552205, -1065772646, -1095552205, 0, 0, 0, 1065353216 } },
    { { -1095552205, -1065772646, -1095552205, 0, 0, 0, 1065353216 } },
    { { -1092196762, -1073532113, -1092196762, 0, 0, 0, 1065353216 } },
    { { -1090519040, -1066192081, -1090519040, 0, 0, 0, 1065353224 } },
    { { -1119040307, -1069337813, -1119040307, 0, 0, 0, 1065353216 } },
    { { -1093874483, -1071015526, -1093874483, 0, 0, 0, 1065353224 } },
    { { -1092196762, -1071015526, -1092196762, 0, 0, 0, 1065353224 } },
    { { -1089680162, -1065562931, -1089680162, 0, 0, 0, 1065353216 } },
    { { 0, -1069337809, 0, 0, 0, 0, 1063675494 } },
    { { 0, -1073741832, 0, 0, 0, 0, 1066192077 } },
    { { -1102263091, -1071854387, -1102263091, 0, 0, 0, 1065353224 } },
    { { 0, -1069547520, 0, 1073741824, 0, 0, 1067450368 } },
    { { 1060320051, -1090519040, 1060320051, 0, 1134559232, 1135149056, 1067030938 } },
    { { -1075838976, -1075419546, -1075838976, 1134854144, 0, 1134641152, 1063675494 } },
    { { 0, 0, 0, 1097859072, 1126825984, 0, 1071644672 } },
    { { 1051931443, -1071015526, 1051931443, 1135820800, 1135509504, 0, 1063675494 } },
    { { 1028443341, -1072273818, 1028443341, 1056964608, 1135738880, 1089470464, 1065353216 } },
    { { -1105618534, -1072483533, -1105618534, 1073741824, 1134411776, 1069547520, 1061997773 } },
    { { 1051931443, -1089680179, 1051931443, 1073741824, 1134411776, 1069547520, 1061997773 } },
    { { 1045220557, -1070176666, 1045220557, 1093140480, 1134821376, 0, 1066611507 } },
    { { 0, -1087163597, 0, 1107558400, 1110704128, 0, 1062836634 } },
    { { 0, -1073112678, 0, 1101791232, 1135263744, 1135755264, 1067869798 } },
    { { 0, 0, 0, 0, 0, 0, 1050253722 } }
};
const int g_charaIconIds[13] = {
    7459, 7460, 7469, 7463, 7471, 7468, 7470, 7464,
    7461, 7467, 7465, 7462, 7466
};



extern char lbl_806D74C4[];
extern char lbl_806D74CC[];
extern char lbl_806D74D4[];
extern char lbl_806D74DC[];
extern char lbl_806D74E4[];
extern char lbl_806D74EC[];
extern char lbl_806D74F4[];
extern char lbl_806D74FC[];
extern char lbl_806D7504[];
extern char lbl_806D750C[];
extern char lbl_806D7514[];
extern char lbl_806D751C[];
extern char lbl_806D7524[];
extern char lbl_806D752C[];
extern char lbl_806D7534[];
extern char lbl_806D753C[];
extern char lbl_806D7544[];
extern char lbl_806D754C[];
extern char lbl_806D7554[];
extern char lbl_806D755C[];
extern char lbl_806D7564[];
extern char lbl_806D756C[];
extern char lbl_806D7574[];
extern char lbl_806D757C[];
extern char lbl_806D7584[];
extern char lbl_806D758C[];
extern char lbl_806D7594[];
extern char lbl_806D759C[];
extern char lbl_806D75A4[];
extern char lbl_806D75AC[];
extern char lbl_806D75B4[];
extern char lbl_806D75BC[];
extern char lbl_806D75C4[];
extern char lbl_806D75CC[];
extern char lbl_806D75D4[];
extern char lbl_806D75DC[];
extern char lbl_806D75E0[];
extern char lbl_806D75E8[];
extern char lbl_806D75EC[];
extern char lbl_806D75F0[];
extern char lbl_806D75F8[];
extern char lbl_806D75FC[];
extern char lbl_806D7604[];
extern char lbl_806D760C[];
extern char lbl_806D7614[];
extern char lbl_806D761C[];
extern char lbl_806D7624[];
extern char lbl_806D762C[];
extern char lbl_806D7634[];
extern char lbl_806D763C[];
extern char lbl_806D7640[];
extern char lbl_806D7648[];
extern char lbl_806D764C[];
extern char lbl_806D7654[];
extern char lbl_806D7658[];
extern char lbl_806D765C[];
extern char lbl_806D7660[];
extern char lbl_806D7668[];
/* Per-language texture names of the course and cup labels (.data), and
 * the fallback (.sdata). */
void *g_courseLangTextures[0xA0][2] = {
    (void *)&lbl_8035C6E0,
    (void *)&lbl_806D74C4,
    (void *)&lbl_8035C6EC,
    (void *)&lbl_806D74CC,
    (void *)&lbl_8035C6F8,
    (void *)&lbl_806D74D4,
    (void *)&lbl_8035C704,
    (void *)&lbl_806D74DC,
    (void *)&lbl_806D74E4,
    (void *)&lbl_806D74EC,
    (void *)&lbl_8035C710,
    (void *)&lbl_806D74F4,
    (void *)&lbl_806D74FC,
    (void *)&lbl_806D7504,
    (void *)&lbl_806D750C,
    (void *)&lbl_806D7514,
    (void *)&lbl_806D751C,
    (void *)&lbl_806D7524,
    (void *)&lbl_8035C71C,
    (void *)&lbl_806D752C,
    (void *)&lbl_8035C728,
    (void *)&lbl_8035C738,
    (void *)&lbl_8035C744,
    (void *)&lbl_806D7534,
    (void *)&lbl_8035C750,
    (void *)&lbl_806D753C,
    (void *)&lbl_8035C75C,
    (void *)&lbl_8035C76C,
    (void *)&lbl_8035C778,
    (void *)&lbl_806D7544,
    (void *)&lbl_8035C784,
    (void *)&lbl_806D754C,
    (void *)&lbl_8035C790,
    (void *)&lbl_8035C79C,
    (void *)&lbl_8035C7A8,
    (void *)&lbl_806D7554,
    (void *)&lbl_8035C7B4,
    (void *)&lbl_806D755C,
    (void *)&lbl_8035C7C0,
    (void *)&lbl_806D7564,
    (void *)&lbl_8035C7CC,
    (void *)&lbl_806D756C,
    (void *)&lbl_8035C7A8,
    (void *)&lbl_806D7554,
    (void *)&lbl_8035C7B4,
    (void *)&lbl_806D755C,
    (void *)&lbl_8035C7C0,
    (void *)&lbl_806D7564,
    (void *)&lbl_8035C7CC,
    (void *)&lbl_806D756C,
    (void *)&lbl_8035C7D8,
    (void *)&lbl_8035C7E8,
    (void *)&lbl_8035C7F4,
    (void *)&lbl_806D7574,
    (void *)&lbl_8035C800,
    (void *)&lbl_8035C810,
    (void *)&lbl_8035C81C,
    (void *)&lbl_8035C830,
    (void *)&lbl_8035C83C,
    (void *)&lbl_8035C84C,
    (void *)&lbl_8035C858,
    (void *)&lbl_8035C86C,
    (void *)&lbl_8035C878,
    (void *)&lbl_8035C888,
    (void *)&lbl_8035C894,
    (void *)&lbl_8035C8A8,
    (void *)&lbl_8035C8B4,
    (void *)&lbl_8035C8C4,
    (void *)&lbl_8035C8D0,
    (void *)&lbl_8035C8DC,
    (void *)&lbl_8035C8E8,
    (void *)&lbl_8035C8F8,
    (void *)&lbl_8035C904,
    (void *)&lbl_8035C918,
    (void *)&lbl_8035C928,
    (void *)&lbl_8035C938,
    (void *)&lbl_8035C948,
    (void *)&lbl_8035C95C,
    (void *)&lbl_8035C96C,
    (void *)&lbl_8035C980,
    (void *)&lbl_8035C98C,
    (void *)&lbl_8035C9A0,
    (void *)&lbl_8035C9B0,
    (void *)&lbl_8035C9C4,
    (void *)&lbl_8035C9D4,
    (void *)&lbl_8035C9E4,
    (void *)&lbl_8035C9F0,
    (void *)&lbl_8035CA04,
    (void *)&lbl_8035CA14,
    (void *)&lbl_8035CA28,
    (void *)&lbl_8035CA38,
    (void *)&lbl_8035CA4C,
    (void *)&lbl_8035CA5C,
    (void *)&lbl_8035CA74,
    (void *)&lbl_8035CA84,
    (void *)&lbl_8035CA98,
    (void *)&lbl_8035CAA8,
    (void *)&lbl_8035CABC,
    (void *)&lbl_8035CACC,
    (void *)&lbl_8035CADC,
    (void *)&lbl_8035CAE8,
    (void *)&lbl_8035CAF8,
    (void *)&lbl_8035CB08,
    (void *)&lbl_8035CB18,
    (void *)&lbl_8035CB24,
    (void *)&lbl_8035CB38,
    (void *)&lbl_8035CB48,
    (void *)&lbl_8035CB5C,
    (void *)&lbl_8035CB68,
    (void *)&lbl_8035CB80,
    (void *)&lbl_8035CB94,
    (void *)&lbl_8035CBA8,
    (void *)&lbl_8035CBB8,
    (void *)&lbl_8035CBD0,
    (void *)&lbl_806D757C,
    (void *)&lbl_806D7584,
    (void *)&lbl_806D758C,
    (void *)&lbl_806D7594,
    (void *)&lbl_8035CBE0,
    (void *)&lbl_806D759C,
    (void *)&lbl_8035CBEC,
    (void *)&lbl_8035CC00,
    (void *)&lbl_8035CBEC,
    (void *)&lbl_8035CC00,
    (void *)&lbl_8035CC14,
    (void *)&lbl_8035CC38,
    (void *)&lbl_8035CC4C,
    (void *)&lbl_8035CC58,
    (void *)&lbl_8035CC64,
    (void *)&lbl_8035CC74,
    (void *)&lbl_8035CC88,
    (void *)&lbl_8035CCAC,
    (void *)&lbl_8035CCC4,
    (void *)&lbl_8035CCDC,
    (void *)&lbl_8035CCF0,
    (void *)&lbl_8035CD20,
    (void *)&lbl_806D75A4,
    (void *)&lbl_806D75AC,
    (void *)&lbl_806D75B4,
    (void *)&lbl_806D75BC,
    (void *)&lbl_8035CD40,
    (void *)&lbl_8035CD50,
    (void *)&lbl_8035CD5C,
    (void *)&lbl_806D75C4,
    (void *)&lbl_8035CD68,
    (void *)&lbl_8035CD78,
    (void *)&lbl_8035CD84,
    (void *)&lbl_8035CD90,
    (void *)&lbl_806D75CC,
    (void *)&lbl_8035CD9C,
    (void *)&lbl_8035CDA8,
    (void *)&lbl_8035CDC0,
    (void *)&lbl_8035CDD4,
    (void *)&lbl_8035CDE0,
    (void *)&lbl_8035CDF0,
    (void *)&lbl_8035CE14,
    (void *)&lbl_8035CE2C,
    (void *)&lbl_8035CE50,
    (void *)&lbl_8035CE68,
    (void *)&lbl_806D74C0,
    (void *)&lbl_8035CE74,
    (void *)&lbl_806D74C0,
    (void *)&lbl_8035CE80,
    (void *)&lbl_8035CEA0,
    (void *)&lbl_8035CEC8,
    (void *)&lbl_8035CED4,
    (void *)&lbl_806D75D4,
    (void *)&lbl_806D75DC,
    (void *)&lbl_806D75E0,
    (void *)&lbl_806D75E8,
    (void *)&lbl_8035CEE4,
    (void *)&lbl_8035CF00,
    (void *)&lbl_8035CF18,
    (void *)&lbl_8035CF2C,
    (void *)&lbl_8035CF5C,
    (void *)&lbl_8035CF78,
    (void *)&lbl_8035CF88,
    (void *)&lbl_806D75EC,
    (void *)&lbl_8035CF18,
    (void *)&lbl_8035CF98,
    (void *)&lbl_8035CF5C,
    (void *)&lbl_8035CFB4,
    (void *)&lbl_8035CF88,
    (void *)&lbl_8035CF78,
    (void *)&lbl_8035CFC8,
    (void *)&lbl_8035CFDC,
    (void *)&lbl_8035CFEC,
    (void *)&lbl_8035D008,
    (void *)&lbl_8035D018,
    (void *)&lbl_8035D034,
    (void *)&lbl_8035D044,
    (void *)&lbl_8035D05C,
    (void *)&lbl_8035D06C,
    (void *)&lbl_8035D08C,
    (void *)&lbl_806D75F0,
    (void *)&lbl_8035D0AC,
    (void *)&lbl_8035D0C4,
    (void *)&lbl_806D75F8,
    (void *)&lbl_8035D0DC,
    (void *)&lbl_8035D0F0,
    (void *)&lbl_8035D108,
    (void *)&lbl_806D75F8,
    (void *)&lbl_8035D124,
    (void *)&lbl_8035D140,
    (void *)&lbl_8035D160,
    (void *)&lbl_8035D184,
    (void *)&lbl_8035D19C,
    (void *)&lbl_8035D1AC,
    (void *)&lbl_8035D1BC,
    (void *)&lbl_8035D1CC,
    (void *)&lbl_806D75FC,
    (void *)&lbl_8035D1E0,
    (void *)&lbl_8035D1EC,
    (void *)&lbl_8035D1F8,
    (void *)&lbl_8035D20C,
    (void *)&lbl_8035D22C,
    (void *)&lbl_8035D254,
    (void *)&lbl_8035D26C,
    (void *)&lbl_8035D280,
    (void *)&lbl_8035D298,
    (void *)&lbl_8035D2A4,
    (void *)&lbl_8035D2B4,
    (void *)&lbl_8035D2C4,
    (void *)&lbl_8035D2E0,
    (void *)&lbl_8035D2F8,
    (void *)&lbl_8035D308,
    (void *)&lbl_8035D314,
    (void *)&lbl_8035D32C,
    (void *)&lbl_8035D340,
    (void *)&lbl_8035D298,
    (void *)&lbl_806D7604,
    (void *)&lbl_806D760C,
    (void *)&lbl_8035D350,
    (void *)&lbl_8035D384,
    (void *)&lbl_8035D3B0,
    (void *)&lbl_8035D3DC,
    (void *)&lbl_8035D404,
    (void *)&lbl_806D75F8,
    (void *)&lbl_8035D410,
    (void *)&lbl_806D7614,
    (void *)&lbl_806D761C,
    (void *)&lbl_806D7624,
    (void *)&lbl_806D762C,
    (void *)&lbl_806D74C0,
    (void *)&lbl_806D75A4,
    (void *)&lbl_806D75AC,
    (void *)&lbl_8035CD68,
    (void *)&lbl_8035D41C,
    (void *)&lbl_8035D428,
    (void *)&lbl_8035D438,
    (void *)&lbl_806D75B4,
    (void *)&lbl_806D75BC,
    (void *)&lbl_8035D444,
    (void *)&lbl_8035D454,
    (void *)&lbl_8035D470,
    (void *)&lbl_806D7634,
    (void *)&lbl_8035D47C,
    (void *)&lbl_8035D454,
    (void *)&lbl_8035D498,
    (void *)&lbl_8035D4AC,
    (void *)&lbl_8035D4BC,
    (void *)&lbl_8035D4CC,
    (void *)&lbl_8035D4E0,
    (void *)&lbl_8035D4F0,
    (void *)&lbl_8035D504,
    (void *)&lbl_806D763C,
    (void *)&lbl_8035D510,
    (void *)&lbl_8035D51C,
    (void *)&lbl_806D7640,
    (void *)&lbl_806D763C,
    (void *)&lbl_8035D52C,
    (void *)&lbl_8035D568,
    (void *)&lbl_8035D594,
    (void *)&lbl_8035D5E0,
    (void *)&lbl_8035D624,
    (void *)&lbl_8035D668,
    (void *)&lbl_8035D254,
    (void *)&lbl_8035D26C,
    (void *)&lbl_8035D6A8,
    (void *)&lbl_8035D6B4,
    (void *)&lbl_8035D6C0,
    (void *)&lbl_8035D6D0,
    (void *)&lbl_8035D6E0,
    (void *)&lbl_8035D6EC,
    (void *)&lbl_8035D700,
    (void *)&lbl_8035D70C,
    (void *)&lbl_8035D718,
    (void *)&lbl_8035D728,
    (void *)&lbl_806D7648,
    (void *)&lbl_806D74C0,
    (void *)&lbl_8035D734,
    (void *)&lbl_806D764C,
    (void *)&lbl_806D7654,
    (void *)&lbl_806D74C0,
    (void *)&lbl_806D7658,
    (void *)&lbl_806D765C,
    (void *)&lbl_806D7660,
    (void *)&lbl_806D7668,
    (void *)&lbl_8035D740,
    (void *)&lbl_8035D764,
    (void *)&lbl_8035D778,
    (void *)&lbl_8035D798,
    (void *)&lbl_8035D7B4,
    (void *)&lbl_8035D7D8,
    (void *)&lbl_8035D7E8,
    (void *)&lbl_8035D80C,
    (void *)&lbl_8035D83C,
    (void *)&lbl_8035D854,
    (void *)&lbl_8035D870,
    (void *)&lbl_8035D888,
    (void *)&lbl_8035D894,
    (void *)&lbl_8035D8BC,
    (void *)&lbl_8035D8E4,
    (void *)&lbl_8035D908,
    (void *)&lbl_8035D91C,
    (void *)&lbl_8035D944,
    (void *)&lbl_8035D958,
    (void *)&lbl_8035D980,
    (void *)&lbl_8035D99C,
    (void *)&lbl_8035D9B4
};
void *g_courseTextureDefault = (void *)&lbl_806D74C0;

extern int isJapanese(void);

Entry1C *Item_GetDisplayXform(int id) {
    if (id > 0 && id < 0x115) {
        return (Entry1C *)&CourseTables_rodata_8035E260[id];
    }
    return (Entry1C *)CourseTables_rodata_8035C6C4;
}

Entry10 *ItemClass_GetColor(int id) {
    if (id < 0 || id >= 4) {
        return 0;
    }
    return (Entry10 *)&g_itemClassColors[id];
}

int Cup_GetSpriteResource(int course, int a, int b) {
    int idx;
    if (course <= 0 || course >= 0x11) {
        return -1;
    }
    if (a <= -1 || a >= 2) {
        return -1;
    }
    if (b < 0 || b >= 4) {
        return -1;
    }
    if (course >= 9) {
        idx = course - 9;
    } else {
        idx = course - 1;
    }
    return CourseTables_rodata_8035E120[idx][a][b];
}

int Cup_GetModelResource(int course, int a) {
    int idx;
    if (course <= 0 || course >= 0x11) {
        return -1;
    }
    if (a < 0 || a >= 2) {
        return -1;
    }
    if (course >= 9) {
        idx = course - 9;
    } else {
        idx = course - 1;
    }
    return CourseTables_rodata_8035E0E0[idx][a];
}

int Chara_GetIconId(int id) {
    if (id < 0 || id >= 0xD) {
        return -1;
    }
    return g_charaIconIds[id];
}

#include "game/types/BackupData.h"
extern BackupData g_backupData;
extern unsigned char IsCardValid(void);

void *Course_GetTexture(int course, int kind, int lang)
{
    int idx;
    const CourseTexRow *row;

    if (course <= 0 || course >= 0x11) {
        return g_courseTextureDefault;
    }
    if (kind < 0 || kind >= 5) {
        return g_courseTextureDefault;
    }
    if (lang < 0) {
        lang = isJapanese();
    }
    if (course >= 9) {
        idx = course - 9;
    } else {
        idx = course - 1;
    }
    if (!g_backupData.region) {
        row = lbl_8035DBA0;
        return row[idx].tex[kind];
    }
    if (IsCardValid() == 1) {
        row = lbl_8035DE44;
        return row[idx].tex[kind];
    }
    row = lbl_8035E020;
    return row[idx].tex[kind];
}


void *Course_GetName(int id, int kind, int lang) {
    if (id < 1 || id > 8) {
        return g_courseTextureDefault;
    }
    if (kind < 0 || kind >= 2) {
        return g_courseTextureDefault;
    }
    if (lang < 0) {
        lang = isJapanese();
    }
    return g_courseLangTextures[0x28 + id + kind * 8][lang];
}

void *Cup_GetName(int id, int lang) {
    if (id < 1 || id > 8) {
        return g_courseTextureDefault;
    }
    if (lang < 0) {
        lang = isJapanese();
    }
    return g_courseLangTextures[id + 0x18][lang];
}

void *Round_GetName(int id, int lang) {
    if (id < 0 || id >= 8) {
        return g_courseTextureDefault;
    }
    if (lang < 0) {
        lang = isJapanese();
    }
    return g_courseLangTextures[id + 0x11][lang];
}

void *Chara_GetName(int id, int lang) {
    if (id < 0 || id >= 0xD) {
        return g_courseTextureDefault;
    }
    if (lang < 0) {
        lang = isJapanese();
    }
    return g_courseLangTextures[id + 4][lang];
}
