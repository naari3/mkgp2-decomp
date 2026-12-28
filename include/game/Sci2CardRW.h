#ifndef GAME_SCI2CARDRW_H
#define GAME_SCI2CARDRW_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */
/* The card commands are polled each frame: the *_state_machine, *_PollState
 * and Wait* functions return 0 while the command runs and 1 once it is over,
 * its result then in Sci2Card_GetPrintErrorCode (a CardRwResult). The
 * *_init, Begin* and *_StartFlow calls send the command. */


#include "game/CardRwResult.h"

#ifdef __cplusplus
extern "C" {
#endif

unsigned char Sci2Card_EjectAndFinalize_Step(void);
unsigned char Sci2Card_WriteTrackData_PollState(void);
unsigned char Sci2Card_WriteTrackData_StartFlow(void);
unsigned char card_read_state_machine(void);
unsigned char card_send_read_cmd_init_dup_unused(void);
int Sci2Card_GetPrintErrorCode(void);    /* a CardRwResult */
unsigned char Sci2Card_GetReceiptTestFlag(void);
int Sci2Card_GetUnpackStatusCode(void);  /* g_cardUnpackStatus */
unsigned char Sci2Card_IsCardInReader(void);
/* 0 while the card R/W is off, idle, halted or out of retries, else 2 (a
 * command is under way). 1 would mean no status bytes, which cannot happen
 * with the pointers it passes. */
int Sci2Card_PollResponseStatusTri(void);
void Sci2Card_ResetRetryAndStatus(void);
unsigned char card_cleaning_state_machine(void);
unsigned char card_eject_init(void);
void card_force_backup_now(void);
unsigned char card_eject_state_machine(void);
void card_ping_clear_pending_flag(void);
unsigned char card_ping_state_machine(void);
unsigned char card_read_tick(void);
int card_rw_get_substate(void);          /* a CardCmdSubStep */
unsigned char card_rw_kick_state_machine(void);
unsigned char card_rw_state_machine(void);
unsigned char card_rw_state_machine_short(void);
unsigned char card_send_cleaning_cmd_init(void);
unsigned char card_send_ping_cmd_init(void);
unsigned char card_send_read_cmd_init(void);
void Sci2Card_PollAndAdvanceState(void);
unsigned char CardSession_OnServiceTriggerAbort(void);
void CardRegister_Session_Tick(void);
void CardRegister_KickoffArm(void);
unsigned char Sci2Card_WaitPingStatus(void);
unsigned char Sci2Card_BeginSpace(void);
unsigned char Sci2Card_WaitCleaningComplete(void);
unsigned char Sci2Card_BeginReset(void);
unsigned char Sci2Card_WaitResetComplete(void);
unsigned char Sci2Card_BeginCleaning(void);
unsigned char CardSession_PollFsmStatus(void);
unsigned char CardSavedata_LoadShadow_TriggerUnused(void);
int CardRW_GetSubState(void);            /* a CardRwSubState */
unsigned char card_save_trigger(unsigned char rewrite);
unsigned char CardPrintJob_TickFontTransfer(void);
unsigned char CardPrintJob_KickFontTransfer(void);
unsigned char Sci2Card_PrintReceipt_PollState(void);
void Sci2Card_FlagReceiptTestEnable(void);
#ifdef __cplusplus
unsigned char Sci2Card_PrintReceipt_StartFlow(int mode, bool header, unsigned char testPrint);
#endif

#ifdef __cplusplus
}
#endif

/* Data of this unit that other units use (tools/data_header.py, from the
 * users' own declarations). */
#ifdef __cplusplus
extern "C" {
#endif
extern int g_cardCmdRetriesLeft;
extern int g_cardPrintErrorCode;
extern unsigned char g_cardReceiptTestFlag;
extern int g_cardUnpackStatus;
extern int g_cardRwSubState;
extern int g_cardSaveStep;
extern int g_cardCmdSubStep;
unsigned char card_is_ejected();
#ifdef __cplusplus
}
#endif

#endif /* GAME_SCI2CARDRW_H */
