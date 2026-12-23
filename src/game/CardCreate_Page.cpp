#include "game/clstream/ClStream.h"
#include "game/sprite/Sprite.h"
#include "game/types/bitfields.h"
/* 13 TUs merged by tools/merge_tus.py, .text 0x800668fc..0x8006b32c; CardRW_ErrorDisplay
 * (0x80066350) joined in front 12-22: it reads this file's .rodata block and
 * its 1.0f (0x806D2D44) from the same .sdata2 pool, which the file owns
 * (0x806D2C70..0x806D2EA0, all literals). The functions are at the end of the
 * file, last to first (see there).
 * Each section is the preprocessed original TU with its names suffixed _pN
 * (tools/extab_user_renames.json maps the symbols back). */
/* ==== pool (tools/data2c.py) ==== */
#include "game/types/TestPage.h"
#include "game/types/PlayerData.h"
#include "game/types/BackupData.h"
#include "game/types/PcbLinkSlot.h"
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
static const char * s_cardCreateCc0Names[3] = {
    "Non",
    "50cc",
    (const char *)&lbl_8030E598,
};
static const char * s_cardCreateCc1Names[3] = {
    "Non",
    "100cc",
    "100cc URA",
};
static const char * s_cardCreateCc2Names[3] = {
    "Non",
    "150cc",
    "150cc URA",
};
/* Option labels of the card-create debug page (.sdata). */
const char *g_cardCreateUsedNames[2] = { "50", "1" };
const char *g_cardCreateGoldNames[2] = { "take RANDOM", "take GOLD" };
const char *g_cardCreateLocTestNames[2] = { "MASTER", "LOCATION TEST" };
static const char * s_cardCreateCharacterNames[13] = {
    "MARIO",
    "LUIGI",
    "WARIO",
    "PEACH",
    "BOWSER",
    "TOAD",
    "DONKEY KONG",
    "YOSHI",
    "PAC-MAN",
    "Ms.PAC-MAN",
    "BLINKY",
    "WALUIGI",
    "MAMETCH",
};
const char *g_cardCreateItemModeNames[2] = { "Take Standard", "Take All" };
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
    {3, 1, "               GAME TEST        "},
    {3, 2, "                 MENU           "},
    {3, 4, "GAME OPTIONS                    "},
    {3, 5, "I/O TEST                        "},
    {3, 6, "MONITOR TEST                    "},
    {3, 7, "SOUND SETTING                   "},
    {3, 8, "CARD TEST                       "},
    {3, 9, "CARD COST SETTING               "},
    {3, 10, "CLOSE SETTING                   "},
    {3, 11, "BOOK KEEPING                    "},
    {3, 12, "DATA CLEAR                      "},
    {3, 13, "OTHERS                          "},
    {3, 15, "EXIT                            "},
    {3, 17, "      SELECT WITH SERVICE BUTTON"},
    {3, 18, "        AND PRESS TEST BUTTON   "},
    {0, 0, 0},
};
struct MenuItem g_gameTestItemsV2[13] = {
    {3, 1, "               GAME TEST        "},
    {3, 2, "                 MENU           "},
    {3, 4, "GAME OPTIONS                    "},
    {3, 5, "I/O TEST                        "},
    {3, 6, "MONITOR TEST                    "},
    {3, 7, "SOUND SETTING                   "},
    {3, 8, "BOOK KEEPING                    "},
    {3, 9, "DATA CLEAR                      "},
    {3, 10, "OTHERS                          "},
    {3, 12, "EXIT                            "},
    {3, 17, "      SELECT WITH SERVICE BUTTON"},
    {3, 18, "        AND PRESS TEST BUTTON   "},
    {0, 0, 0},
};
struct MenuItem g_gameSettingItems[29] = {
    {3, 1, "              GAME OPTIONS      "},
    {3, 2, "           [DEFAULT IN      ]   "},
    {3, 4, "              LINK :            "},
    {3, 6, "PCB ID                          "},
    {3, 8, "                                "},
    {3, 9, "STEERING POWER                  "},
    {3, 10, "CAMERA                          "},
    {3, 11, "COIN                            "},
    {3, 12, "                                "},
    {3, 13, "ITEM BUTTON                     "},
    {3, 16, "EXIT                            "},
    {3, 17, "      SELECT WITH SERVICE BUTTON"},
    {3, 18, "        AND PRESS TEST BUTTON   "},
    {0, 0, 0},
    {3, 1, "              GAME OPTIONS      "},
    {3, 2, "           [DEFAULT IN      ]   "},
    {3, 4, "              LINK :            "},
    {3, 6, "PCB ID                          "},
    {3, 8, "                                "},
    {3, 9, "STEERING POWER                  "},
    {3, 10, "CAMERA                          "},
    {3, 11, "COIN                            "},
    {3, 12, "                                "},
    {3, 13, "ITEM BUTTON                     "},
    {2, 15, "*DEBUG DISPLAY                   "},
    {3, 16, "EXIT                            "},
    {3, 17, "      SELECT WITH SERVICE BUTTON"},
    {3, 18, "        AND PRESS TEST BUTTON   "},
    {0, 0, 0},
};
struct MenuItem g_gameSettingItemsB[31] = {
    {3, 1, "              GAME OPTIONS      "},
    {3, 2, "           [DEFAULT IN      ]   "},
    {3, 4, "              LINK :            "},
    {3, 6, "PCB ID                          "},
    {3, 8, "                                "},
    {3, 9, "                                "},
    {3, 10, "STEERING POWER                  "},
    {3, 11, "CAMERA                          "},
    {3, 12, "SPEEDOMETER                     "},
    {3, 13, "                                "},
    {3, 14, "ITEM BUTTON                     "},
    {3, 16, "EXIT                            "},
    {3, 17, "      SELECT WITH SERVICE BUTTON"},
    {3, 18, "        AND PRESS TEST BUTTON   "},
    {0, 0, 0},
    {3, 1, "              GAME OPTIONS      "},
    {3, 2, "           [DEFAULT IN      ]   "},
    {3, 4, "              LINK :            "},
    {3, 6, "PCB ID                          "},
    {3, 8, "                                "},
    {3, 9, "                                "},
    {3, 10, "STEERING POWER                  "},
    {3, 11, "CAMERA                          "},
    {3, 12, "SPEEDOMETER                     "},
    {3, 13, "                                "},
    {3, 14, "ITEM BUTTON                     "},
    {2, 15, "*DEBUG DISPLAY                   "},
    {3, 16, "EXIT                            "},
    {3, 17, "      SELECT WITH SERVICE BUTTON"},
    {3, 18, "        AND PRESS TEST BUTTON   "},
    {0, 0, 0},
};
struct MenuItem g_gameSettingItemsA[27] = {
    {3, 1, "              GAME OPTIONS      "},
    {3, 2, "           [DEFAULT IN      ]   "},
    {3, 4, "              LINK :            "},
    {3, 6, "PCB ID                          "},
    {3, 8, "STEERING POWER                  "},
    {3, 9, "CAMERA                          "},
    {3, 10, "SPEEDOMETER                     "},
    {3, 11, "                                "},
    {3, 12, "ITEM BUTTON                     "},
    {3, 16, "EXIT                            "},
    {3, 17, "      SELECT WITH SERVICE BUTTON"},
    {3, 18, "        AND PRESS TEST BUTTON   "},
    {0, 0, 0},
    {3, 1, "              GAME OPTIONS      "},
    {3, 2, "           [DEFAULT IN      ]   "},
    {3, 4, "              LINK :            "},
    {3, 6, "PCB ID                          "},
    {3, 8, "STEERING POWER                  "},
    {3, 9, "CAMERA                          "},
    {3, 10, "SPEEDOMETER                     "},
    {3, 11, "                                "},
    {3, 12, "ITEM BUTTON                     "},
    {2, 15, "*DEBUG DISPLAY                   "},
    {3, 16, "EXIT                            "},
    {3, 17, "      SELECT WITH SERVICE BUTTON"},
    {3, 18, "        AND PRESS TEST BUTTON   "},
    {0, 0, 0},
};
struct MenuItem g_monitorTestItems[9] = {
    {3, 1, "               I/O TEST         "},
    {3, 4, "GO TO [I/F] INITIALIZE          "},
    {3, 5, "SWITCH TEST                     "},
    {3, 6, "LAMP TEST                       "},
    {3, 7, "                                "},
    {3, 9, "EXIT                            "},
    {3, 17, "      SELECT WITH SERVICE BUTTON"},
    {3, 18, "        AND PRESS TEST BUTTON   "},
    {0, 0, 0},
};
struct MenuItem g_handleInitItems[8] = {
    {3, 1, "               I/O TEST         "},
    {3, 2, "            I/F INITIALIZE      "},
    {3, 4, "         STEERING               "},
    {3, 5, "         GAS                    "},
    {3, 6, "         BRAKE                  "},
    {3, 10, "      KEEP HANDLEBAR CENTER AND "},
    {2, 11, "PRESS SERVICE BUTTON TO STORE THE RESULT"},
    {0, 0, 0},
};
void *g_switchTestMenuItems[45] = {
    (void *)0x3,
    (void *)0x1,
    (void *)"               I/O TEST         ",
    (void *)0x3,
    (void *)0x2,
    (void *)"              SWITCH TEST       ",
    (void *)0x3,
    (void *)0x3,
    (void *)"               [ON:   ]         ",
    (void *)0x3,
    (void *)0x5,
    (void *)"COIN                            ",
    (void *)0x3,
    (void *)0x6,
    (void *)"SERVICE                         ",
    (void *)0x3,
    (void *)0x7,
    (void *)"TEST                            ",
    (void *)0x3,
    (void *)0x8,
    (void *)"STEERING                        ",
    (void *)0x3,
    (void *)0x9,
    (void *)"GAS                             ",
    (void *)0x3,
    (void *)0xA,
    (void *)"BRAKE                           ",
    (void *)0x3,
    (void *)0xB,
    (void *)"ITEM BUTTON                     ",
    (void *)0x3,
    (void *)0xC,
    (void *)"CANCEL BUTTON                   ",
    (void *)0x3,
    (void *)0x10,
    (void *)"      HOLD SERVICE BUTTON ON AND",
    (void *)0x3,
    (void *)0x11,
    (void *)"          PRESS TEST BUTTON     ",
    (void *)0x3,
    (void *)0x12,
    (void *)"               TO EXIT          ",
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
struct MenuItem g_lampTestIndivItems[8] = {
    {3, 1, "               I/O TEST         "},
    {3, 2, "               LAMP TEST        "},
    {3, 5, "ITEM BUTTON                     "},
    {3, 6, "CANCEL BUTTON                   "},
    {3, 8, "EXIT                            "},
    {3, 17, "      SELECT WITH SERVICE BUTTON"},
    {3, 18, "        AND PRESS TEST BUTTON   "},
    {0, 0, 0},
};
struct MenuItem g_cameraTestItems[6] = {
    {3, 1, "I/O TEST         "},
    {3, 2, "CAMERA CHECK       "},
    {3, 12, "  TAKE A PHOTO AND RELEASE:ITEM BUTTON"},
    {3, 17, "      SELECT WITH SERVICE BUTTON"},
    {3, 18, "        AND PRESS TEST BUTTON   "},
    {0, 0, 0},
};
struct MenuItem g_lampTestItems[9] = {
    {3, 1, "              MONITOR TEST      "},
    {3, 3, "GRADATION PATTERN               "},
    {3, 4, "CROSSHATCH PATTERN              "},
    {3, 5, "VIEW ANGLE ADJUST               "},
    {3, 6, "FULL WHITE                      "},
    {3, 8, "EXIT                            "},
    {3, 17, "      SELECT WITH SERVICE BUTTON"},
    {3, 18, "        AND PRESS TEST BUTTON   "},
    {0, 0, 0},
};
struct MenuItem g_speakerTestItems[13] = {
    {3, 1, "             SOUND SETTING      "},
    {3, 2, "           [DEFAULT IN      ]   "},
    {3, 4, "          GAME    (0- 15)       "},
    {3, 5, "          ATTRACT (0- 15)       "},
    {3, 6, "                                "},
    {3, 7, "                                "},
    {3, 8, "                                "},
    {3, 9, "                                "},
    {3, 11, "                                "},
    {3, 15, "EXIT                            "},
    {3, 17, "      SELECT WITH SERVICE BUTTON"},
    {3, 18, "        AND PRESS TEST BUTTON   "},
    {0, 0, 0},
};
struct MenuItem g_cardRwTopItems[30] = {
    {3, 1, "               CARD TEST        "},
    {3, 3, "CLEANING                        "},
    {3, 4, "READ/WRITE TEST                 "},
    {3, 5, "CARD DISPENSER TEST             "},
    {3, 6, "PRINT TEST                      "},
    {3, 7, "CHECK CARD DATA                 "},
    {3, 8, "TRANSFER CARD DATA              "},
    {3, 9, "RESTORE CARD DATA               "},
    {3, 10, "RESTORE CARD PRINT              "},
    {3, 11, "INITIALIZE                      "},
    {3, 13, "EXIT                            "},
    {3, 17, "      SELECT WITH SERVICE BUTTON"},
    {3, 18, "        AND PRESS TEST BUTTON   "},
    {0, 0, 0},
    {3, 1, "               CARD TEST        "},
    {3, 3, "CLEANING                        "},
    {3, 4, "READ/WRITE TEST                 "},
    {3, 5, "CARD DISPENSER TEST             "},
    {3, 6, "PRINT TEST                      "},
    {3, 7, "CHECK CARD DATA                 "},
    {3, 8, "TRANSFER CARD DATA              "},
    {3, 9, "RESTORE CARD DATA               "},
    {3, 10, "RESTORE CARD PRINT              "},
    {3, 11, "INITIALIZE                      "},
    {3, 12, "RENEW                           "},
    {3, 13, "DEBUG CARD                      "},
    {3, 15, "EXIT                            "},
    {3, 17, "      SELECT WITH SERVICE BUTTON"},
    {3, 18, "        AND PRESS TEST BUTTON   "},
    {0, 0, 0},
};
struct MenuItem g_cleaningTestItems[8] = {
    {3, 1, "               CARD TEST        "},
    {3, 2, "               CLEANING         "},
    {3, 3, "    RPS:                        "},
    {3, 5, "CLEANING START                  "},
    {3, 15, "EXIT                            "},
    {3, 17, "      SELECT WITH SERVICE BUTTON"},
    {3, 18, "        AND PRESS TEST BUTTON   "},
    {0, 0, 0},
};
struct MenuItem g_readWriteTestItems[8] = {
    {3, 1, "               CARD TEST        "},
    {3, 2, "            READ/WRITE TEST     "},
    {3, 3, "    RPS:                        "},
    {3, 5, "TEST START                      "},
    {3, 15, "EXIT                            "},
    {3, 17, "      SELECT WITH SERVICE BUTTON"},
    {3, 18, "        AND PRESS TEST BUTTON   "},
    {0, 0, 0},
};
struct MenuItem g_dispenseTestItems[8] = {
    {3, 1, "               CARD TEST        "},
    {3, 2, "          CARD DISPENSER TEST   "},
    {3, 3, "    RPS:                        "},
    {3, 5, "TEST START                      "},
    {3, 15, "EXIT                            "},
    {3, 17, "      SELECT WITH SERVICE BUTTON"},
    {3, 18, "        AND PRESS TEST BUTTON   "},
    {0, 0, 0},
};
struct MenuItem g_printTestItems[8] = {
    {3, 1, "               CARD TEST        "},
    {3, 2, "              PRINT TEST        "},
    {3, 3, "    RPS:                        "},
    {3, 5, "PRINT START                     "},
    {3, 15, "EXIT                            "},
    {3, 17, "      SELECT WITH SERVICE BUTTON"},
    {3, 18, "        AND PRESS TEST BUTTON   "},
    {0, 0, 0},
};
struct MenuItem g_cardDataCheckItems[8] = {
    {3, 1, "               CARD TEST        "},
    {3, 2, "            CHECK CARD DATA     "},
    {3, 3, "    RPS:                        "},
    {3, 5, "CHECK START                     "},
    {3, 15, "EXIT                            "},
    {3, 17, "      SELECT WITH SERVICE BUTTON"},
    {3, 18, "        AND PRESS TEST BUTTON   "},
    {0, 0, 0},
};
struct MenuItem g_cardDataTransferItems[8] = {
    {3, 1, "               CARD TEST        "},
    {3, 2, "          TRANSFER CARD DATA    "},
    {3, 3, "    RPS:                        "},
    {3, 7, "TRANSFER START                  "},
    {3, 15, "EXIT                            "},
    {3, 17, "      SELECT WITH SERVICE BUTTON"},
    {3, 18, "        AND PRESS TEST BUTTON   "},
    {0, 0, 0},
};
struct MenuItem g_dataRepairItems[9] = {
    {3, 1, "               CARD TEST        "},
    {3, 2, "           RESTORE CARD DATA    "},
    {3, 3, "    RPS:                        "},
    {3, 4, " BACK UP DATA:                  "},
    {3, 5, "RESTORE START                   "},
    {3, 15, "EXIT                            "},
    {3, 17, "      SELECT WITH SERVICE BUTTON"},
    {3, 18, "        AND PRESS TEST BUTTON   "},
    {0, 0, 0},
};
struct MenuItem g_reprintItems[8] = {
    {3, 1, "               CARD TEST        "},
    {3, 2, "          RESTORE CARD PRINT    "},
    {3, 3, "    RPS:                        "},
    {3, 5, "RESTORE START                   "},
    {3, 15, "EXIT                            "},
    {3, 17, "      SELECT WITH SERVICE BUTTON"},
    {3, 18, "        AND PRESS TEST BUTTON   "},
    {0, 0, 0},
};
struct MenuItem g_cardRwInitItems[8] = {
    {3, 1, "               CARD TEST        "},
    {3, 2, "              INITIALIZE        "},
    {3, 3, "    RPS:                        "},
    {3, 5, "INITIALIZE START                "},
    {3, 15, "EXIT                            "},
    {3, 17, "      SELECT WITH SERVICE BUTTON"},
    {3, 18, "        AND PRESS TEST BUTTON   "},
    {0, 0, 0},
};
struct MenuItem g_renewItems[8] = {
    {3, 1, "               CARD TEST        "},
    {3, 2, "                 RENEW          "},
    {3, 3, "    RPS:                        "},
    {3, 7, "RENEW START                     "},
    {3, 15, "EXIT                            "},
    {3, 17, "      SELECT WITH SERVICE BUTTON"},
    {3, 18, "        AND PRESS TEST BUTTON   "},
    {0, 0, 0},
};
struct MenuItem g_cabinetSettingItems[8] = {
    {3, 1, "           CARD COST SETTING    "},
    {3, 2, "           [DEFAULT IN      ]   "},
    {3, 4, "  BUY A CARD          FREE      "},
    {3, 5, "  RENEW A CARD        FREE      "},
    {3, 15, "EXIT                            "},
    {3, 17, "      SELECT WITH SERVICE BUTTON"},
    {3, 18, "        AND PRESS TEST BUTTON   "},
    {0, 0, 0},
};
struct MenuItem g_clockSettingItems[5] = {
    {3, 1, "             CLOSE SETTING      "},
    {3, 3, "  CLOCK                         "},
    {3, 17, "      SELECT WITH SERVICE BUTTON"},
    {3, 18, "        AND PRESS TEST BUTTON   "},
    {0, 0, 0},
};
struct MenuItem g_operationTimeItems[13] = {
    {3, 0, "           BOOKKEEPING [1/7]    "},
    {3, 2, "POWER ON TIME                   "},
    {3, 3, "TOTAL PLAY TIME                 "},
    {3, 4, "AVE. PLAY TIME                  "},
    {3, 5, "PLAY/ON RATIO                   "},
    {3, 6, "PLAY COUNT                      "},
    {3, 7, "TOTAL COIN                      "},
    {3, 8, "TOTAL SERVICE                   "},
    {3, 16, "NEXT PAGE                       "},
    {3, 17, "EXIT                            "},
    {3, 18, "      SELECT WITH SERVICE BUTTON"},
    {3, 19, "        AND PRESS TEST BUTTON   "},
    {0, 0, 0},
};
struct MenuItem g_bookkeepingCardItems[20] = {
    {3, 0, "           BOOKKEEPING [2/7]    "},
    {3, 2, "CARD PLAY COUNT                 "},
    {3, 3, "CARD PLAY RATIO                 "},
    {3, 4, "CARD OUT COUNT                  "},
    {3, 5, "CARD OUT RATIO                  "},
    {3, 6, "REWRITE CARD COUNT              "},
    {2, 7, "MODE RATIO                      "},
    {3, 8, "GRAND PRIX   50cc               "},
    {3, 9, "GRAND PRIX  100cc               "},
    {3, 10, "GRAND PRIX  150cc               "},
    {3, 11, "VERSUS       50cc               "},
    {3, 12, "VERSUS      100cc               "},
    {3, 13, "VERSUS      150cc               "},
    {3, 14, "TIME ATTACK 100cc               "},
    {3, 15, "TIME ATTACK 150cc               "},
    {3, 16, "NEXT PAGE                       "},
    {3, 17, "EXIT                            "},
    {3, 18, "      SELECT WITH SERVICE BUTTON"},
    {3, 19, "        AND PRESS TEST BUTTON   "},
    {0, 0, 0},
};
struct MenuItem g_bookkeepingCardItemsV2[15] = {
    {3, 0, "           BOOKKEEPING [2/7]    "},
    {2, 2, "MODE RATIO                      "},
    {3, 3, "GRAND PRIX   50cc               "},
    {3, 4, "GRAND PRIX  100cc               "},
    {3, 5, "GRAND PRIX  150cc               "},
    {3, 6, "VERSUS       50cc               "},
    {3, 7, "VERSUS      100cc               "},
    {3, 8, "VERSUS      150cc               "},
    {3, 9, "TIME ATTACK 100cc               "},
    {3, 10, "TIME ATTACK 150cc               "},
    {3, 16, "NEXT PAGE                       "},
    {3, 17, "EXIT                            "},
    {3, 18, "      SELECT WITH SERVICE BUTTON"},
    {3, 19, "        AND PRESS TEST BUTTON   "},
    {0, 0, 0},
};
struct MenuItem g_bookkeepingGpItems[15] = {
    {3, 0, "           BOOKKEEPING [3/7]    "},
    {3, 1, "           *GRAND PRIX MODE*    "},
    {3, 3, "PLAY COUNT                      "},
    {3, 4, "CARD PLAY RATIO                 "},
    {3, 6, "NO 50cc  CUP COMPLETE COUNT     "},
    {3, 7, "NO 100cc CUP COMPLETE COUNT     "},
    {3, 8, "NO 150cc CUP COMPLETE COUNT     "},
    {3, 10, "SP 50cc  CUP COMPLETE COUNT     "},
    {3, 11, "SP 100cc CUP COMPLETE COUNT     "},
    {3, 12, "SP 150cc CUP COMPLETE COUNT     "},
    {3, 16, "NEXT PAGE                       "},
    {3, 17, "EXIT                            "},
    {3, 18, "      SELECT WITH SERVICE BUTTON"},
    {3, 19, "        AND PRESS TEST BUTTON   "},
    {0, 0, 0},
};
struct MenuItem g_bookkeepingGpItemsV2[120] = {
    {3, 0, "           BOOKKEEPING [3/7]    "},
    {3, 1, "           *GRAND PRIX MODE*    "},
    {3, 3, "PLAY COUNT                      "},
    {3, 5, "NO 50cc  CUP COMPLETE COUNT     "},
    {3, 6, "NO 100cc CUP COMPLETE COUNT     "},
    {3, 7, "NO 150cc CUP COMPLETE COUNT     "},
    {3, 9, "SP 50cc  CUP COMPLETE COUNT     "},
    {3, 10, "SP 100cc CUP COMPLETE COUNT     "},
    {3, 11, "SP 150cc CUP COMPLETE COUNT     "},
    {3, 16, "NEXT PAGE                       "},
    {3, 17, "EXIT                            "},
    {3, 18, "      SELECT WITH SERVICE BUTTON"},
    {3, 19, "        AND PRESS TEST BUTTON   "},
    {0, 0, 0},
    {3, 0, "           BOOKKEEPING [4/7]    "},
    {3, 1, "             *VERSUS MODE*      "},
    {3, 3, "PLAY COUNT                      "},
    {3, 4, "CARD  PLAY RATIO                "},
    {3, 7, "COURSE RATIO  S, L, SR, LR      "},
    {3, 8, " [YS]                           "},
    {3, 9, " [MS]                           "},
    {3, 10, " [SS]                           "},
    {3, 11, " [DS]                           "},
    {3, 12, " [WS]                           "},
    {3, 13, " [PS]                           "},
    {3, 14, " [KS]                           "},
    {3, 15, " [RS]                           "},
    {3, 16, "NEXT PAGE                       "},
    {3, 17, "EXIT                            "},
    {3, 18, "      SELECT WITH SERVICE BUTTON"},
    {3, 19, "        AND PRESS TEST BUTTON   "},
    {0, 0, 0},
    {3, 0, "           BOOKKEEPING [4/7]    "},
    {3, 1, "             *VERSUS MODE*      "},
    {3, 3, "PLAY COUNT                      "},
    {3, 4, "CARD  PLAY RATIO                "},
    {3, 7, "COURSE RATIO  S, L, SR, LR      "},
    {3, 8, " [YS]                           "},
    {3, 9, " [MS]                           "},
    {3, 10, " [SS]                           "},
    {3, 11, " [DS]                           "},
    {3, 12, " [WS]                           "},
    {3, 13, " [PS]                           "},
    {3, 14, " [BS]                           "},
    {3, 15, " [RS]                           "},
    {3, 16, "NEXT PAGE                       "},
    {3, 17, "EXIT                            "},
    {3, 18, "      SELECT WITH SERVICE BUTTON"},
    {3, 19, "        AND PRESS TEST BUTTON   "},
    {0, 0, 0},
    {3, 0, "           BOOKKEEPING [4/7]    "},
    {3, 1, "             *VERSUS MODE*      "},
    {3, 3, "PLAY COUNT                      "},
    {3, 5, "COURSE RATIO  S, L, SR, LR      "},
    {3, 6, " [YS]                           "},
    {3, 7, " [MS]                           "},
    {3, 8, " [SS]                           "},
    {3, 9, " [DS]                           "},
    {3, 10, " [WS]                           "},
    {3, 11, " [PS]                           "},
    {3, 12, " [BS]                           "},
    {3, 13, " [RS]                           "},
    {3, 16, "NEXT PAGE                       "},
    {3, 17, "EXIT                            "},
    {3, 18, "      SELECT WITH SERVICE BUTTON"},
    {3, 19, "        AND PRESS TEST BUTTON   "},
    {0, 0, 0},
    {3, 0, "           BOOKKEEPING [5/7]    "},
    {3, 1, "          *TIME ATTACK MODE*    "},
    {3, 3, "PLAY COUNT                      "},
    {3, 4, "CARD PLAY RATIO                 "},
    {3, 6, "COURSE RATIO  S, L, SR, LR      "},
    {3, 7, " [YS]                           "},
    {3, 8, " [MS]                           "},
    {3, 9, " [SS]                           "},
    {3, 10, " [DS]                           "},
    {3, 11, " [WS]                           "},
    {3, 12, " [PS]                           "},
    {3, 13, " [KS]                           "},
    {3, 14, " [RS]                           "},
    {3, 16, "NEXT PAGE                       "},
    {3, 17, "EXIT                            "},
    {3, 18, "      SELECT WITH SERVICE BUTTON"},
    {3, 19, "        AND PRESS TEST BUTTON   "},
    {0, 0, 0},
    {3, 0, "           BOOKKEEPING [5/7]    "},
    {3, 1, "          *TIME ATTACK MODE*    "},
    {3, 3, "PLAY COUNT                      "},
    {3, 4, "CARD PLAY RATIO                 "},
    {3, 6, "COURSE RATIO  S, L, SR, LR      "},
    {3, 7, " [YS]                           "},
    {3, 8, " [MS]                           "},
    {3, 9, " [SS]                           "},
    {3, 10, " [DS]                           "},
    {3, 11, " [WS]                           "},
    {3, 12, " [PS]                           "},
    {3, 13, " [BS]                           "},
    {3, 14, " [RS]                           "},
    {3, 16, "NEXT PAGE                       "},
    {3, 17, "EXIT                            "},
    {3, 18, "      SELECT WITH SERVICE BUTTON"},
    {3, 19, "        AND PRESS TEST BUTTON   "},
    {0, 0, 0},
    {3, 0, "           BOOKKEEPING [5/7]    "},
    {3, 1, "          *TIME ATTACK MODE*    "},
    {3, 3, "PLAY COUNT                      "},
    {3, 5, "COURSE RATIO  S, L, SR, LR      "},
    {3, 6, " [YS]                           "},
    {3, 7, " [MS]                           "},
    {3, 8, " [SS]                           "},
    {3, 9, " [DS]                           "},
    {3, 10, " [WS]                           "},
    {3, 11, " [PS]                           "},
    {3, 12, " [BS]                           "},
    {3, 13, " [RS]                           "},
    {3, 16, "NEXT PAGE                       "},
    {3, 17, "EXIT                            "},
    {3, 18, "      SELECT WITH SERVICE BUTTON"},
    {3, 19, "        AND PRESS TEST BUTTON   "},
    {0, 0, 0},
};
struct MenuItem g_bookkeepingStaffGhostItems[16] = {
    {3, 0, "           BOOKKEEPING [6/7]    "},
    {3, 1, "          *TIME ATTACK MODE*    "},
    {3, 3, "STAFF GHOST PLAY NUMBER  S, L, SR, LR"},
    {3, 4, " [YS]                           "},
    {3, 5, " [MS]                           "},
    {3, 6, " [SS]                           "},
    {3, 7, " [DS]                           "},
    {3, 8, " [WS]                           "},
    {3, 9, " [PS]                           "},
    {3, 10, " [KS]                           "},
    {3, 11, " [RS]                           "},
    {3, 16, "NEXT PAGE                       "},
    {3, 17, "EXIT                            "},
    {3, 18, "      SELECT WITH SERVICE BUTTON"},
    {3, 19, "        AND PRESS TEST BUTTON   "},
    {0, 0, 0},
};
struct MenuItem g_bookkeepingStaffGhostItemsV1[58] = {
    {3, 0, "           BOOKKEEPING [6/7]    "},
    {3, 1, "          *TIME ATTACK MODE*    "},
    {3, 3, "STAFF GHOST PLAY NUMBER  S, L, SR, LR"},
    {3, 4, " [YS]                           "},
    {3, 5, " [MS]                           "},
    {3, 6, " [SS]                           "},
    {3, 7, " [DS]                           "},
    {3, 8, " [WS]                           "},
    {3, 9, " [PS]                           "},
    {3, 10, " [BS]                           "},
    {3, 11, " [RS]                           "},
    {3, 16, "NEXT PAGE                       "},
    {3, 17, "EXIT                            "},
    {3, 18, "      SELECT WITH SERVICE BUTTON"},
    {3, 19, "        AND PRESS TEST BUTTON   "},
    {0, 0, 0},
    {3, 0, "           BOOKKEEPING [7/7]    "},
    {1, 2, "CHARACTER                       "},
    {2, 4, "CARD BUYING                     "},
    {4, 5, "MA        LU        PE        KO"},
    {4, 6, "KP        WA        DK        YO"},
    {4, 7, "PC        MS        AK        MC"},
    {4, 8, "WL"},
    {2, 9, "NON CARD PLAY                   "},
    {4, 10, "MA        LU        PE        KO"},
    {4, 11, "KP        WA        DK        YO"},
    {4, 12, "PC        MS        AK        MC"},
    {4, 13, "WL"},
    {3, 16, "NEXT PAGE                       "},
    {3, 17, "EXIT                            "},
    {3, 19, "          PRESS TEST BUTTON     "},
    {0, 0, 0},
    {3, 0, "           BOOKKEEPING [7/7]    "},
    {1, 2, "CHARACTER                       "},
    {2, 4, "CARD BUYING                     "},
    {4, 5, "MA        LU        PE        BO"},
    {4, 6, "TO        WA        DK        YO"},
    {4, 7, "PC        MS        BL        MC"},
    {4, 8, "WL"},
    {2, 9, "NON CARD PLAY                   "},
    {4, 10, "MA        LU        PE        BO"},
    {4, 11, "TO        WA        DK        YO"},
    {4, 12, "PC        MS        BL        MC"},
    {4, 13, "WL"},
    {3, 16, "NEXT PAGE                       "},
    {3, 17, "EXIT                            "},
    {3, 19, "          PRESS TEST BUTTON     "},
    {0, 0, 0},
    {3, 0, "           BOOKKEEPING [7/7]    "},
    {1, 2, "CHARACTER                       "},
    {4, 4, "MA        LU        PE        BO"},
    {4, 5, "TO        WA        DK        YO"},
    {4, 6, "PC        MS        BL        MC"},
    {4, 7, "WL"},
    {3, 16, "NEXT PAGE                       "},
    {3, 17, "EXIT                            "},
    {3, 19, "          PRESS TEST BUTTON     "},
    {0, 0, 0},
};
struct MenuItem g_systemInfoItems[7] = {
    {3, 1, "                OTHERS          "},
    {3, 3, "CLOCK                           "},
    {3, 4, "VER                             "},
    {3, 6, "LANGUAGE                        "},
    {3, 17, "EXIT                            "},
    {3, 19, "          PRESS TEST BUTTON     "},
    {0, 0, 0},
};
struct MenuItem g_backupInitItems[4] = {
    {3, 1, "              DATA CLEAR        "},
    {3, 17, "      SELECT WITH SERVICE BUTTON"},
    {3, 18, "        AND PRESS TEST BUTTON   "},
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
#include "game/clsound/ClSound.h"

extern "C" {
void DrawText(void *ctx, int x, int y, int color, float scale, const char *fmt, ...);
unsigned char CardRW_ErrorDisplay(TestPage *self, unsigned char draw, unsigned char retry, unsigned char recover);
}
#pragma cplusplus off
C_REGION_BEGIN

/* FAKEMATCH: never called, the linker drops it. The card R/W status line
 * of the card pages has its pool slot right after CardRW_ErrorDisplay's
 * messages, ahead of every page that prints it, so a routine generated
 * between the two used it first; this one stands in for it. */
void CardRwStatus_DrawUnlinked(TestPage *self, int a, int b, int c);

/* ==== game/UI_PageDispatcher.c (0x800668fc) ==== */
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
int CardRW_ReadWriteTest_Page(TestPage *, int, int);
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
int Bookkeeping_StaffGhostPage(TestPage *, int, int);
int Bookkeeping_VersusPage(TestPage *, int, int);
int Bookkeeping_CardPage(TestPage *, int, int);
int Bookkeeping_CharacterPage(TestPage *, int, int);
int OperationTime_Page(TestPage *, int, int);
int SpeakerTest_Page(TestPage *, int, int);
int Bookkeeping_GrandPrixPage(TestPage *, int, int);
int Bookkeeping_TimeAttackPage(TestPage *, int, int);
int SwitchTest_Page(TestPage *, int, int);
int SystemInfo_UI(TestPage *, int, int);
int UI_PageDispatcher(TestPage *self, int phase);

C_REGION_END

/* ==== game/SystemInfo_UI.cpp (0x80066b74) ==== */
#pragma cplusplus on
#include "game/types/clInputInterface.h"
typedef clInputInterface InputPlayer;
extern "C"{
void *GetInputManager(void);
InputPlayer *InputMgr_GetPlayer(void *, int);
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
extern "C"{

extern int g_buildTime;
extern int g_buildDate;
void *BootStateStruct_Get(void);
}


/* ==== game/BackupMemoryInitialize_Page.cpp (0x80066e10) ==== */
extern "C"{

void Backup_ClearHiScores(void);
void Backup_ClearBookkeeping(void);
void Backup_ClearAll(void);
void Backup_PublishShadowCopy_Inline(void);
}


/* ==== game/NetDiag_QualityPage.c (0x80067494) ==== */


/* ==== game/NetDiag_CounterPage.c (0x80067f74) ==== */


#pragma use_lmw_stmw on

extern "C"{


static inline void DrawMenu(TestPage *self, MenuItem *items)
{
    int selected = self->cursor + 11;
    int i;
    for (i = 0; items[i].text != 0; i++) {
        if (i == selected && self->blink > 30) {
            continue;
        }
        if (self->text != 0) {
            DrawText(self->text, items[i].x * 14, items[i].y * 24, 7, 1.0f, items[i].text);
        }
    }
}
}

/* ==== game/Stats_PacketStats_UI.cpp (0x8006830c) ==== */


/* ==== game/NetDiag_PacketPage.c (0x80068d00) ==== */


extern "C"{

static inline unsigned int VersusPlayCount(TestPage *self)
{
    PlayStats *stats = &self->data->stats;
    return stats->vsByCc[0] + stats->vsByCc[1] + stats->vsByCc[2];
}
}

/* ==== game/Stats_Display_UI.cpp (0x80069720) ==== */


/* ==== game/NetDiag_PacketRatioPage.c (0x80069ab0) ==== */




/* ==== game/OperationTime_Page.cpp (0x8006a160) ==== */
extern "C"{

unsigned int OperationClock_GetLifetimeSeconds(void);
void OperationClock_Commit(void);
}
static inline void OperationTime_DrawHMS(TestPage *self, int y, unsigned int secs)
{
    DrawText(self->text, 0x1A4, y, 7, 1.0f, "%04dh%02dm%02ds", secs / 3600, (secs / 60) % 60, secs % 60);
}


/* ==== game/ClockSetting_Page.cpp (0x8006a500) ==== */
typedef long long OSTime;


/* ==== game/CabinetSetting_Page.cpp (0x8006aa84) ==== */


/* ==== game/CardCreate_Page.cpp (0x8006ad0c) ==== */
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

extern PlayerData g_playerData;
void *Alloc(unsigned long size);
void MemoryManager_TimedFree(void *p);
int WrapInRange(int v, int lo, int hi);

void card_save_trigger(int);
unsigned char CardSave_Tick(void);
void card_rw_kick_state_machine(void);
unsigned char card_rw_state_machine(void);
}


/* ==== game/CardRW_Renew_Page.c (0x8006b32c) ==== */


struct RenewCount {
    unsigned char remaining;
    unsigned char used;
};
extern "C"{
extern PlayerData g_playerData;


int Sci2Card_GetPrintErrorCode();
unsigned char Sci2Card_IsCardInReader();
void *Sci2Card_Singleton_Get();
#include "game/Sci2Card_Status.h"
}
static inline int Renew_CheckError()
{
    int error = 1;
    void *card = Sci2Card_Singleton_Get();
    if (Sci2Card_IsRetryExhausted(card) == 1)
        error = 101;
    else if (Sci2Card_IsStatus2Two(card) == 1)
        error = 102;
    else if (Sci2Card_IsStatus2Three(card) == 1)
        error = 104;
    else if (Sci2Card_IsStatus2Five(card) == 1)
        error = 105;
    else if (Sci2Card_IsStatus2A(card) == 1)
        error = 106;
    else if (Sci2Card_IsStatus3Five(card) == 1)
        error = 2;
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


/* ==== game/CardRW_HardwareInit_Page.c (0x8006bb04) ==== */


extern "C"{

unsigned char CardPrintJob_KickFontTransfer_p14();
unsigned char CardPrintJob_TickFontTransfer();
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


/* ==== game/CardRW_Reprint_Page.c (0x8006c0f4) ==== */


static inline int Reprint_CheckError()
{
    int error = 1;
    void *card = Sci2Card_Singleton_Get();
    if (Sci2Card_IsRetryExhausted(card) == 1)
        error = 101;
    else if (Sci2Card_IsStatus2Two(card) == 1)
        error = 102;
    else if (Sci2Card_IsStatus2Three(card) == 1)
        error = 104;
    else if (Sci2Card_IsStatus2Five(card) == 1)
        error = 105;
    else if (Sci2Card_IsStatus2A(card) == 1)
        error = 106;
    else if (Sci2Card_IsStatus3Five(card) == 1)
        error = 2;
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


/* ==== game/CardRW_DataRepair_Page.c (0x8006c810) ==== */


extern "C"{


extern PlayerData g_playerData;
}
static inline BackupData *Repair_GetBackup(TestPage *self)
{
    return self->data;
}


/* ==== game/CardDataTransfer_UI.cpp (0x8006d308) ==== */
extern "C"{


extern PlayerData g_playerData;
void PlayerData_ResetForFlow(void);
}
static inline unsigned char CardDataTransfer_IsError(TestPage *self)
{
    int s = self->error;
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
    self->tick = g_cardTransferSteps[self->step].fn;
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


/* ==== game/CardDataCheck_UI.cpp (0x8006db90) ==== */
extern "C"{


extern PlayerData g_playerData;
}
static inline unsigned char CardDataCheck_IsError(TestPage *self)
{
    int s = self->error;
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


/* Word images of the two records the card check pages keep. Assigning
 * these copies each record as one block of words; assigning the typed
 * records would copy member by member, which is not what these pages do. */
struct CalendarImage { unsigned int words[sizeof(OSCalendarTime) / 4]; };
struct PlayerDataImage { unsigned int words[sizeof(PlayerData) / 4]; };


/* ==== game/CardRW_PrintTest_Page.c (0x8006e308) ==== */


static inline int Print_CheckError()
{
    int error = 1;
    void *card = Sci2Card_Singleton_Get();
    if (Sci2Card_IsRetryExhausted(card) == 1)
        error = 101;
    else if (Sci2Card_IsStatus2Two(card) == 1)
        error = 102;
    else if (Sci2Card_IsStatus2Three(card) == 1)
        error = 104;
    else if (Sci2Card_IsStatus2Five(card) == 1)
        error = 105;
    else if (Sci2Card_IsStatus2A(card) == 1)
        error = 106;
    else if (Sci2Card_IsStatus3Five(card) == 1)
        error = 2;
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


/* ==== game/CardRW_DispenseTest_Page.c (0x8006e7d0) ==== */


static inline int Dispense_CheckError()
{
    int error = 1;
    void *card = Sci2Card_Singleton_Get();
    if (Sci2Card_IsRetryExhausted(card) == 1)
        error = 101;
    else if (Sci2Card_IsStatus2Two(card) == 1)
        error = 102;
    else if (Sci2Card_IsStatus2Three(card) == 1)
        error = 104;
    else if (Sci2Card_IsStatus2Five(card) == 1)
        error = 105;
    else if (Sci2Card_IsStatus2A(card) == 1)
        error = 106;
    else if (Sci2Card_IsStatus3Five(card) == 1)
        error = 2;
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


/* ==== game/CardRW_ReadWriteTest_Page.c (0x8006ec24) ==== */


static inline int ReadWrite_CheckError()
{
    int error = 1;
    void *card = Sci2Card_Singleton_Get();
    if (Sci2Card_IsRetryExhausted(card) == 1)
        error = 101;
    else if (Sci2Card_IsStatus2Two(card) == 1)
        error = 102;
    else if (Sci2Card_IsStatus2Three(card) == 1)
        error = 104;
    else if (Sci2Card_IsStatus2Five(card) == 1)
        error = 105;
    else if (Sci2Card_IsStatus2A(card) == 1)
        error = 106;
    else if (Sci2Card_IsStatus3Five(card) == 1)
        error = 2;
    return error;
}
static inline void ReadWrite_DrawItems(TestPage *self, MenuItem *it, int sel)
{
    int i;
    for (i = 0; it[i].text != 0; i++) {
        if (i != sel || self->blink <= 30) {
            if (self->text != 0)
                DrawText(self->text, it[i].x * 14, it[i].y * 24, 7, 1.0f, it[i].text);
        }
    }
}


/* ==== game/CardRW_CleaningTest_Page.c (0x8006f200) ==== */


extern "C"{


void Backup_PublishShadowCopy();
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


/* ==== game/CardRW_TestTopMenu_Page.c (0x8006f608) ==== */

extern "C"{
extern int g_printFontSent;


void CardPrintJob_KickFontTransfer(void);
unsigned char Sci2Card_BeginSpace(void);
unsigned char Sci2Card_WaitPingStatus(void);
void UI_PageDispatcher_p23(TestPage *, int, int);
int CardRW_TestTopMenu_Page(TestPage *self, int phase, int arg);
}

/* ==== game/SpeakerTest_Page.cpp (0x8006fa1c) ==== */


/* ==== game/LampTest_Page.cpp (0x80070238) ==== */
#include "game/types/clAdjustment.h"
extern "C"{

void SpriteHandle_ResetAll(void);
void SpriteHandlePool_GC(void);
}


/* ==== game/CameraTest_Page.cpp (0x8007044c) ==== */
/* The camera test edits BackupData::namCamOffsetY ("V POSITION", -12..12,
 * drawn negated) and namCamOffsetX ("H POSITION", -16..16). */
extern "C"{

extern void *g_testModeSprite;
void MemoryManager_Free(void *p);
void *AllocArray(int size);
unsigned char GetVBlankFlag(void);
void NamCam_Init(void);
void NamCam_End(void);
int NamCam_GetImageHandle(void *out, int arg);
void NamCam_LoadImage(void *handle, void *buf, void *out);
void *StrPcb_GetInstance(void);
unsigned char StrPcb_IsInErrorState(void *pcb);
void SpriteHandle_DrawAllLayersThunk1(void);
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


/* ==== game/FlashFadeOverlay_Draw.c (0x80070ea8) ==== */
#pragma cplusplus off
C_REGION_BEGIN
#include <dolphin/gx.h>
#include <dolphin/mtx.h>
extern void HSD_StateInvalidate(unsigned int);
extern double cos(double), sin(double);
struct FlashOverlay { unsigned char unused, enabled; unsigned short pad; void *texture; };
struct FlashVectors { unsigned char prefix[0x80]; Vec eye, up, target; };
extern struct FlashVectors lbl_8030E598_p27;
extern signed char g_flashUpAngleInit;
extern float g_flashUpAngle;
void FlashFadeOverlay_Draw(struct FlashOverlay *self, float x0, float y0, float x1, float y1, float u, float v);

C_REGION_END

/* ==== game/LampTestIndiv_Page.cpp (0x800712d8) ==== */
#pragma cplusplus on
extern "C"{

void StrPcb_SetStatusBits(void *pcb, int bits, int on);
void StrPcb_ClearStatusBits(void *pcb, int bits);
}


/* ==== game/SwitchTest_Page.cpp (0x800715ac) ==== */
extern "C" {
extern unsigned short g_jvsOperatorBits[16];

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

#pragma pop


/* ==== game/HandleInitialize_Page.cpp (0x80071ae0) ==== */
extern "C"{
extern unsigned short g_jvsOperatorBits[16];

void StrPcb_BeginTimedNeutral(void *pcb);
int StrPcb_TimerTick(void *pcb);
int StrPcb_GetReceivedPosData(void *pcb);
void StrPcb_SetPositionTarget(void *pcb, short pos);
void JvsInput_SetSteeringCalibration(int raw);
void JvsInput_SetAccelCalibration(int raw);
void JvsInput_SetBrakeCalibration(int raw);
}


/* ==== game/MonitorTest_Page.cpp (0x80071e1c) ==== */
extern "C"{

extern int g_bootCountdownFrames;
}
static inline unsigned char MonitorTest_IsSettled(void)
{
    if (g_bootCountdownFrames == 0) {
        return 1;
    }
    return 0;
}


/* ==== game/GameSetting.c (0x80072074) ==== */

extern "C"{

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

#pragma cplusplus off
C_REGION_BEGIN

static inline unsigned int GameSetting_Flag(unsigned int value)
{
    return ((0U - value) | value) >> 31;
}


C_REGION_END

/* ==== game/GameTestTopMenu_Page.cpp (0x80073878) ==== */
#pragma cplusplus on
extern "C"{


void Game_Shutdown(void);
static inline void DrawStandardItems(TestPage *self, MenuItem *items)
{
    int i;
    int selected = self->pageCursor + 2;
    for (i = 0; items[i].text != 0; i++) {
        if (i == selected && self->blink > 30) {
            continue;
        }
        int color = 7;
        if (i == 6 && (self->data->cardRwAvailable == 0 || self->data->cardRw == 0)) {
            color = 8;
        }
        if (self->text != 0) {
            DrawText(self->text, items[i].x * 14, items[i].y * 24,
                (unsigned char)color, 1.0f, items[i].text);
        }
    }
}
}

/* ==== game/ServiceMenu_Page.c (0x80073b00) ==== */
#include "game/types/clJobRunner.h"
extern "C"{
extern void DisplayContext_Flush(void *ctx);
extern void ReleaseResource(int resId);
extern void DisplayContext_Dtor(void *ctx, int flag);
extern void PcbComm_Shutdown(void);
extern void FreeMediaBuffers(void);
extern void InitGlobalTimer(void);
extern void PCBComm_Init(void);
extern void Frame_SetClearColor(int, int, int, int);
extern int isJapanese(void);
extern unsigned int AmJvs_GetBaseStatus(void);
extern void PreloadResource(int resId);
extern void StrPcb_ResetCommands_NeutralDefault(void *self);

extern BackupData g_backupData;
extern void *g_testModeSprite;
extern unsigned char g_testModeActive;
}
#include "game/types/DisplayContext.h"
#include "game/types/Sprite.h"
struct InputState {
    virtual void vShutdown(int mode);
};
#include "game/types/clTestMode.h"
extern "C"{
extern DisplayContext *g_displayContext;
extern InputState *g_pInputState;
}


/* clTestMode: the service menu (TEST button), RTTI "clTestMode : clJobRunner". */

/* ==== functions, in reverse address order ====
 * The file is compiled with -inline deferred: the functions are emitted last
 * to first, and generated (with their literals) only after the whole file is
 * parsed. That is why the local initialiser templates (the camera modes, the
 * speaker streams, the day and model names) sit in the pool in front of every
 * code literal, in the order this reversed source parses them, and why the
 * clTestMode base list comes before the jump tables. */
clTestMode::clTestMode(int pageId_)
{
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
    this->data = &g_backupData;
    this->variant = g_backupData.region;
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
    spr = new Sprite(0x1AE, 1, 320.0f, 137.0f);
    g_testModeSprite = spr;
}
clTestMode::~clTestMode()
{
    void *ctx;
    Sprite_Destroy((Sprite *)g_testModeSprite, 1);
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
int clTestMode::Update()
{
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

void clTestMode::Draw()
{
    UI_PageDispatcher((TestPage *)this, 2);
    DisplayContext_Flush(this->displayCtx);
}
extern "C" {

int GameTestTopMenu_Page(TestPage *self, int mode, int arg)
{
    InputPlayer *player;
    int selected;
    if (mode == 1) {
        player = InputMgr_GetPlayer(GetInputManager(), 0);
        if (player->IsPressed(0x800)) {
            signed char rwAvailable = (signed char)self->data->cardRwAvailable;
            signed char rwOn = (signed char)self->data->cardRw;
            self->blink = 0x1F;
            if (++self->pageCursor > 10) {
                self->pageCursor = 0;
            }
            if (self->variant == 2 && self->pageCursor == 4) {
                self->pageCursor = 7;
            }
            if (rwAvailable == 0 && self->pageCursor == 4) {
                self->pageCursor = 5;
            }
            if (rwOn == 0 && self->pageCursor == 4) {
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
#pragma cplusplus off
C_REGION_BEGIN


int GameSetting_Page(TestPage *self, int phase, int arg)
{
    InputPlayer *pl;
    BackupData *cs;
    int joined;
    if (phase == 0) self->cursor = 7;
    if (phase == 1) {
        pl = InputMgr_GetPlayer(GetInputManager(), 0);
        if (GameSetting_Pressed(pl, 0x800)) {
            self->blink = 0x1F;
            if (++self->cursor > 7) self->cursor = 0;
            if (self->data->cabinet != 1 && self->cursor == 5) ++self->cursor;
        }
        if (self->data->cabinet != 1 && PcbSlot_IsReadyByIndex(0)) {
            self->data->cardRwAvailable = GameSetting_Flag(PcbSlot_GetByIndex(0)->hdr.bytes.status.cardRw);
            self->data->vsBonus = GameSetting_Flag(PcbSlot_GetByIndex(0)->hdr.bytes.status.vsBonus);
        }
        if (GameSetting_Pressed(pl, 0x1000)) {
            if (self->cursor == 0) {
                cs = self->data;
                if (++cs->cabinet > 4) self->data->cabinet = 1;
            }
            if (self->cursor == 1) {
                cs = self->data;
                if (cs->cardRw != 0)
                    cs->cardRw = 0;
                else
                    cs->cardRw = 1;
            }
            if (self->cursor == 2) {
                cs = self->data;
                cs->steeringPower = (cs->steeringPower + 1) % 3;
            }
            if (self->cursor == 3) {
                cs = self->data;
                if (cs->camera != 0)
                    cs->camera = 0;
                else
                    cs->camera = 1;
            }
            if (self->cursor == 4) {
                cs = self->data;
                if (cs->coin != 0)
                    cs->coin = 0;
                else
                    cs->coin = 1;
            }
            if (self->cursor == 5) {
                cs = self->data;
                if (cs->vsBonus != 0)
                    cs->vsBonus = 0;
                else
                    cs->vsBonus = 1;
            }
            if (self->cursor == 6) {
                cs = self->data;
                if (cs->itemButtonBlue != 0) {
                    if (cs->itemButtonRed != 0)
                        cs->itemButtonRed = 0;
                    else {
                        cs->itemButtonBlue = 0;
                        self->data->itemButtonRed = 1;
                    }
                } else
                    cs->itemButtonBlue = 1;
            }
            if (self->cursor == 7) {
                ServiceEnable_Set(self->data->cardRwAvailable);
                ServiceValue_Set(self->data->cardRw == 0);
                VBlankValue_Set(self->data->camera == 0);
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
            DrawText(self->text, 0x16c, 0x30, 2, 1.0f, "GREEN");
            if (joined <= 1) {
                DrawText(self->text, 0x150, 0x60, 7, 1.0f, "OFF");
            } else {
                DrawText(self->text, 0x150, 0x60, 7, 1.0f, "ON %d", joined);
            }
            if (self->data->cabinet == 1) {
                DrawText(self->text, 0x15e, 0x90, 2, 1.0f, "%d", self->data->cabinet);
            } else {
                DrawText(self->text, 0x15e, 0x90, 4, 1.0f, "%d", self->data->cabinet);
            }
            if (self->data->cardRwAvailable == 1) {
                if (self->cursor != 1 || self->blink <= 0x1E) {
                    DrawText(self->text, 0x2a, 0xc0, 7, 1.0f, "CARD R/W");
                }
                if (self->data->cardRw != 0) {
                    DrawText(self->text, 0x15e, 0xc0, 2, 1.0f, "ON");
                } else {
                    DrawText(self->text, 0x15e, 0xc0, 4, 1.0f, "OFF");
                }
            } else {
                if (self->data->cardRw != 0) {
                    DrawText(self->text, 0x2a, 0xc0, 3, 1.0f, "CARD R/W              ON");
                } else {
                    DrawText(self->text, 0x2a, 0xc0, 3, 1.0f, "CARD R/W              OFF");
                }
            }
            if (self->data->steeringPower == 0) {
                DrawText(self->text, 0x15e, 0xd8, 4, 1.0f, "OFF");
            } else if (self->data->steeringPower == 1) {
                DrawText(self->text, 0x15e, 0xd8, 4, 1.0f, "ON [LIGHT]");
            } else {
                DrawText(self->text, 0x15e, 0xd8, 2, 1.0f, "ON [NORMAL]");
            }
            if (self->data->camera != 0) {
                DrawText(self->text, 0x15e, 0xf0, 2, 1.0f, "ON");
            } else {
                DrawText(self->text, 0x15e, 0xf0, 4, 1.0f, "OFF");
            }
            if (self->data->coin != 0) {
                DrawText(self->text, 0x15e, 0x108, 2, 1.0f, "100 YEN");
            } else {
                DrawText(self->text, 0x15e, 0x108, 4, 1.0f, "1 COIN");
            }
            if (self->data->cabinet == 1) {
                if (self->cursor != 5 || self->blink <= 0x1E) {
                    DrawText(self->text, 0x2a, 0x120, 7, 1.0f, "VS BONUS");
                }
                if (self->data->vsBonus != 0) {
                    DrawText(self->text, 0x15e, 0x120, 4, 1.0f, "ON");
                } else {
                    DrawText(self->text, 0x15e, 0x120, 2, 1.0f, "OFF");
                }
            } else {
                if (self->data->vsBonus != 0) {
                    DrawText(self->text, 0x2a, 0x120, 3, 1.0f, "VS BONUS              ON");
                } else {
                    DrawText(self->text, 0x2a, 0x120, 3, 1.0f, "VS BONUS              OFF");
                }
            }
            if (self->data->itemButtonBlue != 0) {
                if (self->data->itemButtonRed != 0) {
                    DrawText(self->text, 0x15e, 0x138, 2, 1.0f, "BLUE&RED");
                } else {
                    DrawText(self->text, 0x15e, 0x138, 4, 1.0f, "BLUE");
                }
            } else {
                DrawText(self->text, 0x15e, 0x138, 4, 1.0f, "RED");
            }
        }
    }
    return 1;
}


int GameSetting_Page_VariantB(TestPage *self, int phase, int arg)
{
    InputPlayer *pl;
    BackupData *cs;
    int joined;
    if (phase == 0) self->cursor = 8;
    if (phase == 1) {
        pl = InputMgr_GetPlayer(GetInputManager(), 0);
        if (GameSetting_Pressed(pl, 0x800)) {
            self->blink = 0x1F;
            if (++self->cursor > 8) self->cursor = 0;
            if (self->data->cabinet != 1 && self->cursor == 1) ++self->cursor;
            if (self->data->cardRwAvailable == 0 && self->cursor == 2) ++self->cursor;
            if (self->data->cabinet != 1 && self->cursor == 6) ++self->cursor;
        }
        if (self->data->cabinet != 1 && PcbSlot_IsReadyByIndex(0)) {
            self->data->cardRwAvailable = GameSetting_Flag(PcbSlot_GetByIndex(0)->hdr.bytes.status.cardRw);
            self->data->vsBonus = GameSetting_Flag(PcbSlot_GetByIndex(0)->hdr.bytes.status.vsBonus);
        }
        if (GameSetting_Pressed(pl, 0x1000)) {
            if (self->cursor == 0) {
                cs = self->data;
                if (++cs->cabinet > 4) self->data->cabinet = 1;
            }
            if (self->cursor == 1 && self->data->cabinet == 1) {
                cs = self->data;
                if (cs->cardRwAvailable != 0)
                    cs->cardRwAvailable = 0;
                else
                    cs->cardRwAvailable = 1;
            }
            if (self->cursor == 2) {
                cs = self->data;
                if (cs->cardRw != 0)
                    cs->cardRw = 0;
                else
                    cs->cardRw = 1;
            }
            if (self->cursor == 3) {
                cs = self->data;
                cs->steeringPower = (cs->steeringPower + 1) % 3;
            }
            if (self->cursor == 4) {
                cs = self->data;
                if (cs->camera != 0)
                    cs->camera = 0;
                else
                    cs->camera = 1;
            }
            if (self->cursor == 5) {
                cs = self->data;
                if (cs->speedKmh != 0)
                    cs->speedKmh = 0;
                else
                    cs->speedKmh = 1;
            }
            if (self->cursor == 6) {
                cs = self->data;
                if (cs->vsBonus != 0)
                    cs->vsBonus = 0;
                else
                    cs->vsBonus = 1;
            }
            if (self->cursor == 7) {
                cs = self->data;
                if (cs->itemButtonBlue != 0) {
                    if (cs->itemButtonRed != 0)
                        cs->itemButtonRed = 0;
                    else {
                        cs->itemButtonBlue = 0;
                        self->data->itemButtonRed = 1;
                    }
                } else
                    cs->itemButtonBlue = 1;
            }
            if (self->cursor == 8) {
                ServiceEnable_Set(self->data->cardRwAvailable);
                ServiceValue_Set(self->data->cardRw == 0);
                VBlankValue_Set(self->data->camera == 0);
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
            DrawText(self->text, 0x16c, 0x30, 2, 1.0f, "GREEN");
            if (joined <= 1) {
                DrawText(self->text, 0x150, 0x60, 7, 1.0f, "OFF");
            } else {
                DrawText(self->text, 0x150, 0x60, 7, 1.0f, "ON %d", joined);
            }
            if (self->data->cabinet == 1) {
                DrawText(self->text, 0x15e, 0x90, 2, 1.0f, "%d", self->data->cabinet);
            } else {
                DrawText(self->text, 0x15e, 0x90, 4, 1.0f, "%d", self->data->cabinet);
            }
            if (self->data->cabinet == 1) {
                if (self->cursor != 1 || self->blink <= 0x1E) {
                    DrawText(self->text, 0x2a, 0xc0, 7, 1.0f, "GAME MODE");
                }
                if (self->data->cardRwAvailable != 0) {
                    DrawText(self->text, 0x15e, 0xc0, 2, 1.0f, "CARD GAME");
                } else {
                    DrawText(self->text, 0x15e, 0xc0, 4, 1.0f, "NON CARD GAME");
                }
            } else {
                if (self->data->cardRwAvailable != 0) {
                    DrawText(self->text, 0x2a, 0xc0, 3, 1.0f, "GAME MODE             CARD GAME");
                } else {
                    DrawText(self->text, 0x2a, 0xc0, 3, 1.0f, "GAME MODE             NON CARD GAME");
                }
            }
            if (self->data->cardRwAvailable == 1) {
                if (self->cursor != 2 || self->blink <= 0x1E) {
                    DrawText(self->text, 0x2a, 0xd8, 7, 1.0f, "CARD R/W");
                }
                if (self->data->cardRw != 0) {
                    DrawText(self->text, 0x15e, 0xd8, 2, 1.0f, "ON");
                } else {
                    DrawText(self->text, 0x15e, 0xd8, 4, 1.0f, "OFF");
                }
            } else {
                if (self->data->cardRw != 0) {
                    DrawText(self->text, 0x2a, 0xd8, 3, 1.0f, "CARD R/W              ON");
                } else {
                    DrawText(self->text, 0x2a, 0xd8, 3, 1.0f, "CARD R/W              OFF");
                }
            }
            if (self->data->steeringPower == 0) {
                DrawText(self->text, 0x15e, 0xf0, 4, 1.0f, "OFF");
            } else if (self->data->steeringPower == 1) {
                DrawText(self->text, 0x15e, 0xf0, 4, 1.0f, "ON [LIGHT]");
            } else {
                DrawText(self->text, 0x15e, 0xf0, 2, 1.0f, "ON [NORMAL]");
            }
            if (self->data->camera != 0) {
                DrawText(self->text, 0x15e, 0x108, 2, 1.0f, "ON");
            } else {
                DrawText(self->text, 0x15e, 0x108, 4, 1.0f, "OFF");
            }
            if (self->data->speedKmh != 0) {
                DrawText(self->text, 0x15e, 0x120, 2, 1.0f, "KM/H");
            } else {
                DrawText(self->text, 0x15e, 0x120, 4, 1.0f, "MPH");
            }
            if (self->data->cabinet == 1) {
                if (self->cursor != 6 || self->blink <= 0x1E) {
                    DrawText(self->text, 0x2a, 0x138, 7, 1.0f, "VS BONUS");
                }
                if (self->data->vsBonus != 0) {
                    DrawText(self->text, 0x15e, 0x138, 4, 1.0f, "ON");
                } else {
                    DrawText(self->text, 0x15e, 0x138, 2, 1.0f, "OFF");
                }
            } else {
                if (self->data->vsBonus != 0) {
                    DrawText(self->text, 0x2a, 0x138, 3, 1.0f, "VS BONUS              ON");
                } else {
                    DrawText(self->text, 0x2a, 0x138, 3, 1.0f, "VS BONUS              OFF");
                }
            }
            if (self->data->itemButtonBlue != 0) {
                if (self->data->itemButtonRed != 0) {
                    DrawText(self->text, 0x15e, 0x150, 2, 1.0f, "BLUE&RED");
                } else {
                    DrawText(self->text, 0x15e, 0x150, 4, 1.0f, "BLUE");
                }
            } else {
                DrawText(self->text, 0x15e, 0x150, 4, 1.0f, "RED");
            }
        }
    }
    return 1;
}


int GameSetting_Page_VariantA(TestPage *self, int phase, int arg)
{
    InputPlayer *pl;
    BackupData *cs;
    int joined;
    if (phase == 0) self->cursor = 6;
    if (phase == 1) {
        pl = InputMgr_GetPlayer(GetInputManager(), 0);
        if (GameSetting_Pressed(pl, 0x800)) {
            self->blink = 0x1F;
            if (++self->cursor > 6) self->cursor = 0;
            if (self->data->cabinet != 1 && self->cursor == 4) ++self->cursor;
        }
        if (self->data->cabinet != 1 && PcbSlot_IsReadyByIndex(0)) {
            self->data->vsBonus = GameSetting_Flag(PcbSlot_GetByIndex(0)->hdr.bytes.status.vsBonus);
        }
        if (GameSetting_Pressed(pl, 0x1000)) {
            if (self->cursor == 0) {
                cs = self->data;
                if (++cs->cabinet > 4) self->data->cabinet = 1;
            }
            if (self->cursor == 1) {
                cs = self->data;
                cs->steeringPower = (cs->steeringPower + 1) % 3;
            }
            if (self->cursor == 2) {
                cs = self->data;
                if (cs->camera != 0)
                    cs->camera = 0;
                else
                    cs->camera = 1;
            }
            if (self->cursor == 3) {
                cs = self->data;
                if (cs->speedKmh != 0)
                    cs->speedKmh = 0;
                else
                    cs->speedKmh = 1;
            }
            if (self->cursor == 4) {
                cs = self->data;
                if (cs->vsBonus != 0)
                    cs->vsBonus = 0;
                else
                    cs->vsBonus = 1;
            }
            if (self->cursor == 5) {
                cs = self->data;
                if (cs->itemButtonBlue != 0) {
                    if (cs->itemButtonRed != 0)
                        cs->itemButtonRed = 0;
                    else {
                        cs->itemButtonBlue = 0;
                        self->data->itemButtonRed = 1;
                    }
                } else
                    cs->itemButtonBlue = 1;
            }
            if (self->cursor == 6) {
                VBlankValue_Set(self->data->camera == 0);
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
            DrawText(self->text, 0x16c, 0x30, 2, 1.0f, "GREEN");
            if (joined <= 1) {
                DrawText(self->text, 0x150, 0x60, 7, 1.0f, "OFF");
            } else {
                DrawText(self->text, 0x150, 0x60, 7, 1.0f, "ON %d", joined);
            }
            if (self->data->cabinet == 1) {
                DrawText(self->text, 0x15e, 0x90, 2, 1.0f, "%d", self->data->cabinet);
            } else {
                DrawText(self->text, 0x15e, 0x90, 4, 1.0f, "%d", self->data->cabinet);
            }
            if (self->data->steeringPower == 0) {
                DrawText(self->text, 0x15e, 0xc0, 4, 1.0f, "OFF");
            } else if (self->data->steeringPower == 1) {
                DrawText(self->text, 0x15e, 0xc0, 4, 1.0f, "ON [LIGHT]");
            } else {
                DrawText(self->text, 0x15e, 0xc0, 2, 1.0f, "ON [NORMAL]");
            }
            if (self->data->camera != 0) {
                DrawText(self->text, 0x15e, 0xd8, 2, 1.0f, "ON");
            } else {
                DrawText(self->text, 0x15e, 0xd8, 4, 1.0f, "OFF");
            }
            if (self->data->speedKmh != 0) {
                DrawText(self->text, 0x15e, 0xf0, 4, 1.0f, "KM/H");
            } else {
                DrawText(self->text, 0x15e, 0xf0, 2, 1.0f, "MPH");
            }
            if (self->data->cabinet == 1) {
                if (self->cursor != 4 || self->blink <= 0x1E) {
                    DrawText(self->text, 0x2a, 0x108, 7, 1.0f, "VS BONUS");
                }
                if (self->data->vsBonus != 0) {
                    DrawText(self->text, 0x15e, 0x108, 4, 1.0f, "ON");
                } else {
                    DrawText(self->text, 0x15e, 0x108, 2, 1.0f, "OFF");
                }
            } else {
                if (self->data->vsBonus != 0) {
                    DrawText(self->text, 0x2a, 0x108, 3, 1.0f, "VS BONUS              ON");
                } else {
                    DrawText(self->text, 0x2a, 0x108, 3, 1.0f, "VS BONUS              OFF");
                }
            }
            if (self->data->itemButtonBlue != 0) {
                if (self->data->itemButtonRed != 0) {
                    DrawText(self->text, 0x15e, 0x120, 2, 1.0f, "BLUE&RED");
                } else {
                    DrawText(self->text, 0x15e, 0x120, 4, 1.0f, "BLUE");
                }
            } else {
                DrawText(self->text, 0x15e, 0x120, 4, 1.0f, "RED");
            }
        }
    }
    return 1;
}
C_REGION_END
#pragma cplusplus on


extern "C" int MonitorTest_Page(TestPage *self, int phase, int arg)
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
            DrawText(self->text, 0x2A, 0xA8, 3, 1.0f, "CAMERA CHECK (WAIT %02d)", g_bootCountdownFrames / 60);
        } else if (self->cursor != 3) {
            DrawText(self->text, 0x2A, 0xA8, 7, 1.0f, "CAMERA CHECK");
        } else if (self->blink <= 0x1E) {
            DrawText(self->text, 0x2A, 0xA8, 7, 1.0f, "CAMERA CHECK");
        }
    }
    return 1;
}


extern "C" int HandleInitialize_Page(TestPage *self, int phase, int arg)
{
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
            self->data->steerCalib = steer;
            self->steer = steer;
            self->data->accelCalib = accel;
            self->accel = accel;
            self->data->brakeCalib = brake;
            self->brake = brake;
            JvsInput_SetSteeringCalibration(self->steer);
            JvsInput_SetAccelCalibration(self->accel);
            JvsInput_SetBrakeCalibration(self->brake);
            self->data->posCalib = StrPcb_GetReceivedPosData(StrPcb_GetInstance());
            StrPcb_SetPositionTarget(StrPcb_GetInstance(), self->data->posCalib);
            Backup_PublishShadowCopy_Inline();
            self->next = 0xC;
            SwitchTest_Page(self, 0, -1);
        }
    }
    if (phase == 2) {
        if (self->ready == 0) {
            if (self->blink <= 0x1E) {
                DrawText(self->text, 0x7E, 0xD8, 7, 1.0f, "HANDLE INITIALIZE WAIT");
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
            DrawText(self->text, 0x177, 0x60, 7, 1.0f, "%+03d", ds / 64);
            DrawText(self->text, 0x177, 0x78, 7, 1.0f, "%03d", da / 64);
            DrawText(self->text, 0x177, 0x90, 7, 1.0f, "%03d", db / 64);
            DrawText(self->text, 0x2A, 0x198, 4, 1.0f, "         GO TO [SWITCH TEST]");
            if (self->status == 2) {
                DrawText(self->text, 0x2A, 0x138, 4, 1.0f, "             !!WARNING!!");
                DrawText(self->text, 0x2A, 0x150, 4, 1.0f, "         PCB INITIALIZE ERROR");
            }
        }
    }
    return 1;
}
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
        self->steer = self->data->steerCalib;
        self->accel = self->data->accelCalib;
        self->brake = self->data->brakeCalib;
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
            DrawText(self->text, 0x134, 0x48, 4, 1.0f, "RED");
            if (self->flash != 0) {
                DrawText(self->text, 0x15E, 0x78, 4, 1.0f, "%d", self->coins);
            } else {
                DrawText(self->text, 0x15E, 0x78, 7, 1.0f, "%d", self->coins);
            }
            if (pl->IsHeld(0x800)) {
                DrawText(self->text, 0x15E, 0x90, 4, 1.0f, "ON");
            } else {
                DrawText(self->text, 0x15E, 0x90, 7, 1.0f, "OFF");
            }
            if (pl->IsHeld(0x1000)) {
                DrawText(self->text, 0x15E, 0xA8, 4, 1.0f, "ON");
            } else {
                DrawText(self->text, 0x15E, 0xA8, 7, 1.0f, "OFF");
            }
            DrawText(self->text, 0x15E, 0xC0, 7, 1.0f, "%d", steer);
            if (steer >= 0x180) {
                DrawText(self->text, 0x1B2, 0xC0, 2, 1.0f, "RIGHT OK");
            }
            if (steer <= -0x180) {
                DrawText(self->text, 0x1B2, 0xC0, 2, 1.0f, "LEFT OK");
            }
            DrawText(self->text, 0x15E, 0xD8, 7, 1.0f, "%d", ac);
            if (ac >= 0x140) {
                DrawText(self->text, 0x1B2, 0xD8, 2, 1.0f, "OK");
            }
            DrawText(self->text, 0x15E, 0xF0, 7, 1.0f, "%d", brake);
            if (brake >= 0x140) {
                DrawText(self->text, 0x1B2, 0xF0, 2, 1.0f, "OK");
            }
            if (pl->IsHeld(0x2000)) {
                DrawText(self->text, 0x15E, 0x108, 4, 1.0f, "ON");
            } else {
                DrawText(self->text, 0x15E, 0x108, 7, 1.0f, "OFF");
            }
            if (pl->IsHeld(0x400)) {
                DrawText(self->text, 0x15E, 0x120, 4, 1.0f, "ON");
            } else {
                DrawText(self->text, 0x15E, 0x120, 7, 1.0f, "OFF");
            }
        }
        SwitchTest_DrawItems((TestPage *)self, (*(MenuItem(*)[]) & g_switchTestMenuItems), -1);
    }
    return 1;
}
#pragma pop


extern "C" int LampTestIndiv_Page(TestPage *self, int phase, int arg)
{
    InputPlayer *pl;
    if (phase == 0) {
        self->cursor = 2;
        self->itemLamp = 0;
        self->cancelLamp = 0;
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
                if (self->itemLamp == 0) {
                    self->itemLamp = 1;
                    StrPcb_SetStatusBits(StrPcb_GetInstance(), 4, 1);
                } else {
                    self->itemLamp = 0;
                    StrPcb_ClearStatusBits(StrPcb_GetInstance(), 4);
                }
            }
            if (self->cursor == 1) {
                if (self->cancelLamp == 0) {
                    self->cancelLamp = 1;
                    StrPcb_SetStatusBits(StrPcb_GetInstance(), 8, 1);
                } else {
                    self->cancelLamp = 0;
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
            if (self->itemLamp == 1) {
                DrawText(self->text, 0x15E, 0x78, 4, 1.0f, "ON");
            } else {
                DrawText(self->text, 0x15E, 0x78, 7, 1.0f, "OFF");
            }
            if (self->cancelLamp == 1) {
                DrawText(self->text, 0x15E, 0x90, 4, 1.0f, "ON");
            } else {
                DrawText(self->text, 0x15E, 0x90, 7, 1.0f, "OFF");
            }
        }
    }
    return 1;
}
#pragma cplusplus off
C_REGION_BEGIN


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
        GXPosition2f32(x0, y0);
        GXColor1u32(0xFFFFFFFF);
        GXTexCoord2f32(u0, v0);
        GXPosition2f32(x1, y0);
        GXColor1u32(0xFFFFFFFF);
        GXTexCoord2f32(u1, v0);
        GXPosition2f32(x1, y1);
        GXColor1u32(0xFFFFFFFF);
        GXTexCoord2f32(u1, v1);
        GXPosition2f32(x0, y1);
        GXColor1u32(0xFFFFFFFF);
        GXTexCoord2f32(u0, v1);
        GXSetChanCtrl((GXChannelID)4, 1, (GXColorSrc)1, (GXColorSrc)1, 1, (GXDiffuseFn)2, (GXAttnFn)2);
        HSD_StateInvalidate(0x7F);
    }
}
C_REGION_END
#pragma cplusplus on


extern "C" int CameraTest_Page(TestPage *self, int phase, int arg)
{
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
                        if (--self->data->namCamOffsetY < -12) {
                            self->data->namCamOffsetY = -12;
                        }
                    } else {
                        if (++self->data->namCamOffsetY > 12) {
                            self->data->namCamOffsetY = 12;
                        }
                    }
                } else {
                    if (self->timer == 0) {
                        if (--self->data->namCamOffsetX < -16) {
                            self->data->namCamOffsetX = -16;
                        }
                    } else {
                        if (++self->data->namCamOffsetX > 16) {
                            self->data->namCamOffsetX = 16;
                        }
                    }
                }
            }
        }
    }
    if (phase == 2 && self->text != 0) {
        if (!StrPcb_IsInErrorState(StrPcb_GetInstance())) {
            if (self->blink <= 0x1E) {
                DrawText(self->text, 0x7E, 0xD8, 7, 1.0f, "CAMERA IP INITIALIZE WAIT");
            }
        } else {
            const char *modes[2] = {"MIRROR", "PHOTO"};
            unsigned char colX;
            unsigned char colY;
            TestPage_DrawItems(self, g_cameraTestItems, -1);
            DrawText(self->text, 0x118, 0x108, 7, 1.0f, "%s", modes[self->sub]);
            colX = 2;
            colY = 2;
            if (self->data->namCamOffsetY != 12) {
                colX = 4;
            }
            if (self->data->namCamOffsetX != -16) {
                colY = 4;
            }
            if (self->timer == -1) {
                if (self->cursor != 0) {
                    DrawText(self->text, 0x2A, 0x150, 7, 1.0f, "V POSITION");
                } else if (self->blink <= 0x1E) {
                    DrawText(self->text, 0x2A, 0x150, 7, 1.0f, "V POSITION");
                }
                DrawText(self->text, 0x2A, 0x150, 7, 1.0f, "                UP    DOWN    [    ]");
                DrawText(self->text, 0x2A, 0x150, colX, 1.0f, "                               % 04d", -self->data->namCamOffsetY);
                if (self->cursor != 1) {
                    DrawText(self->text, 0x2A, 0x168, 7, 1.0f, "H POSITION");
                } else if (self->blink <= 0x1E) {
                    DrawText(self->text, 0x2A, 0x168, 7, 1.0f, "H POSITION");
                }
                DrawText(self->text, 0x2A, 0x168, 7, 1.0f, "                LEFT  RIGHT   [    ]");
                DrawText(self->text, 0x2A, 0x168, colY, 1.0f, "                               % 04d", self->data->namCamOffsetX);
                if (self->cursor != 2) {
                    DrawText(self->text, 0x2A, 0x180, 7, 1.0f, "EXIT");
                } else if (self->blink <= 0x1E) {
                    DrawText(self->text, 0x2A, 0x180, 7, 1.0f, "EXIT");
                }
            } else {
                DrawText(self->text, 0x2A, 0x150, 7, 1.0f, "V POSITION                    [    ]");
                if (self->cursor != 0) {
                    DrawText(self->text, 0x2A, 0x150, 7, 1.0f, "                UP    DOWN");
                } else {
                    if (self->timer != 0) {
                        DrawText(self->text, 0x2A, 0x150, 7, 1.0f, "                UP");
                    } else if (self->blink <= 0x1E) {
                        DrawText(self->text, 0x2A, 0x150, 7, 1.0f, "                UP");
                    }
                    if (self->timer != 1) {
                        DrawText(self->text, 0x2A, 0x150, 7, 1.0f, "                      DOWN");
                    } else if (self->blink <= 0x1E) {
                        DrawText(self->text, 0x2A, 0x150, 7, 1.0f, "                      DOWN");
                    }
                }
                DrawText(self->text, 0x2A, 0x150, colX, 1.0f, "                               % 04d", -self->data->namCamOffsetY);
                DrawText(self->text, 0x2A, 0x168, 7, 1.0f, "H POSITION                    [    ]");
                if (self->cursor != 1) {
                    DrawText(self->text, 0x2A, 0x168, 7, 1.0f, "                LEFT  RIGHT");
                } else {
                    if (self->timer != 0) {
                        DrawText(self->text, 0x2A, 0x168, 7, 1.0f, "                LEFT");
                    } else if (self->blink <= 0x1E) {
                        DrawText(self->text, 0x2A, 0x168, 7, 1.0f, "                LEFT");
                    }
                    if (self->timer != 1) {
                        DrawText(self->text, 0x2A, 0x168, 7, 1.0f, "                      RIGHT");
                    } else if (self->blink <= 0x1E) {
                        DrawText(self->text, 0x2A, 0x168, 7, 1.0f, "                      RIGHT");
                    }
                }
                DrawText(self->text, 0x2A, 0x168, colY, 1.0f, "                               % 04d", self->data->namCamOffsetX);
                DrawText(self->text, 0x2A, 0x180, 7, 1.0f, "EXIT");
            }
            if (g_cameraTestImage != 0) {
                FlashFadeOverlay_Draw_p26(g_cameraTestImage, 98.0f, 2.0f, 542.0f, 286.0f,
                    (float)self->data->namCamOffsetX, (float)self->data->namCamOffsetY);
                SprSlot_ClearAll();
                Sprite_AdvanceAnim((Sprite *)g_testModeSprite, 0.0165f);
                SpriteAnim_Draw((Sprite *)g_testModeSprite);
                SpriteHandle_DrawAllLayersThunk1();
                SpriteHandlePool_GC();
            }
        }
    }
    return 1;
}


extern "C" int LampTest_Page(TestPage *self, int phase, int arg)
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
                delete self->lampTester;
                self->lampTester = 0;
                self->next = 0;
            }
            if (self->sub == -1) {
                self->sub = self->cursor;
                if (self->lampTester != 0) {
                    self->lampTester->Select(self->sub);
                }
            } else {
                self->sub = -1;
            }
        }
        if (self->lampTester != 0) {
            self->lampTester->Update();
        }
    }
    if (phase == 2) {
        if (self->sub == -1) {
            TestPage_DrawItems(self, g_lampTestItems, self->cursor + 1);
        } else if (self->lampTester != 0) {
            self->lampTester->Draw();
        }
        SpriteHandlePool_GC();
    }
    return 1;
}


extern "C" int SpeakerTest_Page(TestPage *self, int phase, int arg)
{
    int streams[2] = {5, 0};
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
                    if (++self->data->volume > 15) {
                        self->data->volume = 0;
                    }
                }
                if (self->cursor == 1) {
                    if (++self->data->effectsVolume > 15) {
                        self->data->effectsVolume = 0;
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
                    clSound_setSystemVolume((self->data->volume << 7) / 15);
                    ClSound_SetGameVolume((self->data->volume << 7) / 15);
                    clSound_setAttractVolume((self->data->effectsVolume << 7) / 15);
                    ClStream_SetBus0Volume(self->data->soundMode);
                    ClStream_SetBus1Volume(self->data->soundOption);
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
            self->timer--;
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
            DrawText(self->text, 0x16C, 0x30, 2, 1.0f, "GREEN");
            DrawText(self->text, 0x2A, 0x60, 7, 1.0f, "VOLUME");
            if (self->data->volume == 12) {
                DrawText(self->text, 0x1DC, 0x60, 2, 1.0f, "%d", self->data->volume);
            } else {
                DrawText(self->text, 0x1DC, 0x60, 4, 1.0f, "%d", self->data->volume);
            }
            if (self->data->effectsVolume == 8) {
                DrawText(self->text, 0x1DC, 0x78, 2, 1.0f, "%d", self->data->effectsVolume);
            } else {
                DrawText(self->text, 0x1DC, 0x78, 4, 1.0f, "%d", self->data->effectsVolume);
            }
            DrawText(self->text, 0x2A, 0x108, 7, 1.0f, "REQUEST");
            if (self->cursor != 6 || self->timer != -1) {
                DrawText(self->text, 0xB6, 0x108, 7, 1.0f, "SONG NO");
            } else if (self->blink <= 0x1E) {
                DrawText(self->text, 0xB6, 0x108, 7, 1.0f, "SONG NO");
            }
            DrawText(self->text, 0x2A, 0x138, 7, 1.0f, "MESSAGE");
            if (self->timer != 0) {
                DrawText(self->text, 0x1DC, 0x108, 7, 1.0f, "%d", self->sub);
                if (self->sub == 0) {
                    DrawText(self->text, 0xB6, 0x138, 7, 1.0f, "NO SOUND");
                } else if (self->sub == 1) {
                    if (self->timer > 0x78) {
                        DrawText(self->text, 0xB6, 0x138, 7, 1.0f, "RIGHT");
                    } else if (self->timer > 0x3C) {
                        DrawText(self->text, 0xB6, 0x138, 7, 1.0f, "LEFT");
                    } else {
                        DrawText(self->text, 0xB6, 0x138, 7, 1.0f, "LEFT+RIGHT");
                    }
                } else if (self->sub == 2) {
                    DrawText(self->text, 0xB6, 0x138, 7, 1.0f, "SAMPLE(GAME)");
                } else {
                    DrawText(self->text, 0xB6, 0x138, 7, 1.0f, "SAMPLE(ATTRACT)");
                }
            } else if (self->blink <= 0x1E) {
                DrawText(self->text, 0x1DC, 0x108, 7, 1.0f, "%d", self->sub);
                if (self->sub == 0) {
                    DrawText(self->text, 0xB6, 0x138, 7, 1.0f, "NO SOUND");
                } else if (self->sub == 1) {
                    if (self->timer > 0x2D) {
                        DrawText(self->text, 0xB6, 0x138, 7, 1.0f, "LEFT");
                    } else if (self->timer > 0x19) {
                        DrawText(self->text, 0xB6, 0x138, 7, 1.0f, "RIGHT");
                    } else {
                        DrawText(self->text, 0xB6, 0x138, 7, 1.0f, "LEFT+RIGHT");
                    }
                } else if (self->sub == 2) {
                    DrawText(self->text, 0xB6, 0x138, 7, 1.0f, "SAMPLE(GAME)");
                } else {
                    DrawText(self->text, 0xB6, 0x138, 7, 1.0f, "SAMPLE(ATTRACT)");
                }
            }
        }
    }
    return 1;
}
extern "C" {

int CardRW_TestTopMenu_Page(TestPage *self, int phase, int arg)
{
    if (phase == 0) {
        self->tick = 0;
        self->error = 1;
        if (arg == -1)
            self->cursor = 9;
        else
            self->cursor = arg;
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
            if (self->error != 1)
                self->state = -2;
            else if (self->state == -2) {
                if (!Sci2Card_BeginSpace())
                    self->state = -1;
                else
                    self->state = 0;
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
            if (!Sci2Card_IsCardInReader())
                self->state = -2;
            else {
                self->state = 5;
                self->tick = (*(CardRWStep(*)[]) & g_cardRwTopSteps)[self->state].run;
            }
            return 1;
        }
        if (self->state >= 1) {
            if (self->tick() == 1) {
                ++self->state;
                self->tick = (*(CardRWStep(*)[]) & g_cardRwTopSteps)[self->state].run;
                if (self->tick == 0) self->state = -2;
            }
            return 1;
        }
        if (input->IsPressed(0x800)) {
            self->blink = 31;
            if (++self->cursor > 9) self->cursor = 0;
        }
        if (input->IsPressed(0x1000)) {
            if (self->cursor == 9)
                self->next = 0;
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
                DrawText(self->text, 84, 264, 7, 1.0f, "PLEASE PRESS TEST BUTTON");
        } else if (g_printFontSent == 0) {
            if (self->blink <= 30)
                DrawText(self->text, 154, 216, 7, 1.0f, "CARD INITIALIZE WAIT");
        } else {
            TestPage_DrawItems((TestPage *)self, g_cardRwTopItems, self->cursor + 1);
        }
    }
    return 1;
}
}

extern "C" int CardRW_CleaningTest_Page(TestPage *self, int phase, int arg)
{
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
                if (self->error != 1)
                    self->step = 0;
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
            DrawText(self->text, 168, 72, 7, 1.0f, "   %02d   %02d   %02d", a, b, c);
        }
        if (!CardRW_ErrorDisplay(self, 1, 1, 0) && self->text != 0) {
            switch (self->step) {
            case 1:
            case 2:
                DrawText(self->text, 84, 192, 7, 1.0f, "STARTING CARD R/W CLEANING");
                if (self->blink <= 30)
                    DrawText(self->text, 84, 240, 7, 1.0f, "PLEASE INSERT CLEANING CARD");
                break;
            case 3:
            case 4:
                DrawText(self->text, 84, 192, 7, 1.0f, "NOW CLEANING");
                if (self->blink <= 30)
                    DrawText(self->text, 84, 240, 7, 1.0f, "PLEASE WAIT A MOMENT");
                break;
            case 5:
            case 6:
                DrawText(self->text, 84, 192, 7, 1.0f, "CLEANING COMPELTED");
                if (self->blink <= 30)
                    DrawText(self->text, 84, 240, 7, 1.0f, "PLEASE REMOVE CLEANING CARD");
                break;
            }
        }
    }
    return 1;
}

extern "C" int CardRW_ReadWriteTest_Page(TestPage *self, int phase, int arg)
{
    if (phase == 0) {
        self->sub = 1;
        self->step = 0;
        self->tick = 0;
        self->error = 1;
        BackupData *backup = self->data;
        self->keptCaptured = backup->captured;
        *(CalendarImage *)&self->keptSavedAt = *(CalendarImage *)&backup->savedAt;
        *(PlayerDataImage *)&self->keptPlayer = *(PlayerDataImage *)&backup->player;
        self->keptPrintCount = backup->printCount;
        self->keptReceiptTest = backup->receiptTest;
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
                if (self->error != 1)
                    self->step = 0;
                else {
                    ++self->step;
                    self->tick = g_readWriteTestSteps[self->step].tick;
                    if (self->tick == 0) {
                        BackupData *backup = self->data;
                        backup->captured = self->keptCaptured;
                        *(CalendarImage *)&backup->savedAt = *(CalendarImage *)&self->keptSavedAt;
                        *(PlayerDataImage *)&backup->player = *(PlayerDataImage *)&self->keptPlayer;
                        backup->printCount = self->keptPrintCount;
                        backup->receiptTest = self->keptReceiptTest;
                        Backup_PublishShadowCopy_Inline();
                        self->next = 5;
                        CardRW_TestTopMenu_Page((struct TestPage *)self, 0, 1);
                    }
                }
            }
        }
    }
    if (phase == 2) {
        ReadWrite_DrawItems(self, g_readWriteTestItems, self->sub + 3);
        if (self->text != 0) {
            unsigned char c, b, a;
            Sci2Card_GetResponseStatus(Sci2Card_Singleton_Get(), &a, &b, &c);
            DrawText(self->text, 168, 72, 7, 1.0f, "   %02d   %02d   %02d", a, b, c);
        }
        if (!CardRW_ErrorDisplay((TestPage *)self, 1, 1, 0) && self->text != 0) {
            switch (self->step) {
            case 1:
            case 2:
                DrawText(self->text, 84, 192, 7, 1.0f, "STARTING CARD READ-WRITE TEST");
                if (self->blink <= 30)
                    DrawText(self->text, 84, 240, 7, 1.0f, "NOW EJECTING CARD");
                break;
            case 3:
            case 4:
            case 5:
            case 6:
                DrawText(self->text, 84, 192, 7, 1.0f, "NOW WRITING AND LOADING DATA");
                if (self->blink <= 30)
                    DrawText(self->text, 84, 240, 7, 1.0f, "PLEASE WAIT A MOMENT");
                break;
            case 7:
            case 8:
                DrawText(self->text, 84, 192, 7, 1.0f, "READ-WRITE TEST COMPLETED");
                if (self->blink <= 30)
                    DrawText(self->text, 84, 240, 7, 1.0f, "PLEASE TAKE CARD");
                break;
            }
        }
    }
    return 1;
}

