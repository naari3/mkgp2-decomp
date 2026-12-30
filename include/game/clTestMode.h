#ifndef GAME_CLTESTMODE_H
#define GAME_CLTESTMODE_H
#include "game/clJobRunner.h"
#include "game/types/TestPage.h"

/* Functions of clTestMode.cpp that other units call: the service menu's
 * card-face prints, with the full flow and as a test. */
void Sci2Card_StartFullCardFace(void);
void Sci2Card_StartTestCardFace(void);

struct BackupData;
struct DisplayContext;
struct CardFlowStep;
class clInputInterface;

/* clTestMode: the service menu (TEST button), 0x28C bytes. Page -1 opens
 * the full menu (OpenFullServiceMenu). UI_PageDispatcher runs page `next`
 * for a phase (TestPhase: 0 enters, 1 handles input, 2 draws); each page
 * keeps its own state in the fields after 0x20. C++ only. */
class clTestMode : public clJobRunner {
public:

    int english; /* 0x04 isEnglishVersion() */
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
    void DrawLines(TestMenuLine *lines, int sel); /* TestMenuPage.h */

    /* The pages (enum TestPageId), in the file's order; startCursor is
     * always -1. */
    int GameTestTopMenu_Page(int phase, int startCursor);
    int GameSetting_Page(int phase, int startCursor);
    void ChangeSetting();
    int GameSetting_Page_EngA(int phase, int startCursor);
    void ChangeSettingEngA();
    int GameSetting_Page_Eng(int phase, int startCursor);
    void ChangeSettingEng();
    int IoTest_Page(int phase, int startCursor);
    int HandleInitialize_Page(int phase, int startCursor);
    int SwitchTest_Page(int phase, int startCursor);
    int LampTestIndiv_Page(int phase, int startCursor);
    int CameraTest_Page(int phase, int startCursor);
    void StepCameraOffset();
    int MonitorTest_Page(int phase, int startCursor);
    int SpeakerTest_Page(int phase, int startCursor);
    void ApplySoundSettings();
    int CardRW_TestTopMenu_Page(int phase, int startCursor);
    int CardRW_CleaningTest_Page(int phase, int startCursor);
    void NextCleaningStep();
    void DrawCleaningTest();
    int CardRW_ReadWriteTest_Page(int phase, int startCursor);
    void NextReadWriteStep();
    void DrawReadWriteTest();
    int CardRW_DispenseTest_Page(int phase, int startCursor);
    void NextDispenseStep();
    void DrawDispenseTest();
    int CardRW_PrintTest_Page(int phase, int startCursor);
    void NextPrintStep();
    void DrawPrintTest();
    int CardDataCheck_UI(int phase, int startCursor);
    void StepCheckJob();
    void DrawCheckStep();
    int CardDataTransfer_UI(int phase, int startCursor);
    void StepTransferJob();
    void DrawTransferStep();
    int CardRW_DataRepair_Page(int phase, int startCursor);
    void StepRepairJob();
    void DrawDataRepair();
    int CardRW_Reprint_Page(int phase, int startCursor);
    void StepReprintJob();
    void DrawReprint();
    int CardRW_HardwareInit_Page(int phase, int startCursor);
    void DrawHardwareInit();
    int CardRW_Renew_Page(int phase, int startCursor);
    void StepRenewJob();
    void DrawRenew();
    int CardCreate_Page(int phase, int startCursor);
    int CardCostSetting_Page(int phase, int startCursor);
    int CloseSetting_Page(int phase, int startCursor);
    int OperationTime_Page(int phase, int startCursor);
    int Bookkeeping_CardPage(int phase, int startCursor);
    int Bookkeeping_GrandPrixPage(int phase, int startCursor);
    int Bookkeeping_VersusPage(int phase, int startCursor);
    int Bookkeeping_TimeAttackPage(int phase, int startCursor);
    int Bookkeeping_StaffGhostPage(int phase, int startCursor);
    void DrawStaffGhostCounts();
    int Bookkeeping_CharacterPage(int phase, int startCursor);
    int BackupMemoryInitialize_Page(int phase, int startCursor);
    void DrawClearLine(int line, int y, const char *name, const char *no, const char *ask, const char *yes,
                       const char *done);
    int SystemInfo_UI(int phase, int startCursor);
    int UI_PageDispatcher(int phase);
    /* The card R/W status line that ten card pages print. */
    void CardRwStatus_Draw(int status1, int status2, int status3);
    /* The card error screen of the card pages; 1 while an error shows. */
    unsigned char CardRW_ErrorDisplay(unsigned char draw, unsigned char retry, unsigned char recover);

    /* Helpers of the pages. */
    void NextItemButtonColor();
    void StepCursor(clInputInterface *input, int last);
    void StepCardTestMenu(clInputInterface *input);
    void ShowCardRwStatus();
    void FailCardTest();
    void StartCardTest(CardFlowStep *steps);
    void ResetCardTest();
    void DrawBlinking(int y, const char *message);
    void SaveGameSettings();
    void DrawCardError(const char *code, const char *message);
    void LeaveCardTest(int line);
    void DrawSteeringPower(int y);
    void DrawItemButtonColor(int y);
    void DrawVsBonus(int y, int line);
    void DrawCardRw(int y, int line);
    void DrawSetting(int y, bool on, const char *onText, const char *offText);

    clTestMode(int pageId);
    virtual int Update();
    virtual void Draw();
    virtual ~clTestMode();
};

typedef char clTestMode_size_check[sizeof(clTestMode) == 0x28C ? 1 : -1];

#endif /* GAME_CLTESTMODE_H */
