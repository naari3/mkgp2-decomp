#ifndef GAME_CARDPRINTERCHECKER_DRAW_H
#define GAME_CARDPRINTERCHECKER_DRAW_H

/* src/game/CardPrinterChecker_Draw.cpp: the printer status text that
 * PrintState.cpp also draws. */
extern "C" {

void CardPrinterChecker_DrawResponseStatusBytes(unsigned char s1, unsigned char s2, unsigned char s3);
int Sci2Card_ClassifyStatusToCode(void);
void TexMgr_DrawText_Format_Variant3(int mode, float x, float y, const char *fmt, ...);

}

#endif /* GAME_CARDPRINTERCHECKER_DRAW_H */