extern "C" int CardRW_DispenseTest_Page(TestPage *self, int phase, int arg)
{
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
                if (self->error != 1)
                    self->step = 0;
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
            DrawText(self->text, 168, 72, 7, 1.0f, "   %02d   %02d   %02d", a, b, c);
        }
        if (!CardRW_ErrorDisplay(self, 1, 1, 0) && self->text != 0) {
            switch (self->step) {
            case 1:
            case 2:
                DrawText(self->text, 84, 192, 7, 1.0f, "STARTING CARD DISPENSING TEST");
                if (self->blink <= 30)
                    DrawText(self->text, 84, 240, 7, 1.0f, "NOW EJECTING CARD");
                break;
            case 3:
            case 4:
                DrawText(self->text, 84, 192, 7, 1.0f, "CARD DISPENSER TEST COMPLETED");
                if (self->blink <= 30)
                    DrawText(self->text, 84, 240, 7, 1.0f, "PLEASE TAKE CARD");
                break;
            }
        }
    }
    return 1;
}

extern "C" int CardRW_PrintTest_Page(TestPage *self, int phase, int arg)
{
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
                if (self->error != 1)
                    self->step = 0;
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
            DrawText(self->text, 168, 72, 7, 1.0f, "   %02d   %02d   %02d", a, b, c);
        }
        if (!CardRW_ErrorDisplay(self, 1, 1, 0) && self->text != 0) {
            switch (self->step) {
            case 1:
            case 2:
                DrawText(self->text, 84, 192, 7, 1.0f, "STARTING CARD R/W PRINT TEST");
                if (self->blink <= 30)
                    DrawText(self->text, 84, 240, 7, 1.0f, "NOW EJECTING CARD");
                break;
            case 3:
            case 4:
                DrawText(self->text, 84, 192, 7, 1.0f, "NOW PRINTING");
                if (self->blink <= 30)
                    DrawText(self->text, 84, 240, 7, 1.0f, "PLEASE WAIT A MOMENT");
                break;
            case 5:
            case 6:
                DrawText(self->text, 84, 192, 7, 1.0f, "PRINT TEST COMPLETED");
                if (self->blink <= 30)
                    DrawText(self->text, 84, 240, 7, 1.0f, "PLEASE TAKE CARD");
                DrawText(self->text, 84, 288, 7, 1.0f, "PLEASE CHECK CARD PRINTING");
                break;
            }
        }
    }
    return 1;
}

