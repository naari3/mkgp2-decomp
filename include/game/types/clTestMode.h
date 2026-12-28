#ifndef GAME_TYPES_CLTESTMODE_H
#define GAME_TYPES_CLTESTMODE_H

#include "game/types/clJobRunner.h"

struct BackupData;
struct DisplayContext;

/* clTestMode: the service menu (TEST button). The page handlers of
 * CardCreate_Page.cpp see this object as TestPage (types/TestPage.h); the
 * fields from 0x1C on take the names they have there. Page -1 opens the
 * full menu (OpenFullServiceMenu). C++ only. */
class clTestMode : public clJobRunner {
public:
    int isEnglishFlag;
    int blinkTimer;
    int clockTimer;
    int pageId;
    int pageState;
    int subCursor;
    int sub;
    char pad_0x20[0x34 - 0x20];
    int region; /* BackupData::options.region (0 JPN, 1 ENG(A), 2 ENG) */
    int state;
    char pad_0x3C[0x50 - 0x3C];
    unsigned char openedByExtra;
    char pad_0x51[0x5C - 0x51];
    unsigned char ready;
    char pad_0x5D[0x270 - 0x5D];
    DisplayContext *displayCtx;
    BackupData *data;
    char pad_0x278[0x288 - 0x278];
    int status;
    clTestMode(int pageId);
    virtual int Update();
    virtual void Draw();
    virtual ~clTestMode();
};

#endif /* GAME_TYPES_CLTESTMODE_H */
