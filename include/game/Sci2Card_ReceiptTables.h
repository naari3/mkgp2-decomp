#ifndef GAME_SCI2CARD_RECEIPTTABLES_H
#define GAME_SCI2CARD_RECEIPTTABLES_H

/* Sci2Card_ReceiptTables.c: the receipt strings and the print font pages. */

#ifdef __cplusplus
extern "C" {
#endif

char *Sci2Card_GetReceiptStringEntry(int index);
void *CardPrintJob_GetFontPagePayload(int page);

#ifdef __cplusplus
}
#endif

#endif /* GAME_SCI2CARD_RECEIPTTABLES_H */
