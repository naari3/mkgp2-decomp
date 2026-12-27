#ifndef GAME_GETTEXTUREBYIDANDLANG_H
#define GAME_GETTEXTUREBYIDANDLANG_H

/* GetTextureByIdAndLang is defined in src/game/CourseTables.c (it reads
 * g_langTexts there); the callers' declaration. */


#ifdef __cplusplus
extern "C" {
#endif

const char *GetTextureByIdAndLang(unsigned int id, int lang);

#ifdef __cplusplus
}
#endif

#endif /* GAME_GETTEXTUREBYIDANDLANG_H */
