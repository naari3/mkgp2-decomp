#ifndef GAME_SCI2CARD_BUILDRETRYRECEIPTLINE_H
#define GAME_SCI2CARD_BUILDRETRYRECEIPTLINE_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

unsigned char card_rw_kick_state_machine(void);
unsigned char card_rw_state_machine(void);
void Sci2Card_FlagReceiptTestEnable(void);

#ifdef __cplusplus
}
#endif

#endif /* GAME_SCI2CARD_BUILDRETRYRECEIPTLINE_H */
