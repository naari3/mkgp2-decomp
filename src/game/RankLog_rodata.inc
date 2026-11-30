/* RankLog read-only data, ordered by original address. */
#include "game/types/Int4.h"
#include "game/types/Vec.h"

extern char lbl_806D4A44[];
extern char lbl_806D4A48[];
extern char lbl_806D4A50[];
extern char lbl_806D4A58[];
extern char lbl_806D4A60[];
extern char lbl_806D4A68[];
extern char lbl_806D4A70[];
extern char lbl_806D4A78[];
extern char lbl_806D4A80[];
extern char lbl_806D4A88[];
extern char lbl_806D4A90[];
extern char lbl_806D4A98[];
extern char lbl_806D4AA0[];
extern char lbl_806D4AA8[];
extern char lbl_806D4AB0[];
extern char lbl_806D4AB8[];
extern char lbl_806D4AC0[];
extern char lbl_806D4AC8[];
extern char lbl_806D4AD0[];
extern char lbl_806D4AD8[];
extern char lbl_806D4AE0[];
extern char lbl_806D4AE8[];
extern char lbl_806D4AF0[];
extern char lbl_806D4AF8[];
extern char lbl_806D4B00[];
extern char lbl_806D4B08[];
extern char lbl_806D4B10[];
extern char lbl_806D4B18[];
extern char lbl_806D4B20[];
extern char lbl_806D4B28[];
extern char lbl_806D4B30[];
extern char lbl_806D4B38[];
extern char lbl_806D4B40[];
extern char lbl_806D4B48[];
extern char lbl_806D4B50[];
extern char lbl_806D4B58[];
extern char lbl_806D4B60[];
extern char lbl_806D4B68[];
extern char lbl_806D4B70[];
extern char lbl_806D4B78[];
extern char lbl_806D4B80[];
extern char lbl_806D4B88[];
extern char lbl_806D4B90[];
extern char lbl_806D4B98[];
extern char lbl_806D4BA0[];
extern char lbl_806D4BA8[];
extern char lbl_806D4BB0[];
extern char lbl_806D4BB4[];
extern char lbl_806D4BBC[];
extern char lbl_806D4BC4[];
extern char lbl_806D4BCC[];
extern char lbl_806D4BD4[];
extern char lbl_806D4BDC[];
extern char lbl_806D4BE4[];
extern char lbl_806D4BEC[];
extern char lbl_806D4BF4[];
extern char lbl_806D4BFC[];
extern char lbl_806D4C04[];
extern char lbl_806D4C0C[];
extern char lbl_806D4C14[];
extern char lbl_806D4C1C[];
extern char lbl_806D4C24[];
extern char lbl_806D4C2C[];
extern char lbl_806D4C34[];
extern char lbl_806D4C3C[];
extern char lbl_806D4C44[];
extern char lbl_806D4C4C[];
extern char lbl_806D4C54[];
extern char lbl_806D4C58[];
extern char lbl_806D4C60[];
extern char lbl_806D4C68[];
extern char lbl_806D4C70[];
extern char lbl_806D4C78[];
extern char lbl_806D4C80[];
extern char lbl_806D4C88[];
extern char lbl_806D4C90[];
extern char lbl_806D4C98[];
extern char lbl_806D4CA0[];
extern char lbl_806D4CA8[];
extern char lbl_806D4CB0[];
extern char lbl_806D4CB8[];
extern char lbl_806D4CC0[];
extern char lbl_806D4CC8[];
extern char lbl_806D4CD0[];
extern char lbl_806D4CD8[];
extern char lbl_806D4CE0[];
extern char lbl_806D4CE8[];
extern char lbl_806D4CF0[];
extern char lbl_806D4CF8[];
extern char lbl_806D4D00[];
extern char lbl_806D4D08[];
extern char lbl_806D4D10[];
extern char lbl_806D4D18[];
extern char lbl_806D4D20[];
extern char lbl_806D4D28[];
extern char lbl_806D4D30[];
extern char lbl_806D4D38[];
extern char lbl_806D4D40[];
extern char lbl_806D4D48[];
extern char lbl_806D4D50[];
extern char lbl_806D4D58[];
extern char lbl_806D4D60[];
extern char lbl_806D4D68[];
extern char lbl_806D4D70[];
extern char lbl_806D4D78[];
extern char lbl_806D4D80[];
extern char lbl_806D4D88[];
extern char lbl_806D4D90[];
extern char lbl_806D4D98[];
extern char lbl_806D4DA0[];
extern char lbl_806D4DA8[];
extern char lbl_806D4DB0[];
extern char lbl_806D4DB8[];
extern char lbl_806D4DC0[];

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct data_80411B18_rodata_80324F94_Pool {
    char s_000[12];
} data_80411B18_rodata_80324F94_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct data_80411B18_rodata_80324FA0_Pool {
    char s_000[12];
} data_80411B18_rodata_80324FA0_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct data_80411B18_rodata_80324FB8_Pool {
    char s_000[12];
} data_80411B18_rodata_80324FB8_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct data_80411B18_rodata_80324FC4_Pool {
    char s_000[12];
} data_80411B18_rodata_80324FC4_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct data_80411B18_rodata_80324FD0_Pool {
    char s_000[12];
} data_80411B18_rodata_80324FD0_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct data_80411B18_rodata_80324FDC_Pool {
    char s_000[12];
} data_80411B18_rodata_80324FDC_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct data_80411B18_rodata_80324FE8_Pool {
    char s_000[12];
} data_80411B18_rodata_80324FE8_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct data_80411B18_rodata_80324FF4_Pool {
    char s_000[12];
} data_80411B18_rodata_80324FF4_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct data_80411B18_rodata_80325000_Pool {
    char s_000[12];
} data_80411B18_rodata_80325000_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct data_80411B18_rodata_8032500C_Pool {
    char s_000[12];
} data_80411B18_rodata_8032500C_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct data_80411B18_rodata_80325018_Pool {
    char s_000[12];
} data_80411B18_rodata_80325018_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct data_80411B18_rodata_80325024_Pool {
    char s_000[12];
} data_80411B18_rodata_80325024_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct data_80411B18_rodata_80325030_Pool {
    char s_000[12];
} data_80411B18_rodata_80325030_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct data_80411B18_rodata_8032503C_Pool {
    char s_000[12];
} data_80411B18_rodata_8032503C_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct data_80411B18_rodata_80325054_Pool {
    char s_000[12];
} data_80411B18_rodata_80325054_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct data_80411B18_rodata_80325060_Pool {
    char s_000[12];
} data_80411B18_rodata_80325060_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct data_80411B18_rodata_80325078_Pool {
    char s_000[12];
} data_80411B18_rodata_80325078_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct data_80411B18_rodata_8032509C_Pool {
    char s_000[12];
} data_80411B18_rodata_8032509C_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct data_80411B18_rodata_803250D8_Pool {
    char s_000[12];
} data_80411B18_rodata_803250D8_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct data_80411B18_rodata_803250E4_Pool {
    char s_000[12];
} data_80411B18_rodata_803250E4_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct data_80411B18_rodata_803250FC_Pool {
    char s_000[12];
} data_80411B18_rodata_803250FC_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct data_80411B18_rodata_80325114_Pool {
    char s_000[12];
} data_80411B18_rodata_80325114_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct data_80411B18_rodata_8032512C_Pool {
    char s_000[12];
} data_80411B18_rodata_8032512C_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct data_80411B18_rodata_80325138_Pool {
    char s_000[12];
} data_80411B18_rodata_80325138_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80325150_Pool {
    char s_000[20];
} lbl_80325150_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80325174_Pool {
    char s_000[24];
} lbl_80325174_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8032519C_Pool {
    char s_000[20];
} lbl_8032519C_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_803251C0_Pool {
    char s_000[20];
} lbl_803251C0_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_803251E4_Pool {
    char s_000[24];
} lbl_803251E4_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8032520C_Pool {
    char s_000[20];
} lbl_8032520C_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80325230_Pool {
    char s_000[20];
} lbl_80325230_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80325250_Pool {
    char s_000[24];
} lbl_80325250_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80325278_Pool {
    char s_000[20];
} lbl_80325278_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8032529C_Pool {
    char s_000[20];
} lbl_8032529C_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_803252C0_Pool {
    char s_000[24];
} lbl_803252C0_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_803252E8_Pool {
    char s_000[20];
} lbl_803252E8_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8032530C_Pool {
    char s_000[20];
} lbl_8032530C_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80325330_Pool {
    char s_000[20];
} lbl_80325330_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80325354_Pool {
    char s_000[24];
} lbl_80325354_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80325380_Pool {
    char s_000[16];
} lbl_80325380_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_803253A0_Pool {
    char s_000[20];
} lbl_803253A0_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_803253C4_Pool {
    char s_000[24];
} lbl_803253C4_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_803253F0_Pool {
    char s_000[20];
} lbl_803253F0_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80325418_Pool {
    char s_000[24];
} lbl_80325418_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80325444_Pool {
    char s_000[24];
} lbl_80325444_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80325470_Pool {
    char s_000[20];
} lbl_80325470_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80325498_Pool {
    char s_000[24];
} lbl_80325498_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_803254C8_Pool {
    char s_000[20];
} lbl_803254C8_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_803254EC_Pool {
    char s_000[20];
} lbl_803254EC_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80325514_Pool {
    char s_000[24];
} lbl_80325514_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80325540_Pool {
    char s_000[20];
} lbl_80325540_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80325568_Pool {
    char s_000[24];
} lbl_80325568_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80325594_Pool {
    char s_000[20];
} lbl_80325594_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_803255B8_Pool {
    char s_000[20];
} lbl_803255B8_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_803255DC_Pool {
    char s_000[24];
} lbl_803255DC_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80325608_Pool {
    char s_000[16];
} lbl_80325608_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80325628_Pool {
    char s_000[20];
} lbl_80325628_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8032564C_Pool {
    char s_000[24];
} lbl_8032564C_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80325678_Pool {
    char s_000[20];
} lbl_80325678_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_803256A0_Pool {
    char s_000[24];
} lbl_803256A0_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_803256CC_Pool {
    char s_000[24];
} lbl_803256CC_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_803256F8_Pool {
    char s_000[20];
} lbl_803256F8_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80325720_Pool {
    char s_000[24];
} lbl_80325720_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8032574C_Pool {
    char s_000[20];
} lbl_8032574C_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80325770_Pool {
    char s_000[20];
} lbl_80325770_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80325798_Pool {
    char s_000[24];
} lbl_80325798_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_803257C4_Pool {
    char s_000[20];
} lbl_803257C4_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_803257EC_Pool {
    char s_000[24];
} lbl_803257EC_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80325818_Pool {
    char s_000[20];
} lbl_80325818_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80325858_Pool {
    char s_000[16];
} lbl_80325858_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80325874_Pool {
    char s_000[16];
} lbl_80325874_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80325890_Pool {
    char s_000[12];
} lbl_80325890_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8032589C_Pool {
    char s_000[16];
} lbl_8032589C_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_803258B8_Pool {
    char s_000[12];
} lbl_803258B8_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_803258C4_Pool {
    char s_000[16];
} lbl_803258C4_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_803258D4_Pool {
    char s_000[12];
} lbl_803258D4_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_803258E0_Pool {
    char s_000[12];
} lbl_803258E0_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_803258EC_Pool {
    char s_000[12];
} lbl_803258EC_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_803258F8_Pool {
    char s_000[12];
} lbl_803258F8_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80325904_Pool {
    char s_000[16];
} lbl_80325904_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80325914_Pool {
    char s_000[16];
} lbl_80325914_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80325924_Pool {
    char s_000[12];
} lbl_80325924_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80325930_Pool {
    char s_000[12];
} lbl_80325930_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8032593C_Pool {
    char s_000[12];
} lbl_8032593C_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80325948_Pool {
    char s_000[16];
} lbl_80325948_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80325958_Pool {
    char s_000[12];
} lbl_80325958_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80325970_Pool {
    char s_000[16];
} lbl_80325970_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8032598C_Pool {
    char s_000[12];
} lbl_8032598C_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_803259A4_Pool {
    char s_000[16];
} lbl_803259A4_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_803259C0_Pool {
    char s_000[16];
} lbl_803259C0_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_803259DC_Pool {
    char s_000[12];
} lbl_803259DC_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80325A00_Pool {
    char s_000[12];
} lbl_80325A00_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80325A18_Pool {
    char s_000[12];
} lbl_80325A18_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80325A60_Pool {
    char s_000[16];
} lbl_80325A60_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80325A7C_Pool {
    char s_000[16];
} lbl_80325A7C_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80325A98_Pool {
    char s_000[16];
} lbl_80325A98_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80325AB4_Pool {
    char s_000[16];
} lbl_80325AB4_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80325AD0_Pool {
    char s_000[16];
} lbl_80325AD0_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80325AEC_Pool {
    char s_000[16];
} lbl_80325AEC_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80325B08_Pool {
    char s_000[16];
} lbl_80325B08_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80325B24_Pool {
    char s_000[16];
} lbl_80325B24_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80325B40_Pool {
    char s_000[16];
} lbl_80325B40_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80325B5C_Pool {
    char s_000[16];
} lbl_80325B5C_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80325B78_Pool {
    char s_000[16];
} lbl_80325B78_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80325B94_Pool {
    char s_000[16];
} lbl_80325B94_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80325BB0_Pool {
    char s_000[16];
} lbl_80325BB0_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80325BCC_Pool {
    char s_000[16];
} lbl_80325BCC_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80325BDC_Pool {
    char s_000[16];
} lbl_80325BDC_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80325BF8_Pool {
    char s_000[16];
} lbl_80325BF8_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80325C14_Pool {
    char s_000[16];
} lbl_80325C14_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80325C30_Pool {
    char s_000[16];
} lbl_80325C30_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80325C4C_Pool {
    char s_000[12];
} lbl_80325C4C_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80325C64_Pool {
    char s_000[12];
} lbl_80325C64_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80325C7C_Pool {
    char s_000[12];
} lbl_80325C7C_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80325C88_Pool {
    char s_000[12];
} lbl_80325C88_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80325CA0_Pool {
    char s_000[12];
} lbl_80325CA0_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80325CAC_Pool {
    char s_000[12];
} lbl_80325CAC_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80325CB8_Pool {
    char s_000[12];
} lbl_80325CB8_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80325CC4_Pool {
    char s_000[12];
} lbl_80325CC4_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80325CD0_Pool {
    char s_000[12];
} lbl_80325CD0_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80325CDC_Pool {
    char s_000[12];
} lbl_80325CDC_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80325CF4_Pool {
    char s_000[12];
} lbl_80325CF4_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80325D0C_Pool {
    char s_000[12];
} lbl_80325D0C_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80325D18_Pool {
    char s_000[12];
} lbl_80325D18_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80325D48_Pool {
    char s_000[16];
} lbl_80325D48_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80325D58_Pool {
    char s_000[16];
} lbl_80325D58_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80325D74_Pool {
    char s_000[12];
} lbl_80325D74_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80325D80_Pool {
    char s_000[12];
} lbl_80325D80_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80325D8C_Pool {
    char s_000[12];
} lbl_80325D8C_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80325DA4_Pool {
    char s_000[12];
} lbl_80325DA4_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80325DC8_Pool {
    char s_000[12];
} lbl_80325DC8_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80325DE0_Pool {
    char s_000[16];
} lbl_80325DE0_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80325DF0_Pool {
    char s_000[12];
} lbl_80325DF0_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80325DFC_Pool {
    char s_000[16];
} lbl_80325DFC_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80325E0C_Pool {
    char s_000[12];
} lbl_80325E0C_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80325E18_Pool {
    char s_000[12];
} lbl_80325E18_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80325E24_Pool {
    char s_000[12];
} lbl_80325E24_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80325E3C_Pool {
    char s_000[12];
} lbl_80325E3C_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80325E54_Pool {
    char s_000[12];
} lbl_80325E54_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80325E6C_Pool {
    char s_000[12];
} lbl_80325E6C_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80325E78_Pool {
    char s_000[12];
} lbl_80325E78_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80325E84_Pool {
    char s_000[12];
} lbl_80325E84_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80325E90_Pool {
    char s_000[16];
} lbl_80325E90_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80325EA0_Pool {
    char s_000[12];
} lbl_80325EA0_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80325EAC_Pool {
    char s_000[12];
} lbl_80325EAC_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80325EC4_Pool {
    char s_000[12];
} lbl_80325EC4_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80325ED0_Pool {
    char s_000[16];
} lbl_80325ED0_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80325EEC_Pool {
    char s_000[12];
} lbl_80325EEC_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80325EF8_Pool {
    char s_000[12];
} lbl_80325EF8_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80325F04_Pool {
    char s_000[12];
} lbl_80325F04_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80325F10_Pool {
    char s_000[16];
} lbl_80325F10_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80325F2C_Pool {
    char s_000[16];
} lbl_80325F2C_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80325F48_Pool {
    char s_000[12];
} lbl_80325F48_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80325F54_Pool {
    char s_000[12];
} lbl_80325F54_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80325F60_Pool {
    char s_000[12];
} lbl_80325F60_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80325F78_Pool {
    char s_000[16];
} lbl_80325F78_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80325F94_Pool {
    char s_000[16];
} lbl_80325F94_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80325FB0_Pool {
    char s_000[16];
} lbl_80325FB0_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80325FCC_Pool {
    char s_000[12];
} lbl_80325FCC_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80325FE4_Pool {
    char s_000[16];
} lbl_80325FE4_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80326000_Pool {
    char s_000[12];
} lbl_80326000_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80326018_Pool {
    char s_000[16];
} lbl_80326018_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80326028_Pool {
    char s_000[12];
} lbl_80326028_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80326034_Pool {
    char s_000[12];
} lbl_80326034_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80326040_Pool {
    char s_000[16];
} lbl_80326040_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80326050_Pool {
    char s_000[16];
} lbl_80326050_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_80326060_Pool {
    char s_000[12];
} lbl_80326060_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8032606C_Pool {
    char s_000[16];
} lbl_8032606C_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8032607C_Pool {
    char s_000[16];
} lbl_8032607C_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8032608C_Pool {
    char s_000[16];
} lbl_8032608C_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct lbl_8032609C_Pool {
    char s_000[16];
} lbl_8032609C_Pool;

