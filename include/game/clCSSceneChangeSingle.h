#ifndef GAME_CLCSSCENECHANGESINGLE_H
#define GAME_CLCSSCENECHANGESINGLE_H

/* The single-player change scene's factory (clCSSceneChangeSingle.cpp); it returns the new scene as the
 * scene interface. */

struct clSceneInterface;

#ifdef __cplusplus
extern "C" {
#endif

struct clSceneInterface *clCSSceneChangeSingle_Create(void);

#ifdef __cplusplus
}
#endif

#endif /* GAME_CLCSSCENECHANGESINGLE_H */
