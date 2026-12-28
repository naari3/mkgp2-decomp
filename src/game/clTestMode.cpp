#include "game/InputButtons.h"
#include "game/clstream/ClStream.h"
#include "game/GameIds.h"
#include "game/TestMenuPage.h"
#include "game/StrPcbDevice.h"
#include "game/sprite/Sprite.h"
#include "game/types/bitfields.h"
/* The test mode's pages, .text 0x80066350..0x80073F6C: units merged by
 * tools/merge_tus.py, with CardRW_ErrorDisplay (0x80066350) joined in front
 * 12-22: it reads this file's .rodata block and its 1.0f (0x806D2D44) from
 * the same .sdata2 pool, which the file owns (0x806D2C70..0x806D2EA0, all
 * literals). The functions are at the end of the file, last to first (see
 * there); the ==== markers give each page's address. */
/* ==== pool (tools/data2c.py) ==== */
#include "game/types/TestPage.h"
#include "game/types/PlayerData.h"
#include "game/types/BackupData.h"
#include "game/types/PcbLinkSlot.h"
#include "game/CardRwResult.h"
#include "game/clTestMode.h"
extern "C" {
#include "game/Sci2CardRW.h"
#include "game/DebugCardNames.h"
/* .rodata 0x8030E598..0x80310DB8: the test menu pages' texts and tables. */

/* Option labels of the card-create debug page (.sdata). */
}
#include "game/types/NamCamCapture.h"
#include "game/speed_curves.h"
extern "C" {
/* The "WINS" figure the card debug page shows for each rank. */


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
/* The game test menu without the card lines (region 2, Eng). */
struct MenuItem g_gameTestItemsEng[13] = {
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
struct MenuItem g_gameSettingItemsEngA[31] = {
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
struct MenuItem g_gameSettingItemsEng[27] = {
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
struct MenuItem g_ioTestItems[9] = {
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
struct MenuItem g_switchTestMenuItems[15] = {
    { 3, 1, "               I/O TEST         " },
    { 3, 2, "              SWITCH TEST       " },
    { 3, 3, "               [ON:   ]         " },
    { 3, 5, "COIN                            " },
    { 3, 6, "SERVICE                         " },
    { 3, 7, "TEST                            " },
    { 3, 8, "STEERING                        " },
    { 3, 9, "GAS                             " },
    { 3, 10, "BRAKE                           " },
    { 3, 11, "ITEM BUTTON                     " },
    { 3, 12, "CANCEL BUTTON                   " },
    { 3, 16, "      HOLD SERVICE BUTTON ON AND" },
    { 3, 17, "          PRESS TEST BUTTON     " },
    { 3, 18, "               TO EXIT          " },
    { 0, 0, 0x0 },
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
struct MenuItem g_monitorTestItems[9] = {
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
struct MenuItem g_cardCostItems[8] = {
    {3, 1, "           CARD COST SETTING    "},
    {3, 2, "           [DEFAULT IN      ]   "},
    {3, 4, "  BUY A CARD          FREE      "},
    {3, 5, "  RENEW A CARD        FREE      "},
    {3, 15, "EXIT                            "},
    {3, 17, "      SELECT WITH SERVICE BUTTON"},
    {3, 18, "        AND PRESS TEST BUTTON   "},
    {0, 0, 0},
};
struct MenuItem g_closeSettingItems[5] = {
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
/* The bookkeeping pages' labels. A page with several tables picks one by
 * BackupData::options.region: Jpn (0), EngA (1, English with the card
 * reader) and Eng (2, no card lines); a page with two uses the first for
 * every region but Eng (the staff ghost page: but Jpn). */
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
struct MenuItem g_bookkeepingCardItemsEng[15] = {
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
struct MenuItem g_bookkeepingGpItemsEng[14] = {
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
};
struct MenuItem g_bookkeepingVersusItemsJpn[18] = {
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
};
struct MenuItem g_bookkeepingVersusItemsEngA[18] = {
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
};
struct MenuItem g_bookkeepingVersusItemsEng[17] = {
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
};
struct MenuItem g_bookkeepingTaItemsJpn[18] = {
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
};
struct MenuItem g_bookkeepingTaItemsEngA[18] = {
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
};
struct MenuItem g_bookkeepingTaItemsEng[17] = {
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
struct MenuItem g_bookkeepingStaffGhostItemsEng[16] = {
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
};
struct MenuItem g_bookkeepingCharaItemsJpn[16] = {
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
};
struct MenuItem g_bookkeepingCharaItemsEngA[16] = {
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
};
struct MenuItem g_bookkeepingCharaItemsEng[10] = {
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
/* One state of a card reader test or flow: the function to run and whether
 * a reader error ends the flow. Every step table below has this shape. */
typedef struct CardFlowStep {
    CardRWStepFn tick;
    unsigned char checkError;
} CardFlowStep;
CardFlowStep g_cardRwTopSteps[8] = {
    { 0, 0 },
    { card_rw_rewrite_from_backup, 0 },
    { CardSession_PollFsmStatus, 1 },
    { (CardRWStepFn)Sci2Card_StartFullCardFace, 0 },
    { Sci2Card_PrintCardFace_PollState, 0 },
    { card_eject_init, 0 },
    { card_eject_state_machine, 0 },
    { 0, 0 }
};
CardFlowStep g_cleaningTestSteps[8] = {
    { 0, 0 },
    { card_send_insert_cmd_init, 0 },
    { card_insert_state_machine, 1 },
    { Sci2Card_BeginClean, 0 },
    { Sci2Card_WaitCleanComplete, 1 },
    { card_eject_init, 0 },
    { card_eject_state_machine, 1 },
    { 0, 0 }
};
CardFlowStep g_readWriteTestSteps[10] = {
    { 0, 0 },
    { Sci2Card_BeginDispense, 0 },
    { Sci2Card_WaitDispenseComplete, 1 },
    { Sci2Card_WriteTrackData_StartFlow, 0 },
    { Sci2Card_WriteTrackData_PollState, 1 },
    { card_send_read_cmd_start, 0 },
    { card_read_state_machine, 1 },
    { card_eject_init, 0 },
    { card_eject_state_machine, 1 },
    { 0, 0 }
};
CardFlowStep g_dispenseTestSteps[6] = {
    { 0, 0 },
    { Sci2Card_BeginDispense, 0 },
    { Sci2Card_WaitDispenseComplete, 1 },
    { card_eject_init, 0 },
    { card_eject_state_machine, 1 },
    { 0, 0 }
};
CardFlowStep g_printTestSteps[8] = {
    { 0, 0 },
    { Sci2Card_BeginDispense, 0 },
    { Sci2Card_WaitDispenseComplete, 1 },
    { (CardRWStepFn)Sci2Card_StartTestCardFace, 0 },
    { Sci2Card_PrintCardFace_PollState, 1 },
    { card_eject_init, 0 },
    { card_eject_state_machine, 1 },
    { 0, 0 }
};
CardFlowStep g_cardCheckSteps[8] = {
    { 0, 0 },
    { card_send_insert_cmd_init, 0 },
    { card_insert_state_machine, 0 },
    { card_send_read_cmd_start, 0 },
    { card_read_state_machine, 1 },
    { card_eject_init, 0 },
    { card_eject_state_machine, 0 },
    { 0, 0 }
};
CardFlowStep g_cardTransferSteps[20] = {
    { 0, 0 },
    { card_send_insert_cmd_init, 0 },
    { card_insert_state_machine, 0 },
    { card_send_read_cmd_start, 0 },
    { card_read_state_machine, 1 },
    { Sci2Card_WriteTrackData_StartFlow, 0 },
    { Sci2Card_WriteTrackData_PollState, 1 },
    { (CardRWStepFn)Sci2Card_StartFullCardFace, 0 },
    { Sci2Card_PrintCardFace_PollState, 1 },
    { card_eject_init, 0 },
    { card_eject_state_machine, 0 },
    { Sci2Card_BeginDispense, 0 },
    { Sci2Card_WaitDispenseComplete, 1 },
    { Sci2Card_WriteTrackData_StartFlow, 0 },
    { Sci2Card_WriteTrackData_PollState, 1 },
    { (CardRWStepFn)Sci2Card_StartFullCardFace, 0 },
    { Sci2Card_PrintCardFace_PollState, 1 },
    { card_eject_init, 0 },
    { card_eject_state_machine, 0 },
    { 0, 0 }
};
CardFlowStep g_dataRepairSteps[10] = {
    { 0, 0 },
    { card_send_insert_cmd_init, 0 },
    { card_insert_state_machine, 0 },
    { Sci2Card_WriteTrackData_StartFlow, 0 },
    { Sci2Card_WriteTrackData_PollState, 1 },
    { (CardRWStepFn)Sci2Card_StartFullCardFace, 0 },
    { Sci2Card_PrintCardFace_PollState, 1 },
    { card_eject_init, 0 },
    { card_eject_state_machine, 0 },
    { 0, 0 }
};
CardFlowStep g_reprintSteps[10] = {
    { 0, 0 },
    { card_send_insert_cmd_init, 0 },
    { card_insert_state_machine, 0 },
    { card_send_read_cmd_start, 0 },
    { card_read_state_machine, 1 },
    { (CardRWStepFn)Sci2Card_StartFullCardFace, 0 },
    { Sci2Card_PrintCardFace_PollState, 1 },
    { card_eject_init, 0 },
    { card_eject_state_machine, 0 },
    { 0, 0 }
};
CardFlowStep g_renewSteps[16] = {
    { 0, 0 },
    { card_send_insert_cmd_init, 0 },
    { card_insert_state_machine, 0 },
    { card_send_read_cmd_start, 0 },
    { card_read_state_machine, 1 },
    { card_eject_init, 0 },
    { card_eject_state_machine, 0 },
    { Sci2Card_BeginDispense, 0 },
    { Sci2Card_WaitDispenseComplete, 1 },
    { Sci2Card_WriteTrackData_StartFlow, 0 },
    { Sci2Card_WriteTrackData_PollState, 1 },
    { (CardRWStepFn)Sci2Card_StartFullCardFace, 0 },
    { Sci2Card_PrintCardFace_PollState, 1 },
    { card_eject_init, 0 },
    { card_eject_state_machine, 0 },
    { 0, 0 }
};
}


#include "game/clsound/ClSound.h"

extern "C" {
#include "game/DisplayContext.h"
/* Defined below, after the pages that call it. */
unsigned char CardRW_ErrorDisplay(TestPage *self, unsigned char draw, unsigned char retry, unsigned char recover);
}
extern "C" {

/* The card R/W status line that ten card pages print (defined below,
 * behind the pages; see the mark there). */
void CardRwStatus_Draw(TestPage *self, int status1, int status2, int status3);

/* ==== UI_PageDispatcher (0x800668FC) ====
 * Every page below is int Page(TestPage *self, int phase, int startCursor). */
int BackupMemoryInitialize_Page(TestPage *, int, int);
int CardCostSetting_Page(TestPage *, int, int);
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
int CloseSetting_Page(TestPage *, int, int);
int GameSetting_Page(TestPage *, int, int);
int GameSetting_Page_Eng(TestPage *, int, int);
int GameSetting_Page_EngA(TestPage *, int, int);
int GameTestTopMenu_Page(TestPage *, int, int);
int HandleInitialize_Page(TestPage *, int, int);
int LampTestIndiv_Page(TestPage *, int, int);
int MonitorTest_Page(TestPage *, int, int);
int IoTest_Page(TestPage *, int, int);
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

}

#include "game/types/clInputInterface.h"
typedef clInputInterface InputPlayer;
extern "C"{
struct InputManager;
#include "game/InputMgr.h"
}
#include <dolphin/os.h>
extern "C"{

#include "game/Backup.h"
#include "game/BootDispatcher.h"
}


extern "C"{


inline void TestPage::DrawMenu(MenuItem *items) {
    int selected = cursor + 11;
    int i;
    for (i = 0; items[i].text != 0; i++) {
        if (i == selected && blink > 30) {
            continue;
        }
        if (text != 0) {
            DrawText(text, items[i].x * 14, items[i].y * 24, 7, 1.0f, items[i].text);
        }
    }
}
}

extern "C"{

inline unsigned int TestPage::VersusPlayCount() {
    PlayStats *stats = &data->stats;
    return stats->vsByCc[0] + stats->vsByCc[1] + stats->vsByCc[2];
}
}

inline void TestPage::DrawHMS(int y, unsigned int secs) {
    DrawText(text, 0x1A4, y, 7, 1.0f, "%04dh%02dm%02ds", secs / 3600, (secs / 60) % 60, secs % 60);
}


typedef long long OSTime;


/* CardCreateState::phase. */
enum CardCreatePhase {
    CARDCREATE_EDIT = 0,  /* choosing the card's contents */
    CARDCREATE_SAVE = 1,  /* card_save_trigger, then CardSave_Tick until it is done */
    CARDCREATE_WRITE = 2, /* card_rw_state_machine until it is done */
    CARDCREATE_DONE = 3
};
struct CardCreateState {
    int phase; /* enum CardCreatePhase */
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

#include "game/types/operator_new.h"
#include "game/WrapInRange.h"

#include "game/CardSave_Tick.h"
}


struct RenewCount {
    unsigned char remaining;
    unsigned char used;
};
extern "C"{


#include "game/Sci2Card.h"
#include "game/Sci2Card_Status.h"
}
/* the error code of the card unit, for the card test and renew pages */
static inline int CardRW_CheckError()
{
    int error = CARDRW_OK;
    struct Sci2Card *card = Sci2Card_Singleton_Get();
    if (card->IsRetryExhausted() == 1)
        error = CARDRW_ERR_LINK;
    else if (card->IsWriteError() == 1)
        error = CARDRW_ERR_WRITE;
    else if (card->IsCardJam() == 1)
        error = CARDRW_ERR_JAM;
    else if (card->IsPrinterError() == 1)
        error = CARDRW_ERR_PRINTER;
    else if (card->IsSystemError() == 1)
        error = CARDRW_ERR_SYSTEM;
    else if (card->IsCardEmpty() == 1)
        error = CARDRW_CARD_EMPTY;
    return error;
}
/* Whether the page has text and a card reader error to show (any error
 * but CARDRW_OK). */
inline unsigned char TestPage::HasFatalError() {
    int error = this->error;
    if (error == CARDRW_OK) return 0;
    if (text == 0) return 0;
    if (error == CARDRW_ERR_LINK) return 1;
    if (error == CARDRW_ERR_WRITE) return 1;
    if (error == CARDRW_ERR_JAM) return 1;
    if (error == CARDRW_ERR_EJECT_JAM) return 1;
    if (error == CARDRW_ERR_PRINTER) return 1;
    if (error == CARDRW_ERR_SYSTEM) return 1;
    if (error == CARDRW_CARD_EMPTY) return 1;
    if (error == CARDRW_NO_CARD) return 1;
    if (error == CARDRW_CARD_INSIDE) return 1;
    if (error == CARDRW_ERR_UNKNOWN) return 1;
    return 0;
}


inline BackupData *TestPage::GetBackup() {
    return data;
}


extern "C"{


#include "game/clGame.h"
}
/* Starts the card data transfer at step st and returns st, or the card
 * reader's current error in its place. */
inline int TestPage::BeginCardDataTransfer(int st) {
    struct Sci2Card *card;
    sub = 0x64;
    step = st;
    blink = 0;
    tick = g_cardTransferSteps[step].tick;
    error = st;
    failed = 0;
    card = Sci2Card_Singleton_Get();
    if (card->IsRetryExhausted() == 1) {
        st = CARDRW_ERR_LINK;
    } else if (card->IsWriteError() == 1) {
        st = CARDRW_ERR_WRITE;
    } else if (card->IsCardJam() == 1) {
        st = CARDRW_ERR_JAM;
    } else if (card->IsPrinterError() == 1) {
        st = CARDRW_ERR_PRINTER;
    } else if (card->IsSystemError() == 1) {
        st = CARDRW_ERR_SYSTEM;
    } else if (card->IsCardEmpty() == 1) {
        st = CARDRW_CARD_EMPTY;
    }
    return st;
}
inline void TestPage::DrawItems(int sel) {
    MenuItem *it = g_cardDataTransferItems;
    int i;
    for (i = 0; it[i].text != 0; i++) {
        if (i != sel || blink <= 0x1E) {
            if (text != 0) {
                DrawText(text, it[i].x * 14, it[i].y * 24, 7, 1.0f, it[i].text);
            }
        }
    }
}


inline void TestPage::DrawCardDataCheckItems() {
    int i;
    int sel = sub + 3;
    MenuItem *it;
    for (it = g_cardDataCheckItems, i = 0; it->text != 0; ++it, ++i) {
        if (i != sel || blink <= 0x1E) {
            if (text != 0) {
                DrawText(text, it->x * 14, it->y * 24, 7, 1.0f, it->text);
            }
        }
    }
}

extern "C"{
extern int g_printFontSent;

}

#include "game/types/clAdjustment.h"
extern "C"{

#include "game/SpriteHandle.h"
}


/* The camera test edits BackupData::panel.namCamOffsetY ("V POSITION", -12..12,
 * drawn negated) and namCamOffsetX ("H POSITION", -16..16). */
extern "C"{

extern Sprite *g_testModeSprite;
#include "game/NamCam.h"
}
extern "C"{
Sprite *g_testModeSprite;
NamCamCapture *g_cameraTestImage;
int g_printFontSent;
}
static inline void DestroyImage(void)
{
    NamCamCapture *p = g_cameraTestImage;
    if (p != 0) {
        delete p;
        g_cameraTestImage = 0;
    }
}


#include "game/JvsInput.h"


#include "game/types/clInputJAMMA.h"


extern "C"{

extern int g_bootCountdownFrames;
}
static inline unsigned char CameraCheck_IsReady(void)
{
    if (g_bootCountdownFrames == 0) {
        return 1;
    }
    return 0;
}


extern "C"{

#include "game/PCBCheck.h"
}
static inline unsigned char GameSetting_Pressed(InputPlayer *pl, int mask)
{
    return pl->IsPressed(mask);
}
typedef struct TestPage TestPage;


extern "C"{


/* Draws a page's menu rows with the cursor row blinking; row 6 is greyed
 * (colour 8) while the card reader is off or not fitted. */
inline void TestPage::DrawStandardItems(MenuItem *items) {
    int i;
    int selected = pageCursor + 2;
    for (i = 0; items[i].text != 0; i++) {
        if (i == selected && blink > 30) {
            continue;
        }
        int color = 7;
        if (i == 6 && (data->options.cardRwAvailable == 0 || data->options.cardRw == 0)) {
            color = 8;
        }
        if (text != 0) {
            DrawText(text, items[i].x * 14, items[i].y * 24,
                (unsigned char)color, 1.0f, items[i].text);
        }
    }
}
}

#include "game/types/clJobRunner.h"
extern "C"{
#include "game/TCPConn.h"
/* triforce/amjvs.h returns unsigned char; the code here uses the whole
 * register (no clrlwi before the test). */
extern unsigned int AmJvs_GetBaseStatus(void);
void ServiceMenuOpen_Set(unsigned char value); /* BootDispatcher.cpp; types/nsWakeup.h, which needs <memory>, declares it too */
}
#include "game/CreditMgr.h"
#include "game/types/DisplayContext.h"
#include "game/types/Sprite.h"
#include "game/types/clTestMode.h"
#include "game/types/teSingleton.h"
#include "game/types/clMenuInput.h"


/* clTestMode: the service menu (TEST button), RTTI "clTestMode : clJobRunner". */

/* ==== functions, in reverse address order ====
 * The file is compiled with -inline deferred: the functions are emitted last
 * to first, and generated (with their literals) only after the whole file is
 * parsed. That is why the local initialiser templates (the camera modes, the
 * speaker streams, the day and model names) sit in the pool in front of every
 * code literal, in the order this reversed source parses them, and why the
 * clTestMode base list comes before the jump tables. */
/* The three entry points of the service menu close the unit's .text. */
extern "C" void Sci2Card_StartTestCardFace(void)
{
    Sci2Card_PrintCardFace_StartFlow(3, 1, 1);
}

extern "C" void Sci2Card_StartFullCardFace(void)
{
    Sci2Card_PrintCardFace_StartFlow(3, 1, 0);
}

extern "C" struct clJobRunner *OpenFullServiceMenu(void)
{
    ServiceMenuOpen_Set(1);
    SetSyncTarget(SYNC_SERVICE_MENU);
    return new clTestMode(-1);
}

clTestMode::clTestMode(int pageId_)
{
    Sprite *spr;
    g_testModeActive = 1;
    TCPConn_InitBuffers();
    PCBComm_Init();
    ClSound_StopAll();
    clStream_StopAll();
    Frame_SetClearColor(0, 0, 0, 0);
    this->isEnglishFlag = isEnglishVersion();
    DisplayContext_Ensure();
    this->displayCtx = g_displayContext;
    this->blinkTimer = 0;
    this->clockTimer = 0;
    this->subCursor = 0;
    this->sub = 0;
    this->data = &g_backupData;
    this->region = g_backupData.options.region;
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
        PreloadResource(RES_NAMCAM_GUIDE_MARIO);
    } else {
        this->pageState = 1;
        this->pageId = pageId_;
        this->openedByExtra = 1;
        UI_PageDispatcher((TestPage *)this, TESTPHASE_ENTER);
        Backup_PublishShadowCopy_Inline();
        teSingleton<clMenuInput>::DeleteInstance();
        StrPcb_GetInstance()->ResetCommandsNeutralDefault();
    }
    SpriteSystem_EnsureInit();
    SpriteSystem_Begin();
    spr = new Sprite(0x1AE, 1, 320.0f, 137.0f);
    g_testModeSprite = spr;
}
clTestMode::~clTestMode()
{
    DisplayContext *ctx;
    delete g_testModeSprite;
    g_testModeSprite = 0;
    SpriteSystem_End(0);
    SpriteSystem_EnsureInit();
    OperationClock_Commit();
    if (this->openedByExtra == 0) {
        ReleaseResource(RES_NAMCAM_GUIDE_MARIO);
    }
    ctx = g_displayContext;
    if (ctx == 0) {
        delete ctx;
        g_displayContext = 0;
    }
    PcbComm_Shutdown();
    FreeMediaBuffers();
}

/* Every 600 frames saves the operation clock; runs the current page with
 * input; blinkTimer counts 0 to 50 for the blinking texts. */
int clTestMode::Update()
{
    if (++this->clockTimer >= 0x258) {
        OperationClock_Commit();
        this->clockTimer = 0;
    }
    UI_PageDispatcher((TestPage *)this, TESTPHASE_INPUT);
    this->blinkTimer++;
    if (this->blinkTimer > 0x32) {
        this->blinkTimer = 0;
    }
    return -2;
}

void clTestMode::Draw()
{
    UI_PageDispatcher((TestPage *)this, TESTPHASE_DRAW);
    this->displayCtx->Flush();
}
extern "C" {

/* Test mode: the top menu. SERVICE moves down the eleven entries (the card
 * entry is skipped when the reader is not fitted or is off, region 2 skips
 * the three card entries), TEST opens the page TESTPAGE_GAME_OPTIONS +
 * pageCursor, the last entry leaves test mode. */
int GameTestTopMenu_Page(TestPage *self, int phase, int startCursor)
{
    InputPlayer *player;
    int selected;
    if (phase == TESTPHASE_INPUT) {
        player = GetInputManager()->GetPlayer(0);
        if (player->IsPressed(INPUT_SERVICE)) {
            signed char rwAvailable = (signed char)self->data->options.cardRwAvailable;
            signed char rwOn = (signed char)self->data->options.cardRw;
            self->blink = 0x1F;
            if (++self->pageCursor > 10) {
                self->pageCursor = 0;
            }
            if (self->region == 2 && self->pageCursor == 4) {
                self->pageCursor = 7;
            }
            if (rwAvailable == 0 && self->pageCursor == 4) {
                self->pageCursor = 5;
            }
            if (rwOn == 0 && self->pageCursor == 4) {
                self->pageCursor = 5;
            }
        }
        if (player->IsPressed(INPUT_TEST)) {
            if (self->pageCursor == 10) {
                Game_Shutdown();
                return 0;
            }
            self->next = self->pageCursor + TESTPAGE_GAME_OPTIONS;
            self->cursor = 0;
            UI_PageDispatcher(self, TESTPHASE_ENTER);
        }
    }
    if (phase == TESTPHASE_DRAW) {
        if (self->region == 2) {
            selected = self->pageCursor;
            if (selected > 4) {
                selected -= 3;
            }
            TestPage_DrawItems(self, g_gameTestItemsEng, selected + 2);
        } else {
            self->DrawStandardItems(g_gameTestItems);
        }
    }
    return 1;
}
}

/* The next of the item button colours: both, blue alone, red alone. */
static inline void NextItemButtonColor(TestPage *self) {
    BackupData *cs = self->data;
    if (cs->panel.itemButtonBlue != 0) {
        if (cs->panel.itemButtonRed != 0)
            cs->panel.itemButtonRed = 0;
        else {
            cs->panel.itemButtonBlue = 0;
            self->data->panel.itemButtonRed = 1;
        }
    } else
        cs->panel.itemButtonBlue = 1;
}
extern "C" {


/* The game settings page of region 0 (JPN). */
int GameSetting_Page(TestPage *self, int phase, int startCursor)
{
    InputPlayer *pl;
    BackupData *cs;
    int joined;
    if (phase == TESTPHASE_ENTER) self->cursor = 7;
    if (phase == TESTPHASE_INPUT) {
        pl = GetInputManager()->GetPlayer(0);
        if (GameSetting_Pressed(pl, INPUT_SERVICE)) {
            self->blink = 0x1F;
            if (++self->cursor > 7) self->cursor = 0;
            if (self->data->options.cabinet != 1 && self->cursor == 5) ++self->cursor;
        }
        if (self->data->options.cabinet != 1 && PcbSlot_IsReadyByIndex(0)) {
            self->data->options.cardRwAvailable = PcbSlot_GetByIndex(0)->hdr.bytes.status.cardRw ? 1 : 0;
            self->data->options.vsBonus = PcbSlot_GetByIndex(0)->hdr.bytes.status.vsBonus ? 1 : 0;
        }
        if (GameSetting_Pressed(pl, INPUT_TEST)) {
            if (self->cursor == 0) {
                cs = self->data;
                if (++cs->options.cabinet > 4) self->data->options.cabinet = 1;
            }
            if (self->cursor == 1) {
                cs = self->data;
                if (cs->options.cardRw != 0)
                    cs->options.cardRw = 0;
                else
                    cs->options.cardRw = 1;
            }
            if (self->cursor == 2) {
                cs = self->data;
                cs->options.steeringPower = (cs->options.steeringPower + 1) % 3;
            }
            if (self->cursor == 3) {
                cs = self->data;
                if (cs->options.camera != 0)
                    cs->options.camera = 0;
                else
                    cs->options.camera = 1;
            }
            if (self->cursor == 4) {
                cs = self->data;
                if (cs->options.coin != 0)
                    cs->options.coin = 0;
                else
                    cs->options.coin = 1;
            }
            if (self->cursor == 5) {
                cs = self->data;
                if (cs->options.vsBonus != 0)
                    cs->options.vsBonus = 0;
                else
                    cs->options.vsBonus = 1;
            }
            if (self->cursor == 6) {
                NextItemButtonColor(self);
            }
            if (self->cursor == 7) {
                CardRwAvailable_Set(self->data->options.cardRwAvailable);
                CardRwOff_Set(self->data->options.cardRw == 0 ? 1 : 0);
                CameraOff_Set(self->data->options.camera == 0 ? 1 : 0);
                Backup_PublishShadowCopy_Inline();
                PcbIdToIpAndModify(0);
                self->next = TESTPAGE_TOP;
            }
        }
    }
    if (phase == TESTPHASE_DRAW) {
        joined = PcbSync_CountJoinedPcbs();
        TestPage_DrawItems(self, g_gameSettingItems, self->cursor + 3);
        if (self->text != 0) {
            DrawText(self->text, 0x16c, 0x30, 2, 1.0f, "GREEN");
            if (joined <= 1) {
                DrawText(self->text, 0x150, 0x60, 7, 1.0f, "OFF");
            } else {
                DrawText(self->text, 0x150, 0x60, 7, 1.0f, "ON %d", joined);
            }
            if (self->data->options.cabinet == 1) {
                DrawText(self->text, 0x15e, 0x90, 2, 1.0f, "%d", self->data->options.cabinet);
            } else {
                DrawText(self->text, 0x15e, 0x90, 4, 1.0f, "%d", self->data->options.cabinet);
            }
            if (self->data->options.cardRwAvailable == 1) {
                if (self->cursor != 1 || self->blink <= 0x1E) {
                    DrawText(self->text, 0x2a, 0xc0, 7, 1.0f, "CARD R/W");
                }
                if (self->data->options.cardRw != 0) {
                    DrawText(self->text, 0x15e, 0xc0, 2, 1.0f, "ON");
                } else {
                    DrawText(self->text, 0x15e, 0xc0, 4, 1.0f, "OFF");
                }
            } else {
                if (self->data->options.cardRw != 0) {
                    DrawText(self->text, 0x2a, 0xc0, 3, 1.0f, "CARD R/W              ON");
                } else {
                    DrawText(self->text, 0x2a, 0xc0, 3, 1.0f, "CARD R/W              OFF");
                }
            }
            if (self->data->options.steeringPower == 0) {
                DrawText(self->text, 0x15e, 0xd8, 4, 1.0f, "OFF");
            } else if (self->data->options.steeringPower == 1) {
                DrawText(self->text, 0x15e, 0xd8, 4, 1.0f, "ON [LIGHT]");
            } else {
                DrawText(self->text, 0x15e, 0xd8, 2, 1.0f, "ON [NORMAL]");
            }
            if (self->data->options.camera != 0) {
                DrawText(self->text, 0x15e, 0xf0, 2, 1.0f, "ON");
            } else {
                DrawText(self->text, 0x15e, 0xf0, 4, 1.0f, "OFF");
            }
            if (self->data->options.coin != 0) {
                DrawText(self->text, 0x15e, 0x108, 2, 1.0f, "100 YEN");
            } else {
                DrawText(self->text, 0x15e, 0x108, 4, 1.0f, "1 COIN");
            }
            if (self->data->options.cabinet == 1) {
                if (self->cursor != 5 || self->blink <= 0x1E) {
                    DrawText(self->text, 0x2a, 0x120, 7, 1.0f, "VS BONUS");
                }
                if (self->data->options.vsBonus != 0) {
                    DrawText(self->text, 0x15e, 0x120, 4, 1.0f, "ON");
                } else {
                    DrawText(self->text, 0x15e, 0x120, 2, 1.0f, "OFF");
                }
            } else {
                if (self->data->options.vsBonus != 0) {
                    DrawText(self->text, 0x2a, 0x120, 3, 1.0f, "VS BONUS              ON");
                } else {
                    DrawText(self->text, 0x2a, 0x120, 3, 1.0f, "VS BONUS              OFF");
                }
            }
            if (self->data->panel.itemButtonBlue != 0) {
                if (self->data->panel.itemButtonRed != 0) {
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


/* The game settings page of region 1 (ENG(A)); UI_PageDispatcher picks
 * the page by BackupData::options.region. */
int GameSetting_Page_EngA(TestPage *self, int phase, int startCursor)
{
    InputPlayer *pl;
    BackupData *cs;
    int joined;
    if (phase == TESTPHASE_ENTER) self->cursor = 8;
    if (phase == TESTPHASE_INPUT) {
        pl = GetInputManager()->GetPlayer(0);
        if (GameSetting_Pressed(pl, INPUT_SERVICE)) {
            self->blink = 0x1F;
            if (++self->cursor > 8) self->cursor = 0;
            if (self->data->options.cabinet != 1 && self->cursor == 1) ++self->cursor;
            if (self->data->options.cardRwAvailable == 0 && self->cursor == 2) ++self->cursor;
            if (self->data->options.cabinet != 1 && self->cursor == 6) ++self->cursor;
        }
        if (self->data->options.cabinet != 1 && PcbSlot_IsReadyByIndex(0)) {
            self->data->options.cardRwAvailable = PcbSlot_GetByIndex(0)->hdr.bytes.status.cardRw ? 1 : 0;
            self->data->options.vsBonus = PcbSlot_GetByIndex(0)->hdr.bytes.status.vsBonus ? 1 : 0;
        }
        if (GameSetting_Pressed(pl, INPUT_TEST)) {
            if (self->cursor == 0) {
                cs = self->data;
                if (++cs->options.cabinet > 4) self->data->options.cabinet = 1;
            }
            if (self->cursor == 1 && self->data->options.cabinet == 1) {
                cs = self->data;
                if (cs->options.cardRwAvailable != 0)
                    cs->options.cardRwAvailable = 0;
                else
                    cs->options.cardRwAvailable = 1;
            }
            if (self->cursor == 2) {
                cs = self->data;
                if (cs->options.cardRw != 0)
                    cs->options.cardRw = 0;
                else
                    cs->options.cardRw = 1;
            }
            if (self->cursor == 3) {
                cs = self->data;
                cs->options.steeringPower = (cs->options.steeringPower + 1) % 3;
            }
            if (self->cursor == 4) {
                cs = self->data;
                if (cs->options.camera != 0)
                    cs->options.camera = 0;
                else
                    cs->options.camera = 1;
            }
            if (self->cursor == 5) {
                cs = self->data;
                if (cs->options.speedKmh != 0)
                    cs->options.speedKmh = 0;
                else
                    cs->options.speedKmh = 1;
            }
            if (self->cursor == 6) {
                cs = self->data;
                if (cs->options.vsBonus != 0)
                    cs->options.vsBonus = 0;
                else
                    cs->options.vsBonus = 1;
            }
            if (self->cursor == 7) {
                NextItemButtonColor(self);
            }
            if (self->cursor == 8) {
                CardRwAvailable_Set(self->data->options.cardRwAvailable);
                CardRwOff_Set(self->data->options.cardRw == 0 ? 1 : 0);
                CameraOff_Set(self->data->options.camera == 0 ? 1 : 0);
                Backup_PublishShadowCopy_Inline();
                PcbIdToIpAndModify(0);
                self->next = TESTPAGE_TOP;
            }
        }
    }
    if (phase == TESTPHASE_DRAW) {
        joined = PcbSync_CountJoinedPcbs();
        TestPage_DrawItems(self, g_gameSettingItemsEngA, self->cursor + 3);
        if (self->text != 0) {
            DrawText(self->text, 0x16c, 0x30, 2, 1.0f, "GREEN");
            if (joined <= 1) {
                DrawText(self->text, 0x150, 0x60, 7, 1.0f, "OFF");
            } else {
                DrawText(self->text, 0x150, 0x60, 7, 1.0f, "ON %d", joined);
            }
            if (self->data->options.cabinet == 1) {
                DrawText(self->text, 0x15e, 0x90, 2, 1.0f, "%d", self->data->options.cabinet);
            } else {
                DrawText(self->text, 0x15e, 0x90, 4, 1.0f, "%d", self->data->options.cabinet);
            }
            if (self->data->options.cabinet == 1) {
                if (self->cursor != 1 || self->blink <= 0x1E) {
                    DrawText(self->text, 0x2a, 0xc0, 7, 1.0f, "GAME MODE");
                }
                if (self->data->options.cardRwAvailable != 0) {
                    DrawText(self->text, 0x15e, 0xc0, 2, 1.0f, "CARD GAME");
                } else {
                    DrawText(self->text, 0x15e, 0xc0, 4, 1.0f, "NON CARD GAME");
                }
            } else {
                if (self->data->options.cardRwAvailable != 0) {
                    DrawText(self->text, 0x2a, 0xc0, 3, 1.0f, "GAME MODE             CARD GAME");
                } else {
                    DrawText(self->text, 0x2a, 0xc0, 3, 1.0f, "GAME MODE             NON CARD GAME");
                }
            }
            if (self->data->options.cardRwAvailable == 1) {
                if (self->cursor != 2 || self->blink <= 0x1E) {
                    DrawText(self->text, 0x2a, 0xd8, 7, 1.0f, "CARD R/W");
                }
                if (self->data->options.cardRw != 0) {
                    DrawText(self->text, 0x15e, 0xd8, 2, 1.0f, "ON");
                } else {
                    DrawText(self->text, 0x15e, 0xd8, 4, 1.0f, "OFF");
                }
            } else {
                if (self->data->options.cardRw != 0) {
                    DrawText(self->text, 0x2a, 0xd8, 3, 1.0f, "CARD R/W              ON");
                } else {
                    DrawText(self->text, 0x2a, 0xd8, 3, 1.0f, "CARD R/W              OFF");
                }
            }
            if (self->data->options.steeringPower == 0) {
                DrawText(self->text, 0x15e, 0xf0, 4, 1.0f, "OFF");
            } else if (self->data->options.steeringPower == 1) {
                DrawText(self->text, 0x15e, 0xf0, 4, 1.0f, "ON [LIGHT]");
            } else {
                DrawText(self->text, 0x15e, 0xf0, 2, 1.0f, "ON [NORMAL]");
            }
            if (self->data->options.camera != 0) {
                DrawText(self->text, 0x15e, 0x108, 2, 1.0f, "ON");
            } else {
                DrawText(self->text, 0x15e, 0x108, 4, 1.0f, "OFF");
            }
            if (self->data->options.speedKmh != 0) {
                DrawText(self->text, 0x15e, 0x120, 2, 1.0f, "KM/H");
            } else {
                DrawText(self->text, 0x15e, 0x120, 4, 1.0f, "MPH");
            }
            if (self->data->options.cabinet == 1) {
                if (self->cursor != 6 || self->blink <= 0x1E) {
                    DrawText(self->text, 0x2a, 0x138, 7, 1.0f, "VS BONUS");
                }
                if (self->data->options.vsBonus != 0) {
                    DrawText(self->text, 0x15e, 0x138, 4, 1.0f, "ON");
                } else {
                    DrawText(self->text, 0x15e, 0x138, 2, 1.0f, "OFF");
                }
            } else {
                if (self->data->options.vsBonus != 0) {
                    DrawText(self->text, 0x2a, 0x138, 3, 1.0f, "VS BONUS              ON");
                } else {
                    DrawText(self->text, 0x2a, 0x138, 3, 1.0f, "VS BONUS              OFF");
                }
            }
            if (self->data->panel.itemButtonBlue != 0) {
                if (self->data->panel.itemButtonRed != 0) {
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


/* The game settings page of region 2 (ENG). */
int GameSetting_Page_Eng(TestPage *self, int phase, int startCursor)
{
    InputPlayer *pl;
    BackupData *cs;
    int joined;
    if (phase == TESTPHASE_ENTER) self->cursor = 6;
    if (phase == TESTPHASE_INPUT) {
        pl = GetInputManager()->GetPlayer(0);
        if (GameSetting_Pressed(pl, INPUT_SERVICE)) {
            self->blink = 0x1F;
            if (++self->cursor > 6) self->cursor = 0;
            if (self->data->options.cabinet != 1 && self->cursor == 4) ++self->cursor;
        }
        if (self->data->options.cabinet != 1 && PcbSlot_IsReadyByIndex(0)) {
            self->data->options.vsBonus = PcbSlot_GetByIndex(0)->hdr.bytes.status.vsBonus ? 1 : 0;
        }
        if (GameSetting_Pressed(pl, INPUT_TEST)) {
            if (self->cursor == 0) {
                cs = self->data;
                if (++cs->options.cabinet > 4) self->data->options.cabinet = 1;
            }
            if (self->cursor == 1) {
                cs = self->data;
                cs->options.steeringPower = (cs->options.steeringPower + 1) % 3;
            }
            if (self->cursor == 2) {
                cs = self->data;
                if (cs->options.camera != 0)
                    cs->options.camera = 0;
                else
                    cs->options.camera = 1;
            }
            if (self->cursor == 3) {
                cs = self->data;
                if (cs->options.speedKmh != 0)
                    cs->options.speedKmh = 0;
                else
                    cs->options.speedKmh = 1;
            }
            if (self->cursor == 4) {
                cs = self->data;
                if (cs->options.vsBonus != 0)
                    cs->options.vsBonus = 0;
                else
                    cs->options.vsBonus = 1;
            }
            if (self->cursor == 5) {
                NextItemButtonColor(self);
            }
            if (self->cursor == 6) {
                CameraOff_Set(self->data->options.camera == 0 ? 1 : 0);
                Backup_PublishShadowCopy_Inline();
                PcbIdToIpAndModify(0);
                self->next = TESTPAGE_TOP;
            }
        }
    }
    if (phase == TESTPHASE_DRAW) {
        joined = PcbSync_CountJoinedPcbs();
        TestPage_DrawItems(self, g_gameSettingItemsEng, self->cursor + 3);
        if (self->text != 0) {
            DrawText(self->text, 0x16c, 0x30, 2, 1.0f, "GREEN");
            if (joined <= 1) {
                DrawText(self->text, 0x150, 0x60, 7, 1.0f, "OFF");
            } else {
                DrawText(self->text, 0x150, 0x60, 7, 1.0f, "ON %d", joined);
            }
            if (self->data->options.cabinet == 1) {
                DrawText(self->text, 0x15e, 0x90, 2, 1.0f, "%d", self->data->options.cabinet);
            } else {
                DrawText(self->text, 0x15e, 0x90, 4, 1.0f, "%d", self->data->options.cabinet);
            }
            if (self->data->options.steeringPower == 0) {
                DrawText(self->text, 0x15e, 0xc0, 4, 1.0f, "OFF");
            } else if (self->data->options.steeringPower == 1) {
                DrawText(self->text, 0x15e, 0xc0, 4, 1.0f, "ON [LIGHT]");
            } else {
                DrawText(self->text, 0x15e, 0xc0, 2, 1.0f, "ON [NORMAL]");
            }
            if (self->data->options.camera != 0) {
                DrawText(self->text, 0x15e, 0xd8, 2, 1.0f, "ON");
            } else {
                DrawText(self->text, 0x15e, 0xd8, 4, 1.0f, "OFF");
            }
            if (self->data->options.speedKmh != 0) {
                DrawText(self->text, 0x15e, 0xf0, 4, 1.0f, "KM/H");
            } else {
                DrawText(self->text, 0x15e, 0xf0, 2, 1.0f, "MPH");
            }
            if (self->data->options.cabinet == 1) {
                if (self->cursor != 4 || self->blink <= 0x1E) {
                    DrawText(self->text, 0x2a, 0x108, 7, 1.0f, "VS BONUS");
                }
                if (self->data->options.vsBonus != 0) {
                    DrawText(self->text, 0x15e, 0x108, 4, 1.0f, "ON");
                } else {
                    DrawText(self->text, 0x15e, 0x108, 2, 1.0f, "OFF");
                }
            } else {
                if (self->data->options.vsBonus != 0) {
                    DrawText(self->text, 0x2a, 0x108, 3, 1.0f, "VS BONUS              ON");
                } else {
                    DrawText(self->text, 0x2a, 0x108, 3, 1.0f, "VS BONUS              OFF");
                }
            }
            if (self->data->panel.itemButtonBlue != 0) {
                if (self->data->panel.itemButtonRed != 0) {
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
}


/* The test pages take the line to open on (startCursor, -1 for the page's
 * default); most ignore it. */
extern "C" int IoTest_Page(TestPage *self, int phase, int startCursor)
{
    InputPlayer *pl;
    if (phase == TESTPHASE_ENTER) {
        if (startCursor == -1) {
            self->cursor = 4;
        } else {
            self->cursor = startCursor;
        }
    }
    if (phase == TESTPHASE_INPUT) {
        pl = GetInputManager()->GetPlayer(0);
        if (pl->IsPressed(INPUT_SERVICE)) {
            self->blink = 0x1F;
            self->cursor++;
            if (g_bootCountdownFrames != 0 && self->cursor == 3) {
                self->cursor++;
            }
            if (self->cursor > 4) {
                self->cursor = 0;
            }
        }
        if (pl->IsPressed(INPUT_TEST)) {
            if (self->cursor == 4) {
                self->next = TESTPAGE_TOP;
            } else {
                self->next = self->cursor + TESTPAGE_IF_INIT;
                UI_PageDispatcher(self, TESTPHASE_ENTER);
            }
        }
    }
    if (phase == TESTPHASE_DRAW) {
        TestPage_DrawItems(self, g_ioTestItems, self->cursor + 1);
        if (!CameraCheck_IsReady()) {
            DrawText(self->text, 0x2A, 0xA8, 3, 1.0f, "CAMERA CHECK (WAIT %02d)", g_bootCountdownFrames / 60);
        } else if (self->cursor != 3) {
            DrawText(self->text, 0x2A, 0xA8, 7, 1.0f, "CAMERA CHECK");
        } else if (self->blink <= 0x1E) {
            DrawText(self->text, 0x2A, 0xA8, 7, 1.0f, "CAMERA CHECK");
        }
    }
    return 1;
}


/* Test mode: wheel and pedal calibration. It first lets the steering board
 * centre the wheel ("HANDLE INITIALIZE WAIT", BeginTimedNeutral and
 * TimerTick; status 2 shows PCB INITIALIZE ERROR), then shows the wheel
 * and pedals against the values taken on entry. SERVICE saves the present
 * readings and the wheel position as the new neutral and goes on to the
 * switch test. */
extern "C" int HandleInitialize_Page(TestPage *self, int phase, int startCursor)
{
    int steer;
    int accel;
    int brake;
    if (phase == TESTPHASE_ENTER) {
        if (self->ready == 0) {
            StrPcb_GetInstance()->BeginTimedNeutral();
        }
        self->steer = g_jvsOperatorBits[4];
        self->accel = g_jvsOperatorBits[5];
        self->brake = g_jvsOperatorBits[6];
    }
    if (phase == TESTPHASE_INPUT) {
        if (self->ready == 0) {
            self->status = StrPcb_GetInstance()->TimerTick();
            if (self->status != 0) {
                self->ready = 1;
            }
            return 1;
        }
        steer = g_jvsOperatorBits[4];
        accel = g_jvsOperatorBits[5];
        brake = g_jvsOperatorBits[6];
        if (GetInputManager()->GetPlayer(0)->IsPressed(INPUT_SERVICE)) {
            self->data->steerCalib = steer;
            self->steer = steer;
            self->data->accelCalib = accel;
            self->accel = accel;
            self->data->brakeCalib = brake;
            self->brake = brake;
            clInputJAMMA::SetSteeringCalibration(self->steer);
            clInputJAMMA::SetAccelCalibration(self->accel);
            clInputJAMMA::SetBrakeCalibration(self->brake);
            self->data->posCalib = StrPcb_GetInstance()->GetReceivedPosData();
            StrPcb_GetInstance()->SetPositionTarget(self->data->posCalib);
            Backup_PublishShadowCopy_Inline();
            self->next = TESTPAGE_SWITCH_TEST;
            SwitchTest_Page(self, 0, -1);
        }
    }
    if (phase == TESTPHASE_DRAW) {
        if (self->ready == 0) {
            if (self->blink <= 0x1E) {
                DrawText(self->text, 0x7E, 0xD8, 7, 1.0f, "HANDLE INITIALIZE WAIT");
            }
            return 1;
        }
        TestPage_DrawItems(self, g_handleInitItems, -1);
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
/* The three readings are s32 (long): as int the compiler copies the
 * undivided accelerator value forward and the pedals trade registers. */
extern "C" int SwitchTest_Page(TestPage *self, int phase, int startCursor)
{
    InputPlayer *pl;
    unsigned short coin = g_jvsOperatorBits[12];
    s32 steer;
    s32 accel;
    s32 brake;
    if (phase == TESTPHASE_ENTER) {
        self->steer = self->data->steerCalib;
        self->accel = self->data->accelCalib;
        self->brake = self->data->brakeCalib;
        self->lastCoin = coin;
        self->coins = 0;
        self->flash = 0;
    }
    if (phase == TESTPHASE_INPUT) {
        pl = GetInputManager()->GetPlayer(0);
        if (coin == self->lastCoin + 1) {
            self->lastCoin = coin;
            self->coins = (self->coins + 1) % 1000;
            self->flash = 16;
        }
        if (self->flash > 0) {
            self->flash--;
        }
        if (pl->IsHeld(INPUT_TEST) && pl->IsHeld(INPUT_SERVICE)) {
            self->next = TESTPAGE_IO_TEST;
            IoTest_Page(self, 0, 1);
        }
    }
    if (phase == TESTPHASE_DRAW) {
        pl = GetInputManager()->GetPlayer(0);
        steer = g_jvsOperatorBits[4] - self->steer;
        accel = g_jvsOperatorBits[5] - self->accel;
        brake = g_jvsOperatorBits[6] - self->brake;
        if (accel < 0) {
            accel = 0;
        }
        if (brake < 0) {
            brake = 0;
        }
        steer /= 64;
        accel /= 64;
        brake /= 64;
        if (self->text != 0) {
            DrawText(self->text, 0x134, 0x48, 4, 1.0f, "RED");
            if (self->flash != 0) {
                DrawText(self->text, 0x15E, 0x78, 4, 1.0f, "%d", self->coins);
            } else {
                DrawText(self->text, 0x15E, 0x78, 7, 1.0f, "%d", self->coins);
            }
            if (pl->IsHeld(INPUT_SERVICE)) {
                DrawText(self->text, 0x15E, 0x90, 4, 1.0f, "ON");
            } else {
                DrawText(self->text, 0x15E, 0x90, 7, 1.0f, "OFF");
            }
            if (pl->IsHeld(INPUT_TEST)) {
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
            DrawText(self->text, 0x15E, 0xD8, 7, 1.0f, "%d", accel);
            if (accel >= 0x140) {
                DrawText(self->text, 0x1B2, 0xD8, 2, 1.0f, "OK");
            }
            DrawText(self->text, 0x15E, 0xF0, 7, 1.0f, "%d", brake);
            if (brake >= 0x140) {
                DrawText(self->text, 0x1B2, 0xF0, 2, 1.0f, "OK");
            }
            if (pl->IsHeld(INPUT_ITEM)) {
                DrawText(self->text, 0x15E, 0x108, 4, 1.0f, "ON");
            } else {
                DrawText(self->text, 0x15E, 0x108, 7, 1.0f, "OFF");
            }
            if (pl->IsHeld(INPUT_CANCEL)) {
                DrawText(self->text, 0x15E, 0x120, 4, 1.0f, "ON");
            } else {
                DrawText(self->text, 0x15E, 0x120, 7, 1.0f, "OFF");
            }
        }
        TestPage_DrawItems(self, g_switchTestMenuItems, -1);
    }
    return 1;
}

/* Test mode: the item and cancel button lamps; TEST turns the chosen one on
 * or off, EXIT turns both off and goes back to the I/O test. */
extern "C" int LampTestIndiv_Page(TestPage *self, int phase, int startCursor)
{
    InputPlayer *pl;
    if (phase == TESTPHASE_ENTER) {
        self->cursor = 2;
        self->itemLamp = 0;
        self->cancelLamp = 0;
        StrPcb_GetInstance()->ClearStatusBits(STRPCB_LAMP_BLUE);
        StrPcb_GetInstance()->ClearStatusBits(STRPCB_LAMP_RED);
    }
    if (phase == TESTPHASE_INPUT) {
        pl = GetInputManager()->GetPlayer(0);
        if (pl->IsPressed(INPUT_SERVICE)) {
            self->blink = 0x1F;
            if (++self->cursor > 2) {
                self->cursor = 0;
            }
        }
        if (pl->IsPressed(INPUT_TEST)) {
            if (self->cursor == 0) {
                if (self->itemLamp == 0) {
                    self->itemLamp = 1;
                    StrPcb_GetInstance()->SetStatusBits(STRPCB_LAMP_BLUE, 1);
                } else {
                    self->itemLamp = 0;
                    StrPcb_GetInstance()->ClearStatusBits(STRPCB_LAMP_BLUE);
                }
            }
            if (self->cursor == 1) {
                if (self->cancelLamp == 0) {
                    self->cancelLamp = 1;
                    StrPcb_GetInstance()->SetStatusBits(STRPCB_LAMP_RED, 1);
                } else {
                    self->cancelLamp = 0;
                    StrPcb_GetInstance()->ClearStatusBits(STRPCB_LAMP_RED);
                }
            }
            if (self->cursor == 2) {
                StrPcb_GetInstance()->ClearStatusBits(STRPCB_LAMP_BLUE);
                StrPcb_GetInstance()->ClearStatusBits(STRPCB_LAMP_RED);
                self->next = TESTPAGE_IO_TEST;
                IoTest_Page(self, 0, 2);
            }
        }
    }
    if (phase == TESTPHASE_DRAW) {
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


/* Test mode: the camera picture. Until the cabinet number is on the
 * outputs it shows "CAMERA IP INITIALIZE WAIT"; then it starts a capture
 * and draws each new image, ITEM switches between MIRROR (live) and PHOTO
 * (held). TEST on V or H POSITION edits it, SERVICE then moves the picture
 * (namCamOffsetY -12..12, namCamOffsetX -16..16); EXIT saves and goes back
 * to the I/O test. */
extern "C" int CameraTest_Page(TestPage *self, int phase, int startCursor)
{
    NamCamCapture *img;
    InputPlayer *pl;
    if (phase == TESTPHASE_ENTER) {
        self->cursor = 2;
        self->sub = 0;
        self->timer = -1;
        DestroyImage();
    }
    if (phase == TESTPHASE_INPUT) {
        if (!StrPcb_GetInstance()->IsCabinetIdOutputDone()) {
            return 1;
        }
        img = g_cameraTestImage;
        if (img == 0) {
            img = new NamCamCapture;
            g_cameraTestImage = img;
            img->Start();
        } else if (self->sub == 0) {
            if (CameraAvailable_Get() && img->active) {
                char *handle;
                char info[0x10];
                if (NamCam_PollImage(&handle, 0) == 1) {
                    NamCam_LoadImage(handle, img->tex, info);
                    img->ready = 1;
                }
            }
        } else {
            if (CameraAvailable_Get() && img->active) {
                char *handle;
                NamCam_PollImage(&handle, 0);
            }
        }
        pl = GetInputManager()->GetPlayer(0);
        if (pl->IsPressed(INPUT_ITEM)) {
            if (self->sub == 0) {
                self->sub = 1;
            } else {
                self->sub = 0;
            }
        }
        if (self->timer == -1) {
            if (pl->IsPressed(INPUT_SERVICE)) {
                self->blink = 0x1F;
                if (++self->cursor > 2) {
                    self->cursor = 0;
                }
            }
            if (pl->IsPressed(INPUT_TEST)) {
                if (self->cursor == 0 || self->cursor == 1) {
                    self->timer = 0;
                }
                if (self->cursor == 2) {
                    DestroyImage();
                    Backup_PublishShadowCopy_Inline();
                    self->next = TESTPAGE_IO_TEST;
                    IoTest_Page(self, 0, 3);
                }
            }
        } else {
            if (pl->IsPressed(INPUT_TEST)) {
                self->blink = 0x1F;
                if (++self->timer >= 2) {
                    self->timer = -1;
                }
            }
            if (pl->IsPressed(INPUT_SERVICE)) {
                if (self->cursor == 0) {
                    if (self->timer == 0) {
                        if (--self->data->panel.namCamOffsetY < -12) {
                            self->data->panel.namCamOffsetY = -12;
                        }
                    } else {
                        if (++self->data->panel.namCamOffsetY > 12) {
                            self->data->panel.namCamOffsetY = 12;
                        }
                    }
                } else {
                    if (self->timer == 0) {
                        if (--self->data->panel.namCamOffsetX < -16) {
                            self->data->panel.namCamOffsetX = -16;
                        }
                    } else {
                        if (++self->data->panel.namCamOffsetX > 16) {
                            self->data->panel.namCamOffsetX = 16;
                        }
                    }
                }
            }
        }
    }
    if (phase == TESTPHASE_DRAW && self->text != 0) {
        if (!StrPcb_GetInstance()->IsCabinetIdOutputDone()) {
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
            if (self->data->panel.namCamOffsetY != 12) {
                colX = 4;
            }
            if (self->data->panel.namCamOffsetX != -16) {
                colY = 4;
            }
            if (self->timer == -1) {
                if (self->cursor != 0) {
                    DrawText(self->text, 0x2A, 0x150, 7, 1.0f, "V POSITION");
                } else if (self->blink <= 0x1E) {
                    DrawText(self->text, 0x2A, 0x150, 7, 1.0f, "V POSITION");
                }
                DrawText(self->text, 0x2A, 0x150, 7, 1.0f, "                UP    DOWN    [    ]");
                DrawText(self->text, 0x2A, 0x150, colX, 1.0f, "                               % 04d", -self->data->panel.namCamOffsetY);
                if (self->cursor != 1) {
                    DrawText(self->text, 0x2A, 0x168, 7, 1.0f, "H POSITION");
                } else if (self->blink <= 0x1E) {
                    DrawText(self->text, 0x2A, 0x168, 7, 1.0f, "H POSITION");
                }
                DrawText(self->text, 0x2A, 0x168, 7, 1.0f, "                LEFT  RIGHT   [    ]");
                DrawText(self->text, 0x2A, 0x168, colY, 1.0f, "                               % 04d", self->data->panel.namCamOffsetX);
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
                DrawText(self->text, 0x2A, 0x150, colX, 1.0f, "                               % 04d", -self->data->panel.namCamOffsetY);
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
                DrawText(self->text, 0x2A, 0x168, colY, 1.0f, "                               % 04d", self->data->panel.namCamOffsetX);
                DrawText(self->text, 0x2A, 0x180, 7, 1.0f, "EXIT");
            }
            if (g_cameraTestImage != 0) {
                g_cameraTestImage->Draw(98.0f, 2.0f, 542.0f, 286.0f,
                    (float)self->data->panel.namCamOffsetX, (float)self->data->panel.namCamOffsetY);
                SprSlot_ClearAll();
                g_testModeSprite->AdvanceAnim(0.0165f);
                g_testModeSprite->Draw();
                SpriteHandle_DrawAllLayersThunk1();
                SpriteHandlePool_GC();
            }
        }
    }
    return 1;
}


/* Test mode: the monitor test menu; TEST shows the chosen pattern
 * (clAdjustment) until TEST again, the last entry goes back. */
extern "C" int MonitorTest_Page(TestPage *self, int phase, int startCursor)
{
    InputPlayer *pl;
    if (phase == TESTPHASE_ENTER) {
        self->cursor = 4;
        self->sub = -1;
        self->monitorTest = new clAdjustment(0);
        SpriteHandle_ResetAll();
    }
    if (phase == TESTPHASE_INPUT) {
        pl = GetInputManager()->GetPlayer(0);
        if (self->sub == -1 && pl->IsPressed(INPUT_SERVICE)) {
            self->blink = 0x1F;
            if (++self->cursor > 4) {
                self->cursor = 0;
            }
        }
        if (pl->IsPressed(INPUT_TEST)) {
            if (self->cursor == 4) {
                delete self->monitorTest;
                self->monitorTest = 0;
                self->next = TESTPAGE_TOP;
            }
            if (self->sub == -1) {
                self->sub = self->cursor;
                if (self->monitorTest != 0) {
                    self->monitorTest->Select(self->sub);
                }
            } else {
                self->sub = -1;
            }
        }
        if (self->monitorTest != 0) {
            self->monitorTest->Update();
        }
    }
    if (phase == TESTPHASE_DRAW) {
        if (self->sub == -1) {
            TestPage_DrawItems(self, g_monitorTestItems, self->cursor + 1);
        } else if (self->monitorTest != 0) {
            self->monitorTest->Draw();
        }
        SpriteHandlePool_GC();
    }
    return 1;
}


/* Test mode: the sound page. TEST steps the GAME and ATTRACT volumes
 * (0..15, the defaults 12 and 8 drawn green) and saves on EXIT. REQUEST:
 * SERVICE picks a test sound (0 none, 1 the speaker check, played as
 * RIGHT / LEFT / LEFT+RIGHT for 3 seconds, 2 and 3 a game or attract
 * stream for 10 seconds) and TEST plays it with the volumes set; TEST again
 * stops it. */
extern "C" int SpeakerTest_Page(TestPage *self, int phase, int startCursor)
{
    int streams[2] = {5, 0};
    InputPlayer *pl;
    if (phase == TESTPHASE_ENTER) {
        self->cursor = 7;
        self->sub = 0;
        self->timer = -1;
    }
    if (phase == TESTPHASE_INPUT) {
        pl = GetInputManager()->GetPlayer(0);
        if (self->timer == -1) {
            if (pl->IsPressed(INPUT_SERVICE)) {
                self->blink = 0x1F;
                if (++self->cursor > 7) {
                    self->cursor = 0;
                }
                if (self->cursor == 2) {
                    self->cursor = 6;
                }
            }
            if (pl->IsPressed(INPUT_TEST)) {
                if (self->cursor == 0) {
                    if (++self->data->sound.volume > 15) {
                        self->data->sound.volume = 0;
                    }
                }
                if (self->cursor == 1) {
                    if (++self->data->sound.attractVolume > 15) {
                        self->data->sound.attractVolume = 0;
                    }
                }
                if (self->cursor == 6) {
                    self->blink = 0x1F;
                    self->timer = 0;
                }
                if (self->cursor == 7) {
                    Backup_PublishShadowCopy_Inline();
                    self->next = TESTPAGE_TOP;
                }
            }
        } else if (self->timer == 0) {
            if (pl->IsPressed(INPUT_SERVICE)) {
                if (++self->sub > 3) {
                    self->sub = 0;
                }
            }
            if (pl->IsPressed(INPUT_TEST)) {
                if (self->sub != 0) {
                    clSound_setSystemVolume((self->data->sound.volume << 7) / 15);
                    ClSound_SetGameVolume((self->data->sound.volume << 7) / 15);
                    clSound_setAttractVolume((self->data->sound.attractVolume << 7) / 15);
                    ClStream_SetBus0Volume(self->data->sound.soundMode);
                    ClStream_SetBus1Volume(self->data->sound.soundOption);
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
            if (self->timer <= 0 || pl->IsPressed(INPUT_TEST)) {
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
    if (phase == TESTPHASE_DRAW) {
        TestPage_DrawItems(self, g_speakerTestItems, self->cursor + 2);
        if (self->text != 0) {
            DrawText(self->text, 0x16C, 0x30, 2, 1.0f, "GREEN");
            DrawText(self->text, 0x2A, 0x60, 7, 1.0f, "VOLUME");
            if (self->data->sound.volume == 12) {
                DrawText(self->text, 0x1DC, 0x60, 2, 1.0f, "%d", self->data->sound.volume);
            } else {
                DrawText(self->text, 0x1DC, 0x60, 4, 1.0f, "%d", self->data->sound.volume);
            }
            if (self->data->sound.attractVolume == 8) {
                DrawText(self->text, 0x1DC, 0x78, 2, 1.0f, "%d", self->data->sound.attractVolume);
            } else {
                DrawText(self->text, 0x1DC, 0x78, 4, 1.0f, "%d", self->data->sound.attractVolume);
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

/* The service button moves the cursor down, from `last` back to the top. */
static inline void StepCursor(TestPage *self, InputPlayer *input, int last) {
    if (input->IsPressed(INPUT_SERVICE)) {
        self->blink = 31;
        if (++self->cursor > last) self->cursor = 0;
    }
}
extern "C" {

/* Test mode: the card reader menu. On entry it sends the print font to the
 * reader once (g_printFontSent) and asks its status; a card left inside is
 * ejected first (g_cardRwTopSteps from step 5). TEST opens the page
 * TESTPAGE_CARDRW_CLEANING + cursor, the last entry goes back to the top
 * menu. */
int CardRW_TestTopMenu_Page(TestPage *self, int phase, int startCursor)
{
    if (phase == TESTPHASE_ENTER) {
        self->tick = 0;
        self->error = CARDRW_OK;
        if (startCursor == -1)
            self->cursor = 9;
        else
            self->cursor = startCursor;
        if (g_printFontSent == 0) CardPrintJob_KickFontTransfer();
    }
    if (phase == TESTPHASE_INPUT) {
        InputPlayer *input = GetInputManager()->GetPlayer(0);
        if (self->error != CARDRW_OK) {
            if (input->IsPressed(INPUT_TEST)) self->next = TESTPAGE_TOP;
            return 1;
        }
        if (g_printFontSent == 0) {
            if (!CardPrintJob_TickFontTransfer()) return 1;
            self->error = Sci2Card_GetJobResult();
            if (self->error != CARDRW_OK)
                self->state = -2;
            else if (self->state == -2) {
                if (!Sci2Card_BeginStatus())
                    self->state = -1;
                else
                    self->state = 0;
            }
            if (self->error != CARDRW_ERR_LINK) {
                g_printFontSent = 1;
                self->error = CARDRW_OK;
            }
            return 1;
        }
        if (self->state == -1) {
            if (Sci2Card_BeginStatus() == 1) self->state = 0;
            return 1;
        }
        if (self->state == 0) {
            if (!Sci2Card_WaitStatus()) return 1;
            if (Sci2Card_GetJobResult() != CARDRW_OK) {
                self->state = -2;
                return 1;
            }
            if (!Sci2Card_IsCardInReader())
                self->state = -2;
            else {
                self->state = 5;
                self->tick = g_cardRwTopSteps[self->state].tick;
            }
            return 1;
        }
        if (self->state >= 1) {
            if (self->tick() == 1) {
                ++self->state;
                self->tick = g_cardRwTopSteps[self->state].tick;
                if (self->tick == 0) self->state = -2;
            }
            return 1;
        }
        StepCursor(self, input, 9);
        if (input->IsPressed(INPUT_TEST)) {
            if (self->cursor == 9)
                self->next = TESTPAGE_TOP;
            else {
                self->step = 0;
                int selected = self->cursor;
                self->next = selected + TESTPAGE_CARDRW_CLEANING;
                UI_PageDispatcher(self, 0);
            }
        }
    }
    if (phase == TESTPHASE_DRAW) {
        if (self->error != CARDRW_OK) {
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
            TestPage_DrawItems(self, g_cardRwTopItems, self->cursor + 1);
        }
    }
    return 1;
}
}

/* Entering a card test page: the cursor on the second line, no test running. */
/* The service button moves the cursor between the two menu lines. */
static inline void StepCardTestMenu(TestPage *self, InputPlayer *input) {
    if (self->error == CARDRW_OK && input->IsPressed(INPUT_SERVICE)) {
        self->blink = 31;
        if (++self->sub > 1) self->sub = 0;
    }
}

static inline void ShowCardRwStatus(TestPage *self) {
    if (self->text != 0) {
        unsigned char status1, status2, status3;
        Sci2Card_Singleton_Get()->GetResponseStatus(&status1, &status2, &status3);
        CardRwStatus_Draw(self, status1, status2, status3);
    }
}

/* Shows the error of the card reader and goes back to the menu. */
static inline void FailCardTest(TestPage *self) {
    self->failed = 1;
    self->blink = 31;
    self->step = 0;
}

/* The cursor goes off the menu and the test takes its first step. */
static inline void StartCardTest(TestPage *self, CardFlowStep *steps) {
    self->sub = 100;
    self->step = 1;
    self->blink = 0;
    self->tick = steps[self->step].tick;
    self->error = CARDRW_OK;
}

static inline void ResetCardTest(TestPage *self) {
    self->sub = 1;
    self->step = 0;
    self->tick = 0;
    self->error = CARDRW_OK;
}

/* Card test: runs the reader's cleaning with a cleaning card (g_cleaningTestSteps). */
extern "C" int CardRW_CleaningTest_Page(TestPage *self, int phase, int startCursor)
{
    if (phase == TESTPHASE_ENTER) {
        ResetCardTest(self);
    }
    if (phase == TESTPHASE_INPUT) {
        if (self->step == 0) {
            InputPlayer *input = GetInputManager()->GetPlayer(0);
            StepCardTestMenu(self, input);
            if (input->IsPressed(INPUT_TEST)) {
                if (self->sub == 0) {
                    StartCardTest(self, g_cleaningTestSteps);
                } else {
                    self->next = TESTPAGE_CARD_TEST;
                    CardRW_TestTopMenu_Page(self, 0, 0);
                }
            }
        } else {
            if (self->tick() == 1) {
                if (g_cleaningTestSteps[self->step].checkError)
                    self->error = Sci2Card_GetJobResult();
                if (self->step == 2 && self->error == CARDRW_NO_CARD) {
                    self->step = 0;
                    self->error = CARDRW_OK;
                }
                if (self->error != CARDRW_OK)
                    self->step = 0;
                else {
                    ++self->step;
                    self->tick = g_cleaningTestSteps[self->step].tick;
                    if (self->tick == 0) {
                        Backup_PublishShadowCopy();
                        Backup_PublishShadowCopy_Inline();
                        self->next = TESTPAGE_CARD_TEST;
                        CardRW_TestTopMenu_Page(self, 0, 0);
                    }
                }
            }
        }
    }
    if (phase == TESTPHASE_DRAW) {
        TestPage_DrawItems(self, g_cleaningTestItems, self->sub + 3);
        ShowCardRwStatus(self);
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

/* Card test: writes and reads back a card (g_readWriteTestSteps); the
 * backup's card record is put back afterwards. */
extern "C" int CardRW_ReadWriteTest_Page(TestPage *self, int phase, int startCursor)
{
    if (phase == TESTPHASE_ENTER) {
        ResetCardTest(self);
        BackupData *backup = self->data;
        self->keptCard = backup->card;
    }
    if (phase == TESTPHASE_INPUT) {
        if (self->step == 0) {
            InputPlayer *input = GetInputManager()->GetPlayer(0);
            StepCardTestMenu(self, input);
            if (input->IsPressed(INPUT_TEST)) {
                if (self->sub == 0) {
                    StartCardTest(self, g_readWriteTestSteps);
                    self->error = CardRW_CheckError();
                    if (self->error != CARDRW_OK) {
                        FailCardTest(self);
                    }
                } else {
                    self->next = TESTPAGE_CARD_TEST;
                    CardRW_TestTopMenu_Page(self, 0, 1);
                }
            }
        } else {
            if (self->tick() == 1) {
                if (g_readWriteTestSteps[self->step].checkError)
                    self->error = Sci2Card_GetJobResult();
                if (self->error != CARDRW_OK)
                    self->step = 0;
                else {
                    ++self->step;
                    self->tick = g_readWriteTestSteps[self->step].tick;
                    if (self->tick == 0) {
                        BackupData *backup = self->data;
                        backup->card = self->keptCard;
                        Backup_PublishShadowCopy_Inline();
                        self->next = TESTPAGE_CARD_TEST;
                        CardRW_TestTopMenu_Page(self, 0, 1);
                    }
                }
            }
        }
    }
    if (phase == TESTPHASE_DRAW) {
        TestPage_DrawItems(self, g_readWriteTestItems, self->sub + 3);
        ShowCardRwStatus(self);
        if (!CardRW_ErrorDisplay(self, 1, 1, 0) && self->text != 0) {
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

/* Card test: dispenses a new card and ejects it (g_dispenseTestSteps). */
extern "C" int CardRW_DispenseTest_Page(TestPage *self, int phase, int startCursor)
{
    if (phase == TESTPHASE_ENTER) {
        ResetCardTest(self);
    }
    if (phase == TESTPHASE_INPUT) {
        if (self->step == 0) {
            InputPlayer *input = GetInputManager()->GetPlayer(0);
            StepCardTestMenu(self, input);
            if (input->IsPressed(INPUT_TEST)) {
                if (self->sub == 0) {
                    StartCardTest(self, g_dispenseTestSteps);
                    self->error = CardRW_CheckError();
                    if (self->error != CARDRW_OK) {
                        FailCardTest(self);
                    }
                } else {
                    self->next = TESTPAGE_CARD_TEST;
                    CardRW_TestTopMenu_Page(self, 0, 2);
                }
            }
        } else {
            if (self->tick() == 1) {
                if (g_dispenseTestSteps[self->step].checkError)
                    self->error = Sci2Card_GetJobResult();
                if (self->error != CARDRW_OK)
                    self->step = 0;
                else {
                    ++self->step;
                    self->tick = g_dispenseTestSteps[self->step].tick;
                    if (self->tick == 0) {
                        self->next = TESTPAGE_CARD_TEST;
                        CardRW_TestTopMenu_Page(self, 0, 2);
                    }
                }
            }
        }
    }
    if (phase == TESTPHASE_DRAW) {
        TestPage_DrawItems(self, g_dispenseTestItems, self->sub + 3);
        ShowCardRwStatus(self);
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

/* Card test: prints a test card (g_printTestSteps). */
extern "C" int CardRW_PrintTest_Page(TestPage *self, int phase, int startCursor)
{
    if (phase == TESTPHASE_ENTER) {
        ResetCardTest(self);
    }
    if (phase == TESTPHASE_INPUT) {
        if (self->step == 0) {
            InputPlayer *input = GetInputManager()->GetPlayer(0);
            StepCardTestMenu(self, input);
            if (input->IsPressed(INPUT_TEST)) {
                if (self->sub == 0) {
                    StartCardTest(self, g_printTestSteps);
                    self->error = CardRW_CheckError();
                    if (self->error != CARDRW_OK) {
                        FailCardTest(self);
                    }
                } else {
                    self->next = TESTPAGE_CARD_TEST;
                    CardRW_TestTopMenu_Page(self, 0, 3);
                }
            }
        } else {
            if (self->tick() == 1) {
                if (g_printTestSteps[self->step].checkError)
                    self->error = Sci2Card_GetJobResult();
                if (self->error != CARDRW_OK)
                    self->step = 0;
                else {
                    ++self->step;
                    self->tick = g_printTestSteps[self->step].tick;
                    if (self->tick == 0) {
                        self->next = TESTPAGE_CARD_TEST;
                        CardRW_TestTopMenu_Page(self, 0, 3);
                    }
                }
            }
        }
    }
    if (phase == TESTPHASE_DRAW) {
        TestPage_DrawItems(self, g_printTestItems, self->sub + 3);
        ShowCardRwStatus(self);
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

/* Card test: reads a card and says whether it is a game card, a special card or no longer valid (g_cardCheckSteps). */
extern "C" int CardDataCheck_UI(TestPage *self, int phase, int startCursor)
{
    InputPlayer *pl;
    if (phase == TESTPHASE_ENTER) {
        ResetCardTest(self);
        BackupData *backup = self->data;
        self->keptCard = backup->card;
    }
    if (phase == TESTPHASE_INPUT) {
        pl = GetInputManager()->GetPlayer(0);
        if (self->step == 0) {
            if (self->error == CARDRW_OK && pl->IsPressed(INPUT_SERVICE)) {
                self->blink = 0x1F;
                if (++self->sub > 1) {
                    self->sub = 0;
                }
            }
            if (pl->IsPressed(INPUT_TEST)) {
                if (self->sub == 0) {
                    int st;
                    struct Sci2Card *card;
                    self->sub = 0x64;
                    self->step = 1;
                    self->blink = 0;
                    self->tick = g_cardCheckSteps[self->step].tick;
                    self->error = CARDRW_OK;
                    g_playerData.Reset(1);
                    st = 1;
                    card = Sci2Card_Singleton_Get();
                    if (card->IsRetryExhausted() == 1) {
                        st = 0x65;
                    } else if (card->IsWriteError() == 1) {
                        st = 0x66;
                    } else if (card->IsCardJam() == 1) {
                        st = 0x68;
                    } else if (card->IsPrinterError() == 1) {
                        st = 0x69;
                    } else if (card->IsSystemError() == 1) {
                        st = 0x6A;
                    } else if (card->IsCardEmpty() == 1) {
                        st = 2;
                    }
                    self->error = st;
                    if (self->error != CARDRW_OK) {
                        self->failed = 1;
                        self->blink = 0x1F;
                        self->step = 0;
                    }
                } else {
                    self->next = TESTPAGE_CARD_TEST;
                    CardRW_TestTopMenu_Page(self, 0, 4);
                }
            }
        } else if (self->tick != 0) {
            if (self->tick() == 1) {
                if (g_cardCheckSteps[self->step].checkError) {
                    self->error = Sci2Card_GetJobResult();
                }
                if (self->step == 2 && !Sci2Card_IsCardInReader()) {
                    self->step = 0;
                }
                self->step++;
                self->tick = g_cardCheckSteps[self->step].tick;
            }
        } else {
            unsigned char done = 1;
            if (CardRW_ErrorDisplay(self, 0, 1, 0) && !pl->IsPressed(INPUT_TEST)) {
                done = 0;
            }
            if (!self->HasFatalError() || done) {
                BackupData *backup = self->data;
                backup->card = self->keptCard;
                Backup_PublishShadowCopy_Inline();
                self->next = TESTPAGE_CARD_TEST;
                CardRW_TestTopMenu_Page(self, 0, 4);
            }
        }
    }
    if (phase == TESTPHASE_DRAW) {
        self->DrawCardDataCheckItems();
        if (self->text != 0) {
            unsigned char status3;
            unsigned char status2;
            unsigned char status1;
            Sci2Card_Singleton_Get()->GetResponseStatus(&status1, &status2, &status3);
            CardRwStatus_Draw(self, status1, status2, status3);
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
                if (g_playerData.locTestCard) {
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


/* Card test: reads a card, writes its data back and prints its face again (g_cardTransferSteps). */
extern "C" int CardDataTransfer_UI(TestPage *self, int phase, int startCursor)
{
    InputPlayer *pl;
    if (phase == TESTPHASE_ENTER) {
        ResetCardTest(self);
        self->failed = 0;
        PlayerData_ResetForFlow();
    }
    if (phase == TESTPHASE_INPUT) {
        pl = GetInputManager()->GetPlayer(0);
        if (self->step == 0) {
            if (self->error == CARDRW_OK && pl->IsPressed(INPUT_SERVICE)) {
                self->blink = 0x1F;
                if (++self->sub > 1) {
                    self->sub = 0;
                }
            }
            if (pl->IsPressed(INPUT_TEST)) {
                if (self->sub == 0) {
                    int st;
                    st = self->BeginCardDataTransfer(1);
                    self->error = st;
                    if (self->error != CARDRW_OK) {
                        self->failed = 1;
                        self->blink = 0x1F;
                        self->step = 0;
                    }
                } else {
                    self->next = TESTPAGE_CARD_TEST;
                    CardRW_TestTopMenu_Page(self, 0, 5);
                }
            }
        } else if (self->tick != 0) {
            if (self->tick() == 1) {
                if (self->failed == 0 && g_cardTransferSteps[self->step].checkError) {
                    self->error = Sci2Card_GetJobResult();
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
                        self->error = CARDRW_CARD_UNUSABLE;
                        self->failed = 1;
                    } else {
                        g_playerData.update = 1;
                    }
                }
                if (self->step == 8) {
                    g_playerData.update = 0;
                }
                self->step++;
                self->tick = g_cardTransferSteps[self->step].tick;
            }
            if (self->failed && self->HasFatalError()) {
                self->blink = 0x1F;
            }
        } else {
            unsigned char done = 1;
            if (CardRW_ErrorDisplay(self, 0, 1, 0) && !pl->IsPressed(INPUT_TEST)) {
                done = 0;
            }
            if (!self->HasFatalError() || done) {
                self->next = TESTPAGE_CARD_TEST;
                CardRW_TestTopMenu_Page(self, 0, 5);
            }
        }
    }
    if (phase == TESTPHASE_DRAW) {
        self->DrawItems(self->sub + 3);
        if (self->text != 0) {
            unsigned char status3;
            unsigned char status2;
            unsigned char status1;
            Sci2Card_Singleton_Get()->GetResponseStatus(&status1, &status2, &status3);
            CardRwStatus_Draw(self, status1, status2, status3);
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
                if (self->error == CARDRW_OK) {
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

/* Card test: writes the copy of the last card kept in the backup
 * (card.captured, saved at card.savedAt) back to a card
 * (g_dataRepairSteps). */
extern "C" int CardRW_DataRepair_Page(TestPage *self, int phase, int startCursor)
{
    if (phase == TESTPHASE_ENTER) {
        ResetCardTest(self);
        self->failed = 0;
    }
    if (phase == TESTPHASE_INPUT) {
        InputPlayer *input = GetInputManager()->GetPlayer(0);
        if (self->step == 0) {
            StepCardTestMenu(self, input);
            if (input->IsPressed(INPUT_TEST)) {
                if (self->sub == 0) {
                    if (self->GetBackup()->card.captured == 1) {
                        StartCardTest(self, g_dataRepairSteps);
                        self->failed = 0;
                        g_playerData = self->GetBackup()->card.player;
                        self->error = CardRW_CheckError();
                        if (self->error != CARDRW_OK) {
                            self->failed = 1;
                            self->step = 6;
                            self->blink = 31;
                            self->tick = g_dataRepairSteps[self->step].tick;
                        }
                    } else {
                        self->step = 100;
                    }
                } else {
                    self->next = TESTPAGE_CARD_TEST;
                    CardRW_TestTopMenu_Page(self, 0, 6);
                }
            }
        } else if (self->step >= 100) {
            if (++self->step >= 280) {
                self->next = TESTPAGE_CARD_TEST;
                CardRW_TestTopMenu_Page(self, 0, 6);
            }
        } else {
            if (self->tick != 0) {
                if (self->tick() == 1) {
                    if (!self->failed && g_dataRepairSteps[self->step].checkError) {
                        self->error = Sci2Card_GetJobResult();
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
                if (self->failed && self->HasFatalError()) self->blink = 31;
            } else {
                unsigned char leave = 1;
                if (CardRW_ErrorDisplay(self, 0, 1, 0) && !input->IsPressed(INPUT_TEST)) leave = 0;
                if (!self->HasFatalError() || leave) {
                    self->next = TESTPAGE_CARD_TEST;
                    CardRW_TestTopMenu_Page(self, 0, 6);
                }
            }
        }
    }
    if (phase == TESTPHASE_DRAW) {
        TestPage_DrawItems(self, g_dataRepairItems, self->sub + 4);
        ShowCardRwStatus(self);
        if (self->text != 0) {
            BackupData *backup = self->GetBackup();
            if (backup->card.captured == 1) {
                DrawText(self->text, 252, 96, 7, 1.0f, "%04d/%02d/%02d %02d:%02d", backup->card.savedAt.year,
                    backup->card.savedAt.mon + 1, backup->card.savedAt.mday, backup->card.savedAt.hour, backup->card.savedAt.min);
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
                        if (self->error == CARDRW_OK)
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

/* Card test: prints a card's surface again (g_reprintSteps). */
extern "C" int CardRW_Reprint_Page(TestPage *self, int phase, int startCursor)
{
    if (phase == TESTPHASE_ENTER) {
        ResetCardTest(self);
        self->failed = 0;
    }
    if (phase == TESTPHASE_INPUT) {
        InputPlayer *input = GetInputManager()->GetPlayer(0);
        if (self->step == 0) {
            StepCardTestMenu(self, input);
            if (input->IsPressed(INPUT_TEST)) {
                if (self->sub == 0) {
                    StartCardTest(self, g_reprintSteps);
                    self->failed = 0;
                    self->error = CardRW_CheckError();
                    if (self->error != CARDRW_OK) {
                        FailCardTest(self);
                    }
                } else {
                    self->next = TESTPAGE_CARD_TEST;
                    CardRW_TestTopMenu_Page(self, 0, 7);
                }
            }
        } else {
            if (self->tick != 0) {
                if (self->tick() == 1) {
                    if (!self->failed && g_reprintSteps[self->step].checkError) {
                        self->error = Sci2Card_GetJobResult();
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
                if (self->failed && self->HasFatalError()) self->blink = 31;
            } else {
                unsigned char leave = 1;
                if (CardRW_ErrorDisplay(self, 0, 1, 0) && !input->IsPressed(INPUT_TEST)) leave = 0;
                if (!self->HasFatalError() || leave) {
                    self->next = TESTPAGE_CARD_TEST;
                    CardRW_TestTopMenu_Page(self, 0, 7);
                }
            }
        }
    }
    if (phase == TESTPHASE_DRAW) {
        TestPage_DrawItems(self, g_reprintItems, self->sub + 3);
        ShowCardRwStatus(self);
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

/* Card test: initializes the reader and shows its error, if any. */
extern "C" int CardRW_HardwareInit_Page(TestPage *self, int phase, int startCursor)
{
    if (phase == TESTPHASE_ENTER) {
        self->sub = 1;
        self->step = 0;
        self->initError = 0;
        self->tick = 0;
    }
    if (phase == TESTPHASE_INPUT) {
        if (self->step == 0) {
            InputPlayer *input = GetInputManager()->GetPlayer(0);
            if (input->IsPressed(INPUT_SERVICE)) {
                self->blink = 31;
                if (++self->sub > 1) self->sub = 0;
            }
            if (input->IsPressed(INPUT_TEST)) {
                if (self->sub == 0) {
                    self->sub = 100;
                    self->step = 1;
                    self->blink = 0;
                } else {
                    self->next = TESTPAGE_CARD_TEST;
                    CardRW_TestTopMenu_Page(self, 0, 8);
                }
            }
        } else if (self->initError != 0) {
            InputPlayer *input = GetInputManager()->GetPlayer(0);
            if (input->IsPressed(INPUT_TEST)) {
                self->next = TESTPAGE_CARD_TEST;
                CardRW_TestTopMenu_Page(self, 0, 8);
            }
        } else if (self->step == 1) {
            Sci2Card_Singleton_Get()->SendCmdInit(1);
            ++self->step;
        } else if (self->step == 2) {
            struct Sci2Card *card = Sci2Card_Singleton_Get();
            if (card->IsIdleOrExhausted() == 1) {
                if (card->IsReplyOk())
                    ++self->step;
                else {
                    if (card->IsRetryExhausted() == 1)
                        self->initError = 1;
                    else if (card->IsWriteError() == 1)
                        self->initError = 2;
                    else if (card->IsCardJam() == 1)
                        self->initError = 3;
                    else if (card->IsPrinterError() == 1)
                        self->initError = 4;
                    else if (card->IsSystemError() == 1)
                        self->initError = 5;
                    else if (card->IsCardEmpty() == 1)
                        self->initError = 6;
                    self->step = 5;
                    self->sub = 1;
                }
            }
        } else if (self->step == 3) {
            if (CardPrintJob_KickFontTransfer() == 1) ++self->step;
        } else if (self->step == 4) {
            if (CardPrintJob_TickFontTransfer() == 1) ++self->step;
        } else {
            if (++self->step >= 63) {
                self->next = TESTPAGE_CARD_TEST;
                CardRW_TestTopMenu_Page(self, 0, 8);
            }
        }
    }
    if (phase == TESTPHASE_DRAW) {
        TestPage_DrawItems(self, g_cardRwInitItems, self->sub + 3);
        ShowCardRwStatus(self);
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

/* Card test: reads a card, ejects it, and writes its data to a newly dispensed card (g_renewSteps). */
extern "C" int CardRW_Renew_Page(TestPage *self, int phase, int startCursor)
{
    if (phase == TESTPHASE_ENTER) {
        ResetCardTest(self);
        self->failed = 0;
    }
    if (phase == TESTPHASE_INPUT) {
        InputPlayer *input = GetInputManager()->GetPlayer(0);
        if (self->step == 0) {
            StepCardTestMenu(self, input);
            if (input->IsPressed(INPUT_TEST)) {
                if (self->sub == 0) {
                    StartCardTest(self, g_renewSteps);
                    self->failed = 0;
                    self->error = CardRW_CheckError();
                    if (self->error != CARDRW_OK) {
                        FailCardTest(self);
                    }
                } else {
                    self->next = TESTPAGE_CARD_TEST;
                    CardRW_TestTopMenu_Page(self, 0, 9);
                }
            }
        } else {
            if (self->tick != 0) {
                if (self->tick() == 1) {
                    if (!self->failed && g_renewSteps[self->step].checkError) {
                        self->error = Sci2Card_GetJobResult();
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
                if (self->failed && self->HasFatalError()) self->blink = 31;
            } else {
                unsigned char leave = 1;
                if (CardRW_ErrorDisplay(self, 0, 1, 0) && !input->IsPressed(INPUT_TEST)) leave = 0;
                if (!self->HasFatalError() || leave) {
                    self->next = TESTPAGE_CARD_TEST;
                    CardRW_TestTopMenu_Page(self, 0, 9);
                }
            }
        }
    }
    if (phase == TESTPHASE_DRAW) {
        TestPage_DrawItems(self, g_renewItems, self->sub + 3);
        ShowCardRwStatus(self);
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
                if (self->error == CARDRW_OK)
                    DrawText(self->text, 84, 264, 7, 1.0f, "CARD RENEW COMPLETED");
                if (self->blink <= 30)
                    DrawText(self->text, 84, 288, 7, 1.0f, "PLEASE TAKE CARD");
                break;
            }
        }
    }
    return 1;
}


/* Card test (debug): makes a card with the chosen character, classes,
 * flags, rank and coins (PlayerData::Construct), then saves and writes it
 * (enum CardCreatePhase). */
extern "C" int CardCreate_Page(TestPage *self, int phase, int startCursor)
{

    CardCreateState *st;
    InputPlayer *pl;
    unsigned char up;
    unsigned char ok;
    DisplayContext *text;
    int coins;
    int y;
    if (phase == TESTPHASE_ENTER) {
        st = new CardCreateState;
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
            st->phase = CARDCREATE_EDIT;
            st->timer = 0;
        }
        self->createState = st;
    }
    if (phase == TESTPHASE_INPUT) {
        up = 0;
        ok = 0;
        pl = GetInputManager()->GetPlayer(0);
        if (pl->IsPressed(INPUT_SERVICE)) {
            up = 1;
        }
        if (pl->IsPressed(INPUT_TEST)) {
            ok = 1;
        }
        st = self->createState;
        if (st->phase == CARDCREATE_EDIT) {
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
                        st->flag[0], st->flag[1], st->flag[2], sDebugCardWins[st->rank],
                        coins, st->extra);
                    card_save_trigger(0);
                    st->phase = CARDCREATE_SAVE;
                    break;
                }
            }
        } else if (st->phase == CARDCREATE_SAVE) {
            if (CardSave_Tick() == 1) {
                st->phase = CARDCREATE_WRITE;
                card_rw_kick_state_machine();
            }
        } else if (st->phase == CARDCREATE_WRITE) {
            if (card_rw_state_machine() == 1) {
                st->phase = CARDCREATE_DONE;
            }
        }
        st->timer++;
        if (st->phase == CARDCREATE_DONE) {
            delete self->createState;
            self->next = TESTPAGE_CARD_TEST;
            CardRW_TestTopMenu_Page(self, 0, 10);
        }
    }
    if (phase == TESTPHASE_DRAW) {
        text = self->text;
        if (text != 0) {
            st = self->createState;
            DrawText(text, 0xE, 0x18, 7, 1.0f, "CARD CREATE");
            DrawText(text, 0x1C, 0x48, 7, 1.0f, "CHR           %s", sDebugCardCharacterNames[st->character]);
            DrawText(text, 0x1C, 0x60, 7, 1.0f, "50CC CLEAR    %s", sDebugCard50ccNames[st->cc[0]]);
            DrawText(text, 0x1C, 0x78, 7, 1.0f, "100CC CLEAR   %s", sDebugCard100ccNames[st->cc[1]]);
            DrawText(text, 0x1C, 0x90, 7, 1.0f, "150CC CLEAR   %s", sDebugCard150ccNames[st->cc[2]]);
            DrawText(text, 0x1C, 0xA8, 7, 1.0f, "USED          %s", sDebugCardUsedNames[st->flag[0] != 0]);
            DrawText(text, 0x1C, 0xC0, 7, 1.0f, "GOLD          %s", sDebugCardGoldNames[st->flag[1] != 0]);
            DrawText(text, 0x1C, 0xD8, 7, 1.0f, "LOCATION TEST %s", sDebugCardLocTestNames[st->flag[2] != 0]);
            DrawText(text, 0x1C, 0xF0, 7, 1.0f, "WINS          %d", sDebugCardWins[st->rank]);
            if (st->coins <= 0) {
                coins = 0;
            } else {
                coins = st->coins * 100 - 1;
            }
            DrawText(text, 0x1C, 0x108, 7, 1.0f, "MILAGE        %d", coins);
            DrawText(text, 0x1C, 0x120, 7, 1.0f, "NORMAL ITEM   %s", sDebugCardItemNames[st->extra != 0]);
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


/* Test mode: whether buying and renewing a card are free (freeCard.buy, freeCard.renew). */
extern "C" int CardCostSetting_Page(TestPage *self, int phase, int startCursor)
{
    InputPlayer *pl;
    BackupData *cs;
    if (phase == TESTPHASE_ENTER) {
        self->cursor = 2;
    }
    if (phase == TESTPHASE_INPUT) {
        pl = GetInputManager()->GetPlayer(0);
        if (pl->IsPressed(INPUT_SERVICE)) {
            self->blink = 0x1F;
            if (++self->cursor > 2) {
                self->cursor = 0;
            }
        }
        if (pl->IsPressed(INPUT_TEST)) {
            if (self->cursor == 0) {
                cs = self->data;
                if (cs->freeCard.buy != 0) {
                    cs->freeCard.buy = 0;
                } else {
                    cs->freeCard.buy = 1;
                }
            }
            if (self->cursor == 1) {
                cs = self->data;
                if (cs->freeCard.renew != 0) {
                    cs->freeCard.renew = 0;
                } else {
                    cs->freeCard.renew = 1;
                }
            }
            if (self->cursor == 2) {
                Backup_PublishShadowCopy_Inline();
                self->next = TESTPAGE_TOP;
            }
        }
    }
    if (phase == TESTPHASE_DRAW) {
        TestPage_DrawItems(self, g_cardCostItems, self->cursor + 2);
        if (self->text != 0) {
            DrawText(self->text, 0x16C, 0x30, 2, 1.0f, "GREEN");
            if (self->data->freeCard.buy != 0) {
                DrawText(self->text, 0x1DC, 0x60, 4, 1.0f, "ON");
            } else {
                DrawText(self->text, 0x1DC, 0x60, 2, 1.0f, "OFF");
            }
            if (self->data->freeCard.renew != 0) {
                DrawText(self->text, 0x1DC, 0x78, 4, 1.0f, "ON");
            } else {
                DrawText(self->text, 0x1DC, 0x78, 2, 1.0f, "OFF");
            }
        }
    }
    return 1;
}


/* Test mode: the closing time of each weekday (schedule.day, hour 0 =
 * OFF, 1..24, minutes in steps of 15), shown with the window of 10 minutes
 * either side and the clock. TEST on a day edits its hour, then its
 * minutes (sub 1, 2; an hour of 0 skips the minutes); SERVICE steps the
 * value. EXIT saves. */
extern "C" int CloseSetting_Page(TestPage *self, int phase, int startCursor)
{
    OSCalendarTime t;
    int y;
    InputPlayer *pl;
    int i;
    if (phase == TESTPHASE_ENTER) {
        self->cursor = 7;
        self->sub = 0;
    }
    if (phase == TESTPHASE_INPUT) {
        pl = GetInputManager()->GetPlayer(0);
        if (self->sub == 0) {
            if (pl->IsPressed(INPUT_SERVICE)) {
                self->blink = 0x1F;
                if (++self->cursor > 7) {
                    self->cursor = 0;
                }
            }
            if (pl->IsPressed(INPUT_TEST)) {
                if (self->cursor != 7) {
                    self->sub = 1;
                } else {
                    Backup_PublishShadowCopy_Inline();
                    self->next = TESTPAGE_TOP;
                }
            }
        } else {
            if (pl->IsPressed(INPUT_SERVICE)) {
                if (self->sub == 1) {
                    if (++self->data->schedule.day[self->cursor].hour > 0x18) {
                        self->data->schedule.day[self->cursor].hour = 0;
                    }
                } else if ((self->data->schedule.day[self->cursor].minute += 15) >= 60) {
                    self->data->schedule.day[self->cursor].minute = 0;
                }
            }
            if (pl->IsPressed(INPUT_TEST)) {
                if (self->sub == 1 && self->data->schedule.day[self->cursor].hour == 0) {
                    self->sub = 0;
                } else {
                    self->sub = (self->sub + 1) % 3;
                }
            }
        }
    }
    if (phase == TESTPHASE_DRAW) {
        const char *days[7] = {"SUN", "MON", "TUE", "WED", "THU", "FRI", "SAT"};
        TestPage_DrawItems(self, g_closeSettingItems, -1);
        if (self->text != 0) {
            for (i = 0; i < 7; i++) {
                if (i != self->cursor || self->sub != 0 || self->blink <= 0x1E) {
                    DrawText(self->text, 0x2A, (i + 5) * 24, 7, 1.0f, "%s", days[i]);
                }
                y = (i + 5) * 24;
                DrawText(self->text, 0x7E, y, 7, 1.0f, ":");
                if (i != self->cursor || self->sub != 1 || self->blink <= 0x1E) {
                    int h = self->data->schedule.day[i].hour;
                    if (self->data->schedule.day[i].hour == 0) {
                        DrawText(self->text, 0xE0, y, 7, 1.0f, "OFF");
                    } else {
                        DrawText(self->text, 0xE0, y, 4, 1.0f, "%2d", h);
                    }
                }
                if (self->data->schedule.day[i].hour != 0) {
                    DrawText(self->text, 0xFC, y, 4, 1.0f, ":");
                }
                if (i != self->cursor || self->sub != 2 || self->blink <= 0x1E) {
                    if (self->data->schedule.day[i].hour != 0) {
                        DrawText(self->text, 0x10A, y, 4, 1.0f, "%02d", self->data->schedule.day[i].minute);
                    }
                }
                if (self->data->schedule.day[i].hour != 0) {
                    int h = self->data->schedule.day[i].hour;
                    int m = self->data->schedule.day[i].minute;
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
                        endH++;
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


/* Bookkeeping, page 1: operating time, plays, coins and service credits. TEST on NEXT goes to the card
 * page, on EXIT to the top menu; the other bookkeeping pages follow in turn
 * (card, Grand Prix, versus, time trial, staff ghost, character, then back
 * here). */
extern "C" int OperationTime_Page(TestPage *self, int phase, int startCursor)
{
    InputPlayer *pl;
    PlayStats *st;
    unsigned int life;
    unsigned int play;
    unsigned int avg;
    float ratio;
    if (phase == TESTPHASE_ENTER) {
        self->cursor = 0;
    }
    if (phase == TESTPHASE_INPUT) {
        pl = GetInputManager()->GetPlayer(0);
        if (pl->IsPressed(INPUT_SERVICE)) {
            self->blink = 0x1F;
            if (++self->cursor > 1) {
                self->cursor = 0;
            }
        }
        if (pl->IsPressed(INPUT_TEST)) {
            OperationClock_Commit();
            if (self->cursor == 0) {
                self->next = TESTPAGE_BOOK_CARD;
                Bookkeeping_CardPage(self, 0, -1);
            } else {
                self->next = TESTPAGE_TOP;
            }
        }
    }
    if (phase == TESTPHASE_DRAW) {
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
            self->DrawHMS(0x30, life);
            self->DrawHMS(0x48, play);
            self->DrawHMS(0x60, avg);
            DrawText(self->text, 0x1A4, 0x78, 7, 1.0f, "%05.1f%%", 100.0f * ratio);
            DrawText(self->text, 0x1A4, 0x90, 7, 1.0f, "%08d", self->data->stats.playCount);
            DrawText(self->text, 0x1A4, 0xA8, 7, 1.0f, "%08d", self->data->stats.coinsInserted);
            DrawText(self->text, 0x1A4, 0xC0, 7, 1.0f, "%08d", self->data->stats.serviceCredits);
        }
    }
    return 1;
}
extern "C" {

/* Bookkeeping: card plays and the share of plays by mode and class (see
 * OperationTime_Page for the page order). */
int Bookkeeping_CardPage(TestPage *self, int phase, int startCursor)
{
    if (phase == TESTPHASE_ENTER) self->cursor = 0;
    if (phase == TESTPHASE_INPUT) {
        InputPlayer *input = GetInputManager()->GetPlayer(0);
        StepCursor(self, input, 1);
        if (input->IsPressed(INPUT_TEST)) {
            if (self->cursor == 0) {
                self->next = TESTPAGE_BOOK_GRANDPRIX;
                Bookkeeping_GrandPrixPage(self, 0, -1);
            } else
                self->next = TESTPAGE_TOP;
        }
    }
    if (phase == TESTPHASE_DRAW) {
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
        if (self->region != 2) {
            TestPage_DrawItems(self, g_bookkeepingCardItems, self->cursor + 15);
            DrawText(self->text, 420, 48, 7, 1.0f, "%08d", self->data->stats.cardPlays);
            DrawText(self->text, 420, 72, 7, 1.0f, "%05.1f%%", 100.0f * cardShare);
            DrawText(self->text, 420, 96, 7, 1.0f, "%08d", self->data->stats.cardOuts);
            DrawText(self->text, 420, 120, 7, 1.0f, "%05.1f%%", 100.0f * outShare);
            DrawText(self->text, 420, 144, 7, 1.0f, "%08d", self->data->stats.cardRewrites);
            row = 8;
        } else {
            TestPage_DrawItems(self, g_bookkeepingCardItemsEng, self->cursor + 10);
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


/* Bookkeeping: Grand Prix plays, the share with a card, and the all-cups
 * results by class (see OperationTime_Page). */
extern "C" int Bookkeeping_GrandPrixPage(TestPage *self, int phase, int startCursor)
{
    InputPlayer *pl;
    PlayStats *st;
    unsigned int total;
    float ratio;
    int row;
    if (phase == TESTPHASE_ENTER) {
        self->cursor = 0;
    }
    if (phase == TESTPHASE_INPUT) {
        pl = GetInputManager()->GetPlayer(0);
        if (pl->IsPressed(INPUT_SERVICE)) {
            self->blink = 0x1F;
            if (++self->cursor > 1) {
                self->cursor = 0;
            }
        }
        if (pl->IsPressed(INPUT_TEST)) {
            if (self->cursor == 0) {
                self->next = TESTPAGE_BOOK_VERSUS;
                Bookkeeping_VersusPage(self, 0, -1);
            } else {
                self->next = TESTPAGE_TOP;
            }
        }
    }
    if (phase == TESTPHASE_DRAW) {
        st = &self->data->stats;
        total = st->gpByCc[0] + st->gpByCc[1] + st->gpByCc[2];
        ratio = (float)st->gpCardPlays / (float)total;
        if (total == 0) {
            ratio = 0.0f;
        }
        if (self->region != 2) {
            TestPage_DrawItems(self, g_bookkeepingGpItems, self->cursor + 10);
            DrawText(self->text, 0x1A4, 0x60, 7, 1.0f, "%05.1f%%", 100.0f * ratio);
            row = 6;
        } else {
            TestPage_DrawItems(self, g_bookkeepingGpItemsEng, self->cursor + 9);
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

/* Bookkeeping: versus plays and their share by course (see OperationTime_Page). */
int Bookkeeping_VersusPage(TestPage *self, int phase, int startCursor)
{
    if (phase == TESTPHASE_ENTER) self->cursor = 0;
    if (phase == TESTPHASE_INPUT) {
        InputPlayer *input = GetInputManager()->GetPlayer(0);
        StepCursor(self, input, 1);
        if (input->IsPressed(INPUT_TEST)) {
            if (self->cursor == 0) {
                self->next = TESTPAGE_BOOK_TIMEATTACK;
                Bookkeeping_TimeAttackPage(self, 0, -1);
            } else
                self->next = TESTPAGE_TOP;
        }
    }
    if (phase == TESTPHASE_DRAW) {
        float total = (float)self->VersusPlayCount();
        PlayStats *stats = &self->data->stats;
        float ratio0 = (float)stats->vsCardPlays / total;
        float ratio1 = (float)stats->vsMr.course[0] / total;
        float ratio2 = (float)stats->vsMr.course[1] / total;
        float ratio3 = (float)stats->vsMr.course[2] / total;
        float ratio4 = (float)stats->vsMr.course[3] / total;
        float ratio5 = (float)stats->vsDk.course[0] / total;
        float ratio6 = (float)stats->vsDk.course[1] / total;
        float ratio7 = (float)stats->vsDk.course[2] / total;
        float ratio8 = (float)stats->vsDk.course[3] / total;
        float ratio9 = (float)stats->vsWc.course[0] / total;
        float ratio10 = (float)stats->vsWc.course[1] / total;
        float ratio11 = (float)stats->vsWc.course[2] / total;
        float ratio12 = (float)stats->vsWc.course[3] / total;
        float ratio13 = (float)stats->vsPc.course[0] / total;
        float ratio14 = (float)stats->vsPc.course[1] / total;
        float ratio15 = (float)stats->vsPc.course[2] / total;
        float ratio16 = (float)stats->vsPc.course[3] / total;
        float ratio17 = (float)stats->vsKp.course[0] / total;
        float ratio18 = (float)stats->vsKp.course[1] / total;
        float ratio19 = (float)stats->vsKp.course[2] / total;
        float ratio20 = (float)stats->vsKp.course[3] / total;
        float ratio21 = (float)stats->vsRb.course[0] / total;
        float ratio22 = (float)stats->vsRb.course[1] / total;
        float ratio23 = (float)stats->vsRb.course[2] / total;
        float ratio24 = (float)stats->vsRb.course[3] / total;
        float ratio25 = (float)stats->vsYi.course[0] / total;
        float ratio26 = (float)stats->vsYi.course[1] / total;
        float ratio27 = (float)stats->vsYi.course[2] / total;
        float ratio28 = (float)stats->vsYi.course[3] / total;
        float ratio29 = (float)stats->vsDn.course[0] / total;
        float ratio30 = (float)stats->vsDn.course[1] / total;
        float ratio31 = (float)stats->vsDn.course[2] / total;
        float ratio32 = (float)stats->vsDn.course[3] / total;
        int row;
        if (0.0f == total) {
            ratio0 = 0.0f;
            ratio1 = ratio2 = ratio3 = ratio4 = ratio5 = ratio6 = ratio7 = ratio8 = 0.0f;
            ratio9 = ratio10 = ratio11 = ratio12 = ratio13 = ratio14 = ratio15 = ratio16 = 0.0f;
            ratio17 = ratio18 = ratio19 = ratio20 = ratio21 = ratio22 = ratio23 = ratio24 = 0.0f;
            ratio25 = ratio26 = ratio27 = ratio28 = ratio29 = ratio30 = ratio31 = ratio32 = 0.0f;
        }
        if (self->region != 2) {
            if (self->region == 0)
                TestPage_DrawItems(self, g_bookkeepingVersusItemsJpn, self->cursor + 13);
            else
                TestPage_DrawItems(self, g_bookkeepingVersusItemsEngA, self->cursor + 13);
            DrawText(self->text, 420, 72, 7, 1.0f, "%08d", (int)total);
            DrawText(self->text, 420, 96, 7, 1.0f, "%05.1f%%", 100.0f * ratio0);
            row = 8;
        } else {
            TestPage_DrawItems(self, g_bookkeepingVersusItemsEng, self->cursor + 12);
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


/* Bookkeeping: time trial plays and their share by course (see OperationTime_Page). */
extern "C" int Bookkeeping_TimeAttackPage(TestPage *self, int phase, int unused)
{
    if (phase == TESTPHASE_ENTER) self->cursor = 0;
    if (phase == TESTPHASE_INPUT) {
        InputPlayer *input = GetInputManager()->GetPlayer(0);
        StepCursor(self, input, 1);
        if (input->IsPressed(INPUT_TEST)) {
            if (self->cursor == 0) {
                self->next = TESTPAGE_BOOK_STAFF_GHOST;
                Bookkeeping_StaffGhostPage(self, 0, -1);
            } else
                self->next = TESTPAGE_TOP;
        }
    }
    if (phase == TESTPHASE_DRAW) {
        PlayStats *stats = &self->data->stats;
        float total = (float)(stats->ta100cc + stats->ta150cc);
        float ratio0 = (float)stats->taCardPlays / total;
        float ratio1 = (float)stats->taMr.course[0].plays / total;
        float ratio2 = (float)stats->taMr.course[1].plays / total;
        float ratio3 = (float)stats->taMr.course[2].plays / total;
        float ratio4 = (float)stats->taMr.course[3].plays / total;
        float ratio5 = (float)stats->taDk.course[0].plays / total;
        float ratio6 = (float)stats->taDk.course[1].plays / total;
        float ratio7 = (float)stats->taDk.course[2].plays / total;
        float ratio8 = (float)stats->taDk.course[3].plays / total;
        float ratio9 = (float)stats->taWc.course[0].plays / total;
        float ratio10 = (float)stats->taWc.course[1].plays / total;
        float ratio11 = (float)stats->taWc.course[2].plays / total;
        float ratio12 = (float)stats->taWc.course[3].plays / total;
        float ratio13 = (float)stats->taPc.course[0].plays / total;
        float ratio14 = (float)stats->taPc.course[1].plays / total;
        float ratio15 = (float)stats->taPc.course[2].plays / total;
        float ratio16 = (float)stats->taPc.course[3].plays / total;
        float ratio17 = (float)stats->taKp.course[0].plays / total;
        float ratio18 = (float)stats->taKp.course[1].plays / total;
        float ratio19 = (float)stats->taKp.course[2].plays / total;
        float ratio20 = (float)stats->taKp.course[3].plays / total;
        float ratio21 = (float)stats->taRb.course[0].plays / total;
        float ratio22 = (float)stats->taRb.course[1].plays / total;
        float ratio23 = (float)stats->taRb.course[2].plays / total;
        float ratio24 = (float)stats->taRb.course[3].plays / total;
        float ratio25 = (float)stats->taYi.course[0].plays / total;
        float ratio26 = (float)stats->taYi.course[1].plays / total;
        float ratio27 = (float)stats->taYi.course[2].plays / total;
        float ratio28 = (float)stats->taYi.course[3].plays / total;
        float ratio29 = (float)stats->taDn.course[0].plays / total;
        float ratio30 = (float)stats->taDn.course[1].plays / total;
        float ratio31 = (float)stats->taDn.course[2].plays / total;
        float ratio32 = (float)stats->taDn.course[3].plays / total;
        if (0.0f == total) {
            ratio0 = 0.0f;
            ratio1 = ratio2 = ratio3 = ratio4 = ratio5 = ratio6 = ratio7 = ratio8 = 0.0f;
            ratio9 = ratio10 = ratio11 = ratio12 = ratio13 = ratio14 = ratio15 = ratio16 = 0.0f;
            ratio17 = ratio18 = ratio19 = ratio20 = ratio21 = ratio22 = ratio23 = ratio24 = 0.0f;
            ratio25 = ratio26 = ratio27 = ratio28 = ratio29 = ratio30 = ratio31 = ratio32 = 0.0f;
        }
        int row;
        if (self->region != 2) {
            if (self->region == 0)
                TestPage_DrawItems(self, g_bookkeepingTaItemsJpn, self->cursor + 13);
            else
                TestPage_DrawItems(self, g_bookkeepingTaItemsEngA, self->cursor + 13);
            DrawText(self->text, 420, 96, 7, 1.0f, "%05.1f%%", 100.0f * ratio0);
            row = 7;
        } else {
            TestPage_DrawItems(self, g_bookkeepingTaItemsEng, self->cursor + 12);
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

/* Bookkeeping: "STAFF GHOST PLAY NUMBER" for each course (short, long and
 * their reverses), the counts of PlayStats_IncTaBestRecord (see
 * OperationTime_Page). */
int Bookkeeping_StaffGhostPage(TestPage *self, int phase, int startCursor)
{
    PlayStats *s;
    if (phase == TESTPHASE_ENTER) {
        self->cursor = 0;
    }
    if (phase == TESTPHASE_INPUT) {
        InputPlayer *player = GetInputManager()->GetPlayer(0);
        if (player->IsPressed(INPUT_SERVICE)) {
            self->blink = 0x1F;
            if (++self->cursor > 1) {
                self->cursor = 0;
            }
        }
        if (player->IsPressed(INPUT_TEST)) {
            if (self->cursor == 0) {
                self->next = TESTPAGE_BOOK_CHARACTER;
                Bookkeeping_CharacterPage(self, 0, -1);
            } else {
                self->next = TESTPAGE_TOP;
            }
        }
    }
    if (phase == TESTPHASE_DRAW) {
        s = &self->data->stats;
        if (self->region == 0) {
            self->DrawMenu(g_bookkeepingStaffGhostItems);
        } else {
            self->DrawMenu(g_bookkeepingStaffGhostItemsEng);
        }
        DrawText(self->text, 126, 96, 7, 1.0f, "%06d, %06d, %06d, %06d",
            s->taYi.course[0].best, s->taYi.course[1].best, s->taYi.course[2].best, s->taYi.course[3].best);
        DrawText(self->text, 126, 120, 7, 1.0f, "%06d, %06d, %06d, %06d",
            s->taMr.course[0].best, s->taMr.course[1].best, s->taMr.course[2].best, s->taMr.course[3].best);
        DrawText(self->text, 126, 144, 7, 1.0f, "%06d, %06d, %06d, %06d",
            s->taDn.course[0].best, s->taDn.course[1].best, s->taDn.course[2].best, s->taDn.course[3].best);
        DrawText(self->text, 126, 168, 7, 1.0f, "%06d, %06d, %06d, %06d",
            s->taDk.course[0].best, s->taDk.course[1].best, s->taDk.course[2].best, s->taDk.course[3].best);
        DrawText(self->text, 126, 192, 7, 1.0f, "%06d, %06d, %06d, %06d",
            s->taWc.course[0].best, s->taWc.course[1].best, s->taWc.course[2].best, s->taWc.course[3].best);
        DrawText(self->text, 126, 216, 7, 1.0f, "%06d, %06d, %06d, %06d",
            s->taPc.course[0].best, s->taPc.course[1].best, s->taPc.course[2].best, s->taPc.course[3].best);
        DrawText(self->text, 126, 240, 7, 1.0f, "%06d, %06d, %06d, %06d",
            s->taKp.course[0].best, s->taKp.course[1].best, s->taKp.course[2].best, s->taKp.course[3].best);
        DrawText(self->text, 126, 264, 7, 1.0f, "%06d, %06d, %06d, %06d",
            s->taRb.course[0].best, s->taRb.course[1].best, s->taRb.course[2].best, s->taRb.course[3].best);
    }
    return 1;
}
}
extern "C" {

/* Bookkeeping: each character's share of plays without a card and of new
 * cards (see OperationTime_Page). */
int Bookkeeping_CharacterPage(TestPage *self, int phase, int startCursor)
{
    if (phase == TESTPHASE_ENTER) self->cursor = 0;
    if (phase == TESTPHASE_INPUT) {
        InputPlayer *input = GetInputManager()->GetPlayer(0);
        StepCursor(self, input, 1);
        if (input->IsPressed(INPUT_TEST)) {
            if (self->cursor == 0) {
                self->next = TESTPAGE_BOOKKEEPING;
                OperationTime_Page(self, 0, -1);
            } else
                self->next = TESTPAGE_TOP;
        }
    }
    if (phase == TESTPHASE_DRAW) {
        PlayStats *stats = &self->data->stats;
        float noCardChar0 = (float)stats->charMario.plays[1] / (float)stats->nonCardPlays;
        float noCardChar1 = (float)stats->charLuigi.plays[1] / (float)stats->nonCardPlays;
        float noCardChar2 = (float)stats->charPeach.plays[1] / (float)stats->nonCardPlays;
        float noCardChar3 = (float)stats->charBowser.plays[1] / (float)stats->nonCardPlays;
        float noCardChar4 = (float)stats->charToad.plays[1] / (float)stats->nonCardPlays;
        float noCardChar5 = (float)stats->charWario.plays[1] / (float)stats->nonCardPlays;
        float noCardChar6 = (float)stats->charDk.plays[1] / (float)stats->nonCardPlays;
        float noCardChar7 = (float)stats->charYoshi.plays[1] / (float)stats->nonCardPlays;
        float noCardChar8 = (float)stats->charPacman.plays[1] / (float)stats->nonCardPlays;
        float noCardChar9 = (float)stats->charMsPacman.plays[1] / (float)stats->nonCardPlays;
        float noCardChar10 = (float)stats->charBlinky.plays[1] / (float)stats->nonCardPlays;
        float noCardChar11 = (float)stats->charMametch.plays[1] / (float)stats->nonCardPlays;
        float noCardChar12 = (float)stats->charWaluigi.plays[1] / (float)stats->nonCardPlays;
        if (stats->nonCardPlays == 0) {
            noCardChar0 = noCardChar1 = noCardChar2 = noCardChar3 = noCardChar4 = noCardChar5 = noCardChar6 = noCardChar7 = noCardChar8 = noCardChar9 = noCardChar10 = noCardChar11 = noCardChar12 = 0.0f;
        }
        if (self->region != 2) {
            PlayStats *s = &self->data->stats;
            float cardChar0 = (float)s->charMario.plays[0] / (float)s->cardBuys;
            float cardChar1 = (float)s->charLuigi.plays[0] / (float)s->cardBuys;
            float cardChar2 = (float)s->charPeach.plays[0] / (float)s->cardBuys;
            float cardChar3 = (float)s->charBowser.plays[0] / (float)s->cardBuys;
            float cardChar4 = (float)s->charToad.plays[0] / (float)s->cardBuys;
            float cardChar5 = (float)s->charWario.plays[0] / (float)s->cardBuys;
            float cardChar6 = (float)s->charDk.plays[0] / (float)s->cardBuys;
            float cardChar7 = (float)s->charYoshi.plays[0] / (float)s->cardBuys;
            float cardChar8 = (float)s->charPacman.plays[0] / (float)s->cardBuys;
            float cardChar9 = (float)s->charMsPacman.plays[0] / (float)s->cardBuys;
            float cardChar10 = (float)s->charBlinky.plays[0] / (float)s->cardBuys;
            float cardChar11 = (float)s->charMametch.plays[0] / (float)s->cardBuys;
            float cardChar12 = (float)s->charWaluigi.plays[0] / (float)s->cardBuys;
            if (s->cardBuys == 0) {
                cardChar0 = cardChar1 = cardChar2 = cardChar3 = cardChar4 = cardChar5 = cardChar6 = cardChar7 = cardChar8 = cardChar9 = cardChar10 = cardChar11 = cardChar12 = 0.0f;
            }
            if (self->region == 0)
                TestPage_DrawItems(self, g_bookkeepingCharaItemsJpn, self->cursor + 12);
            else
                TestPage_DrawItems(self, g_bookkeepingCharaItemsEngA, self->cursor + 12);
            DrawText(self->text, 98, 120, 7, 1.0f, "%05.1f%%,   %05.1f%%,   %05.1f%%,   %05.1f%%", 100.0f * cardChar0, 100.0f * cardChar1, 100.0f * cardChar2, 100.0f * cardChar3);
            DrawText(self->text, 98, 144, 7, 1.0f, "%05.1f%%,   %05.1f%%,   %05.1f%%,   %05.1f%%", 100.0f * cardChar4, 100.0f * cardChar5, 100.0f * cardChar6, 100.0f * cardChar7);
            DrawText(self->text, 98, 168, 7, 1.0f, "%05.1f%%,   %05.1f%%,   %05.1f%%,   %05.1f%%", 100.0f * cardChar8, 100.0f * cardChar9, 100.0f * cardChar10, 100.0f * cardChar11);
            DrawText(self->text, 98, 192, 7, 1.0f, "%05.1f%%", 100.0f * cardChar12);
            DrawText(self->text, 98, 240, 7, 1.0f, "%05.1f%%,   %05.1f%%,   %05.1f%%,   %05.1f%%", 100.0f * noCardChar0, 100.0f * noCardChar1, 100.0f * noCardChar2, 100.0f * noCardChar3);
            DrawText(self->text, 98, 264, 7, 1.0f, "%05.1f%%,   %05.1f%%,   %05.1f%%,   %05.1f%%", 100.0f * noCardChar4, 100.0f * noCardChar5, 100.0f * noCardChar6, 100.0f * noCardChar7);
            DrawText(self->text, 98, 288, 7, 1.0f, "%05.1f%%,   %05.1f%%,   %05.1f%%,   %05.1f%%", 100.0f * noCardChar8, 100.0f * noCardChar9, 100.0f * noCardChar10, 100.0f * noCardChar11);
            DrawText(self->text, 98, 312, 7, 1.0f, "%05.1f%%", 100.0f * noCardChar12);
        } else {
            TestPage_DrawItems(self, g_bookkeepingCharaItemsEng, self->cursor + 6);
            DrawText(self->text, 98, 96, 7, 1.0f, "%05.1f%%,   %05.1f%%,   %05.1f%%,   %05.1f%%", 100.0f * noCardChar0, 100.0f * noCardChar1, 100.0f * noCardChar2, 100.0f * noCardChar3);
            DrawText(self->text, 98, 120, 7, 1.0f, "%05.1f%%,   %05.1f%%,   %05.1f%%,   %05.1f%%", 100.0f * noCardChar4, 100.0f * noCardChar5, 100.0f * noCardChar6, 100.0f * noCardChar7);
            DrawText(self->text, 98, 144, 7, 1.0f, "%05.1f%%,   %05.1f%%,   %05.1f%%,   %05.1f%%", 100.0f * noCardChar8, 100.0f * noCardChar9, 100.0f * noCardChar10, 100.0f * noCardChar11);
            DrawText(self->text, 98, 168, 7, 1.0f, "%05.1f%%", 100.0f * noCardChar12);
        }
    }
    return 1;
}
}


/* Test mode: clears the high scores, the bookkeeping or the whole backup
 * after a NO / YES question (sub 1 NO, 2 YES, then COMPLETE! shown for
 * 1.5 seconds), and saves. */
extern "C" int BackupMemoryInitialize_Page(TestPage *self, int phase, int startCursor)
{
    InputPlayer *pl;
    if (phase == TESTPHASE_ENTER) {
        self->cursor = 3;
        self->sub = 0;
    }
    if (phase == TESTPHASE_INPUT) {
        pl = GetInputManager()->GetPlayer(0);
        if (self->sub == 0) {
            if (pl->IsPressed(INPUT_SERVICE)) {
                self->blink = 0x1F;
                if (++self->cursor > 3) {
                    self->cursor = 0;
                }
            }
            if (pl->IsPressed(INPUT_TEST)) {
                self->blink = 0x1F;
                if (self->cursor == 3) {
                    self->next = TESTPAGE_TOP;
                } else {
                    self->sub = 1;
                }
            }
        } else if (self->sub == 1 || self->sub == 2) {
            if (pl->IsPressed(INPUT_SERVICE)) {
                self->blink = 0x1F;
                if (++self->sub > 2) {
                    self->sub = 1;
                }
            }
            if (pl->IsPressed(INPUT_TEST)) {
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
    if (phase == TESTPHASE_DRAW) {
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


/* The dispatcher calls this page like the others, so it has more than the 30
 * statements up to which the unit's automatic inlining expands a function;
 * with the date's fields read in the DrawText call it has 22. */
extern "C" int SystemInfo_UI(TestPage *self, int phase, int startCursor)
{
    OSTime now;
    OSCalendarTime t;
    int year, month, day, hour, minute, second;
    const char *weekday;
    InputPlayer *pl;
    void *boot;
    if (phase == TESTPHASE_INPUT) {
        pl = GetInputManager()->GetPlayer(0);
        if (pl->IsPressed(INPUT_TEST)) {
            self->next = TESTPAGE_TOP;
        }
    }
    if (phase == TESTPHASE_DRAW) {
        TestPage_DrawItems(self, g_systemInfoItems, 4);
        if (self->text != 0) {
            const char *days[7] = {"SUN", "MON", "TUE", "WED", "THU", "FRI", "SAT"};
            const char *regions[3] = {"JPN", "ENG(A)", "ENG"};
            boot = BootStateStruct_Get();
            now = OSGetTime();
            OSTicksToCalendarTime(now, &t);
            year = t.year;
            month = t.mon + 1;
            day = t.mday;
            weekday = days[t.wday];
            hour = t.hour;
            minute = t.min;
            second = t.sec;
            DrawText(self->text, 0xB6, 0x48, 7, 1.0f, "%04d/%02d/%02d  %s  %02d:%02d:%02d", year, month, day,
                weekday, hour, minute, second);
            if (boot != 0) {
                if (self->region == 0) {
                    DrawText(self->text, 0xB6, 0x60, 7, 1.0f, "MK2100-1-NA-MPR0-A36");
                } else if (self->region == 1) {
                    DrawText(self->text, 0xB6, 0x60, 7, 1.0f, "MK2100-4-NA-MPR0-A36");
                } else {
                    DrawText(self->text, 0xB6, 0x60, 7, 1.0f, "MK2100-3-NA-MPR0-A36");
                }
                DrawText(self->text, 0xB6, 0x78, 7, 1.0f, "%s %s", g_buildDate, g_buildTime);
            }
            DrawText(self->text, 0xB6, 0x90, 7, 1.0f, "%s", regions[self->region]);
        }
    }
    return 1;
}


/* Runs the test mode page self->next (enum TestPage) for this phase; the
 * game options page has a version for each region. 0 for an unknown page. */
int UI_PageDispatcher(TestPage *self, int phase)
{
    switch (((unsigned int)self->next)) {
    case TESTPAGE_TOP:
        GameTestTopMenu_Page(self, phase, -1);
        return 1;
    case TESTPAGE_GAME_OPTIONS:
        if (self->region == 0) {
            GameSetting_Page(self, phase, -1);
        } else if (self->region == 1) {
            GameSetting_Page_EngA(self, phase, -1);
        } else {
            GameSetting_Page_Eng(self, phase, -1);
        }
        return 1;
    case TESTPAGE_IO_TEST:
        IoTest_Page(self, phase, -1);
        return 1;
    case TESTPAGE_IF_INIT:
        HandleInitialize_Page(self, phase, -1);
        return 1;
    case TESTPAGE_SWITCH_TEST:
        SwitchTest_Page(self, phase, -1);
        return 1;
    case TESTPAGE_LAMP_TEST:
        LampTestIndiv_Page(self, phase, -1);
        return 1;
    case TESTPAGE_CAMERA_TEST:
        CameraTest_Page(self, phase, -1);
        return 1;
    case TESTPAGE_MONITOR_TEST:
        MonitorTest_Page(self, phase, -1);
        return 1;
    case TESTPAGE_SOUND_SETTING:
        SpeakerTest_Page(self, phase, -1);
        return 1;
    case TESTPAGE_CARD_TEST:
        CardRW_TestTopMenu_Page(self, phase, -1);
        return 1;
    case TESTPAGE_CARDRW_CLEANING:
        CardRW_CleaningTest_Page(self, phase, -1);
        return 1;
    case TESTPAGE_CARDRW_READ_WRITE:
        CardRW_ReadWriteTest_Page(self, phase, -1);
        return 1;
    case TESTPAGE_CARDRW_DISPENSE:
        CardRW_DispenseTest_Page(self, phase, -1);
        return 1;
    case TESTPAGE_CARDRW_PRINT:
        CardRW_PrintTest_Page(self, phase, -1);
        return 1;
    case TESTPAGE_CARD_DATA_CHECK:
        CardDataCheck_UI(self, phase, -1);
        return 1;
    case TESTPAGE_CARD_DATA_TRANSFER:
        CardDataTransfer_UI(self, phase, -1);
        return 1;
    case TESTPAGE_CARDRW_DATA_REPAIR:
        CardRW_DataRepair_Page(self, phase, -1);
        return 1;
    case TESTPAGE_CARDRW_REPRINT:
        CardRW_Reprint_Page(self, phase, -1);
        return 1;
    case TESTPAGE_CARDRW_HARDWARE_INIT:
        CardRW_HardwareInit_Page(self, phase, -1);
        return 1;
    case TESTPAGE_CARDRW_RENEW:
        CardRW_Renew_Page(self, phase, -1);
        return 1;
    case TESTPAGE_CARD_CREATE:
        CardCreate_Page(self, phase, -1);
        return 1;
    case TESTPAGE_CARD_COST:
        CardCostSetting_Page(self, phase, -1);
        return 1;
    case TESTPAGE_CLOSE_SETTING:
        CloseSetting_Page(self, phase, -1);
        return 1;
    case TESTPAGE_BOOKKEEPING:
        OperationTime_Page(self, phase, -1);
        return 1;
    case TESTPAGE_BOOK_CARD:
        Bookkeeping_CardPage(self, phase, -1);
        return 1;
    case TESTPAGE_BOOK_GRANDPRIX:
        Bookkeeping_GrandPrixPage(self, phase, -1);
        return 1;
    case TESTPAGE_BOOK_VERSUS:
        Bookkeeping_VersusPage(self, phase, -1);
        return 1;
    case TESTPAGE_BOOK_TIMEATTACK:
        Bookkeeping_TimeAttackPage(self, phase, -1);
        return 1;
    case TESTPAGE_BOOK_STAFF_GHOST:
        Bookkeeping_StaffGhostPage(self, phase, -1);
        return 1;
    case TESTPAGE_BOOK_CHARACTER:
        Bookkeeping_CharacterPage(self, phase, -1);
        return 1;
    case TESTPAGE_DATA_CLEAR:
        BackupMemoryInitialize_Page(self, phase, -1);
        return 1;
    case TESTPAGE_OTHERS:
        SystemInfo_UI(self, phase, -1);
        return 1;
    case TESTPAGE_NONE:
        return 1;
    }
    return 0;
}

/* Its format string has its pool slot right after CardRW_ErrorDisplay's
 * messages, ahead of every page that prints it: an ordinary function defined
 * here has its own turn there under -inline deferred, and the ten pages
 * expand it. */
void CardRwStatus_Draw(TestPage *self, int status1, int status2, int status3)
{
    DrawText(self->text, 168, 72, 7, 1.0f, "   %02d   %02d   %02d", status1, status2, status3);
}
extern "C" {


unsigned char CardRW_ErrorDisplay(TestPage *self, unsigned char draw,
                                  unsigned char retry, unsigned char recover)
{
    int error = self->error;
    if (error == CARDRW_OK) return 0;
    if (self->text == 0) return 1;
    if (error == CARDRW_ERR_LINK) {
        if (draw) {
            DrawText(self->text, 84, 192, 7, 1.0f, "E51");
            DrawText(self->text, 84, 216, 7, 1.0f, "CARD R/W LINK ERROR");
            if (self->blink <= 30) {
                DrawText(self->text, 84, 264, 7, 1.0f, "PLEASE PRESS TEST BUTTON");
            }
        }
        return 1;
    }
    if (error == CARDRW_ERR_WRITE) {
        if (draw) {
            DrawText(self->text, 84, 192, 7, 1.0f, "E52");
            DrawText(self->text, 84, 216, 7, 1.0f, "CARD R/W DATA WRITE ERROR");
            if (self->blink <= 30) {
                DrawText(self->text, 84, 264, 7, 1.0f, "PLEASE PRESS TEST BUTTON");
            }
        }
        return 1;
    }
    if (error == CARDRW_ERR_JAM || error == CARDRW_ERR_EJECT_JAM) {
        if (draw) {
            DrawText(self->text, 84, 192, 7, 1.0f, "E53");
            DrawText(self->text, 84, 216, 7, 1.0f, "CARD R/W CARD JAM ERROR");
            if (self->blink <= 30) {
                DrawText(self->text, 84, 264, 7, 1.0f, "PLEASE PRESS TEST BUTTON");
            }
        }
        return 1;
    }
    if (error == CARDRW_ERR_PRINTER) {
        if (draw) {
            DrawText(self->text, 84, 192, 7, 1.0f, "E54");
            DrawText(self->text, 84, 216, 7, 1.0f, "CARD R/W PRINTER ERROR");
            if (self->blink <= 30) {
                DrawText(self->text, 84, 264, 7, 1.0f, "PLEASE PRESS TEST BUTTON");
            }
        }
        return 1;
    }
    if (error == CARDRW_ERR_SYSTEM) {
        if (draw) {
            DrawText(self->text, 84, 192, 7, 1.0f, "E55");
            DrawText(self->text, 84, 216, 7, 1.0f, "CARD R/W SYSTEM ERROR");
            if (self->blink <= 30) {
                DrawText(self->text, 84, 264, 7, 1.0f, "PLEASE PRESS TEST BUTTON");
            }
        }
        return 1;
    }
    if (error == CARDRW_CARD_EMPTY) {
        if (draw) {
            DrawText(self->text, 84, 216, 7, 1.0f, "CARD R/W CARD EMPTY");
            if (self->blink <= 30) {
                DrawText(self->text, 84, 264, 7, 1.0f, "PLEASE PRESS TEST BUTTON");
            }
        }
        return 1;
    }
    if (error == CARDRW_NO_CARD) {
        if (draw) {
            DrawText(self->text, 84, 216, 7, 1.0f, "ERROR : NO CARD");
            if (self->blink <= 30) {
                DrawText(self->text, 84, 264, 7, 1.0f, "PLEASE PRESS TEST BUTTON");
            }
        }
        return 1;
    }
    if (error == CARDRW_CARD_INSIDE) {
        if (draw) {
            DrawText(self->text, 84, 216, 7, 1.0f, "ERROR : IN CARD");
            if (self->blink <= 30) {
                DrawText(self->text, 84, 264, 7, 1.0f, "PLEASE PRESS TEST BUTTON");
            }
        }
        return 1;
    }
    if (retry && error == CARDRW_ERR_UNUSABLE_CARD) {
        if (draw) {
            DrawText(self->text, 84, 216, 7, 1.0f, "ERROR : THIS CARD CAN NOT BE USED");
            if (self->blink <= 30) {
                DrawText(self->text, 84, 264, 7, 1.0f, "PLEASE TAKE CARD");
            }
        }
        return 1;
    }
    if (retry && error == CARDRW_CARD_UNUSABLE) {
        if (draw) {
            DrawText(self->text, 84, 216, 7, 1.0f, "ERROR : THIS CARD CAN NOT BE USED");
            if (self->blink <= 30) {
                DrawText(self->text, 84, 264, 7, 1.0f, "PLEASE TAKE CARD");
            }
        }
        return 1;
    }
    if (retry && recover && error == CARDRW_CARD_UNREADABLE) {
        if (draw) {
            DrawText(self->text, 84, 216, 7, 1.0f, "ERROR : THIS CARD CAN NOT BE USED");
            if (self->blink <= 30) {
                DrawText(self->text, 84, 264, 7, 1.0f, "PLEASE TAKE CARD");
            }
        }
        return 1;
    }
    if (error == CARDRW_ERR_UNKNOWN) {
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
