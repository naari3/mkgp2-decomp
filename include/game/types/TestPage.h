#ifndef GAME_TYPES_TESTPAGE_H
#define GAME_TYPES_TESTPAGE_H

/* The operator test menu (clTestMode, 0x28C bytes) as its page handlers see
 * it: UI_PageDispatcher calls Page(self, phase, -1) with the same object for
 * every page (phase 0 enters, 1 handles input, 2 draws), and each page keeps
 * its own state in the fields after 0x20. */

#include "game/types/BackupData.h"
#include "game/types/OSCalendarTime.h"
#include "game/types/PlayerData.h"

struct CardCreateState;

/* One step of a card reader/writer sequence; returns 1 when done. */
typedef unsigned char (*CardRWStepFn)(void);

/* A named step of a card reader/writer test sequence. */
struct CardRWStep {
    CardRWStepFn run;
    const char *name;
};

/* Menu text table entry, in 14x24 character cells; ends at text == 0. */
typedef struct TestMenuLine {
    int x;
    int y;
    const char *text;
} TestMenuLine;

/* The phase UI_PageDispatcher passes to a page. */
enum TestPhase {
    TESTPHASE_ENTER = 0,
    TESTPHASE_INPUT = 1,
    TESTPHASE_DRAW = 2
};

/* TestPage::next: the pages, named after their titles (GAME TEST MENU
 * lists 1-10, I/O TEST 11-14, CARD TEST 15-25, BOOKKEEPING 2/7-7/7 26-31). */
enum TestPageId {
    TESTPAGE_TOP = 0,
    TESTPAGE_GAME_OPTIONS = 1,
    TESTPAGE_IO_TEST = 2,
    TESTPAGE_MONITOR_TEST = 3,
    TESTPAGE_SOUND_SETTING = 4,
    TESTPAGE_CARD_TEST = 5,
    TESTPAGE_CARD_COST = 6,
    TESTPAGE_CLOSE_SETTING = 7,
    TESTPAGE_BOOKKEEPING = 8,
    TESTPAGE_DATA_CLEAR = 9,
    TESTPAGE_OTHERS = 10,
    TESTPAGE_IF_INIT = 11,
    TESTPAGE_SWITCH_TEST = 12,
    TESTPAGE_LAMP_TEST = 13,
    TESTPAGE_CAMERA_TEST = 14,
    TESTPAGE_CARDRW_CLEANING = 15,
    TESTPAGE_CARDRW_READ_WRITE = 16,
    TESTPAGE_CARDRW_DISPENSE = 17,
    TESTPAGE_CARDRW_PRINT = 18,
    TESTPAGE_CARD_DATA_CHECK = 19,
    TESTPAGE_CARD_DATA_TRANSFER = 20,
    TESTPAGE_CARDRW_DATA_REPAIR = 21,
    TESTPAGE_CARDRW_REPRINT = 22,
    TESTPAGE_CARDRW_HARDWARE_INIT = 23,
    TESTPAGE_CARDRW_RENEW = 24,
    TESTPAGE_CARD_CREATE = 25,
    TESTPAGE_BOOK_CARD = 26,
    TESTPAGE_BOOK_GRANDPRIX = 27,
    TESTPAGE_BOOK_VERSUS = 28,
    TESTPAGE_BOOK_TIMEATTACK = 29,
    TESTPAGE_BOOK_STAFF_GHOST = 30,
    TESTPAGE_BOOK_CHARACTER = 31,
    TESTPAGE_NONE = 32             /* handled, draws nothing */
};

typedef struct TestPage {
    void *vtbl; /* 0x00 */
    int isEnglishVersion; /* 0x04 */
    int blink; /* 0x08 frames left of the selection blink */
    int ticks; /* 0x0C */
    int next; /* 0x10 page to switch to */
    int pageCursor; /* 0x14 */
    int cursor; /* 0x18 */
    int sub; /* 0x1C */
    int timer; /* 0x20 */
    unsigned char pad24[0x4];
    int coins; /* 0x28 */
    int step; /* 0x2C */
    int initError; /* 0x30 */
    int region; /* 0x34: BackupData::options.region (0 JPN, 1 ENG(A), 2 ENG) */
    int state; /* 0x38 */
    int flash; /* 0x3C */
    unsigned int lastCoin; /* 0x40 */
    int steer; /* 0x44 */
    int brake; /* 0x48 */
    int accel; /* 0x4C */
    unsigned char openedByExtra; /* 0x50 (clTestMode's constructor) */
    unsigned char itemLamp; /* 0x51 LAMP TEST: ITEM BUTTON lamp on (STRPCB_LAMP_BLUE) */
    unsigned char cancelLamp; /* 0x52 LAMP TEST: CANCEL BUTTON lamp on (STRPCB_LAMP_RED) */
    unsigned char pad53[0x8];
    unsigned char failed; /* 0x5B */
    unsigned char ready; /* 0x5C */
    unsigned char pad5D[0x3];
    /* The card part of the backup record as CardDataCheck_UI and
     * CardRW_ReadWriteTest_Page keep it while their card sequence runs;
     * written back when it ends. */
    CardBackup keptCard; /* 0x60 */
    struct DisplayContext *text; /* 0x270 */
    struct BackupData *data; /* 0x274: &g_backupData (clTestMode's constructor) */
    class clAdjustment *monitorTest; /* 0x278 */
    CardRWStepFn tick; /* 0x27C */
    struct CardCreateState *createState; /* 0x280 */
    int error; /* 0x284 */
    int status; /* 0x288 */
    void DrawMenu(TestMenuLine *items);
    unsigned int VersusPlayCount();
    void DrawHMS(int y, unsigned int secs);
    unsigned char HasFatalError();
    BackupData *GetBackup();
    int BeginCardDataTransfer(int st);
    void DrawItems(int sel);
    void DrawCardDataCheckItems();
    void DrawStandardItems(TestMenuLine *items);
} TestPage;

typedef char TestPage_size_check[sizeof(TestPage) == 0x28C ? 1 : -1];

#endif /* GAME_TYPES_TESTPAGE_H */
