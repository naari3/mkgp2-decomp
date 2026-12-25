#ifndef GAME_ITEMRES_LOOKUPDATPATHBYKEY_H
#define GAME_ITEMRES_LOOKUPDATPATHBYKEY_H

/* The card title code helpers of ItemRes_LookupDatPathByKey.c, as the card
 * reader/writer (PlayerDataCard.cpp) calls them. The definitions take the
 * narrow arguments as int / unsigned int; the caller passes them as bytes
 * and halfwords, which is what its code was compiled against, so the owner
 * does not include this header. The first argument is unused (the rank log). */

#ifdef __cplusplus
extern "C" {
#endif

/* code = idx | hi << 6, sub = lo, from the packed title byte (0x42 = hi 0xF). */
void calc_title_params(void *unused, unsigned short *code, unsigned char *sub,
                       unsigned char title, unsigned char lo, unsigned char idx);
/* The inverse: title byte, sub and index from code and lo. */
void TitleDecode(void *unused, unsigned char *title, unsigned char *sub, unsigned char *idx,
                 unsigned short code, unsigned char lo);

#ifdef __cplusplus
}
#endif

#endif /* GAME_ITEMRES_LOOKUPDATPATHBYKEY_H */
