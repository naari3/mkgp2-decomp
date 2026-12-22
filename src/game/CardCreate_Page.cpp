#include "game/types/bitfields.h"
/* 13 TUs merged by tools/merge_tus.py, .text 0x800668fc..0x8006b32c; CardRW_ErrorDisplay
 * (0x80066350) joined in front 12-22: it reads this file's .rodata block and
 * its 1.0f (0x806D2D44) from the same .sdata2 pool.
 * Each section is the preprocessed original TU with its names suffixed _pN
 * (tools/extab_user_renames.json maps the symbols back). */
/* ==== pool (tools/data2c.py) ==== */
#include "game/types/TestPage.h"
#include "game/types/PlayerData.h"
#include "game/types/PcbLinkSlot.h"
struct ReadWritePage;
#pragma cplusplus off
#include "game/types/c_region.h"
C_REGION_BEGIN
void CardSavedata_LoadShadow_TriggerUnused();
void CardSession_PollFsmStatus();
void PostRace_StartScoreEntryFlow();
void PostRace_StartScoreEntryFlow_WithCardSave();
void Sci2Card_BeginCleaning();
void Sci2Card_BeginReset();
void Sci2Card_PrintReceipt_PollState();
void Sci2Card_WaitCleaningComplete();
void Sci2Card_WaitResetComplete();
void Sci2Card_WriteTrackData_PollState();
void Sci2Card_WriteTrackData_StartFlow();
void card_cleaning_state_machine();
void card_eject_init();
void card_eject_state_machine();
void card_read_state_machine();
void card_send_cleaning_cmd_init();
void card_send_read_cmd_init_dup_unused();
/* .rodata 0x8030E598..0x80310DB8: the test menu pages' texts and tables. */
#include "game/types/text_word.h"

extern char lbl_806D2D18[];
extern char lbl_806D2D1C[];
extern char lbl_806D2D20[];
extern char lbl_806D2D24[];
extern char lbl_806D2D28[];
extern char lbl_806D2D2C[];
extern char lbl_806D2D30[];
extern char lbl_806D2D34[];
extern char lbl_806D2D38[];
extern char lbl_806D2D40[];

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct CardRW_TestTopMenu_Page_rodata_80310118_Pool {
    char s_000[28];
    char s_01C[28];
    char s_038[24];
    char s_050[24];
    char s_068[24];
    char s_080[20];
    char s_094[16];
    char s_0A4[16];
    char s_0B4[36];
    char s_0D8[20];
    char s_0EC[12];
    char s_0F8[24];
    char s_110[36];
    char s_134[24];
    char s_14C[24];
    char s_164[24];
    char s_17C[20];
    char s_190[28];
    char s_1AC[24];
    char s_1C4[28];
    char s_1E0[32];
    char s_200[24];
    char s_218[28];
    char s_234[24];
    char s_24C[32];
    char s_26C[36];
    char s_290[28];
    char s_2AC[32];
    char s_2CC[28];
    char s_2E8[32];
    char s_308[40];
} CardRW_TestTopMenu_Page_rodata_80310118_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct OperationTime_Page_rodata_803104C4_Pool {
    char s_000[16];
    char s_010[20];
    char s_024[12];
    char s_030[20];
    char s_044[20];
    char s_058[20];
    char s_06C[20];
    char s_080[20];
    char s_094[20];
    char s_0A8[20];
    char s_0BC[20];
    char s_0D0[20];
    char s_0E4[20];
    char s_0F8[20];
    char s_10C[20];
    char s_120[24];
    char s_138[24];
    char s_150[20];
    char s_164[20];
    char s_178[24];
    char s_190[20];
    char s_1A4[28];
    char s_1C0[24];
    char s_1D8[16];
    char s_1E8[24];
    char s_200[28];
    char s_21C[28];
    char s_238[32];
    char s_258[28];
    char s_274[28];
    char s_290[24];
    char s_2A8[28];
    char s_2C4[36];
    char s_2E8[36];
    char s_30C[36];
    char s_330[28];
    char s_34C[24];
    char s_364[28];
    char s_380[16];
    char s_390[28];
    char s_3AC[32];
    char s_3CC[28];
    char s_3E8[32];
    char s_408[20];
    char s_41C[24];
    char s_434[32];
    char s_454[32];
    char s_474[32];
    char s_494[32];
    char s_4B4[28];
    char s_4D0[28];
    char s_4EC[28];
    char s_508[16];
    char s_518[20];
    char s_52C[28];
} OperationTime_Page_rodata_803104C4_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct CardRW_TestTopMenu_Page_rodata_80310A0C_Pool {
    char s_000[24];
    char s_018[12];
    char s_024[12];
    char s_030[16];
    char s_040[16];
    char s_050[28];
    char s_06C[12];
    char s_078[40];
    char s_0A0[40];
    char s_0C8[12];
    char s_0D4[40];
    char s_0FC[40];
    char s_124[28];
    char s_140[20];
    char s_154[28];
    char s_170[40];
    char s_198[28];
    char s_1B4[24];
    char s_1CC[28];
} CardRW_TestTopMenu_Page_rodata_80310A0C_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct SwitchTest_Page_rodata_80310BF4_Pool {
    char s_000[12];
    char s_00C[24];
    char s_024[32];
    char s_044[28];
    char s_060[32];
} SwitchTest_Page_rodata_80310BF4_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct MonitorTest_Page_rodata_80310C90_Pool {
    char s_000[16];
    char s_010[12];
    char s_01C[12];
    char s_028[12];
    char s_034[28];
    char s_050[28];
    char s_06C[12];
    char s_078[12];
    char s_084[12];
    char s_090[16];
    char s_0A0[32];
    char s_0C0[36];
    char s_0E4[12];
    char s_0F0[28];
    char s_10C[28];
} MonitorTest_Page_rodata_80310C90_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct data_803FDF28_rodata_8031125C_Pool {
    char s_000[12];
} data_803FDF28_rodata_8031125C_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct data_803FDF28_rodata_80311268_Pool {
    char s_000[12];
} data_803FDF28_rodata_80311268_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct data_803FDF28_rodata_80311274_Pool {
    char s_000[12];
} data_803FDF28_rodata_80311274_Pool;

/* anchor pool cut into its strings and numbers by value (text, floats, small integers),
 * not from code */
typedef struct data_803FDF28_rodata_80311280_Pool {
    char s_000[12];
} data_803FDF28_rodata_80311280_Pool;
/* 8-aligned in the original: probably the first object of a TU */
/* decl: FlashVectors / char */
const char lbl_8030E598[] __attribute__((aligned(8))) = "50cc URA";
const char lbl_8030E5A4[] = "100cc URA";
const char lbl_8030E5B0[] = "150cc URA";
const char lbl_8030E5BC[] = "take RANDOM";
const char lbl_8030E5C8[] = "take GOLD";
const char lbl_8030E5D4[] = "LOCATION TEST";
const char lbl_8030E5E4[] = "DONKEY KONG";
const char lbl_8030E5F0[] = "Ms.PAC-MAN";
const char lbl_8030E5FC[] = "Take Standard";
const char CardCreate_Page_rodata_8030E60C[] = "Take All";
/* element type read off the values (all floats), not from code; nothing
 * references it (force_active in config.yml) */
const float lbl_8030E618[264] = {
    0.0f, 0.0f, -300.0f, 0.0f, 0.0f,
    0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.7f, 0.9f, 0.0f,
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
    66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f,
    66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f,
    66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f,
    66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f,
    0.0f, 500.0f, 83.333336f, 1000.0f, 83.333336f, 2000.0f, 83.333336f, 3000.0f,
    83.333336f, 4000.0f, 83.333336f, 5000.0f, 83.333336f, 0.0f, 0.0f, 500.0f,
    83.333336f, 1000.0f, 83.333336f, 2000.0f, 83.333336f, 3000.0f, 83.333336f, 4000.0f,
    83.333336f, 5000.0f, 83.333336f, 0.0f, 0.0f, 500.0f, 83.333336f, 1000.0f,
    83.333336f, 2000.0f, 83.333336f, 3000.0f, 83.333336f, 4000.0f, 83.333336f, 5000.0f,
    83.333336f, 0.0f, 0.0f, 500.0f, 83.333336f, 1000.0f, 83.333336f, 2000.0f,
    83.333336f, 3000.0f, 83.333336f, 4000.0f, 83.333336f, 5000.0f, 83.333336f, 0.0f,
    0.0f, 500.0f, 83.333336f, 1000.0f, 83.333336f, 2000.0f, 83.333336f, 3000.0f,
    83.333336f, 4000.0f, 83.333336f, 5000.0f, 83.333336f, 0.0f, 0.0f, 500.0f,
    83.333336f, 1000.0f, 83.333336f, 2000.0f, 83.333336f, 3000.0f, 83.333336f, 4000.0f,
    83.333336f, 5000.0f, 83.333336f
};
const char lbl_8030EA38[] = "               GAME TEST        ";
const char lbl_8030EA5C[] = "                 MENU           ";
const char lbl_8030EA80[] = "GAME OPTIONS                    ";
const char lbl_8030EAA4[] = "I/O TEST                        ";
const char lbl_8030EAC8[] = "MONITOR TEST                    ";
const char lbl_8030EAEC[] = "SOUND SETTING                   ";
const char lbl_8030EB10[] = "CARD TEST                       ";
const char lbl_8030EB34[] = "CARD COST SETTING               ";
const char lbl_8030EB58[] = "CLOSE SETTING                   ";
const char lbl_8030EB7C[] = "BOOK KEEPING                    ";
const char lbl_8030EBA0[] = "DATA CLEAR                      ";
const char lbl_8030EBC4[] = "OTHERS                          ";
const char lbl_8030EBE8[] = "EXIT                            ";
const char lbl_8030EC0C[] = "      SELECT WITH SERVICE BUTTON";
const char lbl_8030EC30[] = "        AND PRESS TEST BUTTON   ";
const char lbl_8030EC54[] = "              GAME OPTIONS      ";
const char lbl_8030EC78[] = "           [DEFAULT IN      ]   ";
const char lbl_8030EC9C[] = "              LINK :            ";
const char lbl_8030ECC0[] = "PCB ID                          ";
const char lbl_8030ECE4[] = "                                ";
const char lbl_8030ED08[] = "STEERING POWER                  ";
const char lbl_8030ED2C[] = "CAMERA                          ";
const char lbl_8030ED50[] = "COIN                            ";
const char lbl_8030ED74[] = "ITEM BUTTON                     ";
const char lbl_8030ED98[] = "*DEBUG DISPLAY                   ";
const char lbl_8030EDBC[] = "SPEEDOMETER                     ";
const char lbl_8030EDE0[] = "               I/O TEST         ";
const char lbl_8030EE04[] = "GO TO [I/F] INITIALIZE          ";
const char lbl_8030EE28[] = "SWITCH TEST                     ";
const char lbl_8030EE4C[] = "LAMP TEST                       ";
const char lbl_8030EE70[] = "            I/F INITIALIZE      ";
const char lbl_8030EE94[] = "         STEERING               ";
const char lbl_8030EEB8[] = "         GAS                    ";
const char lbl_8030EEDC[] = "         BRAKE                  ";
const char lbl_8030EF00[] = "      KEEP HANDLEBAR CENTER AND ";
const char lbl_8030EF24[] = "PRESS SERVICE BUTTON TO STORE THE RESULT";
const char lbl_8030EF50[] = "              SWITCH TEST       ";
const char lbl_8030EF74[] = "               [ON:   ]         ";
const char lbl_8030EF98[] = "SERVICE                         ";
const char lbl_8030EFBC[] = "TEST                            ";
const char lbl_8030EFE0[] = "STEERING                        ";
const char lbl_8030F004[] = "GAS                             ";
const char lbl_8030F028[] = "BRAKE                           ";
const char lbl_8030F04C[] = "CANCEL BUTTON                   ";
const char lbl_8030F070[] = "      HOLD SERVICE BUTTON ON AND";
const char lbl_8030F094[] = "          PRESS TEST BUTTON     ";
const char lbl_8030F0B8[] = "               TO EXIT          ";
const char lbl_8030F0DC[] = "               LAMP TEST        ";
const char lbl_8030F100[] = "I/O TEST         ";
const char lbl_8030F114[] = "CAMERA CHECK       ";
const char lbl_8030F128[] = "  TAKE A PHOTO AND RELEASE:ITEM BUTTON";
const char lbl_8030F150[] = "              MONITOR TEST      ";
const char lbl_8030F174[] = "GRADATION PATTERN               ";
const char lbl_8030F198[] = "CROSSHATCH PATTERN              ";
const char lbl_8030F1BC[] = "VIEW ANGLE ADJUST               ";
const char lbl_8030F1E0[] = "FULL WHITE                      ";
const char lbl_8030F204[] = "             SOUND SETTING      ";
const char lbl_8030F228[] = "          GAME    (0- 15)       ";
const char lbl_8030F24C[] = "          ATTRACT (0- 15)       ";
const char lbl_8030F270[] = "               CARD TEST        ";
const char lbl_8030F294[] = "CLEANING                        ";
const char lbl_8030F2B8[] = "READ/WRITE TEST                 ";
const char lbl_8030F2DC[] = "CARD DISPENSER TEST             ";
const char lbl_8030F300[] = "PRINT TEST                      ";
const char lbl_8030F324[] = "CHECK CARD DATA                 ";
const char lbl_8030F348[] = "TRANSFER CARD DATA              ";
const char lbl_8030F36C[] = "RESTORE CARD DATA               ";
const char lbl_8030F390[] = "RESTORE CARD PRINT              ";
const char lbl_8030F3B4[] = "INITIALIZE                      ";
const char lbl_8030F3D8[] = "RENEW                           ";
const char lbl_8030F3FC[] = "DEBUG CARD                      ";
const char lbl_8030F420[] = "               CLEANING         ";
const char lbl_8030F444[] = "    RPS:                        ";
const char lbl_8030F468[] = "CLEANING START                  ";
const char lbl_8030F48C[] = "            READ/WRITE TEST     ";
const char lbl_8030F4B0[] = "TEST START                      ";
const char lbl_8030F4D4[] = "          CARD DISPENSER TEST   ";
const char lbl_8030F4F8[] = "              PRINT TEST        ";
const char lbl_8030F51C[] = "PRINT START                     ";
const char lbl_8030F540[] = "            CHECK CARD DATA     ";
const char lbl_8030F564[] = "CHECK START                     ";
const char lbl_8030F588[] = "          TRANSFER CARD DATA    ";
const char lbl_8030F5AC[] = "TRANSFER START                  ";
const char lbl_8030F5D0[] = "           RESTORE CARD DATA    ";
const char lbl_8030F5F4[] = " BACK UP DATA:                  ";
const char lbl_8030F618[] = "RESTORE START                   ";
const char lbl_8030F63C[] = "          RESTORE CARD PRINT    ";
const char lbl_8030F660[] = "              INITIALIZE        ";
const char lbl_8030F684[] = "INITIALIZE START                ";
const char lbl_8030F6A8[] = "                 RENEW          ";
const char lbl_8030F6CC[] = "RENEW START                     ";
const char lbl_8030F6F0[] = "           CARD COST SETTING    ";
const char lbl_8030F714[] = "  BUY A CARD          FREE      ";
const char lbl_8030F738[] = "  RENEW A CARD        FREE      ";
const char lbl_8030F75C[] = "             CLOSE SETTING      ";
const char lbl_8030F780[] = "  CLOCK                         ";
const char lbl_8030F7A4[] = "           BOOKKEEPING [1/7]    ";
const char lbl_8030F7C8[] = "POWER ON TIME                   ";
const char lbl_8030F7EC[] = "TOTAL PLAY TIME                 ";
const char lbl_8030F810[] = "AVE. PLAY TIME                  ";
const char lbl_8030F834[] = "PLAY/ON RATIO                   ";
const char lbl_8030F858[] = "PLAY COUNT                      ";
const char lbl_8030F87C[] = "TOTAL COIN                      ";
const char lbl_8030F8A0[] = "TOTAL SERVICE                   ";
const char lbl_8030F8C4[] = "NEXT PAGE                       ";
const char lbl_8030F8E8[] = "           BOOKKEEPING [2/7]    ";
const char lbl_8030F90C[] = "CARD PLAY COUNT                 ";
const char lbl_8030F930[] = "CARD PLAY RATIO                 ";
const char lbl_8030F954[] = "CARD OUT COUNT                  ";
const char lbl_8030F978[] = "CARD OUT RATIO                  ";
const char lbl_8030F99C[] = "REWRITE CARD COUNT              ";
const char lbl_8030F9C0[] = "MODE RATIO                      ";
const char lbl_8030F9E4[] = "GRAND PRIX   50cc               ";
const char lbl_8030FA08[] = "GRAND PRIX  100cc               ";
const char lbl_8030FA2C[] = "GRAND PRIX  150cc               ";
const char lbl_8030FA50[] = "VERSUS       50cc               ";
const char lbl_8030FA74[] = "VERSUS      100cc               ";
const char lbl_8030FA98[] = "VERSUS      150cc               ";
const char lbl_8030FABC[] = "TIME ATTACK 100cc               ";
const char lbl_8030FAE0[] = "TIME ATTACK 150cc               ";
const char lbl_8030FB04[] = "           BOOKKEEPING [3/7]    ";
const char lbl_8030FB28[] = "           *GRAND PRIX MODE*    ";
const char lbl_8030FB4C[] = "NO 50cc  CUP COMPLETE COUNT     ";
const char lbl_8030FB70[] = "NO 100cc CUP COMPLETE COUNT     ";
const char lbl_8030FB94[] = "NO 150cc CUP COMPLETE COUNT     ";
const char lbl_8030FBB8[] = "SP 50cc  CUP COMPLETE COUNT     ";
const char lbl_8030FBDC[] = "SP 100cc CUP COMPLETE COUNT     ";
const char lbl_8030FC00[] = "SP 150cc CUP COMPLETE COUNT     ";
const char lbl_8030FC24[] = "           BOOKKEEPING [4/7]    ";
const char lbl_8030FC48[] = "             *VERSUS MODE*      ";
const char lbl_8030FC6C[] = "CARD  PLAY RATIO                ";
const char lbl_8030FC90[] = "COURSE RATIO  S, L, SR, LR      ";
const char lbl_8030FCB4[] = " [YS]                           ";
const char lbl_8030FCD8[] = " [MS]                           ";
const char lbl_8030FCFC[] = " [SS]                           ";
const char lbl_8030FD20[] = " [DS]                           ";
const char lbl_8030FD44[] = " [WS]                           ";
const char lbl_8030FD68[] = " [PS]                           ";
const char lbl_8030FD8C[] = " [KS]                           ";
const char lbl_8030FDB0[] = " [RS]                           ";
const char lbl_8030FDD4[] = " [BS]                           ";
const char lbl_8030FDF8[] = "           BOOKKEEPING [5/7]    ";
const char lbl_8030FE1C[] = "          *TIME ATTACK MODE*    ";
const char lbl_8030FE40[] = "           BOOKKEEPING [6/7]    ";
const char lbl_8030FE64[] = "STAFF GHOST PLAY NUMBER  S, L, SR, LR";
const char lbl_8030FE8C[] = "           BOOKKEEPING [7/7]    ";
const char lbl_8030FEB0[] = "CHARACTER                       ";
const char lbl_8030FED4[] = "CARD BUYING                     ";
const char lbl_8030FEF8[] = "MA        LU        PE        KO";
const char lbl_8030FF1C[] = "KP        WA        DK        YO";
const char lbl_8030FF40[] = "PC        MS        AK        MC";
const char lbl_8030FF64[] = "NON CARD PLAY                   ";
const char lbl_8030FF88[] = "MA        LU        PE        BO";
const char lbl_8030FFAC[] = "TO        WA        DK        YO";
const char lbl_8030FFD0[] = "PC        MS        BL        MC";
const char lbl_8030FFF4[] = "                OTHERS          ";
const char lbl_80310018[] = "CLOCK                           ";
const char lbl_8031003C[] = "VER                             ";
const char lbl_80310060[] = "LANGUAGE                        ";
/* decl: char */
const char CardCreate_Page_rodata_80310084[36] = "              DATA CLEAR        ";
void *const lbl_803100A8[17] = {
    (void *)&lbl_806D2D18,
    (void *)&lbl_806D2D1C,
    (void *)&lbl_806D2D20,
    (void *)&lbl_806D2D24,
    (void *)&lbl_806D2D28,
    (void *)&lbl_806D2D2C,
    (void *)&lbl_806D2D30,
    (void *)&lbl_806D2D18,
    (void *)&lbl_806D2D1C,
    (void *)&lbl_806D2D20,
    (void *)&lbl_806D2D24,
    (void *)&lbl_806D2D28,
    (void *)&lbl_806D2D2C,
    (void *)&lbl_806D2D30,
    (void *)&lbl_806D2D34,
    (void *)&lbl_806D2D38,
    (void *)&lbl_806D2D40
};
const char lbl_803100EC[] = "clTestMode";
/* text only: a string pool (strings back to back, the code points into it) */
const char CardCreate_Page_rodata_803100F8[32] =
    "clJobRunner" "\0"
    "CARD R/W LINK ERROR";
const CardRW_TestTopMenu_Page_rodata_80310118_Pool CardRW_TestTopMenu_Page_rodata_80310118 = {
    "PLEASE PRESS TEST BUTTON",
    "CARD R/W DATA WRITE ERROR",
    "CARD R/W CARD JAM ERROR",
    "CARD R/W PRINTER ERROR",
    "CARD R/W SYSTEM ERROR",
    "CARD R/W CARD EMPTY",
    "ERROR : NO CARD",
    "ERROR : IN CARD",
    "ERROR : THIS CARD CAN NOT BE USED",
    "PLEASE TAKE CARD",
    "ERROR : ???",
    "   %02d   %02d   %02d",
    "%04d/%02d/%02d  %s  %02d:%02d:%02d",
    "MK2100-1-NA-MPR0-A36",
    "MK2100-4-NA-MPR0-A36",
    "MK2100-3-NA-MPR0-A36",
    "HI-SCORE INITIALIZE",
    "HI-SCORE INITIALIZE?  NO",
    "HI-SCORE INITIALIZE?",
    "HI-SCORE INITIALIZE?  YES",
    "HI-SCORE INITIALIZE   COMPLETE!",
    "BOOKKEEPING INITIALIZE",
    "BOOKKEEPING INITIALIZE?  NO",
    "BOOKKEEPING INITIALIZE?",
    "BOOKKEEPING INITIALIZE?  YES",
    "BOOKKEEPING INITIALIZE   COMPLETE!",
    "BACKUP MEMORY INITIALIZE",
    "BACKUP MEMORY INITIALIZE?  NO",
    "BACKUP MEMORY INITIALIZE?",
    "BACKUP MEMORY INITIALIZE?  YES",
    "BACKUP MEMORY INITIALIZE   COMPLETE!"
};
const char lbl_80310448[] = "%05.1f%%,   %05.1f%%,   %05.1f%%,   %05.1f%%";
const char lbl_80310478[] = "%05.1f%%";
const char lbl_80310484[] = "%06d, %06d, %06d, %06d";
const char lbl_8031049C[] = "%05.1f%%, %05.1f%%, %05.1f%%, %05.1f%%";
const OperationTime_Page_rodata_803104C4_Pool OperationTime_Page_rodata_803104C4 = {
    "%04dh%02dm%02ds",
    "%2d:%02d - %2d:%02d",
    "CARD CREATE",
    "CHR           %s",
    "50CC CLEAR    %s",
    "100CC CLEAR   %s",
    "150CC CLEAR   %s",
    "USED          %s",
    "GOLD          %s",
    "LOCATION TEST %s",
    "WINS          %d",
    "MILAGE        %d",
    "NORMAL ITEM   %s",
    "STARTING CARD RENEW",
    "PLEASE INSERT CARD",
    "NOW LOADING CARD DATA",
    "PLEASE WAIT A MOMENT",
    "DATA LOAD COMPLETED",
    "NOW WRITING DATA",
    "CARD RENEW COMPLETED",
    "NOW INITIALIZING",
    "INITIALIZATION COMPLETED",
    "STARTING CARD REPRINT",
    "NOW PRINTING",
    "CARD REPRINT COMPLETED",
    "PLEASE CHECK CARD PRINTING",
    "%04d/%02d/%02d %02d:%02d",
    "BACKUP DATA IS NOT AVAILABLE",
    "CARD DATA CAN NOT RESTORE",
    "STARTING CARD DATA REPAIR",
    "NOW WRITING CARD DATA",
    "CARD DATA REPAIR COMPLETED",
    "             !!!CAUTION!!!      ",
    "       ONCE DATA TRANSFER BEGINS,",
    "     OLD CARD DATA WILL BE DELETED",
    "STARTING CARD DATA TRANSFER",
    "DATA TRANSFER COMPLETED",
    "STARTING CARD DATA CHECK",
    "NOW CHECKING",
    "THIS CARD IS A SPECIAL CARD",
    "THIS CARD IS NO LONGER VALID",
    "THIS CARD IS A GAME CARD",
    "STARTING CARD R/W PRINT TEST",
    "NOW EJECTING CARD",
    "PRINT TEST COMPLETED",
    "STARTING CARD DISPENSING TEST",
    "CARD DISPENSER TEST COMPLETED",
    "STARTING CARD READ-WRITE TEST",
    "NOW WRITING AND LOADING DATA",
    "READ-WRITE TEST COMPLETED",
    "STARTING CARD R/W CLEANING",
    "PLEASE INSERT CLEANING CARD",
    "NOW CLEANING",
    "CLEANING COMPELTED",
    "PLEASE REMOVE CLEANING CARD"
};
const CardRW_TestTopMenu_Page_rodata_80310A0C_Pool CardRW_TestTopMenu_Page_rodata_80310A0C = {
    "CARD INITIALIZE WAIT",
    "NO SOUND",
    "LEFT+RIGHT",
    "SAMPLE(GAME)",
    "SAMPLE(ATTRACT)",
    "CAMERA IP INITIALIZE WAIT",
    "V POSITION",
    "                UP    DOWN    [    ]",
    "                               % 04d",
    "H POSITION",
    "                LEFT  RIGHT   [    ]",
    "V POSITION                    [    ]",
    "                UP    DOWN",
    "                UP",
    "                      DOWN",
    "H POSITION                    [    ]",
    "                LEFT  RIGHT",
    "                LEFT",
    "                      RIGHT"
};
const SwitchTest_Page_rodata_80310BF4_Pool SwitchTest_Page_rodata_80310BF4 = {
    "RIGHT OK",
    "HANDLE INITIALIZE WAIT",
    "         GO TO [SWITCH TEST]",
    "             !!WARNING!!",
    "         PCB INITIALIZE ERROR"
};
const char lbl_80310C74[] = "CAMERA CHECK (WAIT %02d)";
const MonitorTest_Page_rodata_80310C90_Pool MonitorTest_Page_rodata_80310C90 = {
    "CAMERA CHECK",
    "ON [LIGHT]",
    "ON [NORMAL]",
    "VS BONUS",
    "VS BONUS              ON",
    "VS BONUS              OFF",
    "BLUE&RED",
    "GAME MODE",
    "CARD GAME",
    "NON CARD GAME",
    "GAME MODE             CARD GAME",
    "GAME MODE             NON CARD GAME",
    "CARD R/W",
    "CARD R/W              ON",
    "CARD R/W              OFF"
};
extern char lbl_806D2C70[];
extern char lbl_806D2C74[];
extern char lbl_806D2C7C[];
extern char lbl_806D2C84[];
extern char lbl_806D2C9C[];
extern char lbl_806D2CA4[];
extern char lbl_806D2CAC[];
extern char lbl_806D2CB4[];
extern char lbl_806D2CBC[];
extern char lbl_806D2CC4[];
extern char lbl_806D2CCC[];
extern char lbl_806D2CD4[];
extern char lbl_806D2CDC[];
extern char lbl_806D2CE4[];
extern char lbl_806D2CEC[];
extern char lbl_806D2CF4[];
static const char * s_cardCreateCc0Names[3] = {
    (const char *)&lbl_806D2C70,
    (const char *)&lbl_806D2C74,
    (const char *)&lbl_8030E598,
};
static const char * s_cardCreateCc1Names[3] = {
    (const char *)&lbl_806D2C70,
    (const char *)&lbl_806D2C7C,
    (const char *)&lbl_8030E5A4,
};
static const char * s_cardCreateCc2Names[3] = {
    (const char *)&lbl_806D2C70,
    (const char *)&lbl_806D2C84,
    (const char *)&lbl_8030E5B0,
};
static const char * s_cardCreateCharacterNames[13] = {
    (const char *)&lbl_806D2C9C,
    (const char *)&lbl_806D2CA4,
    (const char *)&lbl_806D2CAC,
    (const char *)&lbl_806D2CB4,
    (const char *)&lbl_806D2CBC,
    (const char *)&lbl_806D2CC4,
    (const char *)&lbl_8030E5E4,
    (const char *)&lbl_806D2CCC,
    (const char *)&lbl_806D2CD4,
    (const char *)&lbl_8030E5F0,
    (const char *)&lbl_806D2CDC,
    (const char *)&lbl_806D2CE4,
    (const char *)&lbl_806D2CEC,
};
static int s_cardCreateWins[16] = {
    (int)0x0,
    (int)0x4,
    (int)0x9,
    (int)0xE,
    (int)0x13,
    (int)0x18,
    (int)0x1D,
    (int)0x22,
    (int)0x27,
    (int)0x2C,
    (int)0x31,
    (int)0x3B,
    (int)0x45,
    (int)0x4F,
    (int)0x59,
    (int)0x63,
};


