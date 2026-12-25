#ifndef GAME_CARDFIELDTAGS_H
#define GAME_CARDFIELDTAGS_H

/* The magnetic card record's field tags and application code, kept in
 * .sdata2 just before PlayerDataCard's pool (autodata/sdata2_806DA080.c).
 * The BitpackEntry schemas of PlayerData.cpp name their fields with the
 * tags; PlayerDataCard.cpp reads and writes the fields by these names. */

#ifdef __cplusplus
extern "C" {
#endif

extern const char g_cardTagVersion[8], g_cardTagCountry[8], g_cardTagRemain[7], g_cardTagUpdate[7];
extern const char g_cardTagName[5], g_cardTagTitle[6], g_cardTagVolume[7], g_cardTagWins[5];
extern const char g_cardTagLose[5], g_cardTagMissGp[8];
extern const signed char g_cardAppCode[4];          /* "MKA" */
extern const char g_cardAppCodeCharFormat[3];       /* "%c" */
extern const char g_cardAppCodeEnd[2];              /* "\n" */

#ifdef __cplusplus
}
#endif

#endif /* GAME_CARDFIELDTAGS_H */
