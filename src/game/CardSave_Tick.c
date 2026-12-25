/* Card save state machine tick: runs the current step and returns its
 * result (0 when idle). */
#include "game/Sci2CardRW.h"
extern int CardSave_Tick_CaptureAndStart(void);
extern int CardSave_Tick_PollCleaningResult(void);

int CardSave_Tick(void)
{
    int ret = 0;

    if (g_cardSaveStep == 0) {
        ret = CardSave_Tick_CaptureAndStart();
    } else if (g_cardSaveStep == 1) {
        ret = CardSave_Tick_PollCleaningResult();
    }
    return ret;
}