extern "C" int CardDataCheck_UI(TestPage *self, int phase, int arg)
{
    InputPlayer *pl;
    if (phase == 0) {
        self->sub = 1;
        self->step = 0;
        self->tick = 0;
        self->error = 1;
        BackupData *backup = self->data;
        self->keptCaptured = backup->captured;
        *(CalendarImage *)&self->keptSavedAt = *(CalendarImage *)&backup->savedAt;
        *(PlayerDataImage *)&self->keptPlayer = *(PlayerDataImage *)&backup->player;
        self->keptPrintCount = backup->printCount;
        self->keptReceiptTest = backup->receiptTest;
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
                    self->tick = g_cardCheckSteps[self->step].fn;
                    self->error = 1;
                    g_playerData.Reset(1);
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
            if (self->tick() == 1) {
                if (g_cardCheckSteps[self->step].checkError) {
                    self->error = Sci2Card_GetPrintErrorCode();
                }
                if (self->step == 2 && !Sci2Card_IsCardInReader()) {
                    self->step = 0;
                }
                self->step++;
                self->tick = g_cardCheckSteps[self->step].fn;
            }
        } else {
            unsigned char done = 1;
            if (CardRW_ErrorDisplay(self, 0, 1, 0) && !pl->IsPressed(0x1000)) {
                done = 0;
            }
            if (!CardDataCheck_IsError(self) || done) {
                BackupData *backup = self->data;
                backup->captured = self->keptCaptured;
                *(CalendarImage *)&backup->savedAt = *(CalendarImage *)&self->keptSavedAt;
                *(PlayerDataImage *)&backup->player = *(PlayerDataImage *)&self->keptPlayer;
                backup->printCount = self->keptPrintCount;
                backup->receiptTest = self->keptReceiptTest;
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
            DrawText(self->text, 0xA8, 0x48, 7, 1.0f, "   %02d   %02d   %02d", a, b, c);
        }
        if (!CardRW_ErrorDisplay(self, 1, 1, 1) && self->text != 0) {
            switch (self->step) {
            case 1:
            case 2:
                DrawText(self->text, 0x54, 0xC0, 7, 1.0f, "STARTING CARD DATA CHECK");
                if (self->blink <= 0x1E) {
                    DrawText(self->text, 0x54, 0xF0, 7, 1.0f, "PLEASE INSERT CARD");
                }
                break;
            case 3:
            case 4:
                DrawText(self->text, 0x54, 0xC0, 7, 1.0f, "NOW CHECKING");
                if (self->blink <= 0x1E) {
                    DrawText(self->text, 0x54, 0xF0, 7, 1.0f, "PLEASE WAIT A MOMENT");
                }
                break;
            case 5:
            case 6:
                if (g_playerData.legacyCard) {
                    DrawText(self->text, 0x54, 0xC0, 7, 1.0f, "THIS CARD IS A SPECIAL CARD");
                } else if (g_playerData.update) {
                    DrawText(self->text, 0x54, 0xC0, 7, 1.0f, "THIS CARD IS NO LONGER VALID");
                } else {
                    DrawText(self->text, 0x54, 0xC0, 7, 1.0f, "THIS CARD IS A GAME CARD");
                }
                if (self->blink <= 0x1E) {
                    DrawText(self->text, 0x54, 0xF0, 7, 1.0f, "PLEASE TAKE CARD");
                }
                break;
            }
        }
    }
    return 1;
}


