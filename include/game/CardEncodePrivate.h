#ifndef GAME_CARD_ENCODE_PRIVATE_H
#define GAME_CARD_ENCODE_PRIVATE_H

/* Bit offsets and the six sentinel-terminated scrambling schedules. */
extern const unsigned char g_taPasswordAlphabet[32];
extern const unsigned char g_taPasswordFieldBits[32];
extern const unsigned char g_taPasswordFieldStart[32]; /* field bit offsets */
extern const int g_taPasswordSwaps[6][12][2];   /* byte swap schedules */
extern unsigned char g_taPasswordBits[28], g_taPasswordText[28], g_taPasswordSavedText[28];
extern unsigned char g_taPasswordValid, g_taPasswordSaved;
extern unsigned short wchar_to_card_char(const unsigned short *);

#endif
