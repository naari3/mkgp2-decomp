#ifndef GAME_SCI2CARD_CARDFACETABLES_H
#define GAME_SCI2CARD_CARDFACETABLES_H

/* Sci2Card_CardFaceTables.cpp: the card-face strings and the print font pages. */

extern "C" {

char *Sci2Card_GetCardFaceStringEntry(int index);
void *CardPrintJob_GetFontPagePayload(int page);

}

#endif /* GAME_SCI2CARD_CARDFACETABLES_H */