extern "C" int CardDataTransfer_UI(TestPage *self, int phase, int arg)
{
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
            if (self->tick() == 1) {
                if (self->failed == 0 && g_cardTransferSteps[self->step].checkError) {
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
                self->step++;
                self->tick = g_cardTransferSteps[self->step].fn;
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
            DrawText(self->text, 0xA8, 0x48, 7, 1.0f, "   %02d   %02d   %02d", a, b, c);
        }
        if (!CardRW_ErrorDisplay(self, 1, 1, 1) && self->text != 0) {
            DrawText(self->text, 0x2A, 0x60, 4, 1.0f, "             !!!CAUTION!!!      ");
            DrawText(self->text, 0x2A, 0x78, 4, 1.0f, "       ONCE DATA TRANSFER BEGINS,");
            DrawText(self->text, 0x2A, 0x90, 4, 1.0f, "     OLD CARD DATA WILL BE DELETED");
            switch (self->step) {
            case 1:
            case 2:
                DrawText(self->text, 0x54, 0x108, 7, 1.0f, "STARTING CARD DATA TRANSFER");
                if (self->blink <= 0x1E) {
                    DrawText(self->text, 0x54, 0x138, 7, 1.0f, "PLEASE INSERT CARD");
                }
                break;
            case 3:
            case 4:
            case 5:
            case 6:
            case 7:
            case 8:
                DrawText(self->text, 0x54, 0x108, 7, 1.0f, "NOW LOADING CARD DATA");
                if (self->blink <= 0x1E) {
                    DrawText(self->text, 0x54, 0x138, 7, 1.0f, "PLEASE WAIT A MOMENT");
                }
                break;
            case 9:
            case 10:
                DrawText(self->text, 0x54, 0x108, 7, 1.0f, "DATA LOAD COMPLETED");
                if (self->blink <= 0x1E) {
                    DrawText(self->text, 0x54, 0x138, 7, 1.0f, "PLEASE TAKE CARD");
                }
                break;
            case 11:
            case 12:
            case 13:
            case 14:
            case 15:
            case 16:
                DrawText(self->text, 0x54, 0x108, 7, 1.0f, "NOW WRITING DATA");
                if (self->blink <= 0x1E) {
                    DrawText(self->text, 0x54, 0x120, 7, 1.0f, "PLEASE WAIT A MOMENT");
                }
                break;
            case 17:
            case 18:
                if (self->error == 1) {
                    DrawText(self->text, 0x54, 0x108, 7, 1.0f, "DATA TRANSFER COMPLETED");
                }
                if (self->blink <= 0x1E) {
                    DrawText(self->text, 0x54, 0x120, 7, 1.0f, "PLEASE TAKE CARD");
                }
                break;
            }
        }
    }
    return 1;
}