struct MenuItem g_gameTestItems[16] = {
    {3, 1, lbl_8030EA38},
    {3, 2, lbl_8030EA5C},
    {3, 4, lbl_8030EA80},
    {3, 5, lbl_8030EAA4},
    {3, 6, lbl_8030EAC8},
    {3, 7, lbl_8030EAEC},
    {3, 8, lbl_8030EB10},
    {3, 9, lbl_8030EB34},
    {3, 10, lbl_8030EB58},
    {3, 11, lbl_8030EB7C},
    {3, 12, lbl_8030EBA0},
    {3, 13, lbl_8030EBC4},
    {3, 15, lbl_8030EBE8},
    {3, 17, lbl_8030EC0C},
    {3, 18, lbl_8030EC30},
    {0, 0, 0},
};
struct MenuItem g_gameTestItemsV2[13] = {
    {3, 1, lbl_8030EA38},
    {3, 2, lbl_8030EA5C},
    {3, 4, lbl_8030EA80},
    {3, 5, lbl_8030EAA4},
    {3, 6, lbl_8030EAC8},
    {3, 7, lbl_8030EAEC},
    {3, 8, lbl_8030EB7C},
    {3, 9, lbl_8030EBA0},
    {3, 10, lbl_8030EBC4},
    {3, 12, lbl_8030EBE8},
    {3, 17, lbl_8030EC0C},
    {3, 18, lbl_8030EC30},
    {0, 0, 0},
};
struct MenuItem g_gameSettingItems[29] = {
    {3, 1, lbl_8030EC54},
    {3, 2, lbl_8030EC78},
    {3, 4, lbl_8030EC9C},
    {3, 6, lbl_8030ECC0},
    {3, 8, lbl_8030ECE4},
    {3, 9, lbl_8030ED08},
    {3, 10, lbl_8030ED2C},
    {3, 11, lbl_8030ED50},
    {3, 12, lbl_8030ECE4},
    {3, 13, lbl_8030ED74},
    {3, 16, lbl_8030EBE8},
    {3, 17, lbl_8030EC0C},
    {3, 18, lbl_8030EC30},
    {0, 0, 0},
    {3, 1, lbl_8030EC54},
    {3, 2, lbl_8030EC78},
    {3, 4, lbl_8030EC9C},
    {3, 6, lbl_8030ECC0},
    {3, 8, lbl_8030ECE4},
    {3, 9, lbl_8030ED08},
    {3, 10, lbl_8030ED2C},
    {3, 11, lbl_8030ED50},
    {3, 12, lbl_8030ECE4},
    {3, 13, lbl_8030ED74},
    {2, 15, lbl_8030ED98},
    {3, 16, lbl_8030EBE8},
    {3, 17, lbl_8030EC0C},
    {3, 18, lbl_8030EC30},
    {0, 0, 0},
};
struct MenuItem g_gameSettingItemsB[31] = {
    {3, 1, lbl_8030EC54},
    {3, 2, lbl_8030EC78},
    {3, 4, lbl_8030EC9C},
    {3, 6, lbl_8030ECC0},
    {3, 8, lbl_8030ECE4},
    {3, 9, lbl_8030ECE4},
    {3, 10, lbl_8030ED08},
    {3, 11, lbl_8030ED2C},
    {3, 12, lbl_8030EDBC},
    {3, 13, lbl_8030ECE4},
    {3, 14, lbl_8030ED74},
    {3, 16, lbl_8030EBE8},
    {3, 17, lbl_8030EC0C},
    {3, 18, lbl_8030EC30},
    {0, 0, 0},
    {3, 1, lbl_8030EC54},
    {3, 2, lbl_8030EC78},
    {3, 4, lbl_8030EC9C},
    {3, 6, lbl_8030ECC0},
    {3, 8, lbl_8030ECE4},
    {3, 9, lbl_8030ECE4},
    {3, 10, lbl_8030ED08},
    {3, 11, lbl_8030ED2C},
    {3, 12, lbl_8030EDBC},
    {3, 13, lbl_8030ECE4},
    {3, 14, lbl_8030ED74},
    {2, 15, lbl_8030ED98},
    {3, 16, lbl_8030EBE8},
    {3, 17, lbl_8030EC0C},
    {3, 18, lbl_8030EC30},
    {0, 0, 0},
};
struct MenuItem g_gameSettingItemsA[27] = {
    {3, 1, lbl_8030EC54},
    {3, 2, lbl_8030EC78},
    {3, 4, lbl_8030EC9C},
    {3, 6, lbl_8030ECC0},
    {3, 8, lbl_8030ED08},
    {3, 9, lbl_8030ED2C},
    {3, 10, lbl_8030EDBC},
    {3, 11, lbl_8030ECE4},
    {3, 12, lbl_8030ED74},
    {3, 16, lbl_8030EBE8},
    {3, 17, lbl_8030EC0C},
    {3, 18, lbl_8030EC30},
    {0, 0, 0},
    {3, 1, lbl_8030EC54},
    {3, 2, lbl_8030EC78},
    {3, 4, lbl_8030EC9C},
    {3, 6, lbl_8030ECC0},
    {3, 8, lbl_8030ED08},
    {3, 9, lbl_8030ED2C},
    {3, 10, lbl_8030EDBC},
    {3, 11, lbl_8030ECE4},
    {3, 12, lbl_8030ED74},
    {2, 15, lbl_8030ED98},
    {3, 16, lbl_8030EBE8},
    {3, 17, lbl_8030EC0C},
    {3, 18, lbl_8030EC30},
    {0, 0, 0},
};
struct MenuItem g_monitorTestItems[9] = {
    {3, 1, lbl_8030EDE0},
    {3, 4, lbl_8030EE04},
    {3, 5, lbl_8030EE28},
    {3, 6, lbl_8030EE4C},
    {3, 7, lbl_8030ECE4},
    {3, 9, lbl_8030EBE8},
    {3, 17, lbl_8030EC0C},
    {3, 18, lbl_8030EC30},
    {0, 0, 0},
};
struct MenuItem g_handleInitItems[8] = {
    {3, 1, lbl_8030EDE0},
    {3, 2, lbl_8030EE70},
    {3, 4, lbl_8030EE94},
    {3, 5, lbl_8030EEB8},
    {3, 6, lbl_8030EEDC},
    {3, 10, lbl_8030EF00},
    {2, 11, lbl_8030EF24},
    {0, 0, 0},
};
void *g_switchTestMenuItems[45] = {
    (void *)0x3,
    (void *)0x1,
    (void *)&lbl_8030EDE0,
    (void *)0x3,
    (void *)0x2,
    (void *)&lbl_8030EF50,
    (void *)0x3,
    (void *)0x3,
    (void *)&lbl_8030EF74,
    (void *)0x3,
    (void *)0x5,
    (void *)&lbl_8030ED50,
    (void *)0x3,
    (void *)0x6,
    (void *)&lbl_8030EF98,
    (void *)0x3,
    (void *)0x7,
    (void *)&lbl_8030EFBC,
    (void *)0x3,
    (void *)0x8,
    (void *)&lbl_8030EFE0,
    (void *)0x3,
    (void *)0x9,
    (void *)&lbl_8030F004,
    (void *)0x3,
    (void *)0xA,
    (void *)&lbl_8030F028,
    (void *)0x3,
    (void *)0xB,
    (void *)&lbl_8030ED74,
    (void *)0x3,
    (void *)0xC,
    (void *)&lbl_8030F04C,
    (void *)0x3,
    (void *)0x10,
    (void *)&lbl_8030F070,
    (void *)0x3,
    (void *)0x11,
    (void *)&lbl_8030F094,
    (void *)0x3,
    (void *)0x12,
    (void *)&lbl_8030F0B8,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
struct MenuItem g_lampTestIndivItems[8] = {
    {3, 1, lbl_8030EDE0},
    {3, 2, lbl_8030F0DC},
    {3, 5, lbl_8030ED74},
    {3, 6, lbl_8030F04C},
    {3, 8, lbl_8030EBE8},
    {3, 17, lbl_8030EC0C},
    {3, 18, lbl_8030EC30},
    {0, 0, 0},
};
struct MenuItem g_cameraTestItems[6] = {
    {3, 1, lbl_8030F100},
    {3, 2, lbl_8030F114},
    {3, 12, lbl_8030F128},
    {3, 17, lbl_8030EC0C},
    {3, 18, lbl_8030EC30},
    {0, 0, 0},
};
struct MenuItem g_lampTestItems[9] = {
    {3, 1, lbl_8030F150},
    {3, 3, lbl_8030F174},
    {3, 4, lbl_8030F198},
    {3, 5, lbl_8030F1BC},
    {3, 6, lbl_8030F1E0},
    {3, 8, lbl_8030EBE8},
    {3, 17, lbl_8030EC0C},
    {3, 18, lbl_8030EC30},
    {0, 0, 0},
};
struct MenuItem g_speakerTestItems[13] = {
    {3, 1, lbl_8030F204},
    {3, 2, lbl_8030EC78},
    {3, 4, lbl_8030F228},
    {3, 5, lbl_8030F24C},
    {3, 6, lbl_8030ECE4},
    {3, 7, lbl_8030ECE4},
    {3, 8, lbl_8030ECE4},
    {3, 9, lbl_8030ECE4},
    {3, 11, lbl_8030ECE4},
    {3, 15, lbl_8030EBE8},
    {3, 17, lbl_8030EC0C},
    {3, 18, lbl_8030EC30},
    {0, 0, 0},
};
struct MenuItem g_cardRwTopItems[30] = {
    {3, 1, lbl_8030F270},
    {3, 3, lbl_8030F294},
    {3, 4, lbl_8030F2B8},
    {3, 5, lbl_8030F2DC},
    {3, 6, lbl_8030F300},
    {3, 7, lbl_8030F324},
    {3, 8, lbl_8030F348},
    {3, 9, lbl_8030F36C},
    {3, 10, lbl_8030F390},
    {3, 11, lbl_8030F3B4},
    {3, 13, lbl_8030EBE8},
    {3, 17, lbl_8030EC0C},
    {3, 18, lbl_8030EC30},
    {0, 0, 0},
    {3, 1, lbl_8030F270},
    {3, 3, lbl_8030F294},
    {3, 4, lbl_8030F2B8},
    {3, 5, lbl_8030F2DC},
    {3, 6, lbl_8030F300},
    {3, 7, lbl_8030F324},
    {3, 8, lbl_8030F348},
    {3, 9, lbl_8030F36C},
    {3, 10, lbl_8030F390},
    {3, 11, lbl_8030F3B4},
    {3, 12, lbl_8030F3D8},
    {3, 13, lbl_8030F3FC},
    {3, 15, lbl_8030EBE8},
    {3, 17, lbl_8030EC0C},
    {3, 18, lbl_8030EC30},
    {0, 0, 0},
};
struct MenuItem g_cleaningTestItems[8] = {
    {3, 1, lbl_8030F270},
    {3, 2, lbl_8030F420},
    {3, 3, lbl_8030F444},
    {3, 5, lbl_8030F468},
    {3, 15, lbl_8030EBE8},
    {3, 17, lbl_8030EC0C},
    {3, 18, lbl_8030EC30},
    {0, 0, 0},
};
struct MenuItem g_readWriteTestItems[8] = {
    {3, 1, lbl_8030F270},
    {3, 2, lbl_8030F48C},
    {3, 3, lbl_8030F444},
    {3, 5, lbl_8030F4B0},
    {3, 15, lbl_8030EBE8},
    {3, 17, lbl_8030EC0C},
    {3, 18, lbl_8030EC30},
    {0, 0, 0},
};
struct MenuItem g_dispenseTestItems[8] = {
    {3, 1, lbl_8030F270},
    {3, 2, lbl_8030F4D4},
    {3, 3, lbl_8030F444},
    {3, 5, lbl_8030F4B0},
    {3, 15, lbl_8030EBE8},
    {3, 17, lbl_8030EC0C},
    {3, 18, lbl_8030EC30},
    {0, 0, 0},
};
struct MenuItem g_printTestItems[8] = {
    {3, 1, lbl_8030F270},
    {3, 2, lbl_8030F4F8},
    {3, 3, lbl_8030F444},
    {3, 5, lbl_8030F51C},
    {3, 15, lbl_8030EBE8},
    {3, 17, lbl_8030EC0C},
    {3, 18, lbl_8030EC30},
    {0, 0, 0},
};
struct MenuItem g_cardDataCheckItems[8] = {
    {3, 1, lbl_8030F270},
    {3, 2, lbl_8030F540},
    {3, 3, lbl_8030F444},
    {3, 5, lbl_8030F564},
    {3, 15, lbl_8030EBE8},
    {3, 17, lbl_8030EC0C},
    {3, 18, lbl_8030EC30},
    {0, 0, 0},
};
struct MenuItem g_cardDataTransferItems[8] = {
    {3, 1, lbl_8030F270},
    {3, 2, lbl_8030F588},
    {3, 3, lbl_8030F444},
    {3, 7, lbl_8030F5AC},
    {3, 15, lbl_8030EBE8},
    {3, 17, lbl_8030EC0C},
    {3, 18, lbl_8030EC30},
    {0, 0, 0},
};
struct MenuItem g_dataRepairItems[9] = {
    {3, 1, lbl_8030F270},
    {3, 2, lbl_8030F5D0},
    {3, 3, lbl_8030F444},
    {3, 4, lbl_8030F5F4},
    {3, 5, lbl_8030F618},
    {3, 15, lbl_8030EBE8},
    {3, 17, lbl_8030EC0C},
    {3, 18, lbl_8030EC30},
    {0, 0, 0},
};
struct MenuItem g_reprintItems[8] = {
    {3, 1, lbl_8030F270},
    {3, 2, lbl_8030F63C},
    {3, 3, lbl_8030F444},
    {3, 5, lbl_8030F618},
    {3, 15, lbl_8030EBE8},
    {3, 17, lbl_8030EC0C},
    {3, 18, lbl_8030EC30},
    {0, 0, 0},
};
struct MenuItem g_cardRwInitItems[8] = {
    {3, 1, lbl_8030F270},
    {3, 2, lbl_8030F660},
    {3, 3, lbl_8030F444},
    {3, 5, lbl_8030F684},
    {3, 15, lbl_8030EBE8},
    {3, 17, lbl_8030EC0C},
    {3, 18, lbl_8030EC30},
    {0, 0, 0},
};
struct MenuItem g_renewItems[8] = {
    {3, 1, lbl_8030F270},
    {3, 2, lbl_8030F6A8},
    {3, 3, lbl_8030F444},
    {3, 7, lbl_8030F6CC},
    {3, 15, lbl_8030EBE8},
    {3, 17, lbl_8030EC0C},
    {3, 18, lbl_8030EC30},
    {0, 0, 0},
};
struct MenuItem g_cabinetSettingItems[8] = {
    {3, 1, lbl_8030F6F0},
    {3, 2, lbl_8030EC78},
    {3, 4, lbl_8030F714},
    {3, 5, lbl_8030F738},
    {3, 15, lbl_8030EBE8},
    {3, 17, lbl_8030EC0C},
    {3, 18, lbl_8030EC30},
    {0, 0, 0},
};
struct MenuItem g_clockSettingItems[5] = {
    {3, 1, lbl_8030F75C},
    {3, 3, lbl_8030F780},
    {3, 17, lbl_8030EC0C},
    {3, 18, lbl_8030EC30},
    {0, 0, 0},
};
struct MenuItem g_operationTimeItems[13] = {
    {3, 0, lbl_8030F7A4},
    {3, 2, lbl_8030F7C8},
    {3, 3, lbl_8030F7EC},
    {3, 4, lbl_8030F810},
    {3, 5, lbl_8030F834},
    {3, 6, lbl_8030F858},
    {3, 7, lbl_8030F87C},
    {3, 8, lbl_8030F8A0},
    {3, 16, lbl_8030F8C4},
    {3, 17, lbl_8030EBE8},
    {3, 18, lbl_8030EC0C},
    {3, 19, lbl_8030EC30},
    {0, 0, 0},
};
struct MenuItem g_packetRatioItems[20] = {
    {3, 0, lbl_8030F8E8},
    {3, 2, lbl_8030F90C},
    {3, 3, lbl_8030F930},
    {3, 4, lbl_8030F954},
    {3, 5, lbl_8030F978},
    {3, 6, lbl_8030F99C},
    {2, 7, lbl_8030F9C0},
    {3, 8, lbl_8030F9E4},
    {3, 9, lbl_8030FA08},
    {3, 10, lbl_8030FA2C},
    {3, 11, lbl_8030FA50},
    {3, 12, lbl_8030FA74},
    {3, 13, lbl_8030FA98},
    {3, 14, lbl_8030FABC},
    {3, 15, lbl_8030FAE0},
    {3, 16, lbl_8030F8C4},
    {3, 17, lbl_8030EBE8},
    {3, 18, lbl_8030EC0C},
    {3, 19, lbl_8030EC30},
    {0, 0, 0},
};
struct MenuItem g_packetRatioItemsV2[15] = {
    {3, 0, lbl_8030F8E8},
    {2, 2, lbl_8030F9C0},
    {3, 3, lbl_8030F9E4},
    {3, 4, lbl_8030FA08},
    {3, 5, lbl_8030FA2C},
    {3, 6, lbl_8030FA50},
    {3, 7, lbl_8030FA74},
    {3, 8, lbl_8030FA98},
    {3, 9, lbl_8030FABC},
    {3, 10, lbl_8030FAE0},
    {3, 16, lbl_8030F8C4},
    {3, 17, lbl_8030EBE8},
    {3, 18, lbl_8030EC0C},
    {3, 19, lbl_8030EC30},
    {0, 0, 0},
};
struct MenuItem g_statsItems[15] = {
    {3, 0, lbl_8030FB04},
    {3, 1, lbl_8030FB28},
    {3, 3, lbl_8030F858},
    {3, 4, lbl_8030F930},
    {3, 6, lbl_8030FB4C},
    {3, 7, lbl_8030FB70},
    {3, 8, lbl_8030FB94},
    {3, 10, lbl_8030FBB8},
    {3, 11, lbl_8030FBDC},
    {3, 12, lbl_8030FC00},
    {3, 16, lbl_8030F8C4},
    {3, 17, lbl_8030EBE8},
    {3, 18, lbl_8030EC0C},
    {3, 19, lbl_8030EC30},
    {0, 0, 0},
};
struct MenuItem g_statsItemsV2[120] = {
    {3, 0, lbl_8030FB04},
    {3, 1, lbl_8030FB28},
    {3, 3, lbl_8030F858},
    {3, 5, lbl_8030FB4C},
    {3, 6, lbl_8030FB70},
    {3, 7, lbl_8030FB94},
    {3, 9, lbl_8030FBB8},
    {3, 10, lbl_8030FBDC},
    {3, 11, lbl_8030FC00},
    {3, 16, lbl_8030F8C4},
    {3, 17, lbl_8030EBE8},
    {3, 18, lbl_8030EC0C},
    {3, 19, lbl_8030EC30},
    {0, 0, 0},
    {3, 0, lbl_8030FC24},
    {3, 1, lbl_8030FC48},
    {3, 3, lbl_8030F858},
    {3, 4, lbl_8030FC6C},
    {3, 7, lbl_8030FC90},
    {3, 8, lbl_8030FCB4},
    {3, 9, lbl_8030FCD8},
    {3, 10, lbl_8030FCFC},
    {3, 11, lbl_8030FD20},
    {3, 12, lbl_8030FD44},
    {3, 13, lbl_8030FD68},
    {3, 14, lbl_8030FD8C},
    {3, 15, lbl_8030FDB0},
    {3, 16, lbl_8030F8C4},
    {3, 17, lbl_8030EBE8},
    {3, 18, lbl_8030EC0C},
    {3, 19, lbl_8030EC30},
    {0, 0, 0},
    {3, 0, lbl_8030FC24},
    {3, 1, lbl_8030FC48},
    {3, 3, lbl_8030F858},
    {3, 4, lbl_8030FC6C},
    {3, 7, lbl_8030FC90},
    {3, 8, lbl_8030FCB4},
    {3, 9, lbl_8030FCD8},
    {3, 10, lbl_8030FCFC},
    {3, 11, lbl_8030FD20},
    {3, 12, lbl_8030FD44},
    {3, 13, lbl_8030FD68},
    {3, 14, lbl_8030FDD4},
    {3, 15, lbl_8030FDB0},
    {3, 16, lbl_8030F8C4},
    {3, 17, lbl_8030EBE8},
    {3, 18, lbl_8030EC0C},
    {3, 19, lbl_8030EC30},
    {0, 0, 0},
    {3, 0, lbl_8030FC24},
    {3, 1, lbl_8030FC48},
    {3, 3, lbl_8030F858},
    {3, 5, lbl_8030FC90},
    {3, 6, lbl_8030FCB4},
    {3, 7, lbl_8030FCD8},
    {3, 8, lbl_8030FCFC},
    {3, 9, lbl_8030FD20},
    {3, 10, lbl_8030FD44},
    {3, 11, lbl_8030FD68},
    {3, 12, lbl_8030FDD4},
    {3, 13, lbl_8030FDB0},
    {3, 16, lbl_8030F8C4},
    {3, 17, lbl_8030EBE8},
    {3, 18, lbl_8030EC0C},
    {3, 19, lbl_8030EC30},
    {0, 0, 0},
    {3, 0, lbl_8030FDF8},
    {3, 1, lbl_8030FE1C},
    {3, 3, lbl_8030F858},
    {3, 4, lbl_8030F930},
    {3, 6, lbl_8030FC90},
    {3, 7, lbl_8030FCB4},
    {3, 8, lbl_8030FCD8},
    {3, 9, lbl_8030FCFC},
    {3, 10, lbl_8030FD20},
    {3, 11, lbl_8030FD44},
    {3, 12, lbl_8030FD68},
    {3, 13, lbl_8030FD8C},
    {3, 14, lbl_8030FDB0},
    {3, 16, lbl_8030F8C4},
    {3, 17, lbl_8030EBE8},
    {3, 18, lbl_8030EC0C},
    {3, 19, lbl_8030EC30},
    {0, 0, 0},
    {3, 0, lbl_8030FDF8},
    {3, 1, lbl_8030FE1C},
    {3, 3, lbl_8030F858},
    {3, 4, lbl_8030F930},
    {3, 6, lbl_8030FC90},
    {3, 7, lbl_8030FCB4},
    {3, 8, lbl_8030FCD8},
    {3, 9, lbl_8030FCFC},
    {3, 10, lbl_8030FD20},
    {3, 11, lbl_8030FD44},
    {3, 12, lbl_8030FD68},
    {3, 13, lbl_8030FDD4},
    {3, 14, lbl_8030FDB0},
    {3, 16, lbl_8030F8C4},
    {3, 17, lbl_8030EBE8},
    {3, 18, lbl_8030EC0C},
    {3, 19, lbl_8030EC30},
    {0, 0, 0},
    {3, 0, lbl_8030FDF8},
    {3, 1, lbl_8030FE1C},
    {3, 3, lbl_8030F858},
    {3, 5, lbl_8030FC90},
    {3, 6, lbl_8030FCB4},
    {3, 7, lbl_8030FCD8},
    {3, 8, lbl_8030FCFC},
    {3, 9, lbl_8030FD20},
    {3, 10, lbl_8030FD44},
    {3, 11, lbl_8030FD68},
    {3, 12, lbl_8030FDD4},
    {3, 13, lbl_8030FDB0},
    {3, 16, lbl_8030F8C4},
    {3, 17, lbl_8030EBE8},
    {3, 18, lbl_8030EC0C},
    {3, 19, lbl_8030EC30},
    {0, 0, 0},
};
struct MenuItem g_netCounterItems[16] = {
    {3, 0, lbl_8030FE40},
    {3, 1, lbl_8030FE1C},
    {3, 3, lbl_8030FE64},
    {3, 4, lbl_8030FCB4},
    {3, 5, lbl_8030FCD8},
    {3, 6, lbl_8030FCFC},
    {3, 7, lbl_8030FD20},
    {3, 8, lbl_8030FD44},
    {3, 9, lbl_8030FD68},
    {3, 10, lbl_8030FD8C},
    {3, 11, lbl_8030FDB0},
    {3, 16, lbl_8030F8C4},
    {3, 17, lbl_8030EBE8},
    {3, 18, lbl_8030EC0C},
    {3, 19, lbl_8030EC30},
    {0, 0, 0},
};
struct MenuItem g_netCounterItemsV1[58] = {
    {3, 0, lbl_8030FE40},
    {3, 1, lbl_8030FE1C},
    {3, 3, lbl_8030FE64},
    {3, 4, lbl_8030FCB4},
    {3, 5, lbl_8030FCD8},
    {3, 6, lbl_8030FCFC},
    {3, 7, lbl_8030FD20},
    {3, 8, lbl_8030FD44},
    {3, 9, lbl_8030FD68},
    {3, 10, lbl_8030FDD4},
    {3, 11, lbl_8030FDB0},
    {3, 16, lbl_8030F8C4},
    {3, 17, lbl_8030EBE8},
    {3, 18, lbl_8030EC0C},
    {3, 19, lbl_8030EC30},
    {0, 0, 0},
    {3, 0, lbl_8030FE8C},
    {1, 2, lbl_8030FEB0},
    {2, 4, lbl_8030FED4},
    {4, 5, lbl_8030FEF8},
    {4, 6, lbl_8030FF1C},
    {4, 7, lbl_8030FF40},
    {4, 8, lbl_806D2CF4},
    {2, 9, lbl_8030FF64},
    {4, 10, lbl_8030FEF8},
    {4, 11, lbl_8030FF1C},
    {4, 12, lbl_8030FF40},
    {4, 13, lbl_806D2CF4},
    {3, 16, lbl_8030F8C4},
    {3, 17, lbl_8030EBE8},
    {3, 19, lbl_8030F094},
    {0, 0, 0},
    {3, 0, lbl_8030FE8C},
    {1, 2, lbl_8030FEB0},
    {2, 4, lbl_8030FED4},
    {4, 5, lbl_8030FF88},
    {4, 6, lbl_8030FFAC},
    {4, 7, lbl_8030FFD0},
    {4, 8, lbl_806D2CF4},
    {2, 9, lbl_8030FF64},
    {4, 10, lbl_8030FF88},
    {4, 11, lbl_8030FFAC},
    {4, 12, lbl_8030FFD0},
    {4, 13, lbl_806D2CF4},
    {3, 16, lbl_8030F8C4},
    {3, 17, lbl_8030EBE8},
    {3, 19, lbl_8030F094},
    {0, 0, 0},
    {3, 0, lbl_8030FE8C},
    {1, 2, lbl_8030FEB0},
    {4, 4, lbl_8030FF88},
    {4, 5, lbl_8030FFAC},
    {4, 6, lbl_8030FFD0},
    {4, 7, lbl_806D2CF4},
    {3, 16, lbl_8030F8C4},
    {3, 17, lbl_8030EBE8},
    {3, 19, lbl_8030F094},
    {0, 0, 0},
};
struct MenuItem g_systemInfoItems[7] = {
    {3, 1, lbl_8030FFF4},
    {3, 3, lbl_80310018},
    {3, 4, lbl_8031003C},
    {3, 6, lbl_80310060},
    {3, 17, lbl_8030EBE8},
    {3, 19, lbl_8030F094},
    {0, 0, 0},
};
struct MenuItem g_backupInitItems[4] = {
    {3, 1, CardCreate_Page_rodata_80310084},
    {3, 17, lbl_8030EC0C},
    {3, 18, lbl_8030EC30},
    {0, 0, 0},
};
struct RenewStep { CardRWStepFn tick; unsigned char checkError; unsigned char pad[3]; };
struct ReprintStep { CardRWStepFn tick; unsigned char checkError; unsigned char pad[3]; };
struct CardStep {
unsigned char (*fn)(void);
unsigned char checkError;
};
struct CardCheckStep {
unsigned char (*fn)(void);
unsigned char checkError;
};
struct PrintStep { CardRWStepFn tick; unsigned char checkError; unsigned char pad[3]; };
struct DispenseStep { CardRWStepFn tick; unsigned char checkError; unsigned char pad[3]; };
struct ReadWriteStep { CardRWStepFn tick; unsigned char checkError; unsigned char pad[3]; };
struct CleaningStep {
CardRWStepFn tick;
unsigned char checkError;
unsigned char pad[3];
};
/* run function and "check the reader error" byte of each state */
typedef struct CardRWTopStep {
    void *run;
    unsigned char checkError;
    unsigned char pad[3];
} CardRWTopStep;
CardRWTopStep g_cardRwTopSteps[8] = {
    { 0, 0, { 0, 0, 0 } },
    { (void *)&CardSavedata_LoadShadow_TriggerUnused, 0, { 0, 0, 0 } },
    { (void *)&CardSession_PollFsmStatus, 1, { 0, 0, 0 } },
    { (void *)&PostRace_StartScoreEntryFlow, 0, { 0, 0, 0 } },
    { (void *)&Sci2Card_PrintReceipt_PollState, 0, { 0, 0, 0 } },
    { (void *)&card_eject_init, 0, { 0, 0, 0 } },
    { (void *)&card_eject_state_machine, 0, { 0, 0, 0 } },
    { 0, 0, { 0, 0, 0 } }
};
struct CleaningStep g_cleaningTestSteps[8] = {
    { 0, 0 },
    { (unsigned char (*)())&card_send_cleaning_cmd_init, 0 },
    { (unsigned char (*)())&card_cleaning_state_machine, 1 },
    { (unsigned char (*)())&Sci2Card_BeginReset, 0 },
    { (unsigned char (*)())&Sci2Card_WaitCleaningComplete, 1 },
    { (unsigned char (*)())&card_eject_init, 0 },
    { (unsigned char (*)())&card_eject_state_machine, 1 },
    { 0, 0 }
};
struct ReadWriteStep g_readWriteTestSteps[10] = {
    { 0, 0 },
    { (unsigned char (*)())&Sci2Card_BeginCleaning, 0 },
    { (unsigned char (*)())&Sci2Card_WaitResetComplete, 1 },
    { (unsigned char (*)())&Sci2Card_WriteTrackData_StartFlow, 0 },
    { (unsigned char (*)())&Sci2Card_WriteTrackData_PollState, 1 },
    { (unsigned char (*)())&card_send_read_cmd_init_dup_unused, 0 },
    { (unsigned char (*)())&card_read_state_machine, 1 },
    { (unsigned char (*)())&card_eject_init, 0 },
    { (unsigned char (*)())&card_eject_state_machine, 1 },
    { 0, 0 }
};
struct DispenseStep g_dispenseTestSteps[6] = {
    { 0, 0 },
    { (unsigned char (*)())&Sci2Card_BeginCleaning, 0 },
    { (unsigned char (*)())&Sci2Card_WaitResetComplete, 1 },
    { (unsigned char (*)())&card_eject_init, 0 },
    { (unsigned char (*)())&card_eject_state_machine, 1 },
    { 0, 0 }
};
struct PrintStep g_printTestSteps[8] = {
    { 0, 0 },
    { (unsigned char (*)())&Sci2Card_BeginCleaning, 0 },
    { (unsigned char (*)())&Sci2Card_WaitResetComplete, 1 },
    { (unsigned char (*)())&PostRace_StartScoreEntryFlow_WithCardSave, 0 },
    { (unsigned char (*)())&Sci2Card_PrintReceipt_PollState, 1 },
    { (unsigned char (*)())&card_eject_init, 0 },
    { (unsigned char (*)())&card_eject_state_machine, 1 },
    { 0, 0 }
};
struct CardCheckStep g_cardCheckSteps[8] = {
    { 0, 0 },
    { (unsigned char (*)())&card_send_cleaning_cmd_init, 0 },
    { (unsigned char (*)())&card_cleaning_state_machine, 0 },
    { (unsigned char (*)())&card_send_read_cmd_init_dup_unused, 0 },
    { (unsigned char (*)())&card_read_state_machine, 1 },
    { (unsigned char (*)())&card_eject_init, 0 },
    { (unsigned char (*)())&card_eject_state_machine, 0 },
    { 0, 0 }
};
struct CardStep g_cardTransferSteps[20] = {
    { 0, 0 },
    { (unsigned char (*)())&card_send_cleaning_cmd_init, 0 },
    { (unsigned char (*)())&card_cleaning_state_machine, 0 },
    { (unsigned char (*)())&card_send_read_cmd_init_dup_unused, 0 },
    { (unsigned char (*)())&card_read_state_machine, 1 },
    { (unsigned char (*)())&Sci2Card_WriteTrackData_StartFlow, 0 },
    { (unsigned char (*)())&Sci2Card_WriteTrackData_PollState, 1 },
    { (unsigned char (*)())&PostRace_StartScoreEntryFlow, 0 },
    { (unsigned char (*)())&Sci2Card_PrintReceipt_PollState, 1 },
    { (unsigned char (*)())&card_eject_init, 0 },
    { (unsigned char (*)())&card_eject_state_machine, 0 },
    { (unsigned char (*)())&Sci2Card_BeginCleaning, 0 },
    { (unsigned char (*)())&Sci2Card_WaitResetComplete, 1 },
    { (unsigned char (*)())&Sci2Card_WriteTrackData_StartFlow, 0 },
    { (unsigned char (*)())&Sci2Card_WriteTrackData_PollState, 1 },
    { (unsigned char (*)())&PostRace_StartScoreEntryFlow, 0 },
    { (unsigned char (*)())&Sci2Card_PrintReceipt_PollState, 1 },
    { (unsigned char (*)())&card_eject_init, 0 },
    { (unsigned char (*)())&card_eject_state_machine, 0 },
    { 0, 0 }
};
struct ReprintStep g_dataRepairSteps[10] = {
    { 0, 0 },
    { (unsigned char (*)())&card_send_cleaning_cmd_init, 0 },
    { (unsigned char (*)())&card_cleaning_state_machine, 0 },
    { (unsigned char (*)())&Sci2Card_WriteTrackData_StartFlow, 0 },
    { (unsigned char (*)())&Sci2Card_WriteTrackData_PollState, 1 },
    { (unsigned char (*)())&PostRace_StartScoreEntryFlow, 0 },
    { (unsigned char (*)())&Sci2Card_PrintReceipt_PollState, 1 },
    { (unsigned char (*)())&card_eject_init, 0 },
    { (unsigned char (*)())&card_eject_state_machine, 0 },
    { 0, 0 }
};
struct ReprintStep g_reprintSteps[10] = {
    { 0, 0 },
    { (unsigned char (*)())&card_send_cleaning_cmd_init, 0 },
    { (unsigned char (*)())&card_cleaning_state_machine, 0 },
    { (unsigned char (*)())&card_send_read_cmd_init_dup_unused, 0 },
    { (unsigned char (*)())&card_read_state_machine, 1 },
    { (unsigned char (*)())&PostRace_StartScoreEntryFlow, 0 },
    { (unsigned char (*)())&Sci2Card_PrintReceipt_PollState, 1 },
    { (unsigned char (*)())&card_eject_init, 0 },
    { (unsigned char (*)())&card_eject_state_machine, 0 },
    { 0, 0 }
};
struct RenewStep g_renewSteps[16] = {
    { 0, 0 },
    { (unsigned char (*)())&card_send_cleaning_cmd_init, 0 },
    { (unsigned char (*)())&card_cleaning_state_machine, 0 },
    { (unsigned char (*)())&card_send_read_cmd_init_dup_unused, 0 },
    { (unsigned char (*)())&card_read_state_machine, 1 },
    { (unsigned char (*)())&card_eject_init, 0 },
    { (unsigned char (*)())&card_eject_state_machine, 0 },
    { (unsigned char (*)())&Sci2Card_BeginCleaning, 0 },
    { (unsigned char (*)())&Sci2Card_WaitResetComplete, 1 },
    { (unsigned char (*)())&Sci2Card_WriteTrackData_StartFlow, 0 },
    { (unsigned char (*)())&Sci2Card_WriteTrackData_PollState, 1 },
    { (unsigned char (*)())&PostRace_StartScoreEntryFlow, 0 },
    { (unsigned char (*)())&Sci2Card_PrintReceipt_PollState, 1 },
    { (unsigned char (*)())&card_eject_init, 0 },
    { (unsigned char (*)())&card_eject_state_machine, 0 },
    { 0, 0 }
};
C_REGION_END

/* ==== game/CardRW_ErrorDisplay.c (0x80066350) ==== */
#pragma cplusplus on

extern "C" {
void DrawText(void *ctx, int x, int y, int color, float scale, const char *fmt, ...);
extern const char lbl_806D2D48[4];
extern const char lbl_806D2D4C[4];
extern const char lbl_806D2D50[4];
extern const char lbl_806D2D54[4];
extern const char lbl_806D2D58[4];

unsigned char CardRW_ErrorDisplay(TestPage *self, unsigned char draw,
                                  unsigned char retry, unsigned char recover)
{
    const char *strings = lbl_8030E598;
    int error = self->error;
    if (error == 1) return 0;
    if (self->text == 0) return 1;
    if (error == 101) {
        if (draw) {
            DrawText(self->text, 84, 192, 7, 1.0f, lbl_806D2D48);
            DrawText(self->text, 84, 216, 7, 1.0f, strings + 0x1b6c);
            if (self->blink <= 30) {
                DrawText(self->text, 84, 264, 7, 1.0f, strings + 0x1b80);
            }
        }
        return 1;
    }
    if (error == 102) {
        if (draw) {
            DrawText(self->text, 84, 192, 7, 1.0f, lbl_806D2D4C);
            DrawText(self->text, 84, 216, 7, 1.0f, strings + 0x1b9c);
            if (self->blink <= 30) {
                DrawText(self->text, 84, 264, 7, 1.0f, strings + 0x1b80);
            }
        }
        return 1;
    }
    if (error == 104 || error == 100) {
        if (draw) {
            DrawText(self->text, 84, 192, 7, 1.0f, lbl_806D2D50);
            DrawText(self->text, 84, 216, 7, 1.0f, strings + 0x1bb8);
            if (self->blink <= 30) {
                DrawText(self->text, 84, 264, 7, 1.0f, strings + 0x1b80);
            }
        }
        return 1;
    }
    if (error == 105) {
        if (draw) {
            DrawText(self->text, 84, 192, 7, 1.0f, lbl_806D2D54);
            DrawText(self->text, 84, 216, 7, 1.0f, strings + 0x1bd0);
            if (self->blink <= 30) {
                DrawText(self->text, 84, 264, 7, 1.0f, strings + 0x1b80);
            }
        }
        return 1;
    }
    if (error == 106) {
        if (draw) {
            DrawText(self->text, 84, 192, 7, 1.0f, lbl_806D2D58);
            DrawText(self->text, 84, 216, 7, 1.0f, strings + 0x1be8);
            if (self->blink <= 30) {
                DrawText(self->text, 84, 264, 7, 1.0f, strings + 0x1b80);
            }
        }
        return 1;
    }
    if (error == 2) {
        if (draw) {
            DrawText(self->text, 84, 216, 7, 1.0f, strings + 0x1c00);
            if (self->blink <= 30) {
                DrawText(self->text, 84, 264, 7, 1.0f, strings + 0x1b80);
            }
        }
        return 1;
    }
    if (error == 6) {
        if (draw) {
            DrawText(self->text, 84, 216, 7, 1.0f, strings + 0x1c14);
            if (self->blink <= 30) {
                DrawText(self->text, 84, 264, 7, 1.0f, strings + 0x1b80);
            }
        }
        return 1;
    }
    if (error == 7) {
        if (draw) {
            DrawText(self->text, 84, 216, 7, 1.0f, strings + 0x1c24);
            if (self->blink <= 30) {
                DrawText(self->text, 84, 264, 7, 1.0f, strings + 0x1b80);
            }
        }
        return 1;
    }
    if (retry && error == 103) {
        if (draw) {
            DrawText(self->text, 84, 216, 7, 1.0f, strings + 0x1c34);
            if (self->blink <= 30) {
                DrawText(self->text, 84, 264, 7, 1.0f, strings + 0x1c58);
            }
        }
        return 1;
    }
    if (retry && error == 5) {
        if (draw) {
            DrawText(self->text, 84, 216, 7, 1.0f, strings + 0x1c34);
            if (self->blink <= 30) {
                DrawText(self->text, 84, 264, 7, 1.0f, strings + 0x1c58);
            }
        }
        return 1;
    }
    if (retry && recover && error == 4) {
        if (draw) {
            DrawText(self->text, 84, 216, 7, 1.0f, strings + 0x1c34);
            if (self->blink <= 30) {
                DrawText(self->text, 84, 264, 7, 1.0f, strings + 0x1c58);
            }
        }
        return 1;
    }
    if (error == 255) {
        if (draw) {
            DrawText(self->text, 84, 216, 7, 1.0f, strings + 0x1c6c);
            if (self->blink <= 30) {
                DrawText(self->text, 84, 264, 7, 1.0f, strings + 0x1b80);
            }
        }
        return 1;
    }
    return 0;
}
}
#pragma cplusplus off

/* ==== game/UI_PageDispatcher.c (0x800668fc) ==== */
C_REGION_BEGIN
int BackupMemoryInitialize_Page(TestPage *, int, int);
int CabinetSetting_Page(TestPage *, int, int);
int CameraTest_Page(TestPage *, int, int);
int CardCreate_Page(TestPage *, int, int);
int CardDataCheck_UI(TestPage *, int, int);
int CardDataTransfer_UI(TestPage *, int, int);
int CardRW_CleaningTest_Page(TestPage *, int, int);
int CardRW_DataRepair_Page(TestPage *, int, int);
int CardRW_DispenseTest_Page(TestPage *, int, int);
int CardRW_HardwareInit_Page(TestPage *, int, int);
int CardRW_PrintTest_Page(TestPage *, int, int);
int CardRW_ReadWriteTest_Page(struct ReadWritePage *, int, int);
int CardRW_Renew_Page(TestPage *, int, int);
int CardRW_Reprint_Page(TestPage *, int, int);
int CardRW_TestTopMenu_Page(struct TestPage *, int, int);
int ClockSetting_Page(TestPage *, int, int);
int GameSetting_Page(TestPage *, int, int);
int GameSetting_Page_VariantA(TestPage *, int, int);
int GameSetting_Page_VariantB(TestPage *, int, int);
int GameTestTopMenu_Page(TestPage *, int, int);
int HandleInitialize_Page(TestPage *, int, int);
int LampTestIndiv_Page(TestPage *, int, int);
int LampTest_Page(TestPage *, int, int);
int MonitorTest_Page(TestPage *, int, int);
int NetDiag_CounterPage(TestPage *, int, int);
int NetDiag_PacketPage(TestPage *, int, int);
int NetDiag_PacketRatioPage(TestPage *, int, int);
int NetDiag_QualityPage(TestPage *, int, int);
int OperationTime_Page(TestPage *, int, int);
int SpeakerTest_Page(TestPage *, int, int);
int Stats_Display_UI(TestPage *, int, int);
int Stats_PacketStats_UI(TestPage *, int, int);
int SwitchTest_Page(TestPage *, int, int);
int SystemInfo_UI(TestPage *, int, int);


int UI_PageDispatcher(TestPage *self, int phase)
{
switch (((unsigned int)self->next)) {
case 0:
GameTestTopMenu_Page(self, phase, -1);
return 1;
case 1:
if (self->variant == 0) {
GameSetting_Page(self, phase, -1);
} else if (self->variant == 1) {
GameSetting_Page_VariantB(self, phase, -1);
} else {
GameSetting_Page_VariantA(self, phase, -1);
}
return 1;
case 2:
MonitorTest_Page((TestPage *)self, phase, -1);
return 1;
case 11:
HandleInitialize_Page(self, phase, -1);
return 1;
case 12:
SwitchTest_Page(self, phase, -1);
return 1;
case 13:
LampTestIndiv_Page(self, phase, -1);
return 1;
case 14:
CameraTest_Page(self, phase, -1);
return 1;
case 3:
LampTest_Page(self, phase, -1);
return 1;
case 4:
SpeakerTest_Page(self, phase, -1);
return 1;
case 5:
CardRW_TestTopMenu_Page((struct TestPage *)self, phase, -1);
return 1;
case 15:
CardRW_CleaningTest_Page(self, phase, -1);
return 1;
case 16:
CardRW_ReadWriteTest_Page((struct ReadWritePage *)self, phase, -1);
return 1;
case 17:
CardRW_DispenseTest_Page(self, phase, -1);
return 1;
case 18:
CardRW_PrintTest_Page(self, phase, -1);
return 1;
case 19:
CardDataCheck_UI(self, phase, -1);
return 1;
case 20:
CardDataTransfer_UI(self, phase, -1);
return 1;
case 21:
CardRW_DataRepair_Page(self, phase, -1);
return 1;
case 22:
CardRW_Reprint_Page(self, phase, -1);
return 1;
case 23:
CardRW_HardwareInit_Page(self, phase, -1);
return 1;
case 24:
CardRW_Renew_Page(self, phase, -1);
return 1;
case 25:
CardCreate_Page(self, phase, -1);
return 1;
case 6:
CabinetSetting_Page(self, phase, -1);
return 1;
case 7:
ClockSetting_Page(self, phase, -1);
return 1;
case 8:
OperationTime_Page(self, phase, -1);
return 1;
case 26:
NetDiag_PacketRatioPage((TestPage *)self, phase, -1);
return 1;
case 27:
Stats_Display_UI(self, phase, -1);
return 1;
case 28:
NetDiag_PacketPage((TestPage *)self, phase, -1);
return 1;
case 29:
Stats_PacketStats_UI(self, phase, -1);
return 1;
case 30:
NetDiag_CounterPage(self, phase, -1);
return 1;
case 31:
NetDiag_QualityPage((TestPage *)self, phase, -1);
return 1;
case 9:
BackupMemoryInitialize_Page(self, phase, -1);
return 1;
case 10:
SystemInfo_UI(self, phase, -1);
return 1;
case 32:
return 1;
}
return 0;
}

C_REGION_END

/* ==== game/SystemInfo_UI.cpp (0x80066b74) ==== */
#pragma cplusplus on
#include "game/types/clInputInterface.h"
typedef clInputInterface InputPlayer;
extern "C"{
void *GetInputManager(void);
InputPlayer *InputMgr_GetPlayer(void *, int);
void DrawText(void *ctx, int x, int y, int color, float scale, const char *fmt, ...);
}
static inline void TestPage_DrawItems(TestPage *self, MenuItem *it, int sel)
{
int i;
for (i = 0; it[i].text != 0; i++) {
if (i != sel || self->blink <= 0x1E) {
if (self->text != 0) {
DrawText(self->text, it[i].x * 14, it[i].y * 24, 7, 1.0f, it[i].text);
}
}
}
}
#include <dolphin/os.h>
struct DayNames {
const char *name[7];
};
struct VariantNames {
const char *name[3];
};
extern "C"{

extern const char lbl_806D2D5C[6];
extern const char lbl_806D2D64[3];
extern int g_buildTime;
extern int g_buildDate;
void *BootStateStruct_Get(void);
}


extern "C"int SystemInfo_UI(TestPage *self, int phase, int arg)
{
const char *pool = lbl_8030E598;
DayNames days;
VariantNames variants;
OSCalendarTime t;
void *boot;
if (phase == 1) {
if (InputMgr_GetPlayer(GetInputManager(), 0)->IsPressed(0x1000)) {
self->next = 0;
}
}
if (phase == 2) {
TestPage_DrawItems(self, g_systemInfoItems, 4);
if (self->text != 0) {
days = *(DayNames *)(pool + 0x1B2C);
variants = *(VariantNames *)(pool + 0x1B48);
boot = BootStateStruct_Get();
OSTicksToCalendarTime(OSGetTime(), &t);
DrawText(self->text, 0xB6, 0x48, 7, 1.0f, pool + 0x1C90, t.year, t.mon + 1, t.mday,
days.name[t.wday], t.hour, t.min, t.sec);
if (boot != 0) {
if (self->variant == 0) {
DrawText(self->text, 0xB6, 0x60, 7, 1.0f, pool + 0x1CB4);
} else if (self->variant == 1) {
DrawText(self->text, 0xB6, 0x60, 7, 1.0f, pool + 0x1CCC);
} else {
DrawText(self->text, 0xB6, 0x60, 7, 1.0f, pool + 0x1CE4);
}
DrawText(self->text, 0xB6, 0x78, 7, 1.0f, lbl_806D2D5C, g_buildDate, g_buildTime);
}
DrawText(self->text, 0xB6, 0x90, 7, 1.0f, lbl_806D2D64, variants.name[self->variant]);
}
}
return 1;
}


/* ==== game/BackupMemoryInitialize_Page.cpp (0x80066e10) ==== */
extern "C"{
void *GetInputManager(void);
InputPlayer *InputMgr_GetPlayer(void *, int);
void DrawText(void *ctx, int x, int y, int color, float scale, const char *fmt, ...);
}
extern "C"{

extern const char lbl_806D2D68[5];
void Backup_ClearHiScores(void);
void Backup_ClearBookkeeping(void);
void Backup_ClearAll(void);
void Backup_PublishShadowCopy_Inline(void);
}


extern "C"int BackupMemoryInitialize_Page(TestPage *self, int phase, int arg)
{
const char *pool = lbl_8030E598;
InputPlayer *pl;
if (phase == 0) {
self->cursor = 3;
self->sub = 0;
}
if (phase == 1) {
pl = InputMgr_GetPlayer(GetInputManager(), 0);
if (self->sub == 0) {
if (pl->IsPressed(0x800)) {
self->blink = 0x1F;
if (++self->cursor > 3) {
self->cursor = 0;
}
}
if (pl->IsPressed(0x1000)) {
self->blink = 0x1F;
if (self->cursor == 3) {
self->next = 0;
} else {
self->sub = 1;
}
}
} else if (self->sub == 1 || self->sub == 2) {
if (pl->IsPressed(0x800)) {
self->blink = 0x1F;
if (++self->sub > 2) {
self->sub = 1;
}
}
if (pl->IsPressed(0x1000)) {
self->blink = 0x1F;
if (self->sub == 1) {
self->sub = 0;
} else {
self->sub = 3;
if (self->cursor == 0) {
Backup_ClearHiScores();
}
if (self->cursor == 1) {
Backup_ClearBookkeeping();
}
if (self->cursor == 2) {
Backup_ClearAll();
}
Backup_PublishShadowCopy_Inline();
}
}
} else if (++self->sub > 0x5A) {
self->sub = 0;
}
}
if (phase == 2) {
TestPage_DrawItems(self, g_backupInitItems, -1);
if (self->text != 0) {
if (self->cursor == 0) {
if (self->sub == 0) {
if (self->blink <= 0x1E) {
DrawText(self->text, 0x2A, 0x48, 7, 1.0f, pool + 0x1CFC);
}
} else if (self->sub == 1) {
if (self->blink <= 0x1E) {
DrawText(self->text, 0x2A, 0x48, 7, 1.0f, pool + 0x1D10);
} else {
DrawText(self->text, 0x2A, 0x48, 7, 1.0f, pool + 0x1D2C);
}
} else if (self->sub == 2) {
if (self->blink <= 0x1E) {
DrawText(self->text, 0x2A, 0x48, 7, 1.0f, pool + 0x1D44);
} else {
DrawText(self->text, 0x2A, 0x48, 7, 1.0f, pool + 0x1D2C);
}
} else {
DrawText(self->text, 0x2A, 0x48, 7, 1.0f, pool + 0x1D60);
}
} else {
DrawText(self->text, 0x2A, 0x48, 7, 1.0f, pool + 0x1CFC);
}
if (self->cursor == 1) {
if (self->sub == 0) {
if (self->blink <= 0x1E) {
DrawText(self->text, 0x2A, 0x78, 7, 1.0f, pool + 0x1D80);
}
} else if (self->sub == 1) {
if (self->blink <= 0x1E) {
DrawText(self->text, 0x2A, 0x78, 7, 1.0f, pool + 0x1D98);
} else {
DrawText(self->text, 0x2A, 0x78, 7, 1.0f, pool + 0x1DB4);
}
} else if (self->sub == 2) {
if (self->blink <= 0x1E) {
DrawText(self->text, 0x2A, 0x78, 7, 1.0f, pool + 0x1DCC);
} else {
DrawText(self->text, 0x2A, 0x78, 7, 1.0f, pool + 0x1DB4);
}
} else {
DrawText(self->text, 0x2A, 0x78, 7, 1.0f, pool + 0x1DEC);
}
} else {
DrawText(self->text, 0x2A, 0x78, 7, 1.0f, pool + 0x1D80);
}
if (self->cursor == 2) {
if (self->sub == 0) {
if (self->blink <= 0x1E) {
DrawText(self->text, 0x2A, 0xA8, 7, 1.0f, pool + 0x1E10);
}
} else if (self->sub == 1) {
if (self->blink <= 0x1E) {
DrawText(self->text, 0x2A, 0xA8, 7, 1.0f, pool + 0x1E2C);
} else {
DrawText(self->text, 0x2A, 0xA8, 7, 1.0f, pool + 0x1E4C);
}
} else if (self->sub == 2) {
if (self->blink <= 0x1E) {
DrawText(self->text, 0x2A, 0xA8, 7, 1.0f, pool + 0x1E68);
} else {
DrawText(self->text, 0x2A, 0xA8, 7, 1.0f, pool + 0x1E4C);
}
} else {
DrawText(self->text, 0x2A, 0xA8, 7, 1.0f, pool + 0x1E88);
}
} else {
DrawText(self->text, 0x2A, 0xA8, 7, 1.0f, pool + 0x1E10);
}
if (self->cursor == 3) {
if (self->blink <= 0x1E) {
DrawText(self->text, 0x2A, 0xF0, 7, 1.0f, lbl_806D2D68);
}
} else {
DrawText(self->text, 0x2A, 0xF0, 7, 1.0f, lbl_806D2D68);
}
}
}
return 1;
}


/* ==== game/NetDiag_QualityPage.c (0x80067494) ==== */

extern "C"{
void *GetInputManager(void);
InputPlayer *InputMgr_GetPlayer(void *, int);
void DrawText(void *ctx, int x, int y, int color, float scale, const char *fmt, ...);
}
extern "C"{

extern const float lbl_806D2D44, lbl_806D2D70, lbl_806D2D74;
int OperationTime_Page(TestPage *, int, int);
int NetDiag_QualityPage(TestPage *self, int phase, int arg)
{
char *tables = (*(char (*)[])&s_cardCreateCc0Names);
if (phase == 0) self->cursor = 0;
if (phase == 1) {
InputPlayer *input = InputMgr_GetPlayer(GetInputManager(), 0);
if (input->IsPressed(0x800)) {
self->blink = 31;
if (++self->cursor > 1) self->cursor = 0;
}
if (input->IsPressed(0x1000)) {
if (self->cursor == 0) {
self->next = 8;
OperationTime_Page(self, 0, -1);
} else self->next = 0;
}
}
if (phase == 2) {
unsigned int *stats = (unsigned int *)self->data;
float a0 = (float)stats[0x47C/4] / (float)stats[0x288/4];
float a1 = (float)stats[0x484/4] / (float)stats[0x288/4];
float a2 = (float)stats[0x48C/4] / (float)stats[0x288/4];
float a3 = (float)stats[0x494/4] / (float)stats[0x288/4];
float a4 = (float)stats[0x49C/4] / (float)stats[0x288/4];
float a5 = (float)stats[0x4A4/4] / (float)stats[0x288/4];
float a6 = (float)stats[0x4AC/4] / (float)stats[0x288/4];
float a7 = (float)stats[0x4B4/4] / (float)stats[0x288/4];
float a8 = (float)stats[0x4BC/4] / (float)stats[0x288/4];
float a9 = (float)stats[0x4C4/4] / (float)stats[0x288/4];
float a10 = (float)stats[0x4CC/4] / (float)stats[0x288/4];
float a11 = (float)stats[0x4D4/4] / (float)stats[0x288/4];
float a12 = (float)stats[0x4DC/4] / (float)stats[0x288/4];
if (stats[0x288/4] == 0) {
a0 = a1 = a2 = a3 = a4 = a5 = a6 = a7 = a8 = a9 = a10 = a11 = a12 = lbl_806D2D70;
}
if (self->variant != 2) {
unsigned int *s = (unsigned int *)self->data;
float b0 = (float)s[0x478/4] / (float)s[0x290/4];
float b1 = (float)s[0x480/4] / (float)s[0x290/4];
float b2 = (float)s[0x488/4] / (float)s[0x290/4];
float b3 = (float)s[0x490/4] / (float)s[0x290/4];
float b4 = (float)s[0x498/4] / (float)s[0x290/4];
float b5 = (float)s[0x4A0/4] / (float)s[0x290/4];
float b6 = (float)s[0x4A8/4] / (float)s[0x290/4];
float b7 = (float)s[0x4B0/4] / (float)s[0x290/4];
float b8 = (float)s[0x4B8/4] / (float)s[0x290/4];
float b9 = (float)s[0x4C0/4] / (float)s[0x290/4];
float b10 = (float)s[0x4C8/4] / (float)s[0x290/4];
float b11 = (float)s[0x4D0/4] / (float)s[0x290/4];
float b12 = (float)s[0x4D8/4] / (float)s[0x290/4];
if (s[0x290/4] == 0) {
b0 = b1 = b2 = b3 = b4 = b5 = b6 = b7 = b8 = b9 = b10 = b11 = b12 = lbl_806D2D70;
}
if (self->variant == 0)
TestPage_DrawItems(self, (MenuItem *)(tables + 0x191C), self->cursor + 12);
else
TestPage_DrawItems(self, (MenuItem *)(tables + 0x19DC), self->cursor + 12);
DrawText(self->text, 98, 120, 7, lbl_806D2D44, lbl_80310448, lbl_806D2D74 * b0, lbl_806D2D74 * b1, lbl_806D2D74 * b2, lbl_806D2D74 * b3);
DrawText(self->text, 98, 144, 7, lbl_806D2D44, lbl_80310448, lbl_806D2D74 * b4, lbl_806D2D74 * b5, lbl_806D2D74 * b6, lbl_806D2D74 * b7);
DrawText(self->text, 98, 168, 7, lbl_806D2D44, lbl_80310448, lbl_806D2D74 * b8, lbl_806D2D74 * b9, lbl_806D2D74 * b10, lbl_806D2D74 * b11);
DrawText(self->text, 98, 192, 7, lbl_806D2D44, lbl_80310478, lbl_806D2D74 * b12);
DrawText(self->text, 98, 240, 7, lbl_806D2D44, lbl_80310448, lbl_806D2D74 * a0, lbl_806D2D74 * a1, lbl_806D2D74 * a2, lbl_806D2D74 * a3);
DrawText(self->text, 98, 264, 7, lbl_806D2D44, lbl_80310448, lbl_806D2D74 * a4, lbl_806D2D74 * a5, lbl_806D2D74 * a6, lbl_806D2D74 * a7);
DrawText(self->text, 98, 288, 7, lbl_806D2D44, lbl_80310448, lbl_806D2D74 * a8, lbl_806D2D74 * a9, lbl_806D2D74 * a10, lbl_806D2D74 * a11);
DrawText(self->text, 98, 312, 7, lbl_806D2D44, lbl_80310478, lbl_806D2D74 * a12);
} else {
TestPage_DrawItems(self, (MenuItem *)(tables + 0x1A9C), self->cursor + 6);
DrawText(self->text, 98, 96, 7, lbl_806D2D44, lbl_80310448, lbl_806D2D74 * a0, lbl_806D2D74 * a1, lbl_806D2D74 * a2, lbl_806D2D74 * a3);
DrawText(self->text, 98, 120, 7, lbl_806D2D44, lbl_80310448, lbl_806D2D74 * a4, lbl_806D2D74 * a5, lbl_806D2D74 * a6, lbl_806D2D74 * a7);
DrawText(self->text, 98, 144, 7, lbl_806D2D44, lbl_80310448, lbl_806D2D74 * a8, lbl_806D2D74 * a9, lbl_806D2D74 * a10, lbl_806D2D74 * a11);
DrawText(self->text, 98, 168, 7, lbl_806D2D44, lbl_80310478, lbl_806D2D74 * a12);
}
}
return 1;
}
}

/* ==== game/NetDiag_CounterPage.c (0x80067f74) ==== */


#pragma use_lmw_stmw on

typedef struct NetStats {
    unsigned char pad00[0x2A0];
    unsigned int received; /* 0x2A0 */
    unsigned int dropped; /* 0x2A4 */
    unsigned int corrupted; /* 0x2A8 */
    unsigned char pad2AC[0x18];
    unsigned int errors; /* 0x2C4 */
    int counters[6]; /* 0x2C8 */
    unsigned char pad2E0[0x9C];
    int link[8][8]; /* 0x37C */
} NetStats;
extern "C"{


extern const float lbl_806D2D44;
void *GetInputManager(void);
InputPlayer *InputMgr_GetPlayer(void *, int);
int NetDiag_QualityPage(TestPage *, int, int);
void DrawText(void *ctx, int x, int y, int color, float scale, const char *fmt, ...);
static inline void DrawMenu(TestPage *self, MenuItem *items)
{
int selected = self->cursor + 11;
int i;
for (i = 0; items[i].text != 0; i++) {
if (i == selected && self->blink > 30) {
continue;
}
if (self->text != 0) {
DrawText(self->text, items[i].x * 14, items[i].y * 24, 7, lbl_806D2D44, items[i].text);
}
}
}
int NetDiag_CounterPage(TestPage *self, int mode, int arg)
{
NetStats *s;
if (mode == 0) {
self->cursor = 0;
}
if (mode == 1) {
InputPlayer *player = InputMgr_GetPlayer(GetInputManager(), 0);
if (player->IsPressed(0x800)) {
self->blink = 0x1F;
if (++self->cursor > 1) {
self->cursor = 0;
}
}
if (player->IsPressed(0x1000)) {
if (self->cursor == 0) {
self->next = 0x1F;
NetDiag_QualityPage((TestPage *)self, 0, -1);
} else {
self->next = 0;
}
}
}
if (mode == 2) {
s = ((NetStats *)self->data);
if (self->variant == 0) {
DrawMenu(self, g_netCounterItems);
} else {
DrawMenu(self, g_netCounterItemsV1);
}
DrawText(self->text, 126, 96, 7, lbl_806D2D44, lbl_80310484,
s->link[6][0], s->link[6][2], s->link[6][4], s->link[6][6]);
DrawText(self->text, 126, 120, 7, lbl_806D2D44, lbl_80310484,
s->link[0][0], s->link[0][2], s->link[0][4], s->link[0][6]);
DrawText(self->text, 126, 144, 7, lbl_806D2D44, lbl_80310484,
s->link[7][0], s->link[7][2], s->link[7][4], s->link[7][6]);
DrawText(self->text, 126, 168, 7, lbl_806D2D44, lbl_80310484,
s->link[1][0], s->link[1][2], s->link[1][4], s->link[1][6]);
DrawText(self->text, 126, 192, 7, lbl_806D2D44, lbl_80310484,
s->link[2][0], s->link[2][2], s->link[2][4], s->link[2][6]);
DrawText(self->text, 126, 216, 7, lbl_806D2D44, lbl_80310484,
s->link[3][0], s->link[3][2], s->link[3][4], s->link[3][6]);
DrawText(self->text, 126, 240, 7, lbl_806D2D44, lbl_80310484,
s->link[4][0], s->link[4][2], s->link[4][4], s->link[4][6]);
DrawText(self->text, 126, 264, 7, lbl_806D2D44, lbl_80310484,
s->link[5][0], s->link[5][2], s->link[5][4], s->link[5][6]);
}
return 1;
}
}

/* ==== game/Stats_PacketStats_UI.cpp (0x8006830c) ==== */
extern "C"{
void *GetInputManager(void);
InputPlayer *InputMgr_GetPlayer(void *, int);
void DrawText(void *ctx, int x, int y, int color, float scale, const char *fmt, ...);
}
extern "C"{

extern const char lbl_806D2D80[5];
extern const float lbl_806D2D44, lbl_806D2D70, lbl_806D2D74;
int NetDiag_CounterPage(TestPage *, int, int);
}


extern "C"int Stats_PacketStats_UI(TestPage *self, int phase, int unused)
{
char *tables = (*(char (*)[])&s_cardCreateCc0Names);
if (phase == 0) self->cursor = 0;
if (phase == 1) {
InputPlayer *input = InputMgr_GetPlayer(GetInputManager(), 0);
if (input->IsPressed(0x800)) {
self->blink = 31;
if (++self->cursor > 1) self->cursor = 0;
}
if (input->IsPressed(0x1000)) {
if (self->cursor == 0) {
self->next = 30;
NetDiag_CounterPage(self, 0, -1);
} else self->next = 0;
}
}
if (phase == 2) {
unsigned int *stats = (unsigned int *)self->data;
float total = (float)(stats[0x2B8/4] + stats[0x2BC/4]);
float ratio0 = (float)stats[0x374/4] / total;
float ratio1 = (float)stats[0x378/4] / total;
float ratio2 = (float)stats[0x380/4] / total;
float ratio3 = (float)stats[0x388/4] / total;
float ratio4 = (float)stats[0x390/4] / total;
float ratio5 = (float)stats[0x398/4] / total;
float ratio6 = (float)stats[0x3A0/4] / total;
float ratio7 = (float)stats[0x3A8/4] / total;
float ratio8 = (float)stats[0x3B0/4] / total;
float ratio9 = (float)stats[0x3B8/4] / total;
float ratio10 = (float)stats[0x3C0/4] / total;
float ratio11 = (float)stats[0x3C8/4] / total;
float ratio12 = (float)stats[0x3D0/4] / total;
float ratio13 = (float)stats[0x3D8/4] / total;
float ratio14 = (float)stats[0x3E0/4] / total;
float ratio15 = (float)stats[0x3E8/4] / total;
float ratio16 = (float)stats[0x3F0/4] / total;
float ratio17 = (float)stats[0x3F8/4] / total;
float ratio18 = (float)stats[0x400/4] / total;
float ratio19 = (float)stats[0x408/4] / total;
float ratio20 = (float)stats[0x410/4] / total;
float ratio21 = (float)stats[0x418/4] / total;
float ratio22 = (float)stats[0x420/4] / total;
float ratio23 = (float)stats[0x428/4] / total;
float ratio24 = (float)stats[0x430/4] / total;
float ratio25 = (float)stats[0x438/4] / total;
float ratio26 = (float)stats[0x440/4] / total;
float ratio27 = (float)stats[0x448/4] / total;
float ratio28 = (float)stats[0x450/4] / total;
float ratio29 = (float)stats[0x458/4] / total;
float ratio30 = (float)stats[0x460/4] / total;
float ratio31 = (float)stats[0x468/4] / total;
float ratio32 = (float)stats[0x470/4] / total;
if (lbl_806D2D70 == total) {
ratio0 = lbl_806D2D70;
ratio1 = ratio2 = ratio3 = ratio4 = ratio5 = ratio6 = ratio7 = ratio8 = lbl_806D2D70;
ratio9 = ratio10 = ratio11 = ratio12 = ratio13 = ratio14 = ratio15 = ratio16 = lbl_806D2D70;
ratio17 = ratio18 = ratio19 = ratio20 = ratio21 = ratio22 = ratio23 = ratio24 = lbl_806D2D70;
ratio25 = ratio26 = ratio27 = ratio28 = ratio29 = ratio30 = ratio31 = ratio32 = lbl_806D2D70;
}
int row;
if (self->variant != 2) {
if (self->variant == 0)
TestPage_DrawItems(self, (MenuItem *)(tables + 0x1520), self->cursor + 13);
else
TestPage_DrawItems(self, (MenuItem *)(tables + 0x15F8), self->cursor + 13);
DrawText(self->text, 420, 96, 7, lbl_806D2D44, lbl_80310478, lbl_806D2D74 * ratio0);
row = 7;
} else {
TestPage_DrawItems(self, (MenuItem *)(tables + 0x16D0), self->cursor + 12);
row = 6;
}
DrawText(self->text, 420, 72, 7, lbl_806D2D44, lbl_806D2D80, (int)total);
DrawText(self->text, 126, (row)*24, 7, lbl_806D2D44, lbl_8031049C, lbl_806D2D74 * ratio25, lbl_806D2D74 * ratio26, lbl_806D2D74 * ratio27, lbl_806D2D74 * ratio28);
DrawText(self->text, 126, (row + 1)*24, 7, lbl_806D2D44, lbl_8031049C, lbl_806D2D74 * ratio1, lbl_806D2D74 * ratio2, lbl_806D2D74 * ratio3, lbl_806D2D74 * ratio4);
DrawText(self->text, 126, (row + 2)*24, 7, lbl_806D2D44, lbl_8031049C, lbl_806D2D74 * ratio29, lbl_806D2D74 * ratio30, lbl_806D2D74 * ratio31, lbl_806D2D74 * ratio32);
DrawText(self->text, 126, (row + 3)*24, 7, lbl_806D2D44, lbl_8031049C, lbl_806D2D74 * ratio5, lbl_806D2D74 * ratio6, lbl_806D2D74 * ratio7, lbl_806D2D74 * ratio8);
DrawText(self->text, 126, (row + 4)*24, 7, lbl_806D2D44, lbl_8031049C, lbl_806D2D74 * ratio9, lbl_806D2D74 * ratio10, lbl_806D2D74 * ratio11, lbl_806D2D74 * ratio12);
DrawText(self->text, 126, (row + 5)*24, 7, lbl_806D2D44, lbl_8031049C, lbl_806D2D74 * ratio13, lbl_806D2D74 * ratio14, lbl_806D2D74 * ratio15, lbl_806D2D74 * ratio16);
DrawText(self->text, 126, (row + 6)*24, 7, lbl_806D2D44, lbl_8031049C, lbl_806D2D74 * ratio17, lbl_806D2D74 * ratio18, lbl_806D2D74 * ratio19, lbl_806D2D74 * ratio20);
DrawText(self->text, 126, (row + 7)*24, 7, lbl_806D2D44, lbl_8031049C, lbl_806D2D74 * ratio21, lbl_806D2D74 * ratio22, lbl_806D2D74 * ratio23, lbl_806D2D74 * ratio24);
}
return 1;
}


/* ==== game/NetDiag_PacketPage.c (0x80068d00) ==== */



extern "C"{
void *GetInputManager(void);
InputPlayer *InputMgr_GetPlayer(void *, int);
void DrawText(void *ctx, int x, int y, int color, float scale, const char *fmt, ...);
}
extern "C"{

extern const char lbl_806D2D80[5];
extern const float lbl_806D2D44, lbl_806D2D70, lbl_806D2D74;
int Stats_PacketStats_UI(TestPage *, int, int);
static inline unsigned int PacketTotal(TestPage *self)
{
unsigned int *stats = (unsigned int *)self->data;
return stats[0x2AC/4] + stats[0x2B0/4] + stats[0x2B4/4];
}
int NetDiag_PacketPage(TestPage *self, int phase, int arg)
{
char *tables = (*(char (*)[])&s_cardCreateCc0Names);
if (phase == 0) self->cursor = 0;
if (phase == 1) {
InputPlayer *input = InputMgr_GetPlayer(GetInputManager(), 0);
if (input->IsPressed(0x800)) {
self->blink = 31;
if (++self->cursor > 1) self->cursor = 0;
}
if (input->IsPressed(0x1000)) {
if (self->cursor == 0) {
self->next = 29;
Stats_PacketStats_UI(self, 0, -1);
} else self->next = 0;
}
}
if (phase == 2) {
float total = (float)PacketTotal(self);
unsigned int *stats = (unsigned int *)self->data;
float ratio0 = (float)stats[0x2E0/4] / total;
float ratio1 = (float)stats[0x2F4/4] / total;
float ratio2 = (float)stats[0x2F8/4] / total;
float ratio3 = (float)stats[0x2FC/4] / total;
float ratio4 = (float)stats[0x300/4] / total;
float ratio5 = (float)stats[0x304/4] / total;
float ratio6 = (float)stats[0x308/4] / total;
float ratio7 = (float)stats[0x30C/4] / total;
float ratio8 = (float)stats[0x310/4] / total;
float ratio9 = (float)stats[0x314/4] / total;
float ratio10 = (float)stats[0x318/4] / total;
float ratio11 = (float)stats[0x31C/4] / total;
float ratio12 = (float)stats[0x320/4] / total;
float ratio13 = (float)stats[0x324/4] / total;
float ratio14 = (float)stats[0x328/4] / total;
float ratio15 = (float)stats[0x32C/4] / total;
float ratio16 = (float)stats[0x330/4] / total;
float ratio17 = (float)stats[0x334/4] / total;
float ratio18 = (float)stats[0x338/4] / total;
float ratio19 = (float)stats[0x33C/4] / total;
float ratio20 = (float)stats[0x340/4] / total;
float ratio21 = (float)stats[0x344/4] / total;
float ratio22 = (float)stats[0x348/4] / total;
float ratio23 = (float)stats[0x34C/4] / total;
float ratio24 = (float)stats[0x350/4] / total;
float ratio25 = (float)stats[0x354/4] / total;
float ratio26 = (float)stats[0x358/4] / total;
float ratio27 = (float)stats[0x35C/4] / total;
float ratio28 = (float)stats[0x360/4] / total;
float ratio29 = (float)stats[0x364/4] / total;
float ratio30 = (float)stats[0x368/4] / total;
float ratio31 = (float)stats[0x36C/4] / total;
float ratio32 = (float)stats[0x370/4] / total;
int row;
if (lbl_806D2D70 == total) {
ratio0 = lbl_806D2D70;
ratio1 = ratio2 = ratio3 = ratio4 = ratio5 = ratio6 = ratio7 = ratio8 = lbl_806D2D70;
ratio9 = ratio10 = ratio11 = ratio12 = ratio13 = ratio14 = ratio15 = ratio16 = lbl_806D2D70;
ratio17 = ratio18 = ratio19 = ratio20 = ratio21 = ratio22 = ratio23 = ratio24 = lbl_806D2D70;
ratio25 = ratio26 = ratio27 = ratio28 = ratio29 = ratio30 = ratio31 = ratio32 = lbl_806D2D70;
}
if (self->variant != 2) {
if (self->variant == 0)
TestPage_DrawItems(self, (MenuItem *)(tables + 0x12A4), self->cursor + 13);
else
TestPage_DrawItems(self, (MenuItem *)(tables + 0x137C), self->cursor + 13);
DrawText(self->text, 420, 72, 7, lbl_806D2D44, lbl_806D2D80, (int)total);
DrawText(self->text, 420, 96, 7, lbl_806D2D44, lbl_80310478, lbl_806D2D74 * ratio0);
row = 8;
} else {
TestPage_DrawItems(self, (MenuItem *)(tables + 0x1454), self->cursor + 12);
DrawText(self->text, 420, 72, 7, lbl_806D2D44, lbl_806D2D80, total);
row = 6;
}
DrawText(self->text, 126, (row) * 24, 7, lbl_806D2D44, lbl_8031049C, lbl_806D2D74 * ratio25, lbl_806D2D74 * ratio26, lbl_806D2D74 * ratio27, lbl_806D2D74 * ratio28);
DrawText(self->text, 126, (row + 1) * 24, 7, lbl_806D2D44, lbl_8031049C, lbl_806D2D74 * ratio1, lbl_806D2D74 * ratio2, lbl_806D2D74 * ratio3, lbl_806D2D74 * ratio4);
DrawText(self->text, 126, (row + 2) * 24, 7, lbl_806D2D44, lbl_8031049C, lbl_806D2D74 * ratio29, lbl_806D2D74 * ratio30, lbl_806D2D74 * ratio31, lbl_806D2D74 * ratio32);
DrawText(self->text, 126, (row + 3) * 24, 7, lbl_806D2D44, lbl_8031049C, lbl_806D2D74 * ratio5, lbl_806D2D74 * ratio6, lbl_806D2D74 * ratio7, lbl_806D2D74 * ratio8);
DrawText(self->text, 126, (row + 4) * 24, 7, lbl_806D2D44, lbl_8031049C, lbl_806D2D74 * ratio9, lbl_806D2D74 * ratio10, lbl_806D2D74 * ratio11, lbl_806D2D74 * ratio12);
DrawText(self->text, 126, (row + 5) * 24, 7, lbl_806D2D44, lbl_8031049C, lbl_806D2D74 * ratio13, lbl_806D2D74 * ratio14, lbl_806D2D74 * ratio15, lbl_806D2D74 * ratio16);
DrawText(self->text, 126, (row + 6) * 24, 7, lbl_806D2D44, lbl_8031049C, lbl_806D2D74 * ratio17, lbl_806D2D74 * ratio18, lbl_806D2D74 * ratio19, lbl_806D2D74 * ratio20);
DrawText(self->text, 126, (row + 7) * 24, 7, lbl_806D2D44, lbl_8031049C, lbl_806D2D74 * ratio21, lbl_806D2D74 * ratio22, lbl_806D2D74 * ratio23, lbl_806D2D74 * ratio24);
}
return 1;
}
}

/* ==== game/Stats_Display_UI.cpp (0x80069720) ==== */
extern "C"{
void *GetInputManager(void);
InputPlayer *InputMgr_GetPlayer(void *, int);
void DrawText(void *ctx, int x, int y, int color, float scale, const char *fmt, ...);
}
extern "C"{


extern const char lbl_806D2D80[5];
extern const char lbl_806D2D88[5];
int NetDiag_PacketPage(TestPage *, int, int);
}


extern "C"int Stats_Display_UI(TestPage *self, int phase, int arg)
{
InputPlayer *pl;
NetStats *st;
unsigned int total;
float ratio;
int row;
if (phase == 0) {
self->cursor = 0;
}
if (phase == 1) {
pl = InputMgr_GetPlayer(GetInputManager(), 0);
if (pl->IsPressed(0x800)) {
self->blink = 0x1F;
if (++self->cursor > 1) {
self->cursor = 0;
}
}
if (pl->IsPressed(0x1000)) {
if (self->cursor == 0) {
self->next = 0x1C;
NetDiag_PacketPage((TestPage *)self, 0, -1);
} else {
self->next = 0;
}
}
}
if (phase == 2) {
st = (NetStats *)self->data;
total = st->received + st->dropped + st->corrupted;
ratio = (float)st->errors / (float)total;
if (total == 0) {
ratio = 0.0f;
}
if (self->variant != 2) {
TestPage_DrawItems(self, g_statsItems, self->cursor + 10);
DrawText(self->text, 0x1A4, 0x60, 7, 1.0f, lbl_80310478, 100.0f * ratio);
row = 6;
} else {
TestPage_DrawItems(self, g_statsItemsV2, self->cursor + 9);
row = 5;
}
DrawText(self->text, 0x1A4, 0x48, 7, 1.0f, lbl_806D2D80, total);
DrawText(self->text, 0x1C0, row * 24, 7, 1.0f, lbl_806D2D88, ((NetStats *)self->data)->counters[0]);
DrawText(self->text, 0x1C0, (row + 1) * 24, 7, 1.0f, lbl_806D2D88, ((NetStats *)self->data)->counters[1]);
DrawText(self->text, 0x1C0, (row + 2) * 24, 7, 1.0f, lbl_806D2D88, ((NetStats *)self->data)->counters[2]);
DrawText(self->text, 0x1C0, (row + 4) * 24, 7, 1.0f, lbl_806D2D88, ((NetStats *)self->data)->counters[3]);
DrawText(self->text, 0x1C0, (row + 5) * 24, 7, 1.0f, lbl_806D2D88, ((NetStats *)self->data)->counters[4]);
DrawText(self->text, 0x1C0, (row + 6) * 24, 7, 1.0f, lbl_806D2D88, ((NetStats *)self->data)->counters[5]);
}
return 1;
}


/* ==== game/NetDiag_PacketRatioPage.c (0x80069ab0) ==== */



extern "C"{
void *GetInputManager(void);
InputPlayer *InputMgr_GetPlayer(void *, int);
void DrawText(void *ctx, int x, int y, int color, float scale, const char *fmt, ...);
}
extern "C"{

extern const char lbl_806D2D80[5];
extern const float lbl_806D2D44, lbl_806D2D70, lbl_806D2D74;
int Stats_Display_UI(TestPage *, int, int);
int NetDiag_PacketRatioPage(TestPage *self, int phase, int arg)
{
if (phase == 0) self->cursor = 0;
if (phase == 1) {
InputPlayer *input = InputMgr_GetPlayer(GetInputManager(), 0);
if (input->IsPressed(0x800)) {
self->blink = 31;
if (++self->cursor > 1) self->cursor = 0;
}
if (input->IsPressed(0x1000)) {
if (self->cursor == 0) {
self->next = 27;
Stats_Display_UI(self, 0, -1);
} else self->next = 0;
}
}
if (phase == 2) {
unsigned int *stats = (unsigned int *)self->data;
unsigned int total = stats[0x27C/4];
float r0 = (float)stats[0x28C/4] / (float)total;
float r1 = (float)stats[0x294/4] / (float)total;
float r2 = (float)stats[0x2A0/4] / (float)total;
float r3 = (float)stats[0x2A4/4] / (float)total;
float r4 = (float)stats[0x2A8/4] / (float)total;
float r5 = (float)stats[0x2AC/4] / (float)total;
float r6 = (float)stats[0x2B0/4] / (float)total;
float r7 = (float)stats[0x2B4/4] / (float)total;
float r8 = (float)stats[0x2B8/4] / (float)total;
float r9 = (float)stats[0x2BC/4] / (float)total;
int row;
if (total == 0) {
r0 = r1 = r8 = r9 = r5 = r6 = r7 = r2 = r3 = r4 = lbl_806D2D70;
}
if (self->variant != 2) {
TestPage_DrawItems(self, g_packetRatioItems, self->cursor + 15);
DrawText(self->text, 420, 48, 7, lbl_806D2D44, lbl_806D2D80, ((unsigned int *)self->data)[0x28C/4]);
DrawText(self->text, 420, 72, 7, lbl_806D2D44, lbl_80310478, lbl_806D2D74 * r0);
DrawText(self->text, 420, 96, 7, lbl_806D2D44, lbl_806D2D80, ((unsigned int *)self->data)[0x294/4]);
DrawText(self->text, 420, 120, 7, lbl_806D2D44, lbl_80310478, lbl_806D2D74 * r1);
DrawText(self->text, 420, 144, 7, lbl_806D2D44, lbl_806D2D80, ((unsigned int *)self->data)[0x29C/4]);
row = 8;
} else {
TestPage_DrawItems(self, g_packetRatioItemsV2, self->cursor + 10);
row = 3;
}
DrawText(self->text, 420, row * 24, 7, lbl_806D2D44, lbl_80310478, lbl_806D2D74 * r2);
DrawText(self->text, 420, (row + 1) * 24, 7, lbl_806D2D44, lbl_80310478, lbl_806D2D74 * r3);
DrawText(self->text, 420, (row + 2) * 24, 7, lbl_806D2D44, lbl_80310478, lbl_806D2D74 * r4);
DrawText(self->text, 420, (row + 3) * 24, 7, lbl_806D2D44, lbl_80310478, lbl_806D2D74 * r5);
DrawText(self->text, 420, (row + 4) * 24, 7, lbl_806D2D44, lbl_80310478, lbl_806D2D74 * r6);
DrawText(self->text, 420, (row + 5) * 24, 7, lbl_806D2D44, lbl_80310478, lbl_806D2D74 * r7);
DrawText(self->text, 420, (row + 6) * 24, 7, lbl_806D2D44, lbl_80310478, lbl_806D2D74 * r8);
DrawText(self->text, 420, (row + 7) * 24, 7, lbl_806D2D44, lbl_80310478, lbl_806D2D74 * r9);
}
return 1;
}
}


/* ==== game/OperationTime_Page.cpp (0x8006a160) ==== */
extern "C"{
void *GetInputManager(void);
InputPlayer *InputMgr_GetPlayer(void *, int);
void DrawText(void *ctx, int x, int y, int color, float scale, const char *fmt, ...);
}
struct OperationStats {
unsigned char pad_0[0x278];
unsigned int playSeconds;
unsigned int counters[3];
};
extern "C"{

extern const char lbl_806D2D80[5];
unsigned int OperationClock_GetLifetimeSeconds(void);
void OperationClock_Commit(void);
int NetDiag_PacketRatioPage(TestPage *, int, int);
}
static inline void OperationTime_DrawHMS(TestPage *self, int y, unsigned int secs)
{
DrawText(self->text, 0x1A4, y, 7, 1.0f, (const char *)&OperationTime_Page_rodata_803104C4, secs / 3600, (secs / 60) % 60, secs % 60);
}


extern "C"int OperationTime_Page(TestPage *self, int phase, int arg)
{
InputPlayer *pl;
OperationStats *st;
unsigned int life;
unsigned int play;
unsigned int avg;
float ratio;
if (phase == 0) {
self->cursor = 0;
}
if (phase == 1) {
pl = InputMgr_GetPlayer(GetInputManager(), 0);
if (pl->IsPressed(0x800)) {
self->blink = 0x1F;
if (++self->cursor > 1) {
self->cursor = 0;
}
}
if (pl->IsPressed(0x1000)) {
OperationClock_Commit();
if (self->cursor == 0) {
self->next = 0x1A;
NetDiag_PacketRatioPage((TestPage *)self, 0, -1);
} else {
self->next = 0;
}
}
}
if (phase == 2) {
TestPage_DrawItems(self, g_operationTimeItems, self->cursor + 8);
if (self->text != 0) {
life = OperationClock_GetLifetimeSeconds();
st = (OperationStats *)self->data;
play = st->playSeconds;
avg = play / st->counters[0];
ratio = (float)play / (float)life;
if (life == 0) {
ratio = 0.0f;
}
if (st->counters[0] == 0) {
avg = 0;
}
OperationTime_DrawHMS(self, 0x30, life);
OperationTime_DrawHMS(self, 0x48, play);
OperationTime_DrawHMS(self, 0x60, avg);
DrawText(self->text, 0x1A4, 0x78, 7, 1.0f, lbl_80310478, 100.0f * ratio);
DrawText(self->text, 0x1A4, 0x90, 7, 1.0f, lbl_806D2D80, ((OperationStats *)self->data)->counters[0]);
DrawText(self->text, 0x1A4, 0xA8, 7, 1.0f, lbl_806D2D80, ((OperationStats *)self->data)->counters[1]);
DrawText(self->text, 0x1A4, 0xC0, 7, 1.0f, lbl_806D2D80, ((OperationStats *)self->data)->counters[2]);
}
}
return 1;
}


/* ==== game/ClockSetting_Page.cpp (0x8006a500) ==== */
extern "C"{
void *GetInputManager(void);
InputPlayer *InputMgr_GetPlayer(void *, int);
void DrawText(void *ctx, int x, int y, int color, float scale, const char *fmt, ...);
}
typedef long long OSTime;
struct ClockEntry {
signed char hour;
signed char min;
};
struct ClockSettings {
unsigned char pad_0[0x53];
ClockEntry day[7];
};
extern "C"{

extern const char lbl_806D2D64[3];
extern const char lbl_806D2D68[5];
extern const char lbl_806D2D90[2];
extern const char lbl_806D2D94[4];
extern const char lbl_806D2D98[4];
extern const char lbl_806D2D9C[5];
void Backup_PublishShadowCopy_Inline(void);
}
static inline ClockEntry *ClockSetting_Entry(TestPage *self)
{
return &((ClockSettings *)self->data)->day[self->cursor];
}


extern "C"int ClockSetting_Page(TestPage *self, int phase, int arg)
{
const char *pool = lbl_8030E598;
DayNames days;
OSCalendarTime t;
int y;
InputPlayer *pl;
int i;
if (phase == 0) {
self->cursor = 7;
self->sub = 0;
}
if (phase == 1) {
pl = InputMgr_GetPlayer(GetInputManager(), 0);
if (self->sub == 0) {
if (pl->IsPressed(0x800)) {
self->blink = 0x1F;
if (++self->cursor > 7) {
self->cursor = 0;
}
}
if (pl->IsPressed(0x1000)) {
if (self->cursor != 7) {
self->sub = 1;
} else {
Backup_PublishShadowCopy_Inline();
self->next = 0;
}
}
} else {
if (pl->IsPressed(0x800)) {
if (self->sub == 1) {
if (++(((ClockEntry *)((char *)(self)->data + 0x53))[self->cursor]) .hour > 0x18) {
(((ClockEntry *)((char *)(self)->data + 0x53))[self->cursor]) .hour = 0;
}
} else if (((((ClockEntry *)((char *)(self)->data + 0x53))[self->cursor]) .min += 15) >= 60) {
(((ClockEntry *)((char *)(self)->data + 0x53))[self->cursor]) .min = 0;
}
}
if (pl->IsPressed(0x1000)) {
if (self->sub == 1 && (((ClockEntry *)((char *)(self)->data + 0x53))[self->cursor]) .hour == 0) {
self->sub = 0;
} else {
self->sub = (self->sub + 1) % 3;
}
}
}
}
if (phase == 2) {
days = *(DayNames *)(pool + 0x1B10);
TestPage_DrawItems(self, g_clockSettingItems, -1);
if (self->text != 0) {
for (i = 0; i < 7; i++) {
if (i != self->cursor || self->sub != 0 || self->blink <= 0x1E) {
DrawText(self->text, 0x2A, (i + 5) * 24, 7, 1.0f, lbl_806D2D64, days.name[i]);
}
y = (i + 5) * 24;
DrawText(self->text, 0x7E, y, 7, 1.0f, lbl_806D2D90);
if (i != self->cursor || self->sub != 1 || self->blink <= 0x1E) {
int h = (((ClockSettings *)(self)->data)->day[i]) .hour;
if ((((ClockSettings *)(self)->data)->day[i]) .hour == 0) {
DrawText(self->text, 0xE0, y, 7, 1.0f, lbl_806D2D94);
} else {
DrawText(self->text, 0xE0, y, 4, 1.0f, lbl_806D2D98, h);
}
}
if ((((ClockSettings *)(self)->data)->day[i]) .hour != 0) {
DrawText(self->text, 0xFC, y, 4, 1.0f, lbl_806D2D90);
}
if (i != self->cursor || self->sub != 2 || self->blink <= 0x1E) {
if ((((ClockSettings *)(self)->data)->day[i]) .hour != 0) {
DrawText(self->text, 0x10A, y, 4, 1.0f, lbl_806D2D9C, (((ClockSettings *)(self)->data)->day[i]) .min);
}
}
if ((((ClockSettings *)(self)->data)->day[i]) .hour != 0) {
int h = (((ClockSettings *)(self)->data)->day[i]) .hour;
int m = (((ClockSettings *)(self)->data)->day[i]) .min;
int startH = h;
int startM = m - 10;
int endH = h;
int endM = m + 10;
if (startM < 0) {
startM = 50;
startH = h - 1;
}
if (endM >= 60) {
endM = 0;
endH = endH + 1;
}
DrawText(self->text, 0x142, y, 7, 1.0f, pool + 0x1F3C, startH, startM, endH, endM);
}
}
if (self->cursor != 7 || self->blink <= 0x1E) {
DrawText(self->text, 0x2A, 0x138, 7, 1.0f, lbl_806D2D68);
}
OSTicksToCalendarTime(OSGetTime(), &t);
DrawText(self->text, 0xE0, 0x48, 7, 1.0f, pool + 0x1C90, t.year, t.mon + 1, t.mday,
days.name[t.wday], t.hour, t.min, t.sec);
}
}
return 1;
}


/* ==== game/CabinetSetting_Page.cpp (0x8006aa84) ==== */
extern "C"{
void *GetInputManager(void);
InputPlayer *InputMgr_GetPlayer(void *, int);
void DrawText(void *ctx, int x, int y, int color, float scale, const char *fmt, ...);
}
struct CabinetSettings {
unsigned char pad_0[0x50];
unsigned char flagA;
unsigned char flagB;
};
extern "C"{

extern const char lbl_806D2D94[4];
extern const char lbl_806D2DA4[6];
extern const char lbl_806D2DAC[3];
void Backup_PublishShadowCopy_Inline(void);
}


extern "C"int CabinetSetting_Page(TestPage *self, int phase, int arg)
{
InputPlayer *pl;
CabinetSettings *cs;
if (phase == 0) {
self->cursor = 2;
}
if (phase == 1) {
pl = InputMgr_GetPlayer(GetInputManager(), 0);
if (pl->IsPressed(0x800)) {
self->blink = 0x1F;
if (++self->cursor > 2) {
self->cursor = 0;
}
}
if (pl->IsPressed(0x1000)) {
if (self->cursor == 0) {
cs = (CabinetSettings *)self->data;
if (cs->flagA != 0) {
cs->flagA = 0;
} else {
cs->flagA = 1;
}
}
if (self->cursor == 1) {
cs = (CabinetSettings *)self->data;
if (cs->flagB != 0) {
cs->flagB = 0;
} else {
cs->flagB = 1;
}
}
if (self->cursor == 2) {
Backup_PublishShadowCopy_Inline();
self->next = 0;
}
}
}
if (phase == 2) {
TestPage_DrawItems(self, g_cabinetSettingItems, self->cursor + 2);
if (self->text != 0) {
DrawText(self->text, 0x16C, 0x30, 2, 1.0f, lbl_806D2DA4);
if (((CabinetSettings *)self->data)->flagA != 0) {
DrawText(self->text, 0x1DC, 0x60, 4, 1.0f, lbl_806D2DAC);
} else {
DrawText(self->text, 0x1DC, 0x60, 2, 1.0f, lbl_806D2D94);
}
if (((CabinetSettings *)self->data)->flagB != 0) {
DrawText(self->text, 0x1DC, 0x78, 4, 1.0f, lbl_806D2DAC);
} else {
DrawText(self->text, 0x1DC, 0x78, 2, 1.0f, lbl_806D2D94);
}
}
}
return 1;
}


/* ==== game/CardCreate_Page.cpp (0x8006ad0c) ==== */
extern "C"{
void *GetInputManager(void);
InputPlayer *InputMgr_GetPlayer(void *, int);
void DrawText(void *ctx, int x, int y, int color, float scale, const char *fmt, ...);
}
struct CardCreateState {
int phase;
int cursor;
int timer;
int character;
int cc[3];
unsigned char flag[3];
unsigned char pad_1F;
int rank;
int coins;
unsigned char extra;
};
extern "C"{

extern const float lbl_806D2D44;
extern const char lbl_806D2C8C[], lbl_806D2C90[], lbl_806D2C94[];
/* Option labels of the card-create debug page (.sdata). */
const char *g_cardCreateUsedNames[2] = { lbl_806D2C8C, lbl_806D2C90 };
const char *g_cardCreateGoldNames[2] = { lbl_8030E5BC, lbl_8030E5C8 };
const char *g_cardCreateLocTestNames[2] = { lbl_806D2C94, lbl_8030E5D4 };
const char *g_cardCreateItemModeNames[2] = { lbl_8030E5FC, CardCreate_Page_rodata_8030E60C };
extern const char lbl_806D2D68[5];
extern const char lbl_806D2DB0[2];
extern PlayerData g_playerData;
void *Alloc(unsigned long size);
void MemoryManager_TimedFree(void *p);
int WrapInRange(int v, int lo, int hi);
void PlayerData_Construct(void *, int, int, int, int, unsigned char, unsigned char, unsigned char,
int, int, unsigned char);
void card_save_trigger(int);
unsigned char CardSave_Tick(void);
void card_rw_kick_state_machine(void);
unsigned char card_rw_state_machine(void);
int CardRW_TestTopMenu_Page(struct TestPage *, int, int);
}


extern "C"int CardCreate_Page(TestPage *self, int phase, int arg)
{

const char *pool = lbl_8030E598;
CardCreateState *st;
InputPlayer *pl;
unsigned char up;
unsigned char ok;
void *text;
int coins;
int y;
if (phase == 0) {
st = (CardCreateState *)Alloc(sizeof(CardCreateState));
if (st != 0) {
st->character = 0;
st->cc[0] = 0;
st->cc[1] = 0;
st->cc[2] = 0;
st->flag[0] = 0;
st->flag[1] = 0;
st->flag[2] = 0;
st->rank = 0;
st->coins = 0;
st->cursor = 0;
st->extra = 0;
st->phase = 0;
st->timer = 0;
}
self->createState = st;
}
if (phase == 1) {
up = 0;
ok = 0;
pl = InputMgr_GetPlayer(GetInputManager(), 0);
if (pl->IsPressed(0x800)) {
up = 1;
}
if (pl->IsPressed(0x1000)) {
ok = 1;
}
st = self->createState;
if (st->phase == 0) {
if (up == 1) {
st->cursor = WrapInRange(st->cursor + 1, 0, 10);
} else if (ok == 1) {
switch (st->cursor) {
case 0:
st->character = WrapInRange(st->character + 1, 0, 12);
break;
case 1:
st->cc[0] = WrapInRange(st->cc[0] + 1, 0, 2);
break;
case 2:
st->cc[1] = WrapInRange(st->cc[1] + 1, 0, 2);
break;
case 3:
st->cc[2] = WrapInRange(st->cc[2] + 1, 0, 2);
break;
case 4:
st->flag[0] = st->flag[0] != 1;
break;
case 5:
st->flag[1] = st->flag[1] != 1;
break;
case 6:
st->flag[2] = st->flag[2] != 1;
break;
case 7:
st->rank = WrapInRange(st->rank + 1, 0, 16);
break;
case 8:
st->coins = WrapInRange(st->coins + 1, 0, 40);
break;
case 9:
st->extra = st->extra != 1;
break;
case 10:
if (st->coins <= 0) {
coins = 0;
} else {
coins = st->coins * 100 - 1;
}
PlayerData_Construct(&g_playerData, st->character, st->cc[0], st->cc[1], st->cc[2],
st->flag[0], st->flag[1], st->flag[2], s_cardCreateWins[st->rank],
coins, st->extra);
card_save_trigger(0);
st->phase = 1;
break;
}
}
} else if (st->phase == 1) {
if (CardSave_Tick() == 1) {
st->phase = 2;
card_rw_kick_state_machine();
}
} else if (st->phase == 2) {
if (card_rw_state_machine() == 1) {
st->phase = 3;
}
}
st->timer++;
if (st->phase == 3) {
MemoryManager_TimedFree(self->createState);
self->next = 5;
CardRW_TestTopMenu_Page((struct TestPage *)self, 0, 10);
}
}
if (phase == 2) {
text = self->text;
if (text != 0) {
st = self->createState;
DrawText(text, 0xE, 0x18, 7, lbl_806D2D44, pool + 0x1F50);
DrawText(text, 0x1C, 0x48, 7, lbl_806D2D44, pool + 0x1F5C, s_cardCreateCharacterNames[st->character]);
DrawText(text, 0x1C, 0x60, 7, lbl_806D2D44, pool + 0x1F70, s_cardCreateCc0Names[st->cc[0]]);
DrawText(text, 0x1C, 0x78, 7, lbl_806D2D44, pool + 0x1F84, s_cardCreateCc1Names[st->cc[1]]);
DrawText(text, 0x1C, 0x90, 7, lbl_806D2D44, pool + 0x1F98, s_cardCreateCc2Names[st->cc[2]]);
DrawText(text, 0x1C, 0xA8, 7, lbl_806D2D44, pool + 0x1FAC, g_cardCreateUsedNames[st->flag[0] != 0]);
DrawText(text, 0x1C, 0xC0, 7, lbl_806D2D44, pool + 0x1FC0, g_cardCreateGoldNames[st->flag[1] != 0]);
DrawText(text, 0x1C, 0xD8, 7, lbl_806D2D44, pool + 0x1FD4, g_cardCreateLocTestNames[st->flag[2] != 0]);
DrawText(text, 0x1C, 0xF0, 7, lbl_806D2D44, pool + 0x1FE8, s_cardCreateWins[st->rank]);
if (st->coins <= 0) {
coins = 0;
} else {
coins = st->coins * 100 - 1;
}
DrawText(text, 0x1C, 0x108, 7, lbl_806D2D44, pool + 0x1FFC, coins);
DrawText(text, 0x1C, 0x120, 7, lbl_806D2D44, pool + 0x2010, g_cardCreateItemModeNames[st->extra != 0]);
DrawText(text, 0x1C, 0x138, 7, lbl_806D2D44, lbl_806D2D68);
if (st->cursor == 10) {
y = 0x138;
} else {
y = (st->cursor + 3) * 24;
}
st->timer &= 0x1F;
if (st->timer < 0x18) {
DrawText(text, 0xE, y, 7, lbl_806D2D44, lbl_806D2DB0);
}
}
}
return 1;
}



/* ==== game/CardRW_Renew_Page.c (0x8006b32c) ==== */



extern "C"{
void *GetInputManager(void);
InputPlayer *InputMgr_GetPlayer(void *, int);
void DrawText(void *ctx, int x, int y, int color, float scale, const char *fmt, ...);
}
struct RenewCount {
unsigned char remaining;
unsigned char used;
};
extern "C"{
extern PlayerData g_playerData;


int CardRW_TestTopMenu_Page(struct TestPage *, int, int);
int Sci2Card_GetPrintErrorCode();
unsigned char Sci2Card_IsCardInReader();
void *Sci2Card_Singleton_Get();
void Sci2Card_GetResponseStatus(void *, unsigned char *, unsigned char *, unsigned char *);
unsigned char Sci2Card_IsRetryExhausted(void *);
unsigned char Sci2Card_IsStatus2Two(void *);
unsigned char Sci2Card_IsStatus2Three(void *);
unsigned char Sci2Card_IsStatus2Five(void *);
unsigned char Sci2Card_IsStatus2A(void *);
unsigned char Sci2Card_IsStatus3Five(void *);
}
static inline int Renew_CheckError()
{
int error = 1;
void *card = Sci2Card_Singleton_Get();
if (Sci2Card_IsRetryExhausted(card) == 1) error = 101;
else if (Sci2Card_IsStatus2Two(card) == 1) error = 102;
else if (Sci2Card_IsStatus2Three(card) == 1) error = 104;
else if (Sci2Card_IsStatus2Five(card) == 1) error = 105;
else if (Sci2Card_IsStatus2A(card) == 1) error = 106;
else if (Sci2Card_IsStatus3Five(card) == 1) error = 2;
return error;
}
static inline void Renew_DrawItems(TestPage *self, MenuItem *it, int sel)
{
int i;
for (i = 0; it[i].text != 0; i++) {
if (i != sel || self->blink <= 30) {
if (self->text != 0)
DrawText(self->text, it[i].x * 14, it[i].y * 24, 7, 1.0f, it[i].text);
}
}
}
static inline unsigned char Renew_HasFatalError(TestPage *self)
{
int error = self->error;
if (error == 1) return 0;
if (self->text == 0) return 0;
if (error == 101) return 1;
if (error == 102) return 1;
if (error == 104) return 1;
if (error == 100) return 1;
if (error == 105) return 1;
if (error == 106) return 1;
if (error == 2) return 1;
if (error == 6) return 1;
if (error == 7) return 1;
if (error == 255) return 1;
return 0;
}
extern "C"int CardRW_Renew_Page(TestPage *self, int phase, int arg)
{
const char *strings = lbl_8030E598;
if (phase == 0) {
self->sub = 1;
self->step = 0;
self->tick = 0;
self->error = 1;
self->failed = 0;
}
if (phase == 1) {
InputPlayer *input = InputMgr_GetPlayer(GetInputManager(), 0);
if (self->step == 0) {
if (self->error == 1 && input->IsPressed(0x800)) {
self->blink = 31;
if (++self->sub > 1) self->sub = 0;
}
if (input->IsPressed(0x1000)) {
if (self->sub == 0) {
self->sub = 100;
self->step = 1;
self->blink = 0;
self->tick = g_renewSteps[self->step].tick;
self->error = 1;
self->failed = 0;
self->error = Renew_CheckError();
if (self->error != 1) {
self->failed = 1;
self->blink = 31;
self->step = 0;
}
} else {
self->next = 5;
CardRW_TestTopMenu_Page((struct TestPage *)self, 0, 9);
}
}
} else {
if (self->tick != 0) {
if (self->tick() == 1) {
if (!self->failed && g_renewSteps[self->step].checkError) {
self->error = Sci2Card_GetPrintErrorCode();
if (CardRW_ErrorDisplay(self, 0, 1, 1)) {
self->step = 12;
self->failed = 1;
}
}
if (self->step == 2 && !Sci2Card_IsCardInReader()) {
self->step = 0;
self->failed = 0;
}
if (self->step == 4) {
RenewCount *count = (RenewCount *)&g_playerData.playsLeft;
count->remaining = 50;
count->used = 0;
}
++self->step;
self->tick = g_renewSteps[self->step].tick;
}
if (self->failed && Renew_HasFatalError(self)) self->blink = 31;
} else {
unsigned char leave = 1;
if (CardRW_ErrorDisplay(self, 0, 1, 0) && !input->IsPressed(0x1000)) leave = 0;
if (!Renew_HasFatalError(self) || leave) {
self->next = 5;
CardRW_TestTopMenu_Page((struct TestPage *)self, 0, 9);
}
}
}
}
if (phase == 2) {
Renew_DrawItems(self, g_renewItems, self->sub + 3);
if (self->text != 0) {
unsigned char c, b, a;
Sci2Card_GetResponseStatus(Sci2Card_Singleton_Get(), &a, &b, &c);
DrawText(self->text, 168, 72, 7, 1.0f, strings + 0x1c78, a, b, c);
}
if (!CardRW_ErrorDisplay(self, 1, 1, 1) && self->text != 0) {
switch (self->step) {
case 1: case 2:
DrawText(self->text, 84, 264, 7, 1.0f, strings + 0x2024);
if (self->blink <= 30)
DrawText(self->text, 84, 312, 7, 1.0f, strings + 0x2038);
break;
case 3: case 4:
DrawText(self->text, 84, 264, 7, 1.0f, strings + 0x204c);
if (self->blink <= 30)
DrawText(self->text, 84, 312, 7, 1.0f, strings + 0x2064);
break;
case 5: case 6:
DrawText(self->text, 84, 264, 7, 1.0f, strings + 0x207c);
if (self->blink <= 30)
DrawText(self->text, 84, 312, 7, 1.0f, strings + 0x1c58);
break;
case 7: case 8: case 9: case 10: case 11: case 12:
DrawText(self->text, 84, 264, 7, 1.0f, strings + 0x2090);
if (self->blink <= 30)
DrawText(self->text, 84, 288, 7, 1.0f, strings + 0x2064);
break;
case 13: case 14:
if (self->error == 1)
DrawText(self->text, 84, 264, 7, 1.0f, strings + 0x20a4);
if (self->blink <= 30)
DrawText(self->text, 84, 288, 7, 1.0f, strings + 0x1c58);
break;
}
}
}
return 1;
}


/* ==== game/CardRW_HardwareInit_Page.c (0x8006bb04) ==== */



extern "C"{
void *GetInputManager(void);
InputPlayer *InputMgr_GetPlayer(void *, int);
void DrawText(void *ctx, int x, int y, int color, float scale, const char *fmt, ...);
}
extern "C"{

extern char lbl_806D2DB4[5];
int CardRW_TestTopMenu_Page(struct TestPage *, int, int);
void *Sci2Card_Singleton_Get();
void Sci2Card_SendCmdRetry(void *, int);
unsigned char Sci2Card_IsIdleOrExhausted(void *);
unsigned char Sci2Card_IsStatusOkNonTerm(void *);
unsigned char Sci2Card_IsRetryExhausted(void *);
unsigned char Sci2Card_IsStatus2Two(void *);
unsigned char Sci2Card_IsStatus2Three(void *);
unsigned char Sci2Card_IsStatus2Five(void *);
unsigned char Sci2Card_IsStatus2A(void *);
unsigned char Sci2Card_IsStatus3Five(void *);
unsigned char CardPrintJob_KickFontTransfer_p14();
unsigned char CardPrintJob_TickFontTransfer();
void Sci2Card_GetResponseStatus(void *, unsigned char *, unsigned char *, unsigned char *);
}
static inline void HardwareInit_DrawItems(TestPage *self, MenuItem *it, int sel)
{
int i;
for (i = 0; it[i].text != 0; i++) {
if (i != sel || self->blink <= 30) {
if (self->text != 0)
DrawText(self->text, it[i].x * 14, it[i].y * 24, 7, 1.0f, it[i].text);
}
}
}
extern "C"int CardRW_HardwareInit_Page(TestPage *self, int phase, int arg)
{
const char *strings = lbl_8030E598;
if (phase == 0) {
self->sub = 1;
self->step = 0;
self->initError = 0;
self->tick = 0;
}
if (phase == 1) {
if (self->step == 0) {
InputPlayer *input = InputMgr_GetPlayer(GetInputManager(), 0);
if (input->IsPressed(0x800)) {
self->blink = 31;
if (++self->sub > 1) self->sub = 0;
}
if (input->IsPressed(0x1000)) {
if (self->sub == 0) {
self->sub = 100;
self->step = 1;
self->blink = 0;
} else {
self->next = 5;
CardRW_TestTopMenu_Page((struct TestPage *)self, 0, 8);
}
}
} else if (self->initError != 0) {
InputPlayer *input = InputMgr_GetPlayer(GetInputManager(), 0);
if (input->IsPressed(0x1000)) {
self->next = 5;
CardRW_TestTopMenu_Page((struct TestPage *)self, 0, 8);
}
} else if (self->step == 1) {
Sci2Card_SendCmdRetry(Sci2Card_Singleton_Get(), 1);
++self->step;
} else if (self->step == 2) {
void *card = Sci2Card_Singleton_Get();
if (Sci2Card_IsIdleOrExhausted(card) == 1) {
if (Sci2Card_IsStatusOkNonTerm(card)) ++self->step;
else {
if (Sci2Card_IsRetryExhausted(card) == 1) self->initError = 1;
else if (Sci2Card_IsStatus2Two(card) == 1) self->initError = 2;
else if (Sci2Card_IsStatus2Three(card) == 1) self->initError = 3;
else if (Sci2Card_IsStatus2Five(card) == 1) self->initError = 4;
else if (Sci2Card_IsStatus2A(card) == 1) self->initError = 5;
else if (Sci2Card_IsStatus3Five(card) == 1) self->initError = 6;
self->step = 5;
self->sub = 1;
}
}
} else if (self->step == 3) {
if (CardPrintJob_KickFontTransfer_p14() == 1) ++self->step;
} else if (self->step == 4) {
if (CardPrintJob_TickFontTransfer() == 1) ++self->step;
} else {
if (++self->step >= 63) {
self->next = 5;
CardRW_TestTopMenu_Page((struct TestPage *)self, 0, 8);
}
}
}
if (phase == 2) {
HardwareInit_DrawItems(self, g_cardRwInitItems, self->sub + 3);
if (self->text != 0) {
unsigned char c, b, a;
Sci2Card_GetResponseStatus(Sci2Card_Singleton_Get(), &a, &b, &c);
DrawText(self->text, 168, 72, 7, 1.0f, strings + 0x1c78, a, b, c);
}
if (!CardRW_ErrorDisplay(self, 1, 1, 0) && self->text != 0) {
if (self->step == 1 || self->step == 2 || self->step == 3 || self->step == 4) {
DrawText(self->text, 84, 192, 7, 1.0f, strings + 0x20bc);
if (self->blink <= 30)
DrawText(self->text, 84, 240, 7, 1.0f, strings + 0x2064);
} else if (self->step >= 5) {
if (self->initError == 0) {
DrawText(self->text, 84, 192, 7, 1.0f, strings + 0x20d0);
} else {
DrawText(self->text, 84, 168, 7, 1.0f, lbl_806D2DB4, self->initError);
if (self->initError == 1)
DrawText(self->text, 84, 192, 7, 1.0f, strings + 0x1b6c);
if (self->initError == 2)
DrawText(self->text, 84, 192, 7, 1.0f, strings + 0x1b9c);
if (self->initError == 3)
DrawText(self->text, 84, 192, 7, 1.0f, strings + 0x1bb8);
if (self->initError == 4)
DrawText(self->text, 84, 192, 7, 1.0f, strings + 0x1bd0);
if (self->initError == 5)
DrawText(self->text, 84, 192, 7, 1.0f, strings + 0x1be8);
if (self->initError == 6)
DrawText(self->text, 84, 192, 7, 1.0f, strings + 0x1c00);
if (self->blink <= 30)
DrawText(self->text, 84, 240, 7, 1.0f, strings + 0x1b80);
}
}
}
}
return 1;
}


/* ==== game/CardRW_Reprint_Page.c (0x8006c0f4) ==== */



extern "C"{
void *GetInputManager(void);
InputPlayer *InputMgr_GetPlayer(void *, int);
void DrawText(void *ctx, int x, int y, int color, float scale, const char *fmt, ...);
}
extern "C"{


int CardRW_TestTopMenu_Page(struct TestPage *, int, int);
int Sci2Card_GetPrintErrorCode();
unsigned char Sci2Card_IsCardInReader();
void *Sci2Card_Singleton_Get();
void Sci2Card_GetResponseStatus(void *, unsigned char *, unsigned char *, unsigned char *);
unsigned char Sci2Card_IsRetryExhausted(void *);
unsigned char Sci2Card_IsStatus2Two(void *);
unsigned char Sci2Card_IsStatus2Three(void *);
unsigned char Sci2Card_IsStatus2Five(void *);
unsigned char Sci2Card_IsStatus2A(void *);
unsigned char Sci2Card_IsStatus3Five(void *);
}
static inline int Reprint_CheckError()
{
int error = 1;
void *card = Sci2Card_Singleton_Get();
if (Sci2Card_IsRetryExhausted(card) == 1) error = 101;
else if (Sci2Card_IsStatus2Two(card) == 1) error = 102;
else if (Sci2Card_IsStatus2Three(card) == 1) error = 104;
else if (Sci2Card_IsStatus2Five(card) == 1) error = 105;
else if (Sci2Card_IsStatus2A(card) == 1) error = 106;
else if (Sci2Card_IsStatus3Five(card) == 1) error = 2;
return error;
}
static inline void Reprint_DrawItems(TestPage *self, MenuItem *it, int sel)
{
int i;
for (i = 0; it[i].text != 0; i++) {
if (i != sel || self->blink <= 30) {
if (self->text != 0)
DrawText(self->text, it[i].x * 14, it[i].y * 24, 7, 1.0f, it[i].text);
}
}
}
static inline unsigned char Reprint_HasFatalError(TestPage *self)
{
int error = self->error;
if (error == 1) return 0;
if (self->text == 0) return 0;
if (error == 101) return 1;
if (error == 102) return 1;
if (error == 104) return 1;
if (error == 100) return 1;
if (error == 105) return 1;
if (error == 106) return 1;
if (error == 2) return 1;
if (error == 6) return 1;
if (error == 7) return 1;
if (error == 255) return 1;
return 0;
}
extern "C"int CardRW_Reprint_Page(TestPage *self, int phase, int arg)
{
const char *strings = lbl_8030E598;
if (phase == 0) {
self->sub = 1;
self->step = 0;
self->tick = 0;
self->error = 1;
self->failed = 0;
}
if (phase == 1) {
InputPlayer *input = InputMgr_GetPlayer(GetInputManager(), 0);
if (self->step == 0) {
if (self->error == 1 && input->IsPressed(0x800)) {
self->blink = 31;
if (++self->sub > 1) self->sub = 0;
}
if (input->IsPressed(0x1000)) {
if (self->sub == 0) {
self->sub = 100;
self->step = 1;
self->blink = 0;
self->tick = g_reprintSteps[self->step].tick;
self->error = 1;
self->failed = 0;
self->error = Reprint_CheckError();
if (self->error != 1) {
self->failed = 1;
self->blink = 31;
self->step = 0;
}
} else {
self->next = 5;
CardRW_TestTopMenu_Page((struct TestPage *)self, 0, 7);
}
}
} else {
if (self->tick != 0) {
if (self->tick() == 1) {
if (!self->failed && g_reprintSteps[self->step].checkError) {
self->error = Sci2Card_GetPrintErrorCode();
if (CardRW_ErrorDisplay(self, 0, 1, 1)) {
self->step = 6;
self->failed = 1;
}
}
if (self->step == 2 && !Sci2Card_IsCardInReader()) {
self->step = 0;
self->failed = 0;
}
++self->step;
self->tick = g_reprintSteps[self->step].tick;
}
if (self->failed && Reprint_HasFatalError(self)) self->blink = 31;
} else {
unsigned char leave = 1;
if (CardRW_ErrorDisplay(self, 0, 1, 0) && !input->IsPressed(0x1000)) leave = 0;
if (!Reprint_HasFatalError(self) || leave) {
self->next = 5;
CardRW_TestTopMenu_Page((struct TestPage *)self, 0, 7);
}
}
}
}
if (phase == 2) {
Reprint_DrawItems(self, g_reprintItems, self->sub + 3);
if (self->text != 0) {
unsigned char c, b, a;
Sci2Card_GetResponseStatus(Sci2Card_Singleton_Get(), &a, &b, &c);
DrawText(self->text, 168, 72, 7, 1.0f, strings + 0x1c78, a, b, c);
}
if (!CardRW_ErrorDisplay(self, 1, 1, 1) && self->text != 0) {
switch (self->step) {
case 1: case 2:
DrawText(self->text, 84, 192, 7, 1.0f, strings + 0x20ec);
if (self->blink <= 30)
DrawText(self->text, 84, 240, 7, 1.0f, strings + 0x2038);
break;
case 3: case 4: case 5: case 6:
DrawText(self->text, 84, 192, 7, 1.0f, strings + 0x2104);
if (self->blink <= 30)
DrawText(self->text, 84, 240, 7, 1.0f, strings + 0x2064);
break;
case 7: case 8:
DrawText(self->text, 84, 192, 7, 1.0f, strings + 0x2114);
if (self->blink <= 30)
DrawText(self->text, 84, 240, 7, 1.0f, strings + 0x1c58);
DrawText(self->text, 84, 288, 7, 1.0f, strings + 0x212c);
break;
}
}
}
return 1;
}


/* ==== game/CardRW_DataRepair_Page.c (0x8006c810) ==== */



extern "C"{
void *GetInputManager(void);
InputPlayer *InputMgr_GetPlayer(void *, int);
void DrawText(void *ctx, int x, int y, int color, float scale, const char *fmt, ...);
}
extern "C"{


int CardRW_TestTopMenu_Page(struct TestPage *, int, int);
int Sci2Card_GetPrintErrorCode();
unsigned char Sci2Card_IsCardInReader();
void *Sci2Card_Singleton_Get();
void Sci2Card_GetResponseStatus(void *, unsigned char *, unsigned char *, unsigned char *);
unsigned char Sci2Card_IsRetryExhausted(void *);
unsigned char Sci2Card_IsStatus2Two(void *);
unsigned char Sci2Card_IsStatus2Three(void *);
unsigned char Sci2Card_IsStatus2Five(void *);
unsigned char Sci2Card_IsStatus2A(void *);
unsigned char Sci2Card_IsStatus3Five(void *);
}
struct RepairBackup {
unsigned char pad000[0x64];
unsigned char captured;
unsigned char pad065[7];
int minute;
int hour;
int day;
int month;
int year;
unsigned char pad080[0x10];
PlayerData player;
};
extern "C"{


extern PlayerData g_playerData;
extern char lbl_806D2DBC[8];
}
static inline RepairBackup *Repair_GetBackup(TestPage *self)
{
return (RepairBackup *)self->data;
}
extern "C"int CardRW_DataRepair_Page(TestPage *self, int phase, int arg)
{
const char *strings = lbl_8030E598;
if (phase == 0) {
self->sub = 1;
self->step = 0;
self->tick = 0;
self->error = 1;
self->failed = 0;
}
if (phase == 1) {
InputPlayer *input = InputMgr_GetPlayer(GetInputManager(), 0);
if (self->step == 0) {
if (self->error == 1 && input->IsPressed(0x800)) {
self->blink = 31;
if (++self->sub > 1) self->sub = 0;
}
if (input->IsPressed(0x1000)) {
if (self->sub == 0) {
if (Repair_GetBackup(self)->captured == 1) {
self->sub = 100;
self->step = 1;
self->blink = 0;
self->tick = g_dataRepairSteps[self->step].tick;
self->error = 1;
self->failed = 0;
g_playerData = Repair_GetBackup(self)->player;
self->error = Reprint_CheckError();
if (self->error != 1) {
self->failed = 1;
self->step = 6;
self->blink = 31;
self->tick = g_dataRepairSteps[self->step].tick;
}
} else {
self->step = 100;
}
} else {
self->next = 5;
CardRW_TestTopMenu_Page((struct TestPage *)self, 0, 6);
}
}
} else if (self->step >= 100) {
if (++self->step >= 280) {
self->next = 5;
CardRW_TestTopMenu_Page((struct TestPage *)self, 0, 6);
}
} else {
if (self->tick != 0) {
if (self->tick() == 1) {
if (!self->failed && g_dataRepairSteps[self->step].checkError) {
self->error = Sci2Card_GetPrintErrorCode();
if (CardRW_ErrorDisplay(self, 0, 1, 0)) {
self->step = 6;
self->failed = 1;
}
}
if (self->step == 2 && !Sci2Card_IsCardInReader()) {
self->step = 0;
self->failed = 0;
}
++self->step;
self->tick = g_dataRepairSteps[self->step].tick;
}
if (self->failed && Reprint_HasFatalError(self)) self->blink = 31;
} else {
unsigned char leave = 1;
if (CardRW_ErrorDisplay(self, 0, 1, 0) && !input->IsPressed(0x1000)) leave = 0;
if (!Reprint_HasFatalError(self) || leave) {
self->next = 5;
CardRW_TestTopMenu_Page((struct TestPage *)self, 0, 6);
}
}
}
}
if (phase == 2) {
Reprint_DrawItems(self, g_dataRepairItems, self->sub + 4);
if (self->text != 0) {
unsigned char c, b, a;
Sci2Card_GetResponseStatus(Sci2Card_Singleton_Get(), &a, &b, &c);
DrawText(self->text, 168, 72, 7, 1.0f, strings + 0x1c78, a, b, c);
}
if (self->text != 0) {
RepairBackup *backup = Repair_GetBackup(self);
if (backup->captured == 1) {
DrawText(self->text, 252, 96, 7, 1.0f, strings + 0x2148, backup->year,
backup->month + 1, backup->day, backup->hour, backup->minute);
} else if (self->blink <= 30) {
DrawText(self->text, 252, 96, 7, 1.0f, lbl_806D2DBC);
}
if (!CardRW_ErrorDisplay(self, 1, 1, 0)) {
if (self->step >= 100) {
if (self->blink <= 30)
DrawText(self->text, 84, 192, 7, 1.0f, strings + 0x2164);
if (self->blink <= 30)
DrawText(self->text, 84, 240, 7, 1.0f, strings + 0x2184);
} else {
switch (self->step) {
case 1: case 2:
DrawText(self->text, 84, 192, 7, 1.0f, strings + 0x21a0);
if (self->blink <= 30)
DrawText(self->text, 84, 240, 7, 1.0f, strings + 0x2038);
break;
case 3: case 4: case 5: case 6:
DrawText(self->text, 84, 192, 7, 1.0f, strings + 0x21bc);
if (self->blink <= 30)
DrawText(self->text, 84, 240, 7, 1.0f, strings + 0x2064);
break;
case 7: case 8:
if (self->error == 1)
DrawText(self->text, 84, 192, 7, 1.0f, strings + 0x21d4);
if (self->blink <= 30)
DrawText(self->text, 84, 240, 7, 1.0f, strings + 0x1c58);
break;
}
}
}
}
}
return 1;
}


/* ==== game/CardDataTransfer_UI.cpp (0x8006d308) ==== */
extern "C"{
void *GetInputManager(void);
InputPlayer *InputMgr_GetPlayer(void *, int);
void DrawText(void *ctx, int x, int y, int color, float scale, const char *fmt, ...);
}
extern "C"{


extern PlayerData g_playerData;
void PlayerData_ResetForFlow(void);
void *Sci2Card_Singleton_Get(void);
unsigned char Sci2Card_IsRetryExhausted(void *card);
unsigned char Sci2Card_IsStatus2Two(void *card);
unsigned char Sci2Card_IsStatus2Three(void *card);
unsigned char Sci2Card_IsStatus2Five(void *card);
unsigned char Sci2Card_IsStatus2A(void *card);
unsigned char Sci2Card_IsStatus3Five(void *card);
int Sci2Card_GetPrintErrorCode(void);
unsigned char Sci2Card_IsCardInReader(void);
void Sci2Card_GetResponseStatus(void *card, unsigned char *a, unsigned char *b, unsigned char *c);
int CardRW_TestTopMenu_Page(struct TestPage *, int, int);
}
static inline unsigned char CardDataTransfer_IsError(TestPage *self)
{
int s = self->error ;
if (s == 1) {
return 0;
}
if (self->text == 0) {
return 0;
}
if (s == 0x65) {
return 1;
}
if (s == 0x66) {
return 1;
}
if (s == 0x68) {
return 1;
}
if (s == 0x64) {
return 1;
}
if (s == 0x69) {
return 1;
}
if (s == 0x6A) {
return 1;
}
if (s == 2) {
return 1;
}
if (s == 6) {
return 1;
}
if (s == 7) {
return 1;
}
if (s == 0xFF) {
return 1;
}
return 0;
}
static inline int CardDataTransfer_Begin(TestPage *self, int st)
{
void *card;
self->sub = 0x64;
self->step = st;
self->blink = 0;
self->tick = g_cardTransferSteps[self->step ].fn;
self->error = st;
self->failed = 0;
card = Sci2Card_Singleton_Get();
if (Sci2Card_IsRetryExhausted(card) == 1) {
st = 0x65;
} else if (Sci2Card_IsStatus2Two(card) == 1) {
st = 0x66;
} else if (Sci2Card_IsStatus2Three(card) == 1) {
st = 0x68;
} else if (Sci2Card_IsStatus2Five(card) == 1) {
st = 0x69;
} else if (Sci2Card_IsStatus2A(card) == 1) {
st = 0x6A;
} else if (Sci2Card_IsStatus3Five(card) == 1) {
st = 2;
}
return st;
}
static inline void CardDataTransfer_DrawItems(TestPage *self, int sel)
{
MenuItem *it = g_cardDataTransferItems;
int i;
for (i = 0; it[i].text != 0; i++) {
if (i != sel || self->blink <= 0x1E) {
if (self->text != 0) {
DrawText(self->text, it[i].x * 14, it[i].y * 24, 7, 1.0f, it[i].text);
}
}
}
}


extern "C"int CardDataTransfer_UI(TestPage *self, int phase, int arg)
{
const char *pool = lbl_8030E598;
InputPlayer *pl;
if (phase == 0) {
self->sub = 1;
self->step = 0;
self->tick = 0;
self->error = 1;
self->failed = 0;
PlayerData_ResetForFlow();
}
if (phase == 1) {
pl = InputMgr_GetPlayer(GetInputManager(), 0);
if (self->step == 0) {
if (self->error == 1 && pl->IsPressed(0x800)) {
self->blink = 0x1F;
if (++self->sub > 1) {
self->sub = 0;
}
}
if (pl->IsPressed(0x1000)) {
if (self->sub == 0) {
int st;
st = CardDataTransfer_Begin(self, 1);
self->error = st;
if (self->error != 1) {
self->failed = 1;
self->blink = 0x1F;
self->step = 0;
}
} else {
self->next = 5;
CardRW_TestTopMenu_Page((struct TestPage *)self, 0, 5);
}
}
} else if (self->tick != 0) {
if (self->tick () == 1) {
if (self->failed == 0 && g_cardTransferSteps[self->step ].checkError) {
self->error = Sci2Card_GetPrintErrorCode();
if (CardRW_ErrorDisplay(self, 0, 1, 1)) {
self->step = 0x10;
self->failed = 1;
}
}
if (self->step == 2 && !Sci2Card_IsCardInReader()) {
self->step = 0;
self->failed = 0;
}
if (self->step == 4) {
if (g_playerData.update != 0) {
self->step = 0x10;
self->error = 5;
self->failed = 1;
} else {
g_playerData.update = 1;
}
}
if (self->step == 8) {
g_playerData.update = 0;
}
self->step ++;
self->tick = g_cardTransferSteps[self->step ].fn;
}
if (self->failed && CardDataTransfer_IsError(self)) {
self->blink = 0x1F;
}
} else {
unsigned char done = 1;
if (CardRW_ErrorDisplay(self, 0, 1, 0) && !pl->IsPressed(0x1000)) {
done = 0;
}
if (!CardDataTransfer_IsError(self) || done) {
self->next = 5;
CardRW_TestTopMenu_Page((struct TestPage *)self, 0, 5);
}
}
}
if (phase == 2) {
CardDataTransfer_DrawItems(self, self->sub + 3);
if (self->text != 0) {
unsigned char c;
unsigned char b;
unsigned char a;
Sci2Card_GetResponseStatus(Sci2Card_Singleton_Get(), &a, &b, &c);
DrawText(self->text, 0xA8, 0x48, 7, 1.0f, pool + 0x1C78, a, b, c);
}
if (!CardRW_ErrorDisplay(self, 1, 1, 1) && self->text != 0) {
DrawText(self->text, 0x2A, 0x60, 4, 1.0f, pool + 0x21F0);
DrawText(self->text, 0x2A, 0x78, 4, 1.0f, pool + 0x2214);
DrawText(self->text, 0x2A, 0x90, 4, 1.0f, pool + 0x2238);
switch (self->step ) {
case 1:
case 2:
DrawText(self->text, 0x54, 0x108, 7, 1.0f, pool + 0x225C);
if (self->blink <= 0x1E) {
DrawText(self->text, 0x54, 0x138, 7, 1.0f, pool + 0x2038);
}
break;
case 3:
case 4:
case 5:
case 6:
case 7:
case 8:
DrawText(self->text, 0x54, 0x108, 7, 1.0f, pool + 0x204C);
if (self->blink <= 0x1E) {
DrawText(self->text, 0x54, 0x138, 7, 1.0f, pool + 0x2064);
}
break;
case 9:
case 10:
DrawText(self->text, 0x54, 0x108, 7, 1.0f, pool + 0x207C);
if (self->blink <= 0x1E) {
DrawText(self->text, 0x54, 0x138, 7, 1.0f, pool + 0x1C58);
}
break;
case 11:
case 12:
case 13:
case 14:
case 15:
case 16:
DrawText(self->text, 0x54, 0x108, 7, 1.0f, pool + 0x2090);
if (self->blink <= 0x1E) {
DrawText(self->text, 0x54, 0x120, 7, 1.0f, pool + 0x2064);
}
break;
case 17:
case 18:
if (self->error == 1) {
DrawText(self->text, 0x54, 0x108, 7, 1.0f, pool + 0x2278);
}
if (self->blink <= 0x1E) {
DrawText(self->text, 0x54, 0x120, 7, 1.0f, pool + 0x1C58);
}
break;
}
}
}
return 1;
}


/* ==== game/CardDataCheck_UI.cpp (0x8006db90) ==== */
extern "C"{
void *GetInputManager(void);
InputPlayer *InputMgr_GetPlayer(void *, int);
void DrawText(void *ctx, int x, int y, int color, float scale, const char *fmt, ...);
}
struct CardCheckSettings { unsigned int words[10]; };
struct CardCheckRecords { unsigned int words[119]; };
struct CardCheckData {
unsigned char enabled;
unsigned char reserved[3];
CardCheckSettings settings;
CardCheckRecords records;
int count;
unsigned char flag;
};
static inline CardCheckData *CardCheck_PageData(TestPage *self)
{
return (CardCheckData *)((char *)self + 0x60);
}
static inline CardCheckData *CardCheck_BackupData(TestPage *self)
{
return (CardCheckData *)((char *)self->data + 0x64);
}
extern "C"{


extern PlayerData g_playerData;
void PlayerData_Reset(void *, int);
void Backup_PublishShadowCopy_Inline(void);
void *Sci2Card_Singleton_Get(void);
unsigned char Sci2Card_IsRetryExhausted(void *card);
unsigned char Sci2Card_IsStatus2Two(void *card);
unsigned char Sci2Card_IsStatus2Three(void *card);
unsigned char Sci2Card_IsStatus2Five(void *card);
unsigned char Sci2Card_IsStatus2A(void *card);
unsigned char Sci2Card_IsStatus3Five(void *card);
int Sci2Card_GetPrintErrorCode(void);
unsigned char Sci2Card_IsCardInReader(void);
void Sci2Card_GetResponseStatus(void *card, unsigned char *a, unsigned char *b, unsigned char *c);
int CardRW_TestTopMenu_Page(struct TestPage *, int, int);
}
static inline unsigned char CardDataCheck_IsError(TestPage *self)
{
int s = self->error ;
if (s == 1) {
return 0;
}
if (self->text == 0) {
return 0;
}
if (s == 0x65) {
return 1;
}
if (s == 0x66) {
return 1;
}
if (s == 0x68) {
return 1;
}
if (s == 0x64) {
return 1;
}
if (s == 0x69) {
return 1;
}
if (s == 0x6A) {
return 1;
}
if (s == 2) {
return 1;
}
if (s == 6) {
return 1;
}
if (s == 7) {
return 1;
}
if (s == 0xFF) {
return 1;
}
return 0;
}
static inline void CardDataCheck_DrawItems(TestPage *self)
{
int i;
int sel = self->sub + 3;
MenuItem *it;
for (it = g_cardDataCheckItems, i = 0; it->text != 0; ++it, ++i) {
if (i != sel || self->blink <= 0x1E) {
if (self->text != 0) {
DrawText(self->text, it->x * 14, it->y * 24, 7, 1.0f, it->text);
}
}
}
}


extern "C"int CardDataCheck_UI(TestPage *self, int phase, int arg)
{
const char *pool = lbl_8030E598;
InputPlayer *pl;
if (phase == 0) {
self->sub = 1;
self->step = 0;
self->tick = 0;
self->error = 1;
CardCheckData *backup = CardCheck_BackupData(self);
CardCheckData *page = CardCheck_PageData(self);
page->enabled = backup->enabled;
page->settings = backup->settings;
page->records = backup->records;
page->count = backup->count;
page->flag = backup->flag;
}
if (phase == 1) {
pl = InputMgr_GetPlayer(GetInputManager(), 0);
if (self->step == 0) {
if (self->error == 1 && pl->IsPressed(0x800)) {
self->blink = 0x1F;
if (++self->sub > 1) {
self->sub = 0;
}
}
if (pl->IsPressed(0x1000)) {
if (self->sub == 0) {
int st;
void *card;
self->sub = 0x64;
self->step = 1;
self->blink = 0;
self->tick = g_cardCheckSteps[self->step ].fn;
self->error = 1;
PlayerData_Reset(&g_playerData, 1);
st = 1;
card = Sci2Card_Singleton_Get();
if (Sci2Card_IsRetryExhausted(card) == 1) {
st = 0x65;
} else if (Sci2Card_IsStatus2Two(card) == 1) {
st = 0x66;
} else if (Sci2Card_IsStatus2Three(card) == 1) {
st = 0x68;
} else if (Sci2Card_IsStatus2Five(card) == 1) {
st = 0x69;
} else if (Sci2Card_IsStatus2A(card) == 1) {
st = 0x6A;
} else if (Sci2Card_IsStatus3Five(card) == 1) {
st = 2;
}
self->error = st;
if (self->error != 1) {
self->failed = 1;
self->blink = 0x1F;
self->step = 0;
}
} else {
self->next = 5;
CardRW_TestTopMenu_Page((struct TestPage *)self, 0, 4);
}
}
} else if (self->tick != 0) {
if (self->tick () == 1) {
if (g_cardCheckSteps[self->step ].checkError) {
self->error = Sci2Card_GetPrintErrorCode();
}
if (self->step == 2 && !Sci2Card_IsCardInReader()) {
self->step = 0;
}
self->step ++;
self->tick = g_cardCheckSteps[self->step ].fn;
}
} else {
unsigned char done = 1;
if (CardRW_ErrorDisplay(self, 0, 1, 0) && !pl->IsPressed(0x1000)) {
done = 0;
}
if (!CardDataCheck_IsError(self) || done) {
CardCheckData *backup = CardCheck_BackupData(self);
CardCheckData *page = CardCheck_PageData(self);
backup->enabled = page->enabled;
backup->settings = page->settings;
backup->records = page->records;
backup->count = page->count;
backup->flag = page->flag;
Backup_PublishShadowCopy_Inline();
self->next = 5;
CardRW_TestTopMenu_Page((struct TestPage *)self, 0, 4);
}
}
}
if (phase == 2) {
CardDataCheck_DrawItems(self);
if (self->text != 0) {
unsigned char c;
unsigned char b;
unsigned char a;
Sci2Card_GetResponseStatus(Sci2Card_Singleton_Get(), &a, &b, &c);
DrawText(self->text, 0xA8, 0x48, 7, 1.0f, pool + 0x1C78, a, b, c);
}
if (!CardRW_ErrorDisplay(self, 1, 1, 1) && self->text != 0) {
switch (self->step ) {
case 1:
case 2:
DrawText(self->text, 0x54, 0xC0, 7, 1.0f, pool + 0x2290);
if (self->blink <= 0x1E) {
DrawText(self->text, 0x54, 0xF0, 7, 1.0f, pool + 0x2038);
}
break;
case 3:
case 4:
DrawText(self->text, 0x54, 0xC0, 7, 1.0f, pool + 0x22AC);
if (self->blink <= 0x1E) {
DrawText(self->text, 0x54, 0xF0, 7, 1.0f, pool + 0x2064);
}
break;
case 5:
case 6:
if (g_playerData.legacyCard) {
DrawText(self->text, 0x54, 0xC0, 7, 1.0f, pool + 0x22BC);
} else if (g_playerData.update) {
DrawText(self->text, 0x54, 0xC0, 7, 1.0f, pool + 0x22D8);
} else {
DrawText(self->text, 0x54, 0xC0, 7, 1.0f, pool + 0x22F8);
}
if (self->blink <= 0x1E) {
DrawText(self->text, 0x54, 0xF0, 7, 1.0f, pool + 0x1C58);
}
break;
}
}
}
return 1;
}


/* ==== game/CardRW_PrintTest_Page.c (0x8006e308) ==== */



extern "C"{
void *GetInputManager(void);
InputPlayer *InputMgr_GetPlayer(void *, int);
void DrawText(void *ctx, int x, int y, int color, float scale, const char *fmt, ...);
}
extern "C"{


int CardRW_TestTopMenu_Page(struct TestPage *, int, int);
int Sci2Card_GetPrintErrorCode();
void *Sci2Card_Singleton_Get();
void Sci2Card_GetResponseStatus(void *, unsigned char *, unsigned char *, unsigned char *);
unsigned char Sci2Card_IsRetryExhausted(void *);
unsigned char Sci2Card_IsStatus2Two(void *);
unsigned char Sci2Card_IsStatus2Three(void *);
unsigned char Sci2Card_IsStatus2Five(void *);
unsigned char Sci2Card_IsStatus2A(void *);
unsigned char Sci2Card_IsStatus3Five(void *);
}
static inline int Print_CheckError()
{
int error = 1;
void *card = Sci2Card_Singleton_Get();
if (Sci2Card_IsRetryExhausted(card) == 1) error = 101;
else if (Sci2Card_IsStatus2Two(card) == 1) error = 102;
else if (Sci2Card_IsStatus2Three(card) == 1) error = 104;
else if (Sci2Card_IsStatus2Five(card) == 1) error = 105;
else if (Sci2Card_IsStatus2A(card) == 1) error = 106;
else if (Sci2Card_IsStatus3Five(card) == 1) error = 2;
return error;
}
static inline void Print_DrawItems(TestPage *self, MenuItem *it, int sel)
{
int i;
for (i = 0; it[i].text != 0; i++) {
if (i != sel || self->blink <= 30) {
if (self->text != 0)
DrawText(self->text, it[i].x * 14, it[i].y * 24, 7, 1.0f, it[i].text);
}
}
}
extern "C"int CardRW_PrintTest_Page(TestPage *self, int phase, int arg)
{
const char *strings = lbl_8030E598;
if (phase == 0) {
self->sub = 1;
self->step = 0;
self->tick = 0;
self->error = 1;
}
if (phase == 1) {
if (self->step == 0) {
InputPlayer *input = InputMgr_GetPlayer(GetInputManager(), 0);
if (self->error == 1 && input->IsPressed(0x800)) {
self->blink = 31;
if (++self->sub > 1) self->sub = 0;
}
if (input->IsPressed(0x1000)) {
if (self->sub == 0) {
self->sub = 100;
self->step = 1;
self->blink = 0;
self->tick = g_printTestSteps[self->step].tick;
self->error = 1;
self->error = Print_CheckError();
if (self->error != 1) {
self->failed = 1;
self->blink = 31;
self->step = 0;
}
} else {
self->next = 5;
CardRW_TestTopMenu_Page((struct TestPage *)self, 0, 3);
}
}
} else {
if (self->tick() == 1) {
if (g_printTestSteps[self->step].checkError)
self->error = Sci2Card_GetPrintErrorCode();
if (self->error != 1) self->step = 0;
else {
++self->step;
self->tick = g_printTestSteps[self->step].tick;
if (self->tick == 0) {
self->next = 5;
CardRW_TestTopMenu_Page((struct TestPage *)self, 0, 3);
}
}
}
}
}
if (phase == 2) {
Print_DrawItems(self, g_printTestItems, self->sub + 3);
if (self->text != 0) {
unsigned char c, b, a;
Sci2Card_GetResponseStatus(Sci2Card_Singleton_Get(), &a, &b, &c);
DrawText(self->text, 168, 72, 7, 1.0f, strings + 0x1c78, a, b, c);
}
if (!CardRW_ErrorDisplay(self, 1, 1, 0) && self->text != 0) {
switch (self->step) {
case 1: case 2:
DrawText(self->text, 84, 192, 7, 1.0f, strings + 0x2314);
if (self->blink <= 30)
DrawText(self->text, 84, 240, 7, 1.0f, strings + 0x2334);
break;
case 3: case 4:
DrawText(self->text, 84, 192, 7, 1.0f, strings + 0x2104);
if (self->blink <= 30)
DrawText(self->text, 84, 240, 7, 1.0f, strings + 0x2064);
break;
case 5: case 6:
DrawText(self->text, 84, 192, 7, 1.0f, strings + 0x2348);
if (self->blink <= 30)
DrawText(self->text, 84, 240, 7, 1.0f, strings + 0x1c58);
DrawText(self->text, 84, 288, 7, 1.0f, strings + 0x212c);
break;
}
}
}
return 1;
}


/* ==== game/CardRW_DispenseTest_Page.c (0x8006e7d0) ==== */



extern "C"{
void *GetInputManager(void);
InputPlayer *InputMgr_GetPlayer(void *, int);
void DrawText(void *ctx, int x, int y, int color, float scale, const char *fmt, ...);
}
extern "C"{


int CardRW_TestTopMenu_Page(struct TestPage *, int, int);
int Sci2Card_GetPrintErrorCode();
void *Sci2Card_Singleton_Get();
void Sci2Card_GetResponseStatus(void *, unsigned char *, unsigned char *, unsigned char *);
unsigned char Sci2Card_IsRetryExhausted(void *);
unsigned char Sci2Card_IsStatus2Two(void *);
unsigned char Sci2Card_IsStatus2Three(void *);
unsigned char Sci2Card_IsStatus2Five(void *);
unsigned char Sci2Card_IsStatus2A(void *);
unsigned char Sci2Card_IsStatus3Five(void *);
}
static inline int Dispense_CheckError()
{
int error = 1;
void *card = Sci2Card_Singleton_Get();
if (Sci2Card_IsRetryExhausted(card) == 1) error = 101;
else if (Sci2Card_IsStatus2Two(card) == 1) error = 102;
else if (Sci2Card_IsStatus2Three(card) == 1) error = 104;
else if (Sci2Card_IsStatus2Five(card) == 1) error = 105;
else if (Sci2Card_IsStatus2A(card) == 1) error = 106;
else if (Sci2Card_IsStatus3Five(card) == 1) error = 2;
return error;
}
static inline void Dispense_DrawItems(TestPage *self, MenuItem *it, int sel)
{
int i;
for (i = 0; it[i].text != 0; i++) {
if (i != sel || self->blink <= 30) {
if (self->text != 0)
DrawText(self->text, it[i].x * 14, it[i].y * 24, 7, 1.0f, it[i].text);
}
}
}
extern "C"int CardRW_DispenseTest_Page(TestPage *self, int phase, int arg)
{
const char *strings = lbl_8030E598;
if (phase == 0) {
self->sub = 1;
self->step = 0;
self->tick = 0;
self->error = 1;
}
if (phase == 1) {
if (self->step == 0) {
InputPlayer *input = InputMgr_GetPlayer(GetInputManager(), 0);
if (self->error == 1 && input->IsPressed(0x800)) {
self->blink = 31;
if (++self->sub > 1) self->sub = 0;
}
if (input->IsPressed(0x1000)) {
if (self->sub == 0) {
self->sub = 100;
self->step = 1;
self->blink = 0;
self->tick = g_dispenseTestSteps[self->step].tick;
self->error = 1;
self->error = Dispense_CheckError();
if (self->error != 1) {
self->failed = 1;
self->blink = 31;
self->step = 0;
}
} else {
self->next = 5;
CardRW_TestTopMenu_Page((struct TestPage *)self, 0, 2);
}
}
} else {
if (self->tick() == 1) {
if (g_dispenseTestSteps[self->step].checkError)
self->error = Sci2Card_GetPrintErrorCode();
if (self->error != 1) self->step = 0;
else {
++self->step;
self->tick = g_dispenseTestSteps[self->step].tick;
if (self->tick == 0) {
self->next = 5;
CardRW_TestTopMenu_Page((struct TestPage *)self, 0, 2);
}
}
}
}
}
if (phase == 2) {
Dispense_DrawItems(self, g_dispenseTestItems, self->sub + 3);
if (self->text != 0) {
unsigned char c, b, a;
Sci2Card_GetResponseStatus(Sci2Card_Singleton_Get(), &a, &b, &c);
DrawText(self->text, 168, 72, 7, 1.0f, strings + 0x1c78, a, b, c);
}
if (!CardRW_ErrorDisplay(self, 1, 1, 0) && self->text != 0) {
switch (self->step) {
case 1: case 2:
DrawText(self->text, 84, 192, 7, 1.0f, strings + 0x2360);
if (self->blink <= 30)
DrawText(self->text, 84, 240, 7, 1.0f, strings + 0x2334);
break;
case 3: case 4:
DrawText(self->text, 84, 192, 7, 1.0f, strings + 0x2380);
if (self->blink <= 30)
DrawText(self->text, 84, 240, 7, 1.0f, strings + 0x1c58);
break;
}
}
}
return 1;
}


/* ==== game/CardRW_ReadWriteTest_Page.c (0x8006ec24) ==== */



extern "C"{
void *GetInputManager(void);
InputPlayer *InputMgr_GetPlayer(void *, int);
void DrawText(void *ctx, int x, int y, int color, float scale, const char *fmt, ...);
}
struct ReadWritePage {
unsigned char pad0[8];
int blink;
unsigned char padC[4];
int next;
unsigned char pad14[8];
int selection;
unsigned char pad20[12];
int step;
unsigned char pad30[0x2b];
unsigned char failed;
unsigned char pad5C[4];
CardCheckData cardData;
void *text;
void *data;
int pad278;
CardRWStepFn tick;
int pad280;
int error;
};
extern "C"{


void Backup_PublishShadowCopy_Inline();
int CardRW_TestTopMenu_Page(struct TestPage *, int, int);
int Sci2Card_GetPrintErrorCode();
void *Sci2Card_Singleton_Get();
void Sci2Card_GetResponseStatus(void *, unsigned char *, unsigned char *, unsigned char *);
unsigned char Sci2Card_IsRetryExhausted(void *);
unsigned char Sci2Card_IsStatus2Two(void *);
unsigned char Sci2Card_IsStatus2Three(void *);
unsigned char Sci2Card_IsStatus2Five(void *);
unsigned char Sci2Card_IsStatus2A(void *);
unsigned char Sci2Card_IsStatus3Five(void *);
}
static inline int ReadWrite_CheckError()
{
int error = 1;
void *card = Sci2Card_Singleton_Get();
if (Sci2Card_IsRetryExhausted(card) == 1) error = 101;
else if (Sci2Card_IsStatus2Two(card) == 1) error = 102;
else if (Sci2Card_IsStatus2Three(card) == 1) error = 104;
else if (Sci2Card_IsStatus2Five(card) == 1) error = 105;
else if (Sci2Card_IsStatus2A(card) == 1) error = 106;
else if (Sci2Card_IsStatus3Five(card) == 1) error = 2;
return error;
}
static inline void ReadWrite_DrawItems(ReadWritePage *self, MenuItem *it, int sel)
{
int i;
for (i = 0; it[i].text != 0; i++) {
if (i != sel || self->blink <= 30) {
if (self->text != 0)
DrawText(self->text, it[i].x * 14, it[i].y * 24, 7, 1.0f, it[i].text);
}
}
}
extern "C"int CardRW_ReadWriteTest_Page(ReadWritePage *self, int phase, int arg)
{
const char *strings = lbl_8030E598;
if (phase == 0) {
self->selection = 1;
self->step = 0;
self->tick = 0;
self->error = 1;
CardCheckData *backup = (CardCheckData *)((char *)self->data + 0x64);
CardCheckData *page = &self->cardData;
page->enabled = backup->enabled;
page->settings = backup->settings;
page->records = backup->records;
page->count = backup->count;
page->flag = backup->flag;
}
if (phase == 1) {
if (self->step == 0) {
InputPlayer *input = InputMgr_GetPlayer(GetInputManager(), 0);
if (self->error == 1 && input->IsPressed(0x800)) {
self->blink = 31;
if (++self->selection > 1) self->selection = 0;
}
if (input->IsPressed(0x1000)) {
if (self->selection == 0) {
self->selection = 100;
self->step = 1;
self->blink = 0;
self->tick = g_readWriteTestSteps[self->step].tick;
self->error = 1;
self->error = ReadWrite_CheckError();
if (self->error != 1) {
self->failed = 1;
self->blink = 31;
self->step = 0;
}
} else {
self->next = 5;
CardRW_TestTopMenu_Page((struct TestPage *)self, 0, 1);
}
}
} else {
if (self->tick() == 1) {
if (g_readWriteTestSteps[self->step].checkError)
self->error = Sci2Card_GetPrintErrorCode();
if (self->error != 1) self->step = 0;
else {
++self->step;
self->tick = g_readWriteTestSteps[self->step].tick;
if (self->tick == 0) {
CardCheckData *backup = (CardCheckData *)((char *)self->data + 0x64);
CardCheckData *page = &self->cardData;
backup->enabled = page->enabled;
backup->settings = page->settings;
backup->records = page->records;
backup->count = page->count;
backup->flag = page->flag;
Backup_PublishShadowCopy_Inline();
self->next = 5;
CardRW_TestTopMenu_Page((struct TestPage *)self, 0, 1);
}
}
}
}
}
if (phase == 2) {
ReadWrite_DrawItems(self, g_readWriteTestItems, self->selection + 3);
if (self->text != 0) {
unsigned char c, b, a;
Sci2Card_GetResponseStatus(Sci2Card_Singleton_Get(), &a, &b, &c);
DrawText(self->text, 168, 72, 7, 1.0f, strings + 0x1c78, a, b, c);
}
if (!CardRW_ErrorDisplay((TestPage *)self, 1, 1, 0) && self->text != 0) {
switch (self->step) {
case 1: case 2:
DrawText(self->text, 84, 192, 7, 1.0f, strings + 0x23a0);
if (self->blink <= 30)
DrawText(self->text, 84, 240, 7, 1.0f, strings + 0x2334);
break;
case 3: case 4: case 5: case 6:
DrawText(self->text, 84, 192, 7, 1.0f, strings + 0x23c0);
if (self->blink <= 30)
DrawText(self->text, 84, 240, 7, 1.0f, strings + 0x2064);
break;
case 7: case 8:
DrawText(self->text, 84, 192, 7, 1.0f, strings + 0x23e0);
if (self->blink <= 30)
DrawText(self->text, 84, 240, 7, 1.0f, strings + 0x1c58);
break;
}
}
}
return 1;
}


/* ==== game/CardRW_CleaningTest_Page.c (0x8006f200) ==== */



extern "C"{
void *GetInputManager(void);
InputPlayer *InputMgr_GetPlayer(void *, int);
void DrawText(void *ctx, int x, int y, int color, float scale, const char *fmt, ...);
}
extern "C"{


void Backup_PublishShadowCopy();
void Backup_PublishShadowCopy_Inline();
int CardRW_TestTopMenu_Page(struct TestPage *, int, int);
int Sci2Card_GetPrintErrorCode();
void *Sci2Card_Singleton_Get();
void Sci2Card_GetResponseStatus(void *, unsigned char *, unsigned char *, unsigned char *);
}
static inline void Cleaning_DrawItems(TestPage *self, MenuItem *it, int sel)
{
int i;
for (i = 0; it[i].text != 0; i++) {
if (i != sel || self->blink <= 30) {
if (self->text != 0)
DrawText(self->text, it[i].x * 14, it[i].y * 24, 7, 1.0f, it[i].text);
}
}
}
extern "C"int CardRW_CleaningTest_Page(TestPage *self, int phase, int arg)
{
const char *strings = lbl_8030E598;
if (phase == 0) {
self->sub = 1;
self->step = 0;
self->tick = 0;
self->error = 1;
}
if (phase == 1) {
if (self->step == 0) {
InputPlayer *input = InputMgr_GetPlayer(GetInputManager(), 0);
if (self->error == 1 && input->IsPressed(0x800)) {
self->blink = 31;
if (++self->sub > 1) self->sub = 0;
}
if (input->IsPressed(0x1000)) {
if (self->sub == 0) {
self->sub = 100;
self->step = 1;
self->blink = 0;
self->tick = g_cleaningTestSteps[self->step].tick;
self->error = 1;
} else {
self->next = 5;
CardRW_TestTopMenu_Page((struct TestPage *)self, 0, 0);
}
}
} else {
if (self->tick() == 1) {
if (g_cleaningTestSteps[self->step].checkError)
self->error = Sci2Card_GetPrintErrorCode();
if (self->step == 2 && self->error == 6) {
self->step = 0;
self->error = 1;
}
if (self->error != 1) self->step = 0;
else {
++self->step;
self->tick = g_cleaningTestSteps[self->step].tick;
if (self->tick == 0) {
Backup_PublishShadowCopy();
Backup_PublishShadowCopy_Inline();
self->next = 5;
CardRW_TestTopMenu_Page((struct TestPage *)self, 0, 0);
}
}
}
}
}
if (phase == 2) {
Cleaning_DrawItems(self, g_cleaningTestItems, self->sub + 3);
if (self->text != 0) {
unsigned char c, b, a;
Sci2Card_GetResponseStatus(Sci2Card_Singleton_Get(), &a, &b, &c);
DrawText(self->text, 168, 72, 7, 1.0f, strings + 0x1c78, a, b, c);
}
if (!CardRW_ErrorDisplay(self, 1, 1, 0) && self->text != 0) {
switch (self->step) {
case 1: case 2:
DrawText(self->text, 84, 192, 7, 1.0f, strings + 0x23fc);
if (self->blink <= 30)
DrawText(self->text, 84, 240, 7, 1.0f, strings + 0x2418);
break;
case 3: case 4:
DrawText(self->text, 84, 192, 7, 1.0f, strings + 0x2434);
if (self->blink <= 30)
DrawText(self->text, 84, 240, 7, 1.0f, strings + 0x2064);
break;
case 5: case 6:
DrawText(self->text, 84, 192, 7, 1.0f, strings + 0x2444);
if (self->blink <= 30)
DrawText(self->text, 84, 240, 7, 1.0f, strings + 0x2458);
break;
}
}
}
return 1;
}


/* ==== game/CardRW_TestTopMenu_Page.c (0x8006f608) ==== */

extern "C"{
void *GetInputManager(void);
InputPlayer *InputMgr_GetPlayer(void *, int);
void DrawText(void *ctx, int x, int y, int color, float scale, const char *fmt, ...);
}
extern "C"{
extern int g_printFontSent;
extern const float lbl_806D2D44;


void CardPrintJob_KickFontTransfer(void);
unsigned char CardPrintJob_TickFontTransfer(void);
int Sci2Card_GetPrintErrorCode(void);
unsigned char Sci2Card_BeginSpace(void);
unsigned char Sci2Card_WaitPingStatus(void);
unsigned char Sci2Card_IsCardInReader(void);
void UI_PageDispatcher_p23(TestPage *, int, int);
int CardRW_TestTopMenu_Page(TestPage *self, int phase, int arg)
{
if (phase == 0) {
self->tick = 0;
self->error = 1;
if (arg == -1) self->cursor = 9;
else self->cursor = arg;
if (g_printFontSent == 0) CardPrintJob_KickFontTransfer();
}
if (phase == 1) {
InputPlayer *input = InputMgr_GetPlayer(GetInputManager(), 0);
if (self->error != 1) {
if (input->IsPressed(0x1000)) self->next = 0;
return 1;
}
if (g_printFontSent == 0) {
if (!CardPrintJob_TickFontTransfer()) return 1;
self->error = Sci2Card_GetPrintErrorCode();
if (self->error != 1) self->state = -2;
else if (self->state == -2) {
if (!Sci2Card_BeginSpace()) self->state = -1;
else self->state = 0;
}
if (self->error != 101) {
g_printFontSent = 1;
self->error = 1;
}
return 1;
}
if (self->state == -1) {
if (Sci2Card_BeginSpace() == 1) self->state = 0;
return 1;
}
if (self->state == 0) {
if (!Sci2Card_WaitPingStatus()) return 1;
if (Sci2Card_GetPrintErrorCode() != 1) {
self->state = -2;
return 1;
}
if (!Sci2Card_IsCardInReader()) self->state = -2;
else {
self->state = 5;
self->tick = (*(CardRWStep (*)[])&g_cardRwTopSteps)[self->state].run;
}
return 1;
}
if (self->state >= 1) {
if (self->tick() == 1) {
++self->state;
self->tick = (*(CardRWStep (*)[])&g_cardRwTopSteps)[self->state].run;
if (self->tick == 0) self->state = -2;
}
return 1;
}
if (input->IsPressed(0x800)) {
self->blink = 31;
if (++self->cursor > 9) self->cursor = 0;
}
if (input->IsPressed(0x1000)) {
if (self->cursor == 9) self->next = 0;
else {
self->step = 0;
int selected = self->cursor;
self->next = selected + 15;
UI_PageDispatcher_p23(self, 0, selected);
}
}
}
if (phase == 2) {
if (self->error != 1) {
int blink = self->blink;
self->blink = 31;
CardRW_ErrorDisplay(self, 1, 1, 0);
self->blink = blink;
if (self->blink <= 30)
DrawText(self->text, 84, 264, 7, lbl_806D2D44, (const char *)&CardRW_TestTopMenu_Page_rodata_80310118);
} else if (g_printFontSent == 0) {
if (self->blink <= 30)
DrawText(self->text, 154, 216, 7, lbl_806D2D44, (const char *)&CardRW_TestTopMenu_Page_rodata_80310A0C);
} else {
TestPage_DrawItems((TestPage *)self, g_cardRwTopItems, self->cursor + 1);
}
}
return 1;
}
}

/* ==== game/SpeakerTest_Page.cpp (0x8006fa1c) ==== */
extern "C"{
void *GetInputManager(void);
InputPlayer *InputMgr_GetPlayer(void *, int);
void DrawText(void *ctx, int x, int y, int color, float scale, const char *fmt, ...);
}
extern "C"{

extern const char lbl_806D2DA4[6];
extern const char lbl_806D2DC4[7];
extern const char lbl_806D2DCC[3];
extern const char lbl_806D2DD0[8];
extern const char lbl_806D2DD8[8];
extern const char lbl_806D2DE0[8];
extern const char lbl_806D2DE8[6];
extern const char lbl_806D2DF0[5];
void Backup_PublishShadowCopy_Inline(void);
void clSound_setSystemVolume(unsigned char vol);
void ClSound_SetGameVolume(unsigned char vol);
void clSound_setAttractVolume(unsigned char vol);
void ClStream_SetBus0Volume(unsigned char v);
void ClStream_SetBus1Volume(unsigned char v);
void ClSound_SetAttractMode(int on);
void ClSound_Stop(int id);
void clStream_stop(int id);
void SoundMgr_Play(int id);
void ClSound_PlayBgmStream(int id, int arg);
}


extern "C"int SpeakerTest_Page(TestPage *self, int phase, int arg)
{
const char *pool = lbl_8030E598;
int streams[2] = { 5, 0 };
InputPlayer *pl;
if (phase == 0) {
self->cursor = 7;
self->sub = 0;
self->timer = -1;
}
if (phase == 1) {
pl = InputMgr_GetPlayer(GetInputManager(), 0);
if (self->timer == -1) {
if (pl->IsPressed(0x800)) {
self->blink = 0x1F;
if (++self->cursor > 7) {
self->cursor = 0;
}
if (self->cursor == 2) {
self->cursor = 6;
}
}
if (pl->IsPressed(0x1000)) {
if (self->cursor == 0) {
if (++((unsigned char *)(self)->data) [0x2C] > 15) {
((unsigned char *)(self)->data) [0x2C] = 0;
}
}
if (self->cursor == 1) {
if (++((unsigned char *)(self)->data) [0x2D] > 15) {
((unsigned char *)(self)->data) [0x2D] = 0;
}
}
if (self->cursor == 6) {
self->blink = 0x1F;
self->timer = 0;
}
if (self->cursor == 7) {
Backup_PublishShadowCopy_Inline();
self->next = 0;
}
}
} else if (self->timer == 0) {
if (pl->IsPressed(0x800)) {
if (++self->sub > 3) {
self->sub = 0;
}
}
if (pl->IsPressed(0x1000)) {
if (self->sub != 0) {
clSound_setSystemVolume((((unsigned char *)(self)->data) [0x2C] << 7) / 15);
ClSound_SetGameVolume((((unsigned char *)(self)->data) [0x2C] << 7) / 15);
clSound_setAttractVolume((((unsigned char *)(self)->data) [0x2D] << 7) / 15);
ClStream_SetBus0Volume(((unsigned char *)(self)->data) [0x2E]);
ClStream_SetBus1Volume(((unsigned char *)(self)->data) [0x30]);
if (self->sub == 3) {
ClSound_SetAttractMode(1);
} else {
ClSound_SetAttractMode(0);
}
if (self->sub == 1) {
self->timer = 0xB4;
SoundMgr_Play(0);
} else {
self->timer = 0x258;
ClSound_PlayBgmStream(streams[self->sub - 2], 0);
}
} else {
self->timer = 0x258;
}
}
} else {
self->blink = 0;
self->timer --;
if (self->timer <= 0 || pl->IsPressed(0x1000)) {
self->blink = 0x1F;
self->timer = -1;
if (self->sub != 0) {
if (self->sub == 1) {
ClSound_Stop(0);
} else {
clStream_stop(streams[self->sub - 2]);
}
}
ClSound_SetAttractMode(0);
}
}
}
if (phase == 2) {
TestPage_DrawItems(self, g_speakerTestItems, self->cursor + 2);
if (self->text != 0) {
DrawText(self->text, 0x16C, 0x30, 2, 1.0f, lbl_806D2DA4);
DrawText(self->text, 0x2A, 0x60, 7, 1.0f, lbl_806D2DC4);
if (((unsigned char *)(self)->data) [0x2C] == 12) {
DrawText(self->text, 0x1DC, 0x60, 2, 1.0f, lbl_806D2DCC, ((unsigned char *)(self)->data) [0x2C]);
} else {
DrawText(self->text, 0x1DC, 0x60, 4, 1.0f, lbl_806D2DCC, ((unsigned char *)(self)->data) [0x2C]);
}
if (((unsigned char *)(self)->data) [0x2D] == 8) {
DrawText(self->text, 0x1DC, 0x78, 2, 1.0f, lbl_806D2DCC, ((unsigned char *)(self)->data) [0x2D]);
} else {
DrawText(self->text, 0x1DC, 0x78, 4, 1.0f, lbl_806D2DCC, ((unsigned char *)(self)->data) [0x2D]);
}
DrawText(self->text, 0x2A, 0x108, 7, 1.0f, lbl_806D2DD0);
if (self->cursor != 6 || self->timer != -1) {
DrawText(self->text, 0xB6, 0x108, 7, 1.0f, lbl_806D2DD8);
} else if (self->blink <= 0x1E) {
DrawText(self->text, 0xB6, 0x108, 7, 1.0f, lbl_806D2DD8);
}
DrawText(self->text, 0x2A, 0x138, 7, 1.0f, lbl_806D2DE0);
if (self->timer != 0) {
DrawText(self->text, 0x1DC, 0x108, 7, 1.0f, lbl_806D2DCC, self->sub);
if (self->sub == 0) {
DrawText(self->text, 0xB6, 0x138, 7, 1.0f, pool + 0x248C);
} else if (self->sub == 1) {
if (self->timer > 0x78) {
DrawText(self->text, 0xB6, 0x138, 7, 1.0f, lbl_806D2DE8);
} else if (self->timer > 0x3C) {
DrawText(self->text, 0xB6, 0x138, 7, 1.0f, lbl_806D2DF0);
} else {
DrawText(self->text, 0xB6, 0x138, 7, 1.0f, pool + 0x2498);
}
} else if (self->sub == 2) {
DrawText(self->text, 0xB6, 0x138, 7, 1.0f, pool + 0x24A4);
} else {
DrawText(self->text, 0xB6, 0x138, 7, 1.0f, pool + 0x24B4);
}
} else if (self->blink <= 0x1E) {
DrawText(self->text, 0x1DC, 0x108, 7, 1.0f, lbl_806D2DCC, self->sub);
if (self->sub == 0) {
DrawText(self->text, 0xB6, 0x138, 7, 1.0f, pool + 0x248C);
} else if (self->sub == 1) {
if (self->timer > 0x2D) {
DrawText(self->text, 0xB6, 0x138, 7, 1.0f, lbl_806D2DF0);
} else if (self->timer > 0x19) {
DrawText(self->text, 0xB6, 0x138, 7, 1.0f, lbl_806D2DE8);
} else {
DrawText(self->text, 0xB6, 0x138, 7, 1.0f, pool + 0x2498);
}
} else if (self->sub == 2) {
DrawText(self->text, 0xB6, 0x138, 7, 1.0f, pool + 0x24A4);
} else {
DrawText(self->text, 0xB6, 0x138, 7, 1.0f, pool + 0x24B4);
}
}
}
}
return 1;
}


/* ==== game/LampTest_Page.cpp (0x80070238) ==== */
extern "C"{
void *GetInputManager(void);
InputPlayer *InputMgr_GetPlayer(void *, int);
void DrawText(void *ctx, int x, int y, int color, float scale, const char *fmt, ...);
}
#include "game/types/clAdjustment.h"
extern "C"{

void SpriteHandle_ResetAll(void);
void SpriteHandlePool_GC(void);
}


extern "C"int LampTest_Page(TestPage *self, int phase, int arg)
{
InputPlayer *pl;
if (phase == 0) {
self->cursor = 4;
self->sub = -1;
self->lampTester = new clAdjustment(0);
SpriteHandle_ResetAll();
}
if (phase == 1) {
pl = InputMgr_GetPlayer(GetInputManager(), 0);
if (self->sub == -1 && pl->IsPressed(0x800)) {
self->blink = 0x1F;
if (++self->cursor > 4) {
self->cursor = 0;
}
}
if (pl->IsPressed(0x1000)) {
if (self->cursor == 4) {
delete (clAdjustment *)self->lampTester;
self->lampTester = 0;
self->next = 0;
}
if (self->sub == -1) {
self->sub = self->cursor;
if (self->lampTester != 0) {
((class clAdjustment *)self->lampTester)->Select(self->sub);
}
} else {
self->sub = -1;
}
}
if (self->lampTester != 0) {
((class clAdjustment *)self->lampTester)->Update();
}
}
if (phase == 2) {
if (self->sub == -1) {
TestPage_DrawItems(self, g_lampTestItems, self->cursor + 1);
} else if (self->lampTester != 0) {
((class clAdjustment *)self->lampTester)->Draw();
}
SpriteHandlePool_GC();
}
return 1;
}


/* ==== game/CameraTest_Page.cpp (0x8007044c) ==== */
/* The camera test's adjustment record: horizontal -12..12 (drawn negated)
 * and vertical -16..16. */
struct CameraAdjust {
unsigned char pad_0[0x48];
int adjustX;
int adjustY;
};
extern "C"{
void *GetInputManager(void);
InputPlayer *InputMgr_GetPlayer(void *, int);
void DrawText(void *ctx, int x, int y, int color, float scale, const char *fmt, ...);
}
extern "C"{

extern const char *const lbl_806D2D08;
extern const char *const lbl_806D2D0C;
extern const char lbl_806D2D64[3];
extern const char lbl_806D2D68[5];
extern void *g_testModeSprite;
void *Alloc(unsigned long size);
void MemoryManager_Free(void *p);
void MemoryManager_TimedFree(void *p);
void *AllocArray(int size);
unsigned char GetVBlankFlag(void);
void NamCam_Init(void);
void NamCam_End(void);
int NamCam_GetImageHandle(void *out, int arg);
void NamCam_LoadImage(void *handle, void *buf, void *out);
void *StrPcb_GetInstance(void);
unsigned char StrPcb_IsInErrorState(void *pcb);
void Backup_PublishShadowCopy_Inline(void);
int MonitorTest_Page(TestPage *self, int phase, int arg);
void SprSlot_ClearAll(void);
void Sprite_AdvanceAnim(void *sprite, float dt);
void SpriteAnim_Draw(void *sprite);
void SpriteHandle_DrawAllLayersThunk1(void);
void SpriteHandlePool_GC(void);
}
class CameraImage {
public:
CameraImage()
{
active = 0;
loaded = 0;
buf = 0;
buf = AllocArray(0x4B000);
}
~CameraImage()
{
MemoryManager_Free(buf);
if (GetVBlankFlag()) {
Stop();
buf = 0;
}
}
void Stop()
{
if (GetVBlankFlag() && active) {
active = 0;
NamCam_End();
}
}
void Start()
{
if (GetVBlankFlag()) {
if (active == 1) {
Stop();
}
active = 1;
loaded = 0;
NamCam_Init();
}
}
unsigned char active;
unsigned char loaded;
void *buf;
};
extern "C"void FlashFadeOverlay_Draw_p26(CameraImage *img, float x0, float y0, float x1, float y1, float dx, float dy);
extern "C"{
void *g_testModeSprite;
CameraImage *g_cameraTestImage;
int g_printFontSent;
}
static inline void DestroyImage(void)
{
CameraImage *p = g_cameraTestImage;
if (p != 0) {
delete p;
g_cameraTestImage = 0;
}
}


extern "C"int CameraTest_Page(TestPage *self, int phase, int arg)
{
const char *pool = lbl_8030E598;
CameraImage *img;
InputPlayer *pl;
if (phase == 0) {
self->cursor = 2;
self->sub = 0;
self->timer = -1;
DestroyImage();
}
if (phase == 1) {
if (!StrPcb_IsInErrorState(StrPcb_GetInstance())) {
return 1;
}
img = g_cameraTestImage;
if (img == 0) {
img = new CameraImage;
g_cameraTestImage = img;
img->Start();
} else if (self->sub == 0) {
if (GetVBlankFlag() && img->active) {
void *handle;
char info[0x10];
if (NamCam_GetImageHandle(&handle, 0) == 1) {
NamCam_LoadImage(handle, img->buf, info);
img->loaded = 1;
}
}
} else {
if (GetVBlankFlag() && img->active) {
void *handle;
NamCam_GetImageHandle(&handle, 0);
}
}
pl = InputMgr_GetPlayer(GetInputManager(), 0);
if (pl->IsPressed(0x2000)) {
if (self->sub == 0) {
self->sub = 1;
} else {
self->sub = 0;
}
}
if (self->timer == -1) {
if (pl->IsPressed(0x800)) {
self->blink = 0x1F;
if (++self->cursor > 2) {
self->cursor = 0;
}
}
if (pl->IsPressed(0x1000)) {
if (self->cursor == 0 || self->cursor == 1) {
self->timer = 0;
}
if (self->cursor == 2) {
DestroyImage();
Backup_PublishShadowCopy_Inline();
self->next = 2;
MonitorTest_Page(self, 0, 3);
}
}
} else {
if (pl->IsPressed(0x1000)) {
self->blink = 0x1F;
if (++self->timer >= 2) {
self->timer = -1;
}
}
if (pl->IsPressed(0x800)) {
if (self->cursor == 0) {
if (self->timer == 0) {
if (--((CameraAdjust *)self->data)->adjustX < -12) {
((CameraAdjust *)self->data)->adjustX = -12;
}
} else {
if (++((CameraAdjust *)self->data)->adjustX > 12) {
((CameraAdjust *)self->data)->adjustX = 12;
}
}
} else {
if (self->timer == 0) {
if (--((CameraAdjust *)self->data)->adjustY < -16) {
((CameraAdjust *)self->data)->adjustY = -16;
}
} else {
if (++((CameraAdjust *)self->data)->adjustY > 16) {
((CameraAdjust *)self->data)->adjustY = 16;
}
}
}
}
}
}
if (phase == 2 && self->text != 0) {
if (!StrPcb_IsInErrorState(StrPcb_GetInstance())) {
if (self->blink <= 0x1E) {
DrawText(self->text, 0x7E, 0xD8, 7, 1.0f, pool + 0x24C4);
}
} else {
const char *modes[2];
modes[0] = lbl_806D2D08;
modes[1] = lbl_806D2D0C;
unsigned char colX;
unsigned char colY;
TestPage_DrawItems(self, g_cameraTestItems, -1);
DrawText(self->text, 0x118, 0x108, 7, 1.0f, lbl_806D2D64, modes[self->sub]);
colX = 2;
colY = 2;
if (((CameraAdjust *)self->data)->adjustX != 12) {
colX = 4;
}
if (((CameraAdjust *)self->data)->adjustY != -16) {
colY = 4;
}
if (self->timer == -1) {
if (self->cursor != 0) {
DrawText(self->text, 0x2A, 0x150, 7, 1.0f, pool + 0x24E0);
} else if (self->blink <= 0x1E) {
DrawText(self->text, 0x2A, 0x150, 7, 1.0f, pool + 0x24E0);
}
DrawText(self->text, 0x2A, 0x150, 7, 1.0f, pool + 0x24EC);
DrawText(self->text, 0x2A, 0x150, colX, 1.0f, pool + 0x2514, -((CameraAdjust *)self->data)->adjustX );
if (self->cursor != 1) {
DrawText(self->text, 0x2A, 0x168, 7, 1.0f, pool + 0x253C);
} else if (self->blink <= 0x1E) {
DrawText(self->text, 0x2A, 0x168, 7, 1.0f, pool + 0x253C);
}
DrawText(self->text, 0x2A, 0x168, 7, 1.0f, pool + 0x2548);
DrawText(self->text, 0x2A, 0x168, colY, 1.0f, pool + 0x2514, ((CameraAdjust *)self->data)->adjustY );
if (self->cursor != 2) {
DrawText(self->text, 0x2A, 0x180, 7, 1.0f, lbl_806D2D68);
} else if (self->blink <= 0x1E) {
DrawText(self->text, 0x2A, 0x180, 7, 1.0f, lbl_806D2D68);
}
} else {
DrawText(self->text, 0x2A, 0x150, 7, 1.0f, pool + 0x2570);
if (self->cursor != 0) {
DrawText(self->text, 0x2A, 0x150, 7, 1.0f, pool + 0x2598);
} else {
if (self->timer != 0) {
DrawText(self->text, 0x2A, 0x150, 7, 1.0f, pool + 0x25B4);
} else if (self->blink <= 0x1E) {
DrawText(self->text, 0x2A, 0x150, 7, 1.0f, pool + 0x25B4);
}
if (self->timer != 1) {
DrawText(self->text, 0x2A, 0x150, 7, 1.0f, pool + 0x25C8);
} else if (self->blink <= 0x1E) {
DrawText(self->text, 0x2A, 0x150, 7, 1.0f, pool + 0x25C8);
}
}
DrawText(self->text, 0x2A, 0x150, colX, 1.0f, pool + 0x2514, -((CameraAdjust *)self->data)->adjustX );
DrawText(self->text, 0x2A, 0x168, 7, 1.0f, pool + 0x25E4);
if (self->cursor != 1) {
DrawText(self->text, 0x2A, 0x168, 7, 1.0f, pool + 0x260C);
} else {
if (self->timer != 0) {
DrawText(self->text, 0x2A, 0x168, 7, 1.0f, pool + 0x2628);
} else if (self->blink <= 0x1E) {
DrawText(self->text, 0x2A, 0x168, 7, 1.0f, pool + 0x2628);
}
if (self->timer != 1) {
DrawText(self->text, 0x2A, 0x168, 7, 1.0f, pool + 0x2640);
} else if (self->blink <= 0x1E) {
DrawText(self->text, 0x2A, 0x168, 7, 1.0f, pool + 0x2640);
}
}
DrawText(self->text, 0x2A, 0x168, colY, 1.0f, pool + 0x2514, ((CameraAdjust *)self->data)->adjustY );
DrawText(self->text, 0x2A, 0x180, 7, 1.0f, lbl_806D2D68);
}
if (g_cameraTestImage != 0) {
FlashFadeOverlay_Draw_p26(g_cameraTestImage, 98.0f, 2.0f, 542.0f, 286.0f,
(float)((CameraAdjust *)self->data)->adjustY , (float)((CameraAdjust *)self->data)->adjustX );
SprSlot_ClearAll();
Sprite_AdvanceAnim(g_testModeSprite, 0.0165f);
SpriteAnim_Draw(g_testModeSprite);
SpriteHandle_DrawAllLayersThunk1();
SpriteHandlePool_GC();
}
}
}
return 1;
}



/* ==== game/FlashFadeOverlay_Draw.c (0x80070ea8) ==== */
#pragma cplusplus off
C_REGION_BEGIN
#include <dolphin/gx.h>
#include <dolphin/mtx.h>
extern unsigned char GetVBlankFlag(void);
extern void HSD_StateInvalidate(unsigned int);
extern double cos(double), sin(double);
struct FlashOverlay { unsigned char unused, enabled; unsigned short pad; void *texture; };
struct FlashVectors { unsigned char prefix[0x80]; Vec eye, up, target; };
extern struct FlashVectors lbl_8030E598_p27;
extern signed char g_flashUpAngleInit;
extern float g_flashUpAngle;


void FlashFadeOverlay_Draw(struct FlashOverlay *self, float x0, float y0, float x1, float y1, float u, float v)
{
struct FlashVectors *vectors = &lbl_8030E598_p27;
Mtx44 projection;
Mtx view;
GXTexObj texture;
Vec eye, up, target;
float u0, v0, u1, v1, pu, pv;
if (GetVBlankFlag() && self->enabled) {
GXSetZMode(0, (GXCompare)0, 0);
GXSetZCompLoc(0);
GXSetCullMode((GXCullMode)2);
C_MTXOrtho(projection, 240.0f, -240.0f, -320.0f, 320.0f, 100.0f, 1000.0f);
GXSetProjection(projection, (GXProjectionType)1);
GXSetViewport(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
GXSetScissor(0, 0, 640, 480);
eye = vectors->eye;
if (!g_flashUpAngleInit) {
g_flashUpAngle = 90.0f;
g_flashUpAngleInit = 1;
}
up = vectors->up;
up.x = (float)cos((float)(0.017453292519943295 * g_flashUpAngle));
up.y = -(float)sin((float)(0.017453292519943295 * g_flashUpAngle));
target = vectors->target;
C_MTXLookAt(view, &eye, &up, &target);
GXLoadPosMtxImm(view, 0);
GXInitTexObj(&texture, self->texture, 320, 240, (GXTexFmt)6, (GXTexWrapMode)0, (GXTexWrapMode)0, 0);
GXLoadTexObj(&texture, (GXTexMapID)0);
GXSetNumTexGens(1);
GXSetTexCoordGen2((GXTexCoordID)0, (GXTexGenType)0, (GXTexGenSrc)4, 60, 0, 125);
GXSetNumTevStages(1);
GXSetTevOrder((GXTevStageID)0, (GXTexCoordID)0, (GXTexMapID)0, (GXChannelID)4);
GXSetTevOp((GXTevStageID)0, (GXTevMode)0);
GXSetBlendMode((GXBlendMode)1, (GXBlendFactor)4, (GXBlendFactor)5, (GXLogicOp)15);
GXSetChanCtrl((GXChannelID)4, 0, (GXColorSrc)1, (GXColorSrc)1, 0, (GXDiffuseFn)0, (GXAttnFn)2);
GXSetNumChans(1);
GXClearVtxDesc();
GXSetVtxAttrFmt((GXVtxFmt)0, (GXAttr)9, (GXCompCnt)0, (GXCompType)4, 0);
GXSetVtxDesc((GXAttr)9, (GXAttrType)1);
GXSetVtxAttrFmt((GXVtxFmt)0, (GXAttr)11, (GXCompCnt)1, (GXCompType)5, 0);
GXSetVtxDesc((GXAttr)11, (GXAttrType)1);
GXSetVtxAttrFmt((GXVtxFmt)0, (GXAttr)13, (GXCompCnt)1, (GXCompType)4, 0);
GXSetVtxDesc((GXAttr)13, (GXAttrType)1);
x0 -= 320.0f;
y0 -= 240.0f;
x1 -= 320.0f;
y1 -= 240.0f;
u0 = 0.003125f * (16.0f - u);
v0 = (1.0f / 240.0f) * (12.0f - v);
pu = 0.003125f * (16.0f + u);
pv = (1.0f / 240.0f) * (12.0f + v);
u1 = 1.0f - pu;
v1 = 1.0f - pv;
GXBegin((GXPrimitive)0x80, (GXVtxFmt)0, 4);
GXPosition2f32(x0, y0); GXColor1u32(0xFFFFFFFF); GXTexCoord2f32(u0, v0);
GXPosition2f32(x1, y0); GXColor1u32(0xFFFFFFFF); GXTexCoord2f32(u1, v0);
GXPosition2f32(x1, y1); GXColor1u32(0xFFFFFFFF); GXTexCoord2f32(u1, v1);
GXPosition2f32(x0, y1); GXColor1u32(0xFFFFFFFF); GXTexCoord2f32(u0, v1);
GXSetChanCtrl((GXChannelID)4, 1, (GXColorSrc)1, (GXColorSrc)1, 1, (GXDiffuseFn)2, (GXAttnFn)2);
HSD_StateInvalidate(0x7F);
}
}

C_REGION_END

/* ==== game/LampTestIndiv_Page.cpp (0x800712d8) ==== */
#pragma cplusplus on
extern "C"{
void *GetInputManager(void);
InputPlayer *InputMgr_GetPlayer(void *, int);
void DrawText(void *ctx, int x, int y, int color, float scale, const char *fmt, ...);
}
extern "C"{

extern const char lbl_806D2D94[4];
extern const char lbl_806D2DAC[3];
void *StrPcb_GetInstance(void);
void StrPcb_SetStatusBits(void *pcb, int bits, int on);
void StrPcb_ClearStatusBits(void *pcb, int bits);
int MonitorTest_Page(TestPage *, int, int);
}


extern "C"int LampTestIndiv_Page(TestPage *self, int phase, int arg)
{
InputPlayer *pl;
if (phase == 0) {
self->cursor = 2;
(((unsigned char *)(self))[0x51]) = 0;
(((unsigned char *)(self))[0x52]) = 0;
StrPcb_ClearStatusBits(StrPcb_GetInstance(), 4);
StrPcb_ClearStatusBits(StrPcb_GetInstance(), 8);
}
if (phase == 1) {
pl = InputMgr_GetPlayer(GetInputManager(), 0);
if (pl->IsPressed(0x800)) {
self->blink = 0x1F;
if (++self->cursor > 2) {
self->cursor = 0;
}
}
if (pl->IsPressed(0x1000)) {
if (self->cursor == 0) {
if ((((unsigned char *)(self))[0x51]) == 0) {
(((unsigned char *)(self))[0x51]) = 1;
StrPcb_SetStatusBits(StrPcb_GetInstance(), 4, 1);
} else {
(((unsigned char *)(self))[0x51]) = 0;
StrPcb_ClearStatusBits(StrPcb_GetInstance(), 4);
}
}
if (self->cursor == 1) {
if ((((unsigned char *)(self))[0x52]) == 0) {
(((unsigned char *)(self))[0x52]) = 1;
StrPcb_SetStatusBits(StrPcb_GetInstance(), 8, 1);
} else {
(((unsigned char *)(self))[0x52]) = 0;
StrPcb_ClearStatusBits(StrPcb_GetInstance(), 8);
}
}
if (self->cursor == 2) {
StrPcb_ClearStatusBits(StrPcb_GetInstance(), 4);
StrPcb_ClearStatusBits(StrPcb_GetInstance(), 8);
self->next = 2;
MonitorTest_Page((TestPage *)self, 0, 2);
}
}
}
if (phase == 2) {
TestPage_DrawItems(self, g_lampTestIndivItems, self->cursor + 2);
if (self->text != 0) {
if ((((unsigned char *)(self))[0x51]) == 1) {
DrawText(self->text, 0x15E, 0x78, 4, 1.0f, lbl_806D2DAC);
} else {
DrawText(self->text, 0x15E, 0x78, 7, 1.0f, lbl_806D2D94);
}
if ((((unsigned char *)(self))[0x52]) == 1) {
DrawText(self->text, 0x15E, 0x90, 4, 1.0f, lbl_806D2DAC);
} else {
DrawText(self->text, 0x15E, 0x90, 7, 1.0f, lbl_806D2D94);
}
}
}
return 1;
}


/* ==== game/SwitchTest_Page.cpp (0x800715ac) ==== */
extern "C" {
void *GetInputManager(void);
InputPlayer *InputMgr_GetPlayer(void *, int);
void DrawText(void *ctx, int x, int y, int color, float scale, const char *fmt, ...);
}
struct HandleCalib {
    unsigned char pad_0[0x34];
    int steer;
    int pos;
    int brake;
    int accel;
};
extern "C" {
extern unsigned short g_jvsOperatorBits[16];

extern const char lbl_806D2D94[4];
extern const char lbl_806D2DAC[3];
extern const char lbl_806D2DCC[3];
extern const char lbl_806D2E50[4];
extern const char lbl_806D2E54[6];
extern const char lbl_806D2E5C[4];
int MonitorTest_Page(TestPage *, int, int);
}
static inline void SwitchTest_DrawItems(TestPage *self, MenuItem *it, int sel)
{
    int i;
    for (i = 0; it->text != 0; it++, i++) {
        if (i != sel || self->blink <= 0x1E) {
            if (self->text != 0) {
                DrawText(self->text, it->x * 14, it->y * 24, 7, 1.0f, it->text);
            }
        }
    }
}


/* fakematch (permuter): propagation off and the accelerator reading kept in
 * `phase`. natural: a separate local with propagation on; that reorders the
 * register use of the three pedal readings. */
#pragma push
#pragma opt_propagation off

extern "C" int SwitchTest_Page(TestPage *self, int phase, int arg)
{
    InputPlayer *pl;
    unsigned short coin = g_jvsOperatorBits[12];
    int steer;
    int brake;
    int ac;
    if (phase == 0) {
        self->steer = ((HandleCalib *)self->data)->steer;
        self->accel = ((HandleCalib *)self->data)->accel;
        self->brake = ((HandleCalib *)self->data)->brake;
        self->lastCoin = coin;
        self->coins = 0;
        self->flash = 0;
    }
    if (phase == 1) {
        pl = InputMgr_GetPlayer(GetInputManager(), 0);
        if (coin == self->lastCoin + 1) {
            self->lastCoin = coin;
            self->coins = (self->coins + 1) % 1000;
            self->flash = 16;
        }
        if (self->flash > 0) {
            self->flash--;
        }
        if (pl->IsHeld(0x1000) && pl->IsHeld(0x800)) {
            self->next = 2;
            MonitorTest_Page((TestPage *)self, 0, 1);
        }
    }
    if (phase == 2) {
        pl = InputMgr_GetPlayer(GetInputManager(), 0);
        steer = g_jvsOperatorBits[4] - self->steer;
        phase = g_jvsOperatorBits[5] - self->accel;
        brake = g_jvsOperatorBits[6] - self->brake;
        if (phase < 0) {
            phase = 0;
        }
        if (brake < 0) {
            brake = 0;
        }
        steer = steer / 64;
        ac = phase / 64;
        brake = brake / 64;
        if (self->text != 0) {
            DrawText(self->text, 0x134, 0x48, 4, 1.0f, lbl_806D2E50);
            if (self->flash != 0) {
                DrawText(self->text, 0x15E, 0x78, 4, 1.0f, lbl_806D2DCC, self->coins);
            } else {
                DrawText(self->text, 0x15E, 0x78, 7, 1.0f, lbl_806D2DCC, self->coins);
            }
            if (pl->IsHeld(0x800)) {
                DrawText(self->text, 0x15E, 0x90, 4, 1.0f, lbl_806D2DAC);
            } else {
                DrawText(self->text, 0x15E, 0x90, 7, 1.0f, lbl_806D2D94);
            }
            if (pl->IsHeld(0x1000)) {
                DrawText(self->text, 0x15E, 0xA8, 4, 1.0f, lbl_806D2DAC);
            } else {
                DrawText(self->text, 0x15E, 0xA8, 7, 1.0f, lbl_806D2D94);
            }
            DrawText(self->text, 0x15E, 0xC0, 7, 1.0f, lbl_806D2DCC, steer);
            if (steer >= 0x180) {
                DrawText(self->text, 0x1B2, 0xC0, 2, 1.0f, (const char *)&SwitchTest_Page_rodata_80310BF4);
            }
            if (steer <= -0x180) {
                DrawText(self->text, 0x1B2, 0xC0, 2, 1.0f, lbl_806D2E54);
            }
            DrawText(self->text, 0x15E, 0xD8, 7, 1.0f, lbl_806D2DCC, ac);
            if (ac >= 0x140) {
                DrawText(self->text, 0x1B2, 0xD8, 2, 1.0f, lbl_806D2E5C);
            }
            DrawText(self->text, 0x15E, 0xF0, 7, 1.0f, lbl_806D2DCC, brake);
            if (brake >= 0x140) {
                DrawText(self->text, 0x1B2, 0xF0, 2, 1.0f, lbl_806D2E5C);
            }
            if (pl->IsHeld(0x2000)) {
                DrawText(self->text, 0x15E, 0x108, 4, 1.0f, lbl_806D2DAC);
            } else {
                DrawText(self->text, 0x15E, 0x108, 7, 1.0f, lbl_806D2D94);
            }
            if (pl->IsHeld(0x400)) {
                DrawText(self->text, 0x15E, 0x120, 4, 1.0f, lbl_806D2DAC);
            } else {
                DrawText(self->text, 0x15E, 0x120, 7, 1.0f, lbl_806D2D94);
            }
        }
        SwitchTest_DrawItems((TestPage *)self, (*(MenuItem(*)[]) & g_switchTestMenuItems), -1);
    }
    return 1;
}

#pragma pop


/* ==== game/HandleInitialize_Page.cpp (0x80071ae0) ==== */
extern "C"{
void *GetInputManager(void);
InputPlayer *InputMgr_GetPlayer(void *, int);
void DrawText(void *ctx, int x, int y, int color, float scale, const char *fmt, ...);
}
extern "C"{
extern unsigned short g_jvsOperatorBits[16];

extern const char lbl_806D2E60[6];
extern const char lbl_806D2E68[5];
void *StrPcb_GetInstance(void);
void StrPcb_BeginTimedNeutral(void *pcb);
int StrPcb_TimerTick(void *pcb);
int StrPcb_GetReceivedPosData(void *pcb);
void StrPcb_SetPositionTarget(void *pcb, short pos);
void JvsInput_SetSteeringCalibration(int raw);
void JvsInput_SetAccelCalibration(int raw);
void JvsInput_SetBrakeCalibration(int raw);
void Backup_PublishShadowCopy_Inline(void);
int SwitchTest_Page(TestPage *, int, int);
}


extern "C"int HandleInitialize_Page(TestPage *self, int phase, int arg)
{
const char *pool = lbl_8030E598;
int steer;
int accel;
int brake;
if (phase == 0) {
if (self->ready == 0) {
StrPcb_BeginTimedNeutral(StrPcb_GetInstance());
}
self->steer = g_jvsOperatorBits[4];
self->accel = g_jvsOperatorBits[5];
self->brake = g_jvsOperatorBits[6];
}
if (phase == 1) {
if (self->ready == 0) {
self->status = StrPcb_TimerTick(StrPcb_GetInstance());
if (self->status != 0) {
self->ready = 1;
}
return 1;
}
steer = g_jvsOperatorBits[4];
accel = g_jvsOperatorBits[5];
brake = g_jvsOperatorBits[6];
if (InputMgr_GetPlayer(GetInputManager(), 0)->IsPressed(0x800)) {
((HandleCalib *)self->data)->steer = steer;
self->steer = steer;
((HandleCalib *)self->data)->accel = accel;
self->accel = accel;
((HandleCalib *)self->data)->brake = brake;
self->brake = brake;
JvsInput_SetSteeringCalibration(self->steer);
JvsInput_SetAccelCalibration(self->accel);
JvsInput_SetBrakeCalibration(self->brake);
((HandleCalib *)self->data)->pos = StrPcb_GetReceivedPosData(StrPcb_GetInstance());
StrPcb_SetPositionTarget(StrPcb_GetInstance(), ((HandleCalib *)self->data)->pos);
Backup_PublishShadowCopy_Inline();
self->next = 0xC;
SwitchTest_Page(self, 0, -1);
}
}
if (phase == 2) {
if (self->ready == 0) {
if (self->blink <= 0x1E) {
DrawText(self->text, 0x7E, 0xD8, 7, 1.0f, pool + 0x2668);
}
return 1;
}
TestPage_DrawItems((TestPage *)self, g_handleInitItems, -1);
if (self->text != 0) {
int ds = g_jvsOperatorBits[4] - self->steer;
int da = g_jvsOperatorBits[5] - self->accel;
int db = g_jvsOperatorBits[6] - self->brake;
if (da < 0) {
da = 0;
}
if (db < 0) {
db = 0;
}
DrawText(self->text, 0x177, 0x60, 7, 1.0f, lbl_806D2E60, ds / 64);
DrawText(self->text, 0x177, 0x78, 7, 1.0f, lbl_806D2E68, da / 64);
DrawText(self->text, 0x177, 0x90, 7, 1.0f, lbl_806D2E68, db / 64);
DrawText(self->text, 0x2A, 0x198, 4, 1.0f, pool + 0x2680);
if (self->status == 2) {
DrawText(self->text, 0x2A, 0x138, 4, 1.0f, pool + 0x26A0);
DrawText(self->text, 0x2A, 0x150, 4, 1.0f, pool + 0x26BC);
}
}
}
return 1;
}


/* ==== game/MonitorTest_Page.cpp (0x80071e1c) ==== */
extern "C"{
void *GetInputManager(void);
InputPlayer *InputMgr_GetPlayer(void *, int);
void DrawText(void *ctx, int x, int y, int color, float scale, const char *fmt, ...);
}
extern "C"{

extern int g_bootCountdownFrames;
int UI_PageDispatcher(TestPage *self, int phase);
}
static inline unsigned char MonitorTest_IsSettled(void)
{
if (g_bootCountdownFrames == 0) {
return 1;
}
return 0;
}


extern "C"int MonitorTest_Page(TestPage *self, int phase, int arg)
{
InputPlayer *pl;
if (phase == 0) {
if (arg == -1) {
self->cursor = 4;
} else {
self->cursor = arg;
}
}
if (phase == 1) {
pl = InputMgr_GetPlayer(GetInputManager(), 0);
if (pl->IsPressed(0x800)) {
self->blink = 0x1F;
self->cursor++;
if (g_bootCountdownFrames != 0 && self->cursor == 3) {
self->cursor++;
}
if (self->cursor > 4) {
self->cursor = 0;
}
}
if (pl->IsPressed(0x1000)) {
if (self->cursor == 4) {
self->next = 0;
} else {
self->next = self->cursor + 11;
UI_PageDispatcher(self, 0);
}
}
}
if (phase == 2) {
TestPage_DrawItems(self, g_monitorTestItems, self->cursor + 1);
if (!MonitorTest_IsSettled()) {
DrawText(self->text, 0x2A, 0xA8, 3, 1.0f, lbl_80310C74, g_bootCountdownFrames / 60);
} else if (self->cursor != 3) {
DrawText(self->text, 0x2A, 0xA8, 7, 1.0f, (const char *)&MonitorTest_Page_rodata_80310C90);
} else if (self->blink <= 0x1E) {
DrawText(self->text, 0x2A, 0xA8, 7, 1.0f, (const char *)&MonitorTest_Page_rodata_80310C90);
}
}
return 1;
}


/* ==== game/GameSetting.c (0x80072074) ==== */

extern "C"{
void *GetInputManager(void);
InputPlayer *InputMgr_GetPlayer(void *, int);
void DrawText(void *ctx, int x, int y, int color, float scale, const char *fmt, ...);
}
struct GameSettings {
unsigned char pad0[0x21];
signed char cabinet;
signed char mode;
unsigned char serviceEnabled;
unsigned char serviceValue;
unsigned char vblank;
unsigned char option26;
unsigned char option27;
unsigned char pad28;
unsigned char linkOption;
unsigned char pad2A[0x1A];
unsigned char flag44;
unsigned char flag45;
};
extern "C"{

extern const char lbl_806D2D94[4], lbl_806D2DA4[6], lbl_806D2DAC[3];
extern const char lbl_806D2DCC[3], lbl_806D2E50[4], lbl_806D2E70[6];
extern const char lbl_806D2E78[5], lbl_806D2E80[4], lbl_806D2E84[5];
extern const char lbl_806D2E8C[8], lbl_806D2E94[7];
void Backup_PublishShadowCopy_Inline(void);
void PcbIdToIpAndModify(int);
unsigned char PcbSlot_IsReadyByIndex(int);
int PcbSync_CountJoinedPcbs(void);
void VBlankValue_Set(int);
void ServiceEnable_Set(int);
void ServiceValue_Set(int);
}
static inline unsigned char GameSetting_Pressed(InputPlayer *pl, int mask)
{
return pl->IsPressed(mask);
}
typedef struct TestPage TestPage;
typedef struct GameSettings GameSettings;

#pragma cplusplus off
C_REGION_BEGIN

static inline unsigned int GameSetting_Flag(unsigned int value)
{
return ((0U - value) | value) >> 31;
}




int GameSetting_Page_VariantA(TestPage *self, int phase, int arg)
{
InputPlayer *pl;
GameSettings *cs;
int joined;
const char *strings = lbl_8030E598;
if (phase == 0) self->cursor = 6;
if (phase == 1) {
pl = InputMgr_GetPlayer(GetInputManager(), 0);
if (GameSetting_Pressed(pl, 0x800)) {
self->blink = 0x1F;
if (++self->cursor > 6) self->cursor = 0;
if (((GameSettings *)self->data)->cabinet != 1 && self->cursor == 4) ++self->cursor;
}
if (((GameSettings *)self->data)->cabinet != 1 && PcbSlot_IsReadyByIndex(0)) {
((GameSettings *)self->data)->linkOption = GameSetting_Flag(PcbSlot_GetByIndex(0)->hdr.bytes.status.vsBonus);
}
if (GameSetting_Pressed(pl, 0x1000)) {
if (self->cursor == 0) {
cs = (GameSettings *)self->data;
if (++cs->cabinet > 4) ((GameSettings *)self->data)->cabinet = 1;
}
if (self->cursor == 1) {
cs = (GameSettings *)self->data;
cs->mode = (cs->mode + 1) % 3;
}
if (self->cursor == 2) {
cs = (GameSettings *)self->data;
if (cs->vblank != 0) cs->vblank = 0;
else cs->vblank = 1;
}
if (self->cursor == 3) {
cs = (GameSettings *)self->data;
if (cs->option26 != 0) cs->option26 = 0;
else cs->option26 = 1;
}
if (self->cursor == 4) {
cs = (GameSettings *)self->data;
if (cs->linkOption != 0) cs->linkOption = 0;
else cs->linkOption = 1;
}
if (self->cursor == 5) {
cs = (GameSettings *)self->data;
if (cs->flag44 != 0) {
if (cs->flag45 != 0) cs->flag45 = 0;
else {
cs->flag44 = 0;
((GameSettings *)self->data)->flag45 = 1;
}
} else cs->flag44 = 1;
}
if (self->cursor == 6) {
VBlankValue_Set(((GameSettings *)self->data)->vblank == 0);
Backup_PublishShadowCopy_Inline();
PcbIdToIpAndModify(0);
self->next = 0;
}
}
}
if (phase == 2) {
joined = PcbSync_CountJoinedPcbs();
TestPage_DrawItems(self, g_gameSettingItemsA, self->cursor + 3);
if (self->text != 0) {
DrawText(self->text, 0x16c, 0x30, 2, 1.0f, lbl_806D2DA4);
if (joined <= 1) {
DrawText(self->text, 0x150, 0x60, 7, 1.0f, lbl_806D2D94);
} else {
DrawText(self->text, 0x150, 0x60, 7, 1.0f, lbl_806D2E70, joined);
}
if (((GameSettings *)self->data)->cabinet == 1) {
DrawText(self->text, 0x15e, 0x90, 2, 1.0f, lbl_806D2DCC, ((GameSettings *)self->data)->cabinet);
} else {
DrawText(self->text, 0x15e, 0x90, 4, 1.0f, lbl_806D2DCC, ((GameSettings *)self->data)->cabinet);
}
if (((GameSettings *)self->data)->mode == 0) {
DrawText(self->text, 0x15e, 0xc0, 4, 1.0f, lbl_806D2D94);
} else if (((GameSettings *)self->data)->mode == 1) {
DrawText(self->text, 0x15e, 0xc0, 4, 1.0f, strings + 0x2708);
} else {
DrawText(self->text, 0x15e, 0xc0, 2, 1.0f, strings + 0x2714);
}
if (((GameSettings *)self->data)->vblank != 0) {
DrawText(self->text, 0x15e, 0xd8, 2, 1.0f, lbl_806D2DAC);
} else {
DrawText(self->text, 0x15e, 0xd8, 4, 1.0f, lbl_806D2D94);
}
if (((GameSettings *)self->data)->option26 != 0) {
DrawText(self->text, 0x15e, 0xf0, 4, 1.0f, lbl_806D2E78);
} else {
DrawText(self->text, 0x15e, 0xf0, 2, 1.0f, lbl_806D2E80);
}
if (((GameSettings *)self->data)->cabinet == 1) {
if (self->cursor != 4 || self->blink <= 0x1E) {
DrawText(self->text, 0x2a, 0x108, 7, 1.0f, strings + 0x2720);
}
if (((GameSettings *)self->data)->linkOption != 0) {
DrawText(self->text, 0x15e, 0x108, 4, 1.0f, lbl_806D2DAC);
} else {
DrawText(self->text, 0x15e, 0x108, 2, 1.0f, lbl_806D2D94);
}
} else {
if (((GameSettings *)self->data)->linkOption != 0) {
DrawText(self->text, 0x2a, 0x108, 3, 1.0f, strings + 0x272c);
} else {
DrawText(self->text, 0x2a, 0x108, 3, 1.0f, strings + 0x2748);
}
}
if (((GameSettings *)self->data)->flag44 != 0) {
if (((GameSettings *)self->data)->flag45 != 0) {
DrawText(self->text, 0x15e, 0x120, 2, 1.0f, strings + 0x2764);
} else {
DrawText(self->text, 0x15e, 0x120, 4, 1.0f, lbl_806D2E84);
}
} else {
DrawText(self->text, 0x15e, 0x120, 4, 1.0f, lbl_806D2E50);
}
}
}
return 1;
}








int GameSetting_Page_VariantB(TestPage *self, int phase, int arg)
{
InputPlayer *pl;
GameSettings *cs;
int joined;
const char *strings = lbl_8030E598;
if (phase == 0) self->cursor = 8;
if (phase == 1) {
pl = InputMgr_GetPlayer(GetInputManager(), 0);
if (GameSetting_Pressed(pl, 0x800)) {
self->blink = 0x1F;
if (++self->cursor > 8) self->cursor = 0;
if (((GameSettings *)self->data)->cabinet != 1 && self->cursor == 1) ++self->cursor;
if (((GameSettings *)self->data)->serviceEnabled == 0 && self->cursor == 2) ++self->cursor;
if (((GameSettings *)self->data)->cabinet != 1 && self->cursor == 6) ++self->cursor;
}
if (((GameSettings *)self->data)->cabinet != 1 && PcbSlot_IsReadyByIndex(0)) {
((GameSettings *)self->data)->serviceEnabled = GameSetting_Flag(PcbSlot_GetByIndex(0)->hdr.bytes.status.cardRw);
((GameSettings *)self->data)->linkOption = GameSetting_Flag(PcbSlot_GetByIndex(0)->hdr.bytes.status.vsBonus);
}
if (GameSetting_Pressed(pl, 0x1000)) {
if (self->cursor == 0) {
cs = (GameSettings *)self->data;
if (++cs->cabinet > 4) ((GameSettings *)self->data)->cabinet = 1;
}
if (self->cursor == 1 && ((GameSettings *)self->data)->cabinet == 1) {
cs = (GameSettings *)self->data;
if (cs->serviceEnabled != 0) cs->serviceEnabled = 0;
else cs->serviceEnabled = 1;
}
if (self->cursor == 2) {
cs = (GameSettings *)self->data;
if (cs->serviceValue != 0) cs->serviceValue = 0;
else cs->serviceValue = 1;
}
if (self->cursor == 3) {
cs = (GameSettings *)self->data;
cs->mode = (cs->mode + 1) % 3;
}
if (self->cursor == 4) {
cs = (GameSettings *)self->data;
if (cs->vblank != 0) cs->vblank = 0;
else cs->vblank = 1;
}
if (self->cursor == 5) {
cs = (GameSettings *)self->data;
if (cs->option26 != 0) cs->option26 = 0;
else cs->option26 = 1;
}
if (self->cursor == 6) {
cs = (GameSettings *)self->data;
if (cs->linkOption != 0) cs->linkOption = 0;
else cs->linkOption = 1;
}
if (self->cursor == 7) {
cs = (GameSettings *)self->data;
if (cs->flag44 != 0) {
if (cs->flag45 != 0) cs->flag45 = 0;
else {
cs->flag44 = 0;
((GameSettings *)self->data)->flag45 = 1;
}
} else cs->flag44 = 1;
}
if (self->cursor == 8) {
ServiceEnable_Set(((GameSettings *)self->data)->serviceEnabled);
ServiceValue_Set(((GameSettings *)self->data)->serviceValue == 0);
VBlankValue_Set(((GameSettings *)self->data)->vblank == 0);
Backup_PublishShadowCopy_Inline();
PcbIdToIpAndModify(0);
self->next = 0;
}
}
}
if (phase == 2) {
joined = PcbSync_CountJoinedPcbs();
TestPage_DrawItems(self, g_gameSettingItemsB, self->cursor + 3);
if (self->text != 0) {
DrawText(self->text, 0x16c, 0x30, 2, 1.0f, lbl_806D2DA4);
if (joined <= 1) {
DrawText(self->text, 0x150, 0x60, 7, 1.0f, lbl_806D2D94);
} else {
DrawText(self->text, 0x150, 0x60, 7, 1.0f, lbl_806D2E70, joined);
}
if (((GameSettings *)self->data)->cabinet == 1) {
DrawText(self->text, 0x15e, 0x90, 2, 1.0f, lbl_806D2DCC, ((GameSettings *)self->data)->cabinet);
} else {
DrawText(self->text, 0x15e, 0x90, 4, 1.0f, lbl_806D2DCC, ((GameSettings *)self->data)->cabinet);
}
if (((GameSettings *)self->data)->cabinet == 1) {
if (self->cursor != 1 || self->blink <= 0x1E) {
DrawText(self->text, 0x2a, 0xc0, 7, 1.0f, strings + 0x2770);
}
if (((GameSettings *)self->data)->serviceEnabled != 0) {
DrawText(self->text, 0x15e, 0xc0, 2, 1.0f, strings + 0x277c);
} else {
DrawText(self->text, 0x15e, 0xc0, 4, 1.0f, strings + 0x2788);
}
} else {
if (((GameSettings *)self->data)->serviceEnabled != 0) {
DrawText(self->text, 0x2a, 0xc0, 3, 1.0f, strings + 0x2798);
} else {
DrawText(self->text, 0x2a, 0xc0, 3, 1.0f, strings + 0x27b8);
}
}
if (((GameSettings *)self->data)->serviceEnabled == 1) {
if (self->cursor != 2 || self->blink <= 0x1E) {
DrawText(self->text, 0x2a, 0xd8, 7, 1.0f, strings + 0x27dc);
}
if (((GameSettings *)self->data)->serviceValue != 0) {
DrawText(self->text, 0x15e, 0xd8, 2, 1.0f, lbl_806D2DAC);
} else {
DrawText(self->text, 0x15e, 0xd8, 4, 1.0f, lbl_806D2D94);
}
} else {
if (((GameSettings *)self->data)->serviceValue != 0) {
DrawText(self->text, 0x2a, 0xd8, 3, 1.0f, strings + 0x27e8);
} else {
DrawText(self->text, 0x2a, 0xd8, 3, 1.0f, strings + 0x2804);
}
}
if (((GameSettings *)self->data)->mode == 0) {
DrawText(self->text, 0x15e, 0xf0, 4, 1.0f, lbl_806D2D94);
} else if (((GameSettings *)self->data)->mode == 1) {
DrawText(self->text, 0x15e, 0xf0, 4, 1.0f, strings + 0x2708);
} else {
DrawText(self->text, 0x15e, 0xf0, 2, 1.0f, strings + 0x2714);
}
if (((GameSettings *)self->data)->vblank != 0) {
DrawText(self->text, 0x15e, 0x108, 2, 1.0f, lbl_806D2DAC);
} else {
DrawText(self->text, 0x15e, 0x108, 4, 1.0f, lbl_806D2D94);
}
if (((GameSettings *)self->data)->option26 != 0) {
DrawText(self->text, 0x15e, 0x120, 2, 1.0f, lbl_806D2E78);
} else {
DrawText(self->text, 0x15e, 0x120, 4, 1.0f, lbl_806D2E80);
}
if (((GameSettings *)self->data)->cabinet == 1) {
if (self->cursor != 6 || self->blink <= 0x1E) {
DrawText(self->text, 0x2a, 0x138, 7, 1.0f, strings + 0x2720);
}
if (((GameSettings *)self->data)->linkOption != 0) {
DrawText(self->text, 0x15e, 0x138, 4, 1.0f, lbl_806D2DAC);
} else {
DrawText(self->text, 0x15e, 0x138, 2, 1.0f, lbl_806D2D94);
}
} else {
if (((GameSettings *)self->data)->linkOption != 0) {
DrawText(self->text, 0x2a, 0x138, 3, 1.0f, strings + 0x272c);
} else {
DrawText(self->text, 0x2a, 0x138, 3, 1.0f, strings + 0x2748);
}
}
if (((GameSettings *)self->data)->flag44 != 0) {
if (((GameSettings *)self->data)->flag45 != 0) {
DrawText(self->text, 0x15e, 0x150, 2, 1.0f, strings + 0x2764);
} else {
DrawText(self->text, 0x15e, 0x150, 4, 1.0f, lbl_806D2E84);
}
} else {
DrawText(self->text, 0x15e, 0x150, 4, 1.0f, lbl_806D2E50);
}
}
}
return 1;
}








int GameSetting_Page(TestPage *self, int phase, int arg)
{
InputPlayer *pl;
GameSettings *cs;
int joined;
const char *strings = lbl_8030E598;
if (phase == 0) self->cursor = 7;
if (phase == 1) {
pl = InputMgr_GetPlayer(GetInputManager(), 0);
if (GameSetting_Pressed(pl, 0x800)) {
self->blink = 0x1F;
if (++self->cursor > 7) self->cursor = 0;
if (((GameSettings *)self->data)->cabinet != 1 && self->cursor == 5) ++self->cursor;
}
if (((GameSettings *)self->data)->cabinet != 1 && PcbSlot_IsReadyByIndex(0)) {
((GameSettings *)self->data)->serviceEnabled = GameSetting_Flag(PcbSlot_GetByIndex(0)->hdr.bytes.status.cardRw);
((GameSettings *)self->data)->linkOption = GameSetting_Flag(PcbSlot_GetByIndex(0)->hdr.bytes.status.vsBonus);
}
if (GameSetting_Pressed(pl, 0x1000)) {
if (self->cursor == 0) {
cs = (GameSettings *)self->data;
if (++cs->cabinet > 4) ((GameSettings *)self->data)->cabinet = 1;
}
if (self->cursor == 1) {
cs = (GameSettings *)self->data;
if (cs->serviceValue != 0) cs->serviceValue = 0;
else cs->serviceValue = 1;
}
if (self->cursor == 2) {
cs = (GameSettings *)self->data;
cs->mode = (cs->mode + 1) % 3;
}
if (self->cursor == 3) {
cs = (GameSettings *)self->data;
if (cs->vblank != 0) cs->vblank = 0;
else cs->vblank = 1;
}
if (self->cursor == 4) {
cs = (GameSettings *)self->data;
if (cs->option27 != 0) cs->option27 = 0;
else cs->option27 = 1;
}
if (self->cursor == 5) {
cs = (GameSettings *)self->data;
if (cs->linkOption != 0) cs->linkOption = 0;
else cs->linkOption = 1;
}
if (self->cursor == 6) {
cs = (GameSettings *)self->data;
if (cs->flag44 != 0) {
if (cs->flag45 != 0) cs->flag45 = 0;
else {
cs->flag44 = 0;
((GameSettings *)self->data)->flag45 = 1;
}
} else cs->flag44 = 1;
}
if (self->cursor == 7) {
ServiceEnable_Set(((GameSettings *)self->data)->serviceEnabled);
ServiceValue_Set(((GameSettings *)self->data)->serviceValue == 0);
VBlankValue_Set(((GameSettings *)self->data)->vblank == 0);
Backup_PublishShadowCopy_Inline();
PcbIdToIpAndModify(0);
self->next = 0;
}
}
}
if (phase == 2) {
joined = PcbSync_CountJoinedPcbs();
TestPage_DrawItems(self, g_gameSettingItems, self->cursor + 3);
if (self->text != 0) {
DrawText(self->text, 0x16c, 0x30, 2, 1.0f, lbl_806D2DA4);
if (joined <= 1) {
DrawText(self->text, 0x150, 0x60, 7, 1.0f, lbl_806D2D94);
} else {
DrawText(self->text, 0x150, 0x60, 7, 1.0f, lbl_806D2E70, joined);
}
if (((GameSettings *)self->data)->cabinet == 1) {
DrawText(self->text, 0x15e, 0x90, 2, 1.0f, lbl_806D2DCC, ((GameSettings *)self->data)->cabinet);
} else {
DrawText(self->text, 0x15e, 0x90, 4, 1.0f, lbl_806D2DCC, ((GameSettings *)self->data)->cabinet);
}
if (((GameSettings *)self->data)->serviceEnabled == 1) {
if (self->cursor != 1 || self->blink <= 0x1E) {
DrawText(self->text, 0x2a, 0xc0, 7, 1.0f, strings + 0x27dc);
}
if (((GameSettings *)self->data)->serviceValue != 0) {
DrawText(self->text, 0x15e, 0xc0, 2, 1.0f, lbl_806D2DAC);
} else {
DrawText(self->text, 0x15e, 0xc0, 4, 1.0f, lbl_806D2D94);
}
} else {
if (((GameSettings *)self->data)->serviceValue != 0) {
DrawText(self->text, 0x2a, 0xc0, 3, 1.0f, strings + 0x27e8);
} else {
DrawText(self->text, 0x2a, 0xc0, 3, 1.0f, strings + 0x2804);
}
}
if (((GameSettings *)self->data)->mode == 0) {
DrawText(self->text, 0x15e, 0xd8, 4, 1.0f, lbl_806D2D94);
} else if (((GameSettings *)self->data)->mode == 1) {
DrawText(self->text, 0x15e, 0xd8, 4, 1.0f, strings + 0x2708);
} else {
DrawText(self->text, 0x15e, 0xd8, 2, 1.0f, strings + 0x2714);
}
if (((GameSettings *)self->data)->vblank != 0) {
DrawText(self->text, 0x15e, 0xf0, 2, 1.0f, lbl_806D2DAC);
} else {
DrawText(self->text, 0x15e, 0xf0, 4, 1.0f, lbl_806D2D94);
}
if (((GameSettings *)self->data)->option27 != 0) {
DrawText(self->text, 0x15e, 0x108, 2, 1.0f, lbl_806D2E8C);
} else {
DrawText(self->text, 0x15e, 0x108, 4, 1.0f, lbl_806D2E94);
}
if (((GameSettings *)self->data)->cabinet == 1) {
if (self->cursor != 5 || self->blink <= 0x1E) {
DrawText(self->text, 0x2a, 0x120, 7, 1.0f, strings + 0x2720);
}
if (((GameSettings *)self->data)->linkOption != 0) {
DrawText(self->text, 0x15e, 0x120, 4, 1.0f, lbl_806D2DAC);
} else {
DrawText(self->text, 0x15e, 0x120, 2, 1.0f, lbl_806D2D94);
}
} else {
if (((GameSettings *)self->data)->linkOption != 0) {
DrawText(self->text, 0x2a, 0x120, 3, 1.0f, strings + 0x272c);
} else {
DrawText(self->text, 0x2a, 0x120, 3, 1.0f, strings + 0x2748);
}
}
if (((GameSettings *)self->data)->flag44 != 0) {
if (((GameSettings *)self->data)->flag45 != 0) {
DrawText(self->text, 0x15e, 0x138, 2, 1.0f, strings + 0x2764);
} else {
DrawText(self->text, 0x15e, 0x138, 4, 1.0f, lbl_806D2E84);
}
} else {
DrawText(self->text, 0x15e, 0x138, 4, 1.0f, lbl_806D2E50);
}
}
}
return 1;
}



C_REGION_END

/* ==== game/GameTestTopMenu_Page.cpp (0x80073878) ==== */
#pragma cplusplus on
extern "C"{
void *GetInputManager(void);
InputPlayer *InputMgr_GetPlayer(void *, int);
void DrawText(void *ctx, int x, int y, int color, float scale, const char *fmt, ...);
}
extern "C"{


extern const float lbl_806D2D44;
void Game_Shutdown(void);
int UI_PageDispatcher(TestPage *, int);
static inline void DrawStandardItems(TestPage *self, MenuItem *items)
{
int i;
int selected = self->pageCursor + 2;
for (i = 0; items[i].text != 0; i++) {
if (i == selected && self->blink > 30) {
continue;
}
int color = 7;
if (i == 6 && (((unsigned char *)self->data)[0x23] == 0 || ((unsigned char *)self->data)[0x24] == 0)) {
color = 8;
}
if (self->text != 0) {
DrawText(self->text, items[i].x * 14, items[i].y * 24,
(unsigned char)color, lbl_806D2D44, items[i].text);
}
}
}
int GameTestTopMenu_Page(TestPage *self, int mode, int arg)
{
InputPlayer *player;
int selected;
if (mode == 1) {
player = InputMgr_GetPlayer(GetInputManager(), 0);
if (player->IsPressed(0x800)) {
signed char coinA = (signed char)((unsigned char *)self->data)[0x23];
signed char coinB = (signed char)((unsigned char *)self->data)[0x24];
self->blink = 0x1F;
if (++self->pageCursor > 10) {
self->pageCursor = 0;
}
if (self->variant == 2 && self->pageCursor == 4) {
self->pageCursor = 7;
}
if (coinA == 0 && self->pageCursor == 4) {
self->pageCursor = 5;
}
if (coinB == 0 && self->pageCursor == 4) {
self->pageCursor = 5;
}
}
if (player->IsPressed(0x1000)) {
if (self->pageCursor == 10) {
Game_Shutdown();
return 0;
}
self->next = self->pageCursor + 1;
self->cursor = 0;
UI_PageDispatcher(self, 0);
}
}
if (mode == 2) {
if (self->variant == 2) {
selected = self->pageCursor;
if (selected > 4) {
selected -= 3;
}
TestPage_DrawItems((TestPage *)self, g_gameTestItemsV2, selected + 2);
} else {
DrawStandardItems(self, g_gameTestItems);
}
}
return 1;
}
}

/* ==== game/ServiceMenu_Page.c (0x80073b00) ==== */
#include "game/types/clJobRunner.h"
extern "C"{
int UI_PageDispatcher(TestPage *, int);
extern void DisplayContext_Flush(void *ctx);
extern void OperationClock_Commit(void);
extern void Sprite_Destroy(void *sprite, int flag);
extern void SpriteSystem_End(int);
extern void SpriteSystem_EnsureInit(void);
extern void ReleaseResource(int resId);
extern void DisplayContext_Dtor(void *ctx, int flag);
extern void PcbComm_Shutdown(void);
extern void FreeMediaBuffers(void);
extern void InitGlobalTimer(void);
extern void PCBComm_Init(void);
extern void ClSound_StopAll(void);
extern void clStream_StopAll(void);
extern void Frame_SetClearColor(int, int, int, int);
extern int isJapanese(void);
extern unsigned int AmJvs_GetBaseStatus(void);
extern void PreloadResource(int resId);
extern void Backup_PublishShadowCopy_Inline(void);
extern void *StrPcb_GetInstance(void);
extern void StrPcb_ResetCommands_NeutralDefault(void *self);
extern void SpriteSystem_Begin(void);

extern char g_backupData[0x2A];
extern void *g_testModeSprite;
extern unsigned char g_testModeActive;
extern float lbl_806D2E24;
extern float lbl_806D2E9C;
}
#include "game/types/DisplayContext.h"
#include "game/types/Sprite.h"
struct InputState {
virtual void vShutdown(int mode);
};
/* The page handlers see this object as TestPage (above); the fields from
 * 0x1C on take the names they have there. */
class clTestMode : public clJobRunner {
public:
int isJapaneseFlag;
int blinkTimer;
int clockTimer;
int pageId;
int pageState;
int subCursor;
int sub;
char pad_0x20[0x34 - 0x20];
int cabinetType;
int state;
char pad_0x3C[0x50 - 0x3C];
unsigned char openedByExtra;
char pad_0x51[0x5C - 0x51];
unsigned char ready;
char pad_0x5D[0x270 - 0x5D];
DisplayContext *displayCtx;
void *cfg;
char pad_0x278[0x288 - 0x278];
int status;
clTestMode(int pageId);
virtual int Update();
virtual void Draw();
virtual ~clTestMode();
};
extern "C"{
extern DisplayContext *g_displayContext;
extern InputState *g_pInputState;
}


/* clTestMode: the service menu (TEST button), RTTI "clTestMode : clJobRunner".
 * The compiler emits its base list and table after the unit's jump tables;
 * tools/data_order.json moves them in front, as in the target (FAKEMATCH). */
void clTestMode::Draw() {
UI_PageDispatcher((TestPage *)this, 2);
DisplayContext_Flush(this->displayCtx);
}
int clTestMode::Update() {
int t;
t = this->clockTimer + 1;
this->clockTimer = t;
if (t >= 0x258) {
OperationClock_Commit();
this->clockTimer = 0;
}
UI_PageDispatcher((TestPage *)this, 1);
this->blinkTimer = this->blinkTimer + 1;
if (this->blinkTimer > 0x32) {
this->blinkTimer = 0;
}
return -2;
}
clTestMode::~clTestMode() {
void *ctx;
Sprite_Destroy(g_testModeSprite, 1);
g_testModeSprite = 0;
SpriteSystem_End(0);
SpriteSystem_EnsureInit();
OperationClock_Commit();
if (this->openedByExtra == 0) {
ReleaseResource(0x55C);
}
ctx = g_displayContext;
if (ctx == 0) {
DisplayContext_Dtor(ctx, 1);
g_displayContext = 0;
}
PcbComm_Shutdown();
FreeMediaBuffers();
}
clTestMode::clTestMode(int pageId_) {
Sprite *spr;
g_testModeActive = 1;
InitGlobalTimer();
PCBComm_Init();
ClSound_StopAll();
clStream_StopAll();
Frame_SetClearColor(0, 0, 0, 0);
this->isJapaneseFlag = isJapanese();
if (g_displayContext == 0) {
g_displayContext = new DisplayContext;
}
this->displayCtx = g_displayContext;
this->blinkTimer = 0;
this->clockTimer = 0;
this->subCursor = 0;
this->sub = 0;
this->cfg = g_backupData;
this->cabinetType = g_backupData[0x20];
this->state = -2;
this->ready = 0;
this->status = 1;
if ((~AmJvs_GetBaseStatus() & 1) != 0) {
this->ready = 1;
}
if (pageId_ == -1) {
this->pageState = 10;
this->pageId = 0;
this->openedByExtra = 0;
PreloadResource(0x55C);
} else {
this->pageState = 1;
this->pageId = pageId_;
this->openedByExtra = 1;
UI_PageDispatcher((TestPage *)this, 0);
Backup_PublishShadowCopy_Inline();
if (g_pInputState) {
g_pInputState->vShutdown(1);
}
g_pInputState = 0;
StrPcb_ResetCommands_NeutralDefault(StrPcb_GetInstance());
}
SpriteSystem_EnsureInit();
SpriteSystem_Begin();
spr = new Sprite(0x1AE, 1, lbl_806D2E24, lbl_806D2E9C);
g_testModeSprite = spr;
}


