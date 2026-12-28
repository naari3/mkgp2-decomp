#ifndef GAME_TYPES_PRINTSTATE_H
#define GAME_TYPES_PRINTSTATE_H

/* PrintState: the card printer's cleaning job (game/PrintState.cpp). The
 * symbols __ct__10PrintStateFv and __dt__10PrintStateFv name the class; the
 * job keeps the state it runs as a pointer to a member function and calls it
 * every frame (Step, which returns true once the job has ended).
 * nsWakeup's clCardPrinterChecker owns one through
 * std::auto_ptr<PrintState>.
 *
 * Members, from their uses: `stage` picks the text of the cleaning screen
 * (DrawCleaningScreen, CleaningStage); `errorCode` is the
 * Sci2Card status code of a failed job and 0 after a good one (IsSuccess).
 * The method names are guesses that follow the names the functions had as C
 * functions (Step was IsRunning, the opposite of what it returns). The
 * states and Step return bool: the caller tests
 * Step's result as a byte while Step passes the state's result
 * through untouched. IsSuccess returns unsigned char (a bool `errorCode ==
 * 0` compiles differently). Fail() is the error transition the three waiting
 * states share (inlined; its name is a guess). */
#include "game/types/pmf.h"

/* PrintState::stage: the cleaning overlay's text. */
enum CleaningStage {
    CLEANSTAGE_NONE = 0,
    CLEANSTAGE_INSERT = 2,    /* "PLASE INSERT CLEANING CARD" */
    CLEANSTAGE_CLEANING = 3,  /* "NOW CLEANING" */
    CLEANSTAGE_COMPLETE = 4   /* "PLEASE REMOVE CLEANING CARD" */
};

class PrintState;
PMF_TYPE(PrintStateStep, PrintState, bool, ());

class PrintState {
public:
    PrintStateStep state; /* 0x00 */
    int stage;            /* 0x0C */
    int errorCode;        /* 0x10 */

    PrintState();
    ~PrintState();

    bool StateFinished();
    bool StateCardEjectWait();
    bool StateCleaningWait();
    bool StateCardInsertWait();
    void DrawCleaningScreen();
    bool Step();
    unsigned char IsSuccess();
    void StartCleaning();
    bool Fail();
};

#endif /* GAME_TYPES_PRINTSTATE_H */