extern "C" int CardRW_DataRepair_Page(TestPage *self, int phase, int arg)
{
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
            DrawText(self->text, 168, 72, 7, 1.0f, "   %02d   %02d   %02d", a, b, c);
        }
        if (self->text != 0) {
            BackupData *backup = Repair_GetBackup(self);
            if (backup->captured == 1) {
                DrawText(self->text, 252, 96, 7, 1.0f, "%04d/%02d/%02d %02d:%02d", backup->savedAt.year,
                    backup->savedAt.mon + 1, backup->savedAt.mday, backup->savedAt.hour, backup->savedAt.min);
            } else if (self->blink <= 30) {
                DrawText(self->text, 252, 96, 7, 1.0f, "NO DATA");
            }
            if (!CardRW_ErrorDisplay(self, 1, 1, 0)) {
                if (self->step >= 100) {
                    if (self->blink <= 30)
                        DrawText(self->text, 84, 192, 7, 1.0f, "BACKUP DATA IS NOT AVAILABLE");
                    if (self->blink <= 30)
                        DrawText(self->text, 84, 240, 7, 1.0f, "CARD DATA CAN NOT RESTORE");
                } else {
                    switch (self->step) {
                    case 1:
                    case 2:
                        DrawText(self->text, 84, 192, 7, 1.0f, "STARTING CARD DATA REPAIR");
                        if (self->blink <= 30)
                            DrawText(self->text, 84, 240, 7, 1.0f, "PLEASE INSERT CARD");
                        break;
                    case 3:
                    case 4:
                    case 5:
                    case 6:
                        DrawText(self->text, 84, 192, 7, 1.0f, "NOW WRITING CARD DATA");
                        if (self->blink <= 30)
                            DrawText(self->text, 84, 240, 7, 1.0f, "PLEASE WAIT A MOMENT");
                        break;
                    case 7:
                    case 8:
                        if (self->error == 1)
                            DrawText(self->text, 84, 192, 7, 1.0f, "CARD DATA REPAIR COMPLETED");
                        if (self->blink <= 30)
                            DrawText(self->text, 84, 240, 7, 1.0f, "PLEASE TAKE CARD");
                        break;
                    }
                }
            }
        }
    }
    return 1;
}

