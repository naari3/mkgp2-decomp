#ifndef GAME_SCI2CARD_RECEIPTTABLES_H
#define GAME_SCI2CARD_RECEIPTTABLES_H

/* Sci2Card_ReceiptTables.cpp: the receipt strings and the print font pages. */

extern "C" {

char *Sci2Card_GetReceiptStringEntry(int index);
void *CardPrintJob_GetFontPagePayload(int page);

}

#endif /* GAME_SCI2CARD_RECEIPTTABLES_H */
