#ifndef GAME_CARDPRINTERCHECKER_DRAW_H
#define GAME_CARDPRINTERCHECKER_DRAW_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


extern "C" {

void CardPrinterChecker_DrawResponseStatusBytes(unsigned char s1, unsigned char s2, unsigned char s3);
int Sci2Card_ClassifyStatusToCode(void);
void TexMgr_DrawText_Format_Variant3(int mode, float x, float y, const char *fmt, ...);

}

#endif /* GAME_CARDPRINTERCHECKER_DRAW_H */