#pragma push
#pragma explicit_zero_data on
#pragma force_active on
/* element type read off the values (all floats), not from code */
const float RankLog_rodata_80324B98[255] = {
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
const data_80411B18_rodata_80324F94_Pool data_80411B18_rodata_80324F94 = {
    "\203\213\201[\203L\201["
};
const data_80411B18_rodata_80324FA0_Pool data_80411B18_rodata_80324FA0 = {
    "\203A\203^\203b\203J\201["
};
const char lbl_80324FAC[] = "Attacker";
const data_80411B18_rodata_80324FB8_Pool data_80411B18_rodata_80324FB8 = {
    "\203h\203\211\203C\203o\201["
};
const data_80411B18_rodata_80324FC4_Pool data_80411B18_rodata_80324FC4 = {
    "\203\214\201[\203T\201["
};
const data_80411B18_rodata_80324FD0_Pool data_80411B18_rodata_80324FD0 = {
    "\203\212\201[\203_\201["
};
const data_80411B18_rodata_80324FDC_Pool data_80411B18_rodata_80324FDC = {
    "\203t\203@\203C\203^\201["
};
const data_80411B18_rodata_80324FE8_Pool data_80411B18_rodata_80324FE8 = {
    "\203}\203X\203^\201["
};
const data_80411B18_rodata_80324FF4_Pool data_80411B18_rodata_80324FF4 = {
    "\203`\203\203\203\223\203v"
};
const data_80411B18_rodata_80325000_Pool data_80411B18_rodata_80325000 = {
    "\203C\203i\203Y\203}"
};
const data_80411B18_rodata_8032500C_Pool data_80411B18_rodata_8032500C = {
    "\203T\203\200\203\211\203C"
};
const data_80411B18_rodata_80325018_Pool data_80411B18_rodata_80325018 = {
    "\203q\201[\203\215\201["
};
const data_80411B18_rodata_80325024_Pool data_80411B18_rodata_80325024 = {
    "\203q\203\215\203C\203\223"
};
const data_80411B18_rodata_80325030_Pool data_80411B18_rodata_80325030 = {
    "\203v\203\212\203\223\203X"
};
const data_80411B18_rodata_8032503C_Pool data_80411B18_rodata_8032503C = {
    "\203v\203\212\203\223\203Z\203X"
};
const char lbl_80325048[] = "Princess";
const data_80411B18_rodata_80325054_Pool data_80411B18_rodata_80325054 = {
    "\203N\203C\201[\203\223"
};
const data_80411B18_rodata_80325060_Pool data_80411B18_rodata_80325060 = {
    "\203J\203C\203U\201["
};
const char lbl_8032506C[] = "Conqueror";
const data_80411B18_rodata_80325078_Pool data_80411B18_rodata_80325078 = {
    "\203}\203\212\203J\226\274\220l"
};
const char lbl_80325084[] = "Lone Wolf";
const char lbl_80325090[] = "WarMachine";
const data_80411B18_rodata_8032509C_Pool data_80411B18_rodata_8032509C = {
    "\226\\\221\226\227\361\216\324"
};
const char lbl_803250A8[] = "TrainFleet";
const char lbl_803250B4[] = "Lion King";
const char lbl_803250C0[] = "Blast King";
const char lbl_803250CC[] = "Speed King";
const data_80411B18_rodata_803250D8_Pool data_80411B18_rodata_803250D8 = {
    "\203}\203\212\203J\221\345\211\244"
};
const data_80411B18_rodata_803250E4_Pool data_80411B18_rodata_803250E4 = {
    "\203}\203\212\203J\224e\211\244"
};
const char lbl_803250F0[] = "MK Kaiser";
const data_80411B18_rodata_803250FC_Pool data_80411B18_rodata_803250FC = {
    "\203}\203\212\203J\222\351\211\244"
};
const char lbl_80325108[] = "MK Emperor";
const data_80411B18_rodata_80325114_Pool data_80411B18_rodata_80325114 = {
    "\203}\203\212\203J\226\202\211\244"
};
const char lbl_80325120[] = "MK Demon";
const data_80411B18_rodata_8032512C_Pool data_80411B18_rodata_8032512C = {
    "\203}\203\212\203J\213S\220_"
};
const data_80411B18_rodata_80325138_Pool data_80411B18_rodata_80325138 = {
    "\215\305\213\255\223`\220\340"
};
const char lbl_80325144[] = "Legendary";
const lbl_80325150_Pool lbl_80325150 = {
    "\225\\\202T\202O\202f\202o\226\263\224s\220\247\224e"
};
const char lbl_80325164[] = "M50GP Flawless";
const lbl_80325174_Pool lbl_80325174 = {
    "\225\\\202P\202O\202O\202f\202o\226\263\224s\220\247\224e"
};
const char lbl_8032518C[] = "M100GP Flawless";
const lbl_8032519C_Pool lbl_8032519C = {
    "\202T\202O\202f\202o\226\263\224s\220\247\224e"
};
const char lbl_803251B0[] = "50GP Flawless";
const lbl_803251C0_Pool lbl_803251C0 = {
    "\202P\202O\202O\202f\202o\226\263\224s\220\247\224e"
};
const char lbl_803251D4[] = "100GP Flawless";
const lbl_803251E4_Pool lbl_803251E4 = {
    "\225\\\202P\202T\202O\202f\202o\226\263\224s\220\247\224e"
};
const char lbl_803251FC[] = "M150GP Flawless";
const lbl_8032520C_Pool lbl_8032520C = {
    "\202P\202T\202O\202f\202o\226\263\224s\220\247\224e"
};
const char lbl_80325220[] = "150GP Flawless";
const lbl_80325230_Pool lbl_80325230 = {
    "\203I\203\202\203e\202T\202O\202f\202o\220\247\224e"
};
const char lbl_80325244[] = "M50GP CLEAR";
const lbl_80325250_Pool lbl_80325250 = {
    "\203I\203\202\203e\202P\202O\202O\202f\202o\220\247\224e"
};
const char lbl_80325268[] = "M100GP CLEAR";
const lbl_80325278_Pool lbl_80325278 = {
    "\203E\203\211\202T\202O\202f\202o\220\247\224e"
};
const char lbl_8032528C[] = "SP50GP CLEAR";
const lbl_8032529C_Pool lbl_8032529C = {
    "\203E\203\211\202P\202O\202O\202f\202o\220\247\224e"
};
const char lbl_803252B0[] = "SP100GP CLEAR";
const lbl_803252C0_Pool lbl_803252C0 = {
    "\203I\203\202\203e\202P\202T\202O\202f\202o\220\247\224e"
};
const char lbl_803252D8[] = "M150GP CLEAR";
const lbl_803252E8_Pool lbl_803252E8 = {
    "\203E\203\211\202P\202T\202O\202f\202o\220\247\224e"
};
const char lbl_803252FC[] = "SP150GP CLEAR";
const lbl_8032530C_Pool lbl_8032530C = {
    "\203\210\203b\203V\201[\203J\203b\203v\220\247\224e"
};
const char lbl_80325320[] = "Yoshi Cup CLEAR";
const lbl_80325330_Pool lbl_80325330 = {
    "\203}\203\212\203I\203J\203b\203v\220\247\224e"
};
const char lbl_80325344[] = "Mario Cup CLEAR";
const lbl_80325354_Pool lbl_80325354 = {
    "\203\217\203\213\203C\201[\203W\203J\203b\203v\220\247\224e"
};
const char lbl_8032536C[] = "Waluigi Cup CLEAR";
const lbl_80325380_Pool lbl_80325380 = {
    "\202c\202j\203J\203b\203v\220\247\224e"
};
const char lbl_80325390[] = "DK Cup CLEAR";
const lbl_803253A0_Pool lbl_803253A0 = {
    "\203\217\203\212\203I\203J\203b\203v\220\247\224e"
};
const char lbl_803253B4[] = "Wario Cup CLEAR";
const lbl_803253C4_Pool lbl_803253C4 = {
    "\203p\203b\203N\203}\203\223\203J\203b\203v\220\247\224e"
};
const char lbl_803253DC[] = "Pac-Man Cup CLEAR";
const lbl_803253F0_Pool lbl_803253F0 = {
    "\203N\203b\203p\203J\203b\203v\220\247\224e"
};
const char lbl_80325404[] = "Bowser Cup CLEAR";
const lbl_80325418_Pool lbl_80325418 = {
    "\203\214\203C\203\223\203{\201[\203J\203b\203v\220\247\224e"
};
const char lbl_80325430[] = "Rainbow Cup CLEAR";
const lbl_80325444_Pool lbl_80325444 = {
    "\227\240\203\210\203b\203V\201[\203J\203b\203v\220\247\224e"
};
const char lbl_8032545C[] = "SP Yoshi Cup CLEAR";
const lbl_80325470_Pool lbl_80325470 = {
    "\227\240\203}\203\212\203I\203J\203b\203v\220\247\224e"
};
const char lbl_80325484[] = "SP Mario Cup CLEAR";
const lbl_80325498_Pool lbl_80325498 = {
    "\227\240\203\217\203\213\203C\201[\203W\203J\203b\203v\220\247\224e"
};
const char lbl_803254B0[] = "SP Waluigi Cup CLEAR";
const lbl_803254C8_Pool lbl_803254C8 = {
    "\227\240\202c\202j\203J\203b\203v\220\247\224e"
};
const char lbl_803254DC[] = "SP DK Cup CLEAR";
const lbl_803254EC_Pool lbl_803254EC = {
    "\227\240\203\217\203\212\203I\203J\203b\203v\220\247\224e"
};
const char lbl_80325500[] = "SP Wario C CLEAR";
const lbl_80325514_Pool lbl_80325514 = {
    "\227\240\203p\203b\203N\203}\203\223\203J\203b\203v\220\247\224e"
};
const char lbl_8032552C[] = "SP Pac Cup CLEAR";
const lbl_80325540_Pool lbl_80325540 = {
    "\227\240\203N\203b\203p\203J\203b\203v\220\247\224e"
};
const char lbl_80325554[] = "SP BowserC CLEAR";
const lbl_80325568_Pool lbl_80325568 = {
    "\227\240\203\214\203C\203\223\203{\201[\203J\203b\203v\220\247\224e"
};
const char lbl_80325580[] = "SP Rainbow CLEAR";
const lbl_80325594_Pool lbl_80325594 = {
    "\202P\202T\202O\203\210\203b\203V\201[\220\247\224e"
};
const char lbl_803255A8[] = "150 Yoshi CLEAR";
const lbl_803255B8_Pool lbl_803255B8 = {
    "\202P\202T\202O\203}\203\212\203I\220\247\224e"
};
const char lbl_803255CC[] = "150 Mario CLEAR";
const lbl_803255DC_Pool lbl_803255DC = {
    "\202P\202T\202O\203\217\203\213\203C\201[\203W\220\247\224e"
};
const char lbl_803255F4[] = "150 Waluigi CLEAR";
const lbl_80325608_Pool lbl_80325608 = {
    "\202P\202T\202O\202c\202j\220\247\224e"
};
const char lbl_80325618[] = "150 DK CLEAR";
const lbl_80325628_Pool lbl_80325628 = {
    "\202P\202T\202O\203\217\203\212\203I\220\247\224e"
};
const char lbl_8032563C[] = "150 Wario CLEAR";
const lbl_8032564C_Pool lbl_8032564C = {
    "\202P\202T\202O\203p\203b\203N\203}\203\223\220\247\224e"
};
const char lbl_80325664[] = "150 Pac-man CLEAR";
const lbl_80325678_Pool lbl_80325678 = {
    "\202P\202T\202O\203N\203b\203p\220\247\224e"
};
const char lbl_8032568C[] = "150 Bowser CLEAR";
const lbl_803256A0_Pool lbl_803256A0 = {
    "\202P\202T\202O\203\214\203C\203\223\203{\201[\220\247\224e"
};
const char lbl_803256B8[] = "150 Rainbow CLEAR";
const lbl_803256CC_Pool lbl_803256CC = {
    "\227\240\202P\202T\202O\203\210\203b\203V\201[\220\247\224e"
};
const char lbl_803256E4[] = "SP150 Yoshi CLEAR";
const lbl_803256F8_Pool lbl_803256F8 = {
    "\227\240\202P\202T\202O\203}\203\212\203I\220\247\224e"
};
const char lbl_8032570C[] = "SP150 Mario CLEAR";
const lbl_80325720_Pool lbl_80325720 = {
    "\227\240\202P\202T\202O\203\217\203\213\203C\201[\203W\220\247\224e"
};
const char lbl_80325738[] = "SP150 Waluigi CLEAR";
const lbl_8032574C_Pool lbl_8032574C = {
    "\227\240\202P\202T\202O\202c\202j\220\247\224e"
};
const char lbl_80325760[] = "SP150 DK CLEAR";
const lbl_80325770_Pool lbl_80325770 = {
    "\227\240\202P\202T\202O\203\217\203\212\203I\220\247\224e"
};
const char lbl_80325784[] = "SP150 Wario CLEAR";
const lbl_80325798_Pool lbl_80325798 = {
    "\227\240\202P\202T\202O\203p\203b\203N\203}\203\223\220\247\224e"
};
const char lbl_803257B0[] = "SP150 Pac-man CLEAR";
const lbl_803257C4_Pool lbl_803257C4 = {
    "\227\240\202P\202T\202O\203N\203b\203p\220\247\224e"
};
const char lbl_803257D8[] = "SP150 Bowser CLEAR";
const lbl_803257EC_Pool lbl_803257EC = {
    "\227\240\202P\202T\202O\203\214\203C\203\223\203{\201[\220\247\224e"
};
const char lbl_80325804[] = "SP150 Rainbow CLEAR";
const lbl_80325818_Pool lbl_80325818 = {
    "\202s\202`\203\211\203\223\203L\203\223\203O\220\247\224e"
};
const char lbl_8032582C[] = "TA Ranking CLEAR";
const char lbl_80325840[] = "Undefeated";
const char lbl_8032584C[] = "First Loss";
const lbl_80325858_Pool lbl_80325858 = {
    "\212\372\221\322\202\314\203o\203g\203\213"
};
const char lbl_80325868[] = "Expected";
const lbl_80325874_Pool lbl_80325874 = {
    "\222\215\226\332\202\314\203o\203g\203\213"
};
const char lbl_80325884[] = "Attractive";
const lbl_80325890_Pool lbl_80325890 = {
    "\213\255\202\253\203o\203g\203\213"
};
const lbl_8032589C_Pool lbl_8032589C = {
    "\214\203\202\265\202\253\203o\203g\203\213"
};
const char lbl_803258AC[] = "Slashing";
const lbl_803258B8_Pool lbl_803258B8 = {
    "\202P\202O\220l\216a\202\350"
};
const lbl_803258C4_Pool lbl_803258C4 = {
    "\230r\227\230\202\253\203o\203g\203\213"
};
const lbl_803258D4_Pool lbl_803258D4 = {
    "\220\246\230r\203o\203g\203\213"
};
const lbl_803258E0_Pool lbl_803258E0 = {
    "\215\213\230r\203o\203g\203\213"
};
const lbl_803258EC_Pool lbl_803258EC = {
    "\202R\202O\220l\216a\202\350"
};
const lbl_803258F8_Pool lbl_803258F8 = {
    "\214\203\213\255\203o\203g\203\213"
};
const lbl_80325904_Pool lbl_80325904 = {
    "\210\314\221\345\202\310\203o\203g\203\213"
};
const lbl_80325914_Pool lbl_80325914 = {
    "\223\254\220_\202\306\202\310\202\350\202\265"
};
const lbl_80325924_Pool lbl_80325924 = {
    "\202T\202O\220l\216a\202\350"
};
const lbl_80325930_Pool lbl_80325930 = {
    "\223V\215\313\203o\203g\203\213"
};
const lbl_8032593C_Pool lbl_8032593C = {
    "\211\\\202\314\203o\203g\203\213"
};
const lbl_80325948_Pool lbl_80325948 = {
    "\213\260\225|\202\314\203o\203g\203\213"
};
const lbl_80325958_Pool lbl_80325958 = {
    "\203J\203\212\203X\203}"
};
const char lbl_80325964[] = "Charisma";
const lbl_80325970_Pool lbl_80325970 = {
    "\202P\202O\202O\220l\216a\202\350"
};
const char lbl_80325980[] = "100 Wins";
const lbl_8032598C_Pool lbl_8032598C = {
    "\230A\217\237\203o\203g\203\213"
};
const char lbl_80325998[] = "Consecutive";
const lbl_803259A4_Pool lbl_803259A4 = {
    "\226\263\223G\202\314\203o\203g\203\213"
};
const char lbl_803259B4[] = "Invincible";
const lbl_803259C0_Pool lbl_803259C0 = {
    "\222x\215\347\202\253\203o\203g\203\213"
};
const char lbl_803259D0[] = "Come Back";
const lbl_803259DC_Pool lbl_803259DC = {
    "\225S\220\355\230B\226\201"
};
const char lbl_803259E8[] = "Victorious";
const char lbl_803259F4[] = "Military";
const lbl_80325A00_Pool lbl_80325A00 = {
    "\221\316\220\355\212\275\214}"
};
const char lbl_80325A0C[] = "Champion";
const lbl_80325A18_Pool lbl_80325A18 = {
    "\224M\202\253\203o\203g\203\213"
};
const char lbl_80325A24[] = "Full Out";
const char lbl_80325A30[] = "Velocity";
const char lbl_80325A3C[] = "Streaking";
const char lbl_80325A48[] = "Cannonball";
const char lbl_80325A54[] = "Ultimate";
const lbl_80325A60_Pool lbl_80325A60 = {
    "\202P\202T\202Occ\221\254\202\253"
};
const char lbl_80325A70[] = "150 Speedy";
const lbl_80325A7C_Pool lbl_80325A7C = {
    "\202P\202T\202Occ\222e\212\333"
};
const char lbl_80325A8C[] = "150 Bullet";
const lbl_80325A98_Pool lbl_80325A98 = {
    "\202P\202T\202Occ\226\322\227\363"
};
const char lbl_80325AA8[] = "150 Fierce";
const lbl_80325AB4_Pool lbl_80325AB4 = {
    "\202P\202T\202Occ\221S\212J"
};
const char lbl_80325AC4[] = "150 FullOut";
const lbl_80325AD0_Pool lbl_80325AD0 = {
    "\202P\202T\202Occ\224\232\221\226"
};
const char lbl_80325AE0[] = "150Velocity";
const lbl_80325AEC_Pool lbl_80325AEC = {
    "\202P\202T\202Occ\215\202\221\254"
};
const char lbl_80325AFC[] = "150 Speed";
const lbl_80325B08_Pool lbl_80325B08 = {
    "\202P\202T\202Occ\211\365\221\254"
};
const char lbl_80325B18[] = "150 Swift";
const lbl_80325B24_Pool lbl_80325B24 = {
    "\202P\202T\202Occ\217x\221\254"
};
const char lbl_80325B34[] = "150 Fleet";
const lbl_80325B40_Pool lbl_80325B40 = {
    "\202P\202T\202Occ\211\271\221\254"
};
const char lbl_80325B50[] = "150 Sonic";
const lbl_80325B5C_Pool lbl_80325B5C = {
    "\202P\202T\202Occ\214\365\221\254"
};
const char lbl_80325B6C[] = "150 Streak";
const lbl_80325B78_Pool lbl_80325B78 = {
    "\202P\202T\202Occ\214\203\221\254"
};
const char lbl_80325B88[] = "150 Rapid";
const lbl_80325B94_Pool lbl_80325B94 = {
    "\202P\202T\202Occ\222\264\221\254"
};
const char lbl_80325BA4[] = "150 Cannon";
const lbl_80325BB0_Pool lbl_80325BB0 = {
    "\202P\202T\202Occ\213\301\221\254"
};
const char lbl_80325BC0[] = "150 Arrow";
const lbl_80325BCC_Pool lbl_80325BCC = {
    "\202P\202T\202Occ\211\366\221\254"
};
const lbl_80325BDC_Pool lbl_80325BDC = {
    "\202P\202T\202Occ\213S\221\254"
};
const char lbl_80325BEC[] = "150 Zippy";
const lbl_80325BF8_Pool lbl_80325BF8 = {
    "\202P\202T\202Occ\213\206\213\311"
};
const char lbl_80325C08[] = "150Ultimate";
const lbl_80325C14_Pool lbl_80325C14 = {
    "\203J\201[\203g\203R\203\223\203v"
};
const char lbl_80325C24[] = "Kart Comp";
const lbl_80325C30_Pool lbl_80325C30 = {
    "\203R\203C\203\223\203R\203\223\203v"
};
const char lbl_80325C40[] = "Coin Comp";
const lbl_80325C4C_Pool lbl_80325C4C = {
    "\226\234\226\207\212l\223\276"
};
const char lbl_80325C58[] = "10000 coin";
const lbl_80325C64_Pool lbl_80325C64 = {
    "\203s\203J\203s\203J"
};
const char lbl_80325C70[] = "Brand New";
const lbl_80325C7C_Pool lbl_80325C7C = {
    "\224\344\227\336\202\310\202\253"
};
const lbl_80325C88_Pool lbl_80325C88 = {
    "\217\356\224M\223I\202\310"
};
const char lbl_80325C94[] = "Passionate";
const lbl_80325CA0_Pool lbl_80325CA0 = {
    "\202\267\202\304\202\253\202\310"
};
const lbl_80325CAC_Pool lbl_80325CAC = {
    "\203x\203e\203\211\203\223"
};
const lbl_80325CB8_Pool lbl_80325CB8 = {
    "\203S\201[\203\213\203f\203\223"
};
const lbl_80325CC4_Pool lbl_80325CC4 = {
    "\203i\203\223\203p\202\310"
};
const lbl_80325CD0_Pool lbl_80325CD0 = {
    "\203~\203\211\203N\203\213"
};
const lbl_80325CDC_Pool lbl_80325CDC = {
    "\216\347\202\350\202\314\214\230\202\242"
};
const char lbl_80325CE8[] = "Defensive";
const lbl_80325CF4_Pool lbl_80325CF4 = {
    "\217\325\214\202\223I\202\310"
};
const char lbl_80325D00[] = "Shocking";
const lbl_80325D0C_Pool lbl_80325D0C = {
    "\203h\203\212\203t\203g"
};
const lbl_80325D18_Pool lbl_80325D18 = {
    "\226\322\223\301\214P\222\206\202\314"
};
const char lbl_80325D24[] = "Training";
const char lbl_80325D30[] = "Assaultive";
const char lbl_80325D3C[] = "Virtuosity";
const lbl_80325D48_Pool lbl_80325D48 = {
    "\203I\203L\203e\224j\202\350\202\314"
};
const lbl_80325D58_Pool lbl_80325D58 = {
    "\223\254\216u\202\311\226\236\202\277\202\275"
};
const char lbl_80325D68[] = "Spiritual";
const lbl_80325D74_Pool lbl_80325D74 = {
    "\225S\224\255\225S\222\206"
};
const lbl_80325D80_Pool lbl_80325D80 = {
    "\202\342\202\263\202\265\202\242"
};
const lbl_80325D8C_Pool lbl_80325D8C = {
    "\220i\211\273\202\267\202\351"
};
const char lbl_80325D98[] = "Evolution";
const lbl_80325DA4_Pool lbl_80325DA4 = {
    "\213\255\211\273\202\263\202\352\202\275"
};
const char lbl_80325DB0[] = "Encahnted";
const char lbl_80325DBC[] = "Delivery";
const lbl_80325DC8_Pool lbl_80325DC8 = {
    "\217\235\202\276\202\347\202\257\202\314"
};
const char lbl_80325DD4[] = "Bruising";
const lbl_80325DE0_Pool lbl_80325DE0 = {
    "\222\312\202\350\202\267\202\252\202\350\202\314"
};
const lbl_80325DF0_Pool lbl_80325DF0 = {
    "\222\264\210\352\227\254\202\314"
};
const lbl_80325DFC_Pool lbl_80325DFC = {
    "\203p\201[\203t\203F\203N\203g"
};
const lbl_80325E0C_Pool lbl_80325E0C = {
    "\216\206\210\352\217d\202\314"
};
const lbl_80325E18_Pool lbl_80325E18 = {
    "\203_\203\223\203V\203\223\203O"
};
const lbl_80325E24_Pool lbl_80325E24 = {
    "\203`\203\203\203\223\203o\203\211"
};
const char lbl_80325E30[] = "Clanging";
const lbl_80325E3C_Pool lbl_80325E3C = {
    "\211\220\202\342\202\251\202\310"
};
const char lbl_80325E48[] = "Sparkling";
const lbl_80325E54_Pool lbl_80325E54 = {
    "\221\345\212C\214\264\202\314"
};
const char lbl_80325E60[] = "Blue Water";
const lbl_80325E6C_Pool lbl_80325E6C = {
    "\202\251\202\355\202\242\202\242"
};
const lbl_80325E78_Pool lbl_80325E78 = {
    "\203}\203W\203J\203\213"
};
const lbl_80325E84_Pool lbl_80325E84 = {
    "\212\353\213@\210\352\224\257"
};
const lbl_80325E90_Pool lbl_80325E90 = {
    "\220\346\215s\223\246\202\260\220\330\202\350"
};
const lbl_80325EA0_Pool lbl_80325EA0 = {
    "\212\256\221S\225\220\221\225"
};
const lbl_80325EAC_Pool lbl_80325EAC = {
    "\202\263\202\334\202\346\202\246\202\351"
};
const char lbl_80325EB8[] = "Wandering";
const lbl_80325EC4_Pool lbl_80325EC4 = {
    "\203T\203\223\203f\201["
};
const lbl_80325ED0_Pool lbl_80325ED0 = {
    "\202P\202T\202O\203o\203g\203\213"
};
const char lbl_80325EE0[] = "150 Battle";
const lbl_80325EEC_Pool lbl_80325EEC = {
    "\221\201\213N\202\253\202\314"
};
const lbl_80325EF8_Pool lbl_80325EF8 = {
    "\226\332\212o\202\337\202\275"
};
const lbl_80325F04_Pool lbl_80325F04 = {
    "\203n\203\223\203O\203\212\201["
};
const lbl_80325F10_Pool lbl_80325F10 = {
    "\203\211\203\223\203`\203^\203C\203\200"
};
const char lbl_80325F20[] = "Lunchtime";
const lbl_80325F2C_Pool lbl_80325F2C = {
    "\202\250\202\342\202\302\221\345\215D\202\253"
};
const char lbl_80325F3C[] = "Tea Break";
const lbl_80325F48_Pool lbl_80325F48 = {
    "\227[\225\351\202\352\216\236\202\314"
};
const lbl_80325F54_Pool lbl_80325F54 = {
    "\203T\203\223\203Z\203b\203g"
};
const lbl_80325F60_Pool lbl_80325F60 = {
    "\203L\203\211\203L\203\211"
};
const char lbl_80325F6C[] = "Brilliant";
const lbl_80325F78_Pool lbl_80325F78 = {
    "\203\200\201[\203\223\203\211\203C\203g"
};
const char lbl_80325F88[] = "Moonlight";
const lbl_80325F94_Pool lbl_80325F94 = {
    "\226\351\227V\202\321\215D\202\253\202\314"
};
const char lbl_80325FA4[] = "Nightlife";
const lbl_80325FB0_Pool lbl_80325FB0 = {
    "\203~\203b\203h\203i\203C\203g"
};
const char lbl_80325FC0[] = "Midnight";
const lbl_80325FCC_Pool lbl_80325FCC = {
    "\210\305\226\351\202\311\220\366\202\336"
};
const char lbl_80325FD8[] = "Darkness";
const lbl_80325FE4_Pool lbl_80325FE4 = {
    "\215\202\221\254\203R\201[\203X\202\314"
};
const char lbl_80325FF4[] = "High speed";
const lbl_80326000_Pool lbl_80326000 = {
    "\227V\211\200\222n\202\314"
};
const char lbl_8032600C[] = "Fun Park";
const lbl_80326018_Pool lbl_80326018 = {
    "\203n\203C\203E\203F\203C\202\314"
};
const lbl_80326028_Pool lbl_80326028 = {
    "\212C\212\335\220\374\202\314"
};
const lbl_80326034_Pool lbl_80326034 = {
    "\203A\203\212\201[\203i\202\314"
};
const lbl_80326040_Pool lbl_80326040 = {
    "\203X\203^\203W\203A\203\200\202\314"
};
const lbl_80326050_Pool lbl_80326050 = {
    "\203W\203\203\203\223\203O\203\213\202\314"
};
const lbl_80326060_Pool lbl_80326060 = {
    "\203_\201[\203g\202\314"
};
const lbl_8032606C_Pool lbl_8032606C = {
    "\203X\203g\203\212\201[\203g\202\314"
};
const lbl_8032607C_Pool lbl_8032607C = {
    "\203L\203\203\203b\203X\203\213\202\314"
};
const lbl_8032608C_Pool lbl_8032608C = {
    "\203R\201[\203X\203^\201[\202\314"
};
const lbl_8032609C_Pool lbl_8032609C = {
    "\203_\203E\203\223\203q\203\213\202\314"
};
const char lbl_803260AC[] = "Downhill";

const TitleEntry RankLog_titleEntries[0xBB] = {
    { 0, (char *)&lbl_806D4A44, (char *)&lbl_806D4A44 },
    { 1, (char *)&lbl_80325150, (char *)&lbl_80325164 },
    { 1, (char *)&lbl_80325174, (char *)&lbl_8032518C },
    { 1, (char *)&lbl_8032519C, (char *)&lbl_803251B0 },
    { 1, (char *)&lbl_803251C0, (char *)&lbl_803251D4 },
    { 1, (char *)&lbl_803251E4, (char *)&lbl_803251FC },
    { 1, (char *)&lbl_8032520C, (char *)&lbl_80325220 },
    { 1, (char *)&lbl_80325230, (char *)&lbl_80325244 },
    { 1, (char *)&lbl_80325250, (char *)&lbl_80325268 },
    { 1, (char *)&lbl_80325278, (char *)&lbl_8032528C },
    { 1, (char *)&lbl_8032529C, (char *)&lbl_803252B0 },
    { 1, (char *)&lbl_803252C0, (char *)&lbl_803252D8 },
    { 1, (char *)&lbl_803252E8, (char *)&lbl_803252FC },
    { 1, (char *)&lbl_8032530C, (char *)&lbl_80325320 },
    { 1, (char *)&lbl_80325330, (char *)&lbl_80325344 },
    { 1, (char *)&lbl_80325354, (char *)&lbl_8032536C },
    { 1, (char *)&lbl_80325380, (char *)&lbl_80325390 },
    { 1, (char *)&lbl_803253A0, (char *)&lbl_803253B4 },
    { 1, (char *)&lbl_803253C4, (char *)&lbl_803253DC },
    { 1, (char *)&lbl_803253F0, (char *)&lbl_80325404 },
    { 1, (char *)&lbl_80325418, (char *)&lbl_80325430 },
    { 1, (char *)&lbl_80325444, (char *)&lbl_8032545C },
    { 1, (char *)&lbl_80325470, (char *)&lbl_80325484 },
    { 1, (char *)&lbl_80325498, (char *)&lbl_803254B0 },
    { 1, (char *)&lbl_803254C8, (char *)&lbl_803254DC },
    { 1, (char *)&lbl_803254EC, (char *)&lbl_80325500 },
    { 1, (char *)&lbl_80325514, (char *)&lbl_8032552C },
    { 1, (char *)&lbl_80325540, (char *)&lbl_80325554 },
    { 1, (char *)&lbl_80325568, (char *)&lbl_80325580 },
    { 1, (char *)&lbl_80325594, (char *)&lbl_803255A8 },
    { 1, (char *)&lbl_803255B8, (char *)&lbl_803255CC },
    { 1, (char *)&lbl_803255DC, (char *)&lbl_803255F4 },
    { 1, (char *)&lbl_80325608, (char *)&lbl_80325618 },
    { 1, (char *)&lbl_80325628, (char *)&lbl_8032563C },
    { 1, (char *)&lbl_8032564C, (char *)&lbl_80325664 },
    { 1, (char *)&lbl_80325678, (char *)&lbl_8032568C },
    { 1, (char *)&lbl_803256A0, (char *)&lbl_803256B8 },
    { 1, (char *)&lbl_803256CC, (char *)&lbl_803256E4 },
    { 1, (char *)&lbl_803256F8, (char *)&lbl_8032570C },
    { 1, (char *)&lbl_80325720, (char *)&lbl_80325738 },
    { 1, (char *)&lbl_8032574C, (char *)&lbl_80325760 },
    { 1, (char *)&lbl_80325770, (char *)&lbl_80325784 },
    { 1, (char *)&lbl_80325798, (char *)&lbl_803257B0 },
    { 1, (char *)&lbl_803257C4, (char *)&lbl_803257D8 },
    { 1, (char *)&lbl_803257EC, (char *)&lbl_80325804 },
    { 1, (char *)&lbl_80325818, (char *)&lbl_8032582C },
    { 0, (char *)&lbl_806D4A48, (char *)&lbl_80325840 },
    { 0, (char *)&lbl_806D4A50, (char *)&lbl_8032584C },
    { 0, (char *)&lbl_80325858, (char *)&lbl_80325868 },
    { 0, (char *)&lbl_80325874, (char *)&lbl_80325884 },
    { 0, (char *)&lbl_80325890, (char *)&lbl_806D4A58 },
    { 0, (char *)&lbl_8032589C, (char *)&lbl_803258AC },
    { 0, (char *)&lbl_803258B8, (char *)&lbl_806D4A60 },
    { 0, (char *)&lbl_803258C4, (char *)&lbl_806D4A68 },
    { 0, (char *)&lbl_803258D4, (char *)&lbl_806D4A70 },
    { 0, (char *)&lbl_803258E0, (char *)&lbl_806D4A78 },
    { 0, (char *)&lbl_803258EC, (char *)&lbl_806D4A80 },
    { 0, (char *)&lbl_803258F8, (char *)&lbl_806D4A88 },
    { 0, (char *)&lbl_80325904, (char *)&lbl_806D4A90 },
    { 0, (char *)&lbl_80325914, (char *)&lbl_806D4A98 },
    { 0, (char *)&lbl_80325924, (char *)&lbl_806D4AA0 },
    { 0, (char *)&lbl_80325930, (char *)&lbl_806D4AA8 },
    { 0, (char *)&lbl_8032593C, (char *)&lbl_806D4AB0 },
    { 0, (char *)&lbl_80325948, (char *)&lbl_806D4AB8 },
    { 0, (char *)&lbl_80325958, (char *)&lbl_80325964 },
    { 0, (char *)&lbl_80325970, (char *)&lbl_80325980 },
    { 2, (char *)&lbl_8032598C, (char *)&lbl_80325998 },
    { 0, (char *)&lbl_803259A4, (char *)&lbl_803259B4 },
    { 0, (char *)&lbl_803259C0, (char *)&lbl_803259D0 },
    { 0, (char *)&lbl_803259DC, (char *)&lbl_803259E8 },
    { 0, (char *)&lbl_806D4AC0, (char *)&lbl_803259F4 },
    { 0, (char *)&lbl_80325A00, (char *)&lbl_80325A0C },
    { 0, (char *)&lbl_80325A18, (char *)&lbl_806D4AC8 },
    { 0, (char *)&lbl_806D4AD0, (char *)&lbl_806D4AD8 },
    { 0, (char *)&lbl_806D4AE0, (char *)&lbl_806D4AE8 },
    { 0, (char *)&lbl_806D4AF0, (char *)&lbl_806D4AF8 },
    { 0, (char *)&lbl_806D4B00, (char *)&lbl_80325A24 },
    { 0, (char *)&lbl_806D4B08, (char *)&lbl_80325A30 },
    { 0, (char *)&lbl_806D4B10, (char *)&lbl_806D4B18 },
    { 0, (char *)&lbl_806D4B20, (char *)&lbl_806D4B28 },
    { 0, (char *)&lbl_806D4B30, (char *)&lbl_806D4B38 },
    { 0, (char *)&lbl_806D4B40, (char *)&lbl_806D4B48 },
    { 0, (char *)&lbl_806D4B50, (char *)&lbl_80325A3C },
    { 0, (char *)&lbl_806D4B58, (char *)&lbl_806D4B60 },
    { 0, (char *)&lbl_806D4B68, (char *)&lbl_80325A48 },
    { 0, (char *)&lbl_806D4B70, (char *)&lbl_806D4B78 },
    { 0, (char *)&lbl_806D4B80, (char *)&lbl_806D4B28 },
    { 0, (char *)&lbl_806D4B88, (char *)&lbl_806D4B90 },
    { 0, (char *)&lbl_806D4B98, (char *)&lbl_80325A54 },
    { 0, (char *)&lbl_80325A60, (char *)&lbl_80325A70 },
    { 0, (char *)&lbl_80325A7C, (char *)&lbl_80325A8C },
    { 0, (char *)&lbl_80325A98, (char *)&lbl_80325AA8 },
    { 0, (char *)&lbl_80325AB4, (char *)&lbl_80325AC4 },
    { 0, (char *)&lbl_80325AD0, (char *)&lbl_80325AE0 },
    { 0, (char *)&lbl_80325AEC, (char *)&lbl_80325AFC },
    { 0, (char *)&lbl_80325B08, (char *)&lbl_80325B18 },
    { 0, (char *)&lbl_80325B24, (char *)&lbl_80325B34 },
    { 0, (char *)&lbl_80325B40, (char *)&lbl_80325B50 },
    { 0, (char *)&lbl_80325B5C, (char *)&lbl_80325B6C },
    { 0, (char *)&lbl_80325B78, (char *)&lbl_80325B88 },
    { 0, (char *)&lbl_80325B94, (char *)&lbl_80325BA4 },
    { 0, (char *)&lbl_80325BB0, (char *)&lbl_80325BC0 },
    { 0, (char *)&lbl_80325BCC, (char *)&lbl_80325B18 },
    { 0, (char *)&lbl_80325BDC, (char *)&lbl_80325BEC },
    { 0, (char *)&lbl_80325BF8, (char *)&lbl_80325C08 },
    { 0, (char *)&lbl_80325C14, (char *)&lbl_80325C24 },
    { 0, (char *)&lbl_80325C30, (char *)&lbl_80325C40 },
    { 0, (char *)&lbl_80325C4C, (char *)&lbl_80325C58 },
    { 0, (char *)&lbl_80325C64, (char *)&lbl_80325C70 },
    { 0, (char *)&lbl_80325C7C, (char *)&lbl_806D4BA0 },
    { 0, (char *)&lbl_80325C88, (char *)&lbl_80325C94 },
    { 0, (char *)&lbl_80325CA0, (char *)&lbl_806D4A78 },
    { 0, (char *)&lbl_806D4BA8, (char *)&lbl_806D4BB0 },
    { 0, (char *)&lbl_80325CAC, (char *)&lbl_806D4BB4 },
    { 0, (char *)&lbl_80325CB8, (char *)&lbl_806D4BBC },
    { 0, (char *)&lbl_80325CC4, (char *)&lbl_806D4BC4 },
    { 0, (char *)&lbl_806D4BCC, (char *)&lbl_806D4BD4 },
    { 0, (char *)&lbl_80325CD0, (char *)&lbl_806D4BDC },
    { 0, (char *)&lbl_80325CDC, (char *)&lbl_80325CE8 },
    { 0, (char *)&lbl_80325CF4, (char *)&lbl_80325D00 },
    { 0, (char *)&lbl_80325D0C, (char *)&lbl_806D4BE4 },
    { 0, (char *)&lbl_80325D18, (char *)&lbl_80325D24 },
    { 0, (char *)&lbl_806D4BEC, (char *)&lbl_806D4BF4 },
    { 0, (char *)&lbl_806D4BFC, (char *)&lbl_806D4C04 },
    { 0, (char *)&lbl_806D4C0C, (char *)&lbl_80325D30 },
    { 0, (char *)&lbl_806D4C14, (char *)&lbl_80325D3C },
    { 0, (char *)&lbl_80325D48, (char *)&lbl_806D4C1C },
    { 0, (char *)&lbl_806D4C24, (char *)&lbl_806D4C2C },
    { 0, (char *)&lbl_80325D58, (char *)&lbl_80325D68 },
    { 0, (char *)&lbl_80325D74, (char *)&lbl_806D4C34 },
    { 0, (char *)&lbl_80325D80, (char *)&lbl_806D4C3C },
    { 0, (char *)&lbl_80325D8C, (char *)&lbl_80325D98 },
    { 0, (char *)&lbl_80325DA4, (char *)&lbl_80325DB0 },
    { 0, (char *)&lbl_806D4C44, (char *)&lbl_80325DBC },
    { 0, (char *)&lbl_80325DC8, (char *)&lbl_80325DD4 },
    { 0, (char *)&lbl_80325DE0, (char *)&lbl_806D4C4C },
    { 0, (char *)&lbl_80325DF0, (char *)&lbl_806D4C54 },
    { 0, (char *)&lbl_80325DFC, (char *)&lbl_806D4C58 },
    { 0, (char *)&lbl_806D4C60, (char *)&lbl_806D4C68 },
    { 0, (char *)&lbl_80325E0C, (char *)&lbl_806D4C70 },
    { 0, (char *)&lbl_80325E18, (char *)&lbl_806D4C78 },
    { 0, (char *)&lbl_80325E24, (char *)&lbl_80325E30 },
    { 0, (char *)&lbl_80325E3C, (char *)&lbl_80325E48 },
    { 0, (char *)&lbl_806D4C80, (char *)&lbl_806D4C88 },
    { 0, (char *)&lbl_80325E54, (char *)&lbl_80325E60 },
    { 0, (char *)&lbl_80325E6C, (char *)&lbl_806D4C90 },
    { 0, (char *)&lbl_806D4C98, (char *)&lbl_806D4CA0 },
    { 0, (char *)&lbl_80325E78, (char *)&lbl_806D4CA8 },
    { 0, (char *)&lbl_806D4CB0, (char *)&lbl_806D4CB8 },
    { 0, (char *)&lbl_80325E84, (char *)&lbl_806D4CC0 },
    { 0, (char *)&lbl_806D4CC8, (char *)&lbl_806D4CD0 },
    { 0, (char *)&lbl_80325E90, (char *)&lbl_806D4CD8 },
    { 0, (char *)&lbl_80325EA0, (char *)&lbl_806D4CE0 },
    { 0, (char *)&lbl_80325EAC, (char *)&lbl_80325EB8 },
    { 0, (char *)&lbl_80325EC4, (char *)&lbl_806D4CE8 },
    { 0, (char *)&lbl_806D4CF0, (char *)&lbl_806D4CF8 },
    { 0, (char *)&lbl_80325ED0, (char *)&lbl_80325EE0 },
    { 0, (char *)&lbl_80325EEC, (char *)&lbl_806D4D00 },
    { 0, (char *)&lbl_80325EF8, (char *)&lbl_806D4D08 },
    { 0, (char *)&lbl_80325F04, (char *)&lbl_806D4D10 },
    { 0, (char *)&lbl_80325F10, (char *)&lbl_80325F20 },
    { 0, (char *)&lbl_806D4D18, (char *)&lbl_806D4D20 },
    { 0, (char *)&lbl_806D4D28, (char *)&lbl_806D4AC8 },
    { 0, (char *)&lbl_80325F2C, (char *)&lbl_80325F3C },
    { 0, (char *)&lbl_80325F48, (char *)&lbl_806D4D30 },
    { 0, (char *)&lbl_80325F54, (char *)&lbl_806D4D38 },
    { 0, (char *)&lbl_80325F60, (char *)&lbl_80325F6C },
    { 0, (char *)&lbl_80325F78, (char *)&lbl_80325F88 },
    { 0, (char *)&lbl_80325F94, (char *)&lbl_80325FA4 },
    { 0, (char *)&lbl_80325FB0, (char *)&lbl_80325FC0 },
    { 0, (char *)&lbl_80325FCC, (char *)&lbl_80325FD8 },
    { 0, (char *)&lbl_80325FE4, (char *)&lbl_80325FF4 },
    { 0, (char *)&lbl_80326000, (char *)&lbl_8032600C },
    { 0, (char *)&lbl_80326018, (char *)&lbl_806D4D40 },
    { 0, (char *)&lbl_80326028, (char *)&lbl_806D4D48 },
    { 0, (char *)&lbl_80326034, (char *)&lbl_806D4D50 },
    { 0, (char *)&lbl_80326040, (char *)&lbl_806D4D58 },
    { 0, (char *)&lbl_80326050, (char *)&lbl_806D4D60 },
    { 0, (char *)&lbl_80326060, (char *)&lbl_806D4D68 },
    { 0, (char *)&lbl_8032606C, (char *)&lbl_806D4D70 },
    { 0, (char *)&lbl_806D4D78, (char *)&lbl_806D4D80 },
    { 0, (char *)&lbl_806D4D88, (char *)&lbl_806D4D90 },
    { 0, (char *)&lbl_806D4D98, (char *)&lbl_806D4DA0 },
    { 0, (char *)&lbl_8032607C, (char *)&lbl_806D4DA8 },
    { 0, (char *)&lbl_806D4DB0, (char *)&lbl_806D4DB8 },
    { 0, (char *)&lbl_8032608C, (char *)&lbl_806D4DC0 },
    { 0, (char *)&lbl_8032609C, (char *)&lbl_803260AC },
};

const float RankLog_rodata_8032697C[12] = {
    114.401001f, 115.515999f, 107.530998f, 115.508003f,
    114.416f, 140.606003f, 125.240997f, 147.334f,
    125.240997f, 114.737f, 138.826996f, 143.550003f,
};
const int TitleCheck_CupCleared_rodata_803269AC[8] = {
    7, 1, 8, 2, 3, 4, 5, 6
};
const int RankLog_rodata_803269CC[18] = {
    1, 3, 5, 7, 10, 15, 20, 25,
    30, 35, 40, 45, 50, 60, 70, 80,
    90, 100
};
const int RankLog_rodata_80326A14[4] = {
    100, 30, 10, 5
};
const int TitleCheck_NewClearedCountStep_rodata_80326A24[16] = {
    0, 2, 4, 7, 9, 14, 19, 24,
    29, 34, 39, 44, 49, 54, 59, 63
};
const int CheckTitle_OriginalKartCoinMilage_rodata_80326A64[13][2] = {
    { 30, 70 },
    { 1470, 1510 },
    { 1230, 1270 },
    { 150, 190 },
    { 750, 790 },
    { 1350, 1390 },
    { 270, 310 },
    { 630, 670 },
    { 990, 1030 },
    { 390, 430 },
    { 1110, 1150 },
    { 510, 550 },
    { 870, 920 }
};
/* Read this table at runtime while keeping its original section. */
#ifdef __MWERKS__
__declspec(section ".rodata")
#endif
Int4 TitleCheck_BattleWinsMilestone_rodata_80326ACC[1] = {
    { { 20, 15, 10, 5 } }
};
const int RankLog_rodata_80326ADC[10] = {
    96, 103, 95, 97, 99, 101, 100, 98,
    102, 104
};
const int TitleCheck_NewClearedRecord_Race_rodata_80326B04[8] = {
    7, 1, 8, 2, 3, 4, 5, 6
};
const Vec RankLog_UpdatePerFrame_rodata_80326B24[1] = {
    { 0.0f, 0.0f, 0.0f }
};
const char lbl_80326B30[] = "clRankLog";
const char lbl_80326B3C[] = "teSingleton<clRankLog>";
const char lbl_80326B54[] = "BeforeRank : %d, Rank : %d\n";
const char lbl_80326B70[] = "clRanklog::Reset\n";
const char RankLog_InitStartRace_rodata_80326B84[28] = "clRanklog::initStartRace\n";
const char RankLog_titleIdError[48] = "TitleID error %d - game/ranklog.cpp Line.719\n";
const char RankLog_nameIdError[48] = "NameID error %d - game/ranklog.cpp Line.723\n";
const char RankLog_titleNameError[28] = "title name error %d %d %d\n";
const char RankLog_rankIdError[40] = "checkRankID error: no match game mode\n";
const char RankLog_beforeTitle[24] = "Before TitleID is %d";
const char RankLog_extraTitle[20] = "Extra TitleID is %d";
const char RankLog_fixedTitle[40] = "Fixed TitleID loop No : %d, id : %d\n";
const char RankLog_normalTitle[24] = "Normal TitleID is %d\n";
#pragma pop
