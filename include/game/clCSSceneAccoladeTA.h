#ifndef GAME_CLCSSCENEACCOLADETA_H
#define GAME_CLCSSCENEACCOLADETA_H

/* Data of this unit that other units use (tools/data_header.py, from the
 * users' own declarations). */
#ifdef __cplusplus
extern "C" {
#endif
extern char g_accoladeKeysHiragana[];
extern char g_accoladeKeysHiraganaDakuten[];
extern char g_accoladeKeysHiraganaHandakuten[];
extern char g_accoladeKeysKatakana[];
extern char g_accoladeKeysKatakanaDakuten[];
extern char g_accoladeKeysKatakanaHandakuten[];
extern char g_accoladeKeysLower[];
extern char g_accoladeKeysUpper[];
#ifdef __cplusplus
}
#endif

/* The scene's factory; it returns the new scene as the scene interface. */
struct clSceneInterface;
#ifdef __cplusplus
extern "C" {
#endif
struct clSceneInterface *clCSSceneAccoladeTA_Create(void);
#ifdef __cplusplus
}
#endif

#endif /* GAME_CLCSSCENEACCOLADETA_H */