extern "C" int CardRW_Reprint_Page(TestPage *self, int phase, int arg)
{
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
            DrawText(self->text, 168, 72, 7, 1.0f, "   %02d   %02d   %02d", a, b, c);
        }
        if (!CardRW_ErrorDisplay(self, 1, 1, 1) && self->text != 0) {
            switch (self->step) {
            case 1:
            case 2:
                DrawText(self->text, 84, 192, 7, 1.0f, "STARTING CARD REPRINT");
                if (self->blink <= 30)
                    DrawText(self->text, 84, 240, 7, 1.0f, "PLEASE INSERT CARD");
                break;
            case 3:
            case 4:
            case 5:
            case 6:
                DrawText(self->text, 84, 192, 7, 1.0f, "NOW PRINTING");
                if (self->blink <= 30)
                    DrawText(self->text, 84, 240, 7, 1.0f, "PLEASE WAIT A MOMENT");
                break;
            case 7:
            case 8:
                DrawText(self->text, 84, 192, 7, 1.0f, "CARD REPRINT COMPLETED");
                if (self->blink <= 30)
                    DrawText(self->text, 84, 240, 7, 1.0f, "PLEASE TAKE CARD");
                DrawText(self->text, 84, 288, 7, 1.0f, "PLEASE CHECK CARD PRINTING");
                break;
            }
        }
    }
    return 1;
}

extern "C" int CardRW_HardwareInit_Page(TestPage *self, int phase, int arg)
{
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
                if (Sci2Card_IsStatusOkNonTerm(card))
                    ++self->step;
                else {
                    if (Sci2Card_IsRetryExhausted(card) == 1)
                        self->initError = 1;
                    else if (Sci2Card_IsStatus2Two(card) == 1)
                        self->initError = 2;
                    else if (Sci2Card_IsStatus2Three(card) == 1)
                        self->initError = 3;
                    else if (Sci2Card_IsStatus2Five(card) == 1)
                        self->initError = 4;
                    else if (Sci2Card_IsStatus2A(card) == 1)
                        self->initError = 5;
                    else if (Sci2Card_IsStatus3Five(card) == 1)
                        self->initError = 6;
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
            DrawText(self->text, 168, 72, 7, 1.0f, "   %02d   %02d   %02d", a, b, c);
        }
        if (!CardRW_ErrorDisplay(self, 1, 1, 0) && self->text != 0) {
            if (self->step == 1 || self->step == 2 || self->step == 3 || self->step == 4) {
                DrawText(self->text, 84, 192, 7, 1.0f, "NOW INITIALIZING");
                if (self->blink <= 30)
                    DrawText(self->text, 84, 240, 7, 1.0f, "PLEASE WAIT A MOMENT");
            } else if (self->step >= 5) {
                if (self->initError == 0) {
                    DrawText(self->text, 84, 192, 7, 1.0f, "INITIALIZATION COMPLETED");
                } else {
                    DrawText(self->text, 84, 168, 7, 1.0f, "E5%d", self->initError);
                    if (self->initError == 1)
                        DrawText(self->text, 84, 192, 7, 1.0f, "CARD R/W LINK ERROR");
                    if (self->initError == 2)
                        DrawText(self->text, 84, 192, 7, 1.0f, "CARD R/W DATA WRITE ERROR");
                    if (self->initError == 3)
                        DrawText(self->text, 84, 192, 7, 1.0f, "CARD R/W CARD JAM ERROR");
                    if (self->initError == 4)
                        DrawText(self->text, 84, 192, 7, 1.0f, "CARD R/W PRINTER ERROR");
                    if (self->initError == 5)
                        DrawText(self->text, 84, 192, 7, 1.0f, "CARD R/W SYSTEM ERROR");
                    if (self->initError == 6)
                        DrawText(self->text, 84, 192, 7, 1.0f, "CARD R/W CARD EMPTY");
                    if (self->blink <= 30)
                        DrawText(self->text, 84, 240, 7, 1.0f, "PLEASE PRESS TEST BUTTON");
                }
            }
        }
    }
    return 1;
}

extern "C" int CardRW_Renew_Page(TestPage *self, int phase, int arg)
{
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
            DrawText(self->text, 168, 72, 7, 1.0f, "   %02d   %02d   %02d", a, b, c);
        }
        if (!CardRW_ErrorDisplay(self, 1, 1, 1) && self->text != 0) {
            switch (self->step) {
            case 1:
            case 2:
                DrawText(self->text, 84, 264, 7, 1.0f, "STARTING CARD RENEW");
                if (self->blink <= 30)
                    DrawText(self->text, 84, 312, 7, 1.0f, "PLEASE INSERT CARD");
                break;
            case 3:
            case 4:
                DrawText(self->text, 84, 264, 7, 1.0f, "NOW LOADING CARD DATA");
                if (self->blink <= 30)
                    DrawText(self->text, 84, 312, 7, 1.0f, "PLEASE WAIT A MOMENT");
                break;
            case 5:
            case 6:
                DrawText(self->text, 84, 264, 7, 1.0f, "DATA LOAD COMPLETED");
                if (self->blink <= 30)
                    DrawText(self->text, 84, 312, 7, 1.0f, "PLEASE TAKE CARD");
                break;
            case 7:
            case 8:
            case 9:
            case 10:
            case 11:
            case 12:
                DrawText(self->text, 84, 264, 7, 1.0f, "NOW WRITING DATA");
                if (self->blink <= 30)
                    DrawText(self->text, 84, 288, 7, 1.0f, "PLEASE WAIT A MOMENT");
                break;
            case 13:
            case 14:
                if (self->error == 1)
                    DrawText(self->text, 84, 264, 7, 1.0f, "CARD RENEW COMPLETED");
                if (self->blink <= 30)
                    DrawText(self->text, 84, 288, 7, 1.0f, "PLEASE TAKE CARD");
                break;
            }
        }
    }
    return 1;
}


extern "C" int CardCreate_Page(TestPage *self, int phase, int arg)
{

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
                    g_playerData.Construct(st->character, st->cc[0], st->cc[1], st->cc[2],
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
            DrawText(text, 0xE, 0x18, 7, 1.0f, "CARD CREATE");
            DrawText(text, 0x1C, 0x48, 7, 1.0f, "CHR           %s", s_cardCreateCharacterNames[st->character]);
            DrawText(text, 0x1C, 0x60, 7, 1.0f, "50CC CLEAR    %s", s_cardCreateCc0Names[st->cc[0]]);
            DrawText(text, 0x1C, 0x78, 7, 1.0f, "100CC CLEAR   %s", s_cardCreateCc1Names[st->cc[1]]);
            DrawText(text, 0x1C, 0x90, 7, 1.0f, "150CC CLEAR   %s", s_cardCreateCc2Names[st->cc[2]]);
            DrawText(text, 0x1C, 0xA8, 7, 1.0f, "USED          %s", g_cardCreateUsedNames[st->flag[0] != 0]);
            DrawText(text, 0x1C, 0xC0, 7, 1.0f, "GOLD          %s", g_cardCreateGoldNames[st->flag[1] != 0]);
            DrawText(text, 0x1C, 0xD8, 7, 1.0f, "LOCATION TEST %s", g_cardCreateLocTestNames[st->flag[2] != 0]);
            DrawText(text, 0x1C, 0xF0, 7, 1.0f, "WINS          %d", s_cardCreateWins[st->rank]);
            if (st->coins <= 0) {
                coins = 0;
            } else {
                coins = st->coins * 100 - 1;
            }
            DrawText(text, 0x1C, 0x108, 7, 1.0f, "MILAGE        %d", coins);
            DrawText(text, 0x1C, 0x120, 7, 1.0f, "NORMAL ITEM   %s", g_cardCreateItemModeNames[st->extra != 0]);
            DrawText(text, 0x1C, 0x138, 7, 1.0f, "EXIT");
            if (st->cursor == 10) {
                y = 0x138;
            } else {
                y = (st->cursor + 3) * 24;
            }
            st->timer &= 0x1F;
            if (st->timer < 0x18) {
                DrawText(text, 0xE, y, 7, 1.0f, "*");
            }
        }
    }
    return 1;
}


extern "C" int CabinetSetting_Page(TestPage *self, int phase, int arg)
{
    InputPlayer *pl;
    BackupData *cs;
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
                cs = self->data;
                if (cs->freeCardBuy != 0) {
                    cs->freeCardBuy = 0;
                } else {
                    cs->freeCardBuy = 1;
                }
            }
            if (self->cursor == 1) {
                cs = self->data;
                if (cs->freeCardRenew != 0) {
                    cs->freeCardRenew = 0;
                } else {
                    cs->freeCardRenew = 1;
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
            DrawText(self->text, 0x16C, 0x30, 2, 1.0f, "GREEN");
            if (self->data->freeCardBuy != 0) {
                DrawText(self->text, 0x1DC, 0x60, 4, 1.0f, "ON");
            } else {
                DrawText(self->text, 0x1DC, 0x60, 2, 1.0f, "OFF");
            }
            if (self->data->freeCardRenew != 0) {
                DrawText(self->text, 0x1DC, 0x78, 4, 1.0f, "ON");
            } else {
                DrawText(self->text, 0x1DC, 0x78, 2, 1.0f, "OFF");
            }
        }
    }
    return 1;
}


extern "C" int ClockSetting_Page(TestPage *self, int phase, int arg)
{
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
                    if (++self->data->schedule[self->cursor].hour > 0x18) {
                        self->data->schedule[self->cursor].hour = 0;
                    }
                } else if ((self->data->schedule[self->cursor].minute += 15) >= 60) {
                    self->data->schedule[self->cursor].minute = 0;
                }
            }
            if (pl->IsPressed(0x1000)) {
                if (self->sub == 1 && self->data->schedule[self->cursor].hour == 0) {
                    self->sub = 0;
                } else {
                    self->sub = (self->sub + 1) % 3;
                }
            }
        }
    }
    if (phase == 2) {
        const char *days[7] = {"SUN", "MON", "TUE", "WED", "THU", "FRI", "SAT"};
        TestPage_DrawItems(self, g_clockSettingItems, -1);
        if (self->text != 0) {
            for (i = 0; i < 7; i++) {
                if (i != self->cursor || self->sub != 0 || self->blink <= 0x1E) {
                    DrawText(self->text, 0x2A, (i + 5) * 24, 7, 1.0f, "%s", days[i]);
                }
                y = (i + 5) * 24;
                DrawText(self->text, 0x7E, y, 7, 1.0f, ":");
                if (i != self->cursor || self->sub != 1 || self->blink <= 0x1E) {
                    int h = self->data->schedule[i].hour;
                    if (self->data->schedule[i].hour == 0) {
                        DrawText(self->text, 0xE0, y, 7, 1.0f, "OFF");
                    } else {
                        DrawText(self->text, 0xE0, y, 4, 1.0f, "%2d", h);
                    }
                }
                if (self->data->schedule[i].hour != 0) {
                    DrawText(self->text, 0xFC, y, 4, 1.0f, ":");
                }
                if (i != self->cursor || self->sub != 2 || self->blink <= 0x1E) {
                    if (self->data->schedule[i].hour != 0) {
                        DrawText(self->text, 0x10A, y, 4, 1.0f, "%02d", self->data->schedule[i].minute);
                    }
                }
                if (self->data->schedule[i].hour != 0) {
                    int h = self->data->schedule[i].hour;
                    int m = self->data->schedule[i].minute;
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
                    DrawText(self->text, 0x142, y, 7, 1.0f, "%2d:%02d - %2d:%02d", startH, startM, endH, endM);
                }
            }
            if (self->cursor != 7 || self->blink <= 0x1E) {
                DrawText(self->text, 0x2A, 0x138, 7, 1.0f, "EXIT");
            }
            OSTicksToCalendarTime(OSGetTime(), &t);
            DrawText(self->text, 0xE0, 0x48, 7, 1.0f, "%04d/%02d/%02d  %s  %02d:%02d:%02d", t.year, t.mon + 1, t.mday,
                days[t.wday], t.hour, t.min, t.sec);
        }
    }
    return 1;
}


