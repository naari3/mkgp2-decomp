#ifndef GAME_ITEMRES_LOOKUPDATPATHBYKEY_H
#define GAME_ITEMRES_LOOKUPDATPATHBYKEY_H

/* ItemRes_LookupDatPathByKey.cpp: the card title code helpers that the card
 * reader/writer (PlayerDataCard.cpp) calls, and the item model path lookup.
 * The first argument of the title helpers is unused (the rank log). */

extern "C" {

/* code = idx | hi << 6, sub = lo, from the packed title byte (0x42 = hi 0xF). */
void calc_title_params(void *unused, unsigned short *code, unsigned char *sub, unsigned char title, unsigned char lo, int idx);
/* The inverse: title byte, sub and index from code and lo. */
void TitleDecode(void *unused, unsigned char *title, unsigned char *sub, unsigned char *idx, unsigned int code, int lo);

const char *ItemRes_LookupDatPathByKey(int key);
}

#endif /* GAME_ITEMRES_LOOKUPDATPATHBYKEY_H */
