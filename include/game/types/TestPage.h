#ifndef GAME_TYPES_TESTPAGE_H
#define GAME_TYPES_TESTPAGE_H

/* The types of the operator test menu's pages (clTestMode,
 * game/types/clTestMode.h): the page ids, the phases and the menu tables. */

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

/* clTestMode::next: the pages, named after their titles (GAME TEST MENU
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



#endif /* GAME_TYPES_TESTPAGE_H */