extern "C" int OperationTime_Page(TestPage *self, int phase, int arg)
{
    InputPlayer *pl;
    PlayStats *st;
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
                Bookkeeping_CardPage((TestPage *)self, 0, -1);
            } else {
                self->next = 0;
            }
        }
    }
    if (phase == 2) {
        TestPage_DrawItems(self, g_operationTimeItems, self->cursor + 8);
        if (self->text != 0) {
            life = OperationClock_GetLifetimeSeconds();
            st = &self->data->stats;
            play = st->playSeconds;
            avg = play / st->playCount;
            ratio = (float)play / (float)life;
            if (life == 0) {
                ratio = 0.0f;
            }
            if (st->playCount == 0) {
                avg = 0;
            }
            OperationTime_DrawHMS(self, 0x30, life);
            OperationTime_DrawHMS(self, 0x48, play);
            OperationTime_DrawHMS(self, 0x60, avg);
            DrawText(self->text, 0x1A4, 0x78, 7, 1.0f, "%05.1f%%", 100.0f * ratio);
            DrawText(self->text, 0x1A4, 0x90, 7, 1.0f, "%08d", self->data->stats.playCount);
            DrawText(self->text, 0x1A4, 0xA8, 7, 1.0f, "%08d", self->data->stats.coinsInserted);
            DrawText(self->text, 0x1A4, 0xC0, 7, 1.0f, "%08d", self->data->stats.serviceCredits);
        }
    }
    return 1;
}
extern "C" {

int Bookkeeping_CardPage(TestPage *self, int phase, int arg)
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
                Bookkeeping_GrandPrixPage(self, 0, -1);
            } else
                self->next = 0;
        }
    }
    if (phase == 2) {
        BackupData *data = self->data;
        unsigned int total = data->stats.playCount;
        float cardShare = (float)data->stats.cardPlays / (float)total;
        float outShare = (float)data->stats.cardOuts / (float)total;
        float gp50Share = (float)data->stats.gpByCc[0] / (float)total;
        float gp100Share = (float)data->stats.gpByCc[1] / (float)total;
        float gp150Share = (float)data->stats.gpByCc[2] / (float)total;
        float vs50Share = (float)data->stats.vsByCc[0] / (float)total;
        float vs100Share = (float)data->stats.vsByCc[1] / (float)total;
        float vs150Share = (float)data->stats.vsByCc[2] / (float)total;
        float ta100Share = (float)data->stats.ta100cc / (float)total;
        float ta150Share = (float)data->stats.ta150cc / (float)total;
        int row;
        if (total == 0) {
            cardShare = outShare = ta100Share = ta150Share = vs50Share = vs100Share = vs150Share = gp50Share = gp100Share = gp150Share = 0.0f;
        }
        if (self->variant != 2) {
            TestPage_DrawItems(self, g_bookkeepingCardItems, self->cursor + 15);
            DrawText(self->text, 420, 48, 7, 1.0f, "%08d", self->data->stats.cardPlays);
            DrawText(self->text, 420, 72, 7, 1.0f, "%05.1f%%", 100.0f * cardShare);
            DrawText(self->text, 420, 96, 7, 1.0f, "%08d", self->data->stats.cardOuts);
            DrawText(self->text, 420, 120, 7, 1.0f, "%05.1f%%", 100.0f * outShare);
            DrawText(self->text, 420, 144, 7, 1.0f, "%08d", self->data->stats.cardRewrites);
            row = 8;
        } else {
            TestPage_DrawItems(self, g_bookkeepingCardItemsV2, self->cursor + 10);
            row = 3;
        }
        DrawText(self->text, 420, row * 24, 7, 1.0f, "%05.1f%%", 100.0f * gp50Share);
        DrawText(self->text, 420, (row + 1) * 24, 7, 1.0f, "%05.1f%%", 100.0f * gp100Share);
        DrawText(self->text, 420, (row + 2) * 24, 7, 1.0f, "%05.1f%%", 100.0f * gp150Share);
        DrawText(self->text, 420, (row + 3) * 24, 7, 1.0f, "%05.1f%%", 100.0f * vs50Share);
        DrawText(self->text, 420, (row + 4) * 24, 7, 1.0f, "%05.1f%%", 100.0f * vs100Share);
        DrawText(self->text, 420, (row + 5) * 24, 7, 1.0f, "%05.1f%%", 100.0f * vs150Share);
        DrawText(self->text, 420, (row + 6) * 24, 7, 1.0f, "%05.1f%%", 100.0f * ta100Share);
        DrawText(self->text, 420, (row + 7) * 24, 7, 1.0f, "%05.1f%%", 100.0f * ta150Share);
    }
    return 1;
}
}


extern "C" int Bookkeeping_GrandPrixPage(TestPage *self, int phase, int arg)
{
    InputPlayer *pl;
    PlayStats *st;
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
                Bookkeeping_VersusPage((TestPage *)self, 0, -1);
            } else {
                self->next = 0;
            }
        }
    }
    if (phase == 2) {
        st = &self->data->stats;
        total = st->gpByCc[0] + st->gpByCc[1] + st->gpByCc[2];
        ratio = (float)st->gpCardPlays / (float)total;
        if (total == 0) {
            ratio = 0.0f;
        }
        if (self->variant != 2) {
            TestPage_DrawItems(self, g_bookkeepingGpItems, self->cursor + 10);
            DrawText(self->text, 0x1A4, 0x60, 7, 1.0f, "%05.1f%%", 100.0f * ratio);
            row = 6;
        } else {
            TestPage_DrawItems(self, g_bookkeepingGpItemsV2, self->cursor + 9);
            row = 5;
        }
        DrawText(self->text, 0x1A4, 0x48, 7, 1.0f, "%08d", total);
        DrawText(self->text, 0x1C0, row * 24, 7, 1.0f, "%04d", self->data->stats.allCups3rd[0]);
        DrawText(self->text, 0x1C0, (row + 1) * 24, 7, 1.0f, "%04d", self->data->stats.allCups3rd[1]);
        DrawText(self->text, 0x1C0, (row + 2) * 24, 7, 1.0f, "%04d", self->data->stats.allCups3rd[2]);
        DrawText(self->text, 0x1C0, (row + 4) * 24, 7, 1.0f, "%04d", self->data->stats.allCupsFinal[0]);
        DrawText(self->text, 0x1C0, (row + 5) * 24, 7, 1.0f, "%04d", self->data->stats.allCupsFinal[1]);
        DrawText(self->text, 0x1C0, (row + 6) * 24, 7, 1.0f, "%04d", self->data->stats.allCupsFinal[2]);
    }
    return 1;
}
extern "C" {

int Bookkeeping_VersusPage(TestPage *self, int phase, int arg)
{
    char *tables = (*(char(*)[]) & s_cardCreateCc0Names);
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
                Bookkeeping_TimeAttackPage(self, 0, -1);
            } else
                self->next = 0;
        }
    }
    if (phase == 2) {
        float total = (float)VersusPlayCount(self);
        PlayStats *stats = &self->data->stats;
        float ratio0 = (float)stats->vsCardPlays / total;
        float ratio1 = (float)stats->vsPlays[0][0] / total;
        float ratio2 = (float)stats->vsPlays[0][1] / total;
        float ratio3 = (float)stats->vsPlays[0][2] / total;
        float ratio4 = (float)stats->vsPlays[0][3] / total;
        float ratio5 = (float)stats->vsPlays[1][0] / total;
        float ratio6 = (float)stats->vsPlays[1][1] / total;
        float ratio7 = (float)stats->vsPlays[1][2] / total;
        float ratio8 = (float)stats->vsPlays[1][3] / total;
        float ratio9 = (float)stats->vsPlays[2][0] / total;
        float ratio10 = (float)stats->vsPlays[2][1] / total;
        float ratio11 = (float)stats->vsPlays[2][2] / total;
        float ratio12 = (float)stats->vsPlays[2][3] / total;
        float ratio13 = (float)stats->vsPlays[3][0] / total;
        float ratio14 = (float)stats->vsPlays[3][1] / total;
        float ratio15 = (float)stats->vsPlays[3][2] / total;
        float ratio16 = (float)stats->vsPlays[3][3] / total;
        float ratio17 = (float)stats->vsPlays[4][0] / total;
        float ratio18 = (float)stats->vsPlays[4][1] / total;
        float ratio19 = (float)stats->vsPlays[4][2] / total;
        float ratio20 = (float)stats->vsPlays[4][3] / total;
        float ratio21 = (float)stats->vsPlays[5][0] / total;
        float ratio22 = (float)stats->vsPlays[5][1] / total;
        float ratio23 = (float)stats->vsPlays[5][2] / total;
        float ratio24 = (float)stats->vsPlays[5][3] / total;
        float ratio25 = (float)stats->vsPlays[6][0] / total;
        float ratio26 = (float)stats->vsPlays[6][1] / total;
        float ratio27 = (float)stats->vsPlays[6][2] / total;
        float ratio28 = (float)stats->vsPlays[6][3] / total;
        float ratio29 = (float)stats->vsPlays[7][0] / total;
        float ratio30 = (float)stats->vsPlays[7][1] / total;
        float ratio31 = (float)stats->vsPlays[7][2] / total;
        float ratio32 = (float)stats->vsPlays[7][3] / total;
        int row;
        if (0.0f == total) {
            ratio0 = 0.0f;
            ratio1 = ratio2 = ratio3 = ratio4 = ratio5 = ratio6 = ratio7 = ratio8 = 0.0f;
            ratio9 = ratio10 = ratio11 = ratio12 = ratio13 = ratio14 = ratio15 = ratio16 = 0.0f;
            ratio17 = ratio18 = ratio19 = ratio20 = ratio21 = ratio22 = ratio23 = ratio24 = 0.0f;
            ratio25 = ratio26 = ratio27 = ratio28 = ratio29 = ratio30 = ratio31 = ratio32 = 0.0f;
        }
        if (self->variant != 2) {
            if (self->variant == 0)
                TestPage_DrawItems(self, (MenuItem *)(tables + 0x12A4), self->cursor + 13);
            else
                TestPage_DrawItems(self, (MenuItem *)(tables + 0x137C), self->cursor + 13);
            DrawText(self->text, 420, 72, 7, 1.0f, "%08d", (int)total);
            DrawText(self->text, 420, 96, 7, 1.0f, "%05.1f%%", 100.0f * ratio0);
            row = 8;
        } else {
            TestPage_DrawItems(self, (MenuItem *)(tables + 0x1454), self->cursor + 12);
            DrawText(self->text, 420, 72, 7, 1.0f, "%08d", total);
            row = 6;
        }
        DrawText(self->text, 126, (row) * 24, 7, 1.0f, "%05.1f%%, %05.1f%%, %05.1f%%, %05.1f%%", 100.0f * ratio25, 100.0f * ratio26, 100.0f * ratio27, 100.0f * ratio28);
        DrawText(self->text, 126, (row + 1) * 24, 7, 1.0f, "%05.1f%%, %05.1f%%, %05.1f%%, %05.1f%%", 100.0f * ratio1, 100.0f * ratio2, 100.0f * ratio3, 100.0f * ratio4);
        DrawText(self->text, 126, (row + 2) * 24, 7, 1.0f, "%05.1f%%, %05.1f%%, %05.1f%%, %05.1f%%", 100.0f * ratio29, 100.0f * ratio30, 100.0f * ratio31, 100.0f * ratio32);
        DrawText(self->text, 126, (row + 3) * 24, 7, 1.0f, "%05.1f%%, %05.1f%%, %05.1f%%, %05.1f%%", 100.0f * ratio5, 100.0f * ratio6, 100.0f * ratio7, 100.0f * ratio8);
        DrawText(self->text, 126, (row + 4) * 24, 7, 1.0f, "%05.1f%%, %05.1f%%, %05.1f%%, %05.1f%%", 100.0f * ratio9, 100.0f * ratio10, 100.0f * ratio11, 100.0f * ratio12);
        DrawText(self->text, 126, (row + 5) * 24, 7, 1.0f, "%05.1f%%, %05.1f%%, %05.1f%%, %05.1f%%", 100.0f * ratio13, 100.0f * ratio14, 100.0f * ratio15, 100.0f * ratio16);
        DrawText(self->text, 126, (row + 6) * 24, 7, 1.0f, "%05.1f%%, %05.1f%%, %05.1f%%, %05.1f%%", 100.0f * ratio17, 100.0f * ratio18, 100.0f * ratio19, 100.0f * ratio20);
        DrawText(self->text, 126, (row + 7) * 24, 7, 1.0f, "%05.1f%%, %05.1f%%, %05.1f%%, %05.1f%%", 100.0f * ratio21, 100.0f * ratio22, 100.0f * ratio23, 100.0f * ratio24);
    }
    return 1;
}
}


