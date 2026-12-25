#ifndef GAME_SCI2CARDRW_H
#define GAME_SCI2CARDRW_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#include "game/CardRwResult.h"

#ifdef __cplusplus
extern "C" {
#endif

unsigned char Sci2Card_EjectAndFinalize_Step(void);
unsigned char Sci2Card_WriteTrackData_PollState(void);
unsigned char Sci2Card_WriteTrackData_StartFlow(void);
unsigned char card_read_state_machine(void);
unsigned char card_send_read_cmd_init_dup_unused(void);
int Sci2Card_GetPrintErrorCode(void);
unsigned char Sci2Card_GetReceiptTestFlag(void);
int Sci2Card_GetUnpackStatusCode(void);
unsigned char Sci2Card_IsCardInReader(void);
int Sci2Card_PollResponseStatusTri(void);
void Sci2Card_ResetRetryAndStatus(void);
unsigned char card_cleaning_state_machine(void);
unsigned char card_eject_init(void);
void card_force_backup_now(void);
unsigned char card_eject_state_machine(void);
void card_ping_clear_pending_flag(void);
unsigned char card_ping_state_machine(void);
unsigned char card_read_tick(void);
int card_rw_get_substate(void);
unsigned char card_rw_kick_state_machine(void);
unsigned char card_rw_state_machine(void);
unsigned char card_rw_state_machine_short(void);
unsigned char card_send_cleaning_cmd_init(void);
unsigned char card_send_ping_cmd_init(void);
unsigned char card_send_read_cmd_init(void);

#ifdef __cplusplus
}
#endif

/* Data of this unit that other units use (tools/data_header.py, from the
 * users' own declarations). */
#ifdef __cplusplus
extern "C" {
#endif
extern unsigned char g_cardCmdBusy;
extern unsigned char g_cardReceiptRetry;
#ifndef SCI2CARDRW_OWNER /* the users' view; Sci2Card_BuildRetryReceiptLine.c defines it as a Stopwatch (its m_start word) */
extern unsigned int g_cardSaveStartTick;
#endif
extern int g_printFontPage;
#ifdef __cplusplus
}
#endif

/* Data of this unit that other units use (tools/data_header.py, from the
 * users' own declarations). */
#ifdef __cplusplus
extern "C" {
#endif
extern unsigned char g_cardCmdResult;
extern int g_cardCmdRetriesLeft;
extern int g_cardCmdStep;
extern unsigned char g_cardInReader;
extern int g_cardPrintErrorCode;
extern unsigned char g_cardReceiptTestFlag;
extern int g_cardUnpackStatus;
extern int g_cardRwSubState;
extern unsigned char g_cardEjected;
extern unsigned char g_abortReceiptPending;
extern int g_cardSaveStep;
extern int g_cardCmdSubStep;
extern unsigned char g_cardSaveRewrite;
extern unsigned char g_cardSaveCleaning;
extern unsigned char g_receiptSkipHeader;
#ifdef __cplusplus
}
#endif

#endif /* GAME_SCI2CARDRW_H */
