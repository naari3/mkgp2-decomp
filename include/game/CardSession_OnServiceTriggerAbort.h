#ifndef GAME_CARDSESSION_ONSERVICETRIGGERABORT_H
#define GAME_CARDSESSION_ONSERVICETRIGGERABORT_H

/* CardSession_OnServiceTriggerAbort.c: aborts a pending card session when
 * the service latch fires. Always returns 1. */

#ifdef __cplusplus
extern "C" {
#endif

unsigned char CardSession_OnServiceTriggerAbort(void);

#ifdef __cplusplus
}
#endif

#endif /* GAME_CARDSESSION_ONSERVICETRIGGERABORT_H */
