#ifndef GAME_TYPES_CARDTASKPRINTJOB_H
#define GAME_TYPES_CARDTASKPRINTJOB_H

/* A card print job: the step it runs and the result of the last print.
 *
 *   CardTaskPrintJob_IsRunning_Thunk   calls is_running
 *   CardTaskPrintJob_IsSuccess         status == 0
 */
typedef struct CardTaskPrintJob CardTaskPrintJob;

#ifdef __cplusplus
#include "game/types/pmf.h"
PMF_TYPE(CardTaskPrintJobIsRunning, CardTaskPrintJob, int, ());
#endif

struct CardTaskPrintJob {
#ifdef __cplusplus
    CardTaskPrintJobIsRunning is_running; /* 0x00 */
#else
    void *is_running[3];                  /* 0x00 a pointer to member function */
#endif
    unsigned char pad_00C[4];
    unsigned long status;                 /* 0x10 0 = printed */
};

#endif /* GAME_TYPES_CARDTASKPRINTJOB_H */
