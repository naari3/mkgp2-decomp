#ifndef GAME_GETLANGTEXT_H
#define GAME_GETLANGTEXT_H

/* GetLangText is defined in src/game/CourseTables.c (it reads
 * g_langTexts there); the callers' declaration. */


#ifdef __cplusplus
extern "C" {
#endif

const char *GetLangText(unsigned int id, int lang);

#ifdef __cplusplus
}
#endif

#endif /* GAME_GETLANGTEXT_H */
