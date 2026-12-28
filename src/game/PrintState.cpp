/*
 * PrintState, the card printer's cleaning job, 0x8008F074..0x8008F5D4: the
 * state handlers and cleaning screen, the state-call thunk, the destructor,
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
#include "game/BootDispatcher.h"
#include "game/Sci2CardRW.h"
#include "game/Sci2Card_Status.h"
#include "game/Debug.h"
#include "game/types/operator_new.h"
#include "game/Sci2Card.h"
#include "game/Backup.h"

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

extern "C" {

void CardPrinterChecker_DrawResponseStatusBytes(unsigned char s1, unsigned char s2, unsigned char s3);
int Sci2Card_ClassifyStatusToCode(void);
void TexMgr_DrawText_Format_Variant3(int mode, float x, float y, const char *fmt, ...);

}

/* Defined below. */
void DrawTitle(void);

PrintState::PrintState()
{
    PMF_CLEAR(this->state);
    this->stage = CLEANSTAGE_NONE;
    this->errorCode = 0;
}

void PrintState::StartCleaning()
{
    DebugPrintf("exec cleaning\n");
    this->state = PMF_OF(&PrintState::StateCardInsertWait);
    this->stage = CLEANSTAGE_INSERT;
    card_send_insert_cmd_init();
}

PrintState::~PrintState()
{
}

unsigned char PrintState::IsSuccess()
{
    return this->errorCode == 0;
}

/* Runs the current state for one frame: true once the job has ended (in
 * StateFinished, with or without an error). */
bool PrintState::Step()
{
    return PMF_CALL(this, this->state)();
}

/* The screen of the reader cleaning at boot: the reader's three status
 * bytes, "CLEANING START" and the text of the stage. */
void PrintState::DrawCleaningScreen()
{
    unsigned char s3;
    unsigned char s2;
    unsigned char s1;

    Sci2Card_Singleton_Get()->GetResponseStatus(&s1, &s2, &s3);
    CardPrinterChecker_DrawResponseStatusBytes(s1, s2, s3);
    DrawTitle();

    switch (this->stage) {
    case CLEANSTAGE_INSERT:
        TexMgr_DrawText_Format_Variant3(0, 180.0f, 184.0f, "STARTING CARD R/W CLEANING");
        TexMgr_DrawText_Format_Variant3(0, (isEnglishVersion() == 1 ? 16 : 0) + 164, 216.0f, "PLASE INSERT CLEANING CARD");
        break;
    case CLEANSTAGE_CLEANING:
        TexMgr_DrawText_Format_Variant3(0, 260.0f, 184.0f, "NOW CLEANING");
        TexMgr_DrawText_Format_Variant3(0, 206.0f, 216.0f, "PLEASE WAIT A MOMENT");
        break;
    case CLEANSTAGE_COMPLETE:
        TexMgr_DrawText_Format_Variant3(0, 218.0f, 184.0f, "CLEANING COMPLETE");
        TexMgr_DrawText_Format_Variant3(0, 176.0f, 216.0f, "PLEASE REMOVE CLEANING CARD");
        break;
    }
}

/* Waits for the cleaning card to go in (asking again while there is
 * none), then starts the cleaning. */
bool PrintState::StateCardInsertWait()
{
    int code;

    if (!card_insert_state_machine()) {
        return false;
    }
    code = Sci2Card_GetJobResult();
    if (code != CARDRW_OK) {
        if (code == CARDRW_NO_CARD) {
            card_send_insert_cmd_init();
            return false;
        }
        return Fail();
    }
    this->state = PMF_OF(&PrintState::StateCleaningWait);
    this->stage = CLEANSTAGE_CLEANING;
    Sci2Card_BeginClean();
    return false;
}

/* Waits for the cleaning to end; on success ejects the card and clears the
 * backup's print count. */
bool PrintState::StateCleaningWait()
{
    struct Sci2Card *card;

    if (!Sci2Card_WaitCleanComplete()) {
        return false;
    }
    card = Sci2Card_Singleton_Get();
    if (!card->IsIdleOrExhausted()) {
        return false;
    }
    if (card->IsReplyOk() == 1) {
        DebugPrintf("cleaning ok\n");
        this->state = PMF_OF(&PrintState::StateCardEjectWait);
        card_eject_init();
        this->stage = CLEANSTAGE_COMPLETE;
        g_backupData.card.printCount = 0;
        Backup_PublishShadowCopy_Inline();
        return false;
    }
    DebugPrintf("cleaning error\n");
    return Fail();
}

/* Waits for the card to come out of the reader; when the eject fails
 * with the card still in, starts it again, otherwise the job fails. */
bool PrintState::StateCardEjectWait()
{
    if (!card_eject_state_machine()) {
        return false;
    }
    if (Sci2Card_GetJobResult() != CARDRW_OK) {
        if (Sci2Card_IsCardInReader() == 1) {
            card_eject_init();
            return false;
        }
        return Fail();
    }
    DebugPrintf("ccard eject ok\n");
    this->state = PMF_OF(&PrintState::StateFinished);
    this->stage = CLEANSTAGE_NONE;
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
    this->stage = CLEANSTAGE_NONE;
    this->errorCode = Sci2Card_ClassifyStatusToCode();
    return true;
}

/* The cleaning screen's title. A plain function defined first (global, so the linker drops its copy): it is generated
 * (title string, 28.0 and the int-to-float constant pooled) before the
 * state handlers, then inlined into DrawCleaningScreen. */
void DrawTitle(void)
{
    TexMgr_DrawText_Format_Variant3(1, 236 - (isEnglishVersion() == 1 ? 40 : 0), 28.0f, "CLEANING START");
}
