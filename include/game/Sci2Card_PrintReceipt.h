#ifndef GAME_SCI2CARD_PRINTRECEIPT_H
#define GAME_SCI2CARD_PRINTRECEIPT_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

unsigned char Sci2Card_PrintReceipt_PollState(void);
unsigned char Sci2Card_PrintReceipt_StartFlow(int mode, unsigned char header, unsigned char retry);

#ifdef __cplusplus
}
#endif

#endif /* GAME_SCI2CARD_PRINTRECEIPT_H */
