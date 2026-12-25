#ifndef GAME_SCI2CARD_H
#define GAME_SCI2CARD_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct Sci2Card;

#ifdef __cplusplus
extern "C" {
#endif

unsigned char Sci2Card_SendCmdCleaning(struct Sci2Card *);
struct Sci2Card *Sci2Card_Singleton_Get(void);
#ifdef SCI2CARD_GETORCREATE_ARG
/* BootDispatcher's call leaves 0 in r3, as if the function took an int */
void Sci2Card_Singleton_GetOrCreate(int);
#else
struct Sci2Card *Sci2Card_Singleton_GetOrCreate(void);
#endif
void Sci2Card_Shutdown(void);

/* Sci2Card member functions by the C names the link gives them
 * (tools/extab_user_renames.json); Sci2Card.cpp defines them as methods. */
unsigned char Sci2Card_SendCmdPrint(struct Sci2Card *card, int page, void *payload);
unsigned char card_send_track_data(struct Sci2Card *card, void *data, int size, int flags);
unsigned char card_eject(struct Sci2Card *card);
void Sci2Card_GetResponsePayload(struct Sci2Card *card, void *payload);
void Sci2Card_Tick(struct Sci2Card *card);

#ifdef __cplusplus
}
#endif

#endif /* GAME_SCI2CARD_H */
