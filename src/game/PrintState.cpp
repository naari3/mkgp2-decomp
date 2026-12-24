/*
 * PrintState, the card printer's cleaning job, 0x8008F074..0x8008F5D4: the
 * state handlers and error overlay, the state-call thunk, the destructor,
 * the cleaning start and the constructor, in source order.
 * Was five units (CardPrinterChecker_States.c,
 * CardTaskPrintJob_IsRunning_Thunk.cpp, CardTaskPrintJob_IsSuccess.c,
 * CardPrinterChecker_StartCleaning.c, CardTaskPrintJob_InitStateVector.c)
 * that wrote the class as C. The file name is a guess from the class name.
 * CardPrinterChecker_Draw.cpp, which follows, is a file of its own (its
 * .sdata2 repeats a constant this one pools).
 */
#include "game/types/PrintState.h"
#include "game/types/BackupData.h"

extern "C" {
#include "game/BootDispatcher.h"
#include "game/Sci2CardRW.h"
#include "game/Sci2Card_Status.h"
extern BackupData g_backupData;
void DebugPrintf(const char *fmt, ...);
void TexMgr_DrawText_Format_Variant3(int mode, float x, float y, const char *fmt, ...);
#include "game/MemoryManager_Alloc.h"
int Sci2Card_ClassifyStatusToCode(void);
unsigned char Sci2Card_WaitCleaningComplete(void);
struct Sci2Card *Sci2Card_Singleton_Get(void);
unsigned char Sci2Card_BeginReset(void);
void CardPrinterChecker_DrawResponseStatusBytes(unsigned char s1, unsigned char s2, unsigned char s3);
int Backup_PublishShadowCopy_Inline(void);
}

void DrawTitle(void);

PrintState::PrintState()
{
    PMF_CLEAR(this->state);
    this->stage = 0;
    this->errorCode = 0;
}

void PrintState::StartCleaning()
{
    DebugPrintf("exec cleaning\n");
    this->state = PMF_OF(&PrintState::StateCardResetWait);
    this->stage = 2;
    card_send_cleaning_cmd_init();
}

PrintState::~PrintState()
{
}

unsigned char PrintState::IsSuccess()
{
    return this->errorCode == 0;
}

bool PrintState::IsRunning()
{
    return PMF_CALL(this, this->state)();
}

void PrintState::DrawErrorOverlay()
{
    unsigned char s3;
    unsigned char s2;
    unsigned char s1;

    Sci2Card_GetResponseStatus(Sci2Card_Singleton_Get(), &s1, &s2, &s3);
    CardPrinterChecker_DrawResponseStatusBytes(s1, s2, s3);
    DrawTitle();

    switch (this->stage) {
    case 2:
        TexMgr_DrawText_Format_Variant3(0, 180.0f, 184.0f, "STARTING CARD R/W CLEANING");
        TexMgr_DrawText_Format_Variant3(0, (isJapanese() == 1 ? 16 : 0) + 164, 216.0f, "PLASE INSERT CLEANING CARD");
        break;
    case 3:
        TexMgr_DrawText_Format_Variant3(0, 260.0f, 184.0f, "NOW CLEANING");
        TexMgr_DrawText_Format_Variant3(0, 206.0f, 216.0f, "PLEASE WAIT A MOMENT");
        break;
    case 4:
        TexMgr_DrawText_Format_Variant3(0, 218.0f, 184.0f, "CLEANING COMPLETE");
        TexMgr_DrawText_Format_Variant3(0, 176.0f, 216.0f, "PLEASE REMOVE CLEANING CARD");
        break;
    }
}

bool PrintState::StateCardResetWait()
{
    int code;

    if (!card_cleaning_state_machine()) {
        return false;
    }
    code = Sci2Card_GetPrintErrorCode();
    if (code != 1) {
        if (code == 6) {
            card_send_cleaning_cmd_init();
            return false;
        }
        return Fail();
    }
    this->state = PMF_OF(&PrintState::StateCleaningWait);
    this->stage = 3;
    Sci2Card_BeginReset();
    return false;
}

bool PrintState::StateCleaningWait()
{
    struct Sci2Card *card;

    if (!Sci2Card_WaitCleaningComplete()) {
        return false;
    }
    card = Sci2Card_Singleton_Get();
    if (!Sci2Card_IsIdleOrExhausted(card)) {
        return false;
    }
    if (Sci2Card_IsStatusOkNonTerm(card) == 1) {
        DebugPrintf("cleaning ok\n");
        this->state = PMF_OF(&PrintState::StateCardEjectWait);
        card_eject_init();
        this->stage = 4;
        g_backupData.printCount = 0;
        Backup_PublishShadowCopy_Inline();
        return false;
    }
    DebugPrintf("cleaning error\n");
    return Fail();
}

bool PrintState::StateCardEjectWait()
{
    if (!card_eject_state_machine()) {
        return false;
    }
    if (Sci2Card_GetPrintErrorCode() != 1) {
        if (Sci2Card_IsCardInReader() == 1) {
            card_eject_init();
            return false;
        }
        return Fail();
    }
    DebugPrintf("ccard eject ok\n");
    this->state = PMF_OF(&PrintState::StateFinished);
    this->stage = 0;
    return true;
}

/* The state the job parks in once it ends, with or without an error: every
 * frame reports the job finished. */
bool PrintState::StateFinished()
{
    return true;
}

/* A failed job: park in StateFinished with the card's status code. */
inline bool PrintState::Fail()
{
    this->state = PMF_OF(&PrintState::StateFinished);
    this->stage = 0;
    this->errorCode = Sci2Card_ClassifyStatusToCode();
    return true;
}

/* The overlay title. A plain function defined first (global, so the linker drops its copy): it is generated
 * (title string, 28.0 and the int-to-float constant pooled) before the
 * state handlers, then inlined into DrawErrorOverlay. */
void DrawTitle(void)
{
    TexMgr_DrawText_Format_Variant3(1, 236 - (isJapanese() == 1 ? 40 : 0), 28.0f, "CLEANING START");
}
