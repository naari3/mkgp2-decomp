#ifndef GAME_CARDFIELDTAGS_H
#define GAME_CARDFIELDTAGS_H

/* The magnetic card record's field tags and application code, kept in
 * PlayerDataCard.cpp's .sdata2 (0x806DA080), after the default player names.
 * The BitpackEntry schemas of card2.cpp name their fields with the
 * tags; PlayerDataCard.cpp reads and writes the fields by these names. */

extern "C" {

extern const char g_cardTagVersion[8], g_cardTagCountry[8], g_cardTagRemain[7], g_cardTagUpdate[7];
extern const char g_cardTagName[5], g_cardTagTitle[6], g_cardTagVolume[7], g_cardTagWins[5];
extern const char g_cardTagLose[5], g_cardTagMissGp[8];
extern const signed char g_cardAppCode[4];          /* "MKA" */
extern const char g_cardAppCodeCharFormat[3];       /* "%c" */
extern const char g_cardAppCodeEnd[2];              /* "\n" */

}

#endif /* GAME_CARDFIELDTAGS_H */