extern "C" int Bookkeeping_TimeAttackPage(TestPage *self, int phase, int unused)
{
    char *tables = (*(char(*)[]) & s_cardCreateCc0Names);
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
                Bookkeeping_StaffGhostPage(self, 0, -1);
            } else
                self->next = 0;
        }
    }
    if (phase == 2) {
        PlayStats *stats = &self->data->stats;
        float total = (float)(stats->ta100cc + stats->ta150cc);
        float ratio0 = (float)stats->taCardPlays / total;
        float ratio1 = (float)stats->ta[0][0].plays / total;
        float ratio2 = (float)stats->ta[0][1].plays / total;
        float ratio3 = (float)stats->ta[0][2].plays / total;
        float ratio4 = (float)stats->ta[0][3].plays / total;
        float ratio5 = (float)stats->ta[1][0].plays / total;
        float ratio6 = (float)stats->ta[1][1].plays / total;
        float ratio7 = (float)stats->ta[1][2].plays / total;
        float ratio8 = (float)stats->ta[1][3].plays / total;
        float ratio9 = (float)stats->ta[2][0].plays / total;
        float ratio10 = (float)stats->ta[2][1].plays / total;
        float ratio11 = (float)stats->ta[2][2].plays / total;
        float ratio12 = (float)stats->ta[2][3].plays / total;
        float ratio13 = (float)stats->ta[3][0].plays / total;
        float ratio14 = (float)stats->ta[3][1].plays / total;
        float ratio15 = (float)stats->ta[3][2].plays / total;
        float ratio16 = (float)stats->ta[3][3].plays / total;
        float ratio17 = (float)stats->ta[4][0].plays / total;
        float ratio18 = (float)stats->ta[4][1].plays / total;
        float ratio19 = (float)stats->ta[4][2].plays / total;
        float ratio20 = (float)stats->ta[4][3].plays / total;
        float ratio21 = (float)stats->ta[5][0].plays / total;
        float ratio22 = (float)stats->ta[5][1].plays / total;
        float ratio23 = (float)stats->ta[5][2].plays / total;
        float ratio24 = (float)stats->ta[5][3].plays / total;
        float ratio25 = (float)stats->ta[6][0].plays / total;
        float ratio26 = (float)stats->ta[6][1].plays / total;
        float ratio27 = (float)stats->ta[6][2].plays / total;
        float ratio28 = (float)stats->ta[6][3].plays / total;
        float ratio29 = (float)stats->ta[7][0].plays / total;
        float ratio30 = (float)stats->ta[7][1].plays / total;
        float ratio31 = (float)stats->ta[7][2].plays / total;
        float ratio32 = (float)stats->ta[7][3].plays / total;
        if (0.0f == total) {
            ratio0 = 0.0f;
            ratio1 = ratio2 = ratio3 = ratio4 = ratio5 = ratio6 = ratio7 = ratio8 = 0.0f;
            ratio9 = ratio10 = ratio11 = ratio12 = ratio13 = ratio14 = ratio15 = ratio16 = 0.0f;
            ratio17 = ratio18 = ratio19 = ratio20 = ratio21 = ratio22 = ratio23 = ratio24 = 0.0f;
            ratio25 = ratio26 = ratio27 = ratio28 = ratio29 = ratio30 = ratio31 = ratio32 = 0.0f;
        }
        int row;
        if (self->variant != 2) {
            if (self->variant == 0)
                TestPage_DrawItems(self, (MenuItem *)(tables + 0x1520), self->cursor + 13);
            else
                TestPage_DrawItems(self, (MenuItem *)(tables + 0x15F8), self->cursor + 13);
            DrawText(self->text, 420, 96, 7, 1.0f, "%05.1f%%", 100.0f * ratio0);
            row = 7;
        } else {
            TestPage_DrawItems(self, (MenuItem *)(tables + 0x16D0), self->cursor + 12);
            row = 6;
        }
        DrawText(self->text, 420, 72, 7, 1.0f, "%08d", (int)total);
        DrawText(self->text, 126, (row) * 24, 7, 1.0f, "%05.1f%%, %05.1f%%, %05.1f%%, %05.1f%%", 100.0f * ratio25, 100.0f * ratio26, 100.0f * ratio27, 100.0f * ratio28);
        DrawText(self->text, 126, (row + 1) * 24, 7, 1.0f, "%05.1f%%, %05.1f%%, %05.1f%%, %05.1f%%", 100.0f * ratio1, 100.0f * ratio2, 100.0f * ratio3, 100.0f * ratio4);
        DrawText(self->text, 126, (row + 2) * 24, 7, 1.0f, "%05.1f%%, %05.1f%%, %05.1f%%, %05.1f%%", 100.0f * ratio29, 100.0f * ratio30, 100.0f * ratio31, 100.0f * ratio32);
        DrawText(self->text, 126, (row + 3) * 24, 7, 1.0f, "%05.1f%%, %05.1f%%, %05.1f%%, %05.1f%%", 100.0f * ratio5, 100.0f * ratio6, 100.0f * ratio7, 100.0f * ratio8);
        DrawText(self->text, 126, (row + 4) * 24, 7, 1.0f, "%05.1f%%, %05.1f%%, %05.1f%%, %05.1f%%", 100.0f * ratio9, 100.0f * ratio10, 100.0f * ratio11, 100.0f * ratio12);
        DrawText(self->text, 126, (row + 5) * 24, 7, 1.0f, "%05.1f%%, %05.1f%%, %05.1f%%, %05.1f%%", 100.0f * ratio13, 100.0f * ratio14, 100.0f * ratio15, 100.0f * ratio16);
        DrawText(self->text, 126, (row + 6) * 24, 7, 1.0f, "%05.1f%%, %05.1f%%, %05.1f%%, %05.1f%%", 100.0f * ratio17, 100.0f * ratio18, 100.0f * ratio19, 100.0f * ratio20);
        DrawText(self->text, 126, (row + 7) * 24, 7, 1.0f, "%05.1f%%, %05.1f%%, %05.1f%%, %05.1f%%", 100.0f * ratio21, 100.0f * ratio22, 100.0f * ratio23, 100.0f * ratio24);
    }
    return 1;
}
extern "C" {

int Bookkeeping_StaffGhostPage(TestPage *self, int mode, int arg)
{
    PlayStats *s;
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
                Bookkeeping_CharacterPage((TestPage *)self, 0, -1);
            } else {
                self->next = 0;
            }
        }
    }
    if (mode == 2) {
        s = &self->data->stats;
        if (self->variant == 0) {
            DrawMenu(self, g_bookkeepingStaffGhostItems);
        } else {
            DrawMenu(self, g_bookkeepingStaffGhostItemsV1);
        }
        DrawText(self->text, 126, 96, 7, 1.0f, "%06d, %06d, %06d, %06d",
            s->ta[6][0].best, s->ta[6][1].best, s->ta[6][2].best, s->ta[6][3].best);
        DrawText(self->text, 126, 120, 7, 1.0f, "%06d, %06d, %06d, %06d",
            s->ta[0][0].best, s->ta[0][1].best, s->ta[0][2].best, s->ta[0][3].best);
        DrawText(self->text, 126, 144, 7, 1.0f, "%06d, %06d, %06d, %06d",
            s->ta[7][0].best, s->ta[7][1].best, s->ta[7][2].best, s->ta[7][3].best);
        DrawText(self->text, 126, 168, 7, 1.0f, "%06d, %06d, %06d, %06d",
            s->ta[1][0].best, s->ta[1][1].best, s->ta[1][2].best, s->ta[1][3].best);
        DrawText(self->text, 126, 192, 7, 1.0f, "%06d, %06d, %06d, %06d",
            s->ta[2][0].best, s->ta[2][1].best, s->ta[2][2].best, s->ta[2][3].best);
        DrawText(self->text, 126, 216, 7, 1.0f, "%06d, %06d, %06d, %06d",
            s->ta[3][0].best, s->ta[3][1].best, s->ta[3][2].best, s->ta[3][3].best);
        DrawText(self->text, 126, 240, 7, 1.0f, "%06d, %06d, %06d, %06d",
            s->ta[4][0].best, s->ta[4][1].best, s->ta[4][2].best, s->ta[4][3].best);
        DrawText(self->text, 126, 264, 7, 1.0f, "%06d, %06d, %06d, %06d",
            s->ta[5][0].best, s->ta[5][1].best, s->ta[5][2].best, s->ta[5][3].best);
    }
    return 1;
}
}
#pragma use_lmw_stmw off
extern "C" {

int Bookkeeping_CharacterPage(TestPage *self, int phase, int arg)
{
    char *tables = (*(char(*)[]) & s_cardCreateCc0Names);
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
            } else
                self->next = 0;
        }
    }
    if (phase == 2) {
        PlayStats *stats = &self->data->stats;
        float noCardChar0 = (float)stats->charPlays[0][1] / (float)stats->nonCardPlays;
        float noCardChar1 = (float)stats->charPlays[1][1] / (float)stats->nonCardPlays;
        float noCardChar2 = (float)stats->charPlays[2][1] / (float)stats->nonCardPlays;
        float noCardChar3 = (float)stats->charPlays[3][1] / (float)stats->nonCardPlays;
        float noCardChar4 = (float)stats->charPlays[4][1] / (float)stats->nonCardPlays;
        float noCardChar5 = (float)stats->charPlays[5][1] / (float)stats->nonCardPlays;
        float noCardChar6 = (float)stats->charPlays[6][1] / (float)stats->nonCardPlays;
        float noCardChar7 = (float)stats->charPlays[7][1] / (float)stats->nonCardPlays;
        float noCardChar8 = (float)stats->charPlays[8][1] / (float)stats->nonCardPlays;
        float noCardChar9 = (float)stats->charPlays[9][1] / (float)stats->nonCardPlays;
        float noCardChar10 = (float)stats->charPlays[10][1] / (float)stats->nonCardPlays;
        float noCardChar11 = (float)stats->charPlays[11][1] / (float)stats->nonCardPlays;
        float noCardChar12 = (float)stats->charPlays[12][1] / (float)stats->nonCardPlays;
        if (stats->nonCardPlays == 0) {
            noCardChar0 = noCardChar1 = noCardChar2 = noCardChar3 = noCardChar4 = noCardChar5 = noCardChar6 = noCardChar7 = noCardChar8 = noCardChar9 = noCardChar10 = noCardChar11 = noCardChar12 = 0.0f;
        }
        if (self->variant != 2) {
            PlayStats *s = &self->data->stats;
            float cardChar0 = (float)s->charPlays[0][0] / (float)s->cardBuys;
            float cardChar1 = (float)s->charPlays[1][0] / (float)s->cardBuys;
            float cardChar2 = (float)s->charPlays[2][0] / (float)s->cardBuys;
            float cardChar3 = (float)s->charPlays[3][0] / (float)s->cardBuys;
            float cardChar4 = (float)s->charPlays[4][0] / (float)s->cardBuys;
            float cardChar5 = (float)s->charPlays[5][0] / (float)s->cardBuys;
            float cardChar6 = (float)s->charPlays[6][0] / (float)s->cardBuys;
            float cardChar7 = (float)s->charPlays[7][0] / (float)s->cardBuys;
            float cardChar8 = (float)s->charPlays[8][0] / (float)s->cardBuys;
            float cardChar9 = (float)s->charPlays[9][0] / (float)s->cardBuys;
            float cardChar10 = (float)s->charPlays[10][0] / (float)s->cardBuys;
            float cardChar11 = (float)s->charPlays[11][0] / (float)s->cardBuys;
            float cardChar12 = (float)s->charPlays[12][0] / (float)s->cardBuys;
            if (s->cardBuys == 0) {
                cardChar0 = cardChar1 = cardChar2 = cardChar3 = cardChar4 = cardChar5 = cardChar6 = cardChar7 = cardChar8 = cardChar9 = cardChar10 = cardChar11 = cardChar12 = 0.0f;
            }
            if (self->variant == 0)
                TestPage_DrawItems(self, (MenuItem *)(tables + 0x191C), self->cursor + 12);
            else
                TestPage_DrawItems(self, (MenuItem *)(tables + 0x19DC), self->cursor + 12);
            DrawText(self->text, 98, 120, 7, 1.0f, "%05.1f%%,   %05.1f%%,   %05.1f%%,   %05.1f%%", 100.0f * cardChar0, 100.0f * cardChar1, 100.0f * cardChar2, 100.0f * cardChar3);
            DrawText(self->text, 98, 144, 7, 1.0f, "%05.1f%%,   %05.1f%%,   %05.1f%%,   %05.1f%%", 100.0f * cardChar4, 100.0f * cardChar5, 100.0f * cardChar6, 100.0f * cardChar7);
            DrawText(self->text, 98, 168, 7, 1.0f, "%05.1f%%,   %05.1f%%,   %05.1f%%,   %05.1f%%", 100.0f * cardChar8, 100.0f * cardChar9, 100.0f * cardChar10, 100.0f * cardChar11);
            DrawText(self->text, 98, 192, 7, 1.0f, "%05.1f%%", 100.0f * cardChar12);
            DrawText(self->text, 98, 240, 7, 1.0f, "%05.1f%%,   %05.1f%%,   %05.1f%%,   %05.1f%%", 100.0f * noCardChar0, 100.0f * noCardChar1, 100.0f * noCardChar2, 100.0f * noCardChar3);
            DrawText(self->text, 98, 264, 7, 1.0f, "%05.1f%%,   %05.1f%%,   %05.1f%%,   %05.1f%%", 100.0f * noCardChar4, 100.0f * noCardChar5, 100.0f * noCardChar6, 100.0f * noCardChar7);
            DrawText(self->text, 98, 288, 7, 1.0f, "%05.1f%%,   %05.1f%%,   %05.1f%%,   %05.1f%%", 100.0f * noCardChar8, 100.0f * noCardChar9, 100.0f * noCardChar10, 100.0f * noCardChar11);
            DrawText(self->text, 98, 312, 7, 1.0f, "%05.1f%%", 100.0f * noCardChar12);
        } else {
            TestPage_DrawItems(self, (MenuItem *)(tables + 0x1A9C), self->cursor + 6);
            DrawText(self->text, 98, 96, 7, 1.0f, "%05.1f%%,   %05.1f%%,   %05.1f%%,   %05.1f%%", 100.0f * noCardChar0, 100.0f * noCardChar1, 100.0f * noCardChar2, 100.0f * noCardChar3);
            DrawText(self->text, 98, 120, 7, 1.0f, "%05.1f%%,   %05.1f%%,   %05.1f%%,   %05.1f%%", 100.0f * noCardChar4, 100.0f * noCardChar5, 100.0f * noCardChar6, 100.0f * noCardChar7);
            DrawText(self->text, 98, 144, 7, 1.0f, "%05.1f%%,   %05.1f%%,   %05.1f%%,   %05.1f%%", 100.0f * noCardChar8, 100.0f * noCardChar9, 100.0f * noCardChar10, 100.0f * noCardChar11);
            DrawText(self->text, 98, 168, 7, 1.0f, "%05.1f%%", 100.0f * noCardChar12);
        }
    }
    return 1;
}
}


extern "C" int BackupMemoryInitialize_Page(TestPage *self, int phase, int arg)
{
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
                        DrawText(self->text, 0x2A, 0x48, 7, 1.0f, "HI-SCORE INITIALIZE");
                    }
                } else if (self->sub == 1) {
                    if (self->blink <= 0x1E) {
                        DrawText(self->text, 0x2A, 0x48, 7, 1.0f, "HI-SCORE INITIALIZE?  NO");
                    } else {
                        DrawText(self->text, 0x2A, 0x48, 7, 1.0f, "HI-SCORE INITIALIZE?");
                    }
                } else if (self->sub == 2) {
                    if (self->blink <= 0x1E) {
                        DrawText(self->text, 0x2A, 0x48, 7, 1.0f, "HI-SCORE INITIALIZE?  YES");
                    } else {
                        DrawText(self->text, 0x2A, 0x48, 7, 1.0f, "HI-SCORE INITIALIZE?");
                    }
                } else {
                    DrawText(self->text, 0x2A, 0x48, 7, 1.0f, "HI-SCORE INITIALIZE   COMPLETE!");
                }
            } else {
                DrawText(self->text, 0x2A, 0x48, 7, 1.0f, "HI-SCORE INITIALIZE");
            }
            if (self->cursor == 1) {
                if (self->sub == 0) {
                    if (self->blink <= 0x1E) {
                        DrawText(self->text, 0x2A, 0x78, 7, 1.0f, "BOOKKEEPING INITIALIZE");
                    }
                } else if (self->sub == 1) {
                    if (self->blink <= 0x1E) {
                        DrawText(self->text, 0x2A, 0x78, 7, 1.0f, "BOOKKEEPING INITIALIZE?  NO");
                    } else {
                        DrawText(self->text, 0x2A, 0x78, 7, 1.0f, "BOOKKEEPING INITIALIZE?");
                    }
                } else if (self->sub == 2) {
                    if (self->blink <= 0x1E) {
                        DrawText(self->text, 0x2A, 0x78, 7, 1.0f, "BOOKKEEPING INITIALIZE?  YES");
                    } else {
                        DrawText(self->text, 0x2A, 0x78, 7, 1.0f, "BOOKKEEPING INITIALIZE?");
                    }
                } else {
                    DrawText(self->text, 0x2A, 0x78, 7, 1.0f, "BOOKKEEPING INITIALIZE   COMPLETE!");
                }
            } else {
                DrawText(self->text, 0x2A, 0x78, 7, 1.0f, "BOOKKEEPING INITIALIZE");
            }
            if (self->cursor == 2) {
                if (self->sub == 0) {
                    if (self->blink <= 0x1E) {
                        DrawText(self->text, 0x2A, 0xA8, 7, 1.0f, "BACKUP MEMORY INITIALIZE");
                    }
                } else if (self->sub == 1) {
                    if (self->blink <= 0x1E) {
                        DrawText(self->text, 0x2A, 0xA8, 7, 1.0f, "BACKUP MEMORY INITIALIZE?  NO");
                    } else {
                        DrawText(self->text, 0x2A, 0xA8, 7, 1.0f, "BACKUP MEMORY INITIALIZE?");
                    }
                } else if (self->sub == 2) {
                    if (self->blink <= 0x1E) {
                        DrawText(self->text, 0x2A, 0xA8, 7, 1.0f, "BACKUP MEMORY INITIALIZE?  YES");
                    } else {
                        DrawText(self->text, 0x2A, 0xA8, 7, 1.0f, "BACKUP MEMORY INITIALIZE?");
                    }
                } else {
                    DrawText(self->text, 0x2A, 0xA8, 7, 1.0f, "BACKUP MEMORY INITIALIZE   COMPLETE!");
                }
            } else {
                DrawText(self->text, 0x2A, 0xA8, 7, 1.0f, "BACKUP MEMORY INITIALIZE");
            }
            if (self->cursor == 3) {
                if (self->blink <= 0x1E) {
                    DrawText(self->text, 0x2A, 0xF0, 7, 1.0f, "EXIT");
                }
            } else {
                DrawText(self->text, 0x2A, 0xF0, 7, 1.0f, "EXIT");
            }
        }
    }
    return 1;
}


extern "C" int SystemInfo_UI(TestPage *self, int phase, int arg)
{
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
            const char *days[7] = {"SUN", "MON", "TUE", "WED", "THU", "FRI", "SAT"};
            const char *variants[3] = {"JPN", "ENG(A)", "ENG"};
            boot = BootStateStruct_Get();
            OSTicksToCalendarTime(OSGetTime(), &t);
            DrawText(self->text, 0xB6, 0x48, 7, 1.0f, "%04d/%02d/%02d  %s  %02d:%02d:%02d", t.year, t.mon + 1, t.mday,
                days[t.wday], t.hour, t.min, t.sec);
            if (boot != 0) {
                if (self->variant == 0) {
                    DrawText(self->text, 0xB6, 0x60, 7, 1.0f, "MK2100-1-NA-MPR0-A36");
                } else if (self->variant == 1) {
                    DrawText(self->text, 0xB6, 0x60, 7, 1.0f, "MK2100-4-NA-MPR0-A36");
                } else {
                    DrawText(self->text, 0xB6, 0x60, 7, 1.0f, "MK2100-3-NA-MPR0-A36");
                }
                DrawText(self->text, 0xB6, 0x78, 7, 1.0f, "%s %s", g_buildDate, g_buildTime);
            }
            DrawText(self->text, 0xB6, 0x90, 7, 1.0f, "%s", variants[self->variant]);
        }
    }
    return 1;
}
#pragma cplusplus off
C_REGION_BEGIN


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
        CardRW_ReadWriteTest_Page(self, phase, -1);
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
        Bookkeeping_CardPage((TestPage *)self, phase, -1);
        return 1;
    case 27:
        Bookkeeping_GrandPrixPage(self, phase, -1);
        return 1;
    case 28:
        Bookkeeping_VersusPage((TestPage *)self, phase, -1);
        return 1;
    case 29:
        Bookkeeping_TimeAttackPage(self, phase, -1);
        return 1;
    case 30:
        Bookkeeping_StaffGhostPage(self, phase, -1);
        return 1;
    case 31:
        Bookkeeping_CharacterPage((TestPage *)self, phase, -1);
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

void CardRwStatus_DrawUnlinked(TestPage *self, int a, int b, int c)
{
    DrawText(self->text, 168, 72, 7, 1.0f, "   %02d   %02d   %02d", a, b, c);
}
C_REGION_END
#pragma cplusplus on
extern "C" {


unsigned char CardRW_ErrorDisplay(TestPage *self, unsigned char draw,
                                  unsigned char retry, unsigned char recover)
{
    int error = self->error;
    if (error == 1) return 0;
    if (self->text == 0) return 1;
    if (error == 101) {
        if (draw) {
            DrawText(self->text, 84, 192, 7, 1.0f, "E51");
            DrawText(self->text, 84, 216, 7, 1.0f, "CARD R/W LINK ERROR");
            if (self->blink <= 30) {
                DrawText(self->text, 84, 264, 7, 1.0f, "PLEASE PRESS TEST BUTTON");
            }
        }
        return 1;
    }
    if (error == 102) {
        if (draw) {
            DrawText(self->text, 84, 192, 7, 1.0f, "E52");
            DrawText(self->text, 84, 216, 7, 1.0f, "CARD R/W DATA WRITE ERROR");
            if (self->blink <= 30) {
                DrawText(self->text, 84, 264, 7, 1.0f, "PLEASE PRESS TEST BUTTON");
            }
        }
        return 1;
    }
    if (error == 104 || error == 100) {
        if (draw) {
            DrawText(self->text, 84, 192, 7, 1.0f, "E53");
            DrawText(self->text, 84, 216, 7, 1.0f, "CARD R/W CARD JAM ERROR");
            if (self->blink <= 30) {
                DrawText(self->text, 84, 264, 7, 1.0f, "PLEASE PRESS TEST BUTTON");
            }
        }
        return 1;
    }
    if (error == 105) {
        if (draw) {
            DrawText(self->text, 84, 192, 7, 1.0f, "E54");
            DrawText(self->text, 84, 216, 7, 1.0f, "CARD R/W PRINTER ERROR");
            if (self->blink <= 30) {
                DrawText(self->text, 84, 264, 7, 1.0f, "PLEASE PRESS TEST BUTTON");
            }
        }
        return 1;
    }
    if (error == 106) {
        if (draw) {
            DrawText(self->text, 84, 192, 7, 1.0f, "E55");
            DrawText(self->text, 84, 216, 7, 1.0f, "CARD R/W SYSTEM ERROR");
            if (self->blink <= 30) {
                DrawText(self->text, 84, 264, 7, 1.0f, "PLEASE PRESS TEST BUTTON");
            }
        }
        return 1;
    }
    if (error == 2) {
        if (draw) {
            DrawText(self->text, 84, 216, 7, 1.0f, "CARD R/W CARD EMPTY");
            if (self->blink <= 30) {
                DrawText(self->text, 84, 264, 7, 1.0f, "PLEASE PRESS TEST BUTTON");
            }
        }
        return 1;
    }
    if (error == 6) {
        if (draw) {
            DrawText(self->text, 84, 216, 7, 1.0f, "ERROR : NO CARD");
            if (self->blink <= 30) {
                DrawText(self->text, 84, 264, 7, 1.0f, "PLEASE PRESS TEST BUTTON");
            }
        }
        return 1;
    }
    if (error == 7) {
        if (draw) {
            DrawText(self->text, 84, 216, 7, 1.0f, "ERROR : IN CARD");
            if (self->blink <= 30) {
                DrawText(self->text, 84, 264, 7, 1.0f, "PLEASE PRESS TEST BUTTON");
            }
        }
        return 1;
    }
    if (retry && error == 103) {
        if (draw) {
            DrawText(self->text, 84, 216, 7, 1.0f, "ERROR : THIS CARD CAN NOT BE USED");
            if (self->blink <= 30) {
                DrawText(self->text, 84, 264, 7, 1.0f, "PLEASE TAKE CARD");
            }
        }
        return 1;
    }
    if (retry && error == 5) {
        if (draw) {
            DrawText(self->text, 84, 216, 7, 1.0f, "ERROR : THIS CARD CAN NOT BE USED");
            if (self->blink <= 30) {
                DrawText(self->text, 84, 264, 7, 1.0f, "PLEASE TAKE CARD");
            }
        }
        return 1;
    }
    if (retry && recover && error == 4) {
        if (draw) {
            DrawText(self->text, 84, 216, 7, 1.0f, "ERROR : THIS CARD CAN NOT BE USED");
            if (self->blink <= 30) {
                DrawText(self->text, 84, 264, 7, 1.0f, "PLEASE TAKE CARD");
            }
        }
        return 1;
    }
    if (error == 255) {
        if (draw) {
            DrawText(self->text, 84, 216, 7, 1.0f, "ERROR : ???");
            if (self->blink <= 30) {
                DrawText(self->text, 84, 264, 7, 1.0f, "PLEASE PRESS TEST BUTTON");
            }
        }
        return 1;
    }
    return 0;
}
}
